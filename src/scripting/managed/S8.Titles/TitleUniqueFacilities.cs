using System.Text.Json;
using System.Text.Json.Serialization;
using S8.Scripting;

namespace S8.Titles;

// 구주의 번영 도시 고유 시설(낙양·성도·한중, 기획서 v0.2 P0). 정의와 도시 번호에서 늘 복원하고 저장하지 않는다.
// 도시 화면에서는 빈 판(시설 1)에 뜨고 「운용」 하나를 둔다. 효과는 그 도시를 가진 세력이 있을 때만 건다(공백지는 없음).
public sealed partial class TitleMod
{
    private Dictionary<ushort, UniqueFacility>? uniqueFacilities;
    private volatile IReadOnlyDictionary<ushort, int> grainUpkeepCut = new Dictionary<ushort, int>();
    // 연병장: 도시 번호 → 그 도시 부대장 부대가 전투 첫날에 얻는 전의.
    private volatile IReadOnlyDictionary<ushort, int> drillOpeningMorale = new Dictionary<ushort, int>();

    // 시험 표식에 uniquehere-<종류>(gold·cavalry·ship 등)가 있으면 주인공이 있는 도시(모르면 영안 28)에 그 종류 고유
    // 시설을 하나 더 둔다(주인공 도시에서 아이콘·운용·가산을 시험하려는 것이다).
    private const ushort UniqueProbeCity = 28;

    private IReadOnlyDictionary<ushort, UniqueFacility> UniqueFacilities()
    {
        if (uniqueFacilities is not null)
            return uniqueFacilities;

        var table = JsonSerializer.Deserialize<UniqueFacilityTable>(File.ReadAllText(Asset("unique-facilities.json")),
                new JsonSerializerOptions(JsonSerializerDefaults.Web) { Converters =
                    { new JsonStringEnumConverter() } })!
            .Facilities.ToDictionary(facility => facility.City);
        // 시험 도시는 주인공이 있는 도시. 아직 모르면 영안으로 두고 기억하지 않는다(다음 번에 다시 정한다).
        ushort? here = World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId;
        ushort probeCity = here is > 0 ? here.Value : UniqueProbeCity;
        bool probed = false;

        foreach (var each in table.Values.ToArray())
            if (ConstructionProbe($"uniquehere-{each.Kind.ToString().ToLowerInvariant()}"))
            {
                table[probeCity] = each with { City = probeCity };
                probed = true;
            }

        if (probed && here is not > 0)
            return table;

        return uniqueFacilities = table;
    }

    private UniqueFacility? UniqueFacilityOf(ushort city) => UniqueFacilities().GetValueOrDefault(city);

    private void PushUniqueSites(IReadOnlyDictionary<ushort, ConstructionSlot[]> all, int politics, int month)
    {
        foreach (var (city, facility) in UniqueFacilities())
        {
            if (!SendCityIcon(facility.Key))
                continue;
            World.SetCityFacilitySite(city, Construction.SpareFacility, Construction.UniqueSite(facility,
                Construction.SlotsOf(all, city)[Construction.SpecialSlot], month,
                Construction.DescribeOperation(facility, politics)));
        }
    }

    // 금·군량 수입: 게임이 센 그 도시 기본 수입에만 곱한다(기획서: 보유량·소비 차감 뒤에는 곱하지 않는다).
    // 군량 소비(GrainUpkeep)는 고유 시설이 건드리지 않고, 완공한 군량고가 그 비율만큼 줄인다.
    private void ApplyUniqueIncome(in CityIncomeContext request, ref long adjustment)
    {
        if (request.Kind == IncomeKind.GrainUpkeep)
        {
            if (request.SessionId == World.SessionId && grainUpkeepCut.TryGetValue(request.CityId, out int cut))
            {
                long saved = TechniqueBonus.Scale(request.Amount, cut);
                adjustment -= saved;
                if (request.Settling)
                    ProbeSchemeBattle($"군량고 소비: 도시 {request.CityId} {request.Amount} -{saved}");
            }

            return;
        }

        var kind = request.Kind switch
        {
            IncomeKind.Gold => UniqueFacilityKind.Gold,
            IncomeKind.Grain => UniqueFacilityKind.Grain,
            _ => (UniqueFacilityKind?)null,
        };

        if (kind is null || request.SessionId != World.SessionId ||
            UniqueFacilityOf(request.CityId) is not { } facility ||
            facility.Kind != kind || World.TryGetCity(request.CityId) is not { } city ||
            city.GetComponent<CityAffiliationComponent>()!.Read().ForceId is null)
            return;

        long delta = TechniqueBonus.Scale(request.Amount, facility.Percent);
        adjustment += delta;
        if (request.Settling)
            ProbeSchemeBattle($"고유 시설 수입: 도시 {request.CityId} {request.Kind} {request.Amount} +{delta}");
    }

    // 「운용」이 고유 시설에서 눌렸다. 주인공이 그 도시에 있고 이번 달에 아직 운용하지 않았으면 실행한다.
    private bool StartUniqueOperation(WorkResearchRequest request)
    {
        ushort city = request.Officer;
        if (request.Card != Construction.SpareFacility || UniqueFacilityOf(city) is not { } facility)
            return false;

        var special = Construction.SlotsOf(LoadConstruction(), city)[Construction.SpecialSlot];
        if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id is not { } self ||
            World.Protagonist.GetComponent<OfficerAffiliationComponent>()?.Read().CityId != city ||
            special.Operated == ConstructionMonth)
        {
            ProbeSchemeBattle($"고유 시설 운용 거절: 도시 {city}");
            World.SetConstructionRun(null);
            return true;
        }

        StartOperation(city, Construction.SpecialSlot, facility.Key,
            Construction.Operation(facility, World.Officer(self).Politics));
        return true;
    }
}
