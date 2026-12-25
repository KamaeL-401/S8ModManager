using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
using System.Text.Json;
using S8.Titles;

internal sealed class Preview : Form
{
    private readonly Dictionary<string, Bitmap> art = [];
    private int focus;
    private bool tour;
    private EstateState state = EstateState.Empty(27);
    private uint money = 10000;
    private int month = 207 * 12;
    private EstatePlan[] choices = [];
    private int selected, hovered = -1;
    private const int ListTop = 350;

    private Bitmap ImageFor(string key)
    {
        if (art.TryGetValue(key, out var image))
            return image;

        byte[] data = EstateScene.Texture(key);
        int width = 1 << (data[38] & 15), height = 1 << (data[38] >> 4);
        if (data[37] != 1 || width > 4096 || height > 4096 || data.Length != 56 + width * height * 4)
            throw new InvalidDataException(key);

        image = new Bitmap(width, height, PixelFormat.Format32bppArgb);
        var bits = image.LockBits(new(0, 0, width, height), ImageLockMode.WriteOnly, image.PixelFormat);
        Marshal.Copy(data, 56, bits.Scan0, data.Length - 56);
        image.UnlockBits(bits);

        return art[key] = image;
    }

    private Preview()
    {
        Text = "사당 〉 사유지     •     풍운 차기판    |    F2 저택    F3 완공    F4 공사    Space 다음 달    R 처음부터    Esc 뒤로";
        ClientSize = new(1280, 720);
        MinimumSize = new(810, 500);
        DoubleBuffered = true;
        BackColor = Color.Black;
        ResizeRedraw = true;
        StartPosition = FormStartPosition.CenterScreen;
    }

    private float Zoom => Math.Min(ClientSize.Width / 1920f, ClientSize.Height / 1080f);
    private Point Local(Point p) => new((int)((p.X - ClientSize.Width / 2f) / Zoom + 960),
        (int)((p.Y - ClientSize.Height / 2f) / Zoom + 540));

    protected override void OnPaint(PaintEventArgs e)
    {
        e.Graphics.TranslateTransform(ClientSize.Width / 2f - 960 * Zoom, ClientSize.Height / 2f - 540 * Zoom);
        e.Graphics.ScaleTransform(Zoom, Zoom);
        PaintPage(e.Graphics);
    }

    private void PaintPage(Graphics g)
    {
        g.InterpolationMode = InterpolationMode.HighQualityBicubic;
        g.TextRenderingHint = System.Drawing.Text.TextRenderingHint.AntiAliasGridFit;
        using var center = new StringFormat { Alignment = StringAlignment.Center };
        using var gold = new SolidBrush(Color.FromArgb(251, 222, 160));
        using var ink = new SolidBrush(Color.FromArgb(47, 34, 21));
        using var green = new SolidBrush(Color.FromArgb(18, 51, 48));
        using var shadow = new SolidBrush(Color.FromArgb(168, 9, 12, 11));
        using var trim = new Pen(gold, 2);

        void Label(string value, int x, int y, int size, Brush? color = null)
        {
            using var font =
                new Font("Batang", size, size >= 23 ? FontStyle.Bold : FontStyle.Regular, GraphicsUnit.Pixel);
            if (color != ink)
                g.DrawString(value, font, shadow, x + 1, y + 2, center);
            g.DrawString(value, font, color ?? Brushes.White, x, y, center);
        }

        foreach (var layer in EstateScene.Draw(state, "유비", "성도", money, month, focus, hovered, tour, true))
        {
            if (!layer.Visible) continue;
            if (layer.Font == 0)
                g.DrawImage(ImageFor(layer.Value), layer.X, layer.Y, layer.Width, layer.Height);
            else
                Label(layer.Value, layer.X, layer.Y, layer.Font, layer.Ink ? ink : Brushes.White);
        }

        void Button(int x, int y, string title)
        {
            g.FillRectangle(green, x - 92, y, 184, 60);
            g.DrawRectangle(trim, x - 92, y, 184, 60);
            Label(title, x, y + 15, 24, gold);
        }

        if (tour) return;

        g.DrawImage(ImageFor("status"), 1280, 961, 292, 70);
        Label($"{month / 12}년 {month % 12 + 1}월", 1426, 976, 23);
        g.DrawImage(ImageFor("button"), 1590, 958, 230, 76);
        Label("다음 달", 1705, 975, 25, gold);
        if (choices.Length == 0)
            return;

        g.FillRectangle(shadow, 0, 0, 1920, 1080);
        int foot = ListTop + 78 * choices.Length + 20;
        g.FillRectangle(green, 503, 245, 914, foot - 135);
        g.DrawRectangle(trim, 503, 245, 914, foot - 135);
        Label(choices[0].Slot == 0 ? "본채 관리" : $"별채 {choices[0].Slot} 건설", 960, 277, 33, gold);

        for (int i = 0; i < choices.Length; i++)
        {
            int y = ListTop + i * 78;
            if (i == selected)
                g.DrawRectangle(trim, 535, y, 850, 67);
            Label(choices[i].Name, 686, y + 17, 24, gold);
            Label(choices[i].Details, 1090, y + 20, 21);
        }

        Button(775, foot, "취소");
        Button(1145, foot, money >= choices[selected].Gold ? "결정" : "소지금 부족");
    }

