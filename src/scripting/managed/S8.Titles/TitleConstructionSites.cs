using System.Collections.Concurrent;
using System.Text.Json;
using System.Text.Json.Serialization;
using S8.Scripting;

namespace S8.Titles;

// 구주의 번영: 공사 중인 시설을 도시 화면에 「건설 중」 아이콘으로 보이고, 그 시설의 내정 명령을 「건설」 하나로 바꾼다.
// 특수 시설(새로 짓는 건설형)은 빈 판에 뜬다. 목표치에 닿은 공사는 다음 달 첫날 완공하고, 그때부터 완공한 단계의
// 아이콘(기존 시설은 원래 명령으로 돌아감)이 된다. 「건설」은 공방 「연구」처럼 게임의 기술 실행 화면을 빌려 주인공이
// 한 번 공사를 하고, 정치에 따라 진척이 오른다(Construction.RunGain).
public sealed partial class TitleMod
{
    private readonly HashSet<string> cityIconsSent = [];
    private static readonly string[] CityIconPieces =
        ["text-normal", "text-hi", "text-dim", "base-normal", "base-hi", "base-dim", "frame-gold", "frame-white"];

    // 「건설」 한 번: 누른 도시·카드와 이번 실행의 진척. 「운용」이면 Operation 에 올릴 값이 있다.
    private (ushort City, int Index, int Gain, int Link, IReadOnlyList<(OperationValue Value, int Amount)>? Operation)?
        constructionRun;
    private bool constructionLinked;

    // 판 시작에 보낼 아이콘 조각을 모드를 읽을 때 뒤쪽에서 미리 풀어 둔다(게임은 그동안 로고 영상 전 준비 중이다).
    // 판이 먼저 시작하면 SendCityIcon 이 지금처럼 직접 읽는다.
    private readonly ConcurrentDictionary<string, byte[][]> preloadedCityIcons = new();

    private void PreloadCityIcons()
    {
        string table = Asset("unique-facilities.json");
        Task.Run(() =>
        {
            try
            {
                var keys = OriginalIcons.Select(each => each.Icon).ToList();
                if (File.Exists(table))
                    keys.AddRange(JsonSerializer.Deserialize<UniqueFacilityTable>(File.ReadAllText(table),
                            new JsonSerializerOptions(JsonSerializerDefaults.Web) { Converters =
                                { new JsonStringEnumConverter() } })!
                        .Facilities.Select(facility => facility.Key));
                foreach (string key in keys)
                    if (ReadCityIcon(key) is { } pieces)
                        preloadedCityIcons.TryAdd(key, pieces);
            }
            // 다 읽기 전에 모드를 내렸거나 파일이 상했다. 미리 읽기는 덤이라 여기서는 넘기고, 판 시작에
            // SendCityIcon 이 같은 파일을 직접 읽다가 같은 오류를 제 자리에서 낸다.
            catch (Exception error) when (error is ObjectDisposedException or IOException or InvalidDataException
                or JsonException)
            {
            }
        });
    }

    private byte[][]? ReadCityIcon(string key)
    {
        string folder = CityIconFolder(key);
        return CityIconPieces.All(piece => textures.Exists(Path.Combine(folder, piece + ".g1t")))
            ? CityIconPieces.Select(piece => textures.Read(Path.Combine(folder, piece + ".g1t"))).ToArray()
            : null;
    }

    private void RegisterConstructionSites()
    {
        PreloadCityIcons();
        World.SessionStarted += OnConstructionSession;
        World.MonthChanged += CompleteConstruction;
        World.CityIncomeAdjusting += ApplyUniqueIncome;
        if (World.Date is not null) // 게임 중에 모드를 다시 읽었다
            PushConstructionSites(LoadConstruction());
    }

