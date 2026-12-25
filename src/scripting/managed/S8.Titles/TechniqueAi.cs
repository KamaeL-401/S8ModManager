namespace S8.Titles;

// AI 군주가 기법 개방서로 열 기법을 고른다. 게임을 읽지 않고 나무와 형편을 받아 고르기만 한다.
// 고유 기법이 있는 세력은 고유 기법과 그 선행 길을 먼저 연다. 그 밖에는 형편(전쟁·위협·금·군량·치안)에 맞는 기법이 앞선다.
public static class TechniqueAi
{
    public readonly record struct Node(string Key, IReadOnlyList<string> Requires);

    // 치안 평균이 이보다 낮으면 치안 기법이 급하다고 본다.
    public const int LowOrder = 70;

    // 기법 하나의 쓸 값: 효과마다 형편에 맞춘 값 가운데 가장 큰 것에, 효과가 여럿이면 조금 더한다.
    public static int Score(TechniqueDefinition? technique, ForceOutlook self, int averageOrder)
    {
        if (technique is null || technique.Effects.Length == 0)
            return 0;

        bool lowOrder = averageOrder < LowOrder;
        int Effect(TechniqueEffect effect) => effect.Kind switch
        {
            TechniqueEffectKind.Attack or TechniqueEffectKind.Defense when effect.Side == TechniqueSide.Defending =>
                self.Threatened ? 45 : 15,
            TechniqueEffectKind.Attack or TechniqueEffectKind.Defense when effect.Side == TechniqueSide.Attacking =>
                self.AtWar && !self.Threatened ? 40 : 15,
            TechniqueEffectKind.Attack or TechniqueEffectKind.Defense or TechniqueEffectKind.Move
                or TechniqueEffectKind.SoldierType => self.AtWar ? 35 : 15,
            TechniqueEffectKind.BuildingGuard => self.Threatened ? 40 : 10,
            TechniqueEffectKind.Troops or TechniqueEffectKind.PrivateShare or TechniqueEffectKind.PrivateIncomeShare =>
                self.Threatened ? 40 : self.AtWar ? 30 : 20,
            TechniqueEffectKind.Gold or TechniqueEffectKind.Salary => self.GoldShort ? 45 : 25,
            TechniqueEffectKind.Grain or TechniqueEffectKind.GrainUpkeep => self.GrainShort ? 45 : 20,
            TechniqueEffectKind.PublicOrder or TechniqueEffectKind.OrderRecovery => lowOrder ? 45 : 10,
            _ => 20, // 연구·비책 재고·명분
        };

        return technique.Effects.Max(Effect) + 3 * (technique.Effects.Length - 1);
    }

    // 지금 열 수 있는 노드(열지 않았고 선행을 다 연 것) 가운데 하나. unique 가 아직 열리지 않았으면 그 고유 기법과
    // 그 선행 길에 있는 노드를 먼저 고른다(길 위에서는 고유 기법 자신, 그다음 값이 큰 것). 열 것이 없으면 null.
    public static string? Choose(IReadOnlyList<Node> nodes, IReadOnlySet<string> opened, string? unique,
        Func<string, int> score)
    {
        var order = nodes.Select((node, index) => (node.Key, index)).ToDictionary(pair => pair.Key, pair => pair.index);
        var open = nodes.Where(node => !opened.Contains(node.Key) && node.Requires.All(opened.Contains)).ToList();
        if (open.Count == 0)
            return null;
        if (unique is not null && !opened.Contains(unique) && PathTo(nodes, unique) is { Count: > 0 } path &&
            open.Where(node => path.Contains(node.Key)).ToList() is { Count: > 0 } onPath)
            return onPath.OrderByDescending(node => node.Key == unique).ThenByDescending(node => score(node.Key))
                .ThenBy(node => order[node.Key]).First().Key;

        return open.OrderByDescending(node => score(node.Key)).ThenBy(node => order[node.Key]).First().Key;
    }

    // 노드와, 그 노드에 닿기 위해 열어야 하는 선행들(거슬러 올라가며). 나무에 없으면 비어 있다.
    public static IReadOnlySet<string> PathTo(IReadOnlyList<Node> nodes, string key)
    {
        var byKey = nodes.ToDictionary(node => node.Key);
        var path = new HashSet<string>();
        var pending = new Stack<string>([key]);
        while (pending.TryPop(out var next))
            if (byKey.TryGetValue(next, out var node) && path.Add(next))
                foreach (var required in node.Requires)
                    pending.Push(required);

        return path;
    }
}
