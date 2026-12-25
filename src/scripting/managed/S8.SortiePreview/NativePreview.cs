using System.Runtime.InteropServices;
using System.Text;
using S8.Scripting;

namespace S8.SortiePreview;

internal sealed unsafe class NativePreview : IDisposable
{
    private readonly nint game = GameCode.ModuleBase;
    private readonly object sync = new();
    private readonly Func<nint, bool, (bool Changed, PreviewFrame? Frame)> refresh;

    private readonly UpdateDelegate update;
    private readonly DestroyDelegate destroy;
    private readonly HideDelegate hide;
    private readonly CodePatchSet patches;
    private readonly Dictionary<nint, Panel> panels = [];
    private GCHandle lifetime;
    private bool disposed;
    private bool previewEnabled = true;
    private bool mouseWasDown;

    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate void UpdateDelegate(nint dialog, nint argument);
    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate nint DestroyDelegate(nint dialog, uint flags);
    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate void HideDelegate(nint dialog);

    internal NativePreview(Func<nint, bool, (bool Changed, PreviewFrame? Frame)> refresh)
    {
        this.refresh = refresh;
        update = Update;
        destroy = Destroy;
        hide = HideDialog;

        nint updateAddress = Marshal.GetFunctionPointerForDelegate(update);
        nint destroyAddress = Marshal.GetFunctionPointerForDelegate(destroy);
        nint hideAddress = Marshal.GetFunctionPointerForDelegate(hide);
        patches = new CodePatchSet([new CodePatchGroup("출진 편성 미리보기", 0, 0, false, [],
            [new(0x1ED5570, Convert.FromHexString("48895C241048896C")),
             new(0x1EDAB20, Convert.FromHexString("48895C241048896C")),
             new(0x1D13550, Convert.FromHexString("4885C90F847C0100")),
             new(0x1D167B0, Convert.FromHexString("4885C90F848C0000")),
             new(0x1D15BC0, Convert.FromHexString("4885C9746548895C")),
             new(0x1D12640, Convert.FromHexString("4883EC384C8BC948")),
             new(0x1D122D0, Convert.FromHexString("4885C90F84720200")),
             new(0xAA9690, Convert.FromHexString("488BC4555357488D")),
             new(0xAAB2E0, Convert.FromHexString("83FA070F87730200")),
             new(0x1EDF9E0, Convert.FromHexString("40574883EC4048C7")),
             new(0x1EDF240, Convert.FromHexString("48895C2410574883")),
             new(0x1D16250, Convert.FromHexString("0FBF81F00000004C")),
             new(0x10590, Convert.FromHexString("40534883EC20488B")),
             new(0x1DEC860, Convert.FromHexString("48895C2410488974")),
             new(0x1EDE250, Convert.FromHexString("48894C2408555657")),
             new(0x161BC30, Convert.FromHexString("48895C240848896C")),
             new(0x162EFA0, Convert.FromHexString("48895C241048896C"))], [],
            [], [],
            [new(0x2586578, CodePatchKind.Bytes, BitConverter.GetBytes((long)(game + 0x34D00)),
                BitConverter.GetBytes((long)destroyAddress), 0, CodeBase.Module),
             new(0x2586580, CodePatchKind.Bytes, BitConverter.GetBytes((long)(game + 0x28B10)),
                BitConverter.GetBytes((long)updateAddress), 0, CodeBase.Module),
             new(0x25865C8, CodePatchKind.Bytes, BitConverter.GetBytes((long)(game + 0x28900)),
                BitConverter.GetBytes((long)hideAddress), 0, CodeBase.Module)])]);
        lifetime = GCHandle.Alloc(this);

        if (patches.Apply() != CodePatchStatus.Applied)
        {
            lifetime.Free();
            throw new InvalidOperationException("출진 편성 미리보기의 게임 화면 연결을 적용하지 못했습니다.");
        }
    }

