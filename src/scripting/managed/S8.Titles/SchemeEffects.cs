using S8.Scripting;

namespace S8.Titles;

// 난세의 암류 3단계: 기간이 있는 비책(봉인·수탈·오합·구재·점량)과 그 방책(기획서 v0.3, 12PK 비책표).
// 전투용 비책은 싣지 않는다. SchemeOperations 처럼 게임을 직접 읽지 않고 새 상태를 돌려준다.
// 수입을 바꾸는 넷은 게임의 도시 수입 계산에 더하는 값만 정한다(금·병력은 분기, 군량은 해마다 정산).
// 그래서 12PK 의 2~3개월 대신 정산이 한 번은 끼도록 모두 3개월로 둔다. 수치는 시험값.

// null denotes force-wide effects. An empty list denotes no mappable location.
internal sealed record ForceSchemeRow(string Kind, string Scheme, string Caster, string Effect, string Remaining,
    string Art, ushort[]? Cities);

public enum TimedTarget { Self, EnemyForce, EnemyRegion }

// Title 은 발동 연출 제목 그림의 이름(scheme-title-<Title>-<겹>.g1t), Counter 는 막는 방책(없으면 null).
public sealed record TimedScheme(string Id, string Name, string Title, string Summary, TimedTarget Target,
    int Months, string? Counter);

// 걸려 있는 효과. Force 가 건 세력, Target 이 당한 세력(자기 세력용이면 Force 와 같다).
// Cities 는 효과가 미치는 도시, LaunchCity 는 수탈한 수입을 받는 도시. Until 은 효과가 남아 있는 마지막 달.
public sealed record ActiveEffect(string Scheme, byte Force, byte Target, ushort LaunchCity,
    ushort[] Cities, int Until);

public sealed record SchemeEffectsState(IReadOnlyList<ActiveEffect> Active)
{
    public static SchemeEffectsState Empty { get; } = new([]);
}

public sealed record TimedResult(SchemeState Schemes, SchemeOpsState Ops, SchemeEffectsState Effects,
    CounterOutcome? Counter);

public static class SchemeEffects
{
    public const string Seal = "seal", Plunder = "plunder", Rabble = "rabble", Wealth = "wealth", Granary = "granary";
    public const string SealGuard = "seal-guard", PlunderGuard = "plunder-guard", RabbleGuard = "rabble-guard";
    // 절도: 걸린 도시가 공격받을 때 이웃 도시의 원군이 오지 못한다. 수입과는 상관이 없고 전투 직전에만 뜻이 있다.
    public const string Cutoff = "cutoff", CutoffGuard = "cutoff-guard";
    // 용중: 자기 세력 장수들의 지휘 병력(부대 최대 병사 수)이 늘어난다. 12PK 는 상한 30,000 이다.
    // 고무: 자기 세력 부대의 공격과 방어가 오른다. 12PK 는 전투 중 「일정 시간」이지만 이 게임에는 그런 시간이
    // 없어 걸려 있는 달의 전투 내내로 둔다. 둘 다 막는 방책이 없다(12PK 의 방책 여덟 가지에 없다).
    public const string Throng = "throng", Rally = "rally";
    // 치유: 자기 세력 도시에 남아 있는 부상병(Wounded)이 모두 바로 병력으로 돌아온다. 기간은 없다.
    public const string Heal = "heal";
    // 독천: 걸린 세력의 부상병이 낫지 못한다. 달마다 나아 병역인구에 들었을 몫이 그대로 죽는다.
    public const string Poison = "poison", PoisonGuard = "poison-guard";
    // 연환: 걸린 세력 부대의 이동력이 줄어든다. 무책: 걸린 세력 부대가 전법마다 쓸 수 있는 횟수가 1씩 줄어든다
    // (이 게임은 전법마다 한 번이 기본이라, 횟수를 늘려 주는 특기가 없으면 전법을 쓰지 못한다).
    // 둘 다 화면에서 치르는 전투에만 듣고(지도에서 셈하는 전투에는 이동도 전법도 없다) 막는 방책이 없다.
    public const string Chain = "chain", Artless = "artless";