    private void UnregisterConstructionSites()
    {
        World.SessionStarted -= OnConstructionSession;
        World.MonthChanged -= CompleteConstruction;
        World.CityIncomeAdjusting -= ApplyUniqueIncome;
        World.ClearCityFacilitySites();
        World.ClearCityDomesticBonuses();
        World.ClearCityMilitaryBonuses();
    }

    private void OnConstructionSession(ulong session)
    {
        foreach (var (city, facility) in UniqueFacilities())
            ProbeSchemeBattle($"고유 시설: 도시 {city} {World.City(city).Name} {facility.Name}");
        PushConstructionSites(LoadConstruction());
    }

    private void SaveConstruction(Dictionary<ushort, ConstructionSlot[]> all)
    {
        World.SaveData.Set(ConstructionSaveKey, all);
        PushConstructionSites(all);
    }

    private string CityIconFolder(string key) => Path.Combine(Context.AssetDirectory, "textures", "city-icons", key);

    private bool SendCityIcon(string key)
    {
        if (cityIconsSent.Contains(key))
            return true;

        // 보낸 바이트는 네이티브가 복사해 두므로 미리 읽은 것은 꺼내며 버린다.
        var pieces = preloadedCityIcons.TryRemove(key, out var ready) ? ready : ReadCityIcon(key);
        if (pieces is null || !World.SetCityFacilityIcon(new(key, pieces)))
            return false;

        cityIconsSent.Add(key);
        return true;
    }

    // 모든 도시의 자리를 다시 놓는다. 그림이 없는 아이콘은 게임 그림으로 둔다.
    private int ConstructionMonth => World.Date is { } date ? date.Year * 12 + date.Month : 0;

    private int ProtagonistPolitics() =>
        World.Protagonist?.GetComponent<OfficerComponent>()?.Id is { } self ? World.Officer(self).Politics : 0;

    private static readonly (FacilityBoost Boost, CityValue Value)[] DomesticBoosts =
    [
        (FacilityBoost.Development, CityValue.Development), (FacilityBoost.Commerce, CityValue.Commerce),
        (FacilityBoost.PublicOrder, CityValue.PublicOrder), (FacilityBoost.Defense, CityValue.Defense),
        (FacilityBoost.Technology, CityValue.Technology),
    ];

    private static readonly (FacilityBoost Boost, CityMilitary Kind)[] MilitaryBoosts =
    [
        (FacilityBoost.Recruit, CityMilitary.Recruit), (FacilityBoost.CavalryCost, CityMilitary.CavalryCost),
        (FacilityBoost.ShipCost, CityMilitary.ShipCost), (FacilityBoost.SiegeCost, CityMilitary.SiegeCost),
        (FacilityBoost.DiplomacyGift, CityMilitary.DiplomacyGift),
        (FacilityBoost.TavernReward, CityMilitary.TavernReward),
    ];

    // 완공 시설의 내정·군사 가산을 도시마다 네이티브에 건다(한도는 지금 도시 한도, 치안은 100). 달마다 다시 건다.
    // 고유 시설의 가산은 건설 시설 가산의 합(한도 BoostCap)에 따로 더한다.
    private void PushCityBoosts(IReadOnlyDictionary<ushort, ConstructionSlot[]> all)
    {
        World.ClearCityDomesticBonuses();
        World.ClearCityMilitaryBonuses();
        var facilities = FacilityTable();
        var upkeep = new Dictionary<ushort, int>();
        var morale = new Dictionary<ushort, int>();

        foreach (ushort city in all.Keys.Union(UniqueFacilities().Keys))
        {
            var boosts = new Dictionary<FacilityBoost, int>(Construction.CityBoosts(Construction.SlotsOf(all, city),
                facilities));
            if (boosts.TryGetValue(FacilityBoost.GrainUpkeep, out int cut))
                upkeep[city] = cut;
            if (boosts.TryGetValue(FacilityBoost.OpeningMorale, out int drilled))
                morale[city] = drilled;
            if (UniqueFacilityOf(city) is { } unique && Construction.UniqueBoost(unique.Kind) is { } kind &&
                CityAffiliationOf(city).ForceId is not null)
                boosts[kind] = boosts.GetValueOrDefault(kind) + unique.Percent;
            if (boosts.Count == 0)
                continue;

            foreach (var (boost, military) in MilitaryBoosts)
                if (boosts.TryGetValue(boost, out int share))
                    World.SetCityMilitaryBonus(city, military, share);
            var handle = World.City(city);
            foreach (var (boost, value) in DomesticBoosts)
                if (boosts.TryGetValue(boost, out int percent))
                    World.SetCityDomesticBonus(city, value, percent, value switch
                    {
                        CityValue.Development => handle.DevelopmentLimit, CityValue.Commerce => handle.CommerceLimit,
                        CityValue.Defense => handle.DefenseLimit, CityValue.Technology => handle.TechnologyLimit,
                        _ => 100,
                    });
        }

        grainUpkeepCut = upkeep; // 수입 사건은 다른 스레드에서도 오므로 통째로 바꾼다
        drillOpeningMorale = morale;
    }

