namespace S8.Titles;

public sealed record SoldierDefinition(int Id, int Base, int Cost, int Attack, int Defense,
    string Name, string Description, int Model)
{
    public static void Validate(SoldierDefinition[] rows)
    {
        if (rows.Length is < 6 or > 9)
            throw new InvalidDataException("풍운 병종은 21번부터 6~9개까지 등록할 수 있습니다.");
        var names = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        for (int i = 0; i < rows.Length; i++)
        {
            var row = rows[i];
            if (row == null || row.Id != i + 21)
                throw new InvalidDataException("21번부터 순서대로 병종 번호를 유지하세요.");
            if (row.Base is < 1 or > 12 || row.Model is < 1 or > 12 || (row.Base - 1) / 4 != (row.Model - 1) / 4)
                throw new InvalidDataException($"{row.Id}번의 기반과 외형은 같은 육상 병과여야 합니다.");
            if (row.Attack is < 1 or > 255 || row.Defense is < 1 or > 255 || row.Cost is < 0 or > 255)
                throw new InvalidDataException($"{row.Id}번 공격·방어는 1~255, 편제금은 0~255입니다.");
            if (!ValidText(row.Name, 6) || !names.Add(row.Name.Trim()) || !ValidText(row.Description, 80))
                throw new InvalidDataException($"{row.Id}번 병종명은 중복 없이 1~6자, 설명은 1~80자로 입력하세요.");
        }
    }

    public static bool ValidText(string? value, int limit) =>
        !string.IsNullOrWhiteSpace(value) && value.Length <= limit && !value.Any(char.IsControl);
}
