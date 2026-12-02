using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private const string SeasonalDefenseDateKey = "s8.titles.seasonal-defense-date";
    private const string DomesticAwardKey = "s8.titles.domestic-awards";
    private const uint GateRepairBonus = 10;
    private const uint ImprovedGateRepairBonus = 20;
    private const uint AdvancedGateRepairBonus = 30;
    private const uint FortificationBonus = 30;
    private const uint WaterManagementBonus = 10;
    private const uint ShopExpansionBonus = 10;
    private const uint ImprovedShopExpansionBonus = 20;
    private const int TradeGoldBonus = 50;
    private const int ImprovedTradeGoldBonus = 100;
    private static readonly (CityValue Field, CityValue Limit)[] ReformFields =
    [
        (CityValue.Development, CityValue.DevelopmentLimit),
        (CityValue.Commerce, CityValue.CommerceLimit),
        (CityValue.Defense, CityValue.DefenseLimit),
        (CityValue.Technology, CityValue.TechnologyLimit)
    ];

    private void ApplySeasonalDefenseOnMonthChange(MonthChangedInfo month) => ApplySeasonalDefense(month.Current);

    private void ApplySeasonalDefenseOnCouncilEntry(CouncilEnteredInfo council) => ApplySeasonalDefense(council.Date);

    private void ApplyTitleDomesticBonus(DomesticActivityInfo activity)
    {
        if (activity.Kind is not (DomesticActivityKind.GateRepair or DomesticActivityKind.Cultivation or
            DomesticActivityKind.Commerce))
            return;

        ushort officer = activity.Officer.GetComponent<OfficerComponent>()!.Id;
        if (World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(officer)?.Title
            is not { } title || !referenceEffects.TryGetValue(title, out var effects))
            return;

        if (activity.Kind == DomesticActivityKind.Commerce)
        {
            int gold = effects.Any(effect => effect.AsSpan().TrimEnd('*') is "장사+") ? ImprovedTradeGoldBonus
                : effects.Any(effect => effect.AsSpan().TrimEnd('*') is "장사") ? TradeGoldBonus : 0;
            if (gold > 0)
                World.Officer(officer).Gold += gold;
        }

        uint bonus = 0;
        foreach (string effect in effects)
            bonus = Math.Max(bonus, (activity.Kind, effect.TrimEnd('*')) switch
            {
                (DomesticActivityKind.GateRepair, "개수") => GateRepairBonus,
                (DomesticActivityKind.GateRepair, "개수+" or "건축+") => ImprovedGateRepairBonus,
                (DomesticActivityKind.GateRepair, "개수++") => AdvancedGateRepairBonus,
                (DomesticActivityKind.GateRepair, "축성") => FortificationBonus,
                (DomesticActivityKind.Cultivation, "치수") => WaterManagementBonus,
                (DomesticActivityKind.Commerce, "증축") => ShopExpansionBonus,
                (DomesticActivityKind.Commerce, "증축+" or "점포개수") => ImprovedShopExpansionBonus,
                _ => 0u
            });
        if (bonus == 0 ||
            activity.Officer.GetComponent<OfficerAffiliationComponent>()!.Read().CityId is not { } cityId)
            return;

        var city = World.GetCity(cityId).GetComponent<CityAdministrationComponent>()!;
        var (field, cap) = activity.Kind switch
        {
            DomesticActivityKind.GateRepair => (CityValue.Defense, CityValue.DefenseLimit),
            DomesticActivityKind.Commerce => (CityValue.Commerce, CityValue.CommerceLimit),
            _ => (CityValue.Development, CityValue.DevelopmentLimit)
        };
        uint current = city.Get(field);
        uint limit = city.Get(cap);
        if (current < limit)
            city.Set(field, current + Math.Min(bonus, limit - current));
    }

    private void AwardSeasonalDomesticActivity(DomesticActivityInfo activity)
    {
        ushort officer = activity.Officer.GetComponent<OfficerComponent>()!.Id;
        var affiliation = activity.Officer.GetComponent<OfficerAffiliationComponent>()!.Read();
        if (affiliation.ForceId is null || affiliation.LordId is not { } lord)
            return;

        var save = World.SaveData;
        int season = save.Get<int>(SeasonalDefenseDateKey);
        if (season == 0 ||
            save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(lord)?.Title is not { } title)
            return;

        int award = referenceBattle.GetValueOrDefault(title)?.Order switch
        {
            "신상필벌" => 100,
            "신상필벌＋" => 200,
            _ => 0
        };
        if (award == 0)
            return;

        var awarded = save.Get<Dictionary<ushort, int>>(DomesticAwardKey) ?? [];
        if (awarded.GetValueOrDefault(officer) == season)
            return;

        var recipient = World.Officer(officer);
        recipient.Gold += award;
        awarded[officer] = season;
        save.Set(DomesticAwardKey, awarded);
    }

    private void ApplySeasonalDefense(GameDate date)
    {
        if (date.Month is not (1 or 4 or 7 or 10))
            return;

        var save = World.SaveData;
        int dateKey = date.Year * 12 + date.Month;
        if (save.Get<int>(SeasonalDefenseDateKey) == dateKey)
            return;

        var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
        var lowestCity = new Dictionary<ushort, (CityAdministrationComponent City, CityValue Field, uint Value, uint Limit, uint Gain)>();
        for (ushort id = 1; id <= World.MaxCityId; id++)
        {
            if (World.TryGetCity(id) is not { } city ||
                city.GetComponent<CityAffiliationComponent>()!.Read().LordId is not { } lord ||
                titles.GetValueOrDefault(lord)?.Title is not { } title)
                continue;

            var order = referenceBattle.GetValueOrDefault(title)?.Order;
            if (order == "경장신정")
            {
                var reformCity = city.GetComponent<CityAdministrationComponent>()!;
                CityValue weakestField = default;
                uint weakestValue = 0, weakestLimit = 0;
                foreach (var (candidateField, candidateLimit) in ReformFields)
                {
                    uint cap = reformCity.Get(candidateLimit);
                    uint current = reformCity.Get(candidateField);
                    if (current >= cap || (weakestLimit != 0 &&
                        (ulong)current * weakestLimit >= (ulong)weakestValue * cap))
                        continue;

                    weakestField = candidateField;
                    weakestValue = current;
                    weakestLimit = cap;
                }
                if (weakestLimit != 0)
                    reformCity.Set(weakestField, weakestValue + Math.Min(100u, weakestLimit - weakestValue));
                continue;
            }

            if (order == "가렴주구")
            {
                var taxedCity = city.GetComponent<CityAdministrationComponent>()!;
                uint publicOrder = taxedCity.Get(CityValue.PublicOrder);
                taxedCity.Set(CityValue.PublicOrder, publicOrder - Math.Min(publicOrder, 8u));
                continue;
            }

            var (field, gain, lowestOnly) = order switch
            {
                "금탕지성" => (CityValue.Defense, 50u, false),
                "금탕지성＋" => (CityValue.Defense, 100u, false),
                "수성불퇴" => (CityValue.Defense, 150u, true),
                "안민정속" => (CityValue.PublicOrder, 8u, true),
                "안민정속＋" => (CityValue.PublicOrder, 16u, true),
                "진정안민" => (CityValue.PublicOrder, 5u, false),
                "진정안민＋" => (CityValue.PublicOrder, 10u, false),
                "허장성세" => (CityValue.PublicOrder, 5u, false),
                "척토개강" => (CityValue.Development, 100u, true),
                "흥학육재" => (CityValue.Technology, 100u, true),
                "변법강병" => (CityValue.Technology, 50u, false),
                "개창진휼" => (CityValue.PublicOrder, 10u, false),
                "부국강병" => (CityValue.Troops, 300u, false),
                "부국강병＋" => (CityValue.Troops, 600u, false),
                _ => default
            };
            if (gain == 0)
                continue;

            var administration = city.GetComponent<CityAdministrationComponent>()!;
            uint value = administration.Get(field);
            uint limit = field switch
            {
                CityValue.Defense => administration.Get(CityValue.DefenseLimit),
                CityValue.Development => administration.Get(CityValue.DevelopmentLimit),
                CityValue.Technology => administration.Get(CityValue.TechnologyLimit),
                CityValue.Troops => administration.Get(CityValue.TroopLimit),
                _ => 100u
            };
            if (value >= limit)
                continue;

            if (order is "진정안민" or "진정안민＋" && administration.Get(CityValue.Revolt) != 0)
                gain *= 2;

            var (costField, costPerPoint) = order switch
            {
                "개창진휼" => (CityValue.Gold, 20),
                "부국강병" or "부국강병＋" => (CityValue.Grain, 2),
                _ => default
            };
            if (costPerPoint != 0)
            {
                uint available = administration.Get(costField);
                uint increase = Math.Min(Math.Min(gain, limit - value), available / (uint)costPerPoint);
                if (increase == 0)
                    continue;

                uint updated = administration.Set(field, value + increase);
                if (updated > value)
                    administration.Add(costField, -(int)(updated - value) * costPerPoint);
                continue;
            }

            if (lowestOnly)
            {
                if (!lowestCity.TryGetValue(lord, out var lowest) || value < lowest.Value)
                    lowestCity[lord] = (administration, field, value, limit, gain);
            }
            else
                administration.Set(field, value + Math.Min(gain, limit - value));
        }

        foreach (var (city, field, value, limit, gain) in lowestCity.Values)
            city.Set(field, value + Math.Min(gain, limit - value));

        save.Set(SeasonalDefenseDateKey, dateKey);
    }
}
