using System.Text.Json;
using System.Text.Json.Nodes;
using S8.Scripting;

namespace S8.Titles;

// 환경설정의 「풍운」 탭: 수치 파일(rules.json, balance.json, technique-balance.json)의 주요 값을 고른다.
// 배포 파일은 그대로 두고, 고친 값만 모드 폴더의 settings.user.json 에 파일 이름별로 적는다. 모드를 업데이트해도
// 개인값은 남는다. 탭은 시작 화면에서만 보이므로 고친 값은 그다음 시작하거나 불러온 게임부터 쓰인다.
public sealed partial class TitleMod
{
    private const string SettingsFile = "settings.user.json";
    private const string RulesFile = "rules.json", BalanceFile = "balance.json",
        TechniqueFile = "technique-balance.json";
    private const string SettingsTab = "풍운";

    // 시작 화면 전용 항목. 빠른 설정에서는 제외한다(palette_overlay.inl).
    private const int TravelQuality = 0x7FFF;
    private int travelGrade;
    private string GradePath => Path.Combine(Context.ModDirectory, "map-test", "quality.txt");

    private JsonObject userSettings = [];

    private string SettingsPath => Path.Combine(Context.ModDirectory, SettingsFile);

    // 탭 한 줄: 파일, 그 안의 경로, 고를 값. 화면 글꼴에 가운뎃점이 없어 이름·설명에 쓰지 않는다.
    private sealed record SettingRow(string File, string[] Path, string Label, string Description, int[] Choices,
        string Unit = "", string[]? Labels = null);

    private static readonly int[] Percents = [5, 10, 15, 20, 25, 30, 40, 50, 60, 70, 80];

