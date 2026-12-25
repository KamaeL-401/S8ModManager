using System.Text.Json;
using S8.Scripting;

namespace S8.Titles;

// 기법 화면 설명창 아래쪽 빈자리(판 안 y 478~557)에 그 기법이 증축을 여는 시설 아이콘을 둔다. 건설형 특수 시설과
// 기존 도시 시설(성문 등 7종)의 Lv.2·3 증축이고, 기법 하나가 둘을 함께 열면 나란히 둔다.
// 아이콘에 마우스를 올리면 왼쪽에 시설 설명 말풍선을 띄운다. 연결과 수치는 technique-facilities.json
// (구주의 번영 기획서 v0.2 해금표), 그림은 tools/scheme-title/build_facility_icons.py 가 만든다.
public sealed partial class TitleMod
{
    // 설명창 칸(ReformPanel) 안 97,478 에서 80×80. 둘이면 이 자리를 가운데로 90 간격.
    private const int FacilityIconX = 1697, FacilityIconY = 534, FacilityIconSize = 80, FacilityIconGap = 90;
    // 말풍선은 「기법 정보」 창 그림(260×342)을 설명창 왼쪽에 붙여 쓴다. 글자 자리도 그 창과 같다.
    private const int FacilityTipWidth = 260, FacilityTipHeight = 342, FacilityTipLineCount = 8;
    private const int FacilityTipLineHeight = 28, FacilityTipTextWidth = 228;

    private Dictionary<string, TechniqueFacility[]>? facilityByNode;
    private readonly Dictionary<string, (int Normal, int Hover)> facilityImages = [];
    private int[] facilityIcons = [];
    private int facilityTip = -1, facilityTipTitle = -1;
    private int[] facilityTipLines = [];
    private TechniqueFacility[] facilityShown = [];
    private int facilityDrop;

    // 아이콘마다 노드 수 + 6, + 7 ...
    private int FacilityIconAction => reformNodes.Length + 6;

    private TechniqueFacility[]? facilityTable;

    private TechniqueFacility[] FacilityTable() => facilityTable ??= JsonSerializer.Deserialize<TechniqueFacilityTable>(
        File.ReadAllText(Asset("technique-facilities.json")),
        new JsonSerializerOptions(JsonSerializerDefaults.Web))!.Facilities;

    private Dictionary<string, TechniqueFacility[]> FacilityByNode()
    {
        if (facilityByNode is not null)
            return facilityByNode;
        // 관개 시설처럼 건설형(수리소)과 기존 시설(관개 농장)을 함께 여는 기법이 있다.
        facilityByNode = FacilityTable().SelectMany(facility => facility.Nodes.Select(node => (node, facility)))
            .GroupBy(pair => pair.node, pair => pair.facility)
            .ToDictionary(group => group.Key, group => group.ToArray());
        return facilityByNode;
    }

    // 기법 화면을 만들 때 한 번. placeholder 는 아무 그림(처음에는 숨겨 둔다).
    private void CreateReformFacility(GameCanvas view, int placeholder, string folder)
    {
        facilityImages.Clear();
        facilityShown = [];
        int most = FacilityByNode().Values.Max(facilities => facilities.Length);
        facilityIcons = Enumerable.Range(0, most).Select(index => view.Image(placeholder, FacilityIconX, FacilityIconY,
            FacilityIconSize, FacilityIconSize, action: FacilityIconAction + index)).ToArray();
        foreach (int icon in facilityIcons)
            view.SetVisible(icon, false);

        int tipArt = view.LoadImage(textures.Screen(Path.Combine(folder, "reform-info.g1t")));
        facilityTip = view.Image(tipArt, 0, 0, FacilityTipWidth, FacilityTipHeight);
        facilityTipTitle = view.Text(" ", 0, 0, 200, 34, 24);
        facilityTipLines = Enumerable.Range(0, FacilityTipLineCount)
            .Select(_ => view.Text(" ", 0, 0, 228, FacilityTipLineHeight, 19)).ToArray();
        ShowFacilityTip(view, null);
    }

    // 설명창에 기법을 보일 때. 그 기법이 여는 시설이 없으면 아이콘을 숨긴다.
    private void ShowReformFacility(GameCanvas view, string nodeKey, int drop)
    {
        facilityDrop = drop;
        facilityShown = FacilityByNode().GetValueOrDefault(nodeKey) ?? [];
        ShowFacilityTip(view, null);

        for (int index = 0; index < facilityIcons.Length; index++)
        {
            bool shown = index < facilityShown.Length;
            view.SetVisible(facilityIcons[index], shown);
            if (!shown)
                continue;

            view.SetImage(facilityIcons[index], FacilityImages(view, facilityShown[index]).Normal);
            view.SetPosition(facilityIcons[index], FacilityIconLeft(index), FacilityIconY + drop);
        }
    }

    private int FacilityIconLeft(int index) =>
        FacilityIconX + (2 * index - (facilityShown.Length - 1)) * FacilityIconGap / 2;

