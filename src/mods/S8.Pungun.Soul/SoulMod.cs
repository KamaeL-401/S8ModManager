using System.Buffers.Binary;
using System.Runtime.InteropServices;
using System.Text.Json;
using S8.Scripting;

namespace S8.Soul;

internal readonly record struct Profile(byte Dream, sbyte Good, byte Secondary);
internal enum Activity { Cultivate, Trade, Repair, Order, Technology, Talk, Present }
internal sealed record History(ushort Faction = 0, ushort Promotions = 0, ushort Demotions = 0, ushort Rescues = 0,
                               ushort Betrayals = 0, ushort Falls = 0, ushort Recoveries = 0, ushort Promises = 0,
                               uint Cultivate = 0, uint Trade = 0, uint Repair = 0, uint Order = 0,
                               uint Technology = 0, uint Talk = 0, uint Present = 0,
                               Dictionary<string, uint>? Events = null);
internal sealed record SoulSave(int Version, byte[] Profiles, Dictionary<ushort, History> History,
                               ushort DreamHero = 0, MemoryEntry[]? Memories = null,
                               Post? LastPost = null, Guid LastPromise = default,
                               Dictionary<ushort, byte[]>? MemoryArchive = null, byte? DormantDream = null);

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<byte*, uint, int> defaults, replace;
    private readonly delegate* unmanaged<uint, byte*, int> read;

    public SoulBridge(nint module)
    {
        councilRow = (delegate* unmanaged<CouncilRow*, int, int>)NativeLibrary.GetExport(module, "SoulCouncilV1");
        councilRate = (delegate* unmanaged<int, void>)NativeLibrary.GetExport(module, "SoulCouncilRateV1");
        councilDraw = (delegate* unmanaged<int, uint, int>)NativeLibrary.GetExport(module, "SoulCouncilDrawV1");
        councilLine = (delegate* unmanaged<uint, uint, char*>)NativeLibrary.GetExport(module, "SoulCouncilLineV1");
        councilBond = (delegate* unmanaged<uint, uint, int>)NativeLibrary.GetExport(module, "SoulCouncilBondV1");
        cooperation = (delegate* unmanaged<ushort*, void>)NativeLibrary.GetExport(module, "SoulCooperationV1");
        player = (delegate* unmanaged<ushort, int, void>)NativeLibrary.GetExport(module, "SoulPlayerV1");
        events = (delegate* unmanaged<SoulEvent*, uint, uint>)NativeLibrary.GetExport(module, "SoulEventsV1");
        jewelRoster =
            (delegate* unmanaged<JewelStudent*, uint, int>)NativeLibrary.GetExport(module, "SoulJewelRosterV1");
        jewelBonus = (delegate* unmanaged<uint, ulong, void>)NativeLibrary.GetExport(module, "SoulJewelBonusV1");
        openJewels = (delegate* unmanaged<uint, byte*, uint, int>)NativeLibrary.GetExport(module, "SoulOpenJewelsV1");
        executionKin =
            (delegate* unmanaged<uint, uint, ushort*, uint, uint>)NativeLibrary.GetExport(module, "SoulExecutionKinV1");
        additionalHero =
            (delegate* unmanaged<uint, AdditionalOfficer*, int>)NativeLibrary.GetExport(module, "SoulAdditionalHeroV1");
        additional = (delegate* unmanaged<AdditionalOfficer*, uint, int>)NativeLibrary.GetExport(module,
            "SoulAdditionalV1");
        defaults = (delegate* unmanaged<byte*, uint, int>)NativeLibrary.GetExport(module, "SoulDefaultsV1");
        replace = (delegate* unmanaged<byte*, uint, int>)NativeLibrary.GetExport(module, "SoulReplaceV1");
        read = (delegate* unmanaged<uint, byte*, int>)NativeLibrary.GetExport(module, "SoulReadV1");
        publishReactions =
            (delegate* unmanaged<Reaction*, int, void>)NativeLibrary.GetExport(module, "SoulReactionsV1");
        readReaction =
            (delegate* unmanaged<ushort, ushort, Reaction*, void>)NativeLibrary.GetExport(module, "SoulReactionV1");
        readHonor = (delegate* unmanaged<uint, int>)NativeLibrary.GetExport(module, "SoulHonorV1");
        contestLine =
            (delegate* unmanaged<ushort, ushort, uint, uint, uint, char*>)NativeLibrary.GetExport(module,
                "SoulContestLineV1");
        initiativeLine =
            (delegate* unmanaged<ushort, ushort, int, char*>)NativeLibrary.GetExport(module, "SoulInitiativeLineV1");
        march = (delegate* unmanaged<MarchFrame*, int, int>)NativeLibrary.GetExport(module, "SoulMarchV3");
        councilPost =
            (delegate* unmanaged<uint, CouncilSeat*, int>)NativeLibrary.GetExport(module, "SoulCouncilPostV2");
        expectedHeir = (delegate* unmanaged<uint, uint>)NativeLibrary.GetExport(module, "SoulExpectedHeirV1");
        succession = (delegate* unmanaged<SuccessionNotice*, uint, uint>)NativeLibrary.GetExport(module,
            "SoulSuccessionV1");
        uprising = (delegate* unmanaged<uint,uint,uint,int>)NativeLibrary.GetExport(module,"SoulUprisingV1");
        factionUprising =
            (delegate* unmanaged<uint,uint,uint,int>)NativeLibrary.GetExport(module,"SoulFactionUprisingV1");
        resign = (delegate* unmanaged<uint,uint,uint,int>)NativeLibrary.GetExport(module,"SoulResignV1");
        startMarch = (delegate* unmanaged<byte, byte, ushort, int, void>)NativeLibrary.GetExport(module,
            "SoulMarchStartV1");
        endMarch = (delegate* unmanaged<byte, byte, void>)NativeLibrary.GetExport(module, "SoulMarchEndV1");
        setBlock = (delegate* unmanaged<int, void>)NativeLibrary.GetExport(module, "SoulSetMarchBlockV1");
        governorWithdrawal =
            (delegate* unmanaged<int, int, int, int, int, int>)NativeLibrary.GetExport(module,
                "SoulGovernorWithdrawnV1");
        bindPoll = (delegate* unmanaged<nint, void>)NativeLibrary.GetExport(module, "SoulBindPollV1");
        pollMarch = NativeLibrary.GetExport(module, "SoulPollMarchV1");
        setCommands = (delegate* unmanaged<uint, void>)NativeLibrary.GetExport(module, "SoulSetCommandsV1");
        takeCommand = (delegate* unmanaged<uint>)NativeLibrary.GetExport(module, "SoulTakeCommandV1");
        plotAdvice = (delegate* unmanaged<uint*, char*>)NativeLibrary.GetExport(module, "SoulPlotAdviceV1");
        commandDebate =
            (delegate* unmanaged<uint, uint, MarchDebate>)NativeLibrary.GetExport(module, "SoulCommandDebateV1");
    }

    public byte[] Defaults()
    {
        var bytes = new byte[3000];
        fixed (byte* p = bytes)
            if (defaults(p, (uint)bytes.Length) == 0)
                throw new InvalidDataException("영혼 초안의 장수 수가 다릅니다.");
        return bytes;
    }

    public void Publish(byte[] bytes)
    {
        fixed (byte* p = bytes)
            if (bytes.Length == 0 || replace(p, (uint)bytes.Length) == 0)
                throw new InvalidDataException("잘못된 영혼 자료입니다.");
    }

    public void Reset() => replace(null, 0);

    public Profile? Get(ushort id)
    {
        byte* p = stackalloc byte[3];
        return read(id, p) == 0 ? null : new Profile(p[0], unchecked((sbyte)p[1]), p[2]);
    }
}

