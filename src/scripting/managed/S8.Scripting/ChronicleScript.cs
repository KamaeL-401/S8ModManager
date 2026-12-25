namespace S8.Scripting;

/// <summary>A native scene or decision in a sequential C# chronicle script.</summary>
public abstract class ChronicleStep
{
    private protected ChronicleStep() { }
    internal abstract void Open(WorldEventContext context, int slot, Action<WorldEventContext> resume);
    // 뒤가 비쳐 보이는 단계(일람, 결과창)인가. 그러면 각본의 Backdrop 그림을 뒤에 깐다.
    internal virtual bool ShowsBackdrop => false;
}

public readonly record struct ChronicleSpeech
{
    internal ChronicleSpeech(bool left, string text) => (Left, Text) = (left, text);
    internal bool Left { get; }
    internal string Text { get; }
}

/// <summary>The cast and setting shared by a batch of lines. Each Play opens one EventView.</summary>
public sealed class ChronicleStage(ChronicleBackground background, ChronicleMusic music, SceneActor left,
    SceneActor right)
{
    public ChronicleSpeech Left(string text) => new(true, text);
    public ChronicleSpeech Right(string text) => new(false, text);

    /// <summary>질문·갈래 같은 제어 줄을 섞은 장면. 줄은 EventTalkLine 그대로(왼쪽·오른쪽 인물은 이 무대의 것으로 바꾼다).</summary>
    public ChronicleScene PlayLines(IReadOnlyList<EventTalkLine> lines)
    {
        ArgumentNullException.ThrowIfNull(lines);
        return new(background, music,
            lines.Select(line => line.Control is EventTalkControl.Narration or EventTalkControl.SoloCenter ? line
                : line with { Left = left.Id, Right = right.Id }).ToArray());
    }

    /// <summary>before 대사 뒤 rival 과 단기접전을 열고, 이기면 won, 지면 lost 대사를 잇는다(ChronicleDuel).</summary>
    public ChronicleDuel Duel(ushort rival, ChronicleSpeech[] before, ChronicleSpeech[] won, ChronicleSpeech[] lost)
    {
        EventTalkLine[] Lines(ChronicleSpeech[] speech) =>
            speech.Select(line => new EventTalkLine(left.Id, right.Id, line.Left, line.Text)).ToArray();
        return new(rival, background.Place, music.Cue, Lines(before), Lines(won), Lines(lost));
    }

    public ChronicleScene Play(params ChronicleSpeech[] lines)
    {
        ArgumentNullException.ThrowIfNull(lines);
        if (lines.Length is < 1 or > 10)
            throw new ArgumentOutOfRangeException(nameof(lines), "One scene supports one to ten lines.");
        return new(background, music,
            lines.Select(line => new EventTalkLine(left.Id, right.Id, line.Left, line.Text)).ToArray());
    }
}

public sealed class ChronicleScene : ChronicleStep
{
    private readonly ChronicleBackground background;
    private readonly ChronicleMusic music;
    private readonly EventTalkLine[] lines;

    internal ChronicleScene(ChronicleBackground background, ChronicleMusic music, EventTalkLine[] lines) =>
        (this.background, this.music, this.lines) = (background, music, lines);

    /// <summary>After yielding this scene, whether EventView requested every line of text. False when the player
    /// skipped it, or when the script was already skipping and the scene was not opened at all.</summary>
    public bool AllLinesShown { get; private set; }

    /// <summary>장면 안 두 단추 질문(EventTalkLine.Question)의 답: 0 첫째, 1 둘째, 질문이 없거나 건너뛰면 -1.</summary>
    public int Answer { get; private set; } = -1;

    internal override void Open(WorldEventContext context, int slot, Action<WorldEventContext> resume) =>
        context.PlayChronicleScene(slot, lines, background.Place, music.Cue, (next, read) =>
        {
            AllLinesShown = read;
            Answer = ChronicleEvents.LastSceneAnswer;
            resume(next);
        });
}

/// <summary>The game's result window, as stock chronicle events show after their scenes. Yield it after
/// the reward is saved; each line is one result (ChronicleText.Format colours are honoured).</summary>
public sealed class ChronicleResult : ChronicleStep
{
    private readonly string[] lines;

    public ChronicleResult(params string[] lines)
    {
        ArgumentNullException.ThrowIfNull(lines);
        if (lines.Length is < 1 or > 16)
            throw new ArgumentOutOfRangeException(nameof(lines), "A result window supports one to sixteen lines.");
        this.lines = lines.ToArray();
    }

    internal override bool ShowsBackdrop => true;

    internal override void Open(WorldEventContext context, int slot, Action<WorldEventContext> resume) =>
        context.ShowChronicleResult(slot, lines, resume);
}