    private void Update(nint dialog, nint argument)
    {
        ((delegate* unmanaged<nint, nint, void>)(game + 0x28B10))(dialog, argument);
        lock (sync)
        {
            // 관리 예외가 게임의 호출 경계를 넘어가지 않도록 여기에서만 처리한다.
            try
            {
                if (disposed)
                {
                    foreach (Panel remaining in panels.Values)
                        remaining.Release();
                    panels.Clear();
                    Detach();

                    return;
                }

                nint stack = game + 0x2E99210;
                long count = *(long*)(stack + 0x10);
                nint state = count == 0 ? 0 : *(nint*)(*(nint*)(stack + 0x20) + (nint)((count - 1) * 8));
                nint parent = state != 0 && *(nint*)state == game + 0x257E008 ? *(nint*)(state + 0x18) : 0;
                bool active = parent != 0 && *(nint*)parent == game + 0x25BFBF0;
                panels.TryGetValue(dialog, out Panel? panel);

                if (!active)
                {
                    panel?.Deactivate();
                    return;
                }

                nint mouse = ((delegate* unmanaged<nint>)(game + 0xD4D40))();
                int x = *(int*)(mouse + 0x48), y = *(int*)(mouse + 0x4C);
                if (panel == null)
                {
                    nint config = *(nint*)(dialog + 0x290);
                    nint footer = *(nint*)(dialog + 0x258);
                    if (config == 0 || *(int*)(config + 0x20) is not (1 or 2)
                        || footer == 0 || *(nint*)(footer + 0xA0) == 0)
                        return;

                    panels.Add(dialog, panel = new Panel(game, footer));
                }

                bool down = (GetAsyncKeyState(1) & 0x8000) != 0;
                if (down && !mouseWasDown && panel.ToggleContains(x, y))
                {
                    previewEnabled = !previewEnabled;
                    if (!previewEnabled)
                        panel.Hide();
                }

                mouseWasDown = down;
                panel.ShowToggle(previewEnabled);
                if (!previewEnabled)
                    return;

                panel.RestoreDisplay();
                // 비교 영역으로 옮기는 동안에는 마지막으로 가리킨 후보를 유지한다.
                bool navigating = (GetAsyncKeyState(0x26) & 0x8000) != 0 || (GetAsyncKeyState(0x28) & 0x8000) != 0
                    || (GetAsyncKeyState(0x21) & 0x8000) != 0 || (GetAsyncKeyState(0x22) & 0x8000) != 0
                    || (GetAsyncKeyState(0x24) & 0x8000) != 0 || (GetAsyncKeyState(0x23) & 0x8000) != 0;
                if (!panel.Contains(x, y) || navigating)
                {
                    var (changed, frame) = refresh(dialog, !panel.Shown);
                    if (changed)
                    {
                        if (frame == null || frame.Dialog != dialog)
                        {
                            panel.Hide();
                            return;
                        }

                        panel.Draw(frame);
                    }
                }

                panel.Hover(x, y);
            }
            catch (Exception error)
            {
                Console.Error.WriteLine($"출진 편성 미리보기 표시 오류 {error}");
                File.AppendAllText(Path.Combine(Path.GetTempPath(), "s8-sortie-preview-error.log"),
                    $"{DateTime.Now:O} {error}\n");
                disposed = true;
            }
        }
    }

    private nint Destroy(nint dialog, uint flags)
    {
        lock (sync)
        {
            if (panels.Remove(dialog, out Panel? panel))
                panel.Release();
            nint result = ((delegate* unmanaged<nint, uint, nint>)(game + 0x34D00))(dialog, flags);
            if (disposed && panels.Count == 0)
                Detach();

            return result;
        }
    }

    private void HideDialog(nint dialog)
    {
        lock (sync)
            if (panels.TryGetValue(dialog, out Panel? panel))
                panel.Deactivate();
        ((delegate* unmanaged<nint, void>)(game + 0x28900))(dialog);
    }

    [DllImport("user32")] private static extern short GetAsyncKeyState(int key);

    public void Dispose()
    {
        lock (sync)
        {
            disposed = true;
            // 살아 있는 화면은 다음 게임 갱신에서 그림을 숨긴 뒤 연결을 해제한다.
            if (panels.Count == 0)
                Detach();
        }
    }

    private void Detach()
    {
        patches.Remove();
        if (lifetime.IsAllocated)
            lifetime.Free();
    }

