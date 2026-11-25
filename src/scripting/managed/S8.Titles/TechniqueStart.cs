namespace S8.Titles;

// 시나리오를 새로 시작할 때 세력마다 이미 개방된 기법. technique-start.json 에서 읽는다.
// 시나리오 번호는 게임의 번호 그대로다(연*1000 + 월, 가상 시나리오는 가운데 자리가 1 이상: 184101).
// 세력은 군주 장수 번호로 찾는다. Lord 는 표를 손으로 고칠 때 알아보기 위한 이름이고 동작에는 쓰이지 않는다.

public sealed record TechniqueStartForce(string? Lord, string[] Opened, int Books = 0, int Points = 0);

public sealed record TechniqueStartScenario(string? Name, Dictionary<ushort, TechniqueStartForce> Forces);

public sealed class TechniqueStartTable
{
    public Dictionary<int, TechniqueStartScenario> Scenarios { get; init; } = [];

    public static TechniqueStartTable Empty { get; } = new();

    public static TechniqueStartTable Parse(string json, string source, IReadOnlyDictionary<string, string[]> requires)
    {
        var table = TechniqueBalance.Read<TechniqueStartTable>(json, source);
        foreach (var (number, scenario) in table.Scenarios)
        {
            if (number % 100 is < 1 or > 12 || scenario?.Forces is null)
                throw new InvalidDataException($"{source}: 시나리오 {number} 의 번호나 세력 목록을 확인하세요.");
            foreach (var (lord, force) in scenario.Forces)
            {
                if (force?.Opened is null || force.Books < 0 || force.Points is < 0 or >= SchemeResearch.BookPoints)
                    throw new InvalidDataException($"{source}: 시나리오 {number} 군주 {lord} 의 값을 확인하세요.");
                var opened = new HashSet<string>();
                foreach (string key in force.Opened)
                {
                    if (!requires.TryGetValue(key, out var needed))
                        throw new InvalidDataException($"{source}: 시나리오 {number} 군주 {lord} 의 기법 {key} 이 없습니다.");
                    if (needed.Any(required => !opened.Contains(required)))
                        throw new InvalidDataException($"{source}: 시나리오 {number} 군주 {lord} 의 기법 {key} 이 " +
                            "선행 기법보다 앞에 있습니다(선행 순서대로 적으세요).");
                    opened.Add(key);
                }
            }
        }
        return table;
    }

    // 지금 날짜에 시작하는 시나리오 가운데 군주가 가장 많이 겹치는 것. 없으면 null.
    public int? Match(int year, int month, IReadOnlyCollection<ushort> rulers) =>
        Scenarios.Where(entry => entry.Key / 1000 == year && entry.Key % 100 == month)
            .Select(entry => (entry.Key, Shared: entry.Value.Forces.Keys.Count(rulers.Contains)))
            .Where(entry => entry.Shared > 0)
            .OrderByDescending(entry => entry.Shared).ThenBy(entry => entry.Key)
            .Select(entry => (int?)entry.Key).FirstOrDefault();

    // 시나리오의 시작 기법을 세력마다 넣는다. forces 는 지금 판의 세력 번호와 그 군주다.
    // 이미 기법 기록이 있는 세력은 건드리지 않는다.
    public ResearchState Apply(ResearchState state, int scenario, IReadOnlyDictionary<byte, ushort> forces)
    {
        if (!Scenarios.TryGetValue(scenario, out var entry))
            return state;
        var techniques = new Dictionary<byte, TechniqueStock>(state.Techniques);
        foreach (var (force, lord) in forces)
            if (!techniques.ContainsKey(force) && entry.Forces.TryGetValue(lord, out var start))
                techniques[force] = new TechniqueStock(start.Points, start.Books, [.. start.Opened]);
        return state with { Techniques = techniques };
    }
}
