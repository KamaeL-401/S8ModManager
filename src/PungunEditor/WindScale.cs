namespace Wind;

partial class WindWindow
{
    sealed record Metric(Control Item,Size Size,Padding Margin,Padding Padding,Font Face,int Row,int Header,
        float[] Rows,float[] Columns,int DropWidth);
    readonly List<Metric> baseline=[];
    readonly Dictionary<(string,float,FontStyle),Font> fonts=[];

    readonly System.Windows.Forms.Timer rescale=new(){Interval=90};
    protected float ViewScale {get; private set;}=1;
    internal event Action? ScaleChanged;
    internal float LayoutRatio=>ViewScale*DeviceDpi/96f;

    internal Font GraphFont(bool bold)=>PixelFont((bold?12:13)*LayoutRatio,bold);

    protected Font PixelFont(float pixels,bool bold){
        var key=("맑은 고딕",pixels,bold?FontStyle.Bold:FontStyle.Regular);
        if(!fonts.TryGetValue(key,out var font))
            fonts[key]=font=new Font(key.Item1,pixels,key.Item3,GraphicsUnit.Pixel);
        return font;
    }

    int baseDpi,lastDpi;
    Size design;

    void CaptureLayout(Size target){
        baseDpi=lastDpi=DeviceDpi;
        design=LayoutSize;

        void Collect(Control owner){
            foreach(Control c in owner.Controls){
                var grid=c as DataGridView;
                var table=c as TableLayoutPanel;
                baseline.Add(new(c,c.Size,c.Margin,c.Padding,c.Font,
                    grid?.RowTemplate.Height??(c as ListBox)?.ItemHeight??0,
                    grid?.ColumnHeadersHeight??0,
                    table?.RowStyles.Cast<RowStyle>().Select(r=>r.Height).ToArray()??[],
                    table?.ColumnStyles.Cast<ColumnStyle>().Select(col=>col.Width).ToArray()??[],
                    (c as ComboBox)?.DropDownWidth??0));
                if(c is Panel && c.Name!="nodeInspector")Collect(c);
            }
        }

        Collect(this);
        rescale.Tick+=(_,_)=>{
            rescale.Stop();
            FitLayout();
        };

        Resize+=(_,_)=>{
            rescale.Stop();
            rescale.Start();
        };

        ScaleTo(target);
    }

    protected void FitLayout()=>ScaleTo(Size);

    void ScaleTo(Size target){
        if(WindowState==FormWindowState.Minimized || design.IsEmpty)return;

        float factor=Math.Min(target.Width/(float)design.Width,
            target.Height/(float)design.Height)*(StartMaximized?96:baseDpi)/DeviceDpi;
        float next=Math.Clamp(MathF.Round(factor*50)/50,.85f,StartMaximized?2.5f:1.5f);
        if(next==ViewScale && lastDpi==DeviceDpi)return;

        lastDpi=DeviceDpi;
        ViewScale=next;
        float ratio=next*DeviceDpi/baseDpi;
        int S(int v)=>(int)MathF.Round(v*ratio);
        Padding Pad(Padding p)=>new(S(p.Left),S(p.Top),S(p.Right),S(p.Bottom));

        Font FontAt(Font f,float multiplier=1){
            float pixels=(f.Unit==GraphicsUnit.Pixel?f.Size:f.SizeInPoints*baseDpi/72f)*ratio*multiplier;
            var key=(f.Name,MathF.Round(pixels,1),f.Style);
            if(!fonts.TryGetValue(key,out var font))
                fonts[key]=font=new Font(f.Name,key.Item2,f.Style,GraphicsUnit.Pixel);

            return font;
        }

        SuspendLayout();
        foreach(var b in baseline)b.Item.SuspendLayout();

        try{
            foreach(var b in baseline){
                var c=b.Item;
                if(c.IsDisposed)continue;

                c.Margin=Pad(b.Margin);
                c.Padding=Pad(b.Padding);
                if(c is not Panel || c.Name=="nodeInspector")c.Font=FontAt(b.Face);
                if(c.Dock is DockStyle.Left or DockStyle.Right ||
                    c.Dock==DockStyle.None && !c.AutoSize && c is not NodeSearchBox &&
                    !c.Anchor.HasFlag(AnchorStyles.Right))
                    c.Width=S(b.Size.Width);
                if(!c.AutoSize && (c.Dock is DockStyle.Top or DockStyle.Bottom ||
                    c.Dock==DockStyle.None && c is Button or TextBox{Multiline:true} or Panel{Parent:FlowLayoutPanel}))
                    c.Height=S(b.Size.Height);

                if(c is TableLayoutPanel t){
                    for(int i=0;i<b.Rows.Length;i++)
                        if(t.RowStyles[i].SizeType==SizeType.Absolute)t.RowStyles[i].Height=b.Rows[i]*ratio;
                    for(int i=0;i<b.Columns.Length;i++)
                        if(t.ColumnStyles[i].SizeType==SizeType.Absolute)t.ColumnStyles[i].Width=b.Columns[i]*ratio;
                }

                if(c is ComboBox combo)combo.DropDownWidth=Math.Max(c.Width,S(b.DropWidth));
                if(c is ComboBox {DrawMode:DrawMode.OwnerDrawFixed} box)box.ItemHeight=box.Font.Height+5;
                if(c is ListBox {DrawMode:DrawMode.OwnerDrawFixed} list)list.ItemHeight=Math.Min(255,S(b.Row));
                if(c is DataGridView grid){
                    grid.DefaultCellStyle=new DataGridViewCellStyle(grid.DefaultCellStyle){Font=FontAt(b.Face,.95f)};
                    grid.ColumnHeadersDefaultCellStyle=
                        new DataGridViewCellStyle(grid.ColumnHeadersDefaultCellStyle){Font=FontAt(b.Face)};
                    grid.ColumnHeadersHeight=S(b.Header);
                    grid.RowTemplate.Height=S(b.Row);
                    if(grid.Rows.Count>0)grid.UpdateRowHeightInfo(0,true);
                }
            }
        }finally{
            for(int i=baseline.Count-1;i>=0;i--)baseline[i].Item.ResumeLayout(true);
            ResumeLayout(true);
        }

        ScaleChanged?.Invoke();
        if(Visible)Invalidate(true);
    }

    protected override void Dispose(bool disposing){
        if(disposing){
            commandMenu.Dispose();
            rescale.Dispose();
        }

        base.Dispose(disposing);
        if(disposing)foreach(var f in fonts.Values)f.Dispose();
    }
}