    private sealed class Panel
    {
        private const int Left = 960, Top = 287, Width = 710, Bottom = 937;
        private const int ChipWidth = 104, ColumnStep = 344;
        
        private readonly nint game, footer, root;
        private readonly int originalLayer;
        private readonly List<nint> nodes = [];
        private readonly nint heading, tooltip, toggle, tooltipName;
        private readonly nint[] tooltipBadges = new nint[3];
        private readonly nint[] titles = new nint[2];
        private readonly nint[] troopLabels = new nint[2];
        private readonly nint[,] deltaLabels = new nint[2, 4], deltaValues = new nint[2, 4];
        private static readonly string[] StatNames = ["공격", "방어", "무력", "지력"];
        private readonly NativeFormationWidgets[] widgets;
        private readonly nint[] sections = new nint[6], arrows = new nint[96];
        private readonly Cell[] cells = new Cell[36];
        private readonly nint[] traitImages = new nint[36];
        private int usedCells;
        private bool shown;
        private bool? toggleState;
        internal bool Shown => shown;
        private Cell? hovered;
        private BorrowedPane? backing, background, titleBackground, tooltipBackground;
        private readonly nint[] dividers = new nint[4];
        private readonly List<BorrowedPane> sectionPapers = [];

        internal Panel(nint game, nint footer)
        {
            this.game = game;
            this.footer = footer;
            root = *(nint*)(footer + 0xA0);
            originalLayer = *(int*)(footer + 0x14);

            int control = *(int*)(footer + 0x150);
            nint group = footer + 0x140;
            nint manager = ((delegate* unmanaged<nint>)(game + 0x14ED0))();
            nint allocator = *(nint*)(manager + 0x28);
            nint methods = *(nint*)allocator;
            ulong* tag = stackalloc ulong[] { 0x37, 0 };

            for (int offset = 0; offset <= 8; offset += 8)
            {
                int stride = offset == 0 ? 0x60 : 8;
                int oldSize = control * stride, newSize = (control + 1) * stride;
                nint previous = *(nint*)(group + offset);
                nint extended = ((delegate* unmanaged<nint, nuint, ulong*, nint>)(*(nint*)(methods + 0x28)))(
                    allocator, (nuint)newSize, tag);
                if (extended == 0)
                    throw new OutOfMemoryException("미리보기 버튼을 등록하지 못했습니다.");

                Buffer.MemoryCopy((void*)previous, (void*)extended, newSize, oldSize);
                new Span<byte>((void*)(extended + oldSize), stride).Clear();
                *(nint*)(group + offset) = extended;
                ((delegate* unmanaged<nint, nint, void>)(*(nint*)(methods + 0x58)))(allocator, previous);
            }

            *(int*)(group + 0x10) = control + 1;
            int buttonX = 1110 - (int)*(float*)(footer + 0x20);
            int buttonY = 987 - (int)*(float*)(footer + 0x24);
            nint pane = ((delegate* unmanaged<nint, int, int, int, int, nint>)(game + 0x1ED8200))(
                footer, buttonX, buttonY, 160, 30);
            toggle = ((delegate* unmanaged<nuint, nint>)(game + 0xEE70))(0x1E0);
            ((delegate* unmanaged<nint, void>)(game + 0x1694A10))(toggle);
            ((delegate* unmanaged<nint, int, int, int, int, nint, void>)(game + 0x16945C0))(
                toggle, buttonX, buttonY, 160, 30, footer);
            *(int*)(toggle + 0x88) = control;
            *(int*)(toggle + 0x8C) = 1;

            nint descriptor = *(nint*)group + control * 0x60;
            *(int*)descriptor = 14;
            *(int*)(descriptor + 4) = buttonX;
            *(int*)(descriptor + 8) = buttonY;
            *(int*)(descriptor + 12) = 160;
            *(int*)(descriptor + 16) = 30;
            *(ulong*)(descriptor + 24) = 0xFFFF;
            (*(nint**)(group + 8))[control] = pane;
            ((delegate* unmanaged<nint, int, nint, void>)(game + 0x1D16E10))(group, control, toggle);
            heading = Text(Left + 48, Top + 8, Width - 96, 33, 25, 2);
            ((delegate* unmanaged<nint, int, void>)(game + 0x1D167B0))(heading, 14);

            for (int column = 0; column < 2; column++)
            {
                titles[column] = Text(0, 0, 84, 22, 17);
                troopLabels[column] = Text(0, 0, 84, 22, 14);

                for (int stat = 0; stat < StatNames.Length; stat++)
                {
                    deltaLabels[column, stat] = Text(0, 0, 40, 20, 15);
                    deltaValues[column, stat] = Text(0, 0, 40, 20, 15, 4);
                }

                for (int i = 0; i < 3; i++)
                    sections[column * 3 + i] = Text(0, 0, 180, 24, 17);
            }

            for (int i = 0; i < traitImages.Length; i++)
                traitImages[i] = Image(0, 0, ChipWidth, 28, i < 18 ? 831 : 832);
            for (int i = 0; i < cells.Length; i++)
            {
                nint sign = Text(0, 0, 12, 20, 14);
                nint name = Text(0, 0, 69, 20, 13, 4);
                var color = (delegate* unmanaged<nint, int, void>)(game + 0x1D167B0);
                color(sign, 0x8F);
                color(name, 0x8F);
                cells[i] = new Cell(sign, name);
            }

            for (int i = 0; i < arrows.Length; i++)
                arrows[i] = Text(0, 0, 16, 20, 15, 2);
            for (int line = 0; line < dividers.Length; line++)
                dividers[line] =
                Image(0, 0, line < 3 ? Width - 32 : 2, line < 3 ? 2 : Bottom - Top, line < 3 ? 984 : 983);
            tooltip = Text(0, 0, Width - 48, 420, 20);
            for (int grade = 0; grade < tooltipBadges.Length; grade++)
                tooltipBadges[grade] = Image(0, 0, 130, 34, 830 + grade);
            tooltipName = Text(0, 0, 118, 26, 18, 2);
            widgets = [new(game, footer, originalLayer + 1), new(game, footer, originalLayer + 1)];
            ClearNodes();
        }