/// <summary>원작 「무예의 여인·승」(장면 36)처럼 대사 → 단기접전(장면 명령 800) → 이긴 대사나 진 대사를 한 번에 잇는다.
/// 대결은 게임 작업 안에서만 열리므로 연의전 「실행」 직후의 첫 단계로 내야 한다. 대사는 원작 사건 대화(PlayWaiting)로 띄운다.
/// 무승부는 Lost 로 둔다. 열지 못하면 Failed 이고 NativeCode 에 까닭이 남는다(10 작업 없음, 11 장면기 없음, 12 안 열림, 20 대사 못 띄움).</summary>
public sealed class ChronicleDuel : ChronicleStep
{
    private readonly ushort rival, place, music;
    private readonly EventTalkLine[] before, won, lost;

    internal ChronicleDuel(ushort rival, ushort place, ushort music, EventTalkLine[] before, EventTalkLine[] won,
        EventTalkLine[] lost) =>
        (this.rival, this.place, this.music, this.before, this.won, this.lost) =
        (rival, place, music, before, won, lost);

    public PracticeResult Result { get; private set; } = PracticeResult.Failed;
    public long NativeCode { get; private set; }

    internal override void Open(WorldEventContext context, int slot, Action<WorldEventContext> resume)
    {
        ushort title = ChronicleEvents.EventId(slot); // 연의전 사건 번호(제목 띠)
        bool Talk(EventTalkLine[] lines, bool keep, bool continued)
        {
            try { return EventTalk.PlayWaiting(lines, title, place, music, keep, continued); }
            catch (EngineCallException) { return false; }
        }

        if (before.Length == 0 || !Talk(before, keep: true, continued: false))
            NativeCode = 20;
        else
        {
            NativeCode = Practice.SceneDuel(rival);
            Result = NativeCode switch { 1 => PracticeResult.Won, 2 or 3 => PracticeResult.Lost,
                _ => PracticeResult.Failed };
            var tail = Result == PracticeResult.Won ? won : Result == PracticeResult.Lost ? lost : [];
            if (tail.Length == 0 || !Talk(tail, keep: false, continued: true))
                Practice.SceneDuel(0); // 이어 둔 사건 화면을 닫는다
        }
        resume(context);
    }
}

public sealed record ChronicleOption<T>(T Value, string Label, string Description);

/// <summary>Yield this step, then read the confirmed value with TryGetSelection.</summary>
public sealed class ChronicleChoice<T>(string title, IEnumerable<ChronicleOption<T>> options,
    string caption) : ChronicleStep
{
    private readonly ChronicleOption<T>[] options = options.ToArray();
    private int selection = -1;

    public bool TryGetSelection(out T value)
    {
        bool chosen = (uint)selection < options.Length;
        value = chosen ? options[selection].Value : default!;
        return chosen;
    }

    internal override bool ShowsBackdrop => true;

    internal override void Open(WorldEventContext context, int slot, Action<WorldEventContext> resume)
    {
        var rows = options.Select((option, i) => new UiRow(i, option.Label, option.Description)).ToArray();
        context.ChooseConfirmed(title, rows, (next, picked) =>
        {
            selection = picked;
            resume(next);
        }, caption);
    }
}

