// out/soul/ui-study/v3/Program.csx(코덱스의 꿈 선택 설계)를 그대로 그려 게임 그림(g1t)으로 내보낸다.
// 실행 폴더는 설계 폴더(v3): 부품 그림·글꼴(font.bin)·shrine.png 를 그 자리 기준으로 읽는다.
// 인자: <출력 폴더> <dream-text.json> <dream-cards.png>
// 내보내는 것(12-17 정리): back.g1t(사당 바탕에 이름 줄·안내 글·화살표를 구운 한 장, 화면 전체에 펴 그림),
// cards.g1t(카드 22장과 작은 조각을 모은 4096x2048 묶음), atlas.json(묶음 안 자리와 꿈 이름).
// 확인 창은 게임 확인 창, 좌상단 제목은 게임 제목 띠에 「꿈 선택」 글자 그림(build-soul.py)을 끼우므로 여기서 그리지 않는다.
using System.Text.Json;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;

class Program
{
    const int AtlasWidth=4096,AtlasHeight=2048,CardWidth=372,CardHeight=608,Gap=4,PerRow=10;
    static string output="";

    static void Main(){
        output=Path.GetFullPath(Environment.GetCommandLineArgs()[1]);
        Directory.CreateDirectory(output);
        rows=JsonSerializer.Deserialize<string[][]>(File.ReadAllText(Environment.GetCommandLineArgs()[2]));
        Save("back",Back());

        var regions=new Dictionary<string,int[]>();
        using var atlas=new Bitmap(AtlasWidth,AtlasHeight);

        using(var g=Graphics.FromImage(atlas)){
            g.Clear(Color.Transparent);
            void Put(string name,Bitmap b,int x,int y){
                g.DrawImageUnscaled(b,x,y);
                regions[name]=[x,y,b.Width,b.Height];
                b.Dispose();
            }

            for(int k=0;k<22;k++){
                int i=k%11,x=k%PerRow*(CardWidth+Gap),y=k/PerRow*(CardHeight+Gap);
                Put((k<11?"dim":"hot")+i,Card(i,k>=11),x,y);
            }

            int top=3*(CardHeight+Gap);
            Put("mark",Paint(104,16,mg=>{
                using var pen=new Pen(C(0xf6cd7e),2);
                mg.DrawLine(pen,7,8,97,8);
                mg.FillPolygon(Brushes.Wheat,new Point[]{new(45,8),new(52,1),new(59,8),new(52,15)});
            }),0,top);

            // 투명 누름 칸: 가장자리 보간이 이웃을 끌어오지 않게 넉넉한 빈칸의 가운데만 쓴다.
            regions["clear"]=[200,top+8,8,8];
        }

        Save("cards",atlas);
        File.WriteAllText(Path.Combine(output,"atlas.json"),JsonSerializer.Serialize(new{
            width=AtlasWidth,height=AtlasHeight,names=rows.Select(r=>r[0]).ToArray(),regions}));
        Console.WriteLine($"back + cards({regions.Count}) -> {output}");
    }

    // 무압축 BGRA g1t. 크기는 2의 거듭제곱으로 늘려 담는다(바탕은 1920x1080 을 2048x2048 에 펴고, 판이 다시 펴 그린다).
    static void Save(string name,Bitmap b){
        int a=(int)Math.Ceiling(Math.Log2(b.Width)),d=(int)Math.Ceiling(Math.Log2(b.Height)),w=1<<a,h=1<<d;
        using var tex=w==b.Width&&h==b.Height?new Bitmap(b):Paint(w,h,g=>g.DrawImage(b,0,0,w,h));
        var bytes=new byte[56+4*w*h];
        Convert.FromHexString(
            "47543147303630303800080020000000010000000a00000000000000000000000400000010018900111021100c0000000000000000000001").CopyTo(bytes,0);
        BitConverter.GetBytes(bytes.Length).CopyTo(bytes,8);
        bytes[38]=(byte)(a+d*16);

        var bits=tex.LockBits(new(0,0,w,h),ImageLockMode.ReadOnly,PixelFormat.Format32bppArgb);
        Marshal.Copy(bits.Scan0,bytes,56,bytes.Length-56);
        tex.UnlockBits(bits);
        File.WriteAllBytes(Path.Combine(output,name+".g1t"),bytes);
        b.Dispose();
    }

    static Bitmap Back()=>Paint(1920,1080,g=>{
        using(var shrine=new Bitmap("../shrine.png"))g.DrawImage(shrine,0,0,1920,1080);
        using var veil=new SolidBrush(C(0x190f09,64));
        g.FillRectangle(veil,0,0,1920,1080);
        using var pen=new Pen(C(0xc2a369,170),2);
        for(int j=0;j<11;j++)Ink(g,rows[j][0],410+j*110,929,26,0xefe0c6,100,true);
        g.DrawLine(pen,340,895,1580,895);
        Ink(g,"카드를 두 번 눌러 꿈을 정하십시오",960,1012,24,0xe5d6bd,900,true);

        foreach(int x in new[]{79,1841}){
            int dir=x==79?1:-1;
            using var gold=new Pen(C(0xffe1a1),5);
            g.DrawLines(gold,new Point[]{new(x+dir*13,502),new(x-dir*10,531),new(x+dir*13,560)});
        }
    });
    static string[][] rows;
    static byte[] font=File.ReadAllBytes("font.bin");
    static Bitmap art=new(Environment.GetCommandLineArgs()[3]);

