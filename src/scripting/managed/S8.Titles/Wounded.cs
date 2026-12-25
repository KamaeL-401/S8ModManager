namespace S8.Titles;

// 부상병(삼국지 12·13 의 傷兵). 원작에는 없다: 전투에서 잃은 병사는 모두 사라진다.
// 여기서는 잃은 병사의 일부가 부상병이 되어 부대가 돌아간 도시에 남고, 달마다 조금씩 나아 그 도시의
// 병역인구에 든다(13 과 같다: 병력으로 바로 돌아오지 않고 다시 징병되어야 한다). 치유지책만 병력으로 바로 돌린다.
// 부상병 수는 플레이어에게 보여 주지 않는다.
// 13 처럼 전멸한 부대의 부상병은 남지 않고, 도시의 주인이 바뀌면 그 도시의 부상병도 사라진다. 수치는 시험값.
// 게임을 직접 읽지 않고 새 상태를 돌려준다.

// Force 는 부상병이 쌓일 때 그 도시를 가진 세력. 주인이 바뀐 도시를 가려내는 데 쓴다.
public sealed record WoundedCity(byte Force, int Count);

// Pending 은 아직 정산 중인 전투의 부상병(도시별). 누구 것인지는 도시의 주인이 정해진 뒤에 가린다(Settle).
public sealed record WoundedState(IReadOnlyDictionary<string, WoundedCity> Cities,
    IReadOnlyDictionary<string, int> Pending)
{
    public static WoundedState Empty { get; } =
        new(new Dictionary<string, WoundedCity>(), new Dictionary<string, int>());
}

public static class Wounded
{
    public const int WoundedPercent = 30;
    public const int RecoverPercent = 30;
    // 남은 부상병이 이보다 적으면 그달에 모두 돌아온다.
    public const int RecoverAtOnce = 100;

    // 한 부대가 전투에서 돌아올 때 생기는 부상병.
    public static int From(int deployed, int survivors) =>
        survivors <= 0 || deployed <= survivors ? 0 : (deployed - survivors) * WoundedPercent / 100;

    public static int Of(WoundedState state, ushort city, byte force) =>
        state.Cities.TryGetValue(city.ToString(), out var held) && held.Force == force ? held.Count : 0;

    // 부대 하나가 이 도시로 돌아왔다. 그 전투로 도시의 주인이 바뀌었는지는 아직 모른다.
    public static WoundedState Add(WoundedState state, ushort city, int count) => count <= 0
        ? state
        : state with
        {
            Pending = new Dictionary<string, int>(state.Pending)
            {
                [city.ToString()] = state.Pending.GetValueOrDefault(city.ToString()) + count,
            },
        };

    // 전투가 끝났다: 기다리던 부상병은 지금 그 도시를 가진 세력의 것이 된다. 앞 주인이 남긴 부상병은 사라진다.
    public static WoundedState Settle(WoundedState state, Func<ushort, byte?> forceOf)
    {
        if (state.Pending.Count == 0)
            return state;

        var cities = new Dictionary<string, WoundedCity>(state.Cities);
        foreach (var (key, count) in state.Pending)
            if (forceOf(ushort.Parse(key)) is { } force)
                cities[key] =
                new(force, (cities.TryGetValue(key, out var held) && held.Force == force ? held.Count : 0) + count);
        return new(cities, new Dictionary<string, int>());
    }

    // 달이 바뀔 때: 주인이 바뀐 도시의 부상병은 버리고, 나머지는 일부가 나아 병역인구에 든다.
    // Recovered 는 도시마다 병역인구에 더할 수. poisoned(독천에 걸린 세력)의 도시는 나았을 몫이 죽어 돌아오지 않는다.
    public static (WoundedState State, IReadOnlyDictionary<ushort, int> Recovered) Recover(WoundedState state,
        Func<ushort, byte?> forceOf, Func<byte, bool>? poisoned = null)
    {
        var (next, recovered) = Return(state, forceOf, held =>
            held.Count <= RecoverAtOnce ? held.Count : Math.Max(RecoverAtOnce, held.Count * RecoverPercent / 100));
        return poisoned is null
            ? (next, recovered)
            : (next, recovered.Where(pair => forceOf(pair.Key) is not { } force || !poisoned(force))
                .ToDictionary(pair => pair.Key, pair => pair.Value));
    }

    // 치유: 그 세력 도시의 부상병이 모두 바로 병력으로 돌아온다. Recovered 는 도시마다 병력에 더할 수.
    public static (WoundedState State, IReadOnlyDictionary<ushort, int> Recovered) Heal(WoundedState state, byte force,
        Func<ushort, byte?> forceOf) => Return(state, forceOf, held => held.Force == force ? held.Count : 0);

    // 치유를 AI 가 쓸 만한 부상병 수(독천은 대상 세력의 부상병이 이만큼일 때). 초안: 3,000 이면 시험 판 열두 달 동안
    // 한 번도 닿지 않았다(달마다 30%씩 나아, AI 차례가 올 때는 1,200~2,200명이었다).
    public const int AiHealMinimum = 2000;

    public static int Total(WoundedState state, byte force) =>
        state.Cities.Values.Where(held => held.Force == force).Sum(held => held.Count);

    private static (WoundedState, IReadOnlyDictionary<ushort, int>) Return(WoundedState state,
        Func<ushort, byte?> forceOf, Func<WoundedCity, int> share)
    {
        state = Settle(state, forceOf);
        var cities = new Dictionary<string, WoundedCity>();
        var recovered = new Dictionary<ushort, int>();

        foreach (var (key, held) in state.Cities)
        {
            ushort city = ushort.Parse(key);
            if (forceOf(city) != held.Force)
                continue;

            int back = Math.Clamp(share(held), 0, held.Count);
            if (back > 0)
                recovered[city] = back;
            if (held.Count > back)
                cities[key] = held with { Count = held.Count - back };
        }

        return (state with { Cities = cities }, recovered);
    }
}