internal sealed partial class SoulSession(SoulBridge bridge)
{
    internal const string Key = "s8.pungun-soul.world";
    private WorldSaveData? storage;
    private SoulSave? state;

    public void End()
    {
        bridge.SetCommands(0);
        bridge.Player(0, true);
        bridge.Bind(null);
        bridge.ResetMarches();
        marchHero = 0;
        jewelMonth = 0;
        jewels.Clear();
        pendingJewels = false;
        bridge.SetJewelBonus(0, 0);
        Politics = MarchLedger.Empty;
        advisorPosts = [];
        bridge.PublishCooperation(Politics);
        roster = null;
        storage = null;
        state = null;
        byActor.Clear();
        byParticipant.Clear();
        lastSequence = 0;
        reactions.Clear();
        reflections.Clear();
        pendingContest = null;
        generalReflection = null;
        bridge.PublishReactions([]);
        bridge.Reset();
    }

    public void Begin(WorldSaveData data)
    {
        End();
        var raw = data.Get<JsonElement>(Key);
        if (raw.ValueKind == JsonValueKind.Undefined)
        {
            var initial = new SoulSave(1, bridge.Defaults(), []);
            data.Set(Key, initial);
            state = initial;
        }
        else
        {
            var saved = raw.Deserialize<SoulSave>();
            if (saved is not { Version: 1, Profiles: not null, History: not null } ||
                saved.DreamHero == ushort.MaxValue || saved.DormantDream is >= 11 ||
                saved.History.Any(x => x.Key is 0 or ushort.MaxValue || x.Value is null))
                throw new InvalidDataException("지원하지 않는 영혼 저장 자료입니다.");

            var archive = RestoreMemories(saved);
            bridge.Publish(saved.Profiles);
            state = saved with { MemoryArchive = archive };
            if (reactions.Count != 0) bridge.PublishReactions([.. reactions.Values]);
        }

        RestoreJewels(data.Get<byte[]>(JewelKey));
        Politics = MarchLedger.Restore(data.Get<byte[]>(PoliticsKey));
        if (Politics.Blocs.Any(b=>b.ChronicleId==0))
        {
            Politics=Politics.ChronicleSince(MarchLedger.Empty,0,ChronicleName,existing:true);
            data.Set(PoliticsKey,Politics.Pack());
        }

        RefreshAdvisorPosts();
        bridge.PublishCooperation(Politics);
        if (Today() is { } current)
            foreach (var issue in Politics.Issues)
                if (issue.Kind == CouncilKind.March && issue.Date == current.Year * 12 + current.Month &&
                    (issue.GovernorAction == GovernorDecision.Withdraw ||
                    (issue.GovernorAction == GovernorDecision.None && issue.Speaker == 0 &&
                     issue.Debate == MarchDebate.Won && issue.Proceeded == false)))
                    bridge.RestoreWithdrawal(issue);
        roster = null;
        storage = data;
        BindCouncil();
    }

