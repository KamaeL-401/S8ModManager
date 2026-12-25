using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.IO.Compression;
using System.Runtime.InteropServices;

// The painter uses design coordinates. Each texture gets its own power-of-two G1T surface.
string folder = args[0];
using var garden = new Bitmap(Path.Combine(folder, "garden.png"));
using var houses = new Bitmap(Path.Combine(folder, "houses.png"));
using var works = new Bitmap(Path.Combine(folder, "works.png"));
using var output = new ZipArchive(File.Create(args[1]), ZipArchiveMode.Create);

void Paint(string key, int w, int h, int logW, int logH, Action<Graphics> draw)
{
    int width = 1 << logW, height = 1 << logH;
    using var bitmap = new Bitmap(width, height, PixelFormat.Format32bppArgb);

    using (var g = Graphics.FromImage(bitmap))
    {
        g.ScaleTransform(width / (float)w, height / (float)h);
        g.InterpolationMode = InterpolationMode.HighQualityBicubic;
        g.SmoothingMode = SmoothingMode.AntiAlias;
        g.PixelOffsetMode = PixelOffsetMode.HighQuality;
        draw(g);
    }

    byte[] header =
        Convert.FromHexString(
            "47543147303630303800800020000000010000000A0000000000000000000000040000001001AB00111021100C0000000000000000000001");
    byte[] pixels = new byte[4 * width * height];
    BitConverter.GetBytes(header.Length + pixels.Length).CopyTo(header, 8);
    header[38] = (byte)(logW + (logH << 4));

    var bits = bitmap.LockBits(new(0,0,width,height), ImageLockMode.ReadOnly, bitmap.PixelFormat);
    Marshal.Copy(bits.Scan0, pixels, 0, pixels.Length);
    bitmap.UnlockBits(bits);
    using var stream = output.CreateEntry(key).Open();
    stream.Write(header);
    stream.Write(pixels);
}

Color brass = Color.FromArgb(189,149,82), light = Color.FromArgb(246,221,163), ink = Color.FromArgb(54,38,22);
using var trim = new Pen(brass, 3);
using var edge = new Pen(ink, 4);
using var glint = new Pen(light, 1.5f);
using var gold = new SolidBrush(light);

void Plate(Graphics g, int x, int y, int w, int h, bool paper = false, bool lit = false)
{
    var top = paper ? Color.FromArgb(255,238,194) : lit ? Color.FromArgb(115,57,32) : Color.FromArgb(252,37,57,54);
    var bottom = paper ? Color.FromArgb(222,187,130) : lit ? Color.FromArgb(76,27,19) : Color.FromArgb(251,13,25,29);
    using var fill = new LinearGradientBrush(new Rectangle(x,y,w,h),top,bottom,90);
    using var shade = new SolidBrush(Color.FromArgb(86,27,16,10));
    g.FillRectangle(shade,x-2,y+4,w+4,h+3);
    g.FillRectangle(fill,x,y,w,h);
    g.DrawRectangle(edge,x,y,w,h);
    g.DrawRectangle(trim,x+3,y+3,w-6,h-6);
    g.DrawRectangle(paper ? Pens.SaddleBrown : glint,x+8,y+8,w-16,h-16);
    if (w <= 60) return;

    foreach (int dx in new[]{-1,1})
    foreach (int dy in new[]{-1,1})
    {
        var state = g.Save();
        g.TranslateTransform(x+(dx<0?w:0),y+(dy<0?h:0));
        g.ScaleTransform(dx,dy);
        g.DrawLines(paper ? edge : trim, new Point[]{new(8,24),new(17,24),new(17,17),new(24,17),new(24,8)});
        g.Restore(state);
    }
}

Paint("grounds",1920,1080,11,10,g=>{
    g.DrawImage(garden,0,0,1920,1080);
    using var dark = new Pen(Color.FromArgb(61,42,27),31);
    using var pattern = new Pen(Color.FromArgb(203,163,99),3);
    g.DrawRectangle(dark,14,14,1892,1052);
    g.DrawRectangle(trim,2,2,1916,1076);
    g.DrawRectangle(trim,26,26,1868,1028);
    g.DrawRectangle(glint,31,31,1858,1018);

    foreach (int side in new[]{0,1,2,3})
    {
        var state = g.Save();
        g.TranslateTransform(side is 1 or 2 ? 1920 : 0, side >= 2 ? 1080 : 0);
        g.RotateTransform(side*90);
        for(int x=30;x<(side%2==0?1890:1050);x+=30)
            g.DrawLines(pattern,new Point[]{new(x,7),new(x+22,7),new(x+22,21),new(x+7,21),new(x+7,14),new(x+15,14)});
        g.Restore(state);
    }
});
Paint("title",540,98,9,7,g=>Plate(g,6,3,528,85,true));
Paint("info",414,284,9,8,g=>{
    Plate(g,6,3,402,271);
    g.DrawLine(glint,35,83,379,83);
    g.DrawLine(glint,35,202,379,202);
    foreach (int y in new[]{117,165})
        g.FillPolygon(gold,new Point[]{new(39,y-5),new(44,y),new(39,y+5),new(34,y)});
});
Paint("strip",330,64,9,6,g=>Plate(g,6,3,318,51,true));
Paint("status",350,70,9,7,g=>Plate(g,6,3,338,57));

