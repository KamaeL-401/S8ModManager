using S8.Scripting;

namespace S8.Titles;

// 난세의 암류 4단계: 전투 결과에 걸리는 비책(docs/design/Scheme_Battle_Timing.md). 지금은 절도지책 하나다.
//   출진 직전(MarchStarting): 승패도, 플레이어에게 묻는 출진·편성도 아직이다. 효과를 넣고 연출도 여기서 띄운다
//   (게임도 이 안에서 대화와 편성 화면을 띄운다).
//   출진 끝(MarchEnded): 전투 동안만 바꿔 둔 값을 되돌린다.
// AI 세력은 자기 출진 직전에 쓴다. 그달의 비책을 쓴 것이 되므로 뒤이은 달마다의 차례에서는 건너뛴다.
// 플레이어 세력은 평정 「비책」에서 미리 걸어 두고 출진한다(기간 비책과 같은 길).
// 절도의 효과(12PK 와 같다): 걸린 세력의 원군은 석 달 동안 장수당 3,000명, 한 전투에 네 부대까지만 나선다.
// 그 세력이 지킬 때의 원군도, 칠 때의 원군도 같다. 게임이 원군 부대를 짜는 자리에 한도를 건다(LimitMarchRelief).
public sealed partial class TitleMod
{
    // 전투 전에 쓴 비책.
    // Speaker 는 그 출진을 이끄는 장수(없으면 군주).
    private sealed record BattleSchemeUse(ushort Origin, ushort Target, WorkContext Context, TimedScheme Scheme,
        byte TargetForce, IReadOnlyList<ushort> Cities, TimedResult Result, ushort Speaker);


    // 고무: 부대를 이끄는 장수의 세력(전투 중 계산마다 불리므로 한 번 읽은 것은 들고 있는다).
    private readonly System.Collections.Concurrent.ConcurrentDictionary<ushort, byte> rallyForces = new();

    private void RegisterSchemeBattle()
    {
        World.BattleStatRequested += ApplySchemeRally;
        World.TacticUsesRequested += ApplySchemeArtless;
        World.MarchStarting += OnSchemeMarch;
        World.MarchConfirmed += OnSchemeMarchConfirmed;
        World.MarchEnded += OnSchemeMarchEnded;
        World.BattleReplayStarting += OnSchemeReplay;
    }

    private void UnregisterSchemeBattle()
    {
        World.BattleStatRequested -= ApplySchemeRally;
        World.TacticUsesRequested -= ApplySchemeArtless;
        World.SetForceUnitCapacity(null, 0);
        World.MarchStarting -= OnSchemeMarch;
        World.MarchConfirmed -= OnSchemeMarchConfirmed;
        World.MarchEnded -= OnSchemeMarchEnded;
        World.BattleReplayStarting -= OnSchemeReplay;
    }

    // 시험 표식(게임 폴더의 scripts\scheme-battle-probe)이 있으면 scripts\scheme-battle-probe.log 에 적는다.
    // 표식에 grant 라고 적혀 있으면 전투하는 AI 세력에 절도 재고를 채워 준다(AI 가 연구를 마칠 때까지 기다리지 않으려고).
    // grant 뒤에 비책 이름을 적으면 그 비책들을 채운다(예: grant rally throng).
    private string SchemeBattleProbe => Path.Combine(Context.GameDirectory, "scripts", "scheme-battle-probe");

    // 표식에 ask 가 있으면 누가 당하든 방책을 쓸지 묻는다(주인공이 군주가 아닌 시험 판에서 창을 띄워 보려고).
    private bool ProbeAsks =>
        File.Exists(SchemeBattleProbe) && File.ReadAllText(SchemeBattleProbe).Split().Contains("ask");

    // 표식에 eager 가 있으면 AI 가 부상병이 한 명만 있어도 치유·독천을 쓴다(3,000명이 쌓일 때까지 기다리지 않으려고).
    private int AiWoundedMinimum =>
        File.Exists(SchemeBattleProbe) && File.ReadAllText(SchemeBattleProbe).Split().Contains("eager") ? 1
        : Wounded.AiHealMinimum;