    public History? GetHistory(ushort id) => state?.History.GetValueOrDefault(id);

    // 월이 바뀌기 전에도 수동 저장할 수 있으므로 완료 시 공유 저장 버퍼만 갱신한다.
    public void Completed(ushort id, Activity activity)
    {
        if (state is null || storage is null || id is 0 or ushort.MaxValue)
            return;

        var h = GetHistory(id) ?? new History();
        static uint Inc(uint n) => n == uint.MaxValue ? n : n + 1;

        var updated = activity switch
        {
            Activity.Cultivate => h with { Cultivate = Inc(h.Cultivate) },
            Activity.Trade => h with { Trade = Inc(h.Trade) },
            Activity.Repair => h with { Repair = Inc(h.Repair) },
            Activity.Order => h with { Order = Inc(h.Order) },
            Activity.Technology => h with { Technology = Inc(h.Technology) },
            Activity.Talk => h with { Talk = Inc(h.Talk) },
            Activity.Present => h with { Present = Inc(h.Present) },
            _ => h
        };

        if (updated == h) return;

        Dictionary<ushort, Profile> profiles = [];
        Score(profiles, id, activity.ToString());
        Commit(profiles, new Dictionary<ushort, History> { [id] = updated });
    }

    // 실제로 확정된 변경만 한 번에 전달한다. 저장 한도 초과 시 게임에는 이전 값을 유지한다.
    public void Commit(IReadOnlyDictionary<ushort, Profile> updates, IReadOnlyDictionary<ushort, History> histories)
        => Commit(updates, histories, state?.DreamHero ?? 0);

