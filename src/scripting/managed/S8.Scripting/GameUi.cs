using System.Runtime.InteropServices;

namespace S8.Scripting;

public readonly record struct ForceDetailsRow(string Kind, string Name, string Source, string Effect, string Duration);

public static unsafe class ForceDetailsTab
{
    public const int RowsPerPage = 8;
    public static void Register(string label)
    {
        fixed (char* data = label)
            Native.Call(Operation.RegisterForceDetailsTab, data: data, bytes: (uint)(label.Length * sizeof(char)));
    }

    public static void Unregister() => Native.Call(Operation.RegisterForceDetailsTab);

    // Attach to a visible row after ShowPage. The card may be absent without disabling the map.
    public static void SetRowPreview(int row, ReadOnlySpan<byte> card, IReadOnlyList<ushort> cities)
    {
        if ((uint)row >= RowsPerPage)
            throw new ArgumentOutOfRangeException(nameof(row));
        int size = checked(card.Length + cities.Count);
        byte[] payload = System.Buffers.ArrayPool<byte>.Shared.Rent(size);
        try
        {
            card.CopyTo(payload);
            for (int i = 0; i < cities.Count; ++i)
                payload[card.Length + i] = checked((byte)cities[i]);
            fixed (byte* data = payload)
                Native.Call(Operation.SetForceDetailsPreview, (ulong)row, cities.Count, data, (uint)size);
        }
        finally
        {
            System.Buffers.ArrayPool<byte>.Shared.Return(payload);
        }
    }

    // 960 x 960 atlas coordinates, shared by every row of this page.
    public static void SetMap(byte[] atlas, byte[] ring, byte[] caption, int captionX, int captionY)
    {
        static void Image(ulong slot, byte[] image, long position = 0)
        {
            fixed (byte* data = image)
                Native.Call(Operation.SetForceDetailsMap, slot, position, data, (uint)image.Length);
        }
        Image(0, atlas);
        Image(1, ring);
        Image(2, caption, (uint)captionX | ((long)captionY << 16));
    }

    public static void SetMapCity(ushort id, string name, int x, int y)
    {
        fixed (char* data = name)
            Native.Call(Operation.SetForceDetailsMap, 2UL + id, (uint)x | ((long)y << 16), data, (uint)(name.Length * sizeof(char)));
    }

    // Reply to ForceDetailsRequested (owner = page, value = force ID).
    public static void ShowPage(string heading, string emptyMessage, IReadOnlyList<ForceDetailsRow> rows, int pages)
    {
        if (rows.Count > RowsPerPage)
            throw new ArgumentOutOfRangeException(nameof(rows));
        var fields = new List<string> { heading, emptyMessage };
        foreach (var row in rows)
            fields.AddRange([row.Kind, row.Name, row.Source, row.Effect, row.Duration]);
        string text = string.Join('\0', fields);
        fixed (char* data = text)
            Native.Call(Operation.SetForceDetailsPage, argument: pages, data: data, bytes: (uint)(text.Length * sizeof(char)));
    }
}

public enum OfficerInfoTab { Basic, Skills, Reputation, Family, Relations, Biography }

public enum TextPlace
{
    TopLeft = 1, Top = 2, TopRight = 4, Left = 8, Center = 0x10, Right = 0x20, BottomLeft = 0x40, Bottom = 0x80,
    BottomRight = 0x100
}

public static unsafe class OfficerDetailsTab
{
    // Owner is the registration id. Value carries the officer in the low word and the action in the high word.
    public static int RegisterOverlay(OfficerInfoTab tab)
    {
        int id = Native.NewUiId();
        Native.Call(Operation.RegisterOfficerOverlay, (ulong)id, (int)tab + 1);
        return id;
    }

    public static void UnregisterOverlay(int id) => Native.Call(Operation.RegisterOfficerOverlay, (ulong)id);
    public static ushort OverlayOfficer(int value) => unchecked((ushort)value);
    public static int OverlayAction(int value) => value >>> 16;

    public const int ButtonSlots = 12;
    public const int ButtonHeight = 48;
    public const int MinimumButtonWidth = 60;

    // One tab per mod. OfficerDetailsRequested and OfficerDetailsClicked reach only the mod that registered it.
    public static void Register(string label)
    {
        fixed (char* data = label)
            Native.Call(Operation.RegisterOfficerDetailsTab, argument: 1, data: data, bytes: (uint)(label.Length * sizeof(char)));
    }

    public static void Unregister() => Native.Call(Operation.RegisterOfficerDetailsTab);

    // One row per mod under 지휘 on the basic tab, in the 지휘 row's font; two mods at most. Answer
    // ScriptEvent.OfficerBasicRowRequested (value = officer ID) with SetBasicRow.
    public static void RegisterBasicRow(string label)
    {
        fixed (char* data = label)
            Native.Call(Operation.RegisterOfficerBasicRow, data: data, bytes: (uint)(label.Length * sizeof(char)));
    }