        internal bool Contains(int x, int y) => shown && x >= Left && x < Left + Width && y >= Top && y < Bottom;
        internal bool ToggleContains(int x, int y) =>
            toggleState.HasValue && x is >= 1110 and < 1270 && y is >= 987 and < 1017;

        internal void ShowToggle(bool enabled)
        {
            toggleState = enabled;
            fixed (char* label = enabled ? "미리보기 켜짐" : "미리보기 꺼짐")
                ((delegate* unmanaged<nint, char*, void>)(*(nint*)(*(nint*)toggle + 0x298)))(toggle, label);
            ((delegate* unmanaged<nint, byte, void>)(*(nint*)(*(nint*)toggle + 0x108)))(toggle, 1);
        }

        internal void RestoreDisplay()
        {
            if (shown && *(int*)(footer + 0x14) != originalLayer + 1)
                Hide();
        }

        internal void Deactivate()
        {
            Hide();
            ((delegate* unmanaged<nint, byte, void>)(*(nint*)(*(nint*)toggle + 0x108)))(toggle, 0);
            toggleState = null;
        }

        internal void Draw(PreviewFrame frame)
        {
            if (!shown)
            {
                nint* panes = *(nint**)(frame.Detail + 0x148);
                int paneCount = *(int*)(frame.Detail + 0x150);
                if (panes == null || paneCount <= 158 || panes[2] == 0 || panes[86] == 0 || panes[133] == 0
                    || panes[158] == 0)
                    return;

                backing = new BorrowedPane(panes[158]);
                PlacePaper(backing, heading, Left, Top, Width, Bottom - Top);
                background = new BorrowedPane(panes[2]);
                PlacePaper(background, heading, Left, Top, Width, Bottom - Top);
                titleBackground = new BorrowedPane(panes[86]);
                PlacePaper(titleBackground, heading, Left, Top, Width, 39);

                foreach (int id in new[] { 110, 114, 118, 126 })
                {
                    if (panes[id] == 0)
                        continue;

                    var sectionPaper = new BorrowedPane(panes[id]);
                    sectionPapers.Add(sectionPaper);
                    PlacePaper(sectionPaper, heading, Left + 8, Top + 43, Width - 16, 100);
                }

                tooltipBackground = new BorrowedPane(panes[133]);
                PlacePaper(tooltipBackground, tooltip, Left + 8, Top, Width - 16, 100);
                SetLayer(originalLayer + 1);
                shown = true;
            }

            ClearNodes();
            Visible(backing!.Node, true);
            Visible(background!.Node, true);
            Visible(titleBackground!.Node, true);
            Label(heading, frame.Candidate + "  편성 미리보기");
            usedCells = 0;

            int added = 0, removed = 18;
            int count = frame.Options.Count;
            int width = count == 1 ? Width - 32 : ColumnStep - 14;
            int top = Top + 49, arrow = 0;
            int across = width / (ChipWidth + 4);
            int columns = width / 109;
            FormationResult before = frame.Current;
            Span<int> tacticCounts = stackalloc int[count];
            Span<int> skillCounts = stackalloc int[count];
            Span<int> traitCounts = stackalloc int[count];
            int tacticRows = 0, skillRows = 0, traitRows = 0;

            for (int column = 0; column < count; column++)
            {
                FormationResult after = frame.Options[column].Result;
                tacticCounts[column] = before.Tactics.Where((rank, index) => rank != after.Tactics[index]).Count();
                skillCounts[column] = before.Skills.Where((rank, index) =>
                    SortiePreviewMod.Skills[index].Length != 0 && rank != after.Skills[index]).Count();
                int addedCount = after.Traits.Keys.Count(id => !before.Traits.ContainsKey(id));
                int removedCount = before.Traits.Keys.Count(id => !after.Traits.ContainsKey(id));
                traitCounts[column] = addedCount + removedCount;
                tacticRows = Math.Max(tacticRows, (tacticCounts[column] + columns - 1) / columns);
                skillRows = Math.Max(skillRows, (skillCounts[column] + columns - 1) / columns);
                traitRows = Math.Max(traitRows, (traitCounts[column] + across - 1) / across);
            }

            const int SectionHeight = 42, TraitPitch = 30;
            int tacticsTop = top + 143;
            int pitch = Math.Min(31, (Bottom - tacticsTop - 3 * SectionHeight - traitRows * TraitPitch - 10)
                / Math.Max(1, tacticRows + skillRows));
            int skillsTop = tacticsTop + SectionHeight + tacticRows * pitch;
            int traitsTop = skillsTop + SectionHeight + skillRows * pitch;
            int contentBottom = traitsTop + SectionHeight + traitRows * TraitPitch;
            int[] boxTops = [Top + 43, tacticsTop - 4, skillsTop - 4, traitsTop - 4];
            int[] boxBottoms = [tacticsTop - 8, skillsTop - 8, traitsTop - 8, contentBottom];

            for (int section = 0; section < sectionPapers.Count; section++)
            {
                BorrowedPane sectionPaper = sectionPapers[section];
                PlacePaper(sectionPaper, heading, Left + 8, boxTops[section], Width - 16,
                    boxBottoms[section] - boxTops[section]);
                Visible(sectionPaper.Node, true);
            }

            int[] boundaries = [tacticsTop, skillsTop, traitsTop];
            for (int line = 0; line < dividers.Length; line++)
            {
                nint divider = dividers[line];
                if (line < 3)
                    Position(divider, Left + 16, boundaries[line] + 20);
                else
                {
                    Position(divider, Left + ColumnStep + 6, Top + 45);
                    Scale(divider, 1, (double)(contentBottom - Top - 45) / *(short*)(divider + 0xF2));
                }

                Visible(divider, line < 3 || count == 2);
            }

            if (count == 1)
                widgets[1].Hide();

            for (int column = 0; column < count; column++)
            {
                PreviewOption option = frame.Options[column];
                FormationResult after = option.Result;
                int x = Left + 16 + column * ColumnStep;
                int groupLeft = x + (width - 326) / 2;
                int cardLeft = groupLeft + 161, cardTop = top + 25;
                Position(titles[column], cardLeft, cardTop);
                Label(titles[column], option.Title);
                Position(troopLabels[column], cardLeft, cardTop + 25);
                Label(troopLabels[column], $"병사 {after.Troops:N0}");

                for (int stat = 0; stat < StatNames.Length; stat++)
                {
                    int row = cardTop + stat * 21;
                    Position(deltaLabels[column, stat], cardLeft + 84, row);
                    Label(deltaLabels[column, stat], StatNames[stat]);
                    Position(deltaValues[column, stat], cardLeft + 124, row);
                    Label(deltaValues[column, stat], (after.Stats[stat] - before.Stats[stat]).ToString("+0;-0;0"));
                }

                NativeFormationWidgets view = widgets[column];
                view.DrawChart(after, *(nint*)(frame.Detail + 0x558), tooltipBackground!.Node, groupLeft, top);
                view.ClearRanks();

                int section = column * 3;
                int traits = 0;
                RankSection("전법", SortiePreviewMod.Tactics, before.Tactics, after.Tactics, tacticCounts[column],
                    false, sections[section], tacticsTop);
                RankSection("특기", SortiePreviewMod.Skills, before.Skills, after.Skills, skillCounts[column], true,
                    sections[section + 1], skillsTop);
                Position(sections[section + 2], x, traitsTop);
                Label(sections[section + 2], traitCounts[column] == 0 ? "기재  변화 없음" : "기재");

                void RankSection(string title, string[] names, byte[] oldRanks, byte[] newRanks, int changed,
                    bool skill, nint label, int y)
                {
                    Position(label, x, y);
                    Label(label, changed == 0 ? title + "  변화 없음" : title);
                    y += 27;
                    int tile = 0;

                    for (int i = 0; i < names.Length; i++)
                    {
                        if (names[i].Length == 0 || oldRanks[i] == newRanks[i])
                            continue;

                        int left = x + tile % columns * (width / columns), row = y + tile / columns * pitch;
                        bool special = skill ? i is 5 or 6 or 12 : i % 5 == 4;
                        double scale = Math.Min(0.52, (pitch - 1) / 54.0);
                        view.DrawRankPair(skill ? 35 + i : i, tooltipBackground!.Node, skill, special,
                            names[i], oldRanks[i], newRanks[i], left, row, scale);

                        int arrowLeft = left + (int)Math.Round((72 * scale + 58 - 16) / 2);
                        Position(arrows[arrow], arrowLeft, row + Math.Max(0, (pitch - 18) / 2));
                        Label(arrows[arrow++], "→");
                        tile++;
                    }
                }

                foreach (var (id, name) in after.Traits)
                    if (!before.Traits.ContainsKey(id))
                        Trait(name, after.Descriptions[id], after.TraitGrades[id], true);
                foreach (var (id, name) in before.Traits)
                    if (!after.Traits.ContainsKey(id))
                        Trait(name, before.Descriptions[id], before.TraitGrades[id], false);

                void Trait(string name, string description, ushort grade, bool gain)
                {
                    int slot = usedCells++;
                    Cell cell = cells[slot];
                    cell.X = x + traits % across * (ChipWidth + 4);
                    cell.Y = traitsTop + 27 + (traits / across) * TraitPitch;
                    cell.Height = 28;
                    traits++;
                    cell.Title = name;
                    cell.Grade = grade;
                    cell.Description = description;

                    nint image = traitImages[gain ? added++ : removed++];
                    Position(image, cell.X, cell.Y);
                    Visible(image, true);
                    Position(cell.Sign, cell.X + 16, cell.Y + 6);
                    Position(cell.Name, cell.X + ChipWidth - 16 - 69, cell.Y + 6);
                    Label(cell.Sign, gain ? "+" : "-");
                    Label(cell.Name, name);
                }
            }
        }