    private void Commit(IReadOnlyDictionary<ushort, Profile> updates, IReadOnlyDictionary<ushort, History> histories,
                        ushort dreamHero, List<Experience>? memories = null, Post? post = null, Guid? promise = null,
                        byte? dormantDream = null)
    {
        if (storage is null || state is null)
            throw new InvalidOperationException("활성 영혼 세션이 없습니다.");

        var bytes = state.Profiles;
        var history = state.History;

        foreach (var (id, value) in histories)
        {
            if (id is 0 or ushort.MaxValue || value is null)
                throw new InvalidDataException();
            if (history.TryGetValue(id, out var previous) && previous == value)
                continue;

            if (ReferenceEquals(history, state.History))
                history = new(state.History);
            history[id] = value;
        }

        foreach (var (id, value) in updates)
        {
            if (id is 0 or ushort.MaxValue || value.Dream >= 11 || value.Secondary >= 11 ||
                value.Good is < -100 or > 100)
                throw new InvalidDataException();

            int pos = (id - 1) * 3;
            if (id > 1000)
            {
                pos = 3000;
                while (pos < bytes.Length && BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(pos)) < id)
                    pos += 5;
                if (pos == bytes.Length || BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(pos)) != id)
                {
                    var expanded = new byte[bytes.Length + 5];
                    bytes.AsSpan(0, pos).CopyTo(expanded);
                    bytes.AsSpan(pos).CopyTo(expanded.AsSpan(pos + 5));
                    bytes = expanded;
                    BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(pos), id);
                }

                pos += 2;
            }

            if (bytes[pos] == value.Dream && bytes[pos + 1] == unchecked((byte)value.Good) &&
                bytes[pos + 2] == value.Secondary)
                continue;

            if (ReferenceEquals(bytes, state.Profiles))
                bytes = state.Profiles.ToArray();
            bytes[pos] = value.Dream;
            bytes[pos + 1] = unchecked((byte)value.Good);
            bytes[pos + 2] = value.Secondary;
        }

        bool profilesChanged = !ReferenceEquals(bytes, state.Profiles);
        if (!profilesChanged && ReferenceEquals(history, state.History) && dreamHero == state.DreamHero &&
            (post is null || post == state.LastPost) && (promise is null || promise == state.LastPromise) &&
            memories is not { Count: > 0 })
            return;

        var next = state with
        {
            Profiles = bytes, History = history, DreamHero = dreamHero,
            DormantDream = dreamHero == state.DreamHero ? state.DormantDream : dormantDream,
            LastPost = post ??
                (dreamHero == state.DreamHero || state.LastPost?.Hero == dreamHero ? state.LastPost : null),
            LastPromise = promise ?? state.LastPromise
        };

        if (memories is { Count: > 0 })
            next = AppendMemories(next, memories);
        storage.Set(Key, next);
        if (memories is { Count: > 0 })
        {
            bool changed = false;
            foreach (var memory in memories)
                changed |= IndexMemory(memory);
            if (changed) bridge.PublishReactions([.. reactions.Values]);
        }

        if (profilesChanged)
            bridge.Publish(bytes);
        state = next;
    }
}

