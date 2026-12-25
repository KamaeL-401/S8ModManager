using System.Text.Json;
using System.Text.Json.Serialization;
using S8.Scripting;

namespace S8.Titles;

// 전투단(docs/design/Battle_Group.md): 부대 하나에 붙어 효과를 더한다. 부대 자체(부대장·병종·병사)는 건드리지 않는다.
// 고유 시설 전투단은 단계가 고정(UniqueLevel)이고, 주인공 전투단은 공방에서 금으로 MaxLevel 까지 올린다.
public enum BattleGroupLine { Infantry, Cavalry, Archer, Ship }

public enum BattleGroupStat { Attack, Defense, StrategyAttack }

// 특성마다 거는 판정은 TraitDelta 에 있다(모두 이미 쥔 전투 훅이다, Battle_Group.md).
public enum BattleGroupTrait
{
    OpeningInitiative, SteadyMorale, RoughMove, ConfusionGuard, OutnumberedDefense, FireGuard, StrategyStatus, FireWeak,
    ChargePower, HorseArchery, AntiCavalry, WaterInitiative, AssaultDefenders, Outnumbered, BowRange, LastStand,
}

public sealed record BattleGroupMain(BattleGroupStat Stat, int Percent = 0, int[]? Levels = null);

public sealed record BattleGroupDefinition(string Key, string Name, BattleGroupLine[] Lines, BattleGroupMain[] Main,
    BattleGroupTrait Trait, string TraitText, ushort City = 0, bool Protagonist = false, ushort Officer = 0,
    string? TraitTextMax = null);

public sealed record BattleGroupTable(BattleGroupDefinition[] Groups, int UniqueLevel, int MaxLevel, int[] UpgradeCost)
{
    public static BattleGroupTable Load(string path) =>
        JsonSerializer.Deserialize<BattleGroupTable>(File.ReadAllText(path),
            new JsonSerializerOptions(JsonSerializerDefaults.Web)
        {
            Converters = { new JsonStringEnumConverter(JsonNamingPolicy.CamelCase) },
        })!;

    public BattleGroupDefinition? Find(string key) => Groups.FirstOrDefault(group => group.Key == key);

    public BattleGroupDefinition? OfCity(ushort city) =>
        Groups.FirstOrDefault(group => !group.Protagonist && group.City == city);

    public IEnumerable<BattleGroupDefinition> ProtagonistChoices => Groups.Where(group => group.Protagonist);

    // 이 주인공이 연의전 사건에서 고를 수 있는 것: 특정 장수에게 묶인 전투단(Officer)은 그 장수일 때만.
    public IEnumerable<BattleGroupDefinition> ProtagonistChoicesFor(ushort officer) =>
        ProtagonistChoices.Where(group => group.Officer == 0 || group.Officer == officer);

    // 이 단계에서 다음 단계로 올리는 금. 끝 단계면 null.
    public int? UpgradeCostFrom(int level) => level >= 1 && level < MaxLevel ? UpgradeCost[level - 1] : null;
}

// 저장: 주인공 전투단(없으면 Key null)과, 이번 출진에서 부대장마다 붙인 전투단.
public sealed record BattleGroupState(string? ProtagonistKey = null, int ProtagonistLevel = 0,
    Dictionary<ushort, string>? Assigned = null)
{
#if PUNGUN_NEXT_CHRONICLES
    // A common group (e.g. 호분위) has no fixed Officer. Never infer the founder from the current hero.
    public ushort? FounderId { get; init; }
#endif
    public IReadOnlyDictionary<ushort, string> Assignments => Assigned ?? [];
}

// 한 번의 전투 판정에서 전투단이 볼 값(BattleStatRequest 에서 옮긴다).
public readonly record struct BattleGroupCheck(BattleStatKind Kind, long Amount, byte Troop, int Tactic, int TacticKind,
    byte OpponentTroop, uint Soldiers, uint OpponentSoldiers, int DestinationTerrain, int BattleDay = 0,
    byte Terrain = 0,
    int Allies = 0, int Enemies = 0, int Status = 0, bool DirectStatus = false, uint Capacity = 0,
    bool Defending = false,
    bool? OpponentDefending = null);

public static class BattleGroups
{
    public const int ForestTerrain = 5, MountainTerrain = 7;
    public const int FierceChargeTactic = 4, ChargeTactic = 7, HorseArcheryTactic = 9;
    public const int BowTacticKind = 3, StrategyTacticKind = 5;
    public const int RiverTerrain = 8, LakeTerrain = 9, ConfusionStatus = 3;
    // 백마의종이 기사를 얻을 때의 사용 횟수.
    public const int GrantedHorseArcheryUses = 2;

    public static BattleGroupLine? LineOf(byte troop) => troop switch
    {
        >= 1 and <= 4 => BattleGroupLine.Infantry,
        >= 5 and <= 8 => BattleGroupLine.Cavalry,
        >= 9 and <= 12 => BattleGroupLine.Archer,
        >= 13 and <= 16 => BattleGroupLine.Ship,
        _ => null,
    };