foreach (bool lit in new[]{false,true})
{
    Paint(lit?"button-on":"button",230,76,8,7,g=>Plate(g,6,3,218,63,false,lit));
    foreach(string glyph in new[]{"plus","lock","done","clock","home","wait"})
        Paint(glyph+(lit?"-on":""),96,96,7,7,g=>{
            var state = g.Save();
            g.TranslateTransform(48,46);
            g.RotateTransform(45);
            Plate(g,-30,-30,60,60,false,lit);
            g.Restore(state);
            using var p = new Pen(glyph is "wait" or "lock" ? Color.Silver : light, 4);

            if (glyph=="plus")
            {
                g.DrawLine(p,34,46,62,46);
                g.DrawLine(p,48,32,48,60);
            }

            if (glyph=="lock")
            {
                g.DrawArc(p,40,30,16,20,180,180);
                g.FillRectangle(Brushes.Silver,35,40,26,19);
                g.FillEllipse(Brushes.Black,45,45,6,9);
            }

            if (glyph=="done") g.DrawLines(p,new Point[]{new(35,46),new(45,55),new(62,35)});
            if (glyph=="clock")
            {
                g.DrawEllipse(p,34,32,28,28);
                g.DrawLine(p,48,35,48,46);
                g.DrawLine(p,48,46,55,50);
            }

            if (glyph=="wait")
            {
                g.FillRectangle(Brushes.Silver,38,35,7,22);
                g.FillRectangle(Brushes.Silver,51,35,7,22);
            }

            if (glyph=="home") {
                g.DrawLines(p,new Point[]{new(30,44),new(48,32),new(66,44)});
                g.DrawLine(p,30,45,66,45);
                for(int x=37;x<=59;x+=11) g.DrawLine(p,x,46,x,58);
                g.DrawLine(p,32,59,64,59);
            }
        });
}

// Fade the pale paper fringe of the atlas on upload, keeping opaque walls and roof details.
using var tiles = new ImageAttributes();
tiles.SetColorMatrix(new ColorMatrix(new float[][] {
    [0.95f, 0, 0, -2.6f, 0],
    [0, 0.96f, 0, -5.5f, 0],
    [0, 0, 0.93f, -1.1f, 0],
    [0, 0, 0, 15, 0],
    [0, 0, 0, -5.8f, 1]
}));
using var siteColors = new ImageAttributes();

siteColors.SetColorMatrix(new ColorMatrix { Matrix00 = .94f, Matrix11 = .95f, Matrix22 = .93f,
    Matrix33 = 1.1f, Matrix43 = -.035f });
PackSites(houses, tiles, ["House1","House2","House3","Study","GuestHall","Yard","Garden","Workshop"]);
PackSites(works, siteColors, ["WorkHouseBase","WorkHouseFrame","WorkHouseRoof",
    "WorkHallBase","WorkHallFrame","WorkHallRoof","WorkYard","WorkGarden","Carpenters"]);

void PackSites(Bitmap atlas, ImageAttributes colors, string[] names)
{
    int cell = atlas.Width / 3;
    for (int i = 0; i < names.Length; i++)
    foreach (bool left in new[] { false, true })
    {
        if (i < 3 && !left || names[i] == "Carpenters" && left) continue;
        Paint(names[i] + (left ? "-left" : ""), 400, 400, 9, 9, g =>
        {
            DrawSite(g, atlas, colors, i, cell, left);
        });
    }
}

void DrawSite(Graphics g, Bitmap atlas, ImageAttributes colors, int i, int cell, bool left)
{
        using var path = new GraphicsPath();
        path.AddEllipse(-6, 166, 410, 222);

        using var brush = new PathGradientBrush(path)
        {
            CenterColor = Color.FromArgb(178, 53, 41, 17),
            SurroundColors = [Color.Transparent]
        };

        g.FillPath(brush, path);
        if (left)
        {
            g.TranslateTransform(400, 0);
            g.ScaleTransform(-1, 1);
        }

        g.DrawImage(atlas, new Rectangle(0, 0, 400, 400),
            i % 3 * cell, i / 3 * cell, cell, cell, GraphicsUnit.Pixel, colors);
}