public sealed partial class SoulMod : ScriptMod
{
    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, ExactSpelling = true)]
    private static extern nint GetModuleHandleW(string name);
    private SoulSession? session;
    private bool checkChoices;

    protected override void OnLoad()
    {
        var module = GetModuleHandleW(Path.Combine(Context.ModDirectory, "S8.Pungun.Soul.dll"));
        if (module == 0)
            throw new DllNotFoundException("S8.Pungun.Soul.dll");

        session = new SoulSession(new SoulBridge(module))
        {
            Today = () => World.Date, LeadershipAffinity = LeadershipAffinity,
            ChronicleName=OfficerName,
            LordChild = IsLordChild,
            AdvisorStats = id =>
            {
                if (World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                    { ForceId: { } force, RoleId: >= 1 and <= 7 } post) return null;
                var officer = World.Officer(id);
                return new AdvisorPost(force,post.CityId,
                    new(officer.Leadership,officer.Strength,officer.Intelligence,officer.Politics,officer.Charm));
            }
        };

        session.LoadRules(Path.Combine(Context.ModDirectory, "soul-rules.json"));
        ForceDetailsTab.RegisterFactions("파벌");
        AddMenu(MenuSurface.Palace, "파벌", SelectFactionMenu, templateId: 0, insertAfter: 0);
        World.SessionStarted += Begin;
        World.BattleStatRequested += ObserveStrike;
        Effects.UnitActionEnded += FinishPursuits;
        World.SessionEnded += End;
        World.DomesticActivityCompleted += Domestic;
        World.TalkCompleted += Talk;
        World.PresentCompleted += Present;
        World.PlayerReady += Flush;
        World.PlayerReady += SpeakReflection;
        World.PlayerReady += ObserveReadyPost;
        World.PlayerReady += ShowDreams;
        World.PlayerReady += RetryFactionChart;
        World.PlayerReady += ExecuteUprising;
        World.PlayerReady += HearSilence;
        World.CityRestConfirmed += AmbushAtRest;
        World.PlayerReady += DiscussCouncil;
        World.PlayerReady += OfferLeadership;
        World.PlayerReady += ReviewCommands;
        CouncilOrders.Completed += CompletedOrder;
        World.MonthChanged += Month;
        World.CouncilEntered += Council;
        World.MarchStarting += MarchStarting;
        World.MarchEnded += MarchEnded;
        World.ProtagonistChanged += Player;
        if (World.SessionId != 0)
            Begin(World.SessionId);
    }

    private bool scanAtReady;

    private void Begin(ulong id)
    {
        traceDreamCouncil = false;
        session!.Begin(World.SaveData);
        session.AddOfficers(session.CouncilBridge.Additional());
        scanAtReady = true;

        int percent = AppContext.GetData("s8.pungun.councilEventPercent") is int rate ? rate : 20;
        session.CouncilBridge.SetRate(percent);
        File.AppendAllText(Path.Combine(Context.ModDirectory, "march-opinions.log"),
            $"평정 사건 확률 {percent}% · 평정당 한 건까지\n");
        discussionDue = false;
        pursuits.Clear();
        World.Events.Attach(new ScriptedWorldEvent("s8.soul.initiative", WorldEventTriggers.BattleTurnStarted,
            context => context.Battle != null, context => ActInBattle(context.Battle!)));
        Player(World.Protagonist);
        introPending = session.FirstDream;
        if (session.NeedsDream || session.PendingLeadership != null) World.RequestScreenReady();
        checkChoices = true;
        Flush();
    }

    private void End(ulong id)
    {
        pendingUprising=null;
        CloseFactionChart();
        pursuits.Clear();
        CloseDreams();
        session!.End();
    }

    private void Player(GameObject? actor)
    {
        approvedOrder = null;
        session!.CouncilBridge.SetCommands(0);
        ushort id = actor?.GetComponent<OfficerComponent>()?.Id ?? 0;
        if (dreamView != null && dreamHero != id) CloseDreams();
        pendingUprising = null;
        if (chart != null) CloseFactionChart();
        session.SelectPlayer(id);
        if (actor != null && (session.AwaitingSuccession || session.PendingDream != DreamReview.None ||
            session.Politics.Council > 0 && World.Date is { } date &&
            session.Politics.Council == date.Year * 12 + date.Month)) World.RequestScreenReady();
    }

    private void ObserveReadyPost()
    {
        if (session!.AwaitingSuccession) session.FinishSuccession();
        if (World.PlayerReadyPlace is PlayerReadyPlace.City or PlayerReadyPlace.CouncilMenu)
        {
            if (session.AwaitingSuccession) return;

            session.RetryJewels();
            if (scanAtReady)
            {
                session!.AddOfficers(session.CouncilBridge.Additional());
                scanAtReady = false;
            }

            ObservePost();
        }
    }

    private void Flush()
    {
        var before = session!.Politics;
        session.Flush();
        if (before != session.Politics) LogPolitics(before);
        ReadCouncilEvents();
        ReadMarchOpinions();
        if (!checkChoices) return;

        session.ReconcileChoices();
        session.CheckPromise();
        checkChoices = false;
    }

    protected override void OnUiClosed()
    {
        Flush();
        session!.CheckPromise();
    }

    private void Month(MonthChangedInfo month)
    {
        approvedOrder = null;
        session!.CouncilBridge.SetCommands(0);
        if (session.NeedsDream || session.PendingLeadership != null) World.RequestScreenReady();
        if (session.AwaitingSuccession) session.FinishSuccession();
        session.AddOfficers(session.CouncilBridge.Additional());
        session.GrowJewels(month.Current.Year * 12 + month.Current.Month, session.CouncilBridge.JewelRoster());
        session.RefreshMarchBlock(month.Current);
        checkChoices = true;
        Flush();
        ObservePost();
        VisitBenefactor(month.Current);
    }

    private void Council(CouncilEnteredInfo council)
    {
        if (traceDreamCouncil)
        {
            traceDreamCouncil = false;
            TraceMusic("꿈 선택 후 평정 진입", true);
        }

        Flush();
        var before = session!.Politics;
        session.OpenCouncil(council.Date, id =>
            World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId);
        discussionDue = session.Politics.DiscussionDate != session.Politics.Council;
        LogPolitics(before);
        ObservePost();

        // 입장 보고가 끝난 뒤 명령 메뉴가 실제로 준비될 때 호출받는다.
        World.RequestScreenReady();
    }

    protected override void OnEvent(ScriptEvent kind, int owner, int value)
    {
        if (kind is ScriptEvent.Select or ScriptEvent.Click or ScriptEvent.Closing && chart?.View.Owner == owner)
        {
            if (kind == ScriptEvent.Closing) CloseFactionChart(false);
            else chart.Input(kind, value);
            return;
        }

        if (kind == ScriptEvent.ForceFactionsRequested)
        {
            ShowFactions((byte)value, owner);
            return;
        }

        if (kind == ScriptEvent.FacilityMenuOpening && value == (int)MenuSurface.Shrine)
        {
            checkChoices = true;
            Flush();
            ObservePost();

            return;
        }

        if (dreamView?.Owner == owner)
        {
            DreamInput(kind, value);
            return;
        }

        if (kind == ScriptEvent.ChronicleSceneClosed)
        {
            checkChoices = true;
            return;
        }

        if (kind == ScriptEvent.BattleSessionEnded && pursuits.Count != 0)
        {
            // 마지막 공격으로 승패가 갈리면 부대 행동 종료를 거치지 않는다.
            if (World.Date is { } date)
                foreach (var p in pursuits.Where(p => p.Struck).DistinctBy(p => p.Unit))
                    RecordPursuit(p, date);
            pursuits.Clear();
        }

        // 완료 통지는 대기열을 비우는 계기일 뿐이다. 원작 기록과 두 번 합산하지 않는다.
        if (kind is ScriptEvent.ChronicleEventCompleted or ScriptEvent.TavernMissionCompleted
            or ScriptEvent.Resume or ScriptEvent.BattleSessionEnded)
            Flush();
    }

    private void Track(ulong epoch, ushort id, Activity activity)
    {
        if (epoch != 0 && epoch == World.SessionId &&
            World.Protagonist?.GetComponent<OfficerComponent>()?.Id == id)
        {
            Flush();
            session!.Completed(id, activity);
        }
    }

    private void Domestic(DomesticActivityInfo info)
    {
        ReadCouncilEvents();
        Activity? activity = info.Kind switch
        {
            DomesticActivityKind.Cultivation => Activity.Cultivate,
            DomesticActivityKind.Commerce => Activity.Trade,
            DomesticActivityKind.GateRepair => Activity.Repair,
            DomesticActivityKind.PublicOrder => Activity.Order,
            DomesticActivityKind.Technology => Activity.Technology,
            _ => null
        };

        if (activity is { } kind && info.Officer.GetComponent<OfficerComponent>() is { } officer)
            Track(info.SessionId, officer.Id, kind);
    }

    private void Talk(TalkInfo info)
    {
        if (info.Officer.GetComponent<OfficerComponent>() is { } officer)
            Track(info.SessionId, officer.Id, Activity.Talk);
    }

    private void Present(PresentInfo info) => Track(info.SessionId, info.Officer.Id, Activity.Present);

    protected override void OnUnload()
    {
        CloseFactionChart();
        ForceDetailsTab.UnregisterFactions();
        World.SessionStarted -= Begin;
        World.BattleStatRequested -= ObserveStrike;
        Effects.UnitActionEnded -= FinishPursuits;
        World.SessionEnded -= End;
        World.DomesticActivityCompleted -= Domestic;
        World.TalkCompleted -= Talk;
        World.PresentCompleted -= Present;
        World.PlayerReady -= Flush;
        World.PlayerReady -= SpeakReflection;
        World.PlayerReady -= ObserveReadyPost;
        World.PlayerReady -= ShowDreams;
        World.PlayerReady -= RetryFactionChart;
        World.PlayerReady -= ExecuteUprising;
        World.PlayerReady -= HearSilence;
        World.CityRestConfirmed -= AmbushAtRest;
        World.PlayerReady -= DiscussCouncil;
        World.PlayerReady -= OfferLeadership;
        World.PlayerReady -= ReviewCommands;
        CouncilOrders.Completed -= CompletedOrder;
        CloseDreams();
        World.MonthChanged -= Month;
        World.CouncilEntered -= Council;
        World.MarchStarting -= MarchStarting;
        World.MarchEnded -= MarchEnded;
        World.ProtagonistChanged -= Player;
        session?.End();
    }
}