    public static bool Fits(BattleGroupDefinition group, byte troop) =>
        LineOf(troop) is { } line && group.Lines.Contains(line);

    // 주 효과 백분율: 맞는 병과면 다, 아니면 절반.
    public static int MainPercent(BattleGroupDefinition group, BattleGroupMain main, int level, byte troop)
    {
        int percent =
            main.Levels is { Length: > 0 } levels ? levels[Math.Clamp(level, 1, levels.Length) - 1] : main.Percent;
        return Fits(group, troop) ? percent : percent / 2;
    }

    // 특성: 맞는 병과에서만, 주인공 전투단은 ★2 부터. 약점(등갑군 화계)은 병과와 단계에 상관없이 늘 걸린다.
    public static bool TraitOpen(BattleGroupDefinition group, int level, byte troop) =>
        group.Trait == BattleGroupTrait.FireWeak || Fits(group, troop) && (!group.Protagonist || level >= 2);

    // 이 판정에 더할 값(Amount 와 같은 단위).
    public static long Delta(BattleGroupDefinition group, int level, BattleGroupCheck check)
    {
        long delta = 0;
        foreach (var main in group.Main)
            if (Covers(main.Stat, check))
                delta += Scale(check.Amount, MainPercent(group, main, level, check.Troop));
        if (TraitOpen(group, level, check.Troop))
            delta += TraitDelta(group.Trait, level, check);

        return delta;
    }

    private static bool Covers(BattleGroupStat stat, BattleGroupCheck check) => stat switch
    {
        BattleGroupStat.Attack =>
            check.Kind is BattleStatKind.Attack or BattleStatKind.MapAttack or BattleStatKind.UnitPanelAttack,
        BattleGroupStat.Defense =>
            check.Kind is BattleStatKind.Defense or BattleStatKind.MapDefense or BattleStatKind.UnitPanelDefense,
        BattleGroupStat.StrategyAttack => check.Kind == BattleStatKind.Attack && check.TacticKind == StrategyTacticKind,
        _ => false,
    };

    // 특성이 이 판정에 더할 값. 공격·방어·선공·전의·화계 피해·이동 비용은 백분율, 확률·사거리·횟수·차단은 그 값 그대로다.
    private static long TraitDelta(BattleGroupTrait trait, int level, BattleGroupCheck check)
    {
        bool third = level >= 3;
        return trait switch
        {
            BattleGroupTrait.OpeningInitiative when check.Kind == BattleStatKind.Initiative && check.BattleDay == 1 =>
                Scale(check.Amount, 20),
            BattleGroupTrait.SteadyMorale when check.Kind == BattleStatKind.MoraleLoss => Scale(check.Amount, -30),
            BattleGroupTrait.ConfusionGuard when check.Kind == BattleStatKind.StatusReceive && check.DirectStatus &&
                                                check.Status == ConfusionStatus => 1,
            BattleGroupTrait.OutnumberedDefense when check.Kind == BattleStatKind.Defense && check.Allies > 0 &&
                                                 check.Enemies > check.Allies => Scale(check.Amount, 10),
            BattleGroupTrait.FireGuard when check.Kind == BattleStatKind.BurnDamage => Scale(check.Amount, -30),
            BattleGroupTrait.StrategyStatus when check.Kind == BattleStatKind.StatusChance &&
                                                check.TacticKind == StrategyTacticKind => 15,
            BattleGroupTrait.FireWeak when check.Kind == BattleStatKind.BurnDamage => Scale(check.Amount, 50),
            BattleGroupTrait.RoughMove when check.Kind == BattleStatKind.MoveCost &&
                                            check.DestinationTerrain is ForestTerrain or MountainTerrain =>
                                            Scale(check.Amount, -30),
            BattleGroupTrait.ChargePower when check.Kind == BattleStatKind.Attack &&
                                              check.Tactic is FierceChargeTactic or ChargeTactic =>
                                              Scale(check.Amount, 15),
            BattleGroupTrait.HorseArchery when check.Kind == BattleStatKind.TacticGrant &&
                                               check.Tactic == HorseArcheryTactic => GrantedHorseArcheryUses,
            BattleGroupTrait.AntiCavalry when check.Kind == BattleStatKind.Defense &&
                                              LineOf(check.OpponentTroop) == BattleGroupLine.Cavalry =>
                                              Scale(check.Amount, 20),
            BattleGroupTrait.WaterInitiative when check.Kind == BattleStatKind.Initiative &&
                                                  check.Terrain is RiverTerrain or LakeTerrain =>
                                                  Scale(check.Amount, 30),
            BattleGroupTrait.AssaultDefenders when check.Kind == BattleStatKind.Attack &&
                check.OpponentDefending == true &&
                                              !check.Defending => Scale(check.Amount, third ? 20 : 10),
            BattleGroupTrait.Outnumbered when check.Kind == BattleStatKind.Attack &&
                check.OpponentSoldiers > check.Soldiers =>
                Scale(check.Amount, third ? 20 : 10),
            BattleGroupTrait.BowRange when check.Kind == BattleStatKind.TacticRange &&
                check.TacticKind == BowTacticKind => 1,
            BattleGroupTrait.BowRange when third && check.Kind == BattleStatKind.Attack &&
                check.TacticKind == BowTacticKind =>
                Scale(check.Amount, 10),
            BattleGroupTrait.LastStand when check.Kind == BattleStatKind.Defense && check.Capacity > 0 &&
                                             check.Soldiers * 2 <= check.Capacity =>
                                             Scale(check.Amount, third ? 20 : 10),
            _ => 0,
        };
    }