    // 수치는 rules.json(PungunRules)에서 읽는다.
    public static int PlunderPercent => PungunRules.Current.Schemes.PlunderPercent;
    public static int RabblePercent => PungunRules.Current.Schemes.RabblePercent;
    public static int WealthPercent => PungunRules.Current.Schemes.WealthPercent;
    public static int GranaryPercent => PungunRules.Current.Schemes.GranaryPercent;
    public static int ThrongPercent => PungunRules.Current.Schemes.ThrongPercent;
    public static int RallyPercent => PungunRules.Current.Schemes.RallyPercent;
    // 70 이면 이동 예산 60 이 18 로 줄어 위임한 부대가 30일 동안 한 칸도 못 움직였다. 초안은 절반.
    public static int ChainPercent => PungunRules.Current.Schemes.ChainPercent;

    public static IReadOnlyList<TimedScheme> All { get; } =
    [
        new(Seal, "봉인지책", "seal", "적 세력의 비책을 봉하고\n걸려 있던 효과를 푼다", TimedTarget.EnemyForce,
            2, SealGuard),
        new(Plunder, "수탈지책", "plunder", "이웃한 적 도시의 수입을\n빼앗아 온다", TimedTarget.EnemyRegion, 3,
            PlunderGuard),
        new(Rabble, "오합지책", "rabble", "이웃한 적 도시의\n징병을 어지럽힌다", TimedTarget.EnemyRegion, 3,
            RabbleGuard),
        new(Wealth, "구재지책", "wealth", "세력의 모든 도시가\n수입을 더 거둔다", TimedTarget.Self, 3, null),
        new(Granary, "점량지책", "granary", "봉록을 주지 않고\n군량을 더 거둔다", TimedTarget.Self, 3, null),
        new(Cutoff, "절도지책", "cutoff", "적 세력의 원군을\n장수당 3천으로 묶는다", TimedTarget.EnemyForce, 3,
            CutoffGuard),
        new(Throng, "용중지책", "throng", "세력 장수들의\n지휘 병력을 늘린다", TimedTarget.Self, 3, null),
        new(Rally, "고무지책", "rally", "세력 모든 부대의\n공격과 방어를 올린다", TimedTarget.Self, 2, null),
        new(Heal, "치유지책", "heal", "세력의 부상병이\n바로 병력으로 돌아온다", TimedTarget.Self, 0, null),
        new(Poison, "독천지책", "poison", "적 세력의 부상병이\n낫지 못하고 죽는다", TimedTarget.EnemyForce, 3,
            PoisonGuard),
        new(Chain, "연환지책", "chain", "적 세력 모든 부대의\n발을 묶는다", TimedTarget.EnemyForce, 2, null),
        new(Artless, "무책지책", "artless", "적 세력 모든 부대의\n전법 횟수를 줄인다", TimedTarget.EnemyForce, 2, null),
    ];

    // 전투에 걸리는 비책. AI 는 달마다 쓰는 차례가 아니라 전투 직전(출진할 때, 공격받을 때)에 쓴다.
    public static bool BeforeBattle(string id) => id is Cutoff or Throng or Rally or Chain or Artless;

    // 전투 직전에 AI 가 상대 세력에 거는 비책. 화면에서 치르는 전투(상대가 플레이어 세력)에만 쓴다.
    public static IReadOnlyList<string> EnemyBeforeBattle { get; } = [Chain, Artless];

    // 전투 직전에 AI 가 자기 세력에 거는 비책의 순서. 공격하는 쪽은 군이 이미 짜여 있어 고무가 먼저고,
    // 지키는 쪽은 이제부터 군을 짜므로 용중이 먼저다.
    public static IReadOnlyList<string> OwnBeforeBattle(bool attacking) =>
        attacking ? [Rally, Throng] : [Throng, Rally];

    // 절도에 걸린 세력의 원군(12PK 와 같다): 한 부대가 데려오는 병사와 한 전투에 나서는 부대 수의 한도.
    public const int CutoffReliefSoldiers = 3000, CutoffReliefUnits = 4;

    // 이 세력이 이번 달에 절도에 걸려 있는가. 누가 걸었든 그 세력의 원군은 묶여 있다. 도시가 아니라 세력으로
    // 가리므로 건 뒤에 얻은 도시도 걸리고 빼앗긴 도시는 풀린다.
    public static bool IsCutOff(IReadOnlyList<ActiveEffect> active, byte force, int month) =>
        IsUnder(active, Cutoff, force, month);