        internal void Hover(int x, int y)
        {
            Cell? hit = null;
            if (shown)
                for (int i = 0; i < usedCells; i++)
                {
                    Cell cell = cells[i];
                    if (cell.Description != null && x >= cell.X && x < cell.X + ChipWidth && y >= cell.Y
                        && y < cell.Y + cell.Height)
                    {
                        hit = cell;
                        break;
                    }
                }

            if (hit == hovered)
                return;

            hovered = hit;
            foreach (nint badge in tooltipBadges)
                Visible(badge, false);
            Visible(tooltipBackground!.Node, hit != null);
            if (hit == null)
            {
                Visible(tooltip, false);
                Visible(tooltipName, false);
            }
            else
            {
                var wrapped = new StringBuilder();
                int width = 0, lines = 1;

                foreach (char character in hit.Description!)
                {
                    if (character == '\r')
                        continue;

                    int advance = character < 128 ? 1 : 2;
                    if (character != '\n' && width + advance > 64)
                    {
                        wrapped.Append('\n');
                        width = 0;
                        lines++;
                    }

                    wrapped.Append(character);
                    width = character == '\n' ? 0 : width + advance;
                    if (character == '\n')
                        lines++;
                }

                int height = Math.Clamp(lines * 24 + 65, 100, 474);
                int top = hit.Y + hit.Height + 8;
                if (top + height > Bottom)
                    top = Math.Max(Top, hit.Y - height - 8);
                PlacePaper(tooltipBackground, tooltip, Left + 8, top, Width - 16, height);

                nint tooltipBadge = tooltipBadges[hit.Grade - 1];
                Position(tooltipBadge, Left + 22, top + 8);
                Visible(tooltipBadge, true);
                Position(tooltipName, Left + 28, top + 13);
                ((delegate* unmanaged<nint, int, void>)(game + 0x1D167B0))(
                    tooltipName, hit.Grade switch { 1 => 0x85, 2 => 0x8F, _ => 0x90 });
                Label(tooltipName, hit.Title);
                Position(tooltip, Left + 22, top + 48);
                Label(tooltip, wrapped.ToString());
            }
        }