    static Color C(int rgb,int a=255)=>Color.FromArgb(a,Color.FromArgb(rgb));

    static Bitmap Paint(int w,int h,Action<Graphics> draw){
        var b=new Bitmap(w,h);
        using var g=Graphics.FromImage(b);
        g.InterpolationMode=System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic;
        g.SmoothingMode=System.Drawing.Drawing2D.SmoothingMode.AntiAlias;
        draw(g);

        return b;
    }

    static void Ink(Graphics g,string s,int cx,int cy,int size,int color,int max=1800,bool shadow=false){
        int t=BitConverter.ToInt32(font,36),data=BitConverter.ToInt32(font,20),x=0;
        using Bitmap mask=new(80*s.Length,80);

        foreach(char ch in s){
            if(ch==' '){
                x+=23;
                continue;
            }

            int i=t+131072+12*BitConverter.ToUInt16(font,t+2*ch),w=font[i],h=font[i+1],
                o=data+BitConverter.ToInt32(font,i+8);
            for(int j=0;j<w*h;j++){
                int a=(font[o+j/2]>>(j%2==0?4:0)&15)*17;
                if(a>0)mask.SetPixel(x+j%w,j/w,C(color,a));
            }

            x+=font[i+4];
        }

        int width=Math.Min(max,x*size/64);
        if(shadow)Ink(g,s,cx+1,cy+2,size,0x140e0a,max);
        g.DrawImage(mask,new Rectangle(cx-width/2,cy-size/2,width,size),0,0,x,64,GraphicsUnit.Pixel);
    }

    static void Paper(Graphics g,int x,int y,int w,int h){
        g.DrawImage(art,new Rectangle(x,y,w,h),1100,750,320,310,GraphicsUnit.Pixel);
        using var wash=new SolidBrush(C(0xfffdf7,151));
        g.FillRectangle(wash,x,y,w,h);
    }

    static Bitmap Card(int i,bool hot){
        void Letter(Graphics g,string key,int x,int y){
            using var text=new Bitmap(key+".png");
            g.DrawImageUnscaled(text,x-text.Width/2,y-text.Height/2);
        }

        var b=Paint(372,608,g=>{
            Paper(g,0,0,372,95);
            g.DrawImage(art,new Rectangle(0,82,372,526),i%4*362+58,i/4*362+6,246,350,GraphicsUnit.Pixel);
            using var line=new Pen(C(hot?0xffd36a:0xb29a70),3);
            g.DrawLine(line,0,80,372,80);
            Letter(g,"Name"+i,186,49);

            if(!hot){
                using var shade=new SolidBrush(C(0x19141c,68));
                g.FillRectangle(shade,0,0,372,608);
                return;
            }

            using var grad=
                new System.Drawing.Drawing2D.LinearGradientBrush(new Rectangle(0,361,372,247),C(0x1c1008,0),
                    C(0x180f09,235),90f);
            g.FillRectangle(grad,0,362,372,245);
            using var panel=new SolidBrush(C(0x281f1e,213));
            g.FillRoundedRectangle(panel,new Rectangle(3,455,366,110),new Size(8,8));
            g.DrawRoundedRectangle(Pens.Tan,new Rectangle(3,455,366,110),new Size(8,8));
            using var brush=new SolidBrush(C(0x742718,242));

            Random rnd=new(4);
            for(int j=0;j<34;j++)g.FillRectangle(brush,10+rnd.Next(14),438+j,139+rnd.Next(24),1);
            Letter(g,"CardCaption",92,455);
            Letter(g,"Goal"+i,186,493);
            Letter(g,"Related"+i,186,533);
        });
        Random random=new(i+42);
        double jitter=0;

        for(int x=0;x<372;x++){
            jitter=jitter*.90+random.NextDouble()*4-2;
            double edge=1-Math.Min(1,Math.Min(x,371-x)/53.0);
            double top=13+edge*edge*45+jitter+3*Math.Sin(x*.12),bottom=599-edge*edge*26+jitter*1.5;

            for(int y=0;y<608;y=y==77?530:y+1){
                double alpha=Math.Clamp(Math.Min((y-top)/5,(bottom-y)/(hot?9:26))+random.NextDouble()*.25,0,1);
                if(alpha<1)b.SetPixel(x,y,Color.FromArgb((int)(255*alpha),b.GetPixel(x,y)));
            }
        }

        return b;
    }
}
