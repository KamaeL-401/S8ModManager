using System.Buffers.Binary;
using System.Runtime.InteropServices;

namespace S8.Scripting;

public enum InputResult
{
    Unrepresentable = -2,
    InvalidEncoding = -1,
    Cancelled = 0,
    Accepted = 1
}

public enum DialogKind
{
    List,
    Form,
    CompactForm,
    Text,
    MultilineText,
    Message,
    GemTree,
    MultiSelect,
    CityMap
}

// Tab: the form tab that shows this row (see DialogComponent.Show tabs).
public readonly record struct UiRow(int Action, string Label, string Text, int Height = 64, bool Enabled = true,
    int Tab = 0);

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct NativeRow
{
    public int Action, Height;
    public char* Label;
    public char* Text;
}

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct DialogSpec
{
    public int Owner;
    public DialogKind Kind;
    public int ConfirmCloses, Reserved;
    public char* Title;
    public char* Caption;
    public NativeRow* Rows;
    public int Count, Padding;
    public int* Selection;
    public int SelectionCount, SelectionPadding;
}

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct DialogTabs
{
    public char** Labels;
    public int Count, Reserved;
    public fixed byte RowTabs[64];
}

public sealed class UiScene : IDisposable
{
    private readonly Dictionary<int, DialogComponent> dialogs = [];
    private readonly List<GameObject> objects = [];
    // Which scene, and which mod, created each live dialog. JIT mods share this SDK
    // assembly and every mod receives every event, so a dialog event is routed only
    // from the mod that created the dialog; otherwise each running mod would deliver it.
    private static readonly Dictionary<int, (UiScene Scene, object? Mod)> owners = [];

    // The mod whose callback is running; ScriptMod sets it around its own dispatch.
    [ThreadStatic] internal static object? Dispatching;

    internal bool ContainsOwner(int owner) => dialogs.ContainsKey(owner);

    internal static bool Route(ScriptEvent kind, int owner, int value, object mod)
    {
        // Only DialogComponent events use a dialog ID. World events reuse owner
        // for unrelated IDs (e.g. a chronicle group can equal a live dialog ID).
        if (kind is not (ScriptEvent.Select or ScriptEvent.Click or ScriptEvent.Closing or
            ScriptEvent.Resume or ScriptEvent.TextInput or ScriptEvent.TreeClick or
            ScriptEvent.NumberInput or ScriptEvent.TabChanged or ScriptEvent.RowHovered))
            return false;
        if (!owners.TryGetValue(owner, out var entry) || !ReferenceEquals(entry.Mod, mod))
            return false;

        entry.Scene.Dispatch(kind, owner, value);
        return true;
    }

    public GameObject CreateObject(string name)
    {
        var gameObject = new GameObject(name);

        objects.Add(gameObject);
        return gameObject;
    }

    public DialogComponent Create(string name)
    {
        int owner = Native.NewUiId();
        var gameObject = CreateObject(name);
        var dialog = gameObject.AddComponent<DialogComponent>();

        dialog.Owner = owner;
        dialogs.Add(dialog.Owner, dialog);
        owners.Add(dialog.Owner, (this, Dispatching));

        return dialog;
    }

    public void Dispatch(ScriptEvent kind, int owner, int value)
    {
        if (!dialogs.TryGetValue(owner, out var dialog))
            return;

        try
        {
            dialog.Dispatch(kind, value);
        }
        finally
        {
            if (kind == ScriptEvent.Closing)
                Discard(owner);
        }
    }

    internal void Discard(int owner)
    {
        if (!dialogs.Remove(owner, out var dialog))
            return;

        owners.Remove(owner);
        objects.Remove(dialog.GameObject);
        dialog.GameObject.Dispose();
    }

    public void Dispose()
    {
        foreach (var gameObject in objects)
            gameObject.Dispose();

        objects.Clear();
        foreach (int owner in dialogs.Keys)
            owners.Remove(owner);
        dialogs.Clear();
    }
}

public sealed unsafe class DialogComponent : Component
{
    // DialogSpec.Padding bit 8 marks a session-owned message or confirmed list.
    private const int OwnedEventPage = 1 << 8;
    internal bool OwnedByEvent { get; set; }
    private const int ViewOnlyPage = 1 << 9;
    // List dialogs: a read-only table with only the confirm button; no row needs choosing.
    public bool ViewOnly { get; set; }
    public bool OrderColumns { get; set; }
    public bool DateColumns { get; set; }

    internal void CancelOwnedPage() => Native.Call(Operation.CloseDialog, (ulong)Owner, -1);

    public int Owner { get; internal set; }