    // 비책(준비 포함)·방책 연구가 진행되는 도시의 연구 공방·계략부 가산.
    private int ResearchFacilityPercent(ushort city, ResearchTrack track)
    {
        var boost = track.Base() switch
        {
            ResearchTrack.Scheme => FacilityBoost.SchemeResearch,
            ResearchTrack.Guard => FacilityBoost.GuardResearch,
            _ => (FacilityBoost?)null,
        };

        return boost is { } kind && LoadConstruction().TryGetValue(city, out var slots)
            ? Construction.CityBoosts(slots, FacilityTable()).GetValueOrDefault(kind)
            : 0;
    }

    // 원래 도시 시설(Lv.1)을 사용자 그림으로 바꾼다(사용자 결정 2026-11-27, 기획서의 「Lv.1 은 원래 아이콘」 대신).
    // 도시 0 자리는 모든 도시의 기본 그림이고, 11 은 시설 9 가 여관인 도시의 것이다. 증축·공사 중 자리가 있으면 그쪽이 앞선다.
    private static readonly (byte Facility, string Icon)[] OriginalIcons =
    [
        (2, "palace-1"), (3, "village-1"), (4, "market-1"), (5, "camp-1"), (6, "workshop-1"), (7, "gate-1"),
        (8, "tavern-1"), (9, "residence-1"), (10, "shrine-1"), (11, "inn-1"),
    ];

    private void PushConstructionSites(IReadOnlyDictionary<ushort, ConstructionSlot[]> all)
    {
        PushCityBoosts(all);
        World.ClearCityFacilitySites();
        foreach (var (facility, icon) in OriginalIcons)
            if (SendCityIcon(icon))
                World.SetCityFacilitySite(0, facility, new(icon, CityFacilityMenu.Original));
        var facilities = FacilityTable();
        int politics = ProtagonistPolitics(), month = ConstructionMonth;
        foreach (var (city, slots) in all)
            foreach (var (facility, site) in Construction.Sites(slots, facilities, month,
                         built => Construction.DescribeOperation(built, politics)))
                World.SetCityFacilitySite(city, facility,
                    site.Icon is { } icon && !SendCityIcon(icon) ? site with { Icon = null } : site);
        PushUniqueSites(all, politics, month); // 빈 판은 고유 시설이 차지한다
    }

