using S8.Scripting;
using static S8.Titles.TitleLineages;

namespace S8.Titles;

// 전계통 원판의 효과 줄과 계보 화면의 위명별 효과 줄에 마우스를 올리면 효과 설명 팝업을 띄운다.
public sealed partial class TitleMod
{
    private const int WheelEffectAction = 1000;
    private const int LineageEffectAction = 1100;
    private const int LineageEffectSlots = 8;
    private const int EffectTooltipWidth = 390;
    private const int EffectTooltipInset = 18;
    private const int EffectTooltipBodyTop = 47;
    private const int EffectTooltipLineHeight = 23;
    private const int EffectTooltipLineChars = 22;

    // 패널 높이별 설명 줄 수. 설명이 짧은 패널을 넘으면 큰 패널을 쓴다.
    private static readonly (int Height, int Lines)[] EffectTooltipSizes = [(126, 2), (218, 6)];

    private readonly int[] effectTooltipPanels = new int[EffectTooltipSizes.Length];
    private int effectTooltipTitle, effectTooltipBody;
    private Title? wheelEffectTitle;

    private void CreateEffectTooltip(GameCanvas view, int panelImage, int page)
    {
        for (int i = 0; i < EffectTooltipSizes.Length; i++)
            effectTooltipPanels[i] =
            view.Image(panelImage, 0, 0, EffectTooltipWidth, EffectTooltipSizes[i].Height, page);
        effectTooltipTitle =
            view.Text("", 0, 0, EffectTooltipWidth - 2 * EffectTooltipInset, 28, 22, page, palette: 36);
        effectTooltipBody = view.Text("", 0, 0, EffectTooltipWidth - 2 * EffectTooltipInset,
            EffectTooltipSizes[^1].Lines * EffectTooltipLineHeight, 17, page);
        HideEffectTooltip(view);
    }

    private static bool IsEffectAction(int value) =>
        value >= WheelEffectAction
        && value < LineageEffectAction + All.Max(lineage => lineage.Titles.Length) * LineageEffectSlots;

    // 마우스가 효과 줄 위에 있으면 팝업을 띄우고, 아니면 숨긴다.
    private void UpdateEffectTooltip(GameCanvas view, int value)
    {
        if (EffectAt(value) is not { } hovered)
        {
            HideEffectTooltip(view);
            return;
        }

        var (title, index, left, top, right) = hovered;
        string[] effects = referenceEffects[title.Name];
        string name = effects[index].TrimEnd('*');
        string description = ActiveEffectDescription(name) ?? GrowthEffectDescription(name) ?? "게임 적용 준비 중";
        if (index == DuelEffectIndex(effects) && DuelCardFloorDescription(title.Name) is { Length: > 0 } duel)
            description += " " + duel;

        var lines = Wrap(description, EffectTooltipLineChars);
        int size = Array.FindIndex(EffectTooltipSizes, entry => lines.Count <= entry.Lines);
        if (size < 0)
            size = EffectTooltipSizes.Length - 1;
        int height = EffectTooltipSizes[size].Height;
        int x = right + 8 + EffectTooltipWidth <= 1900 ? right + 8 : left - 8 - EffectTooltipWidth;
        int y = Math.Clamp(top, 20, 1060 - height);

        for (int i = 0; i < effectTooltipPanels.Length; i++)
        {
            view.SetPosition(effectTooltipPanels[i], x, y);
            view.SetVisible(effectTooltipPanels[i], i == size);
        }

        view.SetPosition(effectTooltipTitle, x + EffectTooltipInset, y + 13);
        view.SetPosition(effectTooltipBody, x + EffectTooltipInset, y + EffectTooltipBodyTop);
        view.SetText(effectTooltipTitle, name);
        view.SetText(effectTooltipBody, string.Join("\n", lines.Take(EffectTooltipSizes[size].Lines)));
        view.SetVisible(effectTooltipTitle, true);
        view.SetVisible(effectTooltipBody, true);
    }

    private void HideEffectTooltip(GameCanvas view)
    {
        foreach (int panel in effectTooltipPanels)
            view.SetVisible(panel, false);
        view.SetVisible(effectTooltipTitle, false);
        view.SetVisible(effectTooltipBody, false);
    }

    // 동작 번호를 위명·효과 순번과 화면 좌표(줄의 왼쪽·위·오른쪽)로 바꾼다.
    private (Title Title, int Index, int Left, int Top, int Right)? EffectAt(int value)
    {
        if (page == Page.Wheel)
        {
            int row = value - WheelEffectAction;
            return wheelEffectTitle is { } title && (uint)row < referenceEffects[title.Name].Length
                && row < wheelEffectRows.Length
                ? (title, row, 34, 149 + row * 24, 200) : null;
        }

        if (page != Page.Candidates || value < LineageEffectAction)
            return null;

        var lineage = All[lineageIndex];
        int titleIndex = (value - LineageEffectAction) / LineageEffectSlots;
        int effect = (value - LineageEffectAction) % LineageEffectSlots;
        if ((uint)titleIndex >= lineage.Titles.Length)
            return null;

        var target = lineage.Titles[titleIndex];
        if ((uint)effect >= referenceEffects[target.Name].Length)
            return null;

        var (x, rowTop, _) = LineageEffectRow(lineageIndex, titleIndex, effect);
        return (target, effect, ToScreen(x, 960), ToScreen(rowTop, 540), ToScreen(x + 145, 960));
    }

    // 계보 화면에서 위명 효과 한 줄의 배치 좌표(배율 적용 전).
    private (int X, int Top, int Height) LineageEffectRow(int branch, int titleIndex, int effect)
    {
        var title = All[branch].Titles[titleIndex];
        int rowHeight = branch == 4 ? 21 : 24;
        int effectHeight = referenceEffects[title.Name].Length * rowHeight;
        int x = 420 + title.Rank * 332 + 49;
        int y = 255 + (int)(title.Row * 133) - effectHeight / 2 + effect * rowHeight;

        return (x, y, rowHeight);
    }

    private static int ToScreen(int value, int center) => center + (int)Math.Round((value - center) * LayoutScale);

    // 낱말 사이 빈칸에서 줄을 나눈다. 빈칸이 없는 긴 낱말은 글자 수로 자른다.
    private static List<string> Wrap(string text, int width)
    {
        List<string> lines = [];
        string line = "";

        foreach (string word in text.Split(' ', StringSplitOptions.RemoveEmptyEntries))
        {
            string next = line.Length == 0 ? word : line + " " + word;
            if (next.Length <= width)
            {
                line = next;
                continue;
            }

            if (line.Length > 0)
                lines.Add(line);
            line = word;

            while (line.Length > width)
            {
                lines.Add(line[..width]);
                line = line[width..];
            }
        }

        if (line.Length > 0)
            lines.Add(line);
        return lines;
    }
}
