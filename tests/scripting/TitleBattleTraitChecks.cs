using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Text.Json;
using S8.Scripting;
using S8.Titles;

internal static class TitleBattleTraitChecks
{
    private static byte[] seasonalSave = [];
    private static long resultFame;
    private static EventEffects.ChronicleCompletion[] chronicleHistory = [];

    private static (uint Soldiers, uint Before, uint After) trainingPreview;
    private static long actionPoints = 100;
    private static BattleUnitRecord[] openingUnits = [];
    private static ulong actingUnit;
    private static readonly Dictionary<ulong, int> openingMorale = [];

    private static Dictionary<(ulong City, CityValue Field), long>? seasonalCities;

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    private static unsafe long IncomeGameCall(int operation, ulong target, long argument, void* data, uint bytes)
    {
        switch ((Operation)operation)
        {
            case Operation.OpenPrivateRecruitment when argument == 1 && bytes == 3 * sizeof(uint):
                var training = (uint*)data;
                trainingPreview = (training[0], training[1], training[2]);
                return 1;
            case Operation.ShowOfficerDialogue:
                return 1;
            case Operation.GetBattleContext:
                *(BattleContextRecord*)data = new()
                {
                    Session = 1, WorldSession = 1, ActingUnit = actingUnit,
                    Kind = actingUnit == 0 ? ScriptEvent.BattleTurnStarted : ScriptEvent.BattleUnitActionEnded
                };

                return 0;

            case Operation.ReadBattleUnits:
                if (data != null)
                    openingUnits.AsSpan()
                    .CopyTo(new Span<BattleUnitRecord>(data, (int)bytes / sizeof(BattleUnitRecord)));
                return openingUnits.Length;
            case Operation.AddBattleMorale:
                openingMorale[target] = openingMorale.GetValueOrDefault(target) + (int)argument;
                return 40 + openingMorale[target];
            case Operation.ReadBattleSoldiers:
                return openingUnits[(int)target - 1].Soldiers;
            case Operation.SetBattleSoldiers:
                openingUnits[(int)target - 1].Soldiers = (uint)argument;
                return 0;
            case Operation.NewUiId:
                return 26; // Deliberately collides with 인근도시 조사.
            case Operation.ReadChronicleCompletions:
                chronicleHistory.AsSpan().CopyTo(new Span<EventEffects.ChronicleCompletion>(data,
                    (int)bytes / sizeof(EventEffects.ChronicleCompletion)));
                return chronicleHistory.Length;
            case Operation.SetChronicleResultFame:
            case Operation.ShowTavernFameReward:
                resultFame = argument;
                return 0;
            case Operation.GetWorldContext:
                new Span<byte>(data, (int)bytes).Clear();
                *(ulong*)data = 1;
                *(ushort*)((byte*)data + 8) = 1;
                return 0;
            case Operation.ResolveOfficer:
            case Operation.ResolveCity:
                if (operation == (int)Operation.ResolveCity &&
                    (target == 51 || seasonalCities is not null && target == 15))
                    return 0;

                new Span<byte>(data, (int)bytes).Clear();
                *(ulong*)data = 0x100000 + target * 0x1000;
                *(ulong*)((byte*)data + 8) = 1;
                *(ushort*)((byte*)data + 16) = (ushort)target;
                return 1;

            case Operation.ReadCityAffiliation:
                *(AffiliationRecord*)data = new()
                {
                    Entity = (ushort)target,
                    Lord = (ushort)(seasonalCities is not null && target is 9 or 10 ? 8 : target),
                    Force = 1,
                    Flags = 5
                };

                return 0;

            case Operation.ReadOfficerAffiliation:
                *(AffiliationRecord*)data = new()
                {
                    Entity = (ushort)target,
                    Force = (byte)(target == 19 ? 1 : 2),
                    Lord = target switch { 21 => 13, 23 => 24, 25 => 26, _ => 14 },
                    City = (byte)(target == 45 ? 50 : 0),
                    Flags = (byte)(target is 21 or 22 or 23 or 25 ? 5 : target == 45 ? 3 : 1)
                };

                return 0;

            case Operation.ReadWorldSaveData:
                if (data != null)
                    seasonalSave.AsSpan().CopyTo(new Span<byte>(data, (int)bytes));
                return seasonalSave.Length;
            case Operation.StageWorldSaveData:
                seasonalSave = new ReadOnlySpan<byte>(data, (int)bytes).ToArray();
                return 0;
            case Operation.ReadEntityValue:
            case Operation.SetEntityValue:
            case Operation.AddEntityValue:
                if ((EntityValueKind)((uint*)data)[2] == EntityValueKind.ActionPoints)
                {
                    if (operation == (int)Operation.SetEntityValue)
                        actionPoints = ((long*)data)[2];
                    return actionPoints;
                }

                if (seasonalCities is { } cities)
                {
                    var key = (target, (CityValue)((uint*)data)[3]);
                    long value = cities.GetValueOrDefault(key);
                    if (operation == (int)Operation.SetEntityValue)
                        cities[key] = value = ((long*)data)[2];
                    if (operation == (int)Operation.AddEntityValue)
                        cities[key] = value += ((long*)data)[2];

                    return value;
                }

                return (CityValue)((uint*)data)[3] switch
                {
                    CityValue.DevelopmentLimit => 1000,
                    CityValue.Troops when target is 16 or 17 => 10000,
                    CityValue.Troops when target == 18 => 9999,
                    _ => 500
                };

            default:
                return 0;
        }
    }

