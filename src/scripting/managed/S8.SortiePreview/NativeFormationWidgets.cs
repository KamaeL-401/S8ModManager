namespace S8.SortiePreview;

internal sealed unsafe class NativeFormationWidgets(nint game, nint owner, int layer)
{
    private readonly nint[] badges = new nint[96];
    private nint chart;
    private readonly HashSet<nint> shown = [];

    internal void DrawChart(FormationResult formation, nint context, nint overlay, int left, int top)
    {
        if (chart == 0)
        {
            chart = Allocate(0x318);
            new Span<byte>((void*)chart, 0x318).Clear();
            ((delegate* unmanaged<nint, nint>)(game + 0x10590))(chart);
            ((delegate* unmanaged<nint, int, int, nint, int, void>)(game + 0x1DEC860))(chart, 0, 0, owner, 0);
            if (*(nint*)(chart + 0xA0) == 0)
                throw new InvalidOperationException("부대 능력 도표를 불러오지 못했습니다.");
        }

        if (formation.Troops > 0)
        {
            fixed (byte* draft = formation.Draft)
                ((delegate* unmanaged<nint, byte*, nint, byte, byte, void>)(game + 0x1DECB40))(
                    chart, draft, context, 0, 0);
            Place(chart, overlay, left, top, 0.88);
        }
        else if (shown.Remove(chart))
            HideWidget(chart);
    }

    internal void DrawRankPair(int index, nint overlay, bool skill, bool special, string name, byte before, byte after,
        int x, int y, double scale)
    {
        int slot = index * 2;
        Badge(slot, overlay, skill, special, name, before, x, y, scale);
        Badge(slot + 1, overlay, skill, special, name, after, x + 58, y, scale);
    }

    internal void ClearRanks()
    {
        foreach (nint badge in badges)
            if (shown.Remove(badge))
                HideWidget(badge);
    }

    private void Badge(int index, nint overlay, bool skill, bool special, string name, byte rank, int x, int y,
        double scale)
    {
        nint widget = badges[index];
        if (widget == 0)
        {
            widget = badges[index] = Allocate(skill ? 0x1B8 : 0x1B0);
            new Span<byte>((void*)widget, skill ? 0x1B8 : 0x1B0).Clear();
            ((delegate* unmanaged<nint, nint>)(game + 0x1EDE250))(widget);
            *(nint*)widget = game + (skill ? 0x25EE000 : 0x25E18C8);
            *(int*)(widget + 0x1A8) = -1;
            ((delegate* unmanaged<nint, int, int, int, int, nint, byte, byte, byte, void>)(
                *(nint*)(*(nint*)widget + 0x240)))(widget, skill ? 3 : 1, 146, 3, 72, owner, 0, 0, 0);

            nint* panes = *(nint**)(widget + 0x148);
            if (*(int*)(widget + 0x150) < 7 || *(nint*)(widget + 0xA0) == 0 || panes == null || panes[2] == 0)
                throw new InvalidOperationException("전법이나 특기 그림을 불러오지 못했습니다.");
        }

        *(byte*)(widget + 0x1A5) = special ? (byte)1 : (byte)0;
        ((delegate* unmanaged<nint, int, void>)(game + 0x161BC30))(widget, rank);
        ((delegate* unmanaged<nint, int, void>)(game + 0x162EFA0))(widget, rank == 0 ? 6 : skill ? 4 : 9);
        fixed (char* text = name)
            ((delegate* unmanaged<nint, char*, void>)(game + 0x1D154E0))((*(nint**)(widget + 0x148))[2], text);
        Place(widget, overlay, x, y, scale);
    }

    private nint Allocate(int size)
    {
        nint manager = ((delegate* unmanaged<nint>)(game + 0x14ED0))();
        nint heap = *(nint*)(manager + 0x118);
        ulong* tag = stackalloc ulong[] { 0x35, 0 };
        nint layout = ((delegate* unmanaged<nint, nuint, ulong*, nint>)(*(nint*)(*(nint*)heap + 0x28)))(
            heap, (nuint)size, tag);
        if (layout == 0)
            throw new OutOfMemoryException("출진 상세 표시 요소를 만들 수 없습니다.");

        return layout;
    }

    private void Place(nint widget, nint overlay, int x, int y, double scale)
    {
        nint node = *(nint*)(widget + 0xA0);
        nint root = *(nint*)(owner + 0xA0);
        if (*(nint*)(node + 0xD0) != root)
        {
            ((delegate* unmanaged<nint, nint, byte, void>)(game + 0xAA9690))(root, node, 1);
            Span<nint> children = new(*(void**)(root + 0x48), *(int*)(root + 0x38));
            int index = children.IndexOf(overlay);
            if (index >= 0)
            {
                children[index..^1].CopyTo(children[(index + 1)..]);
                children[index] = node;
            }
        }

        var resize = (delegate* unmanaged<nint, int, double, void>)(game + 0xAAB2E0);
        resize(node, 6, scale);
        resize(node, 7, scale);
        ((delegate* unmanaged<nint, float, float, void>)(game + 0x1D12640))(
            node, x - *(float*)(owner + 0x20), y - *(float*)(owner + 0x24));

        if (shown.Add(widget))
        {
            ((delegate* unmanaged<nint, int, void>)(*(nint*)(*(nint*)widget + 0x80)))(widget, layer);
            ((delegate* unmanaged<nint, void>)(game + 0x1EDF240))(widget);
        }
        ((delegate* unmanaged<nint, byte, void>)(game + 0x1D15BC0))(node, 1);
    }

    private void HideWidget(nint widget)
    {
        ((delegate* unmanaged<nint, byte, void>)(game + 0x1D15BC0))(*(nint*)(widget + 0xA0), 0);
        ((delegate* unmanaged<nint, void>)(game + 0x1EDF9E0))(widget);
    }

    internal void Hide()
    {
        foreach (nint widget in shown)
            HideWidget(widget);
        shown.Clear();
    }

    internal void Release()
    {
        Hide();
        foreach (nint badge in badges)
            if (badge != 0)
                ((delegate* unmanaged<nint, uint, nint>)(*(nint*)(*(nint*)badge)))(badge, 1);
        if (chart != 0)
            ((delegate* unmanaged<nint, uint, nint>)(*(nint*)(*(nint*)chart)))(chart, 1);
    }
}