        internal void Hide()
        {
            if (backing == null)
                return;

            ClearNodes();
            if (tooltipBackground != null)
                Restore(tooltipBackground);
            for (int section = sectionPapers.Count - 1; section >= 0; section--)
                Restore(sectionPapers[section]);
            sectionPapers.Clear();
            if (titleBackground != null)
                Restore(titleBackground);
            if (background != null)
                Restore(background);
            Restore(backing);
            foreach (NativeFormationWidgets widget in widgets)
                widget.Hide();
            backing = background = titleBackground = tooltipBackground = null;
            if (*(int*)(footer + 0x14) != originalLayer)
                SetLayer(originalLayer);
            shown = false;
        }

        internal void Release()
        {
            Deactivate();
            foreach (NativeFormationWidgets widget in widgets)
                widget.Release();
        }

        private void ClearNodes()
        {
            foreach (nint node in nodes)
                Visible(node, false);
            if (tooltipBackground != null)
                Visible(tooltipBackground.Node, false);
            hovered = null;
        }

        private void SetLayer(int layer)
        {
            ((delegate* unmanaged<nint, void>)(game + 0x1EDF9E0))(footer);
            ((delegate* unmanaged<nint, int, void>)(*(nint*)(*(nint*)footer + 0x80)))(footer, layer);
            ((delegate* unmanaged<nint, void>)(game + 0x1EDF240))(footer);
        }

