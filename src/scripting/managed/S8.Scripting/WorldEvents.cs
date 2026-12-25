namespace S8.Scripting;

public static class WorldEventTriggers
{
    public const string SessionStarted = "world.session.started";
    public const string SceneEntered = "world.scene.entered";
    public const string SceneExited = "world.scene.exited";
    public const string BattleTurnStarted = "battle.turn.started";
    public const string BattleUnitActionEnded = "battle.unit.action.ended";
    public const string BattleTurnEnded = "battle.turn.ended";
    public const string BattleEnded = "battle.ended";
    public const string DomesticActivityCompleted = "domestic.activity.completed";
    public const string TalkCompleted = "communicate.talk.completed";
    public const string MonthChanged = "world.month.changed";
    public const string CouncilEntered = "council.entered";

    /// <summary>Raised when the player runs the mod's registered chronicle slot.</summary>
    public static string ChronicleRun(int slot) =>
        slot is >= 0 and < ChronicleEvents.Units ? $"chronicle.run.{slot}"
        : throw new ArgumentOutOfRangeException(nameof(slot));
}

// One instance belongs to one loaded session. Fields in derived events retain
// story progress between callbacks; they are not serialized into game saves.
public abstract class WorldEvent(string id, params string[] triggers)
{
    public string Id { get; } = id;

    public IReadOnlyList<string> Triggers { get; } = Array.AsReadOnly((string[])triggers.Clone());

    public GameWorld? World { get; internal set; }

    public GameObject? Owner { get; internal set; }

    public bool Enabled { get; set; } = true;

    public bool Once { get; init; }

    public int ExecutionCount { get; internal set; }

    public bool AwaitingChoice { get; internal set; }

    internal bool Running;

    internal bool Attached;
    internal DialogComponent? OwnedPage;

    public virtual bool CanExecute(WorldEventContext context) => true;

    public abstract void Execute(WorldEventContext context);

    public virtual void OnAttached() { }

    public virtual void OnDetached() { }
}

public sealed class ScriptedWorldEvent(
    string id, string trigger,
    Func<WorldEventContext, bool> condition,
    Action<WorldEventContext> effect) : WorldEvent(id, trigger)
{
    public override bool CanExecute(WorldEventContext context) => condition(context);

    public override void Execute(WorldEventContext context) => effect(context);
}

public static class EventEffects
{
    public sealed record OfficialScene(ChronicleBackground Background,ChronicleMusic Music,byte Layout,
        ReadOnlyMemory<byte> Record);

    // One session snapshot. Runtime record bytes identify the event loaded by the game.
    public static unsafe int SetOfficialScenes(ulong session,IReadOnlyList<OfficialScene> scenes)
    {
        if (scenes.Count>100) throw new ArgumentOutOfRangeException(nameof(scenes));

        var request=new byte[scenes.Count*1854];
        int offset=0;

        foreach(var scene in scenes){
            if (scene.Record.Length!=1850 || scene.Layout>15)throw new ArgumentException(nameof(scenes));

            request[offset]=checked((byte)scene.Background.Place);
            request[offset+1]=checked((byte)scene.Music.Cue);
            request[offset+2]=scene.Layout;
            scene.Record.Span.CopyTo(request.AsSpan(offset+4));
            offset+=1854;
        }

        fixed(byte* pointer=request)
            return checked((int)Native.Call(Operation.SetOfficialScenes,session,data:pointer,
                bytes:(uint)request.Length));
    }

    public readonly record struct ChronicleCompletion(ushort Group, ushort Stage);

    // Includes stages run in the same month as their group's ending. The
    // consumer must match the pair against its own list of rewarding endings.
    public static unsafe ChronicleCompletion[] ReadChronicleCompletions(GameWorld world)
    {
        if (world.SessionId == 0)
            return [];
        Span<ChronicleCompletion> rows = stackalloc ChronicleCompletion[938 - 501 + 1];

        fixed (ChronicleCompletion* pointer = rows)
        {
            int count = checked((int)Native.Call(Operation.ReadChronicleCompletions, world.SessionId,
                data: pointer, bytes: (uint)(rows.Length * sizeof(ChronicleCompletion))));
            return rows[..count].ToArray();
        }
    }

    public static unsafe void SetChronicleResultFame(int points) =>
        Native.Call(Operation.SetChronicleResultFame, argument: points);

    public static unsafe void ShowTavernFameReward(int points) =>
        Native.Call(Operation.ShowTavernFameReward, argument: points);