    private void CompleteConstruction(MonthChangedInfo month)
    {
        var saved = LoadConstruction();
        var all = AdvanceConstructionDuty(saved, month);
        var facilities = FacilityTable();
        var completed = all.ToDictionary(pair => pair.Key, pair => Construction.Complete(pair.Value, facilities));
        SaveConstructionDuty(ConstructionDuties.Prune(LoadConstructionDuty(), completed, facilities));
        foreach (var (city, slots) in completed)
            for (int index = 0; index < slots.Length; ++index)
                if (slots[index].Built != all[city][index].Built)
                    ProbeSchemeBattle(
                        $"건설 완공: 도시 {city} 카드 {index} {slots[index].Line} Lv.{slots[index].Built}");
        if (completed.Any(pair => !pair.Value.SequenceEqual(saved[pair.Key])))
            SaveConstruction(completed);
        else
            PushConstructionSites(all); // 「운용」은 달마다 다시 켜진다
    }

    // 「건설」이 눌렸다(request.Card = 시설 번호, request.Officer = 도시). 주인공이 그 도시에 있고 공사가 목표치 전이면
    // 실행 값을 답한다(답하지 않으면 실행하지 않는다).
    private void OnConstructionRun(WorkResearchRequest request)
    {
        switch (request.Action)
        {
            case WorkResearchAction.ConstructionLinked:
                constructionLinked = true;
                return;
            case WorkResearchAction.ConstructionRan:
                ApplyConstructionRun();
                return;
            case WorkResearchAction.ConstructionRunEnded:
                constructionRun = null;
                constructionLinked = false;
                return;
        }

        constructionRun = null;
        constructionLinked = false;
        if (StartUniqueOperation(request))
            return;

        ushort city = request.Officer;
        var slots = Construction.SlotsOf(LoadConstruction(), city);
        var facilities = FacilityTable();
        int index = Enumerable.Range(0, slots.Length)
            .FirstOrDefault(each => Construction.FacilityNumber(each, slots[each]) == request.Card, -1);

        if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id is { } operatorId &&
            World.Protagonist.GetComponent<OfficerAffiliationComponent>()?.Read().CityId == city && index >= 0 &&
            Construction.Operable(slots[index], index, facilities, ConstructionMonth) is { } operated)
        {
            StartOperation(city, index, operated.Key,
                Construction.Operation(operated, World.Officer(operatorId).Politics));
            return;
        }