/// <summary>Attach a fresh instance in WorldSetup.Configure. Slots 0..56 are shared by managed mods; each slot is one
/// chronicle group holding up to four stages (events), listed in stage order like the original marriage chronicles.
/// Run is a C# iterator: yield scenes and choices; ordinary C# performs branching and applies effects.</summary>
public abstract class ChronicleScript(string id, int slot, int stage = 0)
    : WorldEvent(id, WorldEventTriggers.ChronicleRun(ChronicleEvents.Unit(slot, stage)))
{
    private static readonly ChronicleScript?[] claims = new ChronicleScript?[ChronicleEvents.Units];
    private IEnumerator<ChronicleStep>? program;
    private GameCanvas? backdrop;
    // 건너뛰기(원작 연의전과 같다). 선택 일람과 결과창은 늘 연다.
    // - 확인창의 「결과」로 실행했으면 끝까지 대화 장면을 열지 않는다(resultOnly).
    // - 대화 중에 건너뛰었으면(장면의 줄을 다 보지 않음) 다음 선택 일람까지만 대화를 열지 않는다(toChoice).
    //   선택 뒤의 대화는 다시 보이고, 거기서 또 건너뛰면 그다음 선택(없으면 결과창)까지 건너뛴다.
    private bool resultOnly, toChoice;
    // 단위(칸 × 4 + 단계). 아래의 칸 API 와 장면 호출이 모두 이 값을 쓴다.
    public int Slot { get; } = ChronicleEvents.Unit(slot, stage);

    protected abstract ChronicleDefinition Describe(GameWorld world);

    /// <summary>Read the event's durable completion state, normally from the same saved value as its result.</summary>
    protected abstract bool IsComplete(GameWorld world);
    protected abstract IEnumerable<ChronicleStep> Run(GameWorld world);

    /// <summary>A 1920x1080 picture (g1t bytes) shown behind this script's choice lists and result window,
    /// from the first of them until the script ends. The default is the SDK's own picture
    /// (scripts\chronicle-backdrop.g1t, the construction screen's landscape). Empty leaves the city view.</summary>
    protected virtual ReadOnlyMemory<byte> Backdrop => DefaultBackdrop.Value;

    private static readonly Lazy<ReadOnlyMemory<byte>> DefaultBackdrop = new(() =>
    {
        string path = Path.Combine(AppContext.BaseDirectory, "scripts", "chronicle-backdrop.g1t");
        try { return File.Exists(path) ? File.ReadAllBytes(path) : default(ReadOnlyMemory<byte>); }
        catch (IOException) { return default; }
    });

    public sealed override void OnAttached()
    {
        lock (claims)
        {
            if (claims[Slot] is { } other)
                throw new InvalidOperationException($"Chronicle slot {Slot} is already claimed by {other.Id}.");
            claims[Slot] = this;
        }

        World!.MonthChanged += OnMonth;
        World.CouncilEntered += OnCouncil;
        World.ProtagonistChanged += OnProtagonist;
        Refresh();
    }

    private void OnMonth(MonthChangedInfo _) => Refresh();
    private void OnCouncil(CouncilEnteredInfo _) => Refresh();
    private void OnProtagonist(GameObject? _) => Refresh();

    /// <summary>Republish after a mod-specific condition changes. Month, protagonist and council changes refresh automatically.</summary>
    public void Refresh()
    {
        if (!Attached || World is not { SessionId: > 0 } world)
            return;

        bool complete = IsComplete(world);
        var definition = Describe(world);
        if (program is null && !complete && ChronicleEvents.IsDone(Slot))
            ChronicleEvents.Rearm(Slot);
        if (!ChronicleEvents.Set(Slot, definition, program is null && !complete))
            throw new InvalidOperationException($"Invalid chronicle definition for {Id}.");
    }

    public sealed override void Execute(WorldEventContext context)
    {
        var world = context.World;
        bool asResult = ChronicleEvents.TakeResultOnly(Slot);
        if (program is not null || IsComplete(world))
            return;

        var definition = Describe(world);
        if (definition.Conditions?.Any(c => !c.Met) == true || PastDeadline(world, definition.Deadline))
        {
            Refresh();
            return;
        }

        try
        {
            program = Run(world).GetEnumerator();
            (resultOnly, toChoice) = (asResult, false);
        }
        catch
        {
            Refresh();
            throw;
        }
        // The chronicle screen would return to its list in the gaps between queued steps. Hold it until Finish.
        ChronicleEvents.Hold(Slot, true);

        Advance(context);
    }

    private static bool PastDeadline(GameWorld world, GameDate? deadline) =>
        deadline is { } end && world.Date is { } now &&
        (now.Year > end.Year || now.Year == end.Year && now.Month > end.Month);

    private void Advance(WorldEventContext context)
    {
        if (program is not { } current)
            return;
        try
        {
            if (current.Current is ChronicleScene { AllLinesShown: false })
                toChoice = true;
            bool more;
            while ((more = current.MoveNext()) && (resultOnly || toChoice) && current.Current is ChronicleScene) { }
            if (more)
            {
                if (current.Current is not ChronicleScene)
                    toChoice = false; // 선택 일람(또는 결과창)에 닿았다
                if (current.Current.ShowsBackdrop && backdrop is null && Backdrop is { Length: > 0 } picture)
                {
                    var view = new GameCanvas();
                    if (view.OpenBackdrop())
                    {
                        backdrop = view;
                        view.Image(view.LoadImage(picture.Span), 0, 0, 1920, 1080);
                    }
                }

                current.Current.Open(context, Slot, Advance);
                return;
            }
        }
        catch
        {
            Finish();
            throw;
        }
        Finish();
    }

    private void Finish()
    {
        var current = program;
        program = null;
        (resultOnly, toChoice) = (false, false);

        try { current?.Dispose(); }
        finally
        {
            var view = backdrop;
            backdrop = null;
            try { view?.Close(); }
            catch (EngineCallException) { } // 판이 끝나면 화면도 이미 없다
            if (current is not null)
                ChronicleEvents.Hold(Slot, false);
            Refresh();
        }
    }

    public sealed override void OnDetached()
    {
        lock (claims)
        {
            if (claims[Slot] != this) return;
            try
            {
                World!.MonthChanged -= OnMonth;
                World.CouncilEntered -= OnCouncil;
                World.ProtagonistChanged -= OnProtagonist;
                try { Finish(); }
                finally { ChronicleEvents.Clear(Slot); }
            }
            finally { claims[Slot] = null; }
        }
    }
}