    public static unsafe bool ShowRecruitmentResult(GameWorld world, ushort count) =>
        Native.Call(Operation.ShowRecruitmentResult, count, checked((long)world.SessionId)) != 0;

    public static unsafe bool OpenPrivateRecruitment(uint money, uint cost, ushort soldiers, ushort recruits,
        ushort capacity)
    {
        uint* preview = stackalloc uint[] { money, cost, soldiers, recruits, capacity };
        return Native.Call(Operation.OpenPrivateRecruitment, data: preview, bytes: 5 * sizeof(uint)) != 0;
    }

    public static unsafe bool OpenPrivateTraining(ushort soldiers, byte before, byte after)
    {
        uint* preview = stackalloc uint[] { soldiers, before, after };
        return Native.Call(Operation.OpenPrivateRecruitment, argument: 1, data: preview, bytes: 3 * sizeof(uint)) != 0;
    }

    public static void Say(WorldEventContext context, ushort officerId, string text) =>
        Say(context.World, officerId, text);

    public static unsafe void Say(GameWorld world, ushort officerId, string text)
    {
        ulong session = world.SessionId;
        fixed (char* speech = text)
        {
            if (Native.Call(Operation.ShowOfficerDialogue, officerId, checked((long)session),
                    speech, checked((uint)((text.Length + 1) * sizeof(char)))) == 0)
                throw new KeyNotFoundException($"Officer {officerId} does not exist in the current session.");
        }
    }

    public static uint RestoreSoldiers(WorldEventContext context, ushort officerId, uint amount = 0)
    {
        var membership = context.Battle?.FindOfficer(officerId)?.GetComponent<BattleMembershipComponent>()
            ?? throw new InvalidOperationException("The officer is not present in this battle callback.");
        return membership.Unit.RestoreSoldiers(amount);
    }

    public static void ShowPersonality(WorldEventContext context, ushort officerId,
        ushort personalityId, string speech)
    {
        var membership = context.Battle?.FindOfficer(officerId)?.GetComponent<BattleMembershipComponent>()
            ?? throw new InvalidOperationException("The officer is not present in this battle callback.");
        membership.Unit.ShowPersonality(officerId, personalityId, speech);
    }
}

// Conditions can use arbitrary C# and component state; these combinators do
// not poll the game or impose a fixed editor condition/effect vocabulary.
public static class EventConditions
{
    public static Func<WorldEventContext, bool> All(params Func<WorldEventContext, bool>[] conditions) =>
        context => conditions.All(condition => condition(context));

    public static Func<WorldEventContext, bool> Any(params Func<WorldEventContext, bool>[] conditions) =>
        context => conditions.Any(condition => condition(context));

    public static Func<WorldEventContext, bool> Not(Func<WorldEventContext, bool> condition) =>
        context => !condition(context);
}

// Contexts expire when Execute/CanExecute returns. In particular, a dialogue
// continuation must not retain a native battle token from an earlier callback.
public sealed class WorldEventContext
{
    private bool active = true;
    private readonly WorldEventRuntime runtime;
    private readonly WorldEvent source;
    private readonly BattleWorld? battle;
    private readonly ulong session;

    internal WorldEventContext(WorldEventRuntime runtime, WorldEvent source,
        string trigger, object? payload, BattleWorld? battle)
    {
        this.runtime = runtime;
        this.source = source;
        this.battle = battle;
        session = runtime.World.SessionId;
        Trigger = trigger;
        Payload = payload;
    }

    public string Trigger { get; }

    public object? Payload { get; }

    public GameWorld World { get { RequireActive(); return runtime.World; } }

    public GameObject? Owner { get { RequireActive(); return source.Owner; } }

    public BattleWorld? Battle { get { RequireActive(); return battle; } }

    public void Signal(string name, object? payload = null)
    {
        RequireActive();
        runtime.Signal(name, payload);
    }

    // The callback receives a NEW context without battle access. Use it to
    // change story state, signal another event, or open another native dialog.
    public void Choose(string title, IReadOnlyList<UiRow> choices,
        Action<WorldEventContext, int> completed)
    {
        RequireActive();
        runtime.Choose(source, title, choices, completed);
    }

    public void Message(string title, string text, Action<WorldEventContext, int>? completed = null)
    {
        RequireActive();
        runtime.Choose(source, title, [new UiRow(0, "OK", text)], completed);
    }

