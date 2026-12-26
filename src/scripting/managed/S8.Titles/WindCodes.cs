namespace S8.Titles;

// 루아 효과가 풍운 값을 물을 때 쓰는 번호. 편집기가 만든 효과 파일에 남으므로 기존 번호는 바꾸지 않고 뒤에만 더한다.
internal static class WindCodes
{
    // 같은 실행 환경의 루아 모드가 이 이름으로 조회 함수를 찾는다: (항목, 번호 1, 번호 2, 새로 읽어도 되는가) → 값.
    internal const string DawnSignal = "s8.pungun.dawn.v1";
    internal const string Service = "s8.pungun.facts.v1";

    internal const int UniqueLine = 200;

    // 기존 시설은 게임의 시설 번호, 특수 시설은 101부터.
    internal static readonly IReadOnlyDictionary<int, string> Lines = new Dictionary<int, string>
    {
        [2] = "궁성", [3] = "농촌", [4] = "시장", [5] = "둔영", [6] = "공방", [7] = "성문", [8] = "주점",
        [101] = "연병장", [102] = "수비대영", [103] = "농정소", [104] = "교역소", [105] = "군량고", [106] = "병영",
        [107] = "연구 공방", [108] = "계략부", [109] = "외교부", [110] = "공성공방", [UniqueLine] = "고유 시설",
    };

    // 기간이 있는 비책만 싣는다. 0은 종류를 가리지 않는다는 뜻이다.
    internal static readonly IReadOnlyDictionary<int, (string Id, string Name)> Schemes =
        new Dictionary<int, (string, string)>
        {
            [1] = ("seal", "봉인지책"), [2] = ("plunder", "수탈지책"), [3] = ("rabble", "오합지책"),
            [4] = ("wealth", "구재지책"), [5] = ("granary", "점량지책"), [6] = ("cutoff", "절도지책"),
            [7] = ("throng", "용중지책"), [8] = ("rally", "고무지책"), [9] = ("poison", "독천지책"),
            [10] = ("chain", "연환지책"), [11] = ("artless", "무책지책"),
        };

    // 계통 순서 × 100 + 계통 안의 순서. 둘 다 1부터 센다.
    internal static readonly IReadOnlyDictionary<int, string> Titles = TitleLineages.All
        .SelectMany((lineage, group) => lineage.Titles.Select((title, index) =>
            (Code: (group + 1) * 100 + index + 1, title.Name)))
        .ToDictionary(pair => pair.Code, pair => pair.Name);

    internal static readonly IReadOnlyDictionary<int, string> Lineages = TitleLineages.All
        .Select((lineage, index) => (Code: index + 1, lineage.Name)).ToDictionary(pair => pair.Code, pair => pair.Name);

    private static readonly Dictionary<string, int> lineCodes = Lines.ToDictionary(pair => pair.Value, pair => pair.Key);
    private static readonly Dictionary<string, int> titleCodes = Titles.ToDictionary(pair => pair.Value, pair => pair.Key);

    internal static int LineCode(string? line) => line is null ? 0 : lineCodes.GetValueOrDefault(line);

    internal static int TitleCode(string? title) => title is null ? 0 : titleCodes.GetValueOrDefault(title);
}