    public Action<int>? Selected, Clicked;
    public Action<bool, int>? Closing;
    public Action? Resumed;
    public Action<InputResult, string>? TextCompleted;
    public Action<bool, int>? NumberCompleted;
    public Action<int>? TreeClicked;
    // Raised with the new tab index when the player switches a form tab.
    public Action<int>? TabChanged;
    // List dialogs: the mouse came over the row with this action.
    public Action<int>? Hovered;

    // Older signatures kept so mods built against earlier SDKs still bind at run time.
    public void Show(DialogKind kind, string title, IReadOnlyList<UiRow> rows, bool confirmCloses,
        string caption, IReadOnlyList<int>? initialSelection, ushort sourceCityId, IReadOnlyList<string>? tabs) =>
        Show(kind, title, rows, confirmCloses, caption, initialSelection, sourceCityId, tabs, false, true);

    public void Show(DialogKind kind, string title, IReadOnlyList<UiRow> rows, bool confirmCloses,
        string caption, IReadOnlyList<int>? initialSelection, ushort sourceCityId, IReadOnlyList<string>? tabs,
        bool cardColumns) =>
        Show(kind, title, rows, confirmCloses, caption, initialSelection, sourceCityId, tabs, cardColumns, true);

    public void Show(
        DialogKind kind,
        string title,
        IReadOnlyList<UiRow> rows,
        bool confirmCloses = true,
        string caption = "항목을 선택해 주십시오",
        IReadOnlyList<int>? initialSelection = null,
        ushort sourceCityId = 0,
        IReadOnlyList<string>? tabs = null,
        bool cardColumns = false,
        bool stockColumn = true)
    {
        if (kind is not (DialogKind.Form or DialogKind.CompactForm) && rows.Any(row => !row.Enabled))
            throw new ArgumentException("Disabled rows require a form dialog.", nameof(rows));
        if (tabs != null && (kind != DialogKind.Form || tabs.Count is < 2 or > 8 ||
                             rows.Any(row => row.Action is < 0 or >= 64 || row.Tab < 0 || row.Tab >= tabs.Count)))
            throw new ArgumentException(
                "Tabs need a form dialog, 2..8 tabs and rows with actions 0..63 on an existing tab.", nameof(tabs));
        if (tabs == null && rows.Any(row => row.Tab != 0))
            throw new ArgumentException("Row tabs require dialog tabs.", nameof(rows));

        var allocations = new List<nint>();
        var nativeRows = new NativeRow[rows.Count];
        int[] selection = initialSelection?.ToArray() ?? [];

        try
        {
            for (int i = 0; i < rows.Count; ++i)
            {
                nint label = Marshal.StringToHGlobalUni(rows[i].Label), text = Marshal.StringToHGlobalUni(rows[i].Text);

                allocations.Add(label);
                allocations.Add(text);

                nativeRows[i] = new NativeRow
                {
                    Action = rows[i].Action,
                    Height = rows[i].Height,
                    Label = (char*)label,
                    Text = (char*)text
                };
            }

            fixed (char* t = title, c = caption)
            fixed (NativeRow* r = nativeRows)
            fixed (int* selected = selection)
            {
                var spec = new DialogSpec
                {
                    Owner = Owner,
                    Kind = kind,
                    ConfirmCloses = confirmCloses ? 1 : 0,
                    Reserved = sourceCityId,
                    Title = t,
                    Caption = c,
                    Rows = r,
                    Count = rows.Count,
                    // A List of 비책 and 설명, narrower and moved right: room for a picture on its left. Without
                    // the stock column its rows carry two cells, 기간 and 설명.
                    Padding = OwnedByEvent ? OwnedEventPage : ViewOnly && kind == DialogKind.List
                        ? ViewOnlyPage | (DateColumns ? 4 : 0) : OrderColumns && kind == DialogKind.List ? 3
                        : cardColumns && kind == DialogKind.List ? (stockColumn ? 1 : 2) : 0,
                    Selection = selected,
                    SelectionCount = selection.Length
                };

                // Tabs are part of the dialog's construction, so they precede ShowDialog.
                if (tabs != null)
                    SetTabs(tabs, rows, allocations);
                Native.Call(Operation.ShowDialog, data: &spec, bytes: (uint)sizeof(DialogSpec));
            }

            foreach (var row in rows)
                if (!row.Enabled)
                    Native.Call(Operation.DisableDialogRow, (ulong)Owner, row.Action);
        }
        finally
        {
            foreach (nint allocation in allocations)
                Marshal.FreeHGlobal(allocation);
        }
    }