    // A row selection is provisional until the player confirms it in the footer.
    // Closing without a selection and cancelling both return -1 after the page is popped.
    // Open from a UI-owned phase such as ChronicleRun, a menu click, or a post-pop continuation.
    public void ChooseConfirmed(string title, IReadOnlyList<UiRow> rows, Action<WorldEventContext, int> completed,
        string caption = "항목을 선택해 주십시오")
    {
        RequireActive();
        ArgumentNullException.ThrowIfNull(rows);
        ArgumentNullException.ThrowIfNull(completed);
        UiRow[] choices = rows.ToArray();
        if (choices.Length == 0 || choices.Any(row => !row.Enabled || row.Action is < 0 or > ushort.MaxValue) ||
            choices.Select(row => row.Action).Distinct().Count() != choices.Length)
            throw new ArgumentException("A confirmed list needs enabled rows with unique actions in 0..65535.",
                nameof(rows));

        runtime.Choose(source, title, choices, completed, DialogKind.List, caption, owned: true);
    }

    /// <summary>Play up to ten lines in the registered chronicle's native scene. The callback receives a fresh context after it closes.</summary>
    public void PlayChronicleScene(int slot, IReadOnlyList<EventTalkLine> lines, ushort place, ushort music,
        Action<WorldEventContext, bool> completed)
    {
        RequireActive();
        runtime.PlayChronicleScene(source, slot, lines, place, music, completed);
    }

    /// <summary>Show the game's chronicle result window (the one stock events open after their scenes) with
    /// one to sixteen lines of up to 279 characters. The callback receives a fresh context after it closes.</summary>
    public void ShowChronicleResult(int slot, IReadOnlyList<string> lines, Action<WorldEventContext> completed)
    {
        RequireActive();
        runtime.ShowChronicleResult(source, slot, lines, completed);
    }

    public void ShowMessage(string title, string body, Action<WorldEventContext, bool> completed)
    {
        RequireActive();
        ArgumentNullException.ThrowIfNull(completed);
        runtime.Choose(source, title, [new UiRow(0, "", body, Height: 300)],
            (context, result) => completed(context, result >= 0), DialogKind.Message, "", owned: true);
    }

    public void ChooseMenu(string title, string caption, IReadOnlyList<UiRow> choices,
        Action<WorldEventContext, int> completed)
    {
        RequireActive();
        runtime.Choose(source, title, choices, completed, DialogKind.Form, caption);
    }

    public void ChooseMenu(string title, string caption, IReadOnlyList<UiRow> choices,
        Action<WorldEventContext, int> completed, Action<DialogComponent> configure)
    {
        RequireActive();
        runtime.Choose(source, title, choices, completed, DialogKind.Form, caption, configure: configure);
    }

    // This selector uses the council's map and must be opened inside that scene.
    public void ChooseCity(string title, ushort sourceCityId, IReadOnlyList<ushort> cityIds,
        Action<WorldEventContext, int> completed)
    {
        RequireActive();
        var rows = cityIds.Select(id => new UiRow(id, "", "")).ToArray();
        runtime.Choose(source, title, rows, completed, DialogKind.CityMap, sourceCityId: sourceCityId);
    }

    public unsafe void OpenCouncilRoom(bool hidePalaceControls, Action<WorldEventContext>? ready = null)
    {
        RequireActive();
        Native.Call(Operation.OpenCouncilRoom, argument: hidePalaceControls ? 1 : 0);
        runtime.OnCouncilRoomReady(source, session, ready);
    }

    public unsafe void CloseCouncil()
    {
        RequireActive();
        Native.Call(Operation.CloseCouncilRoom);
    }

    private void RequireActive()
    {
        if (!active || !source.Attached || runtime.World.SessionId != session)
            throw new InvalidOperationException("The event callback context has expired.");
    }

    internal void Expire() => active = false;
}

public sealed class WorldEventRuntime
{
    private readonly Dictionary<string, WorldEvent> events = new(StringComparer.Ordinal);
    private readonly Dictionary<string, List<WorldEvent>> listeners = new(StringComparer.Ordinal);
    private readonly UiScene ui = new();
    private readonly Queue<Action> uiContinuations = [];

    private readonly Queue<(string Trigger, object? Payload)> signals = [];
    private bool dispatching;
    private (WorldEvent Source, ulong Session, Action<WorldEventContext> Ready)? councilRoomReady;

    internal void OnCouncilRoomReady(WorldEvent source, ulong session, Action<WorldEventContext>? ready)
    {
        councilRoomReady = ready == null ? null : (source, session, ready);
    }

