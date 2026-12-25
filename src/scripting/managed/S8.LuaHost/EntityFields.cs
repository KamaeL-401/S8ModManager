using S8.Scripting;

namespace S8.LuaHost;

// Lua field names over the SDK handles. Out-of-range values clamp to the field's
// range in the handle setters instead of wrapping.
internal static class EntityFields
{
    public static double Get(Officer o, string key) => key switch
    {
        "leadership" => o.Leadership,
        "strength" => o.Strength,
        "intelligence" => o.Intelligence,
        "politics" => o.Politics,
        "charm" => o.Charm,
        "gold" => o.Gold,
        "action_points" => o.ActionPoints,
        "civil_fame" => o.CivilFame,
        "martial_fame" => o.MartialFame,
        "infamy" => o.Infamy,
        "loyalty" => o.Loyalty,
        "strategy_points" => o.StrategyPoints,
        _ => throw Unknown("무장", key, OfficerKeys)
    };

    public static void Set(Officer o, string key, double value)
    {
        switch (key)
        {
            case "leadership": o.Leadership = Small(value, key); break;
            case "strength": o.Strength = Small(value, key); break;
            case "intelligence": o.Intelligence = Small(value, key); break;
            case "politics": o.Politics = Small(value, key); break;
            case "charm": o.Charm = Small(value, key); break;
            case "gold": o.Gold = Whole(value, key); break;
            case "action_points": o.ActionPoints = Small(value, key); break;
            case "civil_fame": o.CivilFame = Small(value, key); break;
            case "martial_fame": o.MartialFame = Small(value, key); break;
            case "infamy": o.Infamy = Small(value, key); break;
            case "strategy_points": o.StrategyPoints = Small(value, key); break;
            case "id" or "name" or "city_id" or "force_id" or "loyalty" or "female":
                throw new ArgumentException($"무장의 {key} 는 읽기 전용입니다.");
            default: throw Unknown("무장", key, OfficerKeys);
        }
    }

    public static double Get(City c, string key) => key switch
    {
        "gold" => c.Gold,
        "grain" => c.Grain,
        "troops" => c.Troops,
        "development" => c.Development,
        "commerce" => c.Commerce,
        "defense" => c.Defense,
        "technology" => c.Technology,
        "revolt" => c.Revolt,
        "public_order" => c.PublicOrder,
        "public_order_limit" => 100,
        "harvest" => c.Harvest,
        "conscripts" => c.Conscripts,
        "development_limit" => c.DevelopmentLimit,
        "commerce_limit" => c.CommerceLimit,
        "defense_limit" => c.DefenseLimit,
        "troop_limit" => c.TroopLimit,
        "technology_limit" => c.TechnologyLimit,
        _ => throw Unknown("도시", key, CityKeys)
    };

    public static void Set(City c, string key, double value)
    {
        long v = Whole(value, key);
        switch (key)
        {
            case "gold": c.Gold = v; break;
            case "grain": c.Grain = v; break;
            case "troops": c.Troops = v; break;
            case "development": c.Development = v; break;
            case "commerce": c.Commerce = v; break;
            case "defense": c.Defense = v; break;
            case "technology": c.Technology = v; break;
            case "revolt": c.Revolt = v; break;
            case "public_order": c.PublicOrder = v; break;
            case "harvest": c.Harvest = v; break;
            case "conscripts": c.Conscripts = v; break;
            case "development_limit": c.DevelopmentLimit = v; break;
            case "commerce_limit": c.CommerceLimit = v; break;
            case "defense_limit": c.DefenseLimit = v; break;
            case "troop_limit": c.TroopLimit = v; break;
            case "technology_limit" or "public_order_limit" or "name" or "id" or "force_id":
                throw new ArgumentException($"도시의 {key} 는 읽기 전용입니다.");
            default: throw Unknown("도시", key, CityKeys);
        }
    }

    private const string OfficerKeys =
        "id, name, city_id, force_id, female, loyalty, strategy_points, leadership, strength, intelligence, politics, charm, gold, action_points, civil_fame, martial_fame, infamy, " +
        "intimacy(), set_intimacy(), relation()";
    private const string CityKeys =
        "id, name, force_id, conscripts, gold, grain, troops, development, commerce, defense, technology, revolt, public_order, harvest, *_limit, " +
        "adjacent(), friendship(), allied()";

    private static ArgumentException Unknown(string what, string key, string keys) =>
        new($"{what}에 없는 값: {key} ({keys})");

    // Range is the handle's job (it clamps to the field width); only reject what has no sane clamp.
    private static long Whole(double v, string key) =>
        v == Math.Floor(v) && !double.IsInfinity(v) ? (long)Math.Clamp(v, long.MinValue, long.MaxValue)
            : throw new ArgumentException($"{key}: 정수가 필요합니다 ({v}).");

    private static int Small(double v, string key) => (int)Math.Clamp(Whole(v, key), int.MinValue, int.MaxValue);
}