    private void ProbeSchemeBattle(string line)
    {
        if (Context is null) // 게임 밖 시험
            return;
        if (File.Exists(SchemeBattleProbe))
            File.AppendAllText(SchemeBattleProbe + ".log", $"{DateTime.Now:HH:mm:ss.fff} {line}{Environment.NewLine}");
    }

    private void GrantPlayerForProbe()
    {
        if (!File.Exists(SchemeBattleProbe) || PlayerForce() is not { } force)
            return;

        string[] words = File.ReadAllText(SchemeBattleProbe).Split();
        // reformclear: 시험 표식이 저장에 남긴 플레이어 세력의 기법(개방·책·점수)을 한 번 지운다.
        if (!probeReformBook && words.Contains("reformclear"))
        {
            var cleared = LoadResearch();
            SaveResearch(cleared with { Techniques = new(cleared.Techniques) { [force] = new TechniqueStock() } });
            probeReformBook = true;
            ProbeSchemeBattle($"시험용 기법 지움: 세력 {force}");
        }

        if (!probeReformBook &&
            (words.Contains("reformbook") || words.Contains("reformreference") || words.Contains("reformfull") ||
                words.Contains("reformnear")))
        {
            var state = LoadResearch();
            var stock = state.Techniques.GetValueOrDefault(force) ?? new TechniqueStock();
            if (words.Contains("reformnear"))
                state = SchemeResearch.CreditTechnique(state, force, SchemeResearch.BookPoints - 10 - stock.Points);
            stock = state.Techniques.GetValueOrDefault(force) ?? stock;

            var prepared = words.Contains("reformfull")
                ? stock with { Opened = CouncilReformNodes().Select(node => node.Key).ToArray() }
                : stock with { Books = stock.Books + words.Count(word => word == "reformbook") };

            if (words.Contains("reformreference"))
                prepared = prepared with { Opened = [
                    "3k_main_tech_fire_tier0_regional_commissioners",
                    "3k_main_tech_fire_tier1_garrison_conscripts",
                    "3k_main_tech_fire_tier1_military_markets",
                    "3k_main_tech_fire_tier2_convict_drafts",
                    "3k_main_tech_fire_tier2_retainer_armies"
                ] };

            SaveResearch(state with { Techniques = new(state.Techniques) { [force] = prepared } });
            probeReformBook = true;
            ProbeSchemeBattle(
                $"시험용 기법 상태: 세력 {force}, 개방 {prepared.Opened?.Length ?? 0}개, 개방서 {prepared.Books}권, 공방 연구 {prepared.Points}점");
        }

        // fortify:군주이름 — 그 군주의 세력에 본진강화를 고르고 연 것으로 한 번 둔다(수비전 방어시설 피해 시험용).
        if (!probeFortified && words.FirstOrDefault(word => word.StartsWith("fortify:")) is { } fortify &&
            CurrentRulers().FirstOrDefault(pair => OfficerName(pair.Value) == fortify["fortify:".Length..]) is
                { Value: > 0 } target)
        {
            const string key = "s8_unique_fortified_hq";
            var state = LoadResearch();
            var stock = state.Techniques.GetValueOrDefault(target.Key) ?? new TechniqueStock();
            var opened = stock.Opened ?? [];

            var fortified = state with { Techniques = new(state.Techniques)
            {
                [target.Key] = stock with { Founding = key, Opened = opened.Contains(key) ? opened : [.. opened, key] },
            } };

            SaveResearch(fortified);
            probeFortified = true;
            ProbeSchemeBattle($"시험용 본진강화: 세력 {target.Key} ({fortify["fortify:".Length..]})");
        }

        // army: 플레이어 세력에, armyall: 모든 세력에 사병운용을 연 것으로 한 번 둔다(징병 배분 시험용).
        if (!probeArmy && (words.Contains("army") || words.Contains("armyall")))
        {
            const string key = "s8_unique_private_army";
            var state = LoadResearch();
            byte[] targets = words.Contains("armyall") ? [.. CurrentRulers().Keys] : [force];

            foreach (byte armyForce in targets)
            {
                var stock = state.Techniques.GetValueOrDefault(armyForce) ?? new TechniqueStock();
                var opened = stock.Opened ?? [];
                if (!opened.Contains(key))
                    state = state with { Techniques =
                        new(state.Techniques) { [armyForce] = stock with { Opened = [.. opened, key] } } };
            }

            SaveResearch(state);
            probeArmy = true;
            ProbeSchemeBattle($"시험용 사병운용: 세력 {string.Join(",", targets)}, 주인공 " +
                $"{World.Protagonist?.GetComponent<OfficerComponent>()?.Id}");
        }

        // privates: 다른 세력에서 사병을 거느릴 수 있는 위명 장수마다 사병 1,000명을 한 번 둔다(AI 출진 시험용).
        if (!probePrivates && words.Contains("privates") &&
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) is { } titles)
        {
            int given = 0;
            foreach (var (id, title) in titles.ToArray())
            {
                if (title.Title is not { } name || !CanFieldPrivateTroops(referenceEffects[name]) ||
                    World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()
                    ?.Read().ForceId is not { } owner ||
                    owner == force)
                    continue;
                titles[id] = title with { PrivateSoldiers = 1000 };
                ++given;
            }

            World.SaveData.Set(SaveKey, titles);
            probePrivates = true;
            ProbeSchemeBattle($"시험용 사병: AI 장수 {given}명에게 1000명씩");
        }