    public static unsafe int Run()
    {
        const BindingFlags instance = BindingFlags.Instance | BindingFlags.NonPublic;
        var mod = new TitleMod();
        var type = typeof(TitleMod);
        using var effects = File.OpenRead(Path.Combine(AppContext.BaseDirectory, "title-reference-effects.json"));
        type.GetField("referenceEffects", instance)!.SetValue(mod,
            JsonSerializer.Deserialize<Dictionary<string, string[]>>(effects));

        var battleField = type.GetField("referenceBattle", instance)!;
        using var battle = File.OpenRead(Path.Combine(AppContext.BaseDirectory, "title-reference-battle.json"));
        battleField.SetValue(mod, JsonSerializer.Deserialize(battle, battleField.FieldType));
        var refresh = type.GetMethod("RefreshTitleBattleTraits", instance)!;
        var apply = type.GetMethod("ApplyTitleBattleTraits", instance)!;
        var applyInspection = type.GetMethod("ApplyTitleInspectionCost", instance)!;
        var applyScheme = type.GetMethod("ApplyTitleScheme", instance)!;
        using var application = new GameApplication(new ModContext(AppContext.BaseDirectory, AppContext.BaseDirectory));
        typeof(ScriptMod).GetField("application", instance)!.SetValue(mod, application);

        var titles = new Dictionary<ushort, TitleMod.OfficerTitle>
        {
            [1] = new(60, "용사"),
            [2] = new(60, "용장"),
            [3] = new(60, "지용겸비"),
            [4] = new(60, "달인"),
            [5] = new(60, "만부부당"),
            [6] = new(60, "모장"),
            [7] = new(60, "영리교활"),
            [8] = new(60, "신기묘산"),
            [9] = new(60, "의협열사"),
            [10] = new(60, "저돌맹진"),
            [11] = new(60, "천하명장") { PrivateSoldiers = 500, PrivateSoldiersAssigned = 500 },
            [12] = new(60, "명장") { PrivateSoldiers = 500, PrivateSoldiersAssigned = 500 },
            [27] = new(60, "도적장"),
            [28] = new(60, "적도"),
            [29] = new(60, "도적왕"),
            [30] = new(60, "재상"),
            [31] = new(60, "병법가"),
            [32] = new(60, "효장"),
            [33] = new(60, "명경지수"),
            [34] = new(60, "유지"),
            [35] = new(60, "명사"),
            [36] = new(60, "장관"),
            [37] = new(60, "양장"),
            [38] = new(60, "영리교활"),
            [39] = new(60, "수전교자"),
            [40] = new(60, "선동가"),
            [44] = new(60, "관료"),
            [45] = new(60, "요언혹중"),
            [46] = new(60, "지장"),
            [47] = new(60, "변사"),
            [48] = new(60, "영리교활"),
            [49] = new(60, "대협객"),
            [50] = new(60, "충용의열")
        };

        refresh.Invoke(mod, [titles]);
        int checks = 0;

        foreach (var (column, row, direction, strength, position, expected) in
            new (int, int, int, int, byte, int)[]
            {
                (2, 1, 0, 1, 1, 10), (3, 1, 1, 1, 1, 10), (3, 2, 2, 1, 1, 10),
                (2, 3, 3, 1, 1, 10), (1, 2, 4, 1, 1, 10), (1, 1, 5, 1, 1, 10),
                (2, 1, 3, 1, 1, 0), (3, 2, 2, 0, 1, 0), (3, 2, 2, 1, 0, 0),
                (2, 2, 0, 1, 1, 0)
            })
        {
            BattleStatUnitRecord unit = new() { Tactic = 13, Wind = strength, WindDirection = direction };
            unit.Self.HasPosition = 1;
            unit.Self.Unit.X = 2;
            unit.Self.Unit.Y = 2;
            unit.Self.Unit.Officers[0] = 39;
            unit.Self.Unit.Officers[1] = unit.Self.Unit.Officers[2] = ushort.MaxValue;
            unit.Opponent.Present = 1;
            unit.Opponent.HasPosition = position;
            unit.Opponent.Unit.X = column;
            unit.Opponent.Unit.Y = row;

            var request = new BattleStatRequest(1, BattleStatKind.Attack, 100, unit, false);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException(
                    $"Incorrect fire tactic wind bonus at ({column}, {row}), direction {direction}.");

            ++checks;
        }

        foreach (var (kind, tactic, family, troop, expected) in new (BattleStatKind, int, int, byte, int)[]
        {
            (BattleStatKind.Attack, 0, 0, 5, 10),
            (BattleStatKind.Attack, 11, 3, 5, 10),
            (BattleStatKind.Attack, 11, 3, 9, 15),
            (BattleStatKind.TacticCommitted, 11, 3, 9, 0),
            (BattleStatKind.Attack, 11, 3, 9, 0)
        })
        {
            BattleStatUnitRecord unit = new() { Tactic = tactic, TacticKind = family };
            unit.Self.Unit.Officers[0] = 50;
            unit.Self.Troop = troop;
            var request = new BattleStatRequest(1, kind, 100, unit, false);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException(
                    $"Incorrect formation opening attack for tactic {tactic}, troop {troop}.");

            ++checks;
        }

        foreach (ushort officer in new ushort[] { 48, 49 })
        {
            int family = officer == 48 ? 3 : 1;
            foreach (var (kind, tactic, tacticKind, expected) in new (BattleStatKind, int, int, int)[]
            {
                (BattleStatKind.TacticCommitted, 6, 2, 0),
                (BattleStatKind.Attack, 6, 2, 0),
                (BattleStatKind.Attack, family == 3 ? 11 : 1, family, 10),
                (BattleStatKind.Attack, family == 3 ? 11 : 1, family, 10),
                (BattleStatKind.TacticCommitted, family == 3 ? 11 : 1, family, 0),
                (BattleStatKind.Attack, family == 3 ? 11 : 1, family, 0)
            })
            {
                BattleStatUnitRecord unit = new() { Tactic = tactic, TacticKind = tacticKind };
                unit.Self.Unit.Officers[0] = officer;
                unit.Self.Unit.Officers[1] = unit.Self.Unit.Officers[2] = ushort.MaxValue;
                var request = new BattleStatRequest(1, kind, 100, unit, false);
                apply.Invoke(mod, [request]);
                if (request.Delta != expected)
                    throw new InvalidOperationException(
                        $"Incorrect first tactic attack for officer {officer}, tactic {tactic}.");

                ++checks;
            }
        }

        foreach (var (officer, troop, status, expected) in new (ushort, byte, int, int)[]
        {
            (46, 1, 3, 20), (46, 9, 3, 0),
            (47, 9, 3, 20), (47, 1, 3, 0),
            (47, 9, 2, 0)
        })
        {
            BattleStatUnitRecord unit = new() { StepCost = status };
            unit.Self.Unit.Officers[0] = officer;
            unit.Self.Troop = troop;
            var request = new BattleStatRequest(1, BattleStatKind.StatusChance, 40, unit, false);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException($"Incorrect ambush confusion bonus for officer {officer}.");

            ++checks;
        }

        foreach (var (officer, kind, status, expected) in new (ushort, BattleStatKind, int, int)[]
        {
            (44, BattleStatKind.StatusChance, 3, 20),
            (44, BattleStatKind.StatusChance, 2, 0),
            (44, BattleStatKind.StatusChance, 1, 0),
            (45, BattleStatKind.StatusChance, 3, 20),
            (45, BattleStatKind.TacticCommitted, 0, 0),
            (45, BattleStatKind.StatusChance, 3, 0),
            (38, BattleStatKind.StatusChance, 1, 20)
        })
        {
            BattleStatUnitRecord unit = new() { Tactic = 3, StepCost = status };
            unit.Self.Unit.Officers[0] = officer;
            var request = new BattleStatRequest(1, kind, 40, unit, true);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException($"Incorrect opening status bonus for officer {officer}.");

            ++checks;
        }

        foreach (var (kind, tacticKind, expected) in new (BattleStatKind, int, int)[]
        {
            (BattleStatKind.TacticRange, 3, 1), (BattleStatKind.TacticRange, 3, 1),
            (BattleStatKind.TacticCommitted, 2, 0), (BattleStatKind.TacticRange, 3, 1),
            (BattleStatKind.TacticCommitted, 3, 0), (BattleStatKind.TacticRange, 3, 0)
        })
        {
            BattleStatUnitRecord unit = new() { TacticKind = tacticKind };
            unit.Self.Unit.Officers[0] = 11;
            var request = new BattleStatRequest(1, kind, 2, unit, false);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException($"Incorrect first bow tactic range during {kind}.");

            ++checks;
        }

        var applyArea = type.GetMethod("ApplyTitleTacticArea", instance)!;
        var battleEntries = (System.Collections.IDictionary)battleField.GetValue(mod)!;
        object originalBattleEntry = battleEntries["수전교자"]!;
        battleEntries["수전교자"] = JsonSerializer.Deserialize(
            """{"Order":"금탕지성","Tactics":["장궁원사","차도살인"]}""", originalBattleEntry.GetType());
        refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [42] = new(60, "수전교자") }]);

        foreach (var (kind, tactic, family, expected) in new (BattleStatKind, int, int, int)[]
        {
            (BattleStatKind.TacticRange, 13, 3, 1),
            (BattleStatKind.TacticCommitted, 16, 4, 0),
            (BattleStatKind.TacticRange, 16, 4, 0),
            (BattleStatKind.TacticRange, 11, 3, 1),
            (BattleStatKind.TacticCommitted, 11, 3, 0),
            (BattleStatKind.TacticRange, 13, 3, 0)
        })
        {
            BattleStatUnitRecord unit = new() { Tactic = tactic, TacticKind = family };
            unit.Self.Unit.Officers[0] = 42;
            var request = new BattleStatRequest(1, kind, 2, unit, false);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException(
                    $"Incorrect overlapping opening range for {kind}, tactic {tactic}.");

            ++checks;
        }

        battleEntries["수전교자"] = originalBattleEntry;
        object originalBowEntry = battleEntries["명장"]!;
        battleEntries["명장"] = JsonSerializer.Deserialize(
            """{"Order":null,"Tactics":["백보천양"]}""", originalBowEntry.GetType());
        refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [43] = new(60, "명장") }]);

        foreach (var (kind, amount, expected) in new (BattleStatKind, int, int)[]
        {
            (BattleStatKind.Attack, 100, 0),
            (BattleStatKind.BowTacticAvailability, 0, 0),
            (BattleStatKind.Attack, 100, 10),
            (BattleStatKind.BowTacticAvailability, 1, 0),
            (BattleStatKind.Attack, 100, 0),
            (BattleStatKind.BowTacticAvailability, 0, 0),
            (BattleStatKind.NormalAttackCommitted, 0, 0),
            (BattleStatKind.Attack, 100, 0)
        })
        {
            BattleStatUnitRecord unit = default;
            unit.Self.Unit.Officers[0] = 43;
            var request = new BattleStatRequest(1, kind, amount, unit, false);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException($"Incorrect bow fallback during {kind} ({amount}).");

            ++checks;
        }

        battleEntries["명장"] = originalBowEntry;
        refresh.Invoke(mod, [titles]);

        foreach (var (officer, kind, tactic, expected) in new (ushort, BattleStatKind, int, int)[]
        {
            (39, BattleStatKind.TacticRange, 3, 0),
            (39, BattleStatKind.TacticRange, 13, 1),
            (39, BattleStatKind.TacticCommitted, 16, 0),
            (39, BattleStatKind.TacticRange, 21, 0),
            (40, BattleStatKind.TacticCommitted, 27, 0),
            (40, BattleStatKind.TacticRange, 3, 1),
            (40, BattleStatKind.TacticCommitted, 3, 0),
            (40, BattleStatKind.TacticRange, 3, 0)
        })
        {
            BattleStatUnitRecord unit = new() { Tactic = tactic };
            unit.Self.Unit.Officers[0] = officer;
            var request = new BattleStatRequest(1, kind, 2, unit, false);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException(
                    $"Incorrect first tactic range for officer {officer}, tactic {tactic}.");

            ++checks;
        }

        foreach (var (officer, tactic, secondary, existing, expected) in
            new (ushort, int, bool, TacticAreaPattern?, TacticAreaPattern?)[]
            {
                (38, 3, false, null, TacticAreaPattern.AroundTarget),
                (38, 3, true, null, null),
                (38, 8, false, null, null),
                (1, 3, false, null, null),
                (38, 3, false, TacticAreaPattern.ThroughTarget, TacticAreaPattern.ThroughTarget)
            })
        {
            BattleStatUnitRecord unit = new() { Tactic = tactic, StepCost = secondary ? 1 : 0 };
            unit.Self.Unit.Officers[0] = officer;
            var request = new BattleStatRequest(1, BattleStatKind.TacticArea, 1, unit, false) { Area = existing };
            applyArea.Invoke(mod, [request]);
            if (request.Area != expected)
                throw new InvalidOperationException(
                    $"Incorrect disruption area for officer {officer}, tactic {tactic}.");

            ++checks;
        }

        foreach (var (officer, terrain, cost, expected) in new (ushort, int, int, int)[]
        {
            (27, 5, 7, -4), (27, 7, 7, 0),
            (28, 6, 7, -4), (28, 2, 3, 0),
            (29, 7, 7, -4), (29, 3, 2, 0), (1, 5, 7, 0)
        })
        {
            BattleStatUnitRecord movement = new() { Tactic = terrain, StepCost = 3 };
            movement.Self.Unit.Officers[0] = officer;
            var request = new BattleStatRequest(1, BattleStatKind.MoveCost, cost, movement, true);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException($"Wrong movement cost for officer {officer}, terrain {terrain}.");

            ++checks;
        }

        void Check(BattleStatKind kind, ushort officer, int expected, uint enemies = 0,
            byte opponentSide = 1, ushort deputy = ushort.MaxValue, byte selfSide = 0, int enemyMorale = 0,
            int tactic = 0, uint soldiers = 1000, uint capacity = 0, byte battleDay = 0, byte troop = 0,
            byte terrain = 0,
            int allyUnits = 0, int enemyUnits = 0)
        {
            BattleStatUnitRecord unit = default;
            unit.Self.Unit.Officers[0] = officer;
            unit.Self.Unit.Officers[1] = deputy;
            unit.Self.Unit.Officers[2] = ushort.MaxValue;
            unit.Tactic = tactic;
            unit.Allies = allyUnits;
            unit.Enemies = enemyUnits;
            unit.Self.BattleDay = battleDay;
            unit.Self.Troop = troop;
            unit.Self.Terrain = terrain;
            unit.Self.Unit.Soldiers = soldiers;
            unit.Self.Unit.Capacity = capacity;
            unit.Self.Side = selfSide;
            unit.Opponent.Present = enemies == 0 ? 0 : 1;
            unit.Opponent.Side = opponentSide;
            unit.Opponent.Morale = enemyMorale;
            unit.Opponent.Unit.Soldiers = enemies;

            var request = new BattleStatRequest(1, kind, 100, unit, true) { Delta = 3 };
            apply.Invoke(mod, [request]);
            if (request.Delta != 3 + expected)
                throw new InvalidOperationException(
                    $"{kind} for officer {officer}: expected {3 + expected}, got {request.Delta}");

            ++checks;
        }

        Check(BattleStatKind.Attack, 1, 15);
        Check(BattleStatKind.Attack, 32, 10, tactic: 3);
        Check(BattleStatKind.TacticCommitted, 32, 0, tactic: 3);
        Check(BattleStatKind.Attack, 32, 0);
        Check(BattleStatKind.Attack, 1, 20, tactic: 5);

        BattleStatUnitRecord preemptiveBow = new() { Tactic = 11, TacticKind = 3 };
        preemptiveBow.Self.Unit.Officers[0] = 1;
        preemptiveBow.Self.Troop = 9;
        var bowPreview = new BattleStatRequest(1, BattleStatKind.TacticRange, 2, preemptiveBow, false);
        apply.Invoke(mod, [bowPreview]);
        if (bowPreview.Delta != 1)
            throw new InvalidOperationException("Preemptive bow range did not apply before the first attack.");

        apply.Invoke(mod, [new BattleStatRequest(1, BattleStatKind.TacticCommitted, 0, preemptiveBow, true)]);
        ++checks;
        Check(BattleStatKind.Attack, 1, 5);
        Check(BattleStatKind.Attack, 1, 5, tactic: 5);
        Check(BattleStatKind.Attack, 4, 5, troop: 4);
        Check(BattleStatKind.Attack, 4, 10, troop: 5);
        Check(BattleStatKind.NormalAttackCommitted, 4, 0);
        Check(BattleStatKind.Attack, 4, 0, troop: 5);
        Check(BattleStatKind.Attack, 4, 10, tactic: 3);
        Check(BattleStatKind.TacticCommitted, 4, 0, tactic: 3);
        Check(BattleStatKind.Attack, 4, 0, tactic: 3);
        Check(BattleStatKind.Attack, 5, 10, troop: 4);
        Check(BattleStatKind.Initiative, 5, 10, battleDay: 1, troop: 5);
        Check(BattleStatKind.Initiative, 5, 0, battleDay: 1, troop: 4);
        Check(BattleStatKind.Initiative, 5, 0, battleDay: 2, troop: 5);
        Check(BattleStatKind.NormalAttackCommitted, 5, 0);
        Check(BattleStatKind.Attack, 11, 10, tactic: 14);
        Check(BattleStatKind.Attack, 11, 0, tactic: 13);
        Check(BattleStatKind.Attack, 1, 5, tactic: 14);

        foreach (var (officer, day, status, source, blocked) in new (ushort, byte, int, BattleStatusSource, long)[]
        {
            (30, 1, 3, BattleStatusSource.Direct, 1),
            (30, 2, 3, BattleStatusSource.Direct, 0),
            (30, 1, 1, BattleStatusSource.Trap, 0),
            (30, 1, 4, BattleStatusSource.Direct, 0),
            (1, 1, 3, BattleStatusSource.Direct, 0)
        })
        {
            BattleStatUnitRecord unit = new() { StepCost = (int)source };
            unit.Self.BattleDay = day;
            unit.Self.Unit.Officers[0] = officer;
            var request = new BattleStatRequest(1, BattleStatKind.StatusReceive, status, unit, true);
            apply.Invoke(mod, [request]);
            if (request.Delta != blocked)
                throw new InvalidOperationException(
                    $"Wrong opening status guard for officer {officer}, day {day}, status {status}.");

            ++checks;
        }

        Check(BattleStatKind.Move, 27, 2, battleDay: 1);
        Check(BattleStatKind.Move, 27, 0, battleDay: 2);
        Check(BattleStatKind.Move, 27, 0);
        Check(BattleStatKind.Move, 32, 2, battleDay: 1, troop: 5);
        Check(BattleStatKind.Move, 32, 0, battleDay: 1, troop: 4);
        Check(BattleStatKind.Move, 32, 0, battleDay: 2, troop: 8);
        Check(BattleStatKind.TrapMorale, 31, 50);

        foreach (var (executing, expected) in new[] { (false, 1), (true, 1), (true, 0), (false, 0) })
        {
            BattleStatUnitRecord unit = default;
            unit.Self.Unit.Officers[0] = 33;
            var request = new BattleStatRequest(1, BattleStatKind.StatusReceive, 3, unit, executing);
            apply.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException(
                    "One-time status guard did not distinguish forecast from execution.");

            ++checks;
        }

        Check(BattleStatKind.TrapMorale, 1, 0);
        Check(BattleStatKind.Defense, 30, 10, soldiers: 500, capacity: 1000);
        Check(BattleStatKind.Defense, 30, 20, soldiers: 500, capacity: 1000, battleDay: 1);
        Check(BattleStatKind.Defense, 30, 10, soldiers: 501, capacity: 1000, battleDay: 1);
        Check(BattleStatKind.Defense, 30, 0, soldiers: 501, capacity: 1000, battleDay: 2);
        Check(BattleStatKind.Defense, 31, 10, battleDay: 1);
        Check(BattleStatKind.Defense, 30, 0, soldiers: 501, capacity: 1000);
        Check(BattleStatKind.Defense, 30, 0, soldiers: 0, capacity: 1000);
        Check(BattleStatKind.Attack, 30, 0, soldiers: 500, capacity: 1000);
        Check(BattleStatKind.Attack, 1, 10, deputy: 2);
        Check(BattleStatKind.Attack, 2, 15);
        Check(BattleStatKind.Defense, 3, 10);
        Check(BattleStatKind.Defense, 11, 0);
        Check(BattleStatKind.Attack, 12, 10);
        Check(BattleStatKind.Attack, 12, 15, terrain: 5);
        Check(BattleStatKind.NormalAttackCommitted, 12, 0);
        Check(BattleStatKind.Attack, 12, 0);
        Check(BattleStatKind.NormalAttackCommitted, 11, 0);
        titles[11] = titles[11] with { PrivateTraining = 100 };
        titles[12] = titles[12] with { PrivateTraining = 25 };
        refresh.Invoke(mod, [titles]);
        Check(BattleStatKind.Attack, 11, 0);
        Check(BattleStatKind.Defense, 12, 0);
        titles[11] = titles[11] with { DeployedPrivateTroops = new(1, 1000, 500) };
        titles[12] = titles[12] with { DeployedPrivateTroops = new(1, 1000, 500) };
        refresh.Invoke(mod, [titles]);
        Check(BattleStatKind.Defense, 11, 35);
        Check(BattleStatKind.Attack, 11, 20);
        Check(BattleStatKind.Attack, 12, 15);
        Check(BattleStatKind.Defense, 12, 5);
        Check(BattleStatKind.Initiative, 11, 0);
        Check(BattleStatKind.Attack, 7, 0, deputy: 12);
        Check(BattleStatKind.Defense, 7, 0, deputy: 11);
        Check(BattleStatKind.Attack, 12, 15, deputy: 2);
        titles[11] = titles[11] with { DeployedPrivateTroops = null };
        titles[12] = titles[12] with { DeployedPrivateTroops = null };
        refresh.Invoke(mod, [titles]);
        Check(BattleStatKind.Defense, 11, 0);
        Check(BattleStatKind.Attack, 12, 0);
        Check(BattleStatKind.Defense, 8, 0);
        Check(BattleStatKind.Defense, 8, 10, selfSide: 1);
        Check(BattleStatKind.Defense, 3, 10, deputy: 8, selfSide: 1);
        Check(BattleStatKind.Initiative, 4, 10);
        Check(BattleStatKind.Initiative, 9, 10);
        Check(BattleStatKind.Initiative, 9, 0, selfSide: 1);
        Check(BattleStatKind.Attack, 10, 10, allyUnits: 2, enemyUnits: 2);
        Check(BattleStatKind.Attack, 10, 15, tactic: 3, allyUnits: 2, enemyUnits: 3);
        Check(BattleStatKind.TacticCommitted, 10, 0, tactic: 3);
        Check(BattleStatKind.Attack, 10, 15, enemies: 1000, enemyMorale: 1);
        Check(BattleStatKind.Attack, 10, 0, enemies: 1000);
        Check(BattleStatKind.Attack, 10, 0, enemies: 1000, opponentSide: 0, enemyMorale: 1);
        Check(BattleStatKind.Attack, 5, 15, enemies: 1001);
        Check(BattleStatKind.Attack, 5, 0, enemies: 1000);
        Check(BattleStatKind.Attack, 5, 0, enemies: 999);
        Check(BattleStatKind.Attack, 5, 0, enemies: 1001, opponentSide: 0);
        Check(BattleStatKind.Attack, 5, 0);
        Check(BattleStatKind.Move, 2, 0);
        titles.Remove(2);
        refresh.Invoke(mod, [titles]);
        Check(BattleStatKind.Attack, 2, 0);

        void CheckInspection(ushort officer, int cost, int discount)
        {
            var request = new InspectionCostRequest(officer, 2, cost) { Delta = 1 };
            applyInspection.Invoke(mod, [request]);
            if (request.Delta != 1 - discount)
                throw new InvalidOperationException(
                    $"Inspection for officer {officer}: expected {discount} discount, got {1 - request.Delta}");

            ++checks;
        }

        CheckInspection(1, 10, 2);
        CheckInspection(3, 10, 0);
        titles[1] = new(60, "호용");
        refresh.Invoke(mod, [titles]);
        CheckInspection(1, 10, 4);
        CheckInspection(1, 3, 3);
        titles.Remove(1);
        refresh.Invoke(mod, [titles]);
        CheckInspection(1, 10, 0);

        titles[1] = new(60, "참모");
        titles[2] = new(60, "고론탁설");
        refresh.Invoke(mod, [titles]);

        foreach (var (officer, kind, expected) in new[]
        {
            (6, SchemeKind.Sabotage, 8),
            (6, SchemeKind.Incite, 0),
            (7, SchemeKind.Sabotage, 8),
            (7, SchemeKind.Incite, 8),
            (1, SchemeKind.Sabotage, 4),
            (1, SchemeKind.Incite, 0),
            (2, SchemeKind.Sabotage, 0),
            (2, SchemeKind.Incite, 8)
        })
        {
            var request = new SchemeRequest(1, kind, 0, (ushort)officer, 43) { Delta = 3 };
            applyScheme.Invoke(mod, [request]);
            if (request.Delta != 3 + expected)
                throw new InvalidOperationException(
                    $"{kind} for officer {officer}: expected {3 + expected}, got {request.Delta}");

            ++checks;
        }

        var incomeField = type.GetField("titleIncomeBonuses", instance)!;
        var incomeTitles = new Dictionary<ushort, TitleMod.OfficerTitle>
        {
            [1] = new(60, "관료"),
            [2] = new(60, "집정"),
            [3] = new(60, "장관"),
            [4] = new(60, "양장"),
            [5] = new(60, "변사"),
            [6] = new(60, "용사"),
            [7] = new(60, "지장"),
            [8] = new(60, "병법가"),
            [9] = new(60, "지용겸비"),
            [10] = new(60, "관리"),
            [11] = new(60, "능리"),
            [12] = new(60, "선동가"),
            [13] = new(60, "요언혹중"),
            [14] = new(60, "권위"),
            [15] = new(60, "신기묘산"),
            [16] = new(60, "책사"),
            [17] = new(60, "참모"),
            [18] = new(60, "참모")
        };

        refresh.Invoke(mod, [incomeTitles]);
        foreach (var (officer, kind, expected) in new (ushort, SchemeKind, long)[]
        {
            (12, SchemeKind.Sabotage, 10), (13, SchemeKind.Sabotage, 30),
            (12, SchemeKind.Incite, 0), (13, SchemeKind.Incite, 0)
        })
        {
            var request = new SchemeRequest(1, kind, 0, officer, 100);
            applyScheme.Invoke(mod, [request]);
            if (request.Delta != expected)
                throw new InvalidOperationException($"Wrong {kind} adjustment for officer {officer}");

            ++checks;
        }

        var bonuses =
            (Dictionary<ushort, (IncomeKind Kind, int Percent, bool ScaleByDevelopment, uint MinimumTroops)[]>)incomeField.GetValue(mod)!;
        (IncomeKind Kind, int Percent, bool ScaleByDevelopment, uint MinimumTroops)[] expectedIncome =
        [
            (IncomeKind.Gold, 10, false, 0), (IncomeKind.Gold, 20, false, 0),
            (IncomeKind.Troops, 10, false, 0), (IncomeKind.Troops, 20, false, 0), (IncomeKind.Salary, -10, false, 0)
        ];

        for (ushort officer = 1; officer <= expectedIncome.Length; officer++)
        {
            if (!bonuses[officer].SequenceEqual([expectedIncome[officer - 1]]))
                throw new InvalidOperationException($"Wrong income bonus for officer {officer}");
            ++checks;
        }

        var income = type.GetMethod("ApplyTitleIncome", instance)!.CreateDelegate<CityIncomeHandler>(mod);
        var api = new NativeApi
        {
            Version = NativeContract.Version,
            Size = (uint)sizeof(NativeApi),
            Connection = new() { Capabilities =
                NativeCapability.Ui | NativeCapability.GameData | NativeCapability.Memory },
            Invoke = &IncomeGameCall
        };

        nint previous = Native.Enter(&api);
        try
        {
            incomeTitles[19] = new(60, "설객");
            application.World.RefreshSession();
            var privateTroops = type.GetMethod("ApplyPrivateTroops", instance)!;
            const string titleSaveKey = "s8.titles.officers.v1";
            var balance = type.GetField("balance", instance)!;
            balance.SetValue(mod, balance.FieldType.GetMethod("Load", BindingFlags.NonPublic | BindingFlags.Static)!
                .Invoke(null, [Path.Combine(AppContext.BaseDirectory, "title-balance.json")]));

            var onEvent = type.GetMethod("OnEvent", instance)!;
            var pendingRecruitment = type.GetField("confirmPrivateRecruitment", instance)!;
            int confirmations = 0;
            Action confirm = () => confirmations++;
            pendingRecruitment.SetValue(mod, confirm);
            onEvent.Invoke(mod, [ScriptEvent.PrivateRecruitmentConfirmed, 0, -1]);
            onEvent.Invoke(mod, [ScriptEvent.PrivateRecruitmentConfirmed, 0, 0]);
            if (confirmations != 0)
                throw new InvalidOperationException("A cancelled private troop command was confirmed later.");

            ++checks;
            pendingRecruitment.SetValue(mod, confirm);
            onEvent.Invoke(mod, [ScriptEvent.PrivateRecruitmentConfirmed, 0, 0]);
            onEvent.Invoke(mod, [ScriptEvent.PrivateRecruitmentConfirmed, 0, 0]);
            if (confirmations != 1)
                throw new InvalidOperationException("A private troop command did not confirm exactly once.");

            ++checks;
            var save = application.World.SaveData;
            save.Set(titleSaveKey, new Dictionary<ushort, TitleMod.OfficerTitle>
            {
                [1] = new(60, "장관") { PrivateSoldiers = 200, PrivateTraining = 95 }
            });
            var train = type.GetMethod("OpenPrivateTraining", instance)!;
            train.Invoke(mod, null);
            if (trainingPreview != (200u, 95u, 100u))
                throw new InvalidOperationException("The training confirmation did not receive the capped preview.");

            onEvent.Invoke(mod, [ScriptEvent.PrivateRecruitmentConfirmed, 0, -1]);
            if (save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1].PrivateTraining != 95)
                throw new InvalidOperationException("Cancelling training changed the saved training level.");
            if (actionPoints != 100)
                throw new InvalidOperationException("Cancelling training spent action points.");

            actionPoints = 39;
            trainingPreview = default;
            train.Invoke(mod, null);
            if (trainingPreview != default)
                throw new InvalidOperationException("Training opened without enough action points.");

            actionPoints = 100;
            train.Invoke(mod, null);
            onEvent.Invoke(mod, [ScriptEvent.PrivateRecruitmentConfirmed, 0, 0]);
            if (save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1]
                is not { PrivateTraining: 100, PrivateSoldiers: 200 })
                throw new InvalidOperationException("Confirming training did not save the previewed improvement.");
            if (actionPoints != 60)
                throw new InvalidOperationException("Confirming training did not spend 40 action points.");

            checks += 6;
            BattleStatUnitRecord trainedFormation = default;
            trainedFormation.Self.Unit.Officers[0] = 1;
            trainedFormation.Self.Unit.Soldiers = 1000;
            trainedFormation.Tactic = 1;
            Check(BattleStatKind.Defense, 1, 0);

            var trainedDeployment =
                new BattleStatRequest(1, BattleStatKind.PrivateTroopDeployment, 200, trainedFormation, true);
            privateTroops.Invoke(mod, [trainedDeployment]);
            if (trainedDeployment.Delta != 200)
                throw new InvalidOperationException("The trained private troops were not included in the formation.");

            ++checks;
            Check(BattleStatKind.Defense, 1, 20);
            Check(BattleStatKind.Attack, 1, 20, tactic: 27);
            openingUnits = new BattleUnitRecord[4];

            for (int i = 0; i < openingUnits.Length; i++)
            {
                ref var unit = ref openingUnits[i];
                unit = new() { Token = (ulong)i + 1, Identity = (ulong)i + 1,
                    Soldiers = i == 0 ? 980u : 1000u, Capacity = 1000 };

                fixed (ushort* members = unit.Officers)
                {
                    members[0] = (ushort)(34 + i);
                    members[1] = members[2] = ushort.MaxValue;
                }
            }

            refresh.Invoke(mod, [titles]);
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 1]);
            Check(BattleStatKind.DailyRecovery, 34, 0, soldiers: 980, capacity: 1000);
            Check(BattleStatKind.DailyRecovery, 34, 40, soldiers: 960, capacity: 1000);
            Check(BattleStatKind.DailyRecovery, 34, 0, soldiers: 800, capacity: 1000);
            Check(BattleStatKind.DailyRecovery, 35, 200, soldiers: 500, capacity: 1000);
            Check(BattleStatKind.DailyRecovery, 36, 200, soldiers: 750, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.DailyRecovery, 37, 100, soldiers: 750, capacity: 1000, battleDay: 1);
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            openingMorale.Clear();
            openingUnits = new BattleUnitRecord[3];

            for (int i = 0; i < openingUnits.Length; i++)
            {
                ref var unit = ref openingUnits[i];
                unit = new() { Token = (ulong)i + 1, Identity = (ulong)i + 1, Soldiers = 1000,
                    Capacity = 1000, Morale = 40, Y = i == 0 ? 0 : 1, Side = (byte)(i == 2 ? 1 : 0) };

                fixed (ushort* members = unit.Officers)
                {
                    members[0] = (ushort)(40 + i);
                    members[1] = members[2] = ushort.MaxValue;
                }
            }

            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle>
            {
                [40] = new(60, "비장군"),
                [41] = new(60, "효장")
            }]);
            // 첫날 몫은 1일째 차례 시작에서만 건다: 2일째(원군 도착 등)에는 걸리지 않는다.
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 2]);
            if (openingMorale.Count != 0)
                throw new InvalidOperationException("Opening morale applied on the second day.");

            ++checks;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 1]);
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 1]);
            if (openingMorale.Count != 2 || openingMorale.GetValueOrDefault(1UL) != 5 ||
                openingMorale.GetValueOrDefault(2UL) != 10)
                throw new InvalidOperationException(
                    "Opening morale and the adjacent rally did not apply exactly once.");

            ++checks;
            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [40] = new(60, "국사") }]);
            openingUnits[0].Soldiers = 850;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 1]);
            openingUnits[1].Soldiers = 950;
            openingUnits[2].Soldiers = 800;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnEnded, 0, 1]);
            if (openingUnits[0].Soldiers != 850 || openingUnits[1].Soldiers != 950)
                throw new InvalidOperationException("Neighbor recovery triggered before the source lost soldiers.");

            ++checks;
            openingUnits[0].Soldiers = 700;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnEnded, 0, 2]);
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnEnded, 0, 3]);
            if (openingUnits[0].Soldiers != 800 || openingUnits[1].Soldiers != 1000 || openingUnits[2].Soldiers != 800)
                throw new InvalidOperationException(
                    "Neighbor recovery affected an enemy, exceeded capacity, or triggered twice.");

            ++checks;
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            openingUnits[0].Soldiers = 0;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 1]);
            openingUnits[0].Soldiers = 850;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 2]);
            openingUnits[0].Soldiers = 700;
            openingUnits[1].Soldiers = 950;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnEnded, 0, 2]);
            if (openingUnits[0].Soldiers != 800 || openingUnits[1].Soldiers != 1000 || openingUnits[2].Soldiers != 800)
                throw new InvalidOperationException(
                    "Neighbor recovery did not apply to a unit first observed on day two.");

            ++checks;
            var module = (IScriptModule)mod;

            using (var scene = new UiScene())
            {
                var prior = UiScene.Dispatching;
                int clicked = 0;

                try
                {
                    UiScene.Dispatching = mod;
                    scene.Create("chronicle collision").Clicked = value => clicked = value;
                }
                finally { UiScene.Dispatching = prior; }

                save.Set(titleSaveKey, new Dictionary<ushort, TitleMod.OfficerTitle> { [1] = new(60, null) });
                resultFame = 0;
                module.Dispatch(ScriptEvent.ChronicleResultRequested, 26, 724);
                module.Dispatch(ScriptEvent.ChronicleEventCompleted, 26, 724);
                module.Dispatch(ScriptEvent.Click, 26, 93);

                var paid = save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1];
                if (clicked != 93 || resultFame != 8 || paid.Points != 68 ||
                    paid.CompletedStories is not ["chronicle.26"])
                    throw new InvalidOperationException("A live dialog absorbed a chronicle or lost its own click.");

                ++checks;
            }

            var reconcile = type.GetMethod("ReconcileChronicleFame", instance)!;
            save.Set(titleSaveKey, new Dictionary<ushort, TitleMod.OfficerTitle>
            {
                [1] = new(60, "용사", CompletedStories: ["request.574", "chronicle.26"]) { SpentPoints = 20 },
                [2] = new(68, null, CompletedStories: ["chronicle.41"])
            });
            chronicleHistory = [new(26, 724), new(7, 525), new(7, 526), new(41, 896), new(42, 900),
                new(2, 505), new(2, 724), new(126, 904)];
            reconcile.Invoke(mod, null);

            var settled = seasonalSave;
            reconcile.Invoke(mod, null);
            module.Dispatch(ScriptEvent.ChronicleEventCompleted, 7, 526);
            var restored = save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)!;
            if (restored[1] is not { Points: 84, SpentPoints: 20, Title: "용사",
                    CompletedStories: ["request.574", "chronicle.26", "chronicle.7", "chronicle.42",
                        "chronicle.126"] } ||
                restored[2].Points != 68 || !ReferenceEquals(settled, seasonalSave))
                throw new InvalidOperationException(
                    "Chronicle reconciliation duplicated awards or changed existing records.");

            chronicleHistory = [];
            ++checks;
            using var balanceJson =
                JsonDocument.Parse(File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "title-balance.json")));

            foreach (var group in balanceJson.RootElement.GetProperty("chronicleFameByGroup").EnumerateObject())
            {
                int groupId = int.Parse(group.Name, System.Globalization.CultureInfo.InvariantCulture);
                int reward = group.Value.GetProperty("points").GetInt32();
                int[] endings = group.Value.GetProperty("endings").EnumerateObject()
                    .Select(ending => int.Parse(ending.Name, System.Globalization.CultureInfo.InvariantCulture))
                    .ToArray();

                foreach (int stageId in endings)
                {
                    save.Set(titleSaveKey, new Dictionary<ushort, TitleMod.OfficerTitle> { [1] = new(60, null) });
                    resultFame = 0;
                    module.Dispatch(ScriptEvent.ChronicleResultRequested, groupId, stageId);
                    if (resultFame != reward)
                        throw new InvalidOperationException(
                            $"Incorrect preview for chronicle {groupId}, stage {stageId}.");

                    module.Dispatch(ScriptEvent.ChronicleEventCompleted, groupId, stageId);
                    if (save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1].Points != 60 + reward)
                        throw new InvalidOperationException(
                            $"Incorrect settlement for chronicle {groupId}, stage {stageId}.");

                    using var reloaded = new GameWorld(scriptAssembly: typeof(int).Assembly);
                    reloaded.BeginSession(1);
                    var persisted = reloaded.SaveData.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)?[1];
                    if (persisted?.Points != 60 + reward || persisted.CompletedStories is not [var story] ||
                        story != $"chronicle.{groupId}")
                        throw new InvalidOperationException(
                            $"Incorrect saved reward for chronicle {groupId}, stage {stageId}.");

                    checks += 3;

                    foreach (int replayStage in endings)
                    {
                        resultFame = 0;
                        onEvent.Invoke(mod, [ScriptEvent.ChronicleResultRequested, groupId, replayStage]);
                        if (resultFame != 0)
                            throw new InvalidOperationException(
                                $"Repeated preview for chronicle {groupId}, stage {replayStage} after {stageId}.");

                        onEvent.Invoke(mod, [ScriptEvent.ChronicleEventCompleted, groupId, replayStage]);
                        if (save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1].Points != 60 + reward)
                            throw new InvalidOperationException(
                                $"Repeated settlement for chronicle {groupId}, stage {replayStage} after {stageId}.");

                        checks += 2;
                    }
                }
            }
            // The original chronicle graph marks these stages as intermediate.
            (int Group, int Stage)[] intermediateStages =
            [
                (2, 505), (2, 506), (2, 507), (4, 515), (5, 518), (5, 519), (7, 523), (7, 524),
                (8, 527), (26, 723), (34, 752), (40, 761), (41, 893), (41, 894), (41, 895),
                (42, 897), (42, 898), (42, 899), (51, 532), (52, 731), (53, 741), (54, 736),
                (55, 534), (56, 743), (57, 770), (57, 771), (57, 772), (58, 733), (59, 738),
                (126, 901), (126, 902), (126, 903), (135, 931)
            ];

            save.Set(titleSaveKey, new Dictionary<ushort, TitleMod.OfficerTitle> { [1] = new(60, null) });
            foreach (var (groupId, stageId) in intermediateStages)
            {
                resultFame = 0;
                onEvent.Invoke(mod, [ScriptEvent.ChronicleResultRequested, groupId, stageId]);
                onEvent.Invoke(mod, [ScriptEvent.ChronicleEventCompleted, groupId, stageId]);
                var title = save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1];
                if (resultFame != 0 || title.Points != 60 || title.CompletedStories is { Length: > 0 })
                    throw new InvalidOperationException(
                        $"Intermediate chronicle stage awarded fame: {groupId}/{stageId}.");

                ++checks;
            }

            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [40] = new(60, "저돌맹진") }]);
            var rally = type.GetMethod("ApplyActionMorale", instance)!;
            var battleWorld = mod.Effects.Battle;
            mod.Effects.UnitActionEnded += rally.CreateDelegate<Action<BattleWorld>>(mod);
            openingMorale.Clear();
            actingUnit = 1;
            battleWorld.Refresh();
            battleWorld.EndEvent();
            openingUnits[1].Soldiers = 0;
            mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            if (openingMorale.Count != 0)
                throw new InvalidOperationException("Defeat rally triggered on an ally loss.");

            ++checks;
            openingUnits[2].Soldiers = 0;

            for (int i = 0; i < 2; i++)
            {
                mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            }

            if (openingMorale.Count != 1 || openingMorale.GetValueOrDefault(1UL) != 5)
                throw new InvalidOperationException("Defeat rally was not applied once to the acting unit.");

            ++checks;
            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [40] = new(60, "효장") }]);

            for (int i = 0; i < 2; i++)
            {
                BattleStatUnitRecord cast = new() { Tactic = 27 };
                cast.Self.Unit.Officers[0] = 40;
                apply.Invoke(mod, [new BattleStatRequest(1, BattleStatKind.TacticCommitted, 0, cast, true)]);
                mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            }

            if (openingMorale.GetValueOrDefault(1UL) != 10)
                throw new InvalidOperationException("First tactic rally did not apply exactly once.");

            ++checks;
            actingUnit = 0;
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [40] = new(60, "권위") }]);
            openingUnits[0].Soldiers = 850;
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 1]);
            Check(BattleStatKind.Defense, 40, 0, soldiers: 850, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.Defense, 40, 10, soldiers: 800, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.Defense, 40, 10, soldiers: 800, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.TacticDefenseCommitted, 40, 0, soldiers: 800, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.Defense, 40, 0, soldiers: 750, capacity: 1000, battleDay: 2);
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnStarted, 0, 1]);

            BattleStatUnitRecord attack = default;
            attack.Self.Unit.Officers[0] = 41;
            attack.Opponent.Present = 1;
            attack.Opponent.Unit.Officers[0] = 40;
            attack.Opponent.Unit.Soldiers = 800;
            apply.Invoke(mod, [new BattleStatRequest(1, BattleStatKind.NormalAttackCommitted, 0, attack, true)]);
            Check(BattleStatKind.Defense, 40, 10, soldiers: 750, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.TacticDefenseCommitted, 40, 0, soldiers: 750, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.Defense, 40, 0, soldiers: 750, capacity: 1000, battleDay: 2);

            // 견벽청야: an action that ended without an attack or tactic is a wait.
            actingUnit = 1;
            mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            Check(BattleStatKind.Defense, 40, 10, soldiers: 750, capacity: 1000, battleDay: 2);

            // A counter right after defending keeps the wait; the acting unit's attack ends it.
            Check(BattleStatKind.Attack, 40, 0);
            Check(BattleStatKind.Defense, 40, 10, soldiers: 750, capacity: 1000, battleDay: 2);
            mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            Check(BattleStatKind.Attack, 40, 0);
            Check(BattleStatKind.Defense, 40, 0, soldiers: 750, capacity: 1000, battleDay: 2);
            Check(BattleStatKind.NormalAttackCommitted, 40, 0);
            mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            Check(BattleStatKind.Defense, 40, 0, soldiers: 750, capacity: 1000, battleDay: 2);

            // 유적심입 counts only a wait on the unit's first action of the battle.
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [40] = new(60, "도적왕") }]);
            Check(BattleStatKind.TacticCommitted, 40, 0, tactic: 3);
            mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            Check(BattleStatKind.Defense, 40, 0, soldiers: 1000, capacity: 1000, battleDay: 2);
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
            Check(BattleStatKind.Defense, 40, 10, soldiers: 1000, capacity: 1000, battleDay: 2);

            // 토붕와해: the first attack tactic against a waiting enemy.
            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [41] = new(60, "효장") }]);
            foreach (var (waitingTarget, expected) in new[] { (true, 20), (false, 10) })
            {
                if (!waitingTarget)
                {
                    Check(BattleStatKind.NormalAttackCommitted, 40, 0);
                    mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
                }

                BattleStatUnitRecord breach = new() { Tactic = 3 };
                breach.Self.Unit.Officers[0] = 41;
                breach.Self.Unit.Officers[1] = breach.Self.Unit.Officers[2] = ushort.MaxValue;
                breach.Self.Side = 1;
                breach.Self.BattleDay = 2;
                breach.Opponent.Present = 1;
                breach.Opponent.Unit.Officers[0] = 40;
                breach.Opponent.Unit.Soldiers = 1000;

                var request = new BattleStatRequest(1, BattleStatKind.Attack, 100, breach, true);
                apply.Invoke(mod, [request]);
                if (request.Delta != expected)
                    throw new InvalidOperationException(
                        $"토붕와해 against waiting={waitingTarget}: expected {expected}, got {request.Delta}");

                ++checks;
            }

            // 동장철벽 halves fire troop losses and 불퇴철진 blocks one morale loss, only while waiting.
            BattleStatRequest Burn(BattleStatKind kind, bool executing)
            {
                BattleStatUnitRecord fire = new();
                fire.Self.Unit.Officers[0] = 40;
                fire.Self.Unit.Officers[1] = fire.Self.Unit.Officers[2] = ushort.MaxValue;
                fire.Self.Unit.Soldiers = 1000;

                var request = new BattleStatRequest(1, kind, 100, fire, executing);
                apply.Invoke(mod, [request]);
                ++checks;

                return request;
            }

            foreach (var (title, waiting) in new[] { ("지장", false), ("지장", true), ("금강불괴", false),
                ("금강불괴", true) })
            {
                onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
                refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [40] = new(60, title) }]);
                if (waiting)
                    mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
                int expectedDelta = title == "지장" && waiting ? -50 : 0;
                if (Burn(BattleStatKind.BurnDamage, true).Delta != expectedDelta)
                    throw new InvalidOperationException($"{title} burn damage while waiting={waiting}");

                bool guarded = title == "금강불괴" && waiting;
                if (Burn(BattleStatKind.BurnMorale, false).PreventLoss != guarded ||
                    Burn(BattleStatKind.MoraleLoss, true).PreventLoss != guarded ||
                    Burn(BattleStatKind.BurnMorale, true).PreventLoss)
                    throw new InvalidOperationException($"{title} morale loss while waiting={waiting}");

                onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
                if (waiting)
                    mod.Effects.Dispatch(ScriptEvent.BattleUnitActionEnded);
                if (Burn(BattleStatKind.BurnMorale, true).PreventLoss != guarded ||
                    Burn(BattleStatKind.MoraleLoss, true).PreventLoss)
                    throw new InvalidOperationException($"{title} burn morale loss while waiting={waiting}");
            }

            actingUnit = 0;
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle>
            {
                [40] = new(60, "도적왕"),
                [41] = new(60, "도적왕")
            }]);
            BattleStatUnitRecord ambush = new();
            ambush.Self.Unit.Officers[0] = 40;
            ambush.Opponent.Unit.Officers[0] = 42;
            ambush.Opponent.Present = 1;
            ambush.Opponent.Side = 1;

            void CheckFollowUp(BattleStatUnitRecord exchange, ushort attacker, ushort target, int expected)
            {
                exchange.Self.Unit.Officers[0] = attacker;
                exchange.Opponent.Unit.Officers[0] = target;
                var request = new BattleStatRequest(1, BattleStatKind.Attack, 100, exchange, false);
                apply.Invoke(mod, [request]);
                if (request.Delta != expected)
                    throw new InvalidOperationException($"Unexpected ambush follow-up bonus for {attacker}/{target}.");

                ++checks;
            }

            CheckFollowUp(ambush, 41, 42, 0);
            apply.Invoke(mod, [new BattleStatRequest(1, BattleStatKind.AmbushPanicSucceeded, 0, ambush, true)]);
            CheckFollowUp(ambush, 41, 42, 10);
            CheckFollowUp(ambush, 40, 42, 0);
            CheckFollowUp(ambush, 41, 43, 0);
            onEvent.Invoke(mod, [ScriptEvent.BattleTurnEnded, 0, 1]);
            CheckFollowUp(ambush, 41, 42, 0);

            foreach (var (title, troop, expected) in new[]
            {
                ("책사", 9, 10), ("참모", 9, 10), ("대협객", 1, 10), ("지용겸비", 1, 10),
                ("참모", 1, 0), ("지용겸비", 9, 0), ("도적왕", 9, 0)
            })
            {
                refresh.Invoke(mod, [new Dictionary<ushort, TitleMod.OfficerTitle> { [40] = new(60, title) }]);
                ambush.Self.Troop = (byte)troop;
                ambush.Self.AmbushAttack = 0;
                var normal = new BattleStatRequest(1, BattleStatKind.Attack, 100, ambush, false);
                apply.Invoke(mod, [normal]);
                ambush.Self.AmbushAttack = 1;

                var surprise = new BattleStatRequest(1, BattleStatKind.Attack, 100, ambush, true);
                apply.Invoke(mod, [surprise]);
                if (surprise.Delta - normal.Delta != expected)
                    throw new InvalidOperationException($"Unexpected ambush attack bonus for {title}/{troop}.");

                ++checks;
            }

            save.Set(titleSaveKey, new Dictionary<ushort, TitleMod.OfficerTitle> { [1] = new(60, null) });
            foreach (var (stage, preview, points) in new[] { (505, 0, 60), (508, 8, 68), (508, 0, 68), (510, 0, 68) })
            {
                resultFame = 0;
                onEvent.Invoke(mod, [ScriptEvent.ChronicleResultRequested, 2, stage]);
                if (resultFame != preview ||
                    save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1].Points
                    != (preview == 0 ? points : points - preview))
                    throw new InvalidOperationException($"Incorrect chronicle result preview for stage {stage}.");

                onEvent.Invoke(mod, [ScriptEvent.ChronicleEventCompleted, 2, stage]);
                if (save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1].Points != points)
                    throw new InvalidOperationException($"Incorrect chronicle fame settlement for stage {stage}.");

                checks += 2;
            }

            foreach (var (mission, notice, points) in new[] { (489, 0, 68), (574, 4, 72), (574, 0, 72) })
            {
                resultFame = 0;
                onEvent.Invoke(mod, [ScriptEvent.TavernMissionCompleted, 0, mission]);
                if (resultFame != notice ||
                    save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![1].Points != points)
                    throw new InvalidOperationException($"Incorrect tavern fame settlement for mission {mission}.");

                ++checks;
            }

            Dictionary<ushort, TitleMod.OfficerTitle> privateTitles = new()
            {
                [23] = new(60, "천하명장") { PrivateSoldiers = 500, PrivateTraining = 100 },
                [44] = new(60, "유협") { PrivateSoldiers = 200 },
                [45] = new(60, "용사") { PrivateSoldiers = 200 }
            };

            application.World.SaveData.Set(titleSaveKey, privateTitles);
            BattleStatUnitRecord formation = default;
            formation.Self.Unit.Soldiers = 1000;
            formation.Tactic = 1;
            formation.Self.Unit.Officers[0] = 45;

            var noPrivate = new BattleStatRequest(1, BattleStatKind.PrivateTroopDeployment, 300, formation, true);
            var deploy = privateTroops.CreateDelegate<Action<BattleStatRequest>>(mod);
            deploy(noPrivate);
            long startPrivate = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 100; ++i)
                deploy(noPrivate);

            long privateBytes = GC.GetAllocatedBytesForCurrentThread() - startPrivate;
            Console.WriteLine($"사병 출진 변경 없음 100회 할당 {privateBytes}바이트");
            if (noPrivate.Delta != 0)
                throw new InvalidOperationException("사병을 동원할 수 없는 장수의 병력 변경");

            ++checks;
            foreach (var (officer, expected) in new (ushort, int)[] { (44, 200), (45, 0) })
            {
                formation.Self.Unit.Officers[0] = officer;
                var capacityRequest =
                    new BattleStatRequest(1, BattleStatKind.PrivateTroopCapacity, 0, formation, false);
                privateTroops.Invoke(mod, [capacityRequest]);
                if (capacityRequest.Delta != expected)
                    throw new InvalidOperationException($"Wrong private troop capacity for officer {officer}.");

                var deploymentRequest =
                    new BattleStatRequest(1, BattleStatKind.PrivateTroopDeployment, 300, formation, true);
                privateTroops.Invoke(mod, [deploymentRequest]);
                if (deploymentRequest.Delta != expected)
                    throw new InvalidOperationException($"Wrong private troop deployment for officer {officer}.");

                checks += 2;
            }

            // AI 출진은 데려갈 수를 65535 로 넘겨, 부대장이 가진 사병을 모두 데려간다.
            privateTitles[44] = privateTitles[44] with { DeployedPrivateTroops = null };
            application.World.SaveData.Set(titleSaveKey, privateTitles);
            formation.Self.Unit.Officers[0] = 44;
            var aiDeployment =
                new BattleStatRequest(1, BattleStatKind.PrivateTroopDeployment, ushort.MaxValue, formation, true);
            privateTroops.Invoke(mod, [aiDeployment]);
            if (aiDeployment.Delta != 200)
                throw new InvalidOperationException("AI march did not take every private soldier.");

            ++checks;
            formation.Self.Unit.Officers[0] = 23;
            var deployment = new BattleStatRequest(1, BattleStatKind.PrivateTroopDeployment, 300, formation, true);
            privateTroops.Invoke(mod, [deployment]);
            if (deployment.Delta != 300)
                throw new InvalidOperationException("Private troops did not deploy with the requested formation.");

            ++checks;
            Check(BattleStatKind.NormalAttackCommitted, 23, 0);
            Check(BattleStatKind.Attack, 23, 20);
            formation.Self.Unit.Soldiers = 1300;

            var settlement = new BattleStatRequest(1, BattleStatKind.PrivateTroopSettlement, 0, formation, true);
            privateTroops.Invoke(mod, [settlement]);
            if (settlement.Delta != 300)
                throw new InvalidOperationException("Settlement did not distinguish private from regular troops.");

            ++checks;
            var returned = new BattleStatRequest(1, BattleStatKind.PrivateTroopSettled, 200, formation, true);
            privateTroops.Invoke(mod, [returned]);
            privateTroops.Invoke(mod, [returned]);
            if (application.World.SaveData.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)![23]
                is not { PrivateSoldiers: 400, PrivateSoldiersAssigned: 300, DeployedPrivateTroops: null })
                throw new InvalidOperationException("Private troop casualties were not settled exactly once.");

            ++checks;
            Check(BattleStatKind.Attack, 23, 0);
            incomeTitles[24] = new(60, "호용");
            incomeTitles[26] = new(60, "호용무쌍");
            refresh.Invoke(mod, [incomeTitles]);
            Check(BattleStatKind.Attack, 23, 5);
            Check(BattleStatKind.Attack, 25, 10);
            Check(BattleStatKind.Attack, 23, 0, tactic: 1);
            Check(BattleStatKind.Attack, 25, 0, tactic: 1);
            incomeTitles[24] = new(60, "달인");
            incomeTitles[26] = new(60, "만부부당");
            refresh.Invoke(mod, [incomeTitles]);
            Check(BattleStatKind.Defense, 23, 5);
            Check(BattleStatKind.Defense, 25, 10);
            Check(BattleStatKind.Attack, 25, 0);
            incomeTitles[24] = new(60, "맹장");
            incomeTitles[26] = new(60, "저돌맹진");
            refresh.Invoke(mod, [incomeTitles]);
            Check(BattleStatKind.Attack, 23, 5, battleDay: 1);
            Check(BattleStatKind.Attack, 25, 10, tactic: 1, battleDay: 1);
            Check(BattleStatKind.Attack, 25, 0, battleDay: 2);
            incomeTitles[24] = new(60, "용장");
            incomeTitles[26] = new(60, "귀신");
            refresh.Invoke(mod, [incomeTitles]);
            Check(BattleStatKind.Initiative, 23, 5, battleDay: 1);
            Check(BattleStatKind.Initiative, 25, 10, battleDay: 1);
            Check(BattleStatKind.Initiative, 25, 0, battleDay: 2);
            incomeTitles[24] = new(60, "모장");
            incomeTitles[26] = new(60, "영리교활");
            refresh.Invoke(mod, [incomeTitles]);
            Check(BattleStatKind.Move, 23, 2, battleDay: 1);
            Check(BattleStatKind.Move, 25, 4, battleDay: 1);
            Check(BattleStatKind.Move, 25, 0, battleDay: 2);
            incomeTitles[26] = new(60, "무술사범");
            refresh.Invoke(mod, [incomeTitles]);
            Check(BattleStatKind.Attack, 25, 0, tactic: 3);
            Check(BattleStatKind.Attack, 25, 10);
            Check(BattleStatKind.NormalAttackCommitted, 25, 0);
            Check(BattleStatKind.Attack, 25, 0);
            onEvent.Invoke(mod, [ScriptEvent.BattleSessionEnded, 0, 0]);
            Check(BattleStatKind.Attack, 25, 10);

            foreach (var (officer, expected) in new (ushort, long)[] { (20, -20), (19, 0) })
            {
                var request = new SchemeRequest(1, SchemeKind.Incite, 19, officer, 100);
                applyScheme.Invoke(mod, [request]);
                if (request.Delta != expected)
                    throw new InvalidOperationException($"Wrong incite defense for officer {officer}");

                ++checks;
            }

            var missingCity = new SchemeRequest(1, SchemeKind.Incite, 51, 20, 100) { Delta = 3 };
            applyScheme.Invoke(mod, [missingCity]);
            if (missingCity.Delta != 3)
                throw new InvalidOperationException("A missing city changed the incite adjustment.");

            ++checks;
            var previousSession = new SchemeRequest(2, SchemeKind.Incite, 19, 20, 100) { Delta = 3 };
            applyScheme.Invoke(mod, [previousSession]);
            if (previousSession.Delta != 3)
                throw new InvalidOperationException("A stale scheme request changed the incite adjustment.");

            ++checks;
            foreach (var (city, kind, delta) in new (byte, IncomeKind, long)[]
            {
                (1, IncomeKind.Gold, 100), (2, IncomeKind.Gold, 200),
                (3, IncomeKind.Troops, 100), (4, IncomeKind.Troops, 200),
                (5, IncomeKind.Salary, -100), (1, IncomeKind.Troops, 0),
                (6, IncomeKind.Gold, 0), (7, IncomeKind.GrainUpkeep, -100),
                (8, IncomeKind.GrainUpkeep, -200), (8, IncomeKind.Grain, 0),
                (9, IncomeKind.Grain, 100), (9, IncomeKind.GrainUpkeep, -100),
                (9, IncomeKind.Gold, 0), (10, IncomeKind.Grain, 50),
                (11, IncomeKind.Grain, 100), (11, IncomeKind.GrainUpkeep, 0),
                (12, IncomeKind.Gold, 100), (13, IncomeKind.Gold, 200),
                (14, IncomeKind.Gold, 200), (15, IncomeKind.Troops, 100),
                (16, IncomeKind.GrainUpkeep, -150), (17, IncomeKind.GrainUpkeep, -300),
                (18, IncomeKind.GrainUpkeep, 0), (17, IncomeKind.Grain, 0),
                (51, IncomeKind.Gold, 0)
            })
            {
                var request = new CityIncomeContext(1, kind, city, 1000, false);
                long adjustment = 3;
                income(in request, ref adjustment);
                if (adjustment != 3 + delta)
                    throw new InvalidOperationException($"Wrong {kind} income adjustment for city {city}");

                ++checks;
            }

            seasonalCities = new()
            {
                [(1, CityValue.Troops)] = 950, [(1, CityValue.TroopLimit)] = 1000,
                [(1, CityValue.Grain)] = 1000,
                [(2, CityValue.Troops)] = 500, [(2, CityValue.TroopLimit)] = 2000,
                [(2, CityValue.Grain)] = 101,
                [(3, CityValue.PublicOrder)] = 98, [(3, CityValue.Gold)] = 1000,
                [(4, CityValue.PublicOrder)] = 70, [(5, CityValue.PublicOrder)] = 3,
                [(6, CityValue.Technology)] = 980, [(6, CityValue.TechnologyLimit)] = 1000,
                [(7, CityValue.Development)] = 300, [(7, CityValue.DevelopmentLimit)] = 500,
                [(7, CityValue.Commerce)] = 800, [(7, CityValue.CommerceLimit)] = 2000,
                [(8, CityValue.Development)] = 200, [(8, CityValue.DevelopmentLimit)] = 200,
                [(9, CityValue.Development)] = 300, [(9, CityValue.DevelopmentLimit)] = 350,
                [(10, CityValue.Development)] = 400, [(10, CityValue.DevelopmentLimit)] = 900,
                [(11, CityValue.PublicOrder)] = 60, [(12, CityValue.PublicOrder)] = 60,
                [(12, CityValue.Revolt)] = 1,
                [(19, CityValue.PublicOrder)] = 94
            };

            application.World.SaveData.Set("s8.titles.officers.v1", new Dictionary<ushort, TitleMod.OfficerTitle>
            {
                [1] = new(60, "의장"), [2] = new(60, "충용의열"), [3] = new(60, "국사"),
                [4] = new(60, "권위"), [5] = new(60, "권위"), [6] = new(60, "신기묘산"),
                [7] = new(60, "거괴"), [8] = new(60, "재상"),
                [11] = new(60, "논객"), [12] = new(60, "고론탁설"),
                [13] = new(60, "유지"), [14] = new(60, "명사"), [19] = new(60, "설객")
            });
            var seasonal = type.GetMethod("ApplySeasonalDefense", instance)!;
            var award = type.GetMethod("AwardSeasonalDomesticActivity", instance)!;
            var gateRepair = type.GetMethod("ApplyTitleDomesticBonus", instance)!;
            var gateOfficer = application.World.GetOfficer(45);

            foreach (var (title, before, expected) in new[]
            {
                ("책사", 50L, 60L), ("참모", 50L, 70L), ("신기묘산", 50L, 80L),
                ("신기묘산", 95L, 100L), ("금강불괴", 50L, 80L), ("용사", 50L, 50L),
                ("수전교자", 50L, 70L), ("상인", 50L, 50L), ("호상", 50L, 50L)
            })
            {
                seasonalCities[(50, CityValue.Defense)] = before;
                seasonalCities[(50, CityValue.DefenseLimit)] = 100;
                var currentTitles = save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)!;
                currentTitles[45] = new(60, title);
                save.Set(titleSaveKey, currentTitles);
                gateRepair.Invoke(mod, [new DomesticActivityInfo(1, gateOfficer, DomesticActivityKind.Commerce)]);
                if (seasonalCities[(50, CityValue.Defense)] != before)
                    throw new InvalidOperationException("Gate repair bonus applied to commerce.");

                gateRepair.Invoke(mod, [new DomesticActivityInfo(1, gateOfficer, DomesticActivityKind.GateRepair)]);
                if (seasonalCities[(50, CityValue.Defense)] != expected)
                    throw new InvalidOperationException($"Incorrect gate repair bonus for {title}.");

                checks += 2;
            }

            var shopTitles = save.Get<Dictionary<ushort, TitleMod.OfficerTitle>>(titleSaveKey)!;
            foreach (var (title, before, expected) in new[]
            {
                ("상인", 50L, 60L), ("호상", 50L, 70L), ("호상", 95L, 100L),
                ("수전교자", 50L, 50L)
            })
            {
                seasonalCities[(50, CityValue.Commerce)] = before;
                seasonalCities[(50, CityValue.CommerceLimit)] = 100;
                shopTitles[45] = new(60, title);
                save.Set(titleSaveKey, shopTitles);
                gateRepair.Invoke(mod, [new DomesticActivityInfo(1, gateOfficer, DomesticActivityKind.GateRepair)]);
                if (seasonalCities[(50, CityValue.Commerce)] != before)
                    throw new InvalidOperationException("Shop expansion applied to gate repair.");

                gateRepair.Invoke(mod, [new DomesticActivityInfo(1, gateOfficer, DomesticActivityKind.Commerce)]);
                if (seasonalCities[(50, CityValue.Commerce)] != expected)
                    throw new InvalidOperationException($"Incorrect shop expansion bonus for {title}.");

                checks += 2;
            }

            seasonal.Invoke(mod, [new GameDate(208, 4)]);
            foreach (ushort officer in new ushort[] { 21, 22 })
            {
                var activity =
                    new DomesticActivityInfo(1, application.World.GetOfficer(officer), DomesticActivityKind.Commerce);
                award.Invoke(mod, [activity]);
                award.Invoke(mod, [activity]);
            }

            seasonal.Invoke(mod, [new GameDate(208, 4)]);
            foreach (var (city, field, expected) in new (ulong, CityValue, long)[]
            {
                (1, CityValue.Troops, 1000), (1, CityValue.Grain, 900),
                (2, CityValue.Troops, 550), (2, CityValue.Grain, 1),
                (3, CityValue.PublicOrder, 100), (3, CityValue.Gold, 960),
                (4, CityValue.PublicOrder, 62), (5, CityValue.PublicOrder, 0),
                (6, CityValue.Technology, 1000),
                (7, CityValue.Development, 300), (7, CityValue.Commerce, 900),
                (8, CityValue.Development, 200), (9, CityValue.Development, 350),
                (10, CityValue.Development, 400),
                (11, CityValue.PublicOrder, 65), (12, CityValue.PublicOrder, 80),
                (19, CityValue.PublicOrder, 99),
                (21, CityValue.Gold, 100), (22, CityValue.Gold, 200)
            })
            {
                if (seasonalCities[(city, field)] != expected)
                    throw new InvalidOperationException($"Wrong seasonal {field} for city {city}");
                ++checks;
            }

            application.World.EndSession();
            application.World.RefreshSession();
            seasonal.Invoke(mod, [new GameDate(208, 4)]);
            seasonal.Invoke(mod, [new GameDate(208, 5)]);
            if (seasonalCities[(4, CityValue.PublicOrder)] != 62)
                throw new InvalidOperationException(
                    "Seasonal penalty repeated after loading or in a non-season month.");

            ++checks;
            seasonal.Invoke(mod, [new GameDate(208, 7)]);
            if (seasonalCities[(19, CityValue.PublicOrder)] != 100)
                throw new InvalidOperationException("Seasonal public order recovery exceeded or missed its cap.");

            ++checks;
            award.Invoke(mod,
                [new DomesticActivityInfo(1, application.World.GetOfficer(21), DomesticActivityKind.Cultivation)]);
            if (seasonalCities[(21, CityValue.Gold)] != 200)
                throw new InvalidOperationException("Domestic award did not resume next quarter.");

            ++checks;
            if (seasonalCities[(4, CityValue.PublicOrder)] != 54)
                throw new InvalidOperationException("Seasonal penalty did not resume next quarter.");

            ++checks;
        }
        finally
        {
            seasonalCities = null;
            seasonalSave = [];
            openingUnits = [];
            openingMorale.Clear();
            Native.Leave(previous);
        }

        incomeTitles[1] = new(60, "용사");
        refresh.Invoke(mod, [incomeTitles]);
        bonuses = (Dictionary<ushort, (IncomeKind Kind, int Percent, bool ScaleByDevelopment, uint MinimumTroops)[]>)incomeField.GetValue(mod)!;
        if (bonuses.ContainsKey(1) || bonuses.ContainsKey(6))
            throw new InvalidOperationException("An unrelated title granted an income bonus.");

        return checks + 1;
    }
}
