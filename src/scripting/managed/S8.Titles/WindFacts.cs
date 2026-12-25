namespace S8.Titles;

// 어느 한때의 풍운 상태. 루아 효과의 물음에 숫자로 답한다(참은 1, 없는 대상은 0).
// Effects 에는 봉인도 한 줄로 넣는다. Month 는 비책의 달, CampaignMonth 는 전역의 달이다.
internal sealed record WindFacts(IReadOnlyDictionary<ushort, TitleMod.OfficerTitle> Titles, int StartingPoints,
    IReadOnlyDictionary<ushort, ConstructionSlot[]> Construction, IReadOnlyList<TechniqueFacility> Facilities,
    IReadOnlySet<ushort> UniqueCities, IReadOnlyList<ActiveEffect> Effects, IReadOnlyList<CampaignRecord> Campaigns,
    int Month, int CampaignMonth, int CampaignLength, Func<ushort, byte?> CityForce, Func<ushort, byte> CityRegion)
{
    internal double Ask(string key, int first, int second)
    {
        if (first is < 0 or > ushort.MaxValue)
            throw new ArgumentException($"풍운 조회 번호가 범위를 벗어났습니다 ({first}).");

        if (!key.Contains('.'))
            throw Unknown(key);

        string group = key[..key.IndexOf('.')], field = key[(group.Length + 1)..];
        ushort id = (ushort)first;

        return group switch
        {
            "city" => City(field, id),
            "slot" => second is >= 1 and <= S8.Titles.Construction.SlotCount ? Slot(field, id, second - 1) : 0,
            "facility" => Facility(field, id, second),
            "title" => Title(field, id, second),
            "force" => Scheme(field, effect => first != 0 && effect.Target == first,
                effect => first != 0 && effect.Force == first, second),
            "cityscheme" => Scheme(field, effect => Reaches(effect, id), effect => effect.LaunchCity == id && id != 0,
                second),
            "campaign" => Campaign(field, first),
            _ => throw Unknown(key),
        };
    }

    private static ArgumentException Unknown(string key) => new($"풍운에 없는 조회 항목: {key}");

    private static double Bool(bool value) => value ? 1 : 0;

    private ConstructionSlot[] Slots(ushort city) => S8.Titles.Construction.SlotsOf(Construction, city);

    private double City(string field, ushort city)
    {
        switch (field)
        {
            case "building": return Bool(Slots(city).Any(slot => slot.Target > 0));
            case "unique": return Bool(UniqueCities.Contains(city));
            case "schemes": return Live(0).Count(effect => Reaches(effect, city));
        }

        if (field is not ("campaign" or "fighting"))
            throw Unknown("city." + field);
        if (city == 0)
            return 0;

        var campaigns = Campaigns.Where(each => each.Region == CityRegion(city));
        return Bool(field == "campaign" ? campaigns.Any()
            : CityForce(city) is { } force && campaigns.Any(each => Side(each, force) != 0));
    }

    private double Slot(string field, ushort city, int index)
    {
        var slot = Slots(city)[index];
        bool unique = index == S8.Titles.Construction.SpecialSlot && UniqueCities.Contains(city);

        return field switch
        {
            "line" => unique ? WindCodes.UniqueLine : WindCodes.LineCode(slot.Line),
            "tier" => unique ? 1 : slot.Built,
            "building" => Bool(slot.Target > 0),
            "target" => slot.Target,
            "progress" => S8.Titles.Construction.Building(slot, index, Facilities) is { } facility
                ? Math.Min(100, slot.Points * 100 / Math.Max(1, S8.Titles.Construction.Goal(facility))) : 0,
            _ => throw Unknown("slot." + field),
        };
    }

    private double Facility(string field, ushort city, int line)
    {
        int index = line == WindCodes.UniqueLine
            ? UniqueCities.Contains(city) ? S8.Titles.Construction.SpecialSlot : -1
            : line == 0 ? -1 : Array.FindIndex(Slots(city), slot => WindCodes.LineCode(slot.Line) == line);

        if (field == "slot")
            return index + 1;
        if (index >= 0)
            return Slot(field, city, index);

        // 기존 도시 시설은 증축하지 않아도 1단계로 서 있다.
        return field == "tier" && city != 0 && line is >= 2 and <= 8 ? 1 : 0;
    }

    private double Title(string field, ushort officer, int title)
    {
        if (officer == 0)
            return 0;

        var record = Titles.GetValueOrDefault(officer) ?? new TitleMod.OfficerTitle(StartingPoints, null);
        int code = WindCodes.TitleCode(record.Title);

        return field switch
        {
            "id" => code,
            "lineage" => code / 100,
            "rank" => code == 0 ? 0 : TitleLineages.All[code / 100 - 1].Titles[code % 100 - 1].Rank + 1,
            "points" => record.Points,
            "count" => WindCodes.Titles.Values.Count(record.HasAcquired),
            "has" => Bool(WindCodes.Titles.TryGetValue(title, out var name) && record.HasAcquired(name)),
            _ => throw Unknown("title." + field),
        };
    }

    private IEnumerable<ActiveEffect> Live(int scheme)
    {
        string? id = WindCodes.Schemes.TryGetValue(scheme, out var entry) ? entry.Id : null;
        return Effects.Where(effect => effect.Until >= Month && (scheme == 0 || effect.Scheme == id));
    }

    // 수입을 바꾸는 비책은 걸 때 정한 도시에만, 나머지는 대상 세력이 지금 가진 도시 모두에 미친다.
    private bool Reaches(ActiveEffect effect, ushort city) => city != 0 &&
        (effect.Scheme is SchemeEffects.Plunder or SchemeEffects.Rabble or SchemeEffects.Wealth or SchemeEffects.Granary
            ? effect.Cities.Contains(city) : CityForce(city) == effect.Target);

    private double Scheme(string field, Func<ActiveEffect, bool> received, Func<ActiveEffect, bool> cast, int scheme)
    {
        var live = Live(scheme).ToArray();
        var last = live.Where(received).MaxBy(effect => effect.Until);

        return field switch
        {
            "on" => Bool(last is not null),
            "hurt" => Bool(live.Any(effect => received(effect) && effect.Force != effect.Target)),
            "cast" => Bool(live.Any(cast)),
            "attack" => Bool(live.Any(effect => cast(effect) && effect.Force != effect.Target)),
            "months" => last is null ? 0 : last.Until - Month + 1,
            "caster" => last?.Force ?? 0,
            _ => throw Unknown("scheme." + field),
        };
    }

    // 1 공격 주력, 2 방어 주력, 3 공격 원군, 4 방어 원군, 0 관계없음.
    private static int Side(CampaignRecord campaign, int force) =>
        campaign.Attacker == force ? 1 : campaign.Defender == force ? 2
        : campaign.AttackHelpers.Any(id => id == force) ? 3 : campaign.DefendHelpers.Any(id => id == force) ? 4 : 0;

    private double Campaign(string field, int force)
    {
        var campaign = force == 0 ? null : Campaigns.FirstOrDefault(each => Side(each, force) != 0);
        int side = campaign is null ? 0 : Side(campaign, force);

        return field switch
        {
            "on" => Bool(side != 0),
            "attacking" => Bool(side is 1 or 3),
            "defending" => Bool(side is 2 or 4),
            "helping" => Bool(side is 3 or 4),
            "enemy" => campaign is null ? 0 : side is 1 or 3 ? campaign.Defender : campaign.Attacker,
            "months" => campaign is null ? 0 : Math.Max(0, CampaignLength - (CampaignMonth - campaign.Start)),
            _ => throw Unknown("campaign." + field),
        };
    }
}
