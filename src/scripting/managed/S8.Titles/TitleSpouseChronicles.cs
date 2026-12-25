using System.Text.Json;
using S8.Scripting;

namespace S8.Titles;

// 혼인 연의전(교류). 원작 혼인 연의전(118~122)처럼 상대마다 연의전 한 칸에 기·승·전·결 네 사건을 둔다.
// - 각 단계는 앞 단계를 실행한 다음 달부터, 기를 실행한 「첫 도시」의 밤에만 열린다(외전 각본집 1 공통 규칙).
// - 원작 사다리: 기에 주인공 주능력 70 이상, 명성은 기 500 · 승 700 · 전 1000 · 결 1500(원작 690~709).
// - 상대별 조건(10PK 원작의 지방·술·자택·승부 등)은 각본의 `extra` 로 붙는다. 지방은 `CityRegions` 표(지리 탭 기준)다.
// - 승에서 해결 방법 가/나를 고르고 전에서 그대로 이행한다. 결은 「함께 살겠다 / 생각할 시간을 달라 / 벗으로 남자」.
// 각본은 assets/spouse-stories.json(docs/design/Wind_10PK_Spouses.md 에서 옮김).
public sealed partial class TitleMod
{
    private readonly record struct SpouseLine(string Who, string Text);

    // Lines 안의 who "duel" 줄에서 원작 장면 명령 800 처럼 단기접전을 연다. 뒤 줄은 이겼을 때, Loss 는 졌을 때 잇는다.
    private sealed record SpouseScene(string Place, string Music, string Right, SpouseLine[] Lines,
        SpouseLine[]? Loss = null);

    // Duel: 이 갈래를 고르면 전에서 상대와 실제 단기접전을 한다(지면 다음 달 다시).
    private sealed record SpouseOption(string Label, string Help, SpouseScene[] Scenes, bool Duel = false);
    private sealed record SpouseStage(string Title, SpouseScene[] Scenes, string? Caption = null,
        SpouseOption[]? Options = null, SpouseScene[]? ScenesA = null, SpouseScene[]? ScenesB = null);
    private sealed record SpouseFinal(string Title, SpouseScene[] Scenes, string Proposal, SpouseLine[] Accept,
        SpouseLine[] Wait, SpouseLine[] Decline, string Result);

    // Kind: 바람 판 편(scheme·title·leader, TitleWindSpouseConditions). 있으면 주능력·지방·명성 사다리 대신 그 조건을 쓴다.
    private sealed record SpouseStory(ushort Id, int Slot, string Group, string Stat, string Fame, int[] Regions,
        string[] Extra, SpouseStage Ki, SpouseStage Seung, SpouseStage Jeon, SpouseFinal Gyeol, string? Kind = null,
        SpouseBranch? Fake = null, SpouseLine[]? Epilogue = null);

    // 견희 편의 가짜 죽음 갈래(Wind_Gyeonhui_Swap.md 5장). 저장된 갈래가 fake 면 위의 네 단계 대신 쓴다.
    private sealed record SpouseBranch(SpouseStage Ki, SpouseStage Seung, SpouseStage Jeon, SpouseFinal Gyeol);
    private sealed record SpouseStories(SpouseStory[] Spouses);

    // 저장: 상대별 진행. Stage 는 마친 단계 수(0~4), Month 는 마지막 단계를 실행한 달(연*12+월), City 는 첫 도시.
    // Wed 는 혼인한 달(연*12+월, 이 칸이 생기기 전 혼인은 0), Epilogue 는 후일담을 본 것(TitleSpouseEpilogue.cs).
    private sealed record SpouseProgress(int Stage, int Month, ushort City, int Choice, string? End, bool Duel = false,
        int Wed = 0, bool Epilogue = false, bool ResidenceChecked = false, ushort ChoiceHero = 0, ushort EndHero = 0);

    private static readonly int[] SpouseFameLadder = [500, 700, 1000, 1500];
    private static readonly HashSet<string> FerryCities =
        ["영안", "이릉", "강릉", "강하", "강주", "양양", "신야", "시상", "여강", "건업", "오", "회계", "장사"];

    private SpouseStories? spouseStories;
    private readonly List<SpouseEvent> spouseEvents = [];

    private SpouseStories? LoadSpouseStories()
    {
        if (spouseStories is not null) return spouseStories;

        string path = Asset("spouse-stories.json");
        if (!File.Exists(path)) return null;

        using var stream = File.OpenRead(path);
        return spouseStories = JsonSerializer.Deserialize<SpouseStories>(stream, JsonSerializerOptions.Web);
    }