    private static int SlotAt(Point p)
    {
        for (int i = 0; i < 5; i++)
        {
            var (x, y, w, h) = EstateScene.Bounds(i);
            if (new Rectangle(x, y, w, h).Contains(p))
                return i;
        }

        return -1;
    }

    protected override void OnMouseMove(MouseEventArgs e)
    {
        if (choices.Length != 0) return;

        var p = Local(e.Location);
        int slot = SlotAt(p);
        int action = new Rectangle(60,958,230,76).Contains(p) ? EstateScene.Back
            : new Rectangle(845,978,230,76).Contains(p) ? EstateScene.Tour
            : !tour && slot >= 0 ? EstateScene.Lot + slot : -1;
        Cursor = action >= 0 || (!tour && new Rectangle(1590,958,230,76).Contains(p)) ? Cursors.Hand : Cursors.Default;
        if (hovered == action) return;

        hovered = action;
        if (!tour && slot >= 0) focus = slot;
        Invalidate();
    }

    private void NextMonth() => state = state.At(++month);

    private void Sample(bool complete = false)
    {
        state = EstateState.Empty(27);
        money = 10000;
        month = 207 * 12;
        focus = 0;
        choices = [];
        tour = false;
        (int Slot, EstateBuilding Kind)[] steps = [
            (0, EstateBuilding.House), (1, EstateBuilding.Study), (0, EstateBuilding.Library),
            (0, EstateBuilding.House), (2, EstateBuilding.Garden)];
        if (complete)
            steps = [.. steps, (3, EstateBuilding.Yard), (0, EstateBuilding.House),
                (4, EstateBuilding.GuestHall), (1, EstateBuilding.Study), (1, EstateBuilding.Study),
                (0, EstateBuilding.Reception), (0, EstateBuilding.Pavilion)];

        foreach (var (slot, kind) in steps)
        {
            var plan = Estate.Options(state, slot).Single(p => p.Target.Kind == kind);
            state = Estate.Start(state, plan, month, money) ?? throw new InvalidOperationException(plan.Name);
            money -= plan.Gold;
            month += plan.Months;
            state = state.At(month);
        }
    }

    private void ConstructionSample()
    {
        Sample();
        var plan = Estate.Options(state, 0).Single(p => p.Target.Kind == EstateBuilding.House);
        state = Estate.Start(state, plan, month, money) ?? throw new InvalidOperationException(plan.Name);
        money -= plan.Gold;
    }

    private void Back()
    {
        if (choices.Length > 0)
            choices = [];
        else if (tour)
            tour = false;
        else
            Close();
    }

    private void ClickPage(Point p)
    {
        if (choices.Length > 0)
        {
            int foot = ListTop + 78 * choices.Length + 20;
            if (new Rectangle(683, foot, 184, 60).Contains(p))
                choices = [];
            else if (new Rectangle(1053, foot, 184, 60).Contains(p))
            {
                var plan = choices[selected];
                if (Estate.Start(state, plan, month, money) is { } next)
                {
                    state = next;
                    money -= plan.Gold;
                    choices = [];
                }
            }
            else if (p.X is >= 535 and <= 1385 && p.Y >= ListTop && p.Y < foot - 20)
                selected = (p.Y - ListTop) / 78;
        }
        else if (new Rectangle(60,958,230,76).Contains(p))
            Back();
        else if (new Rectangle(845,978,230,76).Contains(p))
            tour = !tour;
        else if (tour) return;
        else if (new Rectangle(1590,958,230,76).Contains(p))
            NextMonth();
        else if (SlotAt(p) is >= 0 and var slot)
        {
            focus = slot;
            choices = Estate.Options(state, slot).ToArray();
            selected = 0;
        }
    }

    protected override void OnMouseDown(MouseEventArgs e)
    {
        if (e.Button == MouseButtons.Right) Back();
        if (e.Button == MouseButtons.Left) ClickPage(Local(e.Location));
        Invalidate();
    }