    internal WorldEventRuntime(GameWorld world) => World = world;

    public GameWorld World { get; }

    public IReadOnlyCollection<WorldEvent> Events => events.Values;

    internal bool DispatchChronicleRun(int slot, bool resultOnly)
    {
        if (slot is < 0 or >= ChronicleEvents.Units || World.SessionId == 0)
            return false;

        string trigger = WorldEventTriggers.ChronicleRun(slot);
        if (!listeners.ContainsKey(trigger))
            return false;

        ChronicleEvents.MarkResultOnly(slot, resultOnly);
        // A native dialogue may pump UI callbacks while an outer world event is
        // waiting on another thread. The chronicle's modal scope ends on return.
        if (dispatching)
            Deliver(trigger, null, null, World.SessionId);
        else
            Publish(trigger);
        return true;
    }

    public T Attach<T>(T instance, GameObject? owner = null) where T : WorldEvent
    {
        if (World.SessionId == 0)
            throw new InvalidOperationException("Attach events inside a loaded session.");

        ArgumentException.ThrowIfNullOrWhiteSpace(instance.Id);
        if (instance.Attached || instance.World != null || instance.Triggers.Count == 0 ||
            instance.Triggers.Any(string.IsNullOrWhiteSpace) ||
            instance.Triggers.Distinct(StringComparer.Ordinal).Count() != instance.Triggers.Count ||
            (owner != null && (owner.World != World || owner.Scene != null)))
            throw new ArgumentException("An event needs unique triggers and a world-owned entity.", nameof(instance));

        foreach (string trigger in instance.Triggers)
            if (listeners.TryGetValue(trigger, out var registered) &&
                (instance is ChronicleScript || registered.Any(listener => listener is ChronicleScript)))
                throw new InvalidOperationException($"Chronicle trigger {trigger} already has a listener.");

        events.Add(instance.Id, instance);
        instance.World = World;
        instance.Owner = owner;
        instance.Attached = true;

        foreach (string trigger in instance.Triggers)
        {
            if (!listeners.TryGetValue(trigger, out var group))
                listeners.Add(trigger, group = []);
            group.Add(instance);
        }

        try { instance.OnAttached(); }
        catch
        {
            Detach(instance.Id);
            throw;
        }
        return instance;
    }

    public bool Detach(string id)
    {
        if (!events.Remove(id, out var instance))
            return false;

        foreach (string trigger in instance.Triggers)
        {
            var group = listeners[trigger];
            group.Remove(instance);
            if (group.Count == 0)
                listeners.Remove(trigger);
        }

        if (scene?.Source == instance) scene = null;
        instance.Attached = false;
        instance.AwaitingChoice = false;
        CancelOwnedPage(instance);
        instance.OnDetached();

        return true;
    }

    private void CancelOwnedPage(WorldEvent source)
    {
        if (source.OwnedPage is not { } page)
            return;

        source.OwnedPage = null;
        source.AwaitingChoice = false;
        if (!ui.ContainsOwner(page.Owner))
            return; // Closing already removed the dialog. Its queued continuation checks ownership.

        try { page.CancelOwnedPage(); }
        catch (InvalidOperationException error) { ModDispatch.Report($"Cancel event dialog {source.Id}", error); }
        finally { ui.Discard(page.Owner); }
    }

    public void Signal(string trigger, object? payload = null)
    {
        ArgumentException.ThrowIfNullOrWhiteSpace(trigger);
        if (World.SessionId == 0)
            throw new InvalidOperationException("A loaded session is required.");
        Publish(trigger, payload);
    }

    // Signals raised by handlers are drained afterwards, without recursive
    // dispatch. A bounded drain also stops A->B->A signal loops on the game thread.
    internal void Publish(string trigger, object? payload = null, BattleWorld? battle = null)
    {
        if (dispatching)
        {
            signals.Enqueue((trigger, payload));
            return;
        }

        dispatching = true;
        ulong session = World.SessionId;

        try
        {
            int dispatched = 0;
            do
            {
                if (++dispatched > 256)
                    throw new InvalidOperationException("An event signal chain exceeded 256 deliveries.");

                Deliver(trigger, payload, battle, session);

                // Queued signals carry managed data, never an expiring native scope.
                battle = null;
                if (World.SessionId != session || !signals.TryDequeue(out var next))
                    break;

                (trigger, payload) = next;
            } while (true);
        }
        finally
        {
            signals.Clear();
            dispatching = false;
        }
    }

