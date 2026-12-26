using System.Text.Json;

namespace S8.Scripting;

public enum UiItemKind { Group, Image, Text, Panel, Button, Area, Header }

// One item of a page made in the mod studio. The mod may change it before it draws the page; the file stays as it is.
public sealed class UiItem
{
    internal UiItem(UiItemKind kind, string name, IReadOnlyList<UiItem> items) => (Kind, Name, Items) = (kind, name, items);

    public UiItemKind Kind { get; }
    public string Name { get; }
    public IReadOnlyList<UiItem> Items { get; }
    // Inside a group the place counts from the group's own.
    public int X { get; set; }
    public int Y { get; set; }
    public int Width { get; set; }
    public int Height { get; set; }
    public bool Visible { get; set; } = true;
    public bool Enabled { get; set; } = true;
    public string Text { get; set; } = "";
    public int Font { get; set; } = 26;
    public int Palette { get; set; } = 1;
    public TextPlace Place { get; set; } = TextPlace.TopLeft;
    // The game's picture number, used while there is no Image.
    public int Sprite { get; set; } = -1;
    // A G1T picture. Set it to show a portrait or the like in the item's place.
    public byte[]? Image { get; set; }
    public int Action { get; set; } = -1;
    // The canvas node AddTo made last: the picture, or the text for texts, buttons and headings. -1 when there is none.
    public int Node { get; internal set; } = -1;
}

// A layout made in the mod studio, kept as ui/pages/<name>.json in the mod's folder. Nothing is shown until the mod
// asks for it, so mods that draw their own screens are not affected.
public sealed class UiPage
{
    private const int PaperSprite = 0x452, BandSprite = 0x42, ButtonSprite = 0x93, HeaderSprite = 0x5AF;
    private const int BandHeight = 40;
    private const string ManagerBackdrop = "@backdrop"; // the manager's own picture, not a file of the mod

    private readonly Dictionary<string, UiItem> named = [];

    private UiPage(IReadOnlyList<UiItem> items)
    {
        Items = items;
        Collect(items);
    }

    public IReadOnlyList<UiItem> Items { get; }

    public UiItem this[string name] => named.TryGetValue(name, out var item)
        ? item
        : throw new KeyNotFoundException($"The page has no item named '{name}'.");

    public static UiPage Load(ModContext context, string name)
    {
        ArgumentException.ThrowIfNullOrEmpty(name);
        if (name.AsSpan().IndexOfAny('/', '\\', ':') >= 0)
            throw new ArgumentException("A page name is a file name without a folder.", nameof(name));
        return Read(File.ReadAllBytes(Path.Combine(context.ModDirectory, "ui", "pages", name + ".json")),
            context.ModDirectory);
    }

    internal static UiPage Read(byte[] json, string folder)
    {
        using var document = JsonDocument.Parse(json);
        return new UiPage(ReadItems(document.RootElement, Path.GetFullPath(folder)));
    }

    // Call while answering OfficerDetailsRequested. Buttons use their Action as the button slot (0 to 11).
    public void ShowTab() => ShowTab(Items, false);
    public void ShowOverlay() => ShowTab(Items, true);

    // Adds the page to an open canvas. A canvas has no buttons of its own, so a button is the game's button picture
    // with a text over it; its Action comes back as the canvas action.
    public void AddTo(GameCanvas canvas) => AddTo(canvas, Items, 0, 0);

    private void Collect(IReadOnlyList<UiItem> items)
    {
        foreach (var item in items)
        {
            if (item.Name.Length > 0 && !named.TryAdd(item.Name, item))
                throw new InvalidDataException($"Two items are named '{item.Name}'.");
            Collect(item.Items);
        }
    }

    private static List<UiItem> ReadItems(JsonElement parent, string folder)
    {
        List<UiItem> items = [];
        if (!parent.TryGetProperty("items", out var list))
            return items;

        foreach (var from in list.EnumerateArray())
        {
            string type = from.GetProperty("type").GetString() ?? "";
            if (!Enum.TryParse(type, ignoreCase: true, out UiItemKind kind) || int.TryParse(type, out _))
                throw new InvalidDataException($"Unknown page item: '{type}'.");

            int Number(string key, int otherwise) =>
                from.TryGetProperty(key, out var value) ? value.GetInt32() : otherwise;
            string Words(string key) => from.TryGetProperty(key, out var value) ? value.GetString() ?? "" : "";

            string image = Words("image");
            items.Add(new UiItem(kind, Words("name"), ReadItems(from, folder))
            {
                X = Number("x", 0),
                Y = Number("y", 0),
                Width = Number("width", 0),
                Height = Number("height", 0),
                Visible = !(from.TryGetProperty("hidden", out var hidden) && hidden.GetBoolean()),
                Text = Words("text"),
                Font = Number("font", 26),
                Palette = Number("palette", 1),
                Place = (TextPlace)Number("align", (int)TextPlace.TopLeft),
                Sprite = Number("sprite", -1),
                Action = Number("action", -1),
                Image = image.Length == 0 ? null : ReadImage(folder, image)
            });
        }

        return items;
    }