    // 이 세력이 이번 달에 그 비책에 걸려 있는가(누가 걸었든).
    public static bool IsUnder(IReadOnlyList<ActiveEffect> active, string scheme, byte force, int month) =>
        active.Any(effect => effect.Scheme == scheme && effect.Until >= month && effect.Target == force);

    // 연환에 걸린 세력의 부대가 받는 보정: 게임이 정한 이동 예산(amount, 전투에서는 60)에 더할 값.
    public static long ChainDelta(IReadOnlyList<ActiveEffect> active, byte force, int month, long amount) =>
        IsUnder(active, Chain, force, month) ? -(amount * ChainPercent / 100) : 0;

    // 무책에 걸린 세력의 부대가 전투를 시작할 때 전법 하나를 쓸 수 있는 횟수(1 줄인다). 걸려 있지 않으면 null.
    public static int? ArtlessUses(IReadOnlyList<ActiveEffect> active, byte force, int month, int uses) =>
        IsUnder(active, Artless, force, month) ? Math.Max(uses - 1, 0) : null;

    // 이 세력이 이번 달에 자기 세력용 비책(용중·고무)을 걸어 두었는가.
    public static bool HasOwn(IReadOnlyList<ActiveEffect> active, string scheme, byte force, int month) =>
        active.Any(effect => effect.Scheme == scheme && effect.Force == force && effect.Until >= month);

    // 고무가 걸린 세력의 부대가 받는 보정: 게임이 계산한 공격·방어(amount)에 더할 값.
    public static long RallyDelta(IReadOnlyList<ActiveEffect> active, byte force, int month, long amount) =>
        HasOwn(active, Rally, force, month) ? amount * RallyPercent / 100 : 0;

    public static TimedScheme? Find(string id) => All.FirstOrDefault(scheme => scheme.Id == id);

    public static string SealKey(byte force) => $"sealed:{force}";

    // 봉인당한 세력은 Until 달까지 비책을 쓰지 못한다. SchemeOpsState.LastUse 에 "sealed:세력" 으로 남긴다.
    public static bool IsSealed(SchemeOpsState ops, byte force, int month) =>
        ops.LastUse.TryGetValue(SealKey(force), out int until) && until >= month;

    public static bool ReportVisible(int level, byte? player, byte source, byte target, byte? opponent = null,
        bool benefitsSource = false, bool fromMenu = false) =>
        fromMenu || level switch
        {
            0 => true,
            1 => player.HasValue && (source == player || target == player || opponent == player),
            2 => target == player || (benefitsSource && source == player),
            _ => false,
        };

    internal static IEnumerable<ForceSchemeRow> ForceReports(byte force, int month, SchemeEffectsState effects,
        SchemeOpsState ops, Func<byte, string> forceName)
    {
        foreach (var effect in effects.Active.OrderBy(effect => effect.Force != force).ThenBy(effect => effect.Scheme)
                     .ThenBy(effect => effect.Force))
        {
            if (effect.Until < month || Find(effect.Scheme) is not { Months: > 0 } scheme)
                continue;

            bool plunderIncome = effect.Scheme == Plunder && effect.Force == force;
            if (effect.Target != force && !plunderIncome)
                continue;

            string side = effect.Force == force ? "강화" : "약화";
            string detail = effect.Scheme switch
            {
                Plunder when plunderIncome => $"{forceName(effect.Target)} 수입의 {PlunderPercent}% 획득",
                Plunder => $"금·군량·병력 수입 −{PlunderPercent}%",
                Rabble => $"징병 수입 −{RabblePercent}%",
                Wealth => $"금·군량·병력 수입 +{WealthPercent}%",
                Granary => $"봉록 면제 · 군량 수입 +{GranaryPercent}%",
                Throng => $"지휘 병력 +{ThrongPercent}%",
                Rally => $"부대 공격·방어 +{RallyPercent}%",
                Cutoff => $"원군 장수당 {CutoffReliefSoldiers:N0}명 · 최대 {CutoffReliefUnits}부대",
                Poison => "부상병 회복 시 사망",
                Chain => $"이동력 −{ChainPercent}%",
                Artless => "전법별 사용 횟수 −1",
                _ => scheme.Summary.Replace('\n', ' '),
            };

            yield return new(side, scheme.Name, forceName(effect.Force), detail, $"{effect.Until - month + 1}개월",
                scheme.Title, effect.Scheme is Plunder or Rabble or Wealth or Granary ? effect.Cities : null);
        }

        if (ops.LastUse.TryGetValue(SealKey(force), out int until) && until >= month)
        {
            string source = ops.LastUse.TryGetValue($"seal-source:{force}", out int id) && id is >= 0 and <= 255
                ? forceName((byte)id) : "기록 없음";
            yield return new("약화", "봉인지책", source, "비책 사용 봉인", $"{until - month + 1}개월", Seal, null);
        }
    }