    // 일람·공방에 보일 한 줄: 「★2  궁병 부대  공격력 +10%  특성: …」. 게임 글꼴은 가운뎃점을 두 점으로 그려 칸을 띄어 나눈다. 주인공 전투단 ★1 은 특성이 아직 닫혀 있어
    // 「특성(★2부터)」로 보이고, ★3 에서 달라지는 특성은 TraitTextMax 로 보인다.
    public static string Describe(BattleGroupDefinition group, int level)
    {
        static string Stat(BattleGroupStat stat) => stat switch
        {
            BattleGroupStat.Attack => "공격력", BattleGroupStat.Defense => "방어력", _ => "군략계 전법 공격력",
        };

        string main = string.Join(", ", group.Main.Select(each =>
            $"{Stat(each.Stat)} +{(each.Levels is { Length: > 0 } levels ? levels[Math.Clamp(level, 1, levels.Length) - 1] : each.Percent)}%"));
        string lines = group.Lines.Length >= 4 ? "모든 부대" : string.Join(", ", group.Lines.Select(line => line switch
        {
            BattleGroupLine.Infantry => "보병", BattleGroupLine.Cavalry => "기병", BattleGroupLine.Archer => "궁병",
            _ => "함선",
        })) + " 부대";
        string trait = group.Protagonist && level < 2 ? $"특성(★2부터): {group.TraitText}"
            : $"특성: {(level >= 3 && group.TraitTextMax is { } max ? max : group.TraitText)}";

        return $"★{level}  {lines}  {main}  {trait}";
    }

    private static long Scale(long amount, int percent) => percent == 0 ? 0 : amount * percent / 100;

    // 세력이 쓸 수 있는 고유 시설 전투단: 그 세력이 가진 도시 가운데 고유 시설 전투단이 있는 곳.
    public static IEnumerable<BattleGroupDefinition> UniqueGroupsOf(BattleGroupTable table,
        IEnumerable<ushort> ownedCities) =>
        ownedCities.Select(table.OfCity).OfType<BattleGroupDefinition>();

    // AI 세력의 부대가 쓸 고유 시설 전투단: 그 세력 것 가운데 병과가 맞고 아직 다른 부대가 쥐지 않은 첫 번째.
    // 맞지 않는 병과에는 붙이지 않는다(절반 효과로 자리를 차지하지 않게). claim 은 쥐었으면 참을 돌려준다.
    public static BattleGroupDefinition? AiChoice(IEnumerable<BattleGroupDefinition> owned, byte troop,
        Func<BattleGroupDefinition, bool> claim)
    {
        foreach (var group in owned)
            if (!group.Protagonist && Fits(group, troop) && claim(group))
                return group;
        return null;
    }

    // 부대장에게 붙일 수 있는가: 주인공 전투단은 주인공 부대장만, 고유 시설 전투단은 그 세력 것이면 누구나.
    // 같은 전투단은 출진 한 번에 한 부대만(이미 다른 부대장에게 붙어 있으면 안 된다).
    public static string? Refusal(BattleGroupDefinition group, ushort leader, ushort? protagonist, bool forceOwns,
        IReadOnlyDictionary<ushort, string> assigned)
    {
        if (group.Protagonist ? leader != protagonist : !forceOwns)
            return group.Protagonist ? "주인공 장수만 쓸 수 있습니다" : "이 세력의 전투단이 아닙니다";
        return assigned.Any(entry => entry.Value == group.Key && entry.Key != leader)
            ? "이미 다른 부대에 붙어 있습니다" : null;
    }

    public static BattleGroupState Assign(BattleGroupState state, ushort leader, string? key)
    {
        var assigned = new Dictionary<ushort, string>(state.Assignments);
        if (key is null)
            assigned.Remove(leader);
        else
            assigned[leader] = key;
        return state with { Assigned = assigned };
    }

    // 주인공 전투단 고르기(연의전 사건): 이미 있으면 바꾸지 않는다.
    public static BattleGroupState ChooseProtagonist(BattleGroupState state, BattleGroupDefinition group) =>
        state.ProtagonistKey is null && group.Protagonist
        ? state with { ProtagonistKey = group.Key, ProtagonistLevel = 1 } : state;

    public static BattleGroupState Upgrade(BattleGroupState state, BattleGroupTable table) =>
        state.ProtagonistKey is not null && table.UpgradeCostFrom(state.ProtagonistLevel) is not null
            ? state with { ProtagonistLevel = state.ProtagonistLevel + 1 }
            : state;
}