        if (words.Contains("mine"))
            GrantForProbe(force);
        // hurt: 플레이어 세력의 첫 도시에 부상병 2,000명을 한 번 둔다(치유를 화면에서 보기 위한 시험용).
        if (words.Contains("hurt") && !probeHurt && CitiesOf(force).FirstOrDefault() is > 0 and var city)
        {
            probeHurt = true;
            World.SaveData.Set(WoundedKey, Wounded.Add(LoadWounded(), city, 2000));
            ProbeSchemeBattle($"시험용 부상병: 도시 {city} 2000");
        }

        // noprivilege: 주인공의 특권을 모두 쓴다(특권 없는 일반 장수의 거절을 화면에서 보기 위한 시험용).
        if (words.Contains("noprivilege") && World.Protagonist?.GetComponent<OfficerComponent>() is { } self)
            for (var officer = World.Officer(self.Id); officer.Privileges > 0;)
                officer.SpendPrivilege();
        // lastpetition: 주인공의 상주를 하나만 남긴다(마지막 상주로 비책을 쓰는 경우를 화면에서 보기 위한 시험용).
        if (words.Contains("lastpetition") && World.Protagonist?.GetComponent<OfficerComponent>() is { } petitioner &&
            World.Officer(petitioner.Id) is { Petitions: > 1 } left)
            left.Petitions = 1;

