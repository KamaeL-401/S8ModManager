using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using S8.Scripting;

internal static unsafe class WorldEventDialogChecks
{
    private static int owner, closes, closeOwner;
    private static long closeStatus;
    private static bool rejectShow;
    private static DialogKind kind;
    private static int padding;
    private static string title = "", body = "", caption = "";
    private static Action? pumpUi;
    private const ulong ChronicleSession = 904;

    private sealed class ChronicleMod : ScriptMod
    {
        public List<int> LegacySlots { get; } = [];
        protected override void OnLoad() { }

        protected override void OnEvent(ScriptEvent kind, int owner, int value)
        {
            if (kind == ScriptEvent.ChronicleEventRun)
                LegacySlots.Add(owner);
        }
    }

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    private static long Invoke(int operation, ulong target, long argument, void* data, uint bytes)
    {
        switch ((Operation)operation)
        {
            case Operation.GetWorldContext:
                *(ulong*)data = ChronicleSession;
                ((ushort*)data)[4] = ushort.MaxValue;
                return 0;
            case Operation.ShowOfficerDialogue:
                try
                {
                    pumpUi?.Invoke();
                    return 1;
                }
                catch { return (long)ConnectionStatus.ScriptFailure; }
            case Operation.NewUiId:
                return ++owner;

            case Operation.ShowDialog:
                if (rejectShow)
                    return (long)ConnectionStatus.InvalidBinding;

                var spec = (DialogSpec*)data;
                kind = spec->Kind;
                padding = spec->Padding;
                title = new string(spec->Title);
                caption = new string(spec->Caption);
                body = new string(spec->Rows[0].Text);
                return 0;

            case Operation.CloseDialog:
                ++closes;
                closeOwner = checked((int)target);
                closeStatus = argument;
                return 0;
            default:
                return 0;
        }
    }

