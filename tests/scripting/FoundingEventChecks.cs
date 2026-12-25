using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Text.Json;
using S8.Scripting;
using S8.Titles;

internal static unsafe class FoundingEventChecks
{
    private static readonly int SampleUnit = ChronicleEvents.Unit(1);
    private const DialogKind Scene = (DialogKind)99;
    private sealed record Page(int Owner, DialogKind Kind, string Title, string[] Labels, string Body,
        long Setting = 0);

    private static readonly List<Page> pages = [];
    private static byte[] saved = [];
    private static int nextOwner, grants, rearms, rawTalkCalls, rejectedPages;
    private static bool inForce, done, rejectNextPage, sawProtagonistRegistration, sawResultPreview;
    private static bool sampleDone, sampleListed, held;
    private static GameWorld? live;

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    private static long Invoke(int op, ulong target, long argument, void* data, uint bytes)
    {
        switch ((Operation)op)
        {
            case Operation.GetWorldContext:
                // 게임처럼 지금 판을 그대로 알려 준다. 0 을 돌려주면 도시를 찾는 코드가 판이 끝난 줄 안다.
                if (data != null && bytes >= 16 && live is { SessionId: not 0 } current)
                {
                    *(ulong*)data = current.SessionId;
                    ((ushort*)data)[4] = 254;
                }

                return 0;

            case Operation.NewUiId:
                return ++nextOwner;
            case Operation.ResolveOfficer:
                *(WorldEntityBinding*)data =
                    new() { Id = (ushort)target, Memory = new MemoryReference(1, (ulong)argument) };
                return 1;
            case Operation.ReadOfficerName:
                (target == 663 ? "장료" : "고순").AsSpan().CopyTo(new Span<char>(data, (int)bytes / 2));
                return 2;
            case Operation.ReadOfficerAffiliation:
                *(AffiliationRecord*)data = new() { Flags = (byte)(inForce ? 1 : 0), Force = 1 };
                return 0;
            case Operation.ReadWorldSaveData:
                if (data == null)
                    return saved.Length;

                saved.CopyTo(new Span<byte>(data, (int)bytes));
                return 0;
            case Operation.StageWorldSaveData:
                saved = new ReadOnlySpan<byte>(data, (int)bytes).ToArray();
                ++grants;
                return 0;
            case Operation.ReadChronicleEventDone:
                return (target == (ulong)SampleUnit ? sampleDone : done) ? 1 : 0;
            case Operation.SetChronicleEvent:
                if (target == (ulong)SampleUnit) sampleListed = bytes > 0;
                if (target == 0 && (argument & 2) != 0 && data != null && bytes >= 12)
                {
                    var header = (ushort*)data;
                    sawProtagonistRegistration = header[1] == 254 && header[2] == 0 && header[3] == 0 &&
                        header[4] == 0 && header[5] == 0 &&
                        (ChronicleKind)((argument >> 8) & 255) == ChronicleKind.Goal;
                    string[] text = new string((char*)data + 6, 0, (int)(bytes / 2) - 6).Split('\0');
                    sawResultPreview |= (argument & 12) == 12 &&
                        text is ["전투단 창설", "직속 전투단 창설", "선택한 직속 전투단 하나를 ^0C★1^00로 창설한다.",
                        "\u0001주인공이 세력에 소속되어 있다", "", "^0C직속 전투단^00을 아직 창설하지 않았다", ""];
                }

                return 0;

            case Operation.RearmChronicleEvent:
                if (target == (ulong)SampleUnit)
                {
                    sampleDone = false;
                    return 0;
                }

                ++rearms;
                done = false;
                return 0;

            case Operation.HoldChronicleScreen:
                held = argument != 0;
                return 0;
            case Operation.ShowChronicleResult:
                pages.Add(new((int)target, Scene, "결과", [],
                    new string(new ReadOnlySpan<char>(data, (int)bytes / sizeof(char))).TrimEnd('\0')
                    .Replace('\0', '\n')));
                return 0;
            case Operation.PlayChronicleScene:
                if (rejectNextPage)
                {
                    rejectNextPage = false;
                    ++rejectedPages;
                    return (int)ConnectionStatus.RuntimeUnavailable;
                }

                var words = new ReadOnlySpan<ushort>(data, checked((int)bytes / 2));
                var speakers = new List<string>();
                var texts = new List<string>();
                if (argument >> 32 == SampleUnit && (uint)argument != (6 | (21U << 16)))
                    return (int)ConnectionStatus.InvalidApi;

                while (!words.IsEmpty)
                {
                    if (words.Length < 6 || words[0] is not (9051 or 5014) || words[1] is not (5014 or 5017) ||
                        words[2] is not (1 or 3) || words[3] != words[words[2] == 1 ? 0 : 1] ||
                        words.Length < 6 + words[5]) return (int)ConnectionStatus.InvalidApi;

                    speakers.Add(words[3] switch { 5014 => "문관", 5017 => "병사", _ => "주인공" });
                    texts.Add(new string(MemoryMarshal.Cast<ushort, char>(words.Slice(6, words[5]))));
                    words = words[(6 + words[5])..];
                }

                pages.Add(new((int)target, Scene, "", speakers.ToArray(), string.Join("\n", texts), argument));
                return 0;

            case Operation.ShowDialog:
                if (rejectNextPage)
                {
                    rejectNextPage = false;
                    ++rejectedPages;
                    return (int)ConnectionStatus.RuntimeUnavailable;
                }

                var spec = *(DialogSpec*)data;
                var labels = new string[spec.Count];
                for (int row = 0; row < spec.Count; ++row)
                    labels[row] = new string(spec.Rows[row].Label);
                string body = spec.Count == 1 ? new string(spec.Rows[0].Text) : new string(spec.Caption);
                pages.Add(new(spec.Owner, spec.Kind, new string(spec.Title), labels, body));
                return 0;

            case Operation.ShowOfficerDialogue:
            case Operation.PlayEventTalk:
                ++rawTalkCalls;
                return (int)ConnectionStatus.InvalidApi;
            default:
                return 0;
        }
    }

