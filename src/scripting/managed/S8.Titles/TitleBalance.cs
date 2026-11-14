using System.Text.Json;

namespace S8.Titles;

internal sealed class TitleBalance
{
    public required int StartingPoints { get; init; }
    public required int[] CostByRank { get; init; }
    public required int[] MartialFameByRank { get; init; }
    public required int[] CivilFameByRank { get; init; }
    public required int[] InfamyByRank { get; init; }
    public required int[] GoldByRank { get; init; }
    public Dictionary<string, TitleOverride> Titles { get; init; } = [];
    public Dictionary<ushort, HistoricalTitle> HistoricalTitles { get; init; } = [];
    public Dictionary<ushort, IdealTitle> IdealTitles { get; init; } = [];
    public Dictionary<int, ChronicleFame> ChronicleFameByGroup { get; init; } = [];
    public Recruitment PrivateRecruitment { get; init; } = new(500, 300, 500, 3000);

    internal sealed record Recruitment(uint Cost, ushort Standard, ushort Improved, ushort Capacity);
    internal sealed record ChronicleFame(int Points, Dictionary<int, int> Endings);
    internal sealed record TitleOverride(int? Cost, int? MartialFame, int? CivilFame, int? Infamy, int? Gold);
    internal sealed record HistoricalTitle(string Name, string BaseTitle, int AfterYear, int OriginalId = 0);
    // Name 은 표를 손으로 고칠 때 장수를 알아보기 위한 표기이고 동작에는 쓰이지 않는다.
    internal sealed record IdealTitle(string BaseTitle, string? UniqueName = null, string? Name = null,
        int OriginalId = 0);

    internal (string Name, string BaseTitle) OriginalTitle(int id)
    {
        if (id == 110)
            return ("왜국여왕", "요언혹중");

        var entry = HistoricalTitles.Values.FirstOrDefault(title => title.OriginalId == id);
        return entry is null ? default : (entry.Name, entry.BaseTitle);
    }

    internal static TitleBalance Load(string path)
    {
        var balance = JsonSerializer.Deserialize<TitleBalance>(File.ReadAllText(path),
            new JsonSerializerOptions(JsonSerializerDefaults.Web)
            {
                UnmappedMemberHandling = System.Text.Json.Serialization.JsonUnmappedMemberHandling.Disallow,
                AllowDuplicateProperties = false
            });
        if (balance is null || balance.StartingPoints < 0 || balance.Titles is null || balance.HistoricalTitles is null ||
            !ValidRanks(balance.CostByRank) || !ValidRanks(balance.MartialFameByRank) ||
            !ValidRanks(balance.CivilFameByRank) || !ValidRanks(balance.InfamyByRank) || !ValidRanks(balance.GoldByRank))
            throw new InvalidDataException($"{path}: 시작 위명점수와 네 단계의 수치는 0 이상이어야 합니다.");

        if (balance.PrivateRecruitment is not { Cost: > 0 and <= int.MaxValue, Standard: > 0 } recruitment ||
            recruitment.Standard > recruitment.Improved || recruitment.Improved > recruitment.Capacity)
            throw new InvalidDataException($"{path}: 사병 모집 비용과 모집 인원, 보유 상한을 확인하세요.");

        if (balance.ChronicleFameByGroup is null ||
            balance.ChronicleFameByGroup.Any(entry => entry.Key <= 0 ||
                entry.Value is not { Points: > 0, Endings.Count: > 0 } reward ||
                reward.Endings.Any(ending => ending.Key is < 501 or > 938 || ending.Value <= 0)))
            throw new InvalidDataException($"{path}: 연의전 번호와 종결 단계, 결과 문구 번호, 위명 명성 지급량을 확인하세요.");

        var names = TitleLineages.All.SelectMany(lineage => lineage.Titles).Select(title => title.Name).ToHashSet();
        foreach (var (name, entry) in balance.Titles)
        {
            if (!names.Contains(name) || entry is null || entry.Cost < 0 || entry.MartialFame < 0 ||
                entry.CivilFame < 0 || entry.Infamy < 0 || entry.Gold < 0)
                throw new InvalidDataException($"{path}: '{name}'의 위명 이름 또는 조정 수치를 확인하세요.");
        }
        var tierFour = TitleLineages.All.SelectMany(lineage => lineage.Titles)
            .Where(title => title.Rank == 3).Select(title => title.Name).ToHashSet();
        foreach (var (officer, entry) in balance.HistoricalTitles)
        {
            if (officer is < 1 or > 5200 || entry is null || string.IsNullOrWhiteSpace(entry.Name) ||
                !tierFour.Contains(entry.BaseTitle) || entry.AfterYear <= 0 ||
                (entry.OriginalId != 0 && entry.OriginalId is < 83 or > 111))
                throw new InvalidDataException($"{path}: '{officer}'의 고유위명 설정을 확인하세요.");
        }
        if (balance.IdealTitles is null)
            throw new InvalidDataException($"{path}: 이상 위명 일람표가 비어 있습니다.");
        foreach (var (officer, entry) in balance.IdealTitles)
        {
            if (entry is null || !names.Contains(entry.BaseTitle) ||
                (entry.OriginalId != 0 && (entry.OriginalId is < 83 or > 111 ||
                    entry.UniqueName is not null || balance.OriginalTitle(entry.OriginalId).BaseTitle != entry.BaseTitle)) ||
                (entry.UniqueName is { } uniqueName && (string.IsNullOrWhiteSpace(uniqueName) || names.Contains(uniqueName))))
                throw new InvalidDataException($"{path}: 장수 {officer}의 이상 위명 설정을 확인하세요.");
        }

        return balance;

        static bool ValidRanks(int[]? ranks) => ranks is { Length: 4 } && ranks.All(value => value >= 0);
    }
}