    public static void UnregisterBasicRow() => Native.Call(Operation.RegisterOfficerBasicRow);

    // An empty value hides the row for that officer.
    public static void SetBasicRow(string value)
    {
        fixed (char* data = value)
            Native.Call(Operation.SetOfficerBasicRow, data: data, bytes: (uint)(value.Length * sizeof(char)));
    }

    // Each section is "heading\ncontent"; an empty string hides the section.
    public static void Show(string first, string second, string third, string fourth) =>
        Show(first, second, third, fourth, "");

    public static void Show(string first, string second, string third, string fourth, string fifth)
    {
        string text = $"{first}\0{second}\0{third}\0{fourth}\0";
        if (fifth.Length != 0)
            text += fifth + "\0";
        fixed (char* data = text)
            Native.Call(Operation.SetOfficerDetails, data: data, bytes: (uint)(text.Length * sizeof(char)));
    }

    // Call while answering OfficerDetailsRequested. A press raises ScriptEvent.OfficerDetailsClicked
    // (owner = slot, value = officer ID), then the tab is asked for its contents again.
    public static void ShowButton(int slot, string label, bool enabled = true) =>
        ShowButton(slot, label, enabled ? 1 : 0);

    // Puts the button anywhere on the 1920x1080 screen. The position may change on every call; the width stays
    // as it was when the slot was first shown in the open dialog.
    public static void ShowButton(int slot, string label, int x, int y, int width = 180, bool enabled = true)
    {
        if (groupHidden)
            return;

        x += groupX;
        y += groupY;
        ArgumentOutOfRangeException.ThrowIfLessThan(width, MinimumButtonWidth);
        ArgumentOutOfRangeException.ThrowIfGreaterThan(width, 1920);
        ArgumentOutOfRangeException.ThrowIfNegative(x);
        ArgumentOutOfRangeException.ThrowIfGreaterThan(x, 1920 - width);
        ArgumentOutOfRangeException.ThrowIfNegative(y);
        ArgumentOutOfRangeException.ThrowIfGreaterThan(y, 1080 - ButtonHeight);
        ShowButton(slot, label, (long)width << 48 | (long)y << 32 | (long)x << 16 | (enabled ? 1L : 0L));
    }

