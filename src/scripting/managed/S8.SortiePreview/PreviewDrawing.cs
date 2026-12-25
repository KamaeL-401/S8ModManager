using System.Runtime.InteropServices;

namespace S8.SortiePreview;

internal sealed record FormationResult(int[] Stats, int Troops, byte[] Tactics, byte[] Skills,
    Dictionary<ushort, string> Traits)
{
    internal Dictionary<ushort, string> Descriptions { get; init; } = [];
    internal Dictionary<ushort, ushort> TraitGrades { get; init; } = [];
    internal byte[] Draft { get; init; } = [];
}

internal sealed record PreviewOption(string Title, FormationResult Result);

internal sealed record PreviewFrame(string Candidate, FormationResult Current, IReadOnlyList<PreviewOption> Options)
{
    internal nint Dialog { get; init; }
    internal nint Detail { get; init; }
}

internal sealed class PreviewDrawing(nint dc, double scale)
{
    private const uint Paper = 0xF3E9D3, Ink = 0x35271F, Muted = 0x685744, Rule = 0xBCA783;
    private const uint Header = 0x51342C, Gold = 0xDFC084, Track = 0xD8C9AE;
    private const uint Gain = 0x326049, GainPaper = 0xDCE9D8, Loss = 0x883E35, LossPaper = 0xF0DAD0;
    private static readonly string[] Stats = ["공격", "방어", "무력", "지력"];

    internal static int Draw(nint dc, int width, int clientHeight, PreviewFrame frame)
    {
        double scale = Math.Min(width / 680.0, clientHeight / 800.0);
        var draw = new PreviewDrawing(dc, scale);
        int columns = frame.Options.Count;
        int logicalWidth = (int)Math.Ceiling(width / scale);
        int optionWidth = (logicalWidth - 24 - (columns - 1) * 14) / columns;
        int bottom = 0;
        nint regular = 0, bold = 0, original = 0;

        if (dc != 0)
        {
            regular = CreateFont(-draw.Scale(13), 0, 0, 0, 400, 0, 0, 0, 1, 0, 0, 5, 0, "맑은 고딕");
            bold = CreateFont(-draw.Scale(16), 0, 0, 0, 700, 0, 0, 0, 1, 0, 0, 5, 0, "맑은 고딕");
            original = SelectObject(dc, bold);
            SetBkMode(dc, 1);
            draw.Fill(0, 0, logicalWidth, (int)Math.Ceiling(clientHeight / scale), Paper);
            draw.Fill(0, 0, logicalWidth, 37, Header);
            draw.Fill(0, 37, logicalWidth, 2, Gold);
            draw.Label(frame.Candidate, 12, 0, logicalWidth - 134, 37, Paper);
            SelectObject(dc, regular);
            draw.Label("│ 현재 편성", logicalWidth - 214, 0, 88, 37, Paper, 2);
            draw.Label("편성 미리보기", logicalWidth - 116, 0, 104, 37, Gold, 2);
        }

        for (int i = 0; i < columns; i++)
        {
            int left = 12 + i * (optionWidth + 14);
            bottom = Math.Max(bottom, draw.Option(left, optionWidth, frame, frame.Options[i], regular, bold));
        }

        if (dc != 0)
        {
            if (columns == 2)
                draw.Fill(12 + optionWidth + 7, 48, 1, bottom - 48, Rule);
            draw.Fill(0, bottom + 9, logicalWidth, 2, Rule);
            SelectObject(dc, original);
            DeleteObject(regular);
            DeleteObject(bold);
        }

        return draw.Scale(bottom + 11);
    }

    private int Option(int x, int width, PreviewFrame frame, PreviewOption option, nint regular, nint bold)
    {
        FormationResult current = frame.Current, next = option.Result;
        if (dc != 0)
            SelectObject(dc, bold);
        Label(option.Title, x, 45, width - 110, 24, Ink);
        if (dc != 0)
            SelectObject(dc, regular);
        Label($"병사 {next.Troops:N0}", x + width - 110, 45, 110, 24, Muted, 2);

        int statColumns = frame.Options.Count == 1 ? 4 : 2;
        int statWidth = (width - (statColumns - 1) * 8) / statColumns;

        for (int i = 0; i < Stats.Length; i++)
        {
            int left = x + i % statColumns * (statWidth + 8);
            int top = 72 + i / statColumns * 53;
            int before = current.Stats[i], after = next.Stats[i], delta = after - before;
            uint changeColor = delta > 0 ? Gain : delta < 0 ? Loss : Muted;
            int maximum = Math.Max(1, before);
            foreach (PreviewOption comparison in frame.Options)
                maximum = Math.Max(maximum, comparison.Result.Stats[i]);
            Fill(left, top, statWidth, 47, 0xE8DCC1);
            Label(Stats[i], left + 7, top + 2, statWidth - 63, 20, Muted);
            Label(delta == 0 ? "—" : delta.ToString("+0;−0"), left + statWidth - 54, top + 2, 47, 20, changeColor, 2);
            if (dc != 0)
                SelectObject(dc, bold);
            Label(after.ToString(), left + 7, top + 19, statWidth - 14, 18, Ink);
            if (dc != 0)
                SelectObject(dc, regular);

            int length = statWidth - 14;
            Fill(left + 7, top + 39, length, 4, Track);
            Fill(left + 7, top + 39, Math.Max(0, (int)(length * (long)after / maximum)), 4,
                delta == 0 ? Muted : changeColor);
            int marker = Math.Clamp((int)(length * (long)before / maximum), 0, length - 1);
            Fill(left + 7 + marker, top + 37, 1, 8, Ink);
        }

        int y = 74 + Stats.Length / statColumns * 53;
        y = Ranks("전법", SortiePreviewMod.Tactics, current.Tactics, next.Tactics, x, y, width);
        y = Ranks("특기", SortiePreviewMod.Skills, current.Skills, next.Skills, x, y, width);
        int traits = 0;
        int columns = Math.Max(1, (width + 5) / 105);
        int chipWidth = (width + 5) / columns - 5;
        foreach (var (id, name) in next.Traits)
            if (!current.Traits.ContainsKey(id))
                TraitChip(name, true);
        foreach (var (id, name) in current.Traits)
            if (!next.Traits.ContainsKey(id))
                TraitChip(name, false);
        if (traits != 0)
            y += 20 + ((traits + columns - 1) / columns) * 23 + 5;

        if (y == 74 + Stats.Length / statColumns * 53)
        {
            Label("전법·특기·기재 변화 없음", x, y, width, 22, Muted);
            y += 22;
        }

        return y;

        void TraitChip(string name, bool gained)
        {
            if (traits == 0)
                Section("기재", x, y, width);
            int left = x + traits % columns * (chipWidth + 5);
            int top = y + 20 + traits / columns * 23;
            traits++;

            uint color = gained ? Gain : Loss;
            Fill(left, top, chipWidth, 19, gained ? GainPaper : LossPaper);
            Fill(left, top, 2, 19, color);
            Label((gained ? "+ " : "− ") + name, left + 5, top, chipWidth - 9, 19, color);
        }
    }