        private void PlacePaper(BorrowedPane pane, nint before, int x, int y, int width, int height)
        {
            if (*(nint*)(pane.Node + 0xD0) != root)
            {
                int index = Children(root).IndexOf(before);
                if (index < 0)
                    throw new InvalidOperationException("출진 미리보기의 그림 순서를 찾을 수 없습니다.");

                ((delegate* unmanaged<nint, nint, byte, void>)(game + 0xAA9690))(root, pane.Node, 1);
                InsertLast(Children(root), index);
            }

            Scale(pane.Node, (double)width / *(short*)(pane.Node + 0xF0), (double)height / *(short*)(pane.Node + 0xF2));
            Position(pane.Node, x, y);
        }

        private void Restore(BorrowedPane pane)
        {
            if (*(nint*)(pane.Node + 0xD0) != root)
                return;

            ((delegate* unmanaged<nint, nint, byte, void>)(game + 0xAA9690))(pane.Parent, pane.Node, 1);
            Span<nint> children = Children(pane.Parent);
            InsertLast(children, Math.Min(pane.Index, children.Length - 1));
            Scale(pane.Node, pane.XScale, pane.YScale);
            ((delegate* unmanaged<nint, float, float, void>)(game + 0x1D12640))(pane.Node, pane.X, pane.Y);
            Visible(pane.Node, pane.WasVisible);
        }