    private static void ShowButton(int slot, string label, long argument)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(slot);
        ArgumentOutOfRangeException.ThrowIfGreaterThanOrEqual(slot, ButtonSlots);
        ArgumentException.ThrowIfNullOrEmpty(label);
        fixed (char* data = label)
            Native.Call(Operation.SetOfficerDetailsButton, (ulong)slot, argument, data,
                (uint)(label.Length * sizeof(char)));
    }

    // Lets the game's relation tab page through the spouses that do not fit in its slots. Off until a mod
    // asks for it, and on while any mod wants it. The palette is the game's text colour number (0 is white);
    // the last mod to turn the pages on chooses it.
    public static void SetSpousePages(bool enabled, int palette = 0)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(palette);
        ArgumentOutOfRangeException.ThrowIfGreaterThan(palette, 255);
        Native.Call(Operation.SetSpousePages, (ulong)palette, enabled ? 1 : 0);
    }

    // Free layout. Call these while answering OfficerDetailsRequested; what was drawn before is gone by then, and
    // sections and badges that are not shown again stay hidden. Coordinates are on the 1920x1080 screen. Section
    // backgrounds lie at the bottom, then pictures, then texts; within each, a later call lies on top.
    // An action (ButtonSlots to 255) makes the place clickable: OfficerDetailsClicked comes with it as owner,
    // then the tab is asked for its contents again.

    // The game's section background, with its heading band when there is a heading. At most 24.
    public static void ShowPanel(int x, int y, int width, int height, string heading = "")
    {
        const int band = 40;
        if (heading.Length == 0)
        {
            Draw(DrawingLayer.Background, x, y, width, height);
            return;
        }

        ArgumentOutOfRangeException.ThrowIfLessThanOrEqual(height, band);
        ArgumentOutOfRangeException.ThrowIfLessThanOrEqual(width, 60);
        Draw(DrawingLayer.Background, x, y + band, width, height - band);
        Draw(DrawingLayer.Band, x, y, width, band);
        ShowText(heading, x + 44, y, width - 60, band, 28, 0, TextPlace.Left);
    }

    // A G1T picture stretched to the given size; at most 48. False when the game could not load it.
    public static bool ShowImage(ReadOnlySpan<byte> image, int x, int y, int width, int height, int action = -1) =>
        Draw(DrawingLayer.Picture, x, y, width, height, action, payload: image);

    // One of the game's own pictures by its number, stretched to the given size. Counts with ShowImage.
    public static bool ShowSprite(int sprite, int x, int y, int width, int height, int action = -1)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(sprite, 1);
        ArgumentOutOfRangeException.ThrowIfGreaterThanOrEqual(sprite, 0xE70);
        return Draw(DrawingLayer.Picture, x, y, width, height, action,
            payload: MemoryMarshal.AsBytes(new ReadOnlySpan<int>(in sprite)));
    }

    // The palette is the game's text colour number (0 white, 1 the sections' text). At most 64 texts.
    public static void ShowText(string text, int x, int y, int width, int height, int font = 26, int palette = 1,
        TextPlace place = TextPlace.TopLeft, int action = -1) =>
        Draw(DrawingLayer.Text, x, y, width, height, action, font, palette, place,
            MemoryMarshal.AsBytes((text + '\0').AsSpan()));

    // Only the clickable place. Over other areas, the one added last takes the click.
    public static void ShowHitArea(int x, int y, int width, int height, int action) =>
        Draw(DrawingLayer.Area, x, y, width, height, action);

    // Until the result is disposed, everything placed by coordinates (ShowPanel, ShowImage, ShowText, ShowHitArea,
    // ShowButton with a position) counts from x, y. Groups nest, and a hidden group draws nothing. The layers stay
    // as they are: a group does not bring its background above another group's texts.
    public static DrawingGroup Group(int x, int y, bool visible = true)
    {
        var outer = new DrawingGroup(groupX, groupY, groupHidden);
        (groupX, groupY, groupHidden) = (groupX + x, groupY + y, groupHidden || !visible);
        return outer;
    }

    public readonly struct DrawingGroup : IDisposable
    {
        private readonly int x, y;
        private readonly bool hidden;

        internal DrawingGroup(int x, int y, bool hidden) => (this.x, this.y, this.hidden) = (x, y, hidden);

        public void Dispose() => (groupX, groupY, groupHidden) = (x, y, hidden);
    }

    [ThreadStatic] private static int groupX, groupY;
    [ThreadStatic] private static bool groupHidden;

    private enum DrawingLayer : ulong { Background, Band, Picture, Text, Area }

    private static bool Draw(DrawingLayer layer, int x, int y, int width, int height, int action = -1, int font = 0,
        int palette = 0, TextPlace place = 0, ReadOnlySpan<byte> payload = default)
    {
        const int full = 2;
        if (action != -1)
        {
            ArgumentOutOfRangeException.ThrowIfNegative(action);
            ArgumentOutOfRangeException.ThrowIfGreaterThan(action, 255);
        }

        if (groupHidden)
            return true;

        ReadOnlySpan<int> head = [x + groupX, y + groupY, width, height, action, font, palette, (int)place];
        int size = head.Length * sizeof(int);
        var request = new byte[checked(size + payload.Length)];
        MemoryMarshal.AsBytes(head).CopyTo(request);
        payload.CopyTo(request.AsSpan(size));
        long result;
        fixed (byte* data = request)
            result = Native.Call(Operation.DrawOfficerDetails, (ulong)layer, data: data, bytes: (uint)request.Length);
        if (result == full)
            throw new InvalidOperationException($"The officer tab holds no more of this kind: {layer}.");
        return result == 0;
    }

    public static int ShowBadge(int slot, string description, ReadOnlySpan<byte> image)
    {
        int textBytes = (description.Length + 1) * sizeof(char);
        int imageOffset = (textBytes + 15) & ~15;
        var data = new byte[imageOffset + image.Length];
        description.AsSpan().CopyTo(MemoryMarshal.Cast<byte, char>(data.AsSpan(0, textBytes)));
        image.CopyTo(data.AsSpan(imageOffset));
        fixed (byte* payload = data)
            return (int)Native.Call(Operation.SetOfficerDetails, target: (ulong)textBytes, argument: slot + 1,
                data: payload, bytes: (uint)data.Length);
    }
}

public static unsafe class UiSprites
{
    // The caller supplies a verified game resource ID. Names are scoped to the loaded session.
    public static void Register(string name, ushort resourceId) =>
        Call(Operation.RegisterUiSprite, name, argument: resourceId);

    public static int? Find(string name)
    {
        long id = Call(Operation.FindUiSprite, name);
        return id == 0 ? null : checked((int)id);
    }

    internal static void Apply(string name, int owner, int rowAction, int imageSlot)
    {
        long address = ((long)(uint)rowAction << 32) | (uint)imageSlot;
        Call(Operation.ApplyUiSprite, name, (ulong)owner, address);
    }

    private static long Call(Operation operation, string name, ulong target = 0, long argument = 0)
    {
        fixed (char* text = name)
            return Native.Call(operation, target, argument, text, checked((uint)((name.Length + 1) * sizeof(char))));
    }
}