    private void RegisterSpouseChronicles()
    {
        World.PlayerReady += RecoverSpouseResidences;
        World.MonthChanged += RetrySpouseRecovery;
        World.SessionStarted += AttachSpouseEvents;
        World.SessionEnded += DetachSpouseEvents;
        if (World.SessionId != 0)
            AttachSpouseEvents(World.SessionId);
    }

    private void UnregisterSpouseChronicles()
    {
        World.PlayerReady -= RecoverSpouseResidences;
        World.MonthChanged -= RetrySpouseRecovery;
        World.SessionStarted -= AttachSpouseEvents;
        World.SessionEnded -= DetachSpouseEvents;
        DetachSpouseEvents(World.SessionId);
    }

    private ulong recoverySession;

    private void RetrySpouseRecovery(MonthChangedInfo _)
    {
        if (recoverySession != 0 && recoverySession == World.SessionId)
            World.RequestPlayerReady();
    }

    internal enum ResidenceAction { Skip, Repair, Confirm, MarkChecked }

    internal static ResidenceAction ResidenceFor(ushort id, bool married, bool checkedBefore, OfficerAffiliation person)
    {
        if (!married || !IsStorySpouse(id))
            return ResidenceAction.Skip;
        if (person.CityId is > 0 || person.ForceId != null)
            return checkedBefore ? ResidenceAction.Skip : ResidenceAction.MarkChecked;

        // 구판의 빈 칸과 실제 사망은 모두 13이다. 한 번이라도 배치를 확인한 뒤에는 되살리지 않는다.
        return person.RoleId switch
        {
            0 or RoleFree or RoleUndiscovered or RoleUnborn => ResidenceAction.Repair,
            RoleDead when !checkedBefore => ResidenceAction.Confirm,
            _ => ResidenceAction.Skip
        };
    }

    private void RecoverSpouseResidences()
    {
        if (recoverySession == 0 || recoverySession != World.SessionId ||
            World.PlayerReadyPlace != PlayerReadyPlace.City ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } self || ProtagonistCity() is not { } city ||
            city == 0 || LoadSpouseStories() is not { } stories)
            return;

        var session = recoverySession;
        recoverySession = 0;
        var hero = World.Officer(self.Id);