    protected override void OnKeyDown(KeyEventArgs e)
    {
        if (e.KeyCode == Keys.Escape) Back();
        if (e.KeyCode == Keys.F2) Sample();
        if (e.KeyCode == Keys.F3) Sample(complete: true);
        if (e.KeyCode == Keys.F4) ConstructionSample();
        if (e.KeyCode == Keys.Space && !tour && choices.Length == 0) NextMonth();

        if (e.KeyCode == Keys.R)
        {
            tour = false;
            focus = 0;
            state = EstateState.Empty(27);
            choices = [];
            money = 10000;
            month = 207 * 12;
        }

        Invalidate();
    }

    protected override void Dispose(bool disposing)
    {
        if (disposing)
            foreach (var picture in art.Values)
                picture.Dispose();
        base.Dispose(disposing);
    }

    private void Verify(string output)
    {
        Directory.CreateDirectory(output);
        void Check(bool ok, string name)
        {
            if (!ok) throw new InvalidOperationException(name);
        }

        void Save(string name)
        {
            // Each visible action diamond must point at its own lot in both canvases.
            var badges = EstateScene.Draw(state, "유비", "성도", money, month, focus, hovered, tour, true)
                .Where(layer => layer.Font == 0 && layer.Width == layer.Height &&
                    layer.Width < 100 && layer.Value is not ("home" or "Carpenters")).ToArray();
            Check(badges.Length == state.Lots.Length, "missing lot marker");

            for (int i = 0; i < badges.Length; i++)
            {
                var b = badges[i];
                if (!b.Visible) continue;
                Check(SlotAt(new(b.X + 5, b.Y + b.Height / 2)) == i &&
                    SlotAt(new(b.X + b.Width - 5, b.Y + b.Height / 2)) == i, "marker hit test");
            }

            using var bmp = new Bitmap(1920, 1080);
            using var g = Graphics.FromImage(bmp);
            PaintPage(g);
            bmp.Save(Path.Combine(output, name + ".png"), ImageFormat.Png);
        }

        Point Center(int slot)
        {
            var (x, y, w, h) = EstateScene.Bounds(slot);
            return new(x + w / 2, y + h / 2);
        }

        string[] Visuals(EstateState source, bool viewing) =>
            EstateScene.Draw(source, "유비", "성도", money, month, focus, hovered, viewing, true)
                .Where(layer => layer.Visible && (layer.Value.StartsWith("Work", StringComparison.Ordinal)
                    && !layer.Value.StartsWith("Workshop", StringComparison.Ordinal) || layer.Value == "Carpenters"))
                .Select(layer => layer.Value).ToArray();
        void Pick(int slot, EstateBuilding kind)
        {
            ClickPage(Center(slot));
            int index = Array.FindIndex(choices, p => p.Target.Kind == kind);
            Check(index >= 0, kind.ToString());
            ClickPage(new(680, ListTop + index * 78 + 20));

            var option = choices[index];
            uint before = money;
            Check(Estate.Start(state, option, month, option.Gold - 1) is null, "insufficient funds");
            ClickPage(new(1145, ListTop + 78 * choices.Length + 40));
            Check(money == before - option.Gold && state.Work?.Target.Kind == kind, "decision");
            if (kind == EstateBuilding.House && option.Target.Level == 2) Save("Estate-Work");
            Check(Estate.Start(state, option, month, money) is null, "duplicate");
            Check(!Enumerable.Range(0, 5).Any(i => Estate.Options(state, i).Any()), "queue busy");
            Check(state.At(month + option.Months - 1).Work != null, "early completion");

            string? previous = null;
            for (int m = 0; m < option.Months; m++)
            {
                string visual = Visuals(state, false).Single();
                Check(visual != previous, "phase changed");
                previous = visual;
                state = JsonSerializer.Deserialize<EstateState>(JsonSerializer.Serialize(state))!;
                Check(Visuals(state, true).Single() == visual, "restored work and tour");
                if (kind == EstateBuilding.House && option.Months == 3)
                    Save($"Estate-Phase{m+1}");
                if (kind == EstateBuilding.Library) Save("Estate-Room");
                if (kind == EstateBuilding.Garden) Save("Estate-Pond");
                if (kind == EstateBuilding.Yard) Save("Estate-Yard");
                if (kind == EstateBuilding.Study && option.Months == 1) Save("Estate-Study");
                ClickPage(new(1670, 990));
            }

            Check(state.Work is null && ReferenceEquals(state.At(month), state), "finish once");
            Check(Visuals(state, false).Length == 0, "worksite cleared");
            if (kind == EstateBuilding.House && option.Months == 3)
                Save("Estate-Phase4");
        }

        var areas = new List<Rectangle>();
        for (int i = 0; i < 5; ++i)
        {
            var (x, y, w, h) = EstateScene.Bounds(i);
            var area = new Rectangle(x, y, w, h);
            Check(!areas.Any(area.IntersectsWith), "lot overlap");
            areas.Add(area);
        }

        Check(ImageFor("Workshop").Width == 512, "workshop image");
        Save("Estate-Start");
        Check(!Estate.Options(state, 1).Any(), "unbuilt");
        Pick(0, EstateBuilding.House);
        Check(state.Annexes == 2 && !Estate.Options(state, 3).Any(), "two slots");
        Pick(1, EstateBuilding.Study);
        Check(!Estate.Options(state, 2).Any(p => p.Target.Kind == EstateBuilding.Study), "unique");
        Pick(0, EstateBuilding.Library);
        Check(Estate.Options(state, 0).Count() == 1, "room cap");
        Pick(0, EstateBuilding.House);
        Pick(2, EstateBuilding.Garden);
        Check(state.Annexes == 3, "three slots");
        focus = 0;

        var snapshot = JsonSerializer.Serialize(state);
        Sample();
        Check(JsonSerializer.Serialize(state) == snapshot && money == 7900 && month == 207 * 12 + 6, "sample");
        Save("Estate");
        ClickPage(Center(4));
        Check(focus == 4 && choices.Length == 0, "locked");
        Save("Estate-Locked");
        ClickPage(Center(3));
        Check(choices.Length == 3, "available choices");
        Save("Estate-List");
        Back();
        Check(choices.Length == 0 && state.Work is null, "cancel");
        Pick(3, EstateBuilding.Yard);
        Pick(0, EstateBuilding.House);
        Check(state.Annexes == 4, "four slots");
        Pick(4, EstateBuilding.GuestHall);
        Pick(1, EstateBuilding.Study);
        Pick(1, EstateBuilding.Study);
        Check(!Estate.Options(state, 1).Any(), "max tier");
        Pick(0, EstateBuilding.Reception);
        Pick(0, EstateBuilding.Pavilion);
        Check(!Estate.Options(state, 0).Any(), "all rooms");
        snapshot = JsonSerializer.Serialize(state);
        Sample(complete: true);
        Check(JsonSerializer.Serialize(state) == snapshot, "complete sample");
        Save("Estate-Complete");
        focus = 2;
        Save("Estate-Garden");
        focus = 0;
        Check(EstateScene.Draw(state, "유비", "성도", money, month, 0, 0, false, false)
            .Any(layer => layer.Value == "성도 사당에서 건설 가능"), "away");
        ClickPage(new(960, 1010));
        ClickPage(Center(2));
        Check(tour && choices.Length == 0, "tour");
        Save("Estate-View");
        Back();
        Check(!tour, "return from tour");
        Check(money == 4250 && month == 208 * 12 + 6, "cost and duration");

        string report = $"PASS   {month}  {money}";
        ConstructionSample();
        Check(state.Work?.Target == new EstateLot(EstateBuilding.House, 3) && money == 6400, "F4");

        // Four close views from the same plot and the same running save, one month apart.
        using var sequence = new Bitmap(1680, 464);
        using var graphics = Graphics.FromImage(sequence);
        using var font = new Font("Batang", 24, FontStyle.Bold, GraphicsUnit.Pixel);
        using var align = new StringFormat { Alignment = StringAlignment.Center };
        graphics.Clear(Color.FromArgb(22, 38, 36));
        graphics.TextRenderingHint = System.Drawing.Text.TextRenderingHint.AntiAliasGridFit;
        string[] captions = ["기초 다지기", "골조 세우기", "지붕 마감", "대저택 준공"];

        for (int i = 0; i < captions.Length; ++i)
        {
            var saved = graphics.Save();
            graphics.SetClip(new Rectangle(i*420 + 2, 0, 416, 400));
            graphics.TranslateTransform(i*420 + 210 - 953, -136);
            PaintPage(graphics);
            graphics.Restore(saved);
            graphics.DrawString($"{month % 12 + 1}월    {captions[i]}", font, Brushes.Wheat,
                i*420 + 210, 416, align);
            if (i < 3) NextMonth();
        }

        Check(state.Lots[0].Level == 3 && state.Work == null, "F4 finish");
        sequence.Save(Path.Combine(output, "Estate-Construction.png"), ImageFormat.Png);
        File.WriteAllText(Path.Combine(output, "passed.txt"), report);
    }

    [STAThread]
    private static int Main(string[] args)
    {
        bool verify = args.Length == 2 && args[0] == "--verify";
        try
        {
            using var preview = new Preview();
            if (verify) preview.Verify(args[1]);
            else Application.Run(preview);
            return 0;
        }
        catch (Exception ex)
        {
            if (verify) Console.Error.WriteLine(ex);
            else MessageBox.Show(ex.Message);
            return 1;
        }
    }
}
