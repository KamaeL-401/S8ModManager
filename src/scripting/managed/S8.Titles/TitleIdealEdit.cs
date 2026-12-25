using System.Text.Json;
using S8.Scripting;

namespace S8.Titles;

// 시작 화면 편집 메뉴의 「이상위명 편집」. balance.json 의 이상위명은 그대로 두고,
// 바꾼 장수만 모드 폴더의 ideal-titles.user.json 에 적는다(값 null = 이상위명 없음).
// 풍운 새 판을 덮어 깔아도 사용자가 고친 값은 남는다.
public sealed partial class TitleMod
{
    private const string IdealOverrideFile = "ideal-titles.user.json";
    private Dictionary<ushort, TitleBalance.IdealTitle> idealOriginals = [];
    private Dictionary<ushort, string?> idealOverrides = [];
    private UiScene? idealScene;
    // 계통 화면에서 고르는 중인 값(위명 목록의 결정으로 잡히고, 계통 화면의 결정으로 적용된다).
    private bool idealHasDraft;
    private string? idealDraft;

    private string IdealOverridePath => Path.Combine(Context.ModDirectory, IdealOverrideFile);

    // balance 를 읽은 직후 부른다.
    private void LoadIdealOverrides()
    {
        idealOriginals = new(balance.IdealTitles);
        idealOverrides = File.Exists(IdealOverridePath)
            ? JsonSerializer.Deserialize<Dictionary<ushort, string?>>(File.ReadAllText(IdealOverridePath)) ?? []
            : [];
        var names = TitleLineages.All.SelectMany(lineage => lineage.Titles).Select(title => title.Name).ToHashSet();
        foreach (var (officer, title) in idealOverrides)
            if (title is not null && !names.Contains(title))
                throw new InvalidDataException($"{IdealOverrideFile}: 장수 {officer}의 위명 '{title}'이 없습니다.");
        ApplyIdealOverrides();
    }

    private void ApplyIdealOverrides()
    {
        balance.IdealTitles.Clear();
        foreach (var (officer, entry) in idealOriginals)
            balance.IdealTitles[officer] = entry;

        foreach (var (officer, title) in idealOverrides)
        {
            if (title is null)
                balance.IdealTitles.Remove(officer);
            else
                balance.IdealTitles[officer] = new TitleBalance.IdealTitle(title,
                    Name: idealOriginals.GetValueOrDefault(officer)?.Name);
        }
    }

    private void SaveIdealTitle(ushort officer, string? title)
    {
        if (title == idealOriginals.GetValueOrDefault(officer)?.BaseTitle)
            idealOverrides.Remove(officer);
        else
            idealOverrides[officer] = title;
        string temporary = IdealOverridePath + "." + Guid.NewGuid().ToString("N") + ".tmp";
        File.WriteAllText(temporary, JsonSerializer.Serialize(
            idealOverrides.OrderBy(pair => pair.Key).ToDictionary(pair => pair.Key, pair => pair.Value),
            new JsonSerializerOptions { WriteIndented = true,
                Encoder = System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping }));
        File.Move(temporary, IdealOverridePath, true);
        ApplyIdealOverrides();
    }

    private string? SavedIdeal(ushort officer) => balance.IdealTitles.GetValueOrDefault(officer)?.BaseTitle;

    private string IdealText(ushort officer)
    {
        string? title = SavedIdeal(officer);
        string text = title ?? "없음";
        return title != idealOriginals.GetValueOrDefault(officer)?.BaseTitle ? $"{text} (변경)" : text;
    }