        if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id is not { } self ||
            World.Protagonist.GetComponent<OfficerAffiliationComponent>()?.Read().CityId != city || index < 0 ||
            Construction.Building(slots[index], index, facilities) is not { } facility ||
            Construction.Ready(slots[index], index, facilities))
        {
            ProbeSchemeBattle($"건설 실행 거절: 도시 {city} 시설 {request.Card} 카드 {index}");
            World.SetConstructionRun(null);
            return;
        }

        int gain = Construction.RunGain(World.Officer(self).Politics);
        int link = Construction.LinkGain(gain);
        string picture = Asset("construction-caption.g1t");
        constructionRun = (city, index, gain, link, null);

        // 이름은 실행 창의 값 이름 칸(「개발」 자리, 두 글자)에도 들어가므로 짧게 둔다.
        World.SetConstructionRun(new("건설", textures.Exists(picture) ? textures.Read(picture) : null,
            slots[index].Points, Construction.Goal(facility), gain, 0, link));
        ProbeSchemeBattle(
            $"건설 실행: 도시 {city} 카드 {index} {facility.Key} {slots[index].Points}/{Construction.Goal(facility)} +{gain}");
    }

    // 「건설」 실행이 끝났다(action 17, 연계는 그 앞에 19 로 온다): 진척을 더한다. 빌린 실행은 그 시설의 내정이라
    // 끝난 뒤 게임이 도시 명령 화면으로 돌아가지 않을 수 있어 DomesticActivityCompleted 를 기다리지 않는다.
    private void ApplyConstructionRun()
    {
        bool linked = constructionLinked;
        constructionLinked = false;
        if (constructionRun is not { } run)
            return;

        if (run.Operation is { } operation)
        {
            constructionRun = null;
            FinishOperation(run.City, run.Index, operation);
            return;
        }

        var all = LoadConstruction();
        int gain = run.Gain + (linked ? run.Link : 0);
        var advanced = Construction.Advance(Construction.SlotsOf(all, run.City), run.Index, gain);
        SaveConstruction(new Dictionary<ushort, ConstructionSlot[]>(all) { [run.City] = advanced });
        ProbeSchemeBattle($"건설 진척: 도시 {run.City} 카드 {run.Index} +{gain} → {advanced[run.Index].Points}");
    }

    // 「운용」: 실행 창에는 첫 값의 지금 → 운용 뒤를 보인다(연계는 없음).
    private void StartOperation(ushort city, int index, string key,
        IReadOnlyList<(OperationValue Value, int Amount)> operation)
    {
        if (operation.Count == 0)
        {
            World.SetConstructionRun(null);
            return;
        }

        var handle = World.City(city);
        var (first, amount) = operation[0];
        long now = OperationValueOf(handle, first);
        long limit = OperationLimitOf(handle, first) ?? now + amount;
        int gain = (int)Math.Max(0, Math.Min(amount, limit - now));
        string picture = Asset("operate-caption.g1t");
        constructionRun = (city, index, 0, 0, operation);
        World.SetConstructionRun(new("운용", textures.Exists(picture) ? textures.Read(picture) : null,
            (int)Math.Min(now, int.MaxValue), (int)Math.Min(Math.Max(limit, 1), int.MaxValue), gain, 0, 0));
        ProbeSchemeBattle($"운용 실행: 도시 {city} {key} " +
                          string.Join(", ", operation.Select(part => $"{part.Value} +{part.Amount}")));
    }

    private void FinishOperation(ushort city, int index, IReadOnlyList<(OperationValue Value, int Amount)> operation)
    {
        var handle = World.City(city);
        var raised = new List<string>();

        foreach (var (value, amount) in operation)
        {
            long now = OperationValueOf(handle, value);
            long after = Math.Min(now + amount, OperationLimitOf(handle, value) ?? long.MaxValue);
            SetOperationValue(handle, value, after);
            raised.Add($"{Construction.OperationValueName(value)} {now:N0} → {after:N0}");
        }

        var all = LoadConstruction();
        var operated = Construction.Operate(Construction.SlotsOf(all, city), index, ConstructionMonth);
        SaveConstruction(new Dictionary<ushort, ConstructionSlot[]>(all) { [city] = operated });
        ProbeSchemeBattle($"운용 결과: 도시 {city} " + string.Join(", ", raised));
    }

    private static long OperationValueOf(City city, OperationValue value) => value switch
    {
        OperationValue.Development => city.Development, OperationValue.Commerce => city.Commerce,
        OperationValue.PublicOrder => city.PublicOrder, OperationValue.Defense => city.Defense,
        OperationValue.Technology => city.Technology, OperationValue.Grain => city.Grain,
        OperationValue.Gold => city.Gold, _ => city.Conscripts,
    };

    // 값의 한도. 금·군량은 게임이 자르므로 두지 않는다.
    private static long? OperationLimitOf(City city, OperationValue value) => value switch
    {
        OperationValue.Development => city.DevelopmentLimit, OperationValue.Commerce => city.CommerceLimit,
        OperationValue.PublicOrder => 100, OperationValue.Defense => city.DefenseLimit,
        OperationValue.Technology => city.TechnologyLimit, _ => null,
    };

    private static void SetOperationValue(City city, OperationValue value, long amount)
    {
        switch (value)
        {
            case OperationValue.Development: city.Development = amount; break;
            case OperationValue.Commerce: city.Commerce = amount; break;
            case OperationValue.PublicOrder: city.PublicOrder = amount; break;
            case OperationValue.Defense: city.Defense = amount; break;
            case OperationValue.Technology: city.Technology = amount; break;
            case OperationValue.Grain: city.Grain = amount; break;
            case OperationValue.Gold: city.Gold = amount; break;
            default: city.Conscripts = amount; break;
        }
    }
}