    private void HideReformFacility(GameCanvas view)
    {
        facilityShown = [];
        foreach (int icon in facilityIcons)
            view.SetVisible(icon, false);
        ShowFacilityTip(view, null);
    }

    // 선택(마우스 올림) 사건마다. 아이콘 위면 그 아이콘만 밝은 그림과 말풍선을 보이고 true.
    private bool HoverReformFacility(GameCanvas view, int value)
    {
        if (facilityShown.Length == 0)
            return false;

        int hovered = value - FacilityIconAction;
        for (int index = 0; index < facilityShown.Length; index++)
        {
            var images = FacilityImages(view, facilityShown[index]);
            view.SetImage(facilityIcons[index], index == hovered ? images.Hover : images.Normal);
        }

        bool onIcon = hovered >= 0 && hovered < facilityShown.Length;
        ShowFacilityTip(view, onIcon ? facilityShown[hovered] : null);
        return onIcon;
    }

    private (int Normal, int Hover) FacilityImages(GameCanvas view, TechniqueFacility facility)
    {
        if (!facilityImages.TryGetValue(facility.Key, out var images))
        {
            images = (view.LoadImage(textures.Screen(Asset($"technique-facility-{facility.Key}-normal.g1t"))),
                view.LoadImage(textures.Screen(Asset($"technique-facility-{facility.Key}-hover.g1t"))));
            facilityImages[facility.Key] = images;
        }

        return images;
    }

    private void ShowFacilityTip(GameCanvas view, TechniqueFacility? facility)
    {
        view.SetVisible(facilityTip, facility is not null);
        view.SetVisible(facilityTipTitle, facility is not null);
        foreach (int line in facilityTipLines)
            view.SetVisible(line, false);
        if (facility is null)
            return;

        // 설명창 왼쪽에 붙이고, 아이콘 높이에 맞추되 화면 안에 둔다.
        int x = ReformPanel[0] - FacilityTipWidth;
        int y = Math.Clamp(FacilityIconY + facilityDrop + FacilityIconSize - FacilityTipHeight + 40, 64,
            1080 - FacilityTipHeight - 20);
        view.SetPosition(facilityTip, x, y);
        view.SetPosition(facilityTipTitle, x + 40, y + 24);
        view.SetText(facilityTipTitle, facility.Name);

        var rows = FacilityTipText(facility).SelectMany(WrapFacilityTip).Take(FacilityTipLineCount).ToArray();
        for (int line = 0; line < rows.Length; line++)
        {
            view.SetPosition(facilityTipLines[line], x + 16, y + 88 + line * FacilityTipLineHeight);
            view.SetText(facilityTipLines[line], rows[line]);
            view.SetVisible(facilityTipLines[line], true);
        }
    }

    private IEnumerable<string> FacilityTipText(TechniqueFacility facility)
    {
        yield return facility.Existing ? $"{facility.Line} 증축 Lv.{facility.Tier}"
            : $"{facility.Line} 계열 Lv.{facility.Tier}";
        yield return facility.Effect;
        if (facility.Feature is { } feature)
            yield return $"새 기능  {feature}";

        // 이 글꼴은 가운뎃점(·)을 두 점으로 그려서 항목마다 한 줄씩 「이름  값」으로 적는다.
        yield return $"선행 시설  {facility.Previous}";
        yield return $"건설비  금 {facility.Gold:N0}";
        yield return $"목표치  {Construction.Goal(facility)}";

        // Lv.3 에 일반 기법과 고유 기법이 함께 걸리면 어느 쪽이든 하나로 충족한다(기획서).
        if (facility.Nodes.Length > 1)
            for (int index = 0; index < facility.Nodes.Length; index++)
                yield return $"{(index == 0 ? "해금" : "또는")}  「{TechniqueName(facility.Nodes[index])}」";
    }

    private string TechniqueName(string node) => techniqueBalance.Techniques.GetValueOrDefault(node)?.Name ?? node;

    // 19 크기 글자: 한글 약 19, 그 밖 약 10 폭으로 어림해 줄을 나눈다. 칸(228)을 넘기면 게임이 제멋대로 꺾어
    // 다음 줄과 겹치므로 넉넉하게 잡는다(17·8 로 줄였다가 「개간 1회당 농업 증가량 +20%」가 겹쳤다).
    private static IEnumerable<string> WrapFacilityTip(string text)
    {
        string line = "";
        int width = 0;

        foreach (char c in text)
        {
            int advance = c > 127 ? 19 : 10;
            if (width + advance > FacilityTipTextWidth && line.Length > 0)
            {
                int space = line.LastIndexOf(' ');
                string rest = space > 0 ? line[(space + 1)..] : "";
                yield return space > 0 ? line[..space] : line;
                line = rest;
                width = rest.Sum(ch => ch > 127 ? 19 : 10);
            }

            if (line.Length == 0 && c == ' ') continue;

            line += c;
            width += advance;
        }

        if (line.Length > 0) yield return line;
    }
}