    private void Deliver(string trigger, object? payload, BattleWorld? battle, ulong session)
    {
        if (listeners.TryGetValue(trigger, out var group))
        {
            foreach (var instance in group.ToArray())
            {
                if (World.SessionId != session)
                    return;
                if (!instance.Attached || !instance.Enabled || instance.Running || instance.AwaitingChoice ||
                    (instance.Once && instance.ExecutionCount != 0))
                    continue;

                var context = new WorldEventContext(this, instance, trigger, payload, battle);
                instance.Running = true;

                try
                {
                    if (instance.CanExecute(context) && instance.Attached)
                    {
                        instance.Execute(context);
                        ++instance.ExecutionCount;
                    }
                }
                catch
                {
                    CancelOwnedPage(instance);
                    throw;
                }
                finally
                {
                    context.Expire();
                    instance.Running = false;
                }
            }
        }
    }

    public void DispatchBattle(BattleWorld battle)
    {
        if (battle.World != World || battle.CurrentEvent == null)
            throw new ArgumentException("An active battle callback in this world is required.", nameof(battle));

        string trigger = battle.CurrentEvent.Kind switch
        {
            ScriptEvent.BattleTurnStarted => WorldEventTriggers.BattleTurnStarted,
            ScriptEvent.BattleUnitActionEnded => WorldEventTriggers.BattleUnitActionEnded,
            ScriptEvent.BattleTurnEnded => WorldEventTriggers.BattleTurnEnded,
            _ => throw new ArgumentOutOfRangeException(nameof(battle))
        };

        if (dispatching)
        {
            // Native presentation can pump a nested game event. Deliver it
            // while its native scope is still alive; running handlers are skipped.
            Deliver(trigger, null, battle, World.SessionId);
            return;
        }

        Publish(trigger, battle: battle);
    }

    internal void Choose(WorldEvent source, string title, IReadOnlyList<UiRow> choices,
        Action<WorldEventContext, int>? completed, DialogKind kind = DialogKind.List,
        string caption = "항목을 선택해 주십시오", ushort sourceCityId = 0, Action<DialogComponent>? configure = null,
        bool owned = false)
    {
        if (source.AwaitingChoice)
            throw new InvalidOperationException("The event already has a pending choice.");

        ulong session = World.SessionId;
        var dialog = ui.Create($"Event:{source.Id}");
        dialog.OwnedByEvent = owned;
        int menuChoice = -1;

        if (owned && kind == DialogKind.List)
        {
            dialog.Selected = action => menuChoice = action;
        }
        else if (!owned)
        {
            dialog.Selected = dialog.Clicked = action =>
            {
                menuChoice = action;
                dialog.Close();
            };
        }

        dialog.Closing = (accepted, choice) =>
        {
            int result = kind == DialogKind.Form ? menuChoice : choice;
            if (owned && kind == DialogKind.List &&
                (menuChoice != choice || !choices.Any(row => row.Action == choice)))
                result = -1;

            // Closing runs before the native frame is popped. Opening its successor
            // is admitted only by Resume(owner=0), after native cleanup has finished.
            uiContinuations.Enqueue(() =>
            {
                if (owned)
                {
                    if (source.OwnedPage != dialog)
                        return;
                    source.OwnedPage = null;
                }

                source.AwaitingChoice = false;
                if (!source.Attached || !source.Enabled || World.SessionId != session || completed == null)
                    return;

                var context = new WorldEventContext(this, source, "ui.choice.completed", null, null);
                bool wasRunning = source.Running;
                if (owned)
                    source.Running = true;

                try
                {
                    completed(context, accepted ? result : -1);
                }
                catch
                {
                    CancelOwnedPage(source);
                    throw;
                }
                finally
                {
                    source.Running = wasRunning;
                    context.Expire();
                }
            });
        };

        source.AwaitingChoice = true;
        if (owned)
            source.OwnedPage = dialog;

        try
        {
            dialog.Show(kind, title, choices, caption: caption, sourceCityId: sourceCityId);
        }
        catch
        {
            source.AwaitingChoice = false;
            source.OwnedPage = null;
            ui.Discard(dialog.Owner);
            throw;
        }
        configure?.Invoke(dialog);
    }

    private (int Owner, WorldEvent Source, ulong Session, Action<WorldEventContext, bool> Finished)? scene;