        foreach (var story in stories.Spouses)
        {
            ushort id = story.Id;
            string key = $"spouse-chronicle-{id}";
            if (World.SaveData.Get<SpouseProgress>(key) is not { Stage: 4, End: "married" } progress ||
                World.TryGetOfficer(id) is null || AffiliationOf(id) is not { } person)
                continue;

            var partner = World.Officer(id);
            bool married = hero.Relation(partner) == OfficerRelation.Spouse;

            // 도시가 있어도 전체 장수 목록에 빠져 있으면 보이지 않는다. 이미 있으면 아무 일도 하지 않는다.
            if (married && person.CityId is > 0 && person.RoleId is >= RoleLord
                and <= RoleUndiscovered && !EnlistSpouse(id))
                ProbeSchemeBattle($"배우자 목록 등록 실패 장수={id} 신분={person.RoleId}");
            var action = ResidenceFor(id, married, progress.ResidenceChecked, person);
            if (action == ResidenceAction.Skip)
                continue;

            if (action == ResidenceAction.Confirm)
            {
                bool? restore =
                    World.AskConfirm($"{OfficerName(partner)}의 거주지가 없고 사망으로 기록되어 있습니다.\n" +
                    "구버전에서 등장하지 못한 배우자라면 현재 도시에 재야로 복구하시겠습니까?\n실제로 사망했다면 아니요를 선택하세요.");
                if (session != World.SessionId)
                    return;

                if (restore == null)
                {
                    recoverySession = session;
                    return;
                }

                if (restore == false)
                    action = ResidenceAction.MarkChecked;
            }

            if (action != ResidenceAction.MarkChecked)
            {
                if (ProtagonistCity() != city || AffiliationOf(id) != person ||
                    hero.Relation(partner) != OfficerRelation.Spouse || RaiseSpouse(id, city) is not null)
                {
                    recoverySession = session;
                    ProbeSchemeBattle($"배우자 거주 복구 실패 장수={id} 도시={city} 신분={person.RoleId}");
                    continue;
                }

                ProbeSchemeBattle($"배우자 거주 복구 장수={id} 도시={city}");
            }

            if (!progress.ResidenceChecked)
                World.SaveData.Set(key, progress with { ResidenceChecked = true });
        }
    }

    private void AttachSpouseEvents(ulong session)
    {
        recoverySession = session;
        World.RequestPlayerReady();
        if (spouseEvents.Count > 0 || LoadSpouseStories() is not { } stories)
            return;

        foreach (var story in stories.Spouses)
            for (int stage = 0; stage < 4; stage++)
                spouseEvents.Add(World.Events.Attach(new SpouseEvent(this, story, stage)));
    }

    private void DetachSpouseEvents(ulong _)
    {
        recoverySession = 0;
        foreach (var each in spouseEvents)
            World.Events.Detach(each.Id);
        spouseEvents.Clear();
    }

    // 밤이 되거나 도시를 옮기면 조건이 달라진다.
    private (ulong Session, int Month, ushort City, bool Night) spouseRefreshKey;
    private long spouseRefreshedAt;

    // 도시 화면을 지을 때 주점 메뉴 사건이 1초 안에 여러 번 와서, 60칸(15편 × 4단계)을 매번 다시 계산하면 한 번에
    // 40~50ms 씩 렉이 났다(12-09). 같은 판·달·도시·낮밤이면 2초 안의 반복은 건너뛴다.
    private void RefreshSpouseChronicles(bool force = false)
    {
        var key = (World.SessionId, World.Date is { } d ? d.Year * 12 + d.Month : 0, ProtagonistCity() ?? 0,
            IsCityNight());
        long now = Environment.TickCount64;
        if (!force && key == spouseRefreshKey && now - spouseRefreshedAt < 2000)
            return;

        (spouseRefreshKey, spouseRefreshedAt) = (key, now);
        foreach (var each in spouseEvents)
            each.Refresh();
        foreach (var each in userEvents)
            each.Refresh();
    }


    private static int CityRegion(ushort city) => CampaignRegionOf(city) is var r && r != 255 ? r : -1;

    private static ChronicleBackground SpousePlace(string name) => name switch
    {
        "Tavern" => ChronicleBackground.Tavern,
        "LanternStreet" => ChronicleBackground.LanternStreet,
        "GateNight" => ChronicleBackground.GateNight,
        "MarketDusk" => ChronicleBackground.MarketDusk,
        "Alley" => ChronicleBackground.Alley,
        "ForestNight" => ChronicleBackground.ForestNight,
        "CottageNight" => ChronicleBackground.CottageNight,
        "MoonlitRoom" => ChronicleBackground.MoonlitRoom,
        "HallNight" => ChronicleBackground.HallNight,
        "CourtyardNight" => ChronicleBackground.CourtyardNight,
        "Study" => ChronicleBackground.Study,
        "TiledHouse" => ChronicleBackground.TiledHouse,
        "GardenResidence" => ChronicleBackground.GardenResidence,
        "Mansion" => ChronicleBackground.Mansion,
        "LakesidePavilion" => ChronicleBackground.LakesidePavilion,
        "Market" => ChronicleBackground.Market,
        "CityGate" => ChronicleBackground.CityGate,
        "PlainNight" => ChronicleBackground.PlainNight,
        "CampNight" => ChronicleBackground.CampNight,
        _ => throw new InvalidDataException($"혼인 각본의 배경 이름을 모릅니다: {name}")
    };

    private static ChronicleMusic SpouseMusic(string name) => name switch
    {
        "WaterMirror" => ChronicleMusic.WaterMirror,
        "BeautyScheme" => ChronicleMusic.BeautyScheme,
        "MartialTraining" => ChronicleMusic.MartialTraining,
        "WarriorFinale" => ChronicleMusic.WarriorFinale,
        "BorderBandits" => ChronicleMusic.BorderBandits,
        "BanditHunt" => ChronicleMusic.BanditHunt,
        _ => throw new InvalidDataException($"혼인 각본의 배경음 이름을 모릅니다: {name}")
    };

    internal static string? MarriageBlock(OfficerRelation relation, bool sameSex, int heroSlots, int partnerSlots) =>
        relation switch
        {
            OfficerRelation.SwornSibling => "두 사람은 이미 의형제다",
            OfficerRelation.Enemy => "두 사람은 원수 사이다",
            OfficerRelation.Spouse => "두 사람은 이미 부부다",
            _ when sameSex => "두 사람의 성별이 같다",
            _ when heroSlots <= 0 => "주인공의 배우자 자리가 없다",
            _ when partnerSlots <= 0 => "상대의 배우자 자리가 없다",
            _ => null
        };

    private sealed class SpouseEvent(TitleMod mod, SpouseStory story, int stage)
        : ChronicleScript($"s8.pungun.spouse.{story.Id}.{stage}", story.Slot, stage)
    {
        private string Key => $"spouse-chronicle-{story.Id}";
        private static readonly string[] StageNames = ["기", "승", "전", "결"];
        internal string RecordTitle(GameWorld world) => $"{story.Group} · {StageNames[stage]} · {Title(Tale(world))}";

        private SpouseProgress Progress(GameWorld world) =>
            world.SaveData.Get<SpouseProgress>(Key) ?? new(0, 0, 0, 0, null);

        protected override bool IsComplete(GameWorld world) =>
            Progress(world) is var p && (p.Stage > stage || p.End is not null);

        private static Officer? Hero(GameWorld world) =>
            world.Protagonist?.GetComponent<OfficerComponent>() is { } self ? world.Officer(self.Id) : null;

        private Officer? Partner(GameWorld world) =>
            world.TryGetOfficer(story.Id) is not null ? world.Officer(story.Id) : null;

        private string PartnerName(GameWorld world) =>
            world.TryGetOfficer(story.Id)?.GetComponent<OfficerComponent>()?.Name ?? "";

        private bool Swap => story.Kind == "swap";

        private string? Branch(GameWorld world) => Swap && Hero(world) is { } hero ? mod.GyeonhuiBranch(hero) : null;

        private SpouseStory Tale(GameWorld world) =>
            Swap && story.Fake is { } fake && Branch(world) == "fake"
                ? story with { Ki = fake.Ki, Seung = fake.Seung, Jeon = fake.Jeon, Gyeol = fake.Gyeol }
                : story;

        private static int MonthIndex(GameWorld world) => world.Date is { } d ? d.Year * 12 + d.Month : 0;

        private string Title(SpouseStory tale) => stage switch
        {
            0 => tale.Ki.Title,
            1 => tale.Seung.Title,
            2 => tale.Jeon.Title,
            _ => tale.Gyeol.Title
        };

        private int StatOf(Officer hero) => story.Stat switch
        {
            "Leadership" => hero.Leadership,
            "Strength" => hero.Strength,
            "Intelligence" => hero.Intelligence,
            "Politics" => hero.Politics,
            _ => hero.Charm
        };

        private string StatName => story.Stat switch
        {
            "Leadership" => "통솔", "Strength" => "무력", "Intelligence" => "지력", "Politics" => "정치", _ => "매력"
        };

        private int FameOf(Officer hero) => story.Fame == "Martial" ? hero.MartialFame : hero.CivilFame;
        private string FameName => story.Fame == "Martial" ? "무명" : "문명";

        // 상대별 조건(10PK 원작). 어느 단계에 붙는지는 이름으로 정한다.
        private IEnumerable<ChronicleCondition> ExtraConditions(GameWorld world, Officer hero, ushort city)
        {
            foreach (var extra in story.Extra)
            {
                switch (extra)
                {
                    case "wine" when stage == 0:
                        yield return new("주인공이 술을 가지고 있다",
                            OfficerItems.HasAnyKind(hero.Id, WineKinds));
                        break;
                    case "ferry" when stage == 0:
                        // 게임에 나루 자료가 없어 장강·한수 물길에 닿은 도시를 이름으로 고른다.
                        string name =
                            city == 0 ? "" : world.TryGetCity(city)?.GetComponent<CityComponent>()?.Name ?? "";
                        yield return new("나루가 있는 도시에 있다", FerryCities.Contains(name));
                        break;

                    case "home" when stage == 0:
                        yield return new("주인공의 자택이 있는 도시다",
                            city != 0 && world.City(city).IsProtagonistHome);
                        break;
                    case "order" when stage == 1:
                        yield return new("이 도시의 치안이 100 이다", city != 0 && world.City(city).PublicOrder >= 100);
                        break;
                    case "friends" when stage is 1 or 2:
                        int need = stage == 1 ? 10 : 20;
                        int friends = world.Officers.Select(o => o.GetComponent<OfficerComponent>()!.Id)
                            .Count(id => id != hero.Id &&
                            hero.Stage(world.Officer(id)) >= IntimacyStage.Trust);
                        yield return new($"친밀이 신뢰 이상인 장수가 {need}명 이상이다 (현재: {friends})",
                            friends >= need);
                        break;

                    // 승에서 「겨룬다」를 약속했으면 전 안에서 실제로 겨루므로 앞선 승리는 묻지 않는다.
                    case "duel" when stage == 2 &&
                        !(story.Seung.Options is { Length: 2 } o &&
                            o[Math.Clamp(Progress(world).Choice, 1, 2) - 1].Duel):
                        yield return new("단기접전에서 이긴 적이 있다", ReadDuelWins() > 0);
                        break;
                    case "duel10" when stage == 0:
                        int wins = ReadDuelWins();
                        yield return new($"단기접전 승리가 10회 이상이다 (현재: {wins})", wins >= 10);
                        break;
                }
            }
        }

        private (List<ChronicleCondition> Rows, bool Pair, bool Free) Conditions(GameWorld world)
        {
            var rows = new List<ChronicleCondition> { new("도시에 밤이 찾아왔다", IsCityNight()) };
            var hero = Hero(world);
            var partner = Partner(world);
            ushort city = mod.ProtagonistCity() ?? 0;
            var progress = Progress(world);
            bool pair = hero is { } h && partner is { } p && h.IsFemale != p.IsFemale;
            bool free = pair && hero!.Value.FreeRelationSlots(OfficerRelation.Spouse) > 0 &&
                        partner!.Value.FreeRelationSlots(OfficerRelation.Spouse) > 0;
            rows.Add(new("주인공과 상대가 서로 다른 성별이다", pair, Hidden: true));
            rows.Add(new("주인공과 상대 모두 배우자 자리가 남아 있다", free, Hidden: true));
            if (stage == 3 && hero is { } a && partner is { } b)
                rows.Add(new("두 사람이 부부·의형제·원수 사이가 아니다", a.Relation(b) == OfficerRelation.None,
                    Hidden: true));

            if (stage == 0 && story.Kind is null)
            {
                int region = CityRegion(city);
                string where = string.Join("·", story.Regions.Select(r => RegionNames[r]));
                rows.Add(new($"{where} 지방의 도시에 있다", story.Regions.Contains(region), Hidden: true));
                if (hero is { } self)
                    rows.Add(new($"주인공의 {StatName}이(가) 70 이상이다 (현재: {StatOf(self)})", StatOf(self) >= 70));
            }
            else if (stage > 0)
            {
                string first = progress.City != 0 ? world.City(progress.City).Name : "첫 만남의 도시";
                // 앞 단계 완료 여부와 시기·도시는 미발생 상태에서도 공개한다.
                rows.Add(new($"「{story.Group}」 {StageNames[stage - 1]} 단계를 마쳤다", progress.Stage >= stage));
                rows.Add(new($"{StageNames[stage - 1]} 사건 다음 달 이후다",
                    progress.Stage >= stage && MonthIndex(world) > progress.Month));
                rows.Add(new($"{first}에 있다", progress.City != 0 && city == progress.City));
            }

            if (hero is { } wind && story.Kind is { } kind)
            {
                // 바람 판 편: 네 단계 모두 그 편의 조건을 보인다(승·전이 「조건 없음」이 되지 않게).
                rows.AddRange(mod.WindSpouseConditions(kind, wind));
                rows.AddRange(ExtraConditions(world, wind, city));
                if (Swap)
                    rows.AddRange(SwapConditions(world, wind, city));
            }
            else if (hero is { } me)
            {
                int fame = FameOf(me), need = SpouseFameLadder[stage];
                rows.Add(new($"주인공의 {FameName}이(가) {need} 이상이다 (현재: {fame})", fame >= need));

                // 기의 10PK 고유 조건(술·자택·일기토 10승)은 숨은 조건이다. 승·전의 것은 보인다.
                rows.AddRange(ExtraConditions(world, me, city)
                    .Select(row => stage == 0 ? row with { Hidden = true } : row));
            }

            // 시험 표식 spouseall: 조건을 모두 충족으로 본다(단계·달·밤·지방 포함). 성별·배우자 수는 맺을 때 Bond 가 다시 막는다.
            if (mod.ConstructionProbe("spouseall"))
                rows = rows.Select(row => row with { Met = true }).ToList();
            return (rows, pair, free);
        }

        // 견희 편: 기는 견씨가 이 도시에 있어야 열리고(숨김, 이스터에그), 가짜 죽음 갈래의 전은 금이 들며, 결은 교체가 끝나야 열린다.
        private IEnumerable<ChronicleCondition> SwapConditions(GameWorld world, Officer hero, ushort city)
        {
            string? branch = mod.GyeonhuiBranch(hero);
            if (stage == 0)
            {
                yield return new("견씨와 만날 수 있다", branch is not null, Hidden: true);
                yield return new("견씨가 이 도시에 있다", branch is not null && mod.GyeonhuiMeetsHere(branch, city),
                    Hidden: true);
            }

            bool paid = RetryPaidSwap(branch, mod.LoadGyeonhuiSwap()?.State);
            if (stage == 2 && branch == "fake" && !paid && !mod.GyeonhuiReplaced())
            {
                uint money = mod.PlayerMoney();
                yield return new($"소지금이 {GyeonhuiFakeGold:N0} 이상이다 (현재: {money:N0})",
                    money >= GyeonhuiFakeGold);
            }

            if (stage == 3 && !paid)
                yield return new("견씨의 자리가 정리되었다", mod.GyeonhuiReplaced(), Hidden: true);
        }

        protected override ChronicleDefinition Describe(GameWorld world)
        {
            var (rows, _, _) = Conditions(world);
            var tale = Tale(world);

            // 견희 편은 교체 전에 견희 얼굴을 내보이지 않는다.
            bool showFace = world.TryGetOfficer(story.Id) is not null && (!Swap || mod.GyeonhuiReplaced());
            return new(ChronicleKind.Exchange, story.Group,
                $"{story.Group}{StageNames[stage]}" /* 원작 혼인 사건 제목처럼 게임 전용 가운뎃점 */, 0,
                Representatives: showFace ? [story.Id] : null,
                ResultPreview: stage == 3
                    ? ChronicleText.Format($"<keyword>{PartnerName(world)}</keyword>와(과) 혼인할 수 있다")
                    : ChronicleText.Format($"<keyword>{PartnerName(world)}</keyword>와(과)의 인연이 이어진다"))
            {
                Conditions = rows,
                Summary = Title(tale)
            };
        }

        protected override IEnumerable<ChronicleStep> Run(GameWorld world)
        {
            if (Hero(world) is not { } hero || Partner(world) is not { } partner)
                yield break;
            ChronicleResult Failure(string step, string reason)
            {
                var person = mod.AffiliationOf(story.Id);
                string line =
                    $"[혼인] {DateTime.Now:yyyy-MM-dd HH:mm:ss} {story.Group} {StageNames[stage]} {step} 실패 " +
                    $"{reason} 주인공={hero.Id} 상대={story.Id} 도시={mod.ProtagonistCity()} 상대도시={person?.CityId} "
                    +
                    $"신분={person?.RoleId} 세력={person?.ForceId} 관계={(int)hero.Relation(partner)} " +
                    $"남은자리={hero.FreeRelationSlots(OfficerRelation.Spouse)}/{partner.FreeRelationSlots(OfficerRelation.Spouse)}";

                try
                {
                    File.AppendAllText(Path.Combine(AppContext.BaseDirectory, "scripts", "mod_manager.log"),
                        line + Environment.NewLine);
                }
                catch (Exception error) when (error is IOException or UnauthorizedAccessException)
                {
                    System.Diagnostics.Trace.WriteLine($"{line} {error.Message}");
                }

                return new ChronicleResult(ChronicleText.Format($"{step} 실패. {reason}."));
            }

            // 목록을 연 뒤 밤·도시나 관계가 바뀐 경우에만 기록한다.
            if (Conditions(world).Rows.FirstOrDefault(row => !row.Met) is { } missing)
            {
                yield return Failure("사건 실행", $"충족하지 못한 조건은 「{missing.Text}」이다");
                yield break;
            }

            string heroName = world.Protagonist!.GetComponent<OfficerComponent>()!.Name;
            string name = PartnerName(world);
            var tale = Tale(world);
            string? branch = Branch(world);
            ushort here = mod.ProtagonistCity() ?? 0;

            if (Swap)
            {
                if (branch is null)
                    yield break;
                mod.DecideGyeonhui(branch, MonthIndex(world), here);

                // 바로 교체(재야·미발견)와 등장만(미등장·사망)은 기의 첫 장면 전에 견씨를 물러나게 한다. 견희는 결에서 세운다.
                bool retry = stage is 2 or 3 && RetryPaidSwap(branch, mod.LoadGyeonhuiSwap()?.State);
                if ((retry || stage == 0 && branch != "fake" && !mod.GyeonhuiReplaced()) && !mod.SwapGyeonhui(here))
                {
                    yield return Failure("견씨 교체", $"{mod.GyeonhuiSwapNote()}. 다음 밤에 다시 시도할 수 있다");
                    yield break;
                }

                // 이미 본 전의 장면과 지불을 반복하지 않는다. 구판의 결은 바로 청혼으로 이어진다.
                if (retry && stage == 2)
                {
                    world.SaveData.Set(Key, Progress(world) with { Stage = 3, Month = MonthIndex(world) });
                    yield return new ChronicleResult(
                        ChronicleText.Format("견씨의 자리가 정리되었다. 다음 달 이후 밤에 다시 만날 수 있다."));
                    mod.RefreshSpouseChronicles(force: true);
                    yield break;
                }
            }

            // 가짜 죽음 갈래는 교체 전까지 원작 견씨의 얼굴로 만난다.
            ushort face = Swap && branch == "fake" && !mod.GyeonhuiReplaced() ? HistoricalZhenId : story.Id;
            var spouseActor = SceneActor.FromOfficer(world.GetOfficer(face).GetComponent<OfficerComponent>()!);
            string Fill(string text) => text.Replace("{hero}", heroName).Replace("{name}", name);
            ChronicleScene Play(SpouseScene scene) => Speak(scene.Place, scene.Music, scene.Right, scene.Lines);
            ChronicleStage View(string place, string music, string right) =>
                new(SpousePlace(place), SpouseMusic(music), SceneActor.Protagonist, right switch
                {
                    "spouse" => spouseActor,
                    "soldier" => SceneActor.Soldier,
                    _ => SceneActor.CivilOfficer
                });
            ChronicleSpeech[] Speech(ChronicleStage view, IEnumerable<SpouseLine> lines) => lines.Select(line =>
            {
                string text = ChronicleText.Format(Fill(line.Text));
                return line.Who == "hero" ? view.Left(text) : view.Right(text);
            }).ToArray();

            ChronicleScene Speak(string place, string music, string right, IEnumerable<SpouseLine> lines)
            {
                var stageView = View(place, music, right);
                return stageView.Play(Speech(stageView, lines));
            }

            // 장면 안 두 단추 질문(축제·아내 술자리와 같은 원작 방식). lead 줄 뒤에 묻고, 고른 갈래 줄을 같은 장면에서 잇는다.
            ChronicleScene Ask(string place, string music, string right, IEnumerable<SpouseLine> lead, string question,
                string first, string second, IEnumerable<SpouseLine> firstLines, IEnumerable<SpouseLine> secondLines)
            {
                EventTalkLine Line(SpouseLine line) =>
                    new(0, 0, line.Who == "hero", ChronicleText.Format(Fill(line.Text)));
                var other = right switch { "spouse" => spouseActor, "soldier" => SceneActor.Soldier,
                    _ => SceneActor.CivilOfficer };
                var stageView =
                    new ChronicleStage(SpousePlace(place), SpouseMusic(music), SceneActor.Protagonist, other);
                List<EventTalkLine> lines =
                [
                    .. lead.Select(Line),
                    .. EventTalkLine.Question(0, 0, ChronicleText.Format(Fill(question)), Fill(first), Fill(second)),
                    EventTalkLine.Branch(0, 0, EventTalkControl.FirstAnswer),
                    .. firstLines.Select(Line),
                    EventTalkLine.Branch(0, 0, EventTalkControl.SecondAnswer),
                    .. secondLines.Select(Line),
                    EventTalkLine.Branch(0, 0, EventTalkControl.Join),
                ];

                return stageView.PlayLines(lines);
            }

            var progress = Progress(world);
            ushort city = mod.ProtagonistCity() ?? 0;
            void Save(SpouseProgress next) => world.SaveData.Set(Key, next);

            if (stage < 3)
            {
                var part = stage switch { 0 => tale.Ki, 1 => tale.Seung, _ => tale.Jeon };
                var scenes = stage == 2 ? (progress.Choice == 2 ? part.ScenesB : part.ScenesA) ?? part.Scenes
                    : part.Scenes;
                int choice = progress.Choice;
                if (part.Options is { Length: 2 } options)
                {
                    // 마지막 장면 끝에서 묻고, 두 갈래의 첫 장면 줄을 같은 장면 안에서 잇는다. 나머지 장면은 그 뒤에 튼다.
                    foreach (var scene in scenes[..^1])
                        yield return Play(scene);
                    var lead = scenes[^1];
                    var asked = Ask(lead.Place, lead.Music, lead.Right, lead.Lines,
                        part.Caption ?? "어떻게 하겠습니까?",
                        options[0].Label, options[1].Label,
                        options[0].Scenes.FirstOrDefault()?.Lines ?? [],
                        options[1].Scenes.FirstOrDefault()?.Lines ?? []);
                    yield return asked;
                    if (asked.Answer < 0)
                        yield break; // 고르지 않으면 완료로 적지 않는다(다시 실행할 수 있다).
                    choice = asked.Answer + 1;
                    foreach (var scene in options[choice - 1].Scenes.Skip(1))
                        yield return Play(scene);
                }
                else
                {
                    // 전: 승에서 「겨룬다」를 골랐으면 대사 도중 duel 줄에서 원작 장면 명령 800 그대로 단기접전을 연다.
                    // 이기면 그 뒤 줄, 지면 Loss 줄을 잇는다. 지면 이 단계를 마치지 않고 다음 달에 다시 도전한다.
                    bool duelStage = stage == 2 && tale.Seung.Options is { Length: 2 } promised &&
                                     promised[Math.Clamp(choice, 1, 2) - 1].Duel;
                    foreach (var scene in scenes)
                    {
                        int at = Array.FindIndex(scene.Lines, line => line.Who == "duel");
                        if (!duelStage || at < 0)
                        {
                            yield return Play(scene);
                            continue;
                        }

                        // 원작처럼 대사 → 승부 → 이긴·진 대사를 한 번에 잇는다(실행 직후 첫 단계여야 승부가 열린다).
                        var view = View(scene.Place, scene.Music, scene.Right);
                        var duel = view.Duel(story.Id, Speech(view, scene.Lines[..at]),
                            Speech(view, scene.Lines[(at + 1)..]),
                            Speech(view, scene.Loss ?? []));
                        yield return duel;
                        int month = MonthIndex(world);

                        if (duel.Result != PracticeResult.Won)
                        {
                            Save(progress with { Choice = choice, Month = month });
                            yield return new ChronicleResult(ChronicleText.Format(duel.Result == PracticeResult.Lost
                                ? $"<keyword>{name}</keyword>에게 졌다. 다음 달 이후 밤에 다시 겨룰 수 있다."
                                : $"<keyword>{name}</keyword>와(과)의 승부를 열지 못했다({duel.NativeCode}). 다음 달 이후 밤에 다시 겨룰 수 있다."));
                            mod.RefreshSpouseChronicles(force: true);
                            yield break;
                        }
                    }
                }

                // 가짜 죽음 갈래: 죽음이 꾸며지는 전의 마지막 장면 뒤에 값을 치르고 견씨를 물러나게 한다.
                if (Swap && stage == 2 && branch == "fake" && !mod.GyeonhuiReplaced())
                {
                    if (!mod.PayGyeonhuiGold())
                    {
                        yield return Failure("비용 지불",
                            $"금 {GyeonhuiFakeGold:N0}을 내지 못했다. 현재 소지금은 {mod.PlayerMoney():N0}이다");
                        yield break;
                    }

                    if (!mod.SwapGyeonhui(progress.City))
                    {
                        yield return Failure("견씨 교체",
                            $"{mod.GyeonhuiSwapNote()}. 다음 밤에 추가 비용 없이 다시 시도할 수 있다");
                        yield break;
                    }
                }

                Save(new(stage + 1, MonthIndex(world), stage == 0 ? city : progress.City, choice, null,
                    ChoiceHero: part.Options is { Length: 2 } ? hero.Id : progress.ChoiceHero));
                yield return new ChronicleResult(ChronicleText.Format(
                    $"<keyword>{name}</keyword>와(과)의 이야기가 이어진다. 다음 달 이후 밤에 다시 만날 수 있다."));
                mod.RefreshSpouseChronicles(force: true);
                yield break;
            }

            foreach (var scene in tale.Gyeol.Scenes[..^1])
                yield return Play(scene);
            var last = tale.Gyeol.Scenes[^1];

            // 청혼에 장면 안에서 답한다: 「함께 살겠다」 / 「다른 대답을 한다」 → 「생각할 시간을 달라」 / 「벗으로 남자」 → 벗이면 한 번 더 확인.
            var proposal = Ask(last.Place, last.Music, last.Right, last.Lines, tale.Gyeol.Proposal,
                "함께 살겠다", "다른 대답을 한다", tale.Gyeol.Accept, []);
            yield return proposal;
            if (proposal.Answer < 0)
            {
                yield return Failure("청혼", $"대답을 확인하지 못했다(응답값 {proposal.Answer})");
                yield break;
            }

            if (proposal.Answer == 1)
            {
                var other = Ask(last.Place, last.Music, "spouse", [], "그럼 어떻게 하겠습니까?",
                    "생각할 시간을 달라", "벗으로 남자", tale.Gyeol.Wait, []);
                yield return other;
                if (other.Answer != 1)
                {
                    if (other.Answer == 0)
                        Save(progress with { Month = MonthIndex(world) });
                    yield break;
                }

                // 벗으로 남으면 이 편이 끝나므로 한 번 더 묻는다.
                var sure = Ask(last.Place, last.Music, "spouse", [],
                    "정말 벗으로 남겠습니까? 이 이야기는 다시 열리지 않습니다.",
                    "벗으로 남는다", "다시 생각한다", tale.Gyeol.Decline, []);
                yield return sure;
                if (sure.Answer == 0)
                    Save(progress with { Stage = 4, End = "friend", EndHero = hero.Id });
                yield break;
            }

            string? Block() => MarriageBlock(hero.Relation(partner), hero.IsFemale == partner.IsFemale,
                hero.FreeRelationSlots(OfficerRelation.Spouse), partner.FreeRelationSlots(OfficerRelation.Spouse));
            if (Block() is { } reason)
            {
                yield return Failure("혼인", reason);
                yield break;
            }

            string? placement =
                mod.ProtagonistCity() != here ? "주인공의 도시가 바뀌었다" : mod.RaiseSpouse(story.Id, here);
            if (placement is not null)
            {
                yield return Failure("배우자 등장", placement);
                yield break;
            }

            if (!hero.Bond(partner, OfficerRelation.Spouse))
            {
                yield return Failure("혼인", Block() ?? "혼인 처리 후에도 게임에 부부 관계가 등록되지 않았다");
                yield break;
            }

            Save(progress with { Stage = 4, End = "married", Wed = MonthIndex(world), ResidenceChecked = true,
                EndHero = hero.Id });
            mod.AddDeed($"{name}와(과) 부부의 연을 맺었다", story.Id);
            yield return new ChronicleResult(ChronicleText.Format(Fill(tale.Gyeol.Result)));
        }
    }
}