    private static readonly SettingRow[] SettingRows =
    [
        new(RulesFile, ["research", "requiredTechnology"], "연구 기술 조건",
            "【연구 기술 조건】\n고급 연구와 공방 준비를 할 수 있는 도시 기술입니다.\n도시 기술은 2000 이 끝이라 그보다 높게는 둘 수 없습니다.",
            [500, 1000, 1500, 2000]),
        new(RulesFile, ["research", "pointsPerMonth"], "연구 점수",
            "【연구 점수】\n연구 기간 한 달이 몇 점인지 정합니다.\n클수록 연구와 준비의 목표치가 커져 오래 걸립니다.",
            [80, 100, 120, 140, 160, 200, 240, 280, 320]),
        new(RulesFile, ["research", "maxResearchers"], "연구 인원",
            "【연구 인원】\n한 연구를 함께 맡을 수 있는 장수 수입니다(주인공은 세지 않습니다).", [1, 2, 3, 4], "명"),
        new(RulesFile, ["research", "maxTechniqueCities"], "기법 연구 도시",
            "【기법 연구 도시】\n세력마다 기법 연구를 하는 도시 수의 상한입니다.", [1, 2, 3, 4, 5, 6], "곳"),
        new(RulesFile, ["research", "inventorBonusPercent"], "발명 특기 보너스",
            "【발명 특기 보너스】\n발명 특기를 가진 장수의 연구 기여가 이만큼 늘어납니다.",
            [0, 10, 20, 30, 40, 50], "%"),
        new(RulesFile, ["workshop", "maxProducingCities"], "재고 생산 도시",
            "【재고 생산 도시】\n세력마다 비책과 방책의 재고를 만드는 도시 수의 상한입니다.", [1, 2, 3, 4, 5, 6], "곳"),
        new(RulesFile, ["workshop", "jobsPerForce"], "공방 작업 수",
            "【공방 작업 수】\n세력 전체에서 동시에 할 수 있는 공방 작업 수입니다.", [1, 2, 3, 4, 5], "개"),
        new(RulesFile, ["schemes", "plunderPercent"], "수탈지책",
            "【수탈지책】\n당한 세력이 금, 군량, 병력 수입에서 빼앗기는 비율입니다.", Percents, "%"),
        new(RulesFile, ["schemes", "rabblePercent"], "오합지책",
            "【오합지책】\n당한 세력의 징병 수입이 줄어드는 비율입니다.", Percents, "%"),
        new(RulesFile, ["schemes", "wealthPercent"], "구재지책",
            "【구재지책】\n쓴 세력의 금, 군량, 병력 수입이 늘어나는 비율입니다.", Percents, "%"),
        new(RulesFile, ["schemes", "granaryPercent"], "점량지책",
            "【점량지책】\n봉록을 주지 않는 동안 군량 수입이 늘어나는 비율입니다.", Percents, "%"),
        new(RulesFile, ["schemes", "throngPercent"], "용중지책",
            "【용중지책】\n장수들의 지휘 병력이 늘어나는 비율입니다(상한 30,000명).", Percents, "%"),
        new(RulesFile, ["schemes", "rallyPercent"], "고무지책",
            "【고무지책】\n모든 부대의 공격과 방어가 오르는 비율입니다.", Percents, "%"),
        new(RulesFile, ["schemes", "chainPercent"], "연환지책",
            "【연환지책】\n당한 세력의 모든 부대 이동력이 줄어드는 비율입니다.\n70 이면 위임한 부대가 거의 움직이지 못합니다.",
            Percents, "%"),
        new(RulesFile, ["schemes", "reuseMonths"], "비책 재사용 대기",
            "【비책 재사용 대기】\n같은 비책을 다시 쓰기까지 기다리는 달 수입니다.", [1, 2, 3, 4, 5, 6], "개월"),
        new(RulesFile, ["schemes", "loyaltyLoss"], "이간 충성 하락",
            "【이간 충성 하락】\n이간지책이 통했을 때 떨어지는 충성입니다.", [1, 2, 3, 4, 5, 6, 8, 10]),
        new(RulesFile, ["schemes", "loyaltyRecoveryMonths"], "이간 감점 회복",
            "【이간 감점 회복】\n이간지책으로 떨어진 충성이 1씩 되돌아오는 간격입니다.", [1, 2, 3, 4, 6, 12], "개월"),
        new(TechniqueFile, ["limits", "gold"], "기법 상한: 금 수입",
            "【기법 상한: 금 수입】\n여러 기법을 합친 금 수입 증가의 최대치입니다.",
            [20, 30, 40, 50, 60, 80, 100], "%"),
        new(TechniqueFile, ["limits", "grain"], "기법 상한: 군량 수입",
            "【기법 상한: 군량 수입】\n여러 기법을 합친 군량 수입 증가의 최대치입니다.",
            [20, 30, 40, 50, 60, 80, 100], "%"),
        new(TechniqueFile, ["limits", "troops"], "기법 상한: 병력 수입",
            "【기법 상한: 병력 수입】\n여러 기법을 합친 병력 수입 증가의 최대치입니다.", [10, 20, 30, 40, 50, 60], "%"),
        new(TechniqueFile, ["limits", "salary"], "기법 상한: 봉록 감소",
            "【기법 상한: 봉록 감소】\n여러 기법을 합친 봉록 감소의 최대치입니다.", [-10, -20, -30, -40, -50], "%"),
        new(TechniqueFile, ["limits", "grainUpkeep"], "기법 상한: 군량 소비 감소",
            "【기법 상한: 군량 소비 감소】\n여러 기법을 합친 군량 소비 감소의 최대치입니다.",
            [-10, -15, -20, -25, -30, -40, -50], "%"),
        new(TechniqueFile, ["limits", "attack"], "기법 상한: 공격",
            "【기법 상한: 공격】\n여러 기법을 합친 부대 공격 증가의 최대치입니다.", [5, 10, 15, 20, 25, 30], "%"),
        new(TechniqueFile, ["limits", "defense"], "기법 상한: 방어",
            "【기법 상한: 방어】\n여러 기법을 합친 부대 방어 증가의 최대치입니다.", [5, 10, 15, 20, 25, 30], "%"),
        new(TechniqueFile, ["limits", "move"], "기법 상한: 이동",
            "【기법 상한: 이동】\n여러 기법을 합친 부대 이동력 증가의 최대치입니다.", [10, 15, 20, 25, 30, 40], "%"),
        new(TechniqueFile, ["limits", "research"], "기법 상한: 연구",
            "【기법 상한: 연구】\n여러 기법을 합친 연구 속도 증가의 최대치입니다.", [20, 30, 40, 50, 60, 80], "%"),
        new(TechniqueFile, ["limits", "publicOrder"], "기법 상한: 치안",
            "【기법 상한: 치안】\n여러 기법을 합쳐 달마다 도시에 더하는 치안의 최대치입니다.", [1, 2, 3, 4, 5, 6, 8]),
        new(RulesFile, ["night", "callPercent"], "야간 평정 호출",
            "【야간 평정 호출】\n일반 신분 주인공이 밤으로 넘어갈 때 태수가 평정실로 부를 확률입니다.",
            [0, 10, 20, 30, 40, 50], "%"),
        new(RulesFile, ["campaign", "declarePercent"], "전역 선포",
            "【전역 선포】\n정기 평정 달(1, 4, 7, 10월)마다 인공지능 세력이 전역을 선포할 확률입니다.",
            [10, 20, 30, 40, 50], "%"),
        new(BalanceFile, ["startingPoints"], "시작 명성포인트",
            "【시작 명성포인트】\n위명을 얻기 전 장수가 처음 가지는 명성포인트입니다.",
            [0, 20, 40, 60, 80, 100, 150, 200]),
        new(BalanceFile, ["privateRecruitment", "cost"], "사병 모집 비용",
            "【사병 모집 비용】\n주점에서 사병을 한 번 모집하는 데 드는 금입니다.",
            [200, 300, 500, 800, 1000, 1500], "금"),
        new(BalanceFile, ["privateRecruitment", "standard"], "사병 모집 인원",
            "【사병 모집 인원】\n모병, 징병 위명으로 한 번에 모집할 수 있는 사병 수입니다.\n강화 모집 인원보다 클 수 없습니다.", [100, 200, 300, 400, 500], "명"),
        new(BalanceFile, ["privateRecruitment", "improved"], "사병 강화 모집 인원",
            "【사병 강화 모집 인원】\n모병+, 대량모병, 징집 같은 위명으로 한 번에 모집할 수 있는 사병 수입니다.\n사병 보유 한도보다 클 수 없습니다.",
            [300, 400, 500, 600, 800, 1000], "명"),
        new(BalanceFile, ["privateRecruitment", "capacity"], "사병 보유 한도",
            "【사병 보유 한도】\n장수 한 명이 거느릴 수 있는 사병 수입니다.",
            [1000, 2000, 3000, 4000, 5000, 6000, 8000, 10000], "명"),
        new(RulesFile, ["schemes", "reportLevel"], "비책 보고",
            "직접 쓴 비책은 항상 결과를 보고합니다. 타세력 보고 끄기는 아군이 쓰거나 받는 비책과 전투 상대의 비책을 표시합니다. 아세력 효과만 보기는 아군에 걸린 비책과 수탈 이득을 표시합니다. 보고를 꺼도 방책은 선택할 수 있습니다.",
            [0, 1, 2, 3], Labels: ["전부 보기", "타세력 보고 끄기", "아세력 효과만 보기", "전부 끄기"]),
        new(RulesFile, ["councilEventPercent"], "평정 사건 확률",
            "【평정 사건 확률】\n꿈과 영혼에서 평정마다 설득 다툼이나 징병 건의 등 의견을 나눌 확률입니다.\n한 평정에 한 건까지 발생하며 참석 장수가 부족하면 열리지 않습니다.",
            [5, 10, 15, 20, 25, 30], "%"),
    ];

