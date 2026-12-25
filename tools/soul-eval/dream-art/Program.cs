using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
using System.Text.Json;

var output = args[0];
Directory.CreateDirectory(output);
var rows = JsonSerializer.Deserialize<string[][]>(File.ReadAllText(args[1]));
const string source = "src/mods/S8.Pungun.Soul/";
const string titles = "src/scripting/managed/S8.Titles/assets/lineage-";
using var art = new Bitmap(source + "dream-cards.png");
using var sky = new Bitmap(source + "dream-sunset.png");
var gold = Color.FromArgb(255,221,139);
var ivory = Color.FromArgb(255,244,218);
var random = new Random(8);
var layers = new Dictionary<string,Bitmap>();

Graphics Layer(string name, int w, int h)
{
    var g = Graphics.FromImage(layers[name] = new Bitmap(w,h));
    g.InterpolationMode = InterpolationMode.HighQualityBicubic;
    g.TextRenderingHint = System.Drawing.Text.TextRenderingHint.AntiAliasGridFit;
    g.SmoothingMode = SmoothingMode.AntiAlias;

    return g;
}

void Label(Graphics g, string s, int x, int y, int size, Color color, bool title=false)
{
    using var font = new Font(title ? "궁서" : "바탕", size, FontStyle.Bold, GraphicsUnit.Pixel);
    using var format = new StringFormat { Alignment=StringAlignment.Center, LineAlignment=StringAlignment.Center };
    using var brush = new SolidBrush(color);
    if(color != Color.Black) g.DrawString(s,font,Brushes.Black,x+2,y+3,format);
    g.DrawString(s,font,brush,x,y,format);
}

void Ink(Graphics g,int x,int y,int w,int h)
{
    using var ink = new Pen(Color.FromArgb(232,19,15,14),2);
    for(int i=0;i<h;i++)
    {
        int a=x-i/3, b=x+w-i/3;
        g.DrawLine(ink,a+random.Next(40),y+i,b-random.Next(40),y+i);
    }
}

void Diamond(Graphics g,int x,int y,int r)
{
    Point[] p = [new(x-r,y),new(x,y-r),new(x+r,y),new(x,y+r)];
    g.FillPolygon(Brushes.Goldenrod,p);
    using var edge = new Pen(ivory,2);
    g.DrawPolygon(edge,p);
}

using var line = new Pen(gold,2);

using(var g=Layer("back",1920,1080))
{
    g.DrawImage(sky,0,0,1920,1080);
    Label(g,"그대는 난세에서 무엇을 바라느냐.",960,58,61,ivory,true);
    Ink(g,245,111,1450,63);
    foreach(int y in new[]{113,173}) g.DrawLine(line,278,y,1642,y);
    for(int i=0;i<11;i++) Label(g,rows[i][0],360+120*i,143,31,ivory);
    Ink(g,375,732,1234,193);
    g.DrawLine(line,530,816,1390,816);
    Diamond(g,960,816,7);
}

for(int i=0;i<11;i++)
{
    var r=rows[i];
    using var g=Layer($"card{i}",316,476);
    g.DrawImage(art,new Rectangle(0,0,316,476),new Rectangle(1090,730,350,350),GraphicsUnit.Pixel);
    g.DrawImage(art,new Rectangle(8,83,300,384),new Rectangle(i%4*362+42,i/4*362+5,278,352),GraphicsUnit.Pixel);
    using var edge = new Pen(Color.FromArgb(139,92,48),2);
    g.DrawRectangle(edge,5,5,306,466);
    Label(g,r[0],158,45,54,Color.Black,true);
    using var d=Layer($"detail{i}",1152,180);
    Label(d,r[1],576,40,39,gold);
    Label(d,$"뜻이 가까운 꿈   {r[2]}     ·     뜻이 먼 꿈   {r[3]}",576,114,31,ivory);
    Label(d,"꿈이 가까울수록 장수 간의 상성에 유리합니다.",576,156,26,ivory);
}

using(var g=Layer("frame",336,510))
{
    for(int j=18;j>=4;j-=2)
    {
        using var pen=new Pen(Color.FromArgb(j==4?255:50,255,183,28),j);
        g.DrawRectangle(pen,9,21,318,478);
    }

    g.DrawRectangle(line,13,25,310,470);
    Diamond(g,168,21,18);
}

using(var g=Layer("marker",88,18))
{
    g.DrawLine(line,0,9,88,9);
    Diamond(g,44,9,8);
}

// Native canvas uses uncompressed single-mip BGRA, power-of-two dimensions.
var header=File.ReadAllBytes(titles+"button-decide.g1t")[..56];

foreach(var (name,b) in layers)
{
    int x=(int)Math.Ceiling(Math.Log2(b.Width)), y=(int)Math.Ceiling(Math.Log2(b.Height));
    using var tex=new Bitmap(1<<x,1<<y);

    using(var g=Graphics.FromImage(tex))
    {
        g.InterpolationMode=InterpolationMode.HighQualityBicubic;
        g.DrawImage(b,0,0,tex.Width,tex.Height);
    }

    var data=tex.LockBits(new Rectangle(0,0,tex.Width,tex.Height),ImageLockMode.ReadOnly,PixelFormat.Format32bppArgb);
    var bytes=new byte[56+data.Stride*tex.Height];
    header.CopyTo(bytes,0);
    BitConverter.GetBytes(bytes.Length).CopyTo(bytes,8);
    bytes[38]=(byte)(16*y+x);
    Marshal.Copy(data.Scan0,bytes,56,bytes.Length-56);
    tex.UnlockBits(data);
    File.WriteAllBytes(Path.Combine(output,name+".g1t"),bytes);
}

foreach(var (name,resource) in new[]{("left","arrow-left"),("right","arrow-right"),("decide","button-decide")})
    File.Copy(titles+resource+".g1t",Path.Combine(output,name+".g1t"),true);

foreach(int i in new[]{1,5,10})
{
    using var preview=new Bitmap(1920,1080);
    using var g=Graphics.FromImage(preview);

    void Draw(string name,int x,int y,int w,int h)
    {
        var bytes=File.ReadAllBytes(Path.Combine(output,name+".g1t"));
        int width=1<<(bytes[38]&15),height=1<<(bytes[38]>>4);
        if(bytes[37]!=1 || bytes.Length!=56+width*height*4) throw new InvalidDataException(name);

        using var t=new Bitmap(width,height);
        var data=t.LockBits(new Rectangle(0,0,width,height),ImageLockMode.WriteOnly,PixelFormat.Format32bppArgb);
        Marshal.Copy(bytes,56,data.Scan0,bytes.Length-56);
        t.UnlockBits(data);
        g.DrawImage(t,x,y,w,h);
    }

    Draw("back",0,0,1920,1080);
    int X(int j)=>(j>=8?466:298)+336*(j%4);
    for(int j=0;j<11;j++) if(j/4==i/4) Draw($"card{j}",X(j),220,316,476);
    Draw("frame",X(i)-10,198,336,510);
    Draw("marker",316+120*i,161,88,18);
    Draw($"detail{i}",384,738,1152,180);
    Draw("left",191,405,68,86);
    Draw("right",1661,405,68,86);
    Draw("decide",849,966,222,70);
    preview.Save(Path.Combine(output,"..","..",$"dream-page-{i/4+1}.png"),ImageFormat.Png);
}

foreach(var b in layers.Values) b.Dispose();
