namespace Wind;

// 전법·특기의 습득 단계(0~3)를 한눈에 보고 누르는 표. 같은 단계를 다시 누르면 지운다.
sealed class LevelGrid : Control
{
    const int Highest=3;
    readonly string[] labels;
    readonly int columns;
    int[] levels,initial;
    int cursor;
    internal Func<(Color Ink,Color Quiet,Color Line,Color Accent,Color Changed,Color Back)> Palette=()=>default;
    internal event Action<int,int>? LevelPicked;

    internal LevelGrid(string[] labels,int columns)
    {
        this.labels=labels;this.columns=columns;
        levels=new int[labels.Length];initial=new int[labels.Length];
        SetStyle(ControlStyles.AllPaintingInWmPaint|ControlStyles.OptimizedDoubleBuffer|ControlStyles.UserPaint|
            ControlStyles.ResizeRedraw|ControlStyles.Selectable,true);
        TabStop=true;
    }

    int Lines=>(labels.Length+columns-1)/columns;
    internal void Bind(int[] now,int[] before){levels=now;initial=before;Invalidate();}
    internal Rectangle Cell(int index)
    {
        int line=index/columns,column=index%columns;
        int left=Width*column/columns,top=Height*line/Lines;
        return new(left,top,Width*(column+1)/columns-left,Height*(line+1)/Lines-top);
    }
    internal Rectangle Pip(int index,int level)
    {
        var cell=Cell(index);
        int side=Math.Max(6,Math.Min(Height/Lines/2,Width/columns/8)),step=side*13/10;
        return new(cell.Right-step*(Highest-level+1)-side/3,cell.Top+(cell.Height-side)/2,side,side);
    }

    void Pick(int index,int level)
    {
        cursor=index;
        LevelPicked?.Invoke(index,level==levels[index]?0:level);
        Invalidate();
    }

    protected override void OnMouseDown(MouseEventArgs e)
    {
        base.OnMouseDown(e);
        Focus();
        if(e.Button!=MouseButtons.Left)return;
        for(int i=0;i<labels.Length;i++)
        {
            if(!Cell(i).Contains(e.Location))continue;
            cursor=i;
            for(int level=1;level<=Highest;level++)
            {
                var pip=Pip(i,level);
                // 칸 높이 전체를 누를 수 있게 해 작은 네모를 겨냥하지 않아도 된다.
                if(e.X>=pip.Left-pip.Width/6 && e.X<=pip.Right+pip.Width/6){Pick(i,level);break;}
            }
            Invalidate();
            return;
        }
    }

    protected override bool IsInputKey(Keys key)=>(key&Keys.KeyCode) is Keys.Left or Keys.Right or Keys.Up or Keys.Down || base.IsInputKey(key);
    protected override void OnKeyDown(KeyEventArgs e)
    {
        base.OnKeyDown(e);
        int move=e.KeyCode switch{Keys.Left=>-1,Keys.Right=>1,Keys.Up=>-columns,Keys.Down=>columns,_=>0};
        int digit=e.KeyCode switch{>=Keys.D0 and <=Keys.D3=>e.KeyCode-Keys.D0,>=Keys.NumPad0 and <=Keys.NumPad3=>e.KeyCode-Keys.NumPad0,_=>-1};
        if(move!=0 && cursor+move>=0 && cursor+move<labels.Length)cursor+=move;
        else if(digit>=0)LevelPicked?.Invoke(cursor,digit);
        else return;
        e.Handled=true;
        Invalidate();
    }
    protected override void OnGotFocus(EventArgs e){base.OnGotFocus(e);Invalidate();}
    protected override void OnLostFocus(EventArgs e){base.OnLostFocus(e);Invalidate();}

    protected override void OnPaint(PaintEventArgs e)
    {
        var g=e.Graphics;
        var colors=Palette();
        g.Clear(colors.Back);
        using var line=new Pen(colors.Line);
        using var fill=new SolidBrush(colors.Accent);
        using var warm=new SolidBrush(colors.Changed);
        for(int i=0;i<labels.Length;i++)
        {
            var cell=Cell(i);
            if(levels[i]!=initial[i])g.FillRectangle(warm,Rectangle.Inflate(cell,-1,-1));
            var text=new Rectangle(cell.Left+cell.Height/4,cell.Top,Pip(i,1).Left-cell.Left-cell.Height/4,cell.Height);
            TextRenderer.DrawText(g,labels[i],Font,text,levels[i]>0?colors.Ink:colors.Quiet,
                TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPrefix|TextFormatFlags.EndEllipsis);
            for(int level=1;level<=Highest;level++)
            {
                var pip=Pip(i,level);
                if(level<=levels[i])g.FillRectangle(fill,pip);
                g.DrawRectangle(line,pip);
            }
            if(Focused && i==cursor)ControlPaint.DrawFocusRectangle(g,Rectangle.Inflate(cell,-2,-2),colors.Ink,colors.Back);
        }
    }
}
