using System.Drawing.Drawing2D;

namespace Wind;

// 세력 색으로 칠한 전국도. 도시를 누르면 고르고, 오른쪽 세력 목록에서 붓을 들면 누른 도시의 주인을 바꾼다.
sealed class ScenarioMap : Control
{
    internal sealed record Owner(int Id,string Name,Color Color,int Cities);
    internal const int NoBrush=-1;
    // 땅이 있는 부분만 크게 보여 주고, 땅이 없는 왼쪽 위에 세력 목록을 둔다.
    static readonly Rectangle view=new(98,0,1512,ScenarioMapArt.Height);
    const int ListX=106,ListWidth=236,ListTop=14,ListBottom=602,RowHeight=28,Dot=7;

    readonly ScenarioMapArt art;
    string[] names=[];
    int[] officers=[],owners=[];
    Owner[] legend=[];
    Bitmap? painted,scaled;
    int hover,scroll;
    internal int Chosen {get;private set;}
    internal int Brush {get;private set;}=NoBrush;
    internal event Action<int>? Picked;
    internal event Action<int>? Painted;
    internal event Action<int,int[]>? Dropped;

    internal ScenarioMap(ScenarioMapArt art)
    {
        this.art=art;
        AccessibleName="도시 지도";
        SetStyle(ControlStyles.AllPaintingInWmPaint|ControlStyles.OptimizedDoubleBuffer|ControlStyles.UserPaint|ControlStyles.ResizeRedraw|ControlStyles.Selectable,true);
        AllowDrop=true;
    }

    // 도시 번호를 첨자로 쓰며 0번은 비워 둔다.
    internal void Bind(string[] names,int[] owners,int[] officers,Owner[] legend,int chosen)
    {
        bool same=chosen==Chosen && painted!=null && owners.SequenceEqual(this.owners)
            && legend.SequenceEqual(this.legend);
        (this.names,this.owners,this.officers,this.legend,Chosen)=(names,owners,officers,legend,chosen);
        if(legend.All(o=>o.Id!=Brush))Brush=NoBrush;
        scroll=Math.Clamp(scroll,0,Math.Max(0,legend.Length+1-Rows));

        if(!same)
        {
            var colors=legend.ToDictionary(o=>o.Id,o=>o.Color);
            painted?.Dispose();
            scaled?.Dispose();
            scaled=null;
            painted=art.Paint([..owners.Select(o=>colors.GetValueOrDefault(o,Color.LightGray))],chosen);
        }

        Invalidate();
    }

    static int Rows=>(ListBottom-ListTop)/RowHeight;
    float Ratio=>Math.Min(Width/(float)view.Width,Height/(float)view.Height);
    PointF Origin=>new((Width-view.Width*Ratio)/2,(Height-view.Height*Ratio)/2);
    Point ToArt(Point at)=>Ratio<=0?new(-1,-1):new(view.X+(int)((at.X-Origin.X)/Ratio),(int)((at.Y-Origin.Y)/Ratio));
    internal Point FromArt(Point at)=>new((int)(Origin.X+(at.X-view.X)*Ratio),(int)(Origin.Y+at.Y*Ratio));
    internal Point PlaceOf(int city)=>FromArt(art.Markers[city]);

    // 표식이 작은 영역이나 섬에 있어도 눌리도록 표식 둘레를 먼저 본다.
    int CityAt(Point screen)
    {
        const int Near=16;
        var at=ToArt(screen);
        if(!view.Contains(at) || at.X<ListX+ListWidth && at.Y<ListBottom)return 0;

        int near=Enumerable.Range(1,Math.Max(0,names.Length-1)).MinBy(i=>Away(i,at));
        return near>0 && Away(near,at)<=Near*Near?near:art.CityAt(at.X,at.Y);
    }

    int Away(int city,Point at)=>
        (art.Markers[city].X-at.X)*(art.Markers[city].X-at.X)+(art.Markers[city].Y-at.Y)*(art.Markers[city].Y-at.Y);

    // 목록의 첫 줄은 붓을 내려놓는 「도시 고르기」다.
    int RowAt(Point screen)
    {
        var at=ToArt(screen);
        if(at.X<ListX || at.X>=ListX+ListWidth || at.Y<ListTop)return -1;

        int row=(at.Y-ListTop)/RowHeight;
        if(row==Rows-1 && row+scroll<legend.Length)return -1;

        return row<Rows && row+scroll<=legend.Length?row+scroll:-1;
    }