        private void Scale(nint node, double x, double y)
        {
            var property = (delegate* unmanaged<nint, int, double, void>)(game + 0xAAB2E0);
            property(node, 6, x);
            property(node, 7, y);
        }

        private static Span<nint> Children(nint parent) => new(*(void**)(parent + 0x48), *(int*)(parent + 0x38));

        private static void InsertLast(Span<nint> children, int index)
        {
            nint node = children[^1];
            children[index..^1].CopyTo(children[(index + 1)..]);
            children[index] = node;
        }

        private sealed class BorrowedPane
        {
            internal readonly nint Node, Parent;
            internal readonly int Index, X, Y;
            internal readonly float XScale, YScale;
            internal readonly bool WasVisible;

            internal BorrowedPane(nint node)
            {
                Node = node;
                Parent = *(nint*)(node + 0xD0);
                Index = Parent == 0 ? -1 : Children(Parent).IndexOf(node);
                if (Index < 0)
                    throw new InvalidOperationException("출진 상세의 배경 위치를 찾을 수 없습니다.");

                ulong position = ((delegate* unmanaged<nint, ulong>)(GameCode.ModuleBase + 0x1D16250))(node);
                X = (int)position;
                Y = (int)(position >> 32);
                XScale = *(float*)(node + 0xF4);
                YScale = *(float*)(node + 0xF8);
                WasVisible = (*(uint*)(node + 0x104) & 0x40) == 0;
            }
        }

        private void Reserve()
        {
            nint vector = *(nint*)(*(nint*)(footer + 0x98) + 0x10) + 0x18;
            nint methods = *(nint*)vector;
            ulong count = ((delegate* unmanaged<nint, ulong>)(*(nint*)(methods + 0x18)))(vector);
            ((delegate* unmanaged<nint, ulong, void>)(*(nint*)(methods + 0x60)))(vector, count + 1);
        }

        private nint Image(int x, int y, int width, int height, int resource)
        {
            Reserve();
            nint node = ((delegate* unmanaged<nint, int, int, int, int, int, nint>)(game + 0x1ED5570))(
                footer, x - (int)*(float*)(footer + 0x20), y - (int)*(float*)(footer + 0x24), width, height, resource);
            nodes.Add(node);
            if ((*(uint*)(node + 0x104) & 0x40) != 0)
                Apply(node, resource);

            return node;
        }

        private void Apply(nint node, int resource) =>
            ((delegate* unmanaged<nint, int, nint, int, int, int, byte, void>)(game + 0x1D122D0))(
                node, resource, footer, 1, 1, 0, 1);

        private nint Text(int x, int y, int width, int height, int size, ulong alignment = 1)
        {
            Reserve();
            nint node;
            fixed (char* empty = "")
                node = ((delegate* unmanaged<nint, int, int, int, int, char*, nint>)(game + 0x1EDAB20))(
                    footer, x - (int)*(float*)(footer + 0x20), y - (int)*(float*)(footer + 0x24), width, height, empty);
            nodes.Add(node);
            ((delegate* unmanaged<nint, ulong, void>)(game + 0x1D13550))(node, ((ulong)size << 25) | alignment);
            ((delegate* unmanaged<nint, int, void>)(game + 0x1D167B0))(node, 1);

            return node;
        }

        private void Label(nint node, string value)
        {
            fixed (char* text = value)
                ((delegate* unmanaged<nint, char*, void>)(game + 0x1D154E0))(node, text);
            Visible(node, true);
        }

        private void Visible(nint node, bool visible) =>
            ((delegate* unmanaged<nint, byte, void>)(game + 0x1D15BC0))(node, visible ? (byte)1 : (byte)0);

        private void Position(nint node, int x, int y) =>
            ((delegate* unmanaged<nint, float, float, void>)(game + 0x1D12640))(
                node, x - *(float*)(footer + 0x20), y - *(float*)(footer + 0x24));

        private sealed class Cell(nint sign, nint name)
        {
            internal readonly nint Sign = sign, Name = name;
            internal string Title = "";
            internal ushort Grade;
            internal int X, Y, Height;
            internal string? Description;
        }
    }
}