    public static bool CanCounter(SchemeState schemes, byte force, string? counter) =>
        counter is not null && SchemeWorkshop.Knows(schemes, force, counter) &&
        SchemeWorkshop.StockOf(schemes, force, counter) > 0;

    // cities: 자기 세력용이면 자기 도시들, 적 세력용이면 대상 세력의 도시들, 도시권용이면 발동 도시에 이어진 대상 세력 도시들.
    public static string? Check(SchemeState schemes, SchemeOpsState ops, SchemeEffectsState effects, TimedScheme scheme,
        byte force, bool hasAuthority, int strategyPoints, byte targetForce, IReadOnlyList<ushort> cities, int month)
    {
        if (!hasAuthority)
            return "군주나 태수가 아니면 특권이 있어야 합니다.";
        if ((scheme.Target == TimedTarget.Self) != (targetForce == force))
            return scheme.Target == TimedTarget.Self ? "자기 세력에만 쓸 수 있습니다."
            : "자기 세력에는 쓸 수 없습니다.";
        if (IsSealed(ops, force, month))
            return "봉인당해 비책을 쓸 수 없습니다.";
        if (!SchemeWorkshop.Knows(schemes, force, scheme.Id))
            return $"먼저 {scheme.Name} 연구를 마쳐야 합니다.";
        if (SchemeWorkshop.StockOf(schemes, force, scheme.Id) < 1)
            return $"준비된 {scheme.Name}이 없습니다.";
        if (strategyPoints < SchemeOperations.UseStrategyPoints)
            return "전략 포인트가 부족합니다.";
        if (ops.LastUse.TryGetValue(force.ToString(), out int used) && used == month)
            return "이번 달에는 이미 비책을 썼습니다.";
        if (ops.LastUse.TryGetValue($"{force}:{scheme.Id}", out int last) &&
            month - last < SchemeOperations.ReuseMonths)
            return $"{scheme.Name}은 {SchemeOperations.ReuseMonths}개월마다 한 번 쓸 수 있습니다.";
        if (cities.Count < 1)
            return scheme.Target == TimedTarget.EnemyRegion ? "이 도시와 이어진 적 도시가 없습니다."
            : "대상 도시가 없습니다.";
        if (effects.Active.Any(effect => effect.Scheme == scheme.Id && effect.Force == force &&
                                         effect.Target == targetForce && effect.Until >= month))
            return "이미 같은 비책의 효과가 걸려 있습니다.";

        return null;
    }

    // Check 가 null 일 때만 부른다. 재고 1은 결과와 관계없이 치른다. counter 가 true 이고 대상 세력에
    // 방책 재고가 있으면 그 1을 쓰고 확률로 막는다. 막히면 아무 효과도 남지 않는다.
    public static TimedResult Resolve(SchemeState schemes, SchemeOpsState ops, SchemeEffectsState effects,
        TimedScheme scheme, byte force, int executorIntelligence, byte targetForce, ushort launchCity,
        IReadOnlyList<ushort> cities, int month, int seed, bool counter, int counterIntelligence)
    {
        var random = new Random(seed);
        var stock = schemes.Stock.ToDictionary(pair => pair.Key, pair => pair.Value);
        stock[$"{force}:{scheme.Id}"] -= 1;

        CounterOutcome? outcome = null;
        if (counter && CanCounter(schemes, targetForce, scheme.Counter))
        {
            stock[$"{targetForce}:{scheme.Counter}"] -= 1;
            int chance = SchemeOperations.CounterChance(counterIntelligence, executorIntelligence);
            outcome = new CounterOutcome(chance, random.Next(100) < chance);
        }

        var lastUse = ops.LastUse.ToDictionary(pair => pair.Key, pair => pair.Value);
        lastUse[force.ToString()] = month;
        lastUse[$"{force}:{scheme.Id}"] = month;
        var active = effects.Active;

        if (outcome is not { Countered: true })
        {
            int until = month + scheme.Months - 1;
            if (scheme.Id == Seal)
            {
                lastUse[SealKey(targetForce)] = until;
                lastUse[$"seal-source:{targetForce}"] = force;
                active = [.. active.Where(effect => effect.Force != targetForce)];
            }
            else
                active = [.. active, new ActiveEffect(scheme.Id, force, targetForce, launchCity, [.. cities], until)];
        }

        return new(schemes with { Stock = stock }, new SchemeOpsState(lastUse),
            new SchemeEffectsState(active), outcome);
    }