    internal unsafe void PlayChronicleScene(WorldEvent source, int slot, IReadOnlyList<EventTalkLine> lines,
        ushort place,
        ushort music, Action<WorldEventContext, bool> completed)
    {
        ArgumentNullException.ThrowIfNull(completed);
        if (scene.HasValue || source.AwaitingChoice)
            throw new InvalidOperationException("An event presentation is already pending.");
        if ((uint)slot >= ChronicleEvents.Units) throw new ArgumentOutOfRangeException(nameof(slot));

        ArgumentNullException.ThrowIfNull(lines);
        if (lines.Count > 30) // 네이티브 max_scene_lines
            throw new ArgumentOutOfRangeException(nameof(lines));

        ushort[] payload = EventTalk.Encode(lines);
        int owner = Native.NewUiId();
        scene = (owner, source, World.SessionId, completed);
        source.AwaitingChoice = true;

        try
        {
            fixed (ushort* buffer = payload)
                Native.Call(Operation.PlayChronicleScene, (ulong)owner,
                    place | ((long)music << 16) | ((long)slot << 32),
                    buffer, checked((uint)(payload.Length * sizeof(ushort))));
        }
        catch
        {
            source.AwaitingChoice = false;
            scene = null;
            throw;
        }
    }

    internal unsafe void ShowChronicleResult(WorldEvent source, int slot, IReadOnlyList<string> lines,
        Action<WorldEventContext> completed)
    {
        ArgumentNullException.ThrowIfNull(completed);
        ArgumentNullException.ThrowIfNull(lines);
        if (scene.HasValue || source.AwaitingChoice)
            throw new InvalidOperationException("An event presentation is already pending.");
        if ((uint)slot >= ChronicleEvents.Units) throw new ArgumentOutOfRangeException(nameof(slot));
        if (lines.Count is < 1 or > 16 || lines.Any(line => string.IsNullOrEmpty(line) || line.Length > 279 ||
            line.Any(char.IsControl)))
            throw new ArgumentException("A result window takes 1 to 16 single lines of up to 279 characters.",
                nameof(lines));

        string payload = string.Concat(lines.Select(line => line + ' '));
        int owner = Native.NewUiId();
        scene = (owner, source, World.SessionId, (context, _) => completed(context));
        source.AwaitingChoice = true;

        try
        {
            fixed (char* buffer = payload)
                Native.Call(Operation.ShowChronicleResult, (ulong)owner, slot, buffer,
                    checked((uint)(payload.Length * sizeof(char))));
        }
        catch
        {
            source.AwaitingChoice = false;
            scene = null;
            throw;
        }
    }

    public bool DispatchUi(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.ChronicleSceneClosed)
        {
            if (scene is not { } request || request.Owner != owner)
                return false;

            scene = null;
            var source = request.Source;
            source.AwaitingChoice = false;
            if (source.Attached && source.Enabled && request.Session == World.SessionId)
            {
                var context = new WorldEventContext(this, source, "chronicle.scene.closed", null, null);
                ChronicleEvents.LastSceneAnswer = (value >> 1) - 1;
                try { request.Finished(context, (value & 1) != 0); }
                finally { context.Expire(); }
            }

            return true;
        }

        if (kind == ScriptEvent.CouncilRoomReady)
        {
            var pending = councilRoomReady;
            councilRoomReady = null;
            if (pending is { } request && request.Source.Attached && request.Source.Enabled &&
                World.SessionId == request.Session)
            {
                var context = new WorldEventContext(this, request.Source, "ui.council.ready", null, null);
                try
                {
                    request.Ready(context);
                }
                finally
                {
                    context.Expire();
                }
            }

            // 이 처리기가 장면을 연 것이 아니면 삼키지 않는다: 모드가 직접 연 장면(야간 평정)은 OnEvent 로 받는다.
            return pending != null;
        }

        if (kind == ScriptEvent.Resume && owner == 0 && uiContinuations.Count != 0)
        {
            int count = uiContinuations.Count;
            for (int index = 0; index < count && uiContinuations.TryDequeue(out var next); ++index)
            {
                try { next(); }
                catch (Exception error) { ModDispatch.Report("World event dialog continuation", error); }
            }

            return true;
        }

        if (!ui.ContainsOwner(owner))
            return false;

        ui.Dispatch(kind, owner, value);
        return true;
    }

    internal void Clear()
    {
        scene = null;
        councilRoomReady = null;
        signals.Clear();

        foreach (string id in events.Keys.ToArray())
        {
            try { Detach(id); }
            catch (Exception error) { ModDispatch.Report($"Detach world event {id}", error); }
        }

        ui.Dispose();
        uiContinuations.Clear();
    }
}
