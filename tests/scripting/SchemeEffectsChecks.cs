using System.Text.Json;
using S8.Scripting;
using S8.Titles;

// 난세의 암류 3단계: 기간이 있는 비책(봉인·수탈·오합·구재·점량)의 사용 조건, 방책 대응, 수입 보정.
internal static class SchemeEffectsChecks
{
    private const byte Us = 1, Them = 2;
    private const int Month = 2400;
    private static readonly ushort[] Region = [20, 21];

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static TimedScheme Scheme(string id) => SchemeEffects.Find(id)!;

    private static SchemeState Ready(int stock = 2, int guard = 2) => SchemeState.Empty with
    {
        Known = new Dictionary<string, string[]>
        {
            [Us.ToString()] = [.. SchemeEffects.All.Select(scheme => scheme.Id), SchemeOperations.Alienation],
            [Them.ToString()] = [SchemeEffects.SealGuard, SchemeEffects.PlunderGuard, SchemeEffects.RabbleGuard],
        },
        Stock = SchemeEffects.All.Select(scheme => ($"{Us}:{scheme.Id}", stock))
            .Append(($"{Us}:{SchemeOperations.Alienation}", stock))
            .Concat(new[] { SchemeEffects.SealGuard, SchemeEffects.PlunderGuard, SchemeEffects.RabbleGuard }
                .Select(id => ($"{Them}:{id}", guard)))
            .ToDictionary(pair => pair.Item1, pair => pair.Item2),
    };

    private static string? Check(string id, SchemeState schemes, SchemeOpsState ops, SchemeEffectsState effects,
        byte target = Them, int month = Month, int strategyPoints = 100, bool authority = true, ushort[]? cities = null) =>
        SchemeEffects.Check(schemes, ops, effects, Scheme(id), Us, authority, strategyPoints, target, cities ?? Region, month);

    private static TimedResult Use(string id, SchemeState schemes, SchemeOpsState ops, SchemeEffectsState effects,
        byte target = Them, int seed = 1, bool counter = false, ushort[]? cities = null, int month = Month) =>
        SchemeEffects.Resolve(schemes, ops, effects, Scheme(id), Us, 70, target, 10, cities ?? Region, month, seed,
            counter, 70);