    internal void Hold(int brush)
    {
        Brush=brush;
        Cursor=brush==NoBrush?Cursors.Default:Cursors.Cross;
        Invalidate();
    }

    protected override void OnMouseMove(MouseEventArgs e)
    {
        base.OnMouseMove(e);
        Over(CityAt(e.Location));
    }

    void Over(int city){
        if(city!=hover)
    {
        hover=city;
        Invalidate();
    }}

    protected override void OnMouseLeave(EventArgs e)
    {
        base.OnMouseLeave(e);
        Over(0);
    }

    protected override void OnMouseWheel(MouseEventArgs e)
    {
        base.OnMouseWheel(e);
        int next=Math.Clamp(scroll-Math.Sign(e.Delta)*3,0,Math.Max(0,legend.Length+1-Rows));
        if(next!=scroll)
        {
            scroll=next;
            Invalidate();
        }
    }

    protected override void OnMouseDown(MouseEventArgs e)
    {
        base.OnMouseDown(e);
        Focus();
        if(e.Button==MouseButtons.Right)
        {
            Hold(NoBrush);
            return;
        }

        if(e.Button!=MouseButtons.Left)return;

        if(RowAt(e.Location) is >=0 and int row)
        {
            Hold(row==0?NoBrush:legend[row-1].Id);
            return;
        }

        int city=CityAt(e.Location);
        if(city==0)return;

        if(Brush==NoBrush)Picked?.Invoke(city);
        else Painted?.Invoke(city);
    }

    protected override void OnKeyDown(KeyEventArgs e)
    {
        base.OnKeyDown(e);
        if(e.KeyCode==Keys.Escape)Hold(NoBrush);
    }

    protected override void OnDragOver(DragEventArgs e)
    {
        base.OnDragOver(e);
        int city=CityAt(PointToClient(new(e.X,e.Y)));
        e.Effect=city>0 && e.Data?.GetDataPresent(typeof(int[]))==true?DragDropEffects.Move:DragDropEffects.None;
        Over(city);
    }

    protected override void OnDragDrop(DragEventArgs e)
    {
        base.OnDragDrop(e);
        int city=CityAt(PointToClient(new(e.X,e.Y)));
        if(city>0 && e.Data?.GetData(typeof(int[])) is int[] people)Dropped?.Invoke(city,people);
    }

    protected override void OnPaint(PaintEventArgs e)
    {
        var g=e.Graphics;
        g.Clear(Parent?.BackColor??Color.Black);
        if(painted==null || Ratio<=0)return;

        var area=Rectangle.Round(new RectangleF(Origin,new SizeF(view.Width*Ratio,view.Height*Ratio)));
        if(area.Width<1 || area.Height<1)return;

        if(scaled?.Size!=area.Size)
        {
            scaled?.Dispose();
            scaled=new(area.Width,area.Height,System.Drawing.Imaging.PixelFormat.Format32bppPArgb);
            using var s=Graphics.FromImage(scaled);
            s.InterpolationMode=InterpolationMode.HighQualityBicubic;
            s.PixelOffsetMode=PixelOffsetMode.HighQuality;
            s.DrawImage(painted,new Rectangle(Point.Empty,area.Size),view,GraphicsUnit.Pixel);
        }

        g.DrawImageUnscaled(scaled,area.Location);
        g.SmoothingMode=SmoothingMode.AntiAlias;
        float size=Math.Clamp(18*Ratio,10,28);
        using var font=new Font("맑은 고딕",size,FontStyle.Bold,GraphicsUnit.Pixel);

        float dot=Dot*Ratio;
        for(int id=1;id<names.Length;id++)
        {
            bool active=id==Chosen || id==hover;
            var at=PlaceOf(id);
            float wide=active?dot*1.6f:dot;
            using(var fill=new SolidBrush(active?Color.Gold:Color.White))g.FillEllipse(fill,at.X-wide,at.Y-wide,
                2*wide,2*wide);
            g.DrawEllipse(Pens.Black,at.X-wide,at.Y-wide,2*wide,2*wide);
        }

        // 가까운 도시끼리 이름이 겹치지 않도록 표식의 아래, 위, 오른쪽, 왼쪽 가운데 가장 덜 가리는 자리에 쓴다.
        var taken=Enumerable.Range(1,Math.Max(0,names.Length-1)).Select(id=>{
            var at=PlaceOf(id);
            return new RectangleF(at.X-dot,at.Y-dot,2*dot,2*dot);
        }).ToList();
        for(int id=1;id<names.Length;id++)
        {
            string text=officers[id]>0?$"{names[id]} {officers[id]}":names[id];
            var at=PlaceOf(id);
            var need=TextRenderer.MeasureText(g,text,font,Size.Empty,
                TextFormatFlags.NoPadding|TextFormatFlags.NoPrefix);
            float gap=dot*1.2f;
            RectangleF[] spots=
                [new(at.X-need.Width/2f,at.Y+gap,need.Width,need.Height),
                    new(at.X-need.Width/2f,at.Y-gap-need.Height,need.Width,need.Height),
                new(at.X+gap,at.Y-need.Height/2f,need.Width,need.Height),
                new(at.X-gap-need.Width,at.Y-need.Height/2f,need.Width,need.Height)];

            var spot=spots.MinBy(s=>taken.Sum(t=>{
                var hit=RectangleF.Intersect(s,t);
                return hit.Width*hit.Height;
            }));
            taken.Add(spot);
            Letters(g,font,text,new(spot.X+spot.Width/2,spot.Y),id==Chosen || id==hover?Color.Gold:Color.White);
        }

        DrawLegend(g);
    }

