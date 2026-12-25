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

    // 등록무장 관리 객체(CEditPersonDataBase)를 가리키는 전역. +8 부터 장수 객체 300칸이 3001번 순서로 놓인다.
    private const int RegisteredOfficersPointer = 0x2EA6840;
    private const ushort RegisteredFirstId = 3001;
    private const int RegisteredCount = 300;
    // 이 번호부터는 백성·도적·이민족·황제 등 이벤트용 가상 인물이라 편집 목록에 보이지 않는다.
    private const ushort NpcFirstId = 4041;
    // 장수 객체 안의 성·이름(UTF-16) 위치와 칸 크기(바이트).
    private const int RegisteredSurnameOffset = 0xC, RegisteredGivenNameOffset = 0x22, RegisteredNameBytes = 22;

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
            new JsonSerializerOptions { WriteIndented = true, Encoder = System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping }));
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

    // 게임에 지금 등록된 무장의 번호와 이름. 목록이 아직 없으면 null.
    private static Dictionary<ushort, string>? RegisteredOfficers()
    {
        nint database = ReadPointer(GameCode.ModuleBase + RegisteredOfficersPointer);
        if (database == 0)
            return null;

        static string Text(nint address) =>
            System.Text.Encoding.Unicode.GetString(GameCode.Read(address, RegisteredNameBytes)).Split('\0')[0];

        var officers = new Dictionary<ushort, string>();
        for (int index = 0; index < RegisteredCount; index++)
        {
            ushort id = (ushort)(RegisteredFirstId + index);
            nint record = ReadPointer(database + 8 + index * sizeof(long));
            // 빈 칸은 번호가 0 이거나 이름이 없다.
            if (record == 0 || BitConverter.ToUInt16(GameCode.Read(record + 8, sizeof(ushort))) != id)
                continue;
            string name = Text(record + RegisteredSurnameOffset) + Text(record + RegisteredGivenNameOffset);
            if (name.Length > 0)
                officers[id] = name;
        }

        return officers;
    }

    // 편집할 장수: balance.json 의 장수에, 등록무장 칸은 지금 등록된 무장으로 바꿔 넣고 풍운 배우자가 아닌 가상 인물은 뺀다.
    private (ushort Id, string Name)[] IdealOfficers()
    {
        var registered = RegisteredOfficers();
        var officers = idealOriginals
            .Where(pair => (pair.Key < NpcFirstId || IsStorySpouse(pair.Key)) && (registered is null ||
                pair.Key is < RegisteredFirstId or >= RegisteredFirstId + RegisteredCount))
            .Select(pair => (Id: pair.Key, Name: pair.Value.Name ?? $"장수 {pair.Key}"));

        return [.. officers.Concat((registered ?? []).Select(pair => (Id: pair.Key, Name: pair.Value)))
            .OrderBy(officer => officer.Id)];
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
        var officers = IdealOfficers();
        UiRow Row(int index) => new(index, officers[index].Name, IdealText(officers[index].Id));
        var list = idealScene.Create("IdealOfficers");
        int opened = -1;
        list.Selected = index =>
        {
            opened = index;
            ChooseIdealLineage(officers[index].Id, officers[index].Name);
        };
        list.Resumed = () =>
        {
            if (opened >= 0)
                list.SetRow(Row(opened));
        };
        list.Closing = (_, _) => { idealScene?.Dispose(); idealScene = null; };
        list.Show(DialogKind.List, "이상위명 편집", officers.Select((_, index) => Row(index)).ToArray(),
            false, caption: "이상위명을 바꿀 장수를 선택해 주십시오");
    }

    private void ChooseIdealLineage(ushort officer, string name)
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

        list.Show(DialogKind.Form, name, Rows(),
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