        // nopoints: 주인공의 전략P 를 0 으로 둔다(전략P 없는 거절을 화면에서 보기 위한 시험용).
        if (words.Contains("nopoints") && World.Protagonist?.GetComponent<OfficerComponent>() is { } pointless)
            World.Officer(pointless.Id).StrategyPoints = 0;
        // 고급 연구를 시험하려고 주인공 도시의 기술을 연구 조건까지 올린다.
        if (words.Contains("research") && SchemeContext() is { } researching)
            World.City(researching.City).Technology = SchemeWorkshop.RequiredTechnology;
    }

    private bool probeHurt;
    private bool probeReformBook, probeFortified, probePrivates, probeArmy;

    private void GrantForProbe(byte force)
    {
        if (!File.Exists(SchemeBattleProbe) ||
            File.ReadAllText(SchemeBattleProbe)
            .Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries) is not ["grant", .. var words])
            return;

        string[] listed =
            [.. words.Where(word =>
                word is not ("ask" or "mine" or "eager" or "hurt" or "noprivilege" or "lastpetition" or "nopoints"
                    or "research" or "prepare" or "reformbook" or "reformreference" or "reformfull" or "reformnear"
                    or "buildall" or "buildfast" or "buildother"))];
        string[] ids = listed.Length > 0 ? listed : [SchemeEffects.Cutoff];
        var state = LoadSchemes();
        string key = force.ToString();
        var stock = new Dictionary<string, int>(state.Stock);
        foreach (string id in ids)
            stock[$"{force}:{id}"] = 1;

        // prepare: 이간을 재고 없이 아는 상태로 둔다(고급 연구 카드의 준비 목표를 화면에서 보기 위한 시험용).
        if (words.Contains("prepare"))
        {
            ids = [.. ids, SchemeOperations.Alienation];
            stock[$"{force}:{SchemeOperations.Alienation}"] = 0;
        }

        SaveSchemes(state with
        {
            Known = new Dictionary<string, string[]>(state.Known)
                { [key] = [.. (state.Known.GetValueOrDefault(key) ?? []).Union(ids)] },
            Stock = stock,
        });
    }

    // 부대를 이끄는 장수의 세력.
    private byte? SchemeUnitForce(BattleStatRequest request)
    {
        if (request.Self.Officers.Count == 0)
            return null;

        ushort leader = request.Self.Officers[0];
        if (rallyForces.TryGetValue(leader, out byte force))
            return force;
        if (World.TryGetOfficer(leader)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is not { } own)
            return null;

        return rallyForces[leader] = own;
    }

    // 고무는 화면 전투와 지도에서 셈하는 전투(AI 세력끼리, 위임)를 함께 본다. 연환은 화면 전투의 이동 예산을 줄인다.
    private void ApplySchemeRally(BattleStatRequest request)
    {
        var active = activeEffects;
        bool move = request.Kind == BattleStatKind.Move;
        if ((!move &&
            request.Kind is not (BattleStatKind.Attack or BattleStatKind.Defense or BattleStatKind.MapAttack or
                BattleStatKind.MapDefense)) ||
            !active.Any(effect => effect.Scheme == (move ? SchemeEffects.Chain : SchemeEffects.Rally)) ||
            SchemeUnitForce(request) is not { } force)
            return;

        long delta = move
            ? SchemeEffects.ChainDelta(active, force, SchemeMonth(), request.Amount)
            : SchemeEffects.RallyDelta(active, force, SchemeMonth(), request.Amount);
        request.Delta += delta;
        if (move && delta != 0 && chainProbed.Add(request.Self.Officers[0]))
            ProbeSchemeBattle(
                $"연환: 세력 {force} 장수 {request.Self.Officers[0]} 이동 예산 {request.Amount}→{request.Amount + delta} (칸 비용 {request.StepCost})");
    }

    // 연환이 먹은 부대를 시험 기록에 한 번씩만 적는다.
    private readonly HashSet<ushort> chainProbed = [];

    // 무책: 걸린 세력의 부대는 전법마다 횟수를 1씩 덜 들고 전투를 시작한다.
    private void ApplySchemeArtless(BattleStatRequest request)
    {
        var active = activeEffects;
        if (!active.Any(effect => effect.Scheme == SchemeEffects.Artless) ||
            SchemeUnitForce(request) is not { } force ||
            SchemeEffects.ArtlessUses(active, force, SchemeMonth(), (int)request.Amount) is not { } uses)
            return;

        request.StartingUses = Math.Min(request.StartingUses ?? uses, uses);
        ProbeSchemeBattle($"무책: 세력 {force} 장수 {request.Self.Officers[0]} 전법 횟수 {request.Amount}→{uses}");
    }

    private void OnSchemeMarch(MarchInfo march)
    {
        rallyForces.Clear();
        chainProbed.Clear();
        if (march.TargetCity == 0 || CityForce(march.OriginCity) is not { } attacker ||
            CityForce(march.TargetCity) is not { } defender || attacker == defender)
            return;

        ProbeSchemeBattle($"출진 직전 {march.OriginCity}→{march.TargetCity} 세력 {attacker}→{defender} " +
            $"군주 {CityAffiliationOf(march.OriginCity).LordId}→{CityAffiliationOf(march.TargetCity).LordId} 플레이어 세력 {PlayerForce()}");
        var use = UseAiCutoff(march, attacker, defender);
        if (use is null)
            UseAiOwn(attacker, defender, attacking: true, march);

        // 플레이어가 편성창에서 출진을 접을 수 있는 동안에는 수비 쪽이 쓰지 않는다. 확정되면 쓴다.
        if (!march.AwaitsPlayer)
            UseAiOwn(defender, attacker, attacking: false, march);
        int month = SchemeMonth();
        bool defenderCut = SchemeEffects.IsCutOff(activeEffects, defender, month);
        bool attackerCut = SchemeEffects.IsCutOff(activeEffects, attacker, month);

        if (defenderCut || attackerCut)
        {
            World.LimitMarchRelief(SchemeEffects.CutoffReliefSoldiers, SchemeEffects.CutoffReliefUnits, defenderCut,
                attackerCut);
            ProbeSchemeBattle($"원군 한도: 수비 {defenderCut} 공격 {attackerCut}");
        }

        if (use is not null && ShowSchemeReport(attacker, defender))
            PresentBattleScheme(use);
        else if (PungunRules.Current.Schemes.ReportLevel != 3 && PlayerForce() is { } player &&
            ((defenderCut && defender == player) || (attackerCut && attacker == player)))
            EventEffects.Say(World, MessengerOfficer,
                $"보고드립니다. 절도지책에 걸려 있어 우리 원군은 {CutoffLimit}만 나설 수 있습니다.");
    }

    private static string CutoffLimit =>
        $"장수당 {SchemeEffects.CutoffReliefSoldiers:N0}명, {SchemeEffects.CutoffReliefUnits}부대까지";

    private List<ushort> ReliefCities(ushort target, byte defender) =>
        [.. World.City(target).AdjacentCityIds.Distinct().Where(city => city != target && CityForce(city) == defender)];

    // 그 세력의 비책을 AI 가 정하는가: 플레이어 세력이 아닐 때만이다. 플레이어 세력의 비책 재고는 플레이어가
    // 평정에서 직접 쓴다(주인공이 맡지 않은 다른 전선의 출진에서도 저절로 쓰지 않는다).
    private bool AiDecides(byte force) => force != PlayerForce();

    // 전투 직전의 형편: 공격이면 나가는 도시 병력 대 맞는 도시 병력과 그 원군, 수비면 맞는 도시와 원군 도시의
    // 병력 대 나가는 도시 병력.
    private SchemeAi.BattleOdds OddsOf(MarchInfo march, byte attacker, byte defender, bool attacking)
    {
        long origin = World.City(march.OriginCity).Troops, target = World.City(march.TargetCity).Troops;
        long relief = ReliefCities(march.TargetCity, defender).Sum(city => World.City(city).Troops);
        return attacking ? new(origin, target, relief) : new(target + relief, origin);
    }

    // 전투 직전에 AI 세력이 자기 세력용 비책(고무·용중)을 건다. 그달의 비책을 아직 쓰지 않았을 때만 쓰인다.
    // 상대가 플레이어 세력이면 상대에게 거는 비책(연환·무책)도 함께 견준다. 쓸 수 있는 것 가운데 걸었을 때 이길
    // 가능성이 가장 많이 오르는 것을 쓰고, 오르는 양이 작으면(뻔한 싸움) 아낀다(SchemeAi.ChooseBattleScheme).
    private void UseAiOwn(byte force, byte opponent, bool attacking, MarchInfo march)
    {
        if (!AiDecides(force))
            return;

        GrantForProbe(force);
        if (CitiesOf(force).Select(own => CityAffiliationOf(own).LordId).OfType<ushort>()
            .FirstOrDefault() is not (> 0 and var lord) ||
            World.TryGetOfficer(lord)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not { } lordCity)
            return;

        var context = new WorkContext(force, lordCity, lord, true, 0, 0, World.Officer(lord).ActionPoints);
        bool againstPlayer = opponent == PlayerForce();
        var usable = SchemeEffects.OwnBeforeBattle(attacking).Select(id => (id, target: force))
            .Concat(againstPlayer ? SchemeEffects.EnemyBeforeBattle.Select(id => (id, target: opponent)) : [])
            .Where(pair => CheckTimed(context, SchemeEffects.Find(pair.id)!, pair.target, CitiesOf(pair.target),
                command: false) is null)
            .ToList();
        if (usable.Count == 0)
            return;

        var odds = OddsOf(march, attacking ? force : opponent, attacking ? opponent : force, attacking);
        string? chosen = SchemeAi.ChooseBattleScheme(usable.Select(pair => pair.id), odds);
        ProbeSchemeBattle($"전투 직전 비책 견줌: 세력 {force} ({(attacking ? "공격" : "수비")}) 병력 {odds.Own} 대 " +
            $"{odds.Enemy}+원군 {odds.EnemyRelief} 기대값 " +
            string.Join(",", usable.Select(pair => $"{pair.id}:{SchemeAi.BattleGain(pair.id, odds)}"))
            + $" 고름 {chosen ?? "아낌"}");
        if (chosen is null)
            return;

        var (id, target) = usable.First(pair => pair.id == chosen);
        var scheme = SchemeEffects.Find(id)!;
        if (ResolveTimed(context, scheme, lordCity, target, CitiesOf(target), counter: false, 0,
            command: false) is null)
            return;

        ProbeSchemeBattle($"{scheme.Name} 사용: 세력 {force}→{target} ({(attacking ? "공격" : "수비")})");
        if (ShowSchemeReport(force, target, opponent))
            PresentBattleActivation(scheme, force, target);
    }

    // 적의 자기 강화와 아군에 걸린 약화를 같은 발동 연출과 전령 보고로 보여 준다.
    private void PresentBattleActivation(TimedScheme scheme, byte force, byte target)
    {
        SetSchemeEffects();
        // 남기지 않는다: 남긴 폭풍은 중간 지도가 열려야 풀리는데, 이 연출 뒤에는 지도가 열리지 않아 도시 화면에
        // 소용돌이가 3분 동안 남았다(12-15).
        if (!World.ShowActivation(TimedTitle(scheme), scheme.Name, scheme.Summary, closed: After,
                overCouncilMenu: false))
            After();

        void After()
        {
            string report = target == force
                ? $"{ForceName(force)}이(가) {scheme.Name}을 시행했습니다. 그 세력은 {TimedEffectText(scheme)}."
                : $"{ForceName(force)}이(가) 우리 세력에 {scheme.Name}을 걸었습니다. 우리 세력은 {TimedEffectText(scheme)}.";
            EventEffects.Say(World, MessengerOfficer, report);
            ProbeSchemeBattle($"{scheme.Name} 연출 끝: 세력 {force}");
        }
    }

    // AI 가 정하는 출진 직전에 절도를 건다. 묶을 원군이 없으면 아끼고, 주인공이 맡은 도시의 출진에는 쓰지 않는다
    // (플레이어가 평정에서 직접 건다). 당하는 쪽이 플레이어이고 방책이 있으면 쓸지 묻는다.
    private BattleSchemeUse? UseAiCutoff(MarchInfo march, byte attacker, byte defender)
    {
        if (!AiDecides(attacker))
            return null;

        GrantForProbe(attacker);
        GrantForProbe(defender);
        var scheme = SchemeEffects.Find(SchemeEffects.Cutoff)!;
        if (SchemeWorkshop.StockOf(LoadSchemes(), attacker, scheme.Id) < 1 ||
            CitiesOf(attacker).Select(city => CityAffiliationOf(city).LordId).OfType<ushort>()
            .FirstOrDefault() is not (> 0 and var lord) ||
            World.TryGetOfficer(lord)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not { } lordCity)
            return null;

        var cities = TimedCities(scheme, march.OriginCity, attacker, defender);
        if (!cities.Contains(march.TargetCity) ||
            !ReliefCities(march.TargetCity, defender).Any(city => World.City(city).Troops > 0))
            return null;

        var context = new WorkContext(attacker, lordCity, lord, true, 0, 0, World.Officer(lord).ActionPoints);
        if (CheckTimed(context, scheme, defender, cities, command: false) is not null)
            return null;

        // 원군을 묶어 이길 가능성이 오르는 양이 작거나, 고무·용중이 더 나으면 그쪽에 이달의 비책을 남긴다.
        var odds = OddsOf(march, attacker, defender, attacking: true);
        var schemes = LoadSchemes();
        int gain = SchemeAi.BattleGain(scheme.Id, odds);
        int own = SchemeEffects.OwnBeforeBattle(true).Where(id => SchemeWorkshop.StockOf(schemes, attacker, id) >= 1)
            .Select(id => SchemeAi.BattleGain(id, odds)).DefaultIfEmpty(0).Max();

        if (gain < SchemeAi.BattleGainMinimum || gain < own)
        {
            ProbeSchemeBattle($"절도 아낌: 세력 {attacker} 기대값 {gain} 고무·용중 {own}");
            return null;
        }

        var affiliation = CityAffiliationOf(cities[0]);
        int counterIntelligence = (affiliation.GovernorId ?? affiliation.LordId) is { } responder
            ? World.Officer(responder).Intelligence
            : SchemeOperations.DefaultDefenderIntelligence;
        if (ResolveTimed(context, scheme, march.OriginCity, defender, cities,
            AskCutoffGuard(context, scheme, defender, cities,
                counterIntelligence), counterIntelligence, command: false) is not { } result)
            return null;

        // 말하는 이는 그 출진을 이끄는 장수다. 게임이 알려 주지 않았거나 그 세력 사람이 아니면 군주가 말한다.
        ushort speaker = march.Commander != 0 &&
                         World.TryGetOfficer(march.Commander)?.GetComponent<OfficerAffiliationComponent>()
                         ?.Read().ForceId == attacker
            ? march.Commander
            : lord;
        ProbeSchemeBattle($"절도 사용: 세력 {attacker}→{defender} 도시 {string.Join(",", cities)} " +
            $"대응 {result.Counter?.Countered.ToString() ?? "없음"} 지휘 {march.Commander} 말하는 이 {speaker}");
        return new(march.OriginCity, march.TargetCity, context, scheme, defender, cities, result, speaker);
    }

    // 방책으로 대응할지. 플레이어가 정하는 도시가 당하고 방책 재고가 있으면 묻는다(달마다 한 번, 기간 비책과
    // 같은 규칙). 이 자리는 게임이 기다려 주므로 답을 바로 받는다. 묻지 못하면 대응한다.
    private bool AskCutoffGuard(WorkContext context, TimedScheme scheme, byte defender, IReadOnlyList<ushort> cities,
        int counterIntelligence)
    {
        int month = SchemeMonth();
        var ops = LoadSchemeOps();
        if (!SchemeEffects.CanCounter(LoadSchemes(), defender, scheme.Counter) ||
            !(PlayerDecidesCounter(defender, cities) || ProbeAsks) ||
            !SchemeOperations.MayAsk(ops, defender, month))
            return true;

        World.SaveData.Set(SchemeOpsKey, SchemeOperations.MarkAsked(ops, defender, month));
        if (ShowSchemeReport(context.Force, defender))
            EventEffects.Say(World, MessengerOfficer,
                $"큰일입니다! {ForceName(context.Force)}의 {OfficerName(context.Officer)}이(가) 우리 세력에 {scheme.Name}을 걸어 왔습니다.");
        int chance = SchemeOperations.CounterChance(counterIntelligence, World.Officer(context.Officer).Intelligence);
        int stock = SchemeWorkshop.StockOf(LoadSchemes(), defender, scheme.Counter!);
        bool? answer = World.AskConfirm(
            $"{ForceName(context.Force)}의 {scheme.Name}에 대응해 「{SchemeName(scheme.Counter!)}」을 발동하시겠습니까?\n(막을 확률 {chance}%, 재고 {stock}→{stock - 1})");
        ProbeSchemeBattle($"방책 물음: 답 {answer?.ToString() ?? "묻지 못함"}");

        return answer ?? true;
    }

    private void OnSchemeMarchConfirmed(MarchInfo march)
    {
        if (CityForce(march.OriginCity) is not { } attacker || CityForce(march.TargetCity) is not { } defender ||
            attacker == defender)
            return;
        ProbeSchemeBattle($"출진 확정 {march.OriginCity}→{march.TargetCity}");
        UseAiOwn(defender, attacker, attacking: false, march);
    }

    private void OnSchemeMarchEnded(MarchInfo march) =>
        ProbeSchemeBattle($"출진 끝 {march.OriginCity}→{march.TargetCity}");

    private void OnSchemeReplay(BattleReplayInfo replay) =>
        ProbeSchemeBattle(
            $"재생 직전 {replay.AttackerCity}→{replay.DefenderCity} 공격 {(replay.AttackerWon ? "승" : "패")}");

    // 발동 연출 → 출진을 이끄는 장수의 대사 → 걸린 세력의 도시 지도 → 전령의 보고(기간 비책과 같은 차례).
    private void PresentBattleScheme(BattleSchemeUse use)
    {
        SetSchemeEffects();
        if (!World.ShowActivation(TimedTitle(use.Scheme), use.Scheme.Name, use.Scheme.Summary,
                lingers: use.Result.Counter is not { Countered: true }, closed: After, overCouncilMenu: false))
            After();

        void After()
        {
            EventEffects.Say(World, use.Speaker,
                $"{ForceName(use.TargetForce)}의 길을 모두 끊어라. 원군이 모이기 전에 {CityName(use.Target)}을(를) 친다!");
            World.ShowCityMap([.. use.Cities], overCouncilMenu: false);
            EventEffects.Say(World, MessengerOfficer, BattleSchemeReport(use));
            ProbeSchemeBattle($"절도 연출 끝 {use.Origin}→{use.Target}: {BattleSchemeReport(use)}");
        }

        RequestNextPending();
    }

    // 전령이 읽는 결과. 우리가 당한 것과 남의 세력끼리의 일을 구분해 말한다(플레이어 세력은 평정에서 건다).
    private string BattleSchemeReport(BattleSchemeUse use)
    {
        string user = ForceName(use.Context.Force), target = ForceName(use.TargetForce);
        string city = CityName(use.Target), guard = SchemeName(use.Scheme.Counter!);
        string counter = use.Result.Counter is { } outcome
            ? $"({guard} {(outcome.Countered ? "성공" : "실패")}, 막을 확률 {outcome.Chance}%)"
            : "";
        bool ours = use.TargetForce == PlayerForce();
        if (use.Result.Counter is { Countered: true })
            return ours
                ? $"보고드립니다. {user}이(가) {city}을(를) 치며 {use.Scheme.Name}을 걸었으나 {guard}으로 막아 냈습니다{counter}. 원군의 길은 열려 있습니다."
                : $"보고드립니다. {user}이(가) {city}을(를) 치며 {use.Scheme.Name}을 걸었으나 {target}의 {guard}에 막혔습니다.";

        string limit = $"{use.Scheme.Months}개월 동안 원군은 {CutoffLimit}만 나섭니다";
        return ours
            ? $"큰일입니다! {user}이(가) {city}(으)로 쳐들어오며 {use.Scheme.Name}으로 길을 끊었습니다{counter}. {limit}."
            : $"보고드립니다. {user}이(가) {city}을(를) 치며 {use.Scheme.Name}으로 {target}의 길을 끊었습니다. {limit}.";
    }
}