    private void LoadUserSettings()
    {
        userSettings = [];
        if (!File.Exists(SettingsPath))
            return;

        try
        {
            userSettings = JsonNode.Parse(File.ReadAllText(SettingsPath)) as JsonObject ?? [];
        }
        catch (JsonException error)
        {
            System.Diagnostics.Trace.WriteLine(
                $"[풍운] {SettingsFile} 를 읽지 못해 개인값 없이 시작합니다: {error.Message}");
        }
    }

    // 배포 파일에 개인값을 겹친 글. 개인값은 같은 자리의 값만 바꾼다.
    private string SettingJson(string file)
    {
        string text = File.ReadAllText(Asset(file));
        if (userSettings[file] is not JsonObject overrides)
            return text;

        var merged = JsonNode.Parse(text) as JsonObject
            ?? throw new InvalidDataException($"{file}: 최상위가 객체가 아닙니다.");
        Overlay(merged, overrides);
        return merged.ToJsonString();
    }

    private static void Overlay(JsonObject target, JsonObject overrides)
    {
        foreach (var (key, value) in overrides)
        {
            if (value is JsonObject inner && target[key] is JsonObject existing)
                Overlay(existing, inner);
            else
                target[key] = value?.DeepClone();
        }
    }

    // 수치 파일 셋을 개인값과 함께 읽는다. 틀린 값이면 예외가 나고 지금 값은 그대로다.
    private void LoadSettingFiles()
    {
        var rules = PungunRules.Parse(SettingJson(RulesFile), Asset(RulesFile));
        var titleBalance = TitleBalance.Parse(SettingJson(BalanceFile), Asset(BalanceFile));
        var techniques = TechniqueBalance.Parse(SettingJson(TechniqueFile), Asset(TechniqueFile));
        PungunRules.Current = rules;
        AppContext.SetData("s8.pungun.councilEventPercent", rules.CouncilEventPercent);
        balance = titleBalance;
        techniqueBalance = techniques;
    }

    private static int? ValueAt(JsonNode? node, string[] path)
    {
        foreach (string key in path)
            node = (node as JsonObject)?[key];
        return node is JsonValue value && value.TryGetValue(out int number) ? number : null;
    }

    private readonly record struct SettingsFileStamp(long Size, DateTime Written);
    private (SettingsFileStamp Rules, SettingsFileStamp Balance, SettingsFileStamp Technique,
        int? Grade)? registeredSettings;

