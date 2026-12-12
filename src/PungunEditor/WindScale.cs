namespace Wind;

partial class WindWindow
{
    sealed record Metric(Control Item,Size Size,Padding Margin,Padding Padding,Font Face,int Row,int Header,float Column);
    readonly List<Metric> baseline=[];
    readonly Dictionary<(string,float,FontStyle),Font> fonts=[];
    readonly System.Windows.Forms.Timer rescale=new(){Interval=90};
    protected float ViewScale {get; private set;}=1;
    protected event Action? ScaleChanged;
    int baseDpi,lastDpi;
    Size design;
    void CaptureLayout(){
        baseDpi=lastDpi=DeviceDpi;
        design=this is Editor || MinimumSize.Width>=960?new Size(1720,1000):Size;
        void Collect(Control owner){
            foreach(Control c in owner.Controls){
                var grid=c as DataGridView;
                baseline.Add(new(c,c.Size,c.Margin,c.Padding,c.Font,grid?.RowTemplate.Height??(c as ListBox)?.ItemHeight??0,
                    grid?.ColumnHeadersHeight??0,c is TableLayoutPanel t && t.ColumnStyles.Count>0?t.ColumnStyles[0].Width:0));
                if(c is Panel)Collect(c);
            }
        }
        Collect(this);
        rescale.Tick+=(_,_)=>{rescale.Stop();FitLayout();};
        Resize+=(_,_)=>{rescale.Stop();rescale.Start();};
        FitLayout();
    }
    protected void FitLayout(){
        if(WindowState==FormWindowState.Minimized || design.IsEmpty)return;
        float factor=Math.Min(Width/(float)design.Width,Height/(float)design.Height)*baseDpi/DeviceDpi;
        float next=Math.Clamp(MathF.Round(factor*20)/20,.85f,1.5f);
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
                c.Margin=Pad(b.Margin); c.Padding=Pad(b.Padding);
                if(c is not Panel)c.Font=FontAt(b.Face);
                if(c.Dock==DockStyle.Left || c.Dock==DockStyle.None && !c.AutoSize && !c.Anchor.HasFlag(AnchorStyles.Right))
                    c.Width=S(b.Size.Width);
                if(c.Dock is DockStyle.Top or DockStyle.Bottom && !c.AutoSize && c is Panel or Label or Button ||
                    c is Button || c is TextBox{Multiline:true,Dock:DockStyle.None})c.Height=S(b.Size.Height);
                if(c is TableLayoutPanel t && b.Column>0)t.ColumnStyles[0].Width=b.Column*ratio;
                if(c is ComboBox {DrawMode:DrawMode.OwnerDrawFixed} box)box.ItemHeight=box.Font.Height+5;
                if(c is ListBox {DrawMode:DrawMode.OwnerDrawFixed} list)list.ItemHeight=Math.Min(255,S(b.Row));
                if(c is DataGridView grid){
                    grid.DefaultCellStyle=new DataGridViewCellStyle(grid.DefaultCellStyle){Font=FontAt(b.Face,.95f)};
                    grid.ColumnHeadersDefaultCellStyle=new DataGridViewCellStyle(grid.ColumnHeadersDefaultCellStyle){Font=FontAt(b.Face)};
                    grid.ColumnHeadersHeight=S(b.Header);
                    grid.RowTemplate.Height=S(b.Row);
                    if(grid.Rows.Count>0)grid.UpdateRowHeightInfo(0,true);
                }
            }
        }finally{
            for(int i=baseline.Count-1;i>=0;i--)baseline[i].Item.ResumeLayout(true);
            ResumeLayout(true);
        }
        ScaleChanged?.Invoke();Invalidate(true);
    }
    protected override void Dispose(bool disposing){
        if(disposing)rescale.Dispose();
        base.Dispose(disposing);
        if(disposing)foreach(var f in fonts.Values)f.Dispose();
    }
}