    private static byte[]? backdrop;

    private static byte[] ReadImage(string folder, string image)
    {
        if (image == ManagerBackdrop)
            return backdrop ??= File.ReadAllBytes(
                Path.Combine(AppContext.BaseDirectory, "scripts", "chronicle-backdrop.g1t"));

        string path = Path.GetFullPath(Path.Combine(folder, image));
        if (!path.StartsWith(folder.TrimEnd(Path.DirectorySeparatorChar) + Path.DirectorySeparatorChar,
                StringComparison.OrdinalIgnoreCase))
            throw new InvalidDataException($"The picture is outside the mod's folder: '{image}'.");
        return File.ReadAllBytes(path);
    }

    private static void ShowTab(IReadOnlyList<UiItem> items, bool overlay)
    {
        foreach (var item in items)
        {
            if (!item.Visible)
                continue;

            var (x, y, width, height) = (item.X, item.Y, item.Width, item.Height);
            switch (item.Kind)
            {
                case UiItemKind.Group:
                    using (OfficerDetailsTab.Group(x, y))
                        ShowTab(item.Items, overlay);
                    break;
                case UiItemKind.Image when item.Image is { } image:
                    OfficerDetailsTab.ShowImage(image, x, y, width, height, item.Action);
                    break;
                case UiItemKind.Image:
                    OfficerDetailsTab.ShowSprite(item.Sprite, x, y, width, height, item.Action);
                    break;
                case UiItemKind.Text:
                    OfficerDetailsTab.ShowText(item.Text, x, y, width, height, item.Font, item.Palette, item.Place,
                        item.Action);
                    break;
                case UiItemKind.Panel:
                    OfficerDetailsTab.ShowPanel(x, y, width, height, item.Text);
                    break;
                case UiItemKind.Button:
                    if (overlay)
                    {
                        OfficerDetailsTab.ShowSprite(ButtonSprite, x, y, width, height, item.Enabled ? item.Action : -1);
                        OfficerDetailsTab.ShowText(item.Text, x, y, width, height, 26, item.Enabled ? 0 : 2, TextPlace.Center);
                    }
                    else
                        OfficerDetailsTab.ShowButton(item.Action, item.Text, x, y, width, item.Enabled);
                    break;
                case UiItemKind.Area:
                    OfficerDetailsTab.ShowHitArea(x, y, width, height, item.Action);
                    break;
                case UiItemKind.Header:
                    throw new InvalidOperationException("The officer screen has a header of its own.");
            }
        }
    }

    private static void AddTo(GameCanvas canvas, IReadOnlyList<UiItem> items, int left, int top)
    {
        foreach (var item in items)
        {
            item.Node = -1;
            if (!item.Visible)
                continue;

            int x = left + item.X, y = top + item.Y, width = item.Width, height = item.Height;
            int Picture(int action) => item.Image is { } image
                ? canvas.Image(canvas.LoadImage(image), x, y, width, height, action: action)
                : canvas.NativeImage(item.Sprite, x, y, width, height, action);

            switch (item.Kind)
            {
                case UiItemKind.Group:
                    AddTo(canvas, item.Items, x, y);
                    break;
                case UiItemKind.Image:
                    item.Node = Picture(item.Action);
                    break;
                case UiItemKind.Text:
                    item.Node = canvas.Text(item.Text, x, y, width, height, item.Font, item.Palette, item.Place);
                    if (item.Action >= 0)
                        canvas.HitArea(x, y, width, height, item.Action);
                    break;
                case UiItemKind.Panel when item.Text.Length == 0:
                    canvas.NativeImage(PaperSprite, x, y, width, height);
                    break;
                case UiItemKind.Panel:
                    canvas.NativeImage(PaperSprite, x, y + BandHeight, width, height - BandHeight);
                    canvas.NativeImage(BandSprite, x, y, width, BandHeight);
                    item.Node = canvas.Text(item.Text, x + 44, y, width - 60, BandHeight, 28, 0, TextPlace.Left);
                    break;
                case UiItemKind.Button:
                    canvas.NativeImage(ButtonSprite, x, y, width, height, item.Enabled ? item.Action : -1);
                    item.Node = canvas.Text(item.Text, x, y, width, height, 26, item.Enabled ? 0 : 2, TextPlace.Center);
                    break;
                case UiItemKind.Area:
                    canvas.HitArea(x, y, width, height, item.Action);
                    break;
                case UiItemKind.Header:
                    // The game's own header: the paper with the cloud, and the title picture on it.
                    canvas.NativeImage(HeaderSprite, x, y, 620, 108);
                    (x, width, height) = (x + 49, 400, 88);
                    item.Node = Picture(-1);
                    break;
            }
        }
    }
}