    private void SetTabs(IReadOnlyList<string> tabs, IReadOnlyList<UiRow> rows, List<nint> allocations)
    {
        var labels = new char*[tabs.Count];
        for (int i = 0; i < tabs.Count; ++i)
        {
            nint label = Marshal.StringToHGlobalUni(tabs[i]);
            allocations.Add(label);
            labels[i] = (char*)label;
        }

        var spec = new DialogTabs { Count = tabs.Count };
        foreach (var row in rows)
            spec.RowTabs[row.Action] = (byte)row.Tab;

        fixed (char** pointers = labels)
        {
            spec.Labels = pointers;
            Native.Call(Operation.SetDialogTabs, (ulong)Owner, data: &spec, bytes: (uint)sizeof(DialogTabs));
        }
    }

    // The same officer list, waited for inside the game's logic thread (a menu action or OnUiClosed), the way
    // the game's own 교류 asks. Returns the chosen officer's ID, -1 when the player backs out, or null outside
    // that thread.
    public static int? ChooseOfficer(IReadOnlyList<ushort> candidates, ushort viewer, string caption)
    {
        if (candidates.Count is 0 or > 1000)
            throw new ArgumentException("1..1000 candidates are required.", nameof(candidates));
        ushort[] ids = candidates.ToArray();

        fixed (ushort* idPointer = ids)
        fixed (char* captionPointer = caption)
        {
            OfficerChoiceSpec spec =
                new() { Viewer = viewer, Count = (ushort)ids.Length, Ids = idPointer, Caption = captionPointer };
            long result =
                Native.Call(Operation.ChooseOfficer, argument: 1, data: &spec, bytes: (uint)sizeof(OfficerChoiceSpec));
            return result >= 0 ? (int)result - 1 : null;
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct OfficerChoiceSpec
    {
        public int Owner;
        public ushort Viewer, Count;
        public ushort* Ids;
        public char* Caption;
    }

    // The game's own officer list (the 교류 picker: faces, tabs, 친밀 and 관계 toward `viewer`). Selected
    // reports the chosen officer's ID, or -1 when the player backs out, and may open the next dialog;
    // Closing follows with the same value but cannot open one.
    public void ShowOfficers(IReadOnlyList<ushort> candidates, ushort viewer, string caption) =>
        ShowOfficers(candidates, viewer, caption, abilityTabOnly: false);

    // abilityTabOnly leaves only the 능력 tab.
    public void ShowOfficers(IReadOnlyList<ushort> candidates, ushort viewer, string caption, bool abilityTabOnly)
    {
        if (candidates.Count is 0 or > 1000)
            throw new ArgumentException("1..1000 candidates are required.", nameof(candidates));
        ushort[] ids = candidates.ToArray();

        fixed (ushort* idPointer = ids)
        fixed (char* captionPointer = caption)
        {
            OfficerChoiceSpec spec =
                new() { Owner = Owner, Viewer = viewer, Count = (ushort)ids.Length, Ids = idPointer,
                    Caption = captionPointer };

            long status =
                Native.Call(Operation.ChooseOfficer, argument: abilityTabOnly ? 2 : 0, data: &spec,
                    bytes: (uint)sizeof(OfficerChoiceSpec));
            if (status != 0)
                throw new InvalidOperationException($"The officer list could not open ({status}).");
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct OfficerOpinionSpec
    {
        public OfficerChoiceSpec Choice;
        public char** Stances;
        public char** Reasons;
    }

    // The same officer list with a single 의견 tab: name, 입장 and 사유, one pair of texts per candidate in
    // the candidates' order. Selected and Closing report the same way as ShowOfficers.
    public void ShowOfficerOpinions(IReadOnlyList<ushort> candidates, ushort viewer, string caption,
        IReadOnlyList<string> stances, IReadOnlyList<string> reasons) =>
        ShowOfficerColumns(candidates, viewer, caption, stances, reasons, 4);

    public void ShowOfficerRecruits(IReadOnlyList<ushort> candidates, ushort viewer, string caption,
        IReadOnlyList<string> factions, IReadOnlyList<string> kinds) =>
        ShowOfficerColumns(candidates, viewer, caption, factions, kinds, 5);

    public void ShowOfficerTrust(IReadOnlyList<ushort> members, ushort viewer, string caption,
        IReadOnlyList<string> trust, IReadOnlyList<string> offices) =>
        ShowOfficerColumns(members, viewer, caption, trust, offices, 6);

    private void ShowOfficerColumns(IReadOnlyList<ushort> candidates, ushort viewer, string caption,
        IReadOnlyList<string> stances, IReadOnlyList<string> reasons, int mode)
    {
        if (candidates.Count is 0 or > 1000)
            throw new ArgumentException("1..1000 candidates are required.", nameof(candidates));
        if (stances.Count != candidates.Count || reasons.Count != candidates.Count)
            throw new ArgumentException("One stance and one reason are required per candidate.");

        ushort[] ids = candidates.ToArray();
        var handles = new List<GCHandle>();

        try
        {
            IntPtr Pin(string text)
            {
                var handle = GCHandle.Alloc((text ?? "") + "\0", GCHandleType.Pinned);
                handles.Add(handle);
                return handle.AddrOfPinnedObject();
            }

            IntPtr[] stancePointers = stances.Select(Pin).ToArray();
            IntPtr[] reasonPointers = reasons.Select(Pin).ToArray();

            fixed (ushort* idPointer = ids)
            fixed (char* captionPointer = caption)
            fixed (IntPtr* stancePointer = stancePointers)
            fixed (IntPtr* reasonPointer = reasonPointers)
            {
                OfficerOpinionSpec spec = new()
                {
                    Choice = new() { Owner = Owner, Viewer = viewer, Count = (ushort)ids.Length, Ids = idPointer,
                        Caption = captionPointer },
                    Stances = (char**)stancePointer,
                    Reasons = (char**)reasonPointer,
                };

                long status =
                    Native.Call(Operation.ChooseOfficer, argument: mode, data: &spec,
                        bytes: (uint)sizeof(OfficerOpinionSpec));
                if (status != 0)
                    throw new InvalidOperationException($"The officer opinion list could not open ({status}).");
            }
        }
        finally
        {
            foreach (var handle in handles)
                handle.Free();
        }
    }

    public int[] ReadSelection()
    {
        var selection = new int[8192];
        int count;

        fixed (int* values = selection)
            count = checked((int)Native.Call(Operation.ReadSelection, (ulong)Owner,
                data: values, bytes: (uint)(selection.Length * sizeof(int))));

        return selection[..count];
    }

    // The actions of a List dialog's rows in the order it shows them now (a column header sorts them).
    public int[] ReadListOrder()
    {
        var order = new int[1024];
        int count;

        fixed (int* values = order)
            count = checked((int)Native.Call(Operation.ReadListOrder, (ulong)Owner,
                data: values, bytes: (uint)(order.Length * sizeof(int))));

        return order[..count];
    }

    public void Close(bool accepted = true) => Native.Call(Operation.CloseDialog, (ulong)Owner, accepted ? 1 : 0);

    // Replaces an existing image slot on a native council command button.
    public void ApplyRowSprite(int rowAction, int imageSlot, string resourceName) =>
        UiSprites.Apply(resourceName, Owner, rowAction, imageSlot);

    public void HideFormDecoration() => Native.Call(Operation.HideFormDecoration, (ulong)Owner);

    public void SetButtonIcon(int action, int resource, int x, int y, int size)
    {
        int* icon = stackalloc int[] { resource, x, y, size };
        Native.Call(Operation.SetFormButtonIcon, (ulong)Owner, action, icon, 4 * sizeof(int));
    }

    public void SetButtonLabel(int action, int x, int y, int fontSize)
    {
        int* style = stackalloc int[] { x, y, fontSize };
        Native.Call(Operation.SetFormButtonLabel, (ulong)Owner, action, style, 3 * sizeof(int));
    }

    public void SetButtonBounds(int action, int x, int y, int width, int height)
    {
        int* bounds = stackalloc int[] { x, y, width, height };
        Native.Call(Operation.SetFormButtonBounds, (ulong)Owner, action, bounds, 4 * sizeof(int));
    }

    // Draws the row's value as a game badge: a pill image with the text centred on it.
    // Call right after Show to lay it out; later calls swap the image and text colour.
    public void SetRowBadge(int action, int resource, int width, int height, int palette)
    {
        int* badge = stackalloc int[] { resource, width, height, palette };
        Native.Call(Operation.SetRowBadge, (ulong)Owner, action, badge, 4 * sizeof(int));
    }

    public void SetRow(UiRow row)
    {
        fixed (char* l = row.Label, t = row.Text)
        {
            var value = new NativeRow
            {
                Action = row.Action,
                Height = row.Height,
                Label = l,
                Text = t
            };

            Native.Call(Operation.SetRow, (ulong)Owner, data: &value, bytes: (uint)sizeof(NativeRow));
        }
    }

    public void EditText(string initial, int maximumCharacters, bool multiline = false)
    {
        fixed (char* text = initial)
        {
            var config = new TextConfig
            {
                Initial = text,
                Limit = maximumCharacters,
                Multiline = multiline ? 1 : 0
            };

            Native.Call(Operation.InputText, (ulong)Owner, data: &config, bytes: (uint)sizeof(TextConfig));
        }
    }

    public void EditNumber(int initial, int minimum = 0, int maximum = 65535)
    {
        var config = new NumberConfig
        {
            Initial = initial,
            Minimum = minimum,
            Maximum = maximum
        };

        Native.Call(Operation.InputNumber, (ulong)Owner, data: &config, bytes: (uint)sizeof(NumberConfig));
    }

    internal void Dispatch(ScriptEvent kind, int value)
    {
        switch (kind)
        {
            case ScriptEvent.Select:
                Selected?.Invoke(value);
                break;
            case ScriptEvent.Click:
                Clicked?.Invoke(value);
                break;
            case ScriptEvent.Closing:
                Closing?.Invoke(value >= 0, value);
                break;
            case ScriptEvent.Resume:
                Resumed?.Invoke();
                break;
            case ScriptEvent.TextInput:
                TextCompleted?.Invoke((InputResult)value, value == 1 ? Native.ReadString(Operation.ReadInputText) : "");
                break;
            case ScriptEvent.TreeClick:
                TreeClicked?.Invoke(value);
                break;
            case ScriptEvent.NumberInput:
                NumberCompleted?.Invoke(value >= 0, value);
                break;
            case ScriptEvent.TabChanged:
                TabChanged?.Invoke(value);
                break;
            case ScriptEvent.RowHovered:
                Hovered?.Invoke(value);
                break;
        }
    }

    public override void OnDisable()
    {
        Selected = Clicked = null;
        Closing = null;
        Resumed = null;
        TextCompleted = null;
        NumberCompleted = null;
        TreeClicked = null;
        TabChanged = null;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct TextConfig
    {
        public char* Initial;
        public int Limit, Multiline;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct NumberConfig
    {
        public int Initial, Minimum, Maximum, Reserved;
    }
}

public static unsafe class UiArchive
{
    public static byte[] ReadTexture(string gameDirectory, uint textureKey)
    {
        string directory = Path.Combine(gameDirectory, "0002");
        string index = Path.Combine(directory, "root.rdb");
        string locations = Path.Combine(directory, "root.rdx");
        if (!File.Exists(index) || !File.Exists(locations))
            return [];

        ReadOnlySpan<byte> records = File.ReadAllBytes(index);
        if (records.Length < 32 || !records[..8].SequenceEqual("_DRK0000"u8))
            return [];

        uint start = BinaryPrimitives.ReadUInt32LittleEndian(records[8..]);
        if (start < 32 || start > records.Length)
            return [];

        records = records[(int)start..];

        while (records.Length >= 48 && records[..8].SequenceEqual("IDRK0000"u8))
        {
            ulong length = BinaryPrimitives.ReadUInt64LittleEndian(records[8..]);
            if (length < 48 || length > (ulong)records.Length)
                return [];

            if (BinaryPrimitives.ReadUInt32LittleEndian(records[36..]) != textureKey)
            {
                int alignedLength = ((int)length + 3) & ~3;
                if (alignedLength > records.Length)
                    return [];

                records = records[alignedLength..];
                continue;
            }

            if (length < 61 || BinaryPrimitives.ReadUInt64LittleEndian(records[16..]) != 13 ||
                BinaryPrimitives.ReadUInt32LittleEndian(records[40..]) != 0xafbec60c)
                return [];

            var location = records[..(int)length][^13..];
            if (location[0] != 1 || location[1] != 4)
                return [];

            int archiveId = location[10] | location[11] << 8 | location[12] << 16;
            uint offset = BinaryPrimitives.ReadUInt32LittleEndian(location[2..]);
            ReadOnlySpan<byte> archives = File.ReadAllBytes(locations);

            for (; archives.Length >= 8; archives = archives[8..])
            {
                if (BinaryPrimitives.ReadUInt16LittleEndian(archives) == archiveId)
                    return ReadResource(BinaryPrimitives.ReadUInt32LittleEndian(archives[4..]), offset);
            }

            return [];
        }

        return [];
    }

    public static byte[] ReadResource(uint archiveHash, long recordOffset)
    {
        int size = checked((int)Native.Call(Operation.ReadArchiveResource, archiveHash, recordOffset));
        if (size == 0)
            return [];

        byte[] data = new byte[size];
        fixed (byte* buffer = data)
            Native.Call(Operation.ReadArchiveResource, archiveHash, recordOffset, buffer, (uint)size);
        return data;
    }
}