    public static int Run()
    {
        int checks = 0;
        void Check(bool value, string note)
        {
            if (!value)
                throw new Exception(note);
            ++checks;
        }

        const BindingFlags hidden = BindingFlags.Instance | BindingFlags.NonPublic;
        var mod = new TitleMod();
        var type = typeof(TitleMod);
        var context = new ModContext(AppContext.BaseDirectory, AppContext.BaseDirectory);
        using var application = new GameApplication(context, typeof(int).Assembly);
        typeof(ScriptMod).GetField("application", hidden)!.SetValue(mod, application);
        typeof(ScriptMod).GetProperty(nameof(mod.Context))!.SetValue(mod, context);
        using var textures = new TitleTextures(context.ModDirectory);
        type.GetField("textures", hidden)!.SetValue(mod, textures);

        var story = type.GetField("battleGroupStory", hidden)!;
        story.SetValue(mod,
            JsonSerializer.Deserialize(
                File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "battle-group-story.json")),
            story.FieldType, new JsonSerializerOptions(JsonSerializerDefaults.Web)));
        type.GetField("battleGroupTable", hidden)!.SetValue(mod,
            BattleGroupTable.Load(Path.Combine(AppContext.BaseDirectory, "battle-groups.json")));
        var register = type.GetMethod("RegisterProtagonistBattleGroupEvent", hidden)!.CreateDelegate<Action>(mod);
        var unregister = type.GetMethod("UnregisterProtagonistBattleGroupEvent", hidden)!.CreateDelegate<Action>(mod);
        var world = application.World;
        live = world;

        var events = world.Events;
        void Start()
        {
            done = true;
            Check(events.DispatchChronicleRun(0, resultOnly: false), "No session listener for founding slot 0.");
        }

        void Close(int value)
        {
            int count = pages.Count;
            int owner = pages[^1].Owner;
            if (pages[^1].Kind == Scene)
            {
                events.DispatchUi(ScriptEvent.ChronicleSceneClosed, owner, value < 0 ? 0 : 1);
                return;
            }

            events.DispatchUi(ScriptEvent.Closing, owner, value);
            Check(pages.Count == count, "Story tried to post the successor during Closing.");
            events.DispatchUi(ScriptEvent.Closed, owner, value);
            events.DispatchUi(ScriptEvent.Resume, 0, 0);
        }

        void ReadIntro(string exclusive = "함진영")
        {
            Check(pages[^1].Setting == (60 | (20L << 16)) && pages[^1].Body.Contains("^0C군기^00를") &&
                pages[^1].Labels.SequenceEqual(new[] { "문관", "주인공", "문관", "주인공" }), "Missing gate scene.");
            Close(0);
            Check(pages[^1].Setting == (20 | (21L << 16)) &&
                pages[^1].Labels.SequenceEqual(new[] { "병사", "주인공", "병사", "주인공" }),
                "Missing camp testimony.");
            Close(0);
            Check(pages[^1].Kind == DialogKind.List &&
                pages[^1].Body.Contains("^0D창설한 뒤에는 바꿀 수 없습니다^00.") &&
                pages[^1].Labels.SequenceEqual(new[] { exclusive, "무난영", "호분위",
                    "사사영", "돌기영", "누선영", "막부 참군" }),
                "The protagonist's candidate list changed.");
        }

        pages.Clear();
        saved = [];
        grants = rearms = rawTalkCalls = rejectedPages = 0;
        nextOwner = 4200;
        inForce = true;
        done = rejectNextPage = sawProtagonistRegistration = sawResultPreview = false;

        NativeApi api = new() { Size = (uint)sizeof(NativeApi), Version = NativeContract.Version,
            Connection = new() { Capabilities = NativeCapability.Ui | NativeCapability.GameData }, Invoke = &Invoke };
        nint previous = Native.Enter(&api);

        try
        {
            register();
            world.BeginSession(100, 254);
            Check(!events.DispatchChronicleRun(501, false) && !events.DispatchChronicleRun(SampleUnit, false) &&
                pages.Count == 0,
                "An unclaimed slot must remain available to other event handlers.");
            rejectNextPage = true;

            bool openFailed = false;
            try { Start(); }
            catch (EngineCallException) { openFailed = true; }
            Check(openFailed && !done && grants == 0, "An intro that fails to open must release the event and rearm.");
            int beforeCancel = rearms;
            Start();
            Close(-1);
            Check(pages[^1].Kind == DialogKind.List && grants == 0, "Skipping the intro must still open the selector.");
            Close(-1);
            Check(rearms == beforeCancel + 1 && grants == 0,
                "Cancelling after skipping the intro must rearm without granting.");

            Start();
            ReadIntro();
            events.DispatchUi(ScriptEvent.Select, pages[^1].Owner, 0);
            Check(grants == 0, "Highlighting a row must not grant a battle group.");
            inForce = false;
            Close(0);
            Check(rearms == beforeCancel + 2 && grants == 0, "Losing eligibility before confirmation must rearm.");
            inForce = true;

            Start();
            ReadIntro();
            Close(-1);
            Check(rearms == beforeCancel + 3 && grants == 0, "Cancelling the selector must rearm.");

            Start();
            int abandonedOwner = pages[^1].Owner;

            world.BeginSession(101, 254);
            Check(rearms == beforeCancel + 4 && !done,
                "Loading an interrupted event must reset its orphaned native completion.");
            int afterLoad = rearms;
            int count = pages.Count;
            events.DispatchUi(ScriptEvent.ChronicleSceneClosed, abandonedOwner, 1);
            Check(pages.Count == count && grants == 0, "A closed session's continuation cannot advance a new session.");

            Start();
            ReadIntro();
            events.DispatchUi(ScriptEvent.Select, pages[^1].Owner, 1);
            Close(1);
            Check(grants == 1 &&
                world.SaveData.Get<BattleGroupState>("battle-groups") is { ProtagonistKey: "wunan",
                    ProtagonistLevel: 1 },
                "A confirmed choice must stage exactly the selected ★1 group.");
            Check(sawProtagonistRegistration, "Slot 0 must register the current protagonist and no deadline.");
            Check(sawResultPreview, "Slot 0 must publish its ★1 result in the typed result preview field.");
            Check(pages[^1].Setting == (17 | (21L << 16)) && pages[^1].Body.Contains("사다리"),
                $"Wrong archer rehearsal: {pages[^1]}");
            Close(0);
            Check(pages[^1].Setting == (28 | (21L << 16)) &&
                pages[^1].Labels.SequenceEqual(new[] { "문관", "병사", "문관" }), "Missing flag-sewing epilogue.");
            Check(pages[^1].Body.Contains("「^0B무난영^00」") && !pages[^1].Body.Contains("{group}"),
                "The final line must name the awarded group.");
            Close(0);
            Check(held && pages[^1].Title == "결과" && pages[^1].Body == "직속 전투단 「^0B무난영^00」(★1)을 창설했다.",
                "The story must end on the result window while the chronicle screen is held.");
            Close(0);
            Check(!held, "Finishing the story must release the chronicle screen.");
            count = pages.Count;
            Start();
            Check(grants == 1 && pages.Count == count && rearms == afterLoad && rawTalkCalls == 0,
                "The completed story must stay complete without invoking the original cutscene player.");
            world.EndSession();
            saved = [];
            world.BeginSession(102, 254);
            Check(rearms == afterLoad + 1 && !done,
                "An old completion bit without a saved group must be repaired at registration.");
            afterLoad = rearms;
            Start();
            ReadIntro();
            events.DispatchUi(ScriptEvent.Select, pages[^1].Owner, 2);
            rejectNextPage = true;
            Close(2); // The event runtime reports callback failures after releasing the page.
            count = pages.Count;
            Start();

            string? savedKey = world.SaveData.Get<BattleGroupState>("battle-groups")?.ProtagonistKey;
            Check(rejectedPages == 2 && grants == 2 && savedKey == "hufen" && done && pages.Count == count &&
                rearms == afterLoad,
                $"A failed outcome page changed the grant or completion: rejections={rejectedPages}, writes={grants}, key={savedKey}, " +
                $"done={done}, pages={pages.Count}/{count}, rearms={rearms}/{beforeCancel + 3}.");

            // The example is an independent mod assembly; use its discovered WorldSetup.
            using var sample = new GameWorld(scriptAssembly: typeof(ChronicleSample.SampleMod).Assembly);
            sampleDone = false;
            sample.BeginSession(102, 254);
            Check(sampleListed && sample.Events.Events.Single() is ChronicleSample.CourtyardVisit,
                "The independent sample did not register its slot on session start.");

            bool refused = false;
            try { events.Attach(new ChronicleSample.CourtyardVisit()); }
            catch (InvalidOperationException) { refused = true; }
            Check(refused && sampleListed && !events.DispatchChronicleRun(SampleUnit, false),
                "Slot collision must not clear the other mod's registration or leak a listener.");

            void SampleIntro()
            {
                sampleDone = true;
                Check(sample.Events.DispatchChronicleRun(SampleUnit, false) && pages[^1].Kind == Scene &&
                    pages[^1].Body.Contains("장터"), "The sample must play its own scene.");
                sample.Events.DispatchUi(ScriptEvent.ChronicleSceneClosed, pages[^1].Owner, 1);
                Check(pages[^1].Labels.SequenceEqual(new[] { "듣는다", "나중에" }), "Missing sample choices.");
            }

            void SampleChoice(int action)
            {
                int owner = pages[^1].Owner;
                sample.Events.DispatchUi(ScriptEvent.Select, owner, action);
                sample.Events.DispatchUi(ScriptEvent.Closing, owner, action);
                sample.Events.DispatchUi(ScriptEvent.Closed, owner, action);
                sample.Events.DispatchUi(ScriptEvent.Resume, 0, 0);
            }

            SampleIntro();
            SampleChoice(1);
            Check(!sampleDone && !sample.SaveData.Get<bool>("sample.courtyard.report"),
                "Deferral must rearm the sample alone.");
            SampleIntro();
            SampleChoice(0);
            Check(sampleDone && sample.SaveData.Get<bool>("sample.courtyard.report") && pages[^1].Body.Contains("남문"),
                "The confirmed sample choice must persist and open its own ending.");
            sample.Events.DispatchUi(ScriptEvent.ChronicleSceneClosed, pages[^1].Owner, 0);
            Check(sampleDone && sample.SaveData.Get<bool>("sample.courtyard.report"),
                "Skipping the ending undid the result.");
            sample.EndSession();
            Check(!sampleListed && done, "Detaching the example must release only its own slot.");

            ulong session = 103;
            foreach (var (hero, index, key, label, marker, setting) in new[]
            {
                (254, 0, "xianzhen", "함진영", "목책", 44 | (25L << 16)),
                (663, 0, "hefei", "합비 팔백", "여물", 10 | (23L << 16)),
                (254, 2, "hufen", "호분위", "기수", 24 | (24L << 16))
            })
            {
                world.EndSession();
                saved = [];
                world.BeginSession(session++, (ushort)hero);
                Start();
                ReadIntro(hero == 663 ? "합비 팔백" : "함진영");
                events.DispatchUi(ScriptEvent.Select, pages[^1].Owner, index);

                int before = grants;
                Close(index);
                Check(grants == before + 1 &&
                    world.SaveData.Get<BattleGroupState>("battle-groups")?.ProtagonistKey == key &&
                    pages[^1].Setting == setting && pages[^1].Body.Contains(marker),
                    $"Wrong drill or reward for {key}.");
                Close(0);
                Check(pages[^1].Body.Contains($"「^0B{label}^00」") && pages[^1].Setting == (28 | (21L << 16)),
                    "Wrong flag name.");
                Close(0);
                Check(pages[^1].Title == "결과" && pages[^1].Body.Contains($"「^0B{label}^00」"), "Wrong result line.");
                Close(0);
                Check(done && !held && grants == before + 1, "Closing the result changed the reward.");
            }

            world.EndSession();
            saved = [];
            world.BeginSession(session, 254);
            int grantsAtCamp = grants, rearmsAtCamp = rearms;
            Start();
            Close(0);
            Close(-1);
            Check(pages[^1].Kind == DialogKind.List && grants == grantsAtCamp && rearms == rearmsAtCamp,
                "Skipping the camp scene must open the selector without granting or rearming.");
            Close(-1);
            Check(!done && grants == grantsAtCamp && rearms == rearmsAtCamp + 1,
                "Cancelling the selector after skipping camp must rearm the story without committing.");
            Start();
            ReadIntro();
            Close(-1);
        }
        finally
        {
            unregister();
            world.EndSession();
            Native.Leave(previous);
        }

        return checks;
    }
}