    private void RegisterSettingsTab()
    {
        SettingsFileStamp Stamp(string file)
        {
            var info = new FileInfo(Asset(file));
            return new(info.Length, info.LastWriteTimeUtc);
        }

        int? grade = File.Exists(TravelMapPath) ? travelGrade : null;
        var stamp = (Stamp(RulesFile), Stamp(BalanceFile), Stamp(TechniqueFile), grade);
        if (registeredSettings == stamp) return;

        var files = SettingRows.Select(row => row.File).Distinct()
            .ToDictionary(file => file, file => JsonNode.Parse(SettingJson(file)));
        var rows = new List<OptionRow>(SettingRows.Length + 1);
        if (grade.HasValue)
            rows.Add(new OptionRow(TravelQuality, "외출 지도 품질",
                "【외출 지도 품질】\n하는 지형과 수풀을 간소화합니다. 기본값은 중이며 나무와 성의 그림자를 표시합니다.\n상과 최상은 더 자세한 그림자·날씨와 근접 확대를 지원합니다.\n상은 세로 1080까지, 최상은 4K까지 화면 해상도 그대로 그립니다.\n시작 화면에서만 바꿀 수 있습니다.",
                ["하", "중", "상", "최상"], travelGrade));

        for (int index = 0; index < SettingRows.Length; index++)
        {
            var row = SettingRows[index];
            int? value = ValueAt(files[row.File], row.Path);
            int[] values = ChoicesOf(row, value);
            int current = value ??
                (row.Path is ["councilEventPercent"] ? PungunRules.Default.CouncilEventPercent : values[0]);
            rows.Add(new OptionRow(index, row.Label,
                row.Description + "\n\n바꾼 값은 다음에 시작하거나 불러온 게임부터 쓰입니다.",
                row.Labels ?? [.. values.Select(value => $"{value:N0}{row.Unit}")],
                Math.Max(0, Array.IndexOf(values, current))));
        }

        SetOptionsTab(SettingsTab, rows, OnSettingChanged);
        registeredSettings = stamp;
    }

    // 고를 값에 지금 값이 없으면(손으로 고친 파일) 그 값도 넣는다.
    private static int[] ChoicesOf(SettingRow row, int? current) =>
        current is { } value && !row.Choices.Contains(value)
            ? [.. row.Choices.Append(value).Order()]
            : row.Choices;

    private void OnSettingChanged(int action, int choice)
    {
        // 게임이 먼저 선택값을 바꾸므로 거절된 변경도 다음 갱신에서 원래 값으로 돌린다.
        registeredSettings = null;
        if (action == TravelQuality)
        {
            File.WriteAllText(GradePath, choice.ToString(System.Globalization.CultureInfo.InvariantCulture));
            travelGrade = choice;
            PrepareTravelMap();

            return;
        }

        if (action < 0 || action >= SettingRows.Length)
            return;

        var row = SettingRows[action];
        int[] values = ChoicesOf(row, ValueAt(JsonNode.Parse(SettingJson(row.File)), row.Path));
        if (choice < 0 || choice >= values.Length)
            return;

        var previous = userSettings.DeepClone().AsObject();
        SetUserValue(row, values[choice]);

        try
        {
            LoadSettingFiles();
            File.WriteAllText(SettingsPath,
                userSettings.ToJsonString(new JsonSerializerOptions { WriteIndented = true }));
        }
        catch (Exception error) when (error is InvalidDataException or IOException or UnauthorizedAccessException)
        {
            // 사병 모집 인원이 보유 한도를 넘는 것처럼 함께 맞아야 하는 값이 어긋나면 되돌린다.
            userSettings = previous;
            LoadSettingFiles();
            System.Diagnostics.Trace.WriteLine($"[풍운] 설정을 바꾸지 못했습니다: {error.Message}");
        }
        // 탭은 Configure·Open 때만 다시 등록할 수 있다(바뀜 알림 중에는 매니저가 InvalidApi 로 거절한다).
        // 되돌린 값은 다음에 설정 화면을 열 때 바르게 보인다.
    }

    // 배포 파일과 같은 값이면 개인값에서 지운다.
    private void SetUserValue(SettingRow row, int value)
    {
        int? shipped = ValueAt(JsonNode.Parse(File.ReadAllText(Asset(row.File))), row.Path);
        var node = userSettings[row.File] as JsonObject ?? (JsonObject)(userSettings[row.File] = new JsonObject());
        var parents = new List<JsonObject> { node };

        foreach (string key in row.Path[..^1])
        {
            node = node[key] as JsonObject ?? (JsonObject)(node[key] = new JsonObject());
            parents.Add(node);
        }

        if (value == shipped)
            node.Remove(row.Path[^1]);
        else
            node[row.Path[^1]] = value;
        for (int depth = parents.Count - 1; depth > 0; depth--)
            if (parents[depth].Count == 0)
                parents[depth - 1].Remove(row.Path[depth - 1]);
        if (userSettings[row.File] is JsonObject { Count: 0 })
            userSettings.Remove(row.File);
    }
}