    public static int Run()
    {
        int checks = 0;
        var ops = SchemeOpsState.Empty;
        var none = SchemeEffectsState.Empty;
        var ready = Ready();

        foreach (var (source, target, opponent, expected) in new (byte, byte, byte?, bool[])[]
        {
            (Them, Them, Us, [true, true, false, false]),
            (Them, Them, null, [true, false, false, false]),
            (Us, Them, null, [true, true, false, false]),
            (Them, Us, null, [true, true, true, false]),
            (Us, Us, null, [true, true, true, false]),
        })
        {
            Expect(Enumerable.Range(0, 4).Select(level => SchemeEffects.ReportVisible(level, Us, source, target, opponent))
                .SequenceEqual(expected), "보고 단계가 대상 세력 또는 전투 상대를 잘못 구별합니다.");
            ++checks;
        }
        foreach (int level in Enumerable.Range(0, 4))
        {
            Expect(SchemeEffects.ReportVisible(level, Us, Us, Them, fromMenu: true) &&
                   SchemeEffects.ReportVisible(level, Us, Us, Us, fromMenu: true),
                $"보고 단계 {level}에서 직접 쓴 비책의 결과가 생략됩니다.");
            ++checks;
        }
        Expect(Enumerable.Range(0, 4).Select(level =>
                SchemeEffects.ReportVisible(level, Us, Us, Them, benefitsSource: true)).SequenceEqual([true, true, true, false]) &&
               !SchemeEffects.ReportVisible(2, Us, Them, 3, benefitsSource: true), "수탈 이득을 받는 세력의 보고 단계");
        ++checks;
        var losses = SchemeOperations.OutstandingLosses([new(Us, 5), new(Them, 3)], 4);
        Expect(losses.SequenceEqual([new LoyaltyLossSource(Us, 1), new LoyaltyLossSource(Them, 3)]) &&
               SchemeOperations.OutstandingLosses(null, 2).Single() == new LoyaltyLossSource(null, 2), "이간 감점 출처 복원");
        ++checks;

        // 사용 조건
        Expect(SchemeEffects.All.Where(scheme => scheme.Target != TimedTarget.Self)
            .All(scheme => Check(scheme.Id, ready, ops, none) is null), "조건을 갖췄는데 적 대상 비책을 쓸 수 없습니다.");
        Expect(Check(SchemeEffects.Wealth, ready, ops, none, target: Us) is null, "자기 세력에 구재를 쓸 수 없습니다.");
        Expect(Check(SchemeEffects.Wealth, ready, ops, none) is not null, "적 세력에 구재를 쓸 수 있습니다.");
        Expect(Check(SchemeEffects.Plunder, ready, ops, none, target: Us) is not null, "자기 세력에 수탈을 쓸 수 있습니다.");
        Expect(Check(SchemeEffects.Seal, ready, ops, none, authority: false) is not null, "권한 없이 쓸 수 있습니다.");
        Expect(Check(SchemeEffects.Seal, Ready(stock: 0), ops, none) is not null, "재고 없이 쓸 수 있습니다.");
        Expect(Check(SchemeEffects.Seal, ready, ops, none, strategyPoints: 0) is not null, "전략 포인트 없이 쓸 수 있습니다.");
        Expect(Check(SchemeEffects.Plunder, ready, ops, none, cities: []) is not null, "대상 도시 없이 쓸 수 있습니다.");
        checks += 8;

        // 실행: 재고 1 소모, 효과가 기간만큼 남음, 달·재사용·중복 제한
        var plundered = Use(SchemeEffects.Plunder, ready, ops, none);
        var effect = plundered.Effects.Active.Single();
        Expect(SchemeWorkshop.StockOf(plundered.Schemes, Us, SchemeEffects.Plunder) == 1, "재고가 1 줄지 않았습니다.");
        Expect(effect is { Force: Us, Target: Them, LaunchCity: 10, Until: Month + 2 } && effect.Cities.SequenceEqual(Region),
            "수탈 효과가 3개월·대상 도시권으로 남지 않았습니다.");
        Expect(Check(SchemeEffects.Rabble, plundered.Schemes, plundered.Ops, plundered.Effects) is not null,
            "같은 달에 비책을 두 번 쓸 수 있습니다.");
        Expect(Check(SchemeEffects.Plunder, plundered.Schemes, plundered.Ops, plundered.Effects, month: Month + 2) is not null,
            "2개월 뒤에 같은 비책을 다시 쓸 수 있습니다.");
        Expect(Check(SchemeEffects.Plunder, plundered.Schemes, plundered.Ops, plundered.Effects, month: Month + 3) is null,
            "3개월 뒤에도 다시 쓸 수 없습니다.");
        checks += 5;

        // 방책: 재고가 있을 때만 대응, 막히면 효과 없음, 대응하면 성공·실패와 관계없이 1 소모
        int Seed(bool countered) => Enumerable.Range(0, 1000).First(seed =>
            Use(SchemeEffects.Plunder, ready, ops, none, seed: seed, counter: true).Counter!.Countered == countered);
        var blocked = Use(SchemeEffects.Plunder, ready, ops, none, seed: Seed(true), counter: true);
        var pierced = Use(SchemeEffects.Plunder, ready, ops, none, seed: Seed(false), counter: true);
        Expect(blocked.Effects.Active.Count == 0 && pierced.Effects.Active.Count == 1, "방책 결과와 효과가 맞지 않습니다.");
        Expect(SchemeWorkshop.StockOf(blocked.Schemes, Them, SchemeEffects.PlunderGuard) == 1 &&
               SchemeWorkshop.StockOf(pierced.Schemes, Them, SchemeEffects.PlunderGuard) == 1 &&
               SchemeWorkshop.StockOf(blocked.Schemes, Them, SchemeEffects.RabbleGuard) == 2,
            "대응한 방책만 1 소모되지 않았습니다.");
        Expect(SchemeWorkshop.StockOf(blocked.Schemes, Us, SchemeEffects.Plunder) == 1, "막혀도 비책 재고는 써야 합니다.");
        Expect(Use(SchemeEffects.Plunder, Ready(guard: 0), ops, none, counter: true).Counter is null, "재고 없이 대응했습니다.");
        Expect(Use(SchemeEffects.Wealth, ready, ops, none, target: Us, counter: true).Counter is null,
            "방책이 없는 비책에 대응했습니다.");
        checks += 5;

        // 봉인: 대상 세력은 2개월 동안 비책을 못 쓰고, 그 세력이 걸어 둔 효과가 풀린다
        var theirs = new SchemeEffectsState([new ActiveEffect(SchemeEffects.Plunder, Them, Us, 20, [10], Month + 2),
            new ActiveEffect(SchemeEffects.Wealth, Us, Us, 10, [10], Month + 2)]);
        var sealedResult = SchemeEffects.Resolve(ready, ops, theirs, Scheme(SchemeEffects.Seal), Us, 70, Them, 10, Region,
            Month, 1, false, 0);
        Expect(sealedResult.Effects.Active.Single().Force == Us, "봉인이 대상 세력의 효과만 풀지 않았습니다.");
        Expect(SchemeEffects.IsSealed(sealedResult.Ops, Them, Month) && SchemeEffects.IsSealed(sealedResult.Ops, Them, Month + 1) &&
               !SchemeEffects.IsSealed(sealedResult.Ops, Them, Month + 2) && !SchemeEffects.IsSealed(sealedResult.Ops, Us, Month),
            "봉인 기간이 2개월이 아닙니다.");
        var ledger = new SchemeEffectsState([
            new(SchemeEffects.Plunder, Us, Them, 10, [20], Month),
            new(SchemeEffects.Rally, Us, Us, 10, [10], Month),
            new(SchemeEffects.Artless, Them, Us, 20, [10], Month - 1)]);
        var ownRows = SchemeEffects.ForceReports(Us, Month, ledger, sealedResult.Ops, id => $"F{id}").ToList();
        var enemyRows = SchemeEffects.ForceReports(Them, Month, ledger, sealedResult.Ops, id => $"F{id}").ToList();
        Expect(ownRows.Count == 2 && ownRows.All(row => row.Kind == "강화" && row.Caster == "F1" && row.Remaining.Length > 0) &&
               enemyRows.Count == 2 && enemyRows.All(row => row.Kind == "약화" && row.Caster == "F1" && row.Effect.Length > 0),
            "세력 기법 탭의 강화·약화·시전자·만료 판정");
        Expect(SchemeEffects.ForceReports(Them, Month, none,
            new SchemeOpsState(new Dictionary<string, int> { [SchemeEffects.SealKey(Them)] = Month }), id => $"F{id}")
            .Single().Caster == "기록 없음", "구버전 봉인의 시전 세력을 추측했습니다.");
        checks += 2;
        var theirReady = ready with
        {
            Known = new Dictionary<string, string[]> { [Them.ToString()] = [SchemeEffects.Rabble, SchemeOperations.Alienation] },
            Stock = new Dictionary<string, int> { [$"{Them}:{SchemeEffects.Rabble}"] = 1, [$"{Them}:{SchemeOperations.Alienation}"] = 1 },
        };
        Expect(SchemeEffects.Check(theirReady, sealedResult.Ops, none, Scheme(SchemeEffects.Rabble), Them, true, 100, Us,
            Region, Month + 1) is not null, "봉인당한 세력이 비책을 쓸 수 있습니다.");
        Expect(SchemeOperations.CheckAlienation(theirReady, sealedResult.Ops, Them, true, 100, Us,
            [new RegionCity(10, [101, 102], 50)], Month + 1) is not null, "봉인당한 세력이 이간을 쓸 수 있습니다.");
        Expect(SchemeEffects.Check(theirReady, sealedResult.Ops, none, Scheme(SchemeEffects.Rabble), Them, true, 100, Us,
            Region, Month + 2) is null, "봉인이 풀린 뒤에도 비책을 쓸 수 없습니다.");
        checks += 5;

        // 정리: 기간이 끝났거나 도시 주인이 바뀌면 빠진다
        byte? Owner(ushort city) => city switch { 10 => Us, 20 => Them, 21 => Us, _ => null };
        var pruned = SchemeEffects.Prune(plundered.Effects, Month + 1, Owner);
        Expect(pruned.Active.Single().Cities.SequenceEqual(new ushort[] { 20 }), "주인이 바뀐 도시가 남았습니다.");
        Expect(SchemeEffects.Prune(plundered.Effects, Month + 3, Owner).Active.Count == 0, "기간이 끝난 효과가 남았습니다.");
        Expect(SchemeEffects.Prune(plundered.Effects, Month, city => city == 10 ? Them : Owner(city)).Active.Count == 0,
            "받는 도시를 잃었는데 수탈이 남았습니다.");
        Expect(ReferenceEquals(SchemeEffects.Prune(plundered.Effects, Month, city => city == 10 ? Us : Them), plundered.Effects),
            "바뀐 것이 없는데 새 상태를 돌려줬습니다.");
        checks += 4;

        // 수입 보정
        long Last(ushort city, IncomeKind kind) => (city, kind) switch
        {
            (20, IncomeKind.Gold) => 1000, (21, IncomeKind.Gold) => 500, _ => 0,
        };
        long Delta(SchemeEffectsState effects, IncomeKind kind, ushort city, long amount) =>
            SchemeEffects.IncomeDelta(effects.Active, kind, city, amount, Last);
        Expect(Delta(plundered.Effects, IncomeKind.Gold, 20, 1000) == -200 && Delta(plundered.Effects, IncomeKind.Gold, 21, 500) == -100 &&
               Delta(plundered.Effects, IncomeKind.Gold, 10, 800) == 300, "수탈로 잃은 금과 얻은 금이 같지 않습니다.");
        Expect(Delta(plundered.Effects, IncomeKind.Salary, 20, 100) == 0 && Delta(plundered.Effects, IncomeKind.Gold, 30, 100) == 0,
            "수탈이 봉록이나 권역 밖 도시를 건드렸습니다.");
        // 분기 정산(1·4·7·10월)은 지난 석 달 몫이다. 4월 평정에서 건 3개월 수탈(6월까지)은 7월 정산에 걸리고,
        // 그 뒤 10월 정산의 예상치에는 걸리지 않는다. 5월에 건 것(7월까지)도 7월 정산 한 번만 걸린다.
        int april = SchemeOperations.MonthIndex(200, 4), july = april + 3;
        bool Hits(int cast, int month, bool settling) => SchemeEffects.ForSettlement(
            [new ActiveEffect(SchemeEffects.Plunder, Us, Them, 10, [20], cast + 2)], month, settling).Length == 1;
        Expect(Enumerable.Range(april, 3).All(month => Hits(april, month, settling: false)) && Hits(april, july, settling: true) &&
               !Hits(april, july, settling: false) && !Hits(april, july + 3, settling: true),
            "4월에 건 3개월 수탈이 7월 정산 한 번에만 걸리지 않습니다.");
        Expect(Hits(april + 1, april + 1, settling: false) && Hits(april + 1, july, settling: true) &&
               !Hits(april + 1, july, settling: false) && !Hits(april + 1, july + 3, settling: true),
            "5월에 건 3개월 수탈이 7월 정산 한 번에만 걸리지 않습니다.");
        checks += 2;

        var rabble = Use(SchemeEffects.Rabble, ready, ops, none);
        Expect(Delta(rabble.Effects, IncomeKind.Troops, 20, 400) == -200 && Delta(rabble.Effects, IncomeKind.Gold, 20, 400) == 0,
            "오합이 징병 수입만 절반으로 줄이지 않았습니다.");
        var wealth = Use(SchemeEffects.Wealth, ready, ops, none, target: Us, cities: [10]);
        Expect(Delta(wealth.Effects, IncomeKind.Gold, 10, 800) == 80 && Delta(wealth.Effects, IncomeKind.Troops, 10, 50) == 5 &&
               Delta(wealth.Effects, IncomeKind.Salary, 10, 100) == 0 && Delta(wealth.Effects, IncomeKind.Gold, 20, 800) == 0,
            "구재가 자기 도시의 금·군량·병력 수입만 10% 늘리지 않았습니다.");
        var granary = Use(SchemeEffects.Granary, ready, ops, none, target: Us, cities: [10]);
        Expect(Delta(granary.Effects, IncomeKind.Salary, 10, 100) == -100 && Delta(granary.Effects, IncomeKind.Grain, 10, 5000) == 1000 &&
               Delta(granary.Effects, IncomeKind.Gold, 10, 800) == 0, "점량이 봉록을 없애고 군량 수입을 20% 늘리지 않았습니다.");
        checks += 5;

        // 절도: 걸린 세력만, 기간(석 달) 동안만 원군이 묶인다. 수입은 건드리지 않고, 방책에 막히면 걸리지 않는다
        var cutoff = Use(SchemeEffects.Cutoff, ready, ops, none);
        Expect(SchemeEffects.IsCutOff(cutoff.Effects.Active, Them, Month) && SchemeEffects.IsCutOff(cutoff.Effects.Active, Them, Month + 2),
            "절도가 걸린 세력의 원군을 석 달 동안 묶지 않았습니다.");
        Expect(!SchemeEffects.IsCutOff(cutoff.Effects.Active, Us, Month) && !SchemeEffects.IsCutOff(cutoff.Effects.Active, Them, Month + 3),
            "절도가 다른 세력이나 기간이 지난 달에도 걸려 있습니다.");
        Expect(Delta(cutoff.Effects, IncomeKind.Gold, 20, 1000) == 0 && Delta(cutoff.Effects, IncomeKind.Troops, 20, 400) == 0,
            "절도가 수입을 건드렸습니다.");
        Expect(!SchemeEffects.IsCutOff(rabble.Effects.Active, Them, Month), "오합이 원군 길을 끊었습니다.");
        var guardedCutoff = Enumerable.Range(1, 200).Select(seed => Use(SchemeEffects.Cutoff,
            Ready() with { Known = new Dictionary<string, string[]>(Ready().Known) { [Them.ToString()] = [SchemeEffects.CutoffGuard] },
                           Stock = new Dictionary<string, int>(Ready().Stock) { [$"{Them}:{SchemeEffects.CutoffGuard}"] = 1 } },
            ops, none, seed: seed, counter: true)).First(result => result.Counter is { Countered: true });
        Expect(!SchemeEffects.IsCutOff(guardedCutoff.Effects.Active, Them, Month) &&
               guardedCutoff.Schemes.Stock[$"{Them}:{SchemeEffects.CutoffGuard}"] == 0, "절도 방책에 막혔는데 원군 길이 끊겼습니다.");
        Expect(SchemeEffects.BeforeBattle(SchemeEffects.Cutoff) && !SchemeEffects.BeforeBattle(SchemeEffects.Rabble),
            "절도가 전투 직전에 쓰는 비책이 아니거나 오합이 그런 비책입니다.");
        Expect(SchemeEffects.OwnBeforeBattle(attacking: true).SequenceEqual([SchemeEffects.Rally, SchemeEffects.Throng]) &&
               SchemeEffects.OwnBeforeBattle(attacking: false).SequenceEqual([SchemeEffects.Throng, SchemeEffects.Rally]) &&
               SchemeEffects.OwnBeforeBattle(true).All(SchemeEffects.BeforeBattle),
            "전투 직전에 AI 가 공격할 때는 고무부터, 지킬 때는 용중부터 보지 않습니다.");
        checks += 1;
        checks += 6;

        // 용중·고무: 건 세력에만, 기간 동안만 걸리고 수입은 건드리지 않는다. 고무는 공격·방어의 10%를 더한다
        var throng = Use(SchemeEffects.Throng, ready, ops, none, target: Us, cities: [10]);
        Expect(SchemeEffects.HasOwn(throng.Effects.Active, SchemeEffects.Throng, Us, Month + 2) &&
               !SchemeEffects.HasOwn(throng.Effects.Active, SchemeEffects.Throng, Us, Month + 3) &&
               !SchemeEffects.HasOwn(throng.Effects.Active, SchemeEffects.Throng, Them, Month) &&
               !SchemeEffects.HasOwn(throng.Effects.Active, SchemeEffects.Rally, Us, Month),
            "용중이 건 세력에 석 달 동안만 걸리지 않았습니다.");
        var rally = Use(SchemeEffects.Rally, ready, ops, none, target: Us, cities: [10]);
        Expect(SchemeEffects.RallyDelta(rally.Effects.Active, Us, Month + 1, 250) == 25 &&
               SchemeEffects.RallyDelta(rally.Effects.Active, Us, Month + 2, 250) == 0 &&
               SchemeEffects.RallyDelta(rally.Effects.Active, Them, Month, 250) == 0 &&
               SchemeEffects.RallyDelta(throng.Effects.Active, Us, Month, 250) == 0,
            "고무가 건 세력의 공격·방어를 두 달 동안만 10% 올리지 않았습니다.");
        Expect(Delta(throng.Effects, IncomeKind.Gold, 10, 1000) == 0 && Delta(rally.Effects, IncomeKind.Troops, 10, 400) == 0,
            "용중이나 고무가 수입을 건드렸습니다.");
        Expect(Check(SchemeEffects.Rally, ready, ops, none) is not null && Check(SchemeEffects.Throng, ready, ops, none, target: Us) is null,
            "용중·고무를 자기 세력에만 쓸 수 있지 않습니다.");
        checks += 4;

        // 독천·연환·무책: 걸린 세력에만, 기간 동안만 걸린다. 연환은 이동 예산의 절반을 빼고 무책은 전법 횟수를 1 줄인다
        var poison = Use(SchemeEffects.Poison, ready, ops, none);
        Expect(SchemeEffects.IsUnder(poison.Effects.Active, SchemeEffects.Poison, Them, Month + 2) &&
               !SchemeEffects.IsUnder(poison.Effects.Active, SchemeEffects.Poison, Them, Month + 3) &&
               !SchemeEffects.IsUnder(poison.Effects.Active, SchemeEffects.Poison, Us, Month) &&
               SchemeEffects.Find(SchemeEffects.Poison)!.Counter == SchemeEffects.PoisonGuard,
            "독천이 걸린 세력에 석 달 동안만 걸리지 않았습니다.");
        var chain = Use(SchemeEffects.Chain, ready, ops, none);
        Expect(SchemeEffects.ChainDelta(chain.Effects.Active, Them, Month + 1, 60) == -30 &&
               SchemeEffects.ChainDelta(chain.Effects.Active, Them, Month + 2, 60) == 0 &&
               SchemeEffects.ChainDelta(chain.Effects.Active, Us, Month, 60) == 0 &&
               SchemeEffects.ChainDelta(poison.Effects.Active, Them, Month, 60) == 0,
            "연환이 걸린 세력의 이동 예산을 두 달 동안만 절반으로 줄이지 않았습니다.");
        var artless = Use(SchemeEffects.Artless, ready, ops, none);
        Expect(SchemeEffects.ArtlessUses(artless.Effects.Active, Them, Month, 1) == 0 &&
               SchemeEffects.ArtlessUses(artless.Effects.Active, Them, Month + 1, 3) == 2 &&
               SchemeEffects.ArtlessUses(artless.Effects.Active, Them, Month, 0) == 0 &&
               SchemeEffects.ArtlessUses(artless.Effects.Active, Them, Month + 2, 3) is null &&
               SchemeEffects.ArtlessUses(artless.Effects.Active, Us, Month, 3) is null,
            "무책이 걸린 세력의 전법 횟수를 두 달 동안만 1 줄이지 않았습니다.");
        Expect(SchemeEffects.EnemyBeforeBattle.All(SchemeEffects.BeforeBattle) && !SchemeEffects.BeforeBattle(SchemeEffects.Poison) &&
               SchemeEffects.EnemyBeforeBattle.All(id => SchemeEffects.Find(id) is { Target: TimedTarget.EnemyForce, Counter: null }),
            "연환·무책이 전투 직전에 적 세력에 거는, 방책 없는 비책이 아닙니다.");
        Expect(Delta(chain.Effects, IncomeKind.Gold, 20, 1000) == 0 && Delta(poison.Effects, IncomeKind.Troops, 20, 400) == 0,
            "독천이나 연환이 수입을 건드렸습니다.");
        checks += 5;

        // AI: 봉인은 세력마다 넉 달에 한 번만 쓴다(자기를 해치는 세력에 쓰는 것은 SchemeAiChecks)
        Expect(Enumerable.Range(Month, 12).Count(month => SchemeAi.MaySeal(Them, month)) == 3,
            "AI 가 봉인을 쓸 수 있는 달이 넉 달에 한 번이 아닙니다.");
        checks += 1;

        // 저장 왕복
        var loaded = JsonSerializer.Deserialize<SchemeEffectsState>(JsonSerializer.Serialize(plundered.Effects))!;
        Expect(loaded.Active.Single() is { Scheme: SchemeEffects.Plunder, Until: Month + 2 } && loaded.Active[0].Cities.Length == 2,
            "저장 뒤 불러온 효과가 다릅니다.");
        checks += 1;

        return checks;
    }
}