    // 어느 세력 색 위에서도 읽히도록 검은 테두리를 두른다.
    static void Letters(Graphics g,Font font,string text,PointF top,Color color)
    {
        using var path=new GraphicsPath();
        using var center=new StringFormat{Alignment=StringAlignment.Center};
        path.AddString(text,font.FontFamily,(int)font.Style,font.Size,top,center);
        using var edge=new Pen(Color.FromArgb(230,12,14,18),Math.Max(2.5f,font.Size/5)){LineJoin=LineJoin.Round};
        using var fill=new SolidBrush(color);
        g.DrawPath(edge,path);
        g.FillPath(fill,path);
    }

    void DrawLegend(Graphics g)
    {
        var board=new Rectangle(FromArt(new(ListX,ListTop-6)),
            new Size((int)(ListWidth*Ratio),(int)((Math.Min(Rows,legend.Length+1)*RowHeight+12)*Ratio)));
        using(var shade=new SolidBrush(Color.FromArgb(205,20,22,26)))g.FillRectangle(shade,board);
        int height=(int)(RowHeight*Ratio);
        using var font=new Font("맑은 고딕",Math.Max(9,16*Ratio),FontStyle.Bold,GraphicsUnit.Pixel);

        const TextFormatFlags flags=
            TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.EndEllipsis|TextFormatFlags.NoPrefix;
        for(int i=scroll;i<=legend.Length && i-scroll<Rows;i++)
        {
            var item=i==0?null:legend[i-1];
            var row=new Rectangle(board.X,FromArt(new(0,ListTop+(i-scroll)*RowHeight)).Y,board.Width,height);
            if(i-scroll==Rows-1 && i<legend.Length)
            {
                TextRenderer.DrawText(g,$"아래로 {legend.Length-i+1}개 더",font,row,Color.Gold,
                    flags|TextFormatFlags.HorizontalCenter);
                break;
            }

            bool held=(item?.Id??NoBrush)==Brush;
            if(held)using(var fill=new SolidBrush(Color.FromArgb(46,109,206)))g.FillRectangle(fill,row);
            int side=height*3/5,left=row.X+height/5;
            if(item!=null)
            {
                var box=new Rectangle(left,row.Y+(height-side)/2,side,side);
                using(var fill=new SolidBrush(item.Color))g.FillRectangle(fill,box);
                g.DrawRectangle(Pens.Black,box);
                TextRenderer.DrawText(g,$"{item.Cities}",font,
                    new Rectangle(row.Right-height*2,row.Y,height*2-height/4,height),Color.Silver,
                    flags|TextFormatFlags.Right);
            }

            TextRenderer.DrawText(g,item?.Name??"도시 고르기",font,
                new Rectangle(item==null?left:left+side+height/4,row.Y,row.Width-side-height*(item==null?1:5)/2,height),
                Color.White,flags);
        }
    }

    protected override void Dispose(bool disposing)
    {
        if(disposing)
        {
            painted?.Dispose();
            scaled?.Dispose();
        }

        base.Dispose(disposing);
    }
}
