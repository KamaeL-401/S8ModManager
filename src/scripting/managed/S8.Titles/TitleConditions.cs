using System.Text;

namespace S8.Titles;

// 위명별 개방조건 표. 플레이어가 표 계산기로 고치기 쉽도록 CSV 로 둔다.
// 빈 칸이나 0 은 그 조건을 따지지 않는다는 뜻이다.
internal sealed record TitleCondition(int Points, int MartialFame, int CivilFame, int Infamy, int Gold,
    int SkillTotal, byte SkillId, byte SkillLevel, int Jewels, int DuelWins, ushort[] RequiredJewels)
{
    // 필수보주는 보주 정의 번호(jewel_definitions.json 의 id)를 빈칸으로 나눠 적는다.
    private static readonly string[] Header =
        ["위명", "명성점수", "무명", "문명", "악명", "소지금", "특기합계", "특정특기번호", "특정특기레벨", "보주",
            "단기접전승리", "필수보주"];

    // 특기 번호는 1..24, 레벨은 0..3 이다.
    internal const int SkillCount = 24;
    private const int MaxSkillLevel = 3;

    internal static Dictionary<string, TitleCondition> Load(string path)
    {
        var lines = File.ReadAllLines(path, Encoding.UTF8)
            .Select((text, index) => (Text: text.Trim(), Line: index + 1))
            .Where(line => line.Text.Length > 0)
            .ToArray();
        if (lines.Length == 0 || !Split(lines[0].Text).SequenceEqual(Header))
            throw new InvalidDataException($"{path}: 첫 줄은 {string.Join(',', Header)} 이어야 합니다.");

        var names = TitleLineages.All.SelectMany(lineage => lineage.Titles).Select(title => title.Name).ToHashSet();
        var table = new Dictionary<string, TitleCondition>(StringComparer.Ordinal);

        foreach (var (text, line) in lines.Skip(1))
        {
            var cells = Split(text);
            if (cells.Length != Header.Length)
                throw new InvalidDataException($"{path} {line}줄: 칸이 {Header.Length}개여야 합니다.");

            string name = cells[0];
            if (!names.Contains(name) || table.ContainsKey(name))
                throw new InvalidDataException($"{path} {line}줄: '{name}'은 없는 위명이거나 두 번 적혔습니다.");

            int Number(int column)
            {
                string cell = cells[column];
                if (cell.Length == 0)
                    return 0;
                if (!int.TryParse(cell, out int value) || value < 0)
                    throw new InvalidDataException($"{path} {line}줄 '{Header[column]}': 0 이상의 정수여야 합니다.");

                return value;
            }

            int skillId = Number(7), skillLevel = Number(8);
            if (skillId > SkillCount || skillLevel > MaxSkillLevel || (skillId == 0) != (skillLevel == 0))
                throw new InvalidDataException(
                    $"{path} {line}줄: 특정특기번호(1~{SkillCount})와 특정특기레벨(1~{MaxSkillLevel})은 함께 적어야 합니다.");

            var jewels = cells[11].Split(' ', StringSplitOptions.RemoveEmptyEntries).Select(cell =>
                ushort.TryParse(cell, out ushort id) && id > 0 ? id
                    : throw new InvalidDataException(
                        $"{path} {line}줄 '필수보주': 보주 번호는 빈칸으로 나눈 양의 정수여야 합니다."))
                .ToArray();
            table.Add(name, new TitleCondition(Number(1), Number(2), Number(3), Number(4), Number(5), Number(6),
                (byte)skillId, (byte)skillLevel, Number(9), Number(10), jewels));
        }

        var missing = names.Where(name => !table.ContainsKey(name)).ToArray();
        if (missing.Length > 0)
            throw new InvalidDataException($"{path}: 다음 위명의 줄이 없습니다. {string.Join(", ", missing)}");

        return table;

        static string[] Split(string text) => text.Split(',').Select(cell => cell.Trim()).ToArray();
    }
}