public enum MenuSurface
{
    TitleEdit,
    InGameEdit,
    Function,
    Palace,
    Shrine,
    Tavern,
    Workshop,
    CouncilPlot, // 평정 「계략」 소분류 끝 칸
    CouncilMilitary, // 평정 「군사」 소분류 끝 칸
    // 평정 「방침」 소분류 끝 칸. 등록되어 있으면 방침 대분류가 누구에게나 보이고, 권한 없는 원래 방침 명령은 꺼진다.
    CouncilPolicy,
    Residence, // 자택·여관(시설 9): 본거지면 자택, 타지면 여관
    Market, // 시장(시설 4)
    Camp, // 둔영(시설 5)
    CouncilCampaign // 평정 「군사」 소분류의 두 번째 모드 칸(CouncilMilitary 다음)
}

public sealed unsafe class MenuExtensionComponent : Component
{
    private readonly int owner = Native.NewUiId();

    public override void OnDisable() => Native.Call(Operation.ReleaseUiRegistration, (ulong)owner);

    // Returns the action number MenuClick carries for this entry.
    public int AddPalace(string label)
    {
        int action = Native.NewUiId();
        Add(MenuSurface.Palace, action, label, 0, 0);
        return action;
    }

    public void Add(MenuSurface surface, int action, string label, int templateId, int insertAfter)
    {
        fixed (char* text = label)
        {
            var item = new MenuItem
            {
                Surface = surface,
                Action = action,
                TemplateId = templateId,
                InsertAfter = insertAfter,
                Label = text,
                Owner = owner
            };

            Native.Call(Operation.RegisterMenu, data: &item, bytes: (uint)sizeof(MenuItem));
        }
    }

    public void AddWindowRow(int slot, int action, string label, string button)
    {
        fixed (char* l = label, b = button)
        {
            var row = new WindowRow { Slot = slot, Action = action, Label = l, Button = b, Owner = owner };

            Native.Call(Operation.RegisterWindowRow, data: &row, bytes: (uint)sizeof(WindowRow));
        }
    }

    public static void RequestOverlay() => Native.Call(Operation.RequestOverlay);

    public static void SetWindowDirty(int window, bool dirty) =>
        Native.Call(Operation.SetWindowDirty, (ulong)window, dirty ? 1 : 0);

    [StructLayout(LayoutKind.Sequential)]
    private struct MenuItem
    {
        public MenuSurface Surface;
        public int Action, TemplateId, InsertAfter;
        public char* Label;
        public int Owner, Reserved;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct WindowRow
    {
        public int Slot, Action;
        public char* Label;
        public char* Button;
        public int Owner, Reserved;
    }
}

[StructLayout(LayoutKind.Sequential)]
public readonly struct TreeNode(ushort id, byte opened, byte enabled)
{
    public readonly ushort Id = id;
    public readonly byte Opened = opened;
    public readonly byte Enabled = enabled;
}

public sealed unsafe class GemTreeComponent : Component
{
    private DialogComponent dialog = null!;

    public Action<ushort>? NodeClicked;
    public Action? PrimaryClicked, SecondaryClicked, BackRequested;

    public DialogComponent Dialog
    {
        get => dialog;
        set
        {
            dialog = value;
            dialog.TreeClicked = action =>
            {
                if (action >= 0)
                    NodeClicked?.Invoke(checked((ushort)action));
                else if (action == -1)
                    PrimaryClicked?.Invoke();
                else if (action == -2)
                    SecondaryClicked?.Invoke();
                else if (action == -3)
                    BackRequested?.Invoke();
            };
        }
    }

    public override void OnDisable()
    {
        if (dialog != null)
            dialog.TreeClicked = null;

        NodeClicked = null;
        PrimaryClicked = SecondaryClicked = BackRequested = null;
    }

    public int Category => checked((int)Native.Call(Operation.GetTreeCategory, (ulong)Dialog.Owner));

    public void SetNodes(ReadOnlySpan<TreeNode> nodes)
    {
        fixed (TreeNode* data = nodes)
            Native.Call(Operation.SetTreeNodes, (ulong)Dialog.Owner, data: data,
                bytes: checked((uint)(nodes.Length * sizeof(TreeNode))));
    }

    // The native resource exposes a custom label for its primary action only.
    public void SetFooter(int action, string? label = null, bool enabled = true)
    {
        fixed (char* text = label)
        {
            var footer = new TreeFooter { Action = action, Enabled = enabled ? 1 : 0, Label = text };

            Native.Call(Operation.SetTreeFooter, (ulong)Dialog.Owner, data: &footer, bytes: (uint)sizeof(TreeFooter));
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct TreeFooter
    {
        public int Action, Enabled;
        public char* Label;
    }
}