    public static int Run()
    {
        int checks = 0;
        void Check(bool condition, string description)
        {
            if (!condition)
                throw new Exception(description);
            ++checks;
        }

        var api = new NativeApi {
            Version = NativeContract.Version, Size = (uint)sizeof(NativeApi),
            Connection = new EngineConnection { Capabilities = NativeCapability.Ui | NativeCapability.GameData },
            Invoke = &Invoke
        };

        nint previous = Native.Enter(&api);
        try
        {
            using var world = new GameWorld();
            world.BeginSession(119);
            var events = world.Events;
            List<int> results = [];
            UiRow[] rows = [new(0, "A", ""), new(51, "B", "")];

            var story = events.Attach(new ScriptedWorldEvent("staged", "start", _ => true, context =>
                context.ChooseConfirmed("Decision", rows, (returned, choice) =>
                {
                    results.Add(choice);
                    if (choice >= 0)
                        returned.ShowMessage("Speaker", "This is the line.", (fresh, accepted) =>
                        {
                            if (fresh.Battle != null)
                                throw new Exception("A continuation must not retain its battle scope.");
                            results.Add(accepted ? 1 : -1);
                        });
                }, "Pick a row")));
            int closureCount = closes;
            events.Signal("start");
            int list = owner;
            Check(kind == DialogKind.List && padding == 256 && caption == "Pick a row", "Explicit-confirm list flags");
            events.DispatchUi(ScriptEvent.RowHovered, list, 51);
            events.DispatchUi(ScriptEvent.Click, list, 51);
            events.DispatchUi(ScriptEvent.Select, list, 0);
            events.DispatchUi(ScriptEvent.Select, list, 51);
            Check(closes == closureCount && story.AwaitingChoice && results.Count == 0,
                "Selections keep the list open");
            events.DispatchUi(ScriptEvent.Closing, list, 51);
            events.DispatchUi(ScriptEvent.Resume, list, 0);
            events.Signal("start");
            Check(results.Count == 0 && story.ExecutionCount == 1, "A pending close cannot advance or restart");
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(results.SequenceEqual([51]) && owner != list && kind == DialogKind.Message &&
                title == "Speaker" && body == "This is the line." && padding == 256,
                "Confirmed choice opens native message after pop");

            int message = owner;
            events.DispatchUi(ScriptEvent.Closing, message, 0);
            Check(results.Count == 1, "Message confirmation waits for pop");
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(results.SequenceEqual([51, 1]) && !story.AwaitingChoice, "Exactly one accepted message callback");

            events.Signal("start");
            events.DispatchUi(ScriptEvent.Closing, owner, 0);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(results[^1] == -1 && !story.AwaitingChoice, "Unselected positive close never selects action zero");
            events.Signal("start");
            events.DispatchUi(ScriptEvent.Select, owner, 51);
            events.DispatchUi(ScriptEvent.Closing, owner, -1);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(results[^1] == -1 && !story.AwaitingChoice, "Back discards a provisional selection");
            events.Signal("start");
            events.DispatchUi(ScriptEvent.Select, owner, 0);
            events.DispatchUi(ScriptEvent.Closing, owner, 0);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            events.DispatchUi(ScriptEvent.Closing, owner, -1);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(results[^2] == 0 && results[^1] == -1, "Selected zero is valid and message back returns false");

            rejectShow = true;
            bool failed = false;

            try { events.Signal("start"); }
            catch (EngineCallException) { failed = true; }
            finally { rejectShow = false; }

            Check(failed && !story.AwaitingChoice && !events.DispatchUi(ScriptEvent.Select, owner, 0),
                "Rejected page creation leaves no blocked event or registered owner");
            events.Signal("start");
            int beforeDetach = results.Count;
            int detached = owner;
            events.Detach(story.Id);
            Check(closeStatus == -1 && closeOwner == detached && !story.AwaitingChoice &&
                !events.DispatchUi(ScriptEvent.Closing, detached, 0), "Detach cancels precisely the event's page");
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(results.Count == beforeDetach, "A detached page has no continuation");

            var legacy = events.Attach(new ScriptedWorldEvent("legacy", "old", _ => true, context =>
                context.Choose("Legacy", rows, (_, result) => results.Add(result))));
            events.Signal("old");
            closureCount = closes;
            events.DispatchUi(ScriptEvent.Select, owner, 51);
            Check(padding == 0 && closes == closureCount + 1 && closeStatus == 1, "Legacy Choose closes on selection");
            events.DispatchUi(ScriptEvent.Closing, owner, 51);
            world.BeginSession(120);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(!legacy.AwaitingChoice && results.Count == beforeDetach,
                "Loading a save invalidates queued callbacks");

            bool rejectedContinuationRan = false, otherContinuationRan = false;
            var throwing = events.Attach(new ScriptedWorldEvent("throw", "throw", _ => true, context =>
                context.ShowMessage("First", "Body", (next, _) =>
                {
                    next.Signal("throw");
                    next.ShowMessage("Next", "Body", (_, _) => rejectedContinuationRan = true);
                    throw new InvalidOperationException("Synthetic continuation failure");
                })));
            var other = events.Attach(new ScriptedWorldEvent("separate", "separate", _ => true, context =>
                context.ShowMessage("Other", "Body", (_, _) => otherContinuationRan = true)));
            events.Signal("throw");
            events.DispatchUi(ScriptEvent.Closing, owner, 0);
            events.Signal("separate");
            events.DispatchUi(ScriptEvent.Closing, owner, 0);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
            Check(!throwing.AwaitingChoice && throwing.ExecutionCount == 1 && !other.AwaitingChoice &&
                otherContinuationRan &&
                closeStatus == -1 && closeOwner == owner,
                "Failure cancels a partially opened successor and releases other callbacks");
            Check(!events.DispatchUi(ScriptEvent.Closing, owner, 0) && !rejectedContinuationRan,
                "Broken continuation cannot advance the cancelled successor");

            var opening = events.Attach(new ScriptedWorldEvent("bad-execute", "bad-execute", _ => true, context =>
            {
                context.ShowMessage("Page", "Body", (_, _) => rejectedContinuationRan = true);
                throw new InvalidOperationException("Synthetic event failure");
            }));
            try { events.Signal("bad-execute"); }
            catch (InvalidOperationException) { }
            Check(!opening.AwaitingChoice && closeOwner == owner && !events.DispatchUi(ScriptEvent.Closing, owner, 0),
                "A failing event releases even its first page");

            events.Signal("separate");
            int priorSessionOwner = owner;
            world.BeginSession(121);
            Check(!other.AwaitingChoice && closeOwner == priorSessionOwner &&
                !events.DispatchUi(ScriptEvent.Closing, priorSessionOwner, 0),
                "A new session dismisses an open owned page");

            using var mod = new ChronicleMod();
            IScriptModule module = mod;
            module.Initialize(new ModContext("chronicle-nesting", AppContext.BaseDirectory));
            mod.World.BeginSession(ChronicleSession);

            List<string> order = [];
            mod.World.Events.Attach(new ScriptedWorldEvent("slot.one", WorldEventTriggers.ChronicleRun(1),
                _ => true, context =>
            {
                order.Add("chronicle");
                context.ShowMessage("Chronicle", "Nested line", (_, _) => order.Add("dismissed"));
            }));
            mod.World.Events.Attach(new ScriptedWorldEvent("outer", "outer", _ => true, context =>
            {
                order.Add("before dialogue");
                EventEffects.Say(context, 7, "Outer line");
                order.Add("after dialogue");
            }));

            // The synchronous game presentation pumps an unrelated legacy slot and then the subscribed slot.
            // Only the nested UI callback owns the phase in which the new chronicle page may open.
            pumpUi = () =>
            {
                module.Dispatch(ScriptEvent.ChronicleEventRun, 2, 0);
                module.Dispatch(ScriptEvent.ChronicleEventRun, 1, 0);
            };

            try { mod.World.Events.Signal("outer"); }
            finally { pumpUi = null; }
            Check(order.SequenceEqual(["before dialogue", "chronicle", "after dialogue"]) &&
                kind == DialogKind.Message && title == "Chronicle",
                "Subscribed slot opens during the nested game UI callback");
            Check(mod.LegacySlots.SequenceEqual([2]),
                "Only unsubscribed slots reach the mod's original OnEvent handler");
            module.Dispatch(ScriptEvent.Closing, owner, 0);
            module.Dispatch(ScriptEvent.Resume, 0, 0);
            Check(order.SequenceEqual(["before dialogue", "chronicle", "after dialogue", "dismissed"]),
                "The nested chronicle continues exactly once after its own page pops");

            return checks;
        }
        finally { Native.Leave(previous); }
    }
}