    // 기간이 끝난 효과와, 주인이 바뀐 도시를 뺀다. 도시가 하나도 안 남은 효과도 뺀다.
    // owner 는 도시의 지금 세력(없으면 null). 수탈은 받는 도시를 잃으면 끝난다.
    public static SchemeEffectsState Prune(SchemeEffectsState effects, int month, Func<ushort, byte?> owner)
    {
        var active = effects.Active.Where(effect => effect.Until >= month)
            .Where(effect => effect.Scheme != Plunder || owner(effect.LaunchCity) == effect.Force)
            .Select(effect => effect with { Cities = [.. effect.Cities.Where(city => owner(city) == effect.Target)] })
            .Where(effect => effect.Cities.Length > 0).ToList();
        return active.Count == effects.Active.Count &&
               active.Zip(effects.Active).All(pair => pair.First.Cities.Length == pair.Second.Cities.Length)
            ? effects
            : new SchemeEffectsState(active);
    }

    // 수입은 분기의 첫 달(1·4·7·10월)에 지난 석 달 몫을 정산한다. 그 정산이 덮는 마지막 달:
    // 정산 중이면 막 끝난 달, 예상치면 다음 정산 바로 앞 달. month 는 SchemeOperations.MonthIndex.
    public static int SettledMonth(int month, bool settling) => settling ? month - 1 : month + 2 - month % 3;

    // 그 정산에 걸리는 효과: 정산이 덮는 마지막 달까지 남아 있는 것.
    public static ActiveEffect[] ForSettlement(IReadOnlyList<ActiveEffect> effects, int month, bool settling) =>
        [.. effects.Where(effect => effect.Until >= SettledMonth(month, settling))];

    // 게임이 계산한 도시 수입(amount)에 더할 값. lastAmount 는 그 도시의 그 종류 수입으로 마지막에 본 값
    // (본 적 없으면 0): 수탈한 몫은 빼앗긴 도시의 계산에서 본 값을 받아 온다.
    // 봉록은 장수 한 명마다 따로 와서 합을 알 수 없다. 그래서 점량은 봉록을 없애고, 12PK 의
    // "그 금으로 군량" 대신 군량 수입을 정해진 비율만큼 늘린다.
    public static long IncomeDelta(IReadOnlyList<ActiveEffect> active, IncomeKind kind, ushort city, long amount,
        Func<ushort, IncomeKind, long> lastAmount)
    {
        long delta = 0;
        foreach (var effect in active)
        {
            bool inside = Array.IndexOf(effect.Cities, city) >= 0;
            switch (effect.Scheme)
            {
                case Plunder when kind is IncomeKind.Gold or IncomeKind.Grain or IncomeKind.Troops:
                    if (inside)
                        delta -= amount * PlunderPercent / 100;
                    if (city == effect.LaunchCity)
                        delta += effect.Cities.Sum(victim => lastAmount(victim, kind) * PlunderPercent / 100);
                    break;

                case Rabble when kind == IncomeKind.Troops && inside:
                    delta -= amount * RabblePercent / 100;
                    break;
                case Wealth when inside && kind is IncomeKind.Gold or IncomeKind.Grain or IncomeKind.Troops:
                    delta += amount * WealthPercent / 100;
                    break;
                case Granary when inside && kind == IncomeKind.Salary:
                    delta -= amount;
                    break;
                case Granary when inside && kind == IncomeKind.Grain:
                    delta += amount * GranaryPercent / 100;
                    break;
            }
        }

        return delta;
    }
}