    private int Ranks(string title, string[] names, byte[] before, byte[] after, int x, int y, int width)
    {
        int columns = Math.Max(1, (width + 5) / 106);
        int chipWidth = (width + 5) / columns - 5;
        int count = 0;

        for (int i = 0; i < names.Length; i++)
        {
            if (names[i].Length == 0 || before[i] == after[i])
                continue;

            if (count == 0)
                Section(title, x, y, width);
            int left = x + count % columns * (chipWidth + 5);
            int top = y + 20 + count / columns * 27;
            count++;

            bool gained = after[i] > before[i];
            uint color = gained ? Gain : Loss;
            Fill(left, top, chipWidth, 23, gained ? GainPaper : LossPaper);
            Fill(left, top, 2, 23, color);
            Label(names[i], left + 5, top, chipWidth - 46, 23, Ink);
            Label($"{before[i]}→{after[i]}", left + chipWidth - 42, top, 37, 18, color, 2);
            for (int pip = 0; pip < Math.Min(3, Math.Max((int)before[i], after[i])); pip++)
                Fill(left + chipWidth - 28 + pip * 8, top + 17, 6, 3, pip < after[i] ? color : Rule);
        }

        return count == 0 ? y : y + 20 + (count + columns - 1) / columns * 27 + 5;
    }

    private void Section(string label, int x, int y, int width)
    {
        Label(label, x, y, 36, 18, Ink);
        Fill(x + 38, y + 9, width - 38, 1, Rule);
    }

    private int Scale(int value) => (int)Math.Round(value * scale);

    private void Fill(int x, int y, int width, int height, uint rgb)
    {
        if (dc == 0 || width <= 0 || height <= 0)
            return;

        var rect = new Rect(Scale(x), Scale(y), Scale(x + width), Scale(y + height));
        nint brush = GetStockObject(18);
        SetDCBrushColor(dc, ColorRef(rgb));
        FillRect(dc, ref rect, brush);
    }

    private void Label(string text, int x, int y, int width, int height, uint rgb, uint align = 0)
    {
        if (dc == 0)
            return;

        var rect = new Rect(Scale(x), Scale(y), Scale(x + width), Scale(y + height));
        SetTextColor(dc, ColorRef(rgb));
        DrawText(dc, text, text.Length, ref rect, 0x8824 | align);
    }

    private static uint ColorRef(uint rgb) => (rgb & 0xFF00) | ((rgb & 0xFF) << 16) | (rgb >> 16);

    [StructLayout(LayoutKind.Sequential)]
    private record struct Rect(int Left, int Top, int Right, int Bottom);

    [DllImport("user32")] private static extern int FillRect(nint dc, ref Rect rect, nint brush);
    [DllImport("user32", EntryPoint = "DrawTextW", CharSet = CharSet.Unicode)]
    private static extern int DrawText(nint dc, string text, int length, ref Rect rect, uint format);
    [DllImport("gdi32", EntryPoint = "CreateFontW", CharSet = CharSet.Unicode)]
    private static extern nint CreateFont(int height, int width, int escapement, int orientation, int weight,
        uint italic, uint underline, uint strike, uint charset, uint output, uint clip, uint quality, uint pitch,
        string face);
    [DllImport("gdi32")] private static extern nint SelectObject(nint dc, nint item);
    [DllImport("gdi32")] private static extern bool DeleteObject(nint item);
    [DllImport("gdi32")] private static extern nint GetStockObject(int item);
    [DllImport("gdi32")] private static extern uint SetDCBrushColor(nint dc, uint color);
    [DllImport("gdi32")] private static extern uint SetTextColor(nint dc, uint color);
    [DllImport("gdi32")] private static extern int SetBkMode(nint dc, int mode);
}