    // 흐름: 장수 → 계통 → 위명.
    //   위명 목록: 결정이면 고른 위명을 계통 화면에 보인 채 돌아가고, 뒤로면 그대로 돌아간다.
    //   계통 화면: 결정이면 적용(파일에 씀)하고 장수 목록으로, 뒤로면 고른 것을 버린다.
    // 계통 화면은 줄 누름이 Clicked 로 오는 양식(Form) 창이다. 장수 목록은 Resumed 에서 SetRow 로
    // 고치면 네이티브가 그 줄을 그린 글 칸에 바로 다시 쓴다. 위에 다른 창이 떠 있을 때의 SetRow 는 무시된다.
    private void OpenIdealEditor()
    {
        idealScene?.Dispose();
        idealScene = new UiScene();
        var officers = idealOriginals.OrderBy(pair => pair.Key).ToArray();
        UiRow Row(int index) => new(index, officers[index].Value.Name ?? $"장수 {officers[index].Key}",
            IdealText(officers[index].Key));
        var list = idealScene.Create("IdealOfficers");
        int opened = -1;

        list.Selected = index =>
        {
            opened = index;
            ChooseIdealLineage(officers[index].Key, officers[index].Value.Name);
        };

        list.Resumed = () =>
        {
            if (opened >= 0)
                list.SetRow(Row(opened));
        };

        list.Closing = (_, _) => {
            idealScene?.Dispose();
            idealScene = null;
        };

        list.Show(DialogKind.List, "이상위명 편집", officers.Select((_, index) => Row(index)).ToArray(),
            false, caption: "이상위명을 바꿀 장수를 선택해 주십시오");
    }

    private void ChooseIdealLineage(ushort officer, string? name)
    {
        idealHasDraft = false;
        idealDraft = null;
        var lineages = TitleLineages.All;
        var list = idealScene!.Create("IdealLineages");

        UiRow[] Rows()
        {
            string? saved = SavedIdeal(officer);
            string? shown = idealHasDraft ? idealDraft : saved;
            bool pending = idealHasDraft && idealDraft != saved;
            string Mark(string title) => pending ? $"변경: {title} (결정하면 적용)" : $"현재: {title}";

            return
            [
                new(0, "없음", shown is null ? Mark("이상위명 없음") : "이상위명을 두지 않습니다"),
                .. lineages.Select((lineage, index) => new UiRow(index + 1, lineage.Name,
                    shown is not null && lineage.Titles.Any(title => title.Name == shown) ? Mark(shown) : ""))
            ];
        }

        void Refresh()
        {
            foreach (var row in Rows())
                list.SetRow(row);
        }

        // 양식 창의 줄 누름은 Selected 가 아니라 Clicked 로 온다.
        list.Clicked = index =>
        {
            if (index > 0)
            {
                ChooseIdealTitle(officer, lineages[index - 1]);
                return;
            }

            // 「없음」을 고른 상태로 보인다. 적용은 결정에서 한다.
            idealHasDraft = true;
            idealDraft = null;
            Refresh();
        };

        list.Resumed = Refresh;
        list.Closing = (accepted, _) =>
        {
            if (accepted && idealHasDraft && idealDraft != SavedIdeal(officer))
                SaveIdealTitle(officer, idealDraft);
            idealHasDraft = false;
            idealDraft = null;
        };

        list.Show(DialogKind.Form, name ?? $"장수 {officer}", Rows(),
            caption: "계통을 골라 위명을 정하고, 결정을 누르면 적용합니다");
    }

    private void ChooseIdealTitle(ushort officer, TitleLineages.Lineage lineage)
    {
        var titles = lineage.Titles.OrderBy(title => title.Rank).ToArray();
        string? shown = idealHasDraft ? idealDraft : SavedIdeal(officer);
        var list = idealScene!.Create("IdealTitles");

        list.Closing = (accepted, index) =>
        {
            if (!accepted || index < 0 || index >= titles.Length)
                return;
            idealHasDraft = true;
            idealDraft = titles[index].Name;
        };

        list.Show(DialogKind.List, lineage.Name,
            titles.Select((title, index) => new UiRow(index, title.Name,
                title.Name == shown ? $"{title.Rank + 1}단계, 현재" : $"{title.Rank + 1}단계")).ToArray(),
            caption: "이상위명으로 둘 위명을 고르고 결정을 눌러 주십시오");
    }
}
