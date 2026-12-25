using System.Text;
using S8.Scripting;

namespace S8.Titles;

// 위명 효과가 키우는 전법 묶음. title-tactic-effects.csv 한 줄이다.
// 전법 번호는 1..35 이고, 무장정보 전법 표의 줄(보병·기병·궁병·함선·군략·보조·둔갑) 순서로 다섯 개씩이다.
// 티어는 줄 안에서 왼쪽부터 1..5 다. 병종 줄을 묶어 두어 어느 병종을 쓰든 같은 위명이 쓸모 있게 한다.
internal sealed record TacticBoost(int FirstRow, int LastRow, int FirstTier, int LastTier, int Percent)
{
    private static readonly string[] Header = ["효과", "전법줄", "티어", "비율"];

    private static readonly Dictionary<string, (int First, int Last)> Rows = new(StringComparer.Ordinal)
    {
        ["병종"] = (1, 4), ["보병"] = (1, 1), ["기병"] = (2, 2), ["궁병"] = (3, 3), ["함선"] = (4, 4),
        ["군략"] = (5, 5), ["보조"] = (6, 6), ["둔갑"] = (7, 7)
    };

    internal bool Covers(int tactic)
    {
        int row = (tactic - 1) / 5 + 1, tier = (tactic - 1) % 5 + 1;
        return row >= FirstRow && row <= LastRow && tier >= FirstTier && tier <= LastTier;
    }

    internal static Dictionary<string, TacticBoost> Load(string path)
    {
        var lines = File.ReadAllLines(path, Encoding.UTF8).Select((text, index) => (Text: text.Trim(), Line: index + 1))
            .Where(line => line.Text.Length > 0).ToArray();
        if (lines.Length == 0 || !lines[0].Text.Split(',').Select(cell => cell.Trim()).SequenceEqual(Header))
            throw new InvalidDataException($"{path}: 첫 줄은 {string.Join(',', Header)} 이어야 합니다.");

        var table = new Dictionary<string, TacticBoost>(StringComparer.Ordinal);
        foreach (var (text, line) in lines.Skip(1))
        {
            var cells = text.Split(',').Select(cell => cell.Trim()).ToArray();
            var tiers = cells.Length == Header.Length ? cells[2].Split('-') : [];
            if (cells.Length != Header.Length || cells[0].Length == 0 || table.ContainsKey(cells[0]) ||
                !Rows.TryGetValue(cells[1], out var rows) || tiers.Length is < 1 or > 2 ||
                !int.TryParse(tiers[0], out int first) || !int.TryParse(tiers[^1], out int last) ||
                first < 1 || last > 5 || first > last ||
                !int.TryParse(cells[3], out int percent) || percent is < 0 or > 1000)
                throw new InvalidDataException(
                    $"{path} {line}줄: 효과 이름(겹치지 않게), 전법줄({string.Join('·', Rows.Keys)}), 티어(1~5 또는 1-3), 비율(0~1000)을 적어야 합니다.");

            table.Add(cells[0], new TacticBoost(rows.First, rows.Last, first, last, percent));
        }

        return table;
    }
}

public sealed partial class TitleMod
{
    private const int AttackTacticCount = 25;

    private Dictionary<string, TacticBoost> tacticEffects = [];
    // 장수마다 위명 효과가 키우는 전법 묶음. 위명이 바뀔 때마다 다시 만든다.
    private Dictionary<ushort, TacticBoost[]> officerTacticBoosts = [];

    private void RefreshTacticBoosts(Dictionary<ushort, OfficerTitle> titles) =>
        officerTacticBoosts = titles
            .Select(entry =>
                (Officer: entry.Key,
                    Boosts: entry.Value.Title is { } title && referenceEffects.TryGetValue(title, out var effects)
                ? effects.Select(effect => tacticEffects.GetValueOrDefault(effect.TrimEnd('*')))
                .OfType<TacticBoost>().ToArray()
                : []))
            .Where(entry => entry.Boosts.Length > 0)
            .ToDictionary(entry => entry.Officer, entry => entry.Boosts);

    // 공격 전법(1..25)은 공격 판정을, 치료·전의 전법은 효과 세기(TacticPower)를 키운다.
    private void ApplyTitleTacticBoost(BattleStatRequest request)
    {
        bool attack = request.Kind == BattleStatKind.Attack && request.Tactic is >= 1 and <= AttackTacticCount;
        if (!attack && request.Kind != BattleStatKind.TacticPower || request.Tactic == 0 ||
            request.Self.Officers.Count == 0 ||
            !officerTacticBoosts.TryGetValue(request.Self.Officers[0], out var boosts))
            return;

        int percent =
            boosts.Where(boost => boost.Covers(request.Tactic)).Select(boost => boost.Percent).DefaultIfEmpty().Max();
        if (percent > 0)
            request.Delta += request.Amount * percent / 100;
    }

    private string? TacticEffectDescription(string name)
    {
        if (!tacticEffects.TryGetValue(name, out var boost))
            return null;

        string rows = (boost.FirstRow, boost.LastRow) switch
        {
            (1, 4) => "모든 병종", (5, 5) => "군략", (6, 6) => "보조", (7, 7) => "둔갑",
            var (first, _) => new[] { "보병", "기병", "궁병", "함선" }[first - 1]
        };

        string tiers =
            boost.FirstTier == boost.LastTier ? $"{boost.FirstTier}단계" : $"{boost.FirstTier}~{boost.LastTier}단계";
        return $"익힌 {rows} 전법 중 {tiers}의 효과가 {boost.Percent}% 커집니다.";
    }
}
