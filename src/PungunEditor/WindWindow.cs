using System.Drawing.Drawing2D;
using System.Runtime.InteropServices;

namespace Wind;

partial class WindWindow : Form
{
    static readonly string Preference=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"PungunEditor","theme.txt");
    static bool ReadDark(){
#if EDITOR_TESTS
        return true;
#else
        try{return File.ReadAllText(Preference).Trim()!="light";}catch(Exception e)when(e is IOException or UnauthorizedAccessException){return true;}
#endif
    }
    static bool dark=ReadDark();
    protected static Color Shade(int night,int day)=>Color.FromArgb(255,Color.FromArgb(dark?night:day));
    protected static Color Ink=>Shade(0xE7EBF0,0x1F3136);
    protected static Color Gray=>Shade(0xBDCCDC,0x536571);
    protected static Color Teal=>Shade(0x91F1D8,0x106C62);
    protected static Color Gold=>Color.FromArgb(245,207,138);
    protected static Color Soft=>Shade(0x1B2432,0xEDF1F5);
    protected static Color PanelColor=>Shade(0x263446,0xFFFFFF);
    protected static Color Selected=>Shade(0x235D65,0xD3F1EB);
    protected static Color Warm=>Shade(0x533F2A,0xFFF1D7);
    protected static Color DarkText=>Color.FromArgb(26,21,21);
    protected static Color Field=>Shade(0x394B60,0xF6F8FB);
    static Dictionary<string,Bitmap> art=[];
    static string? artRoot;
    protected static Bitmap? Art(string key)=>art.GetValueOrDefault("090_"+key);
    protected static void LoadDecoration(string root){
        if(artRoot==root || string.IsNullOrEmpty(root))return;
        artRoot=root;
        try{
            var fresh=new SceneAssets(root).LoadWindows(true);
            foreach(var item in art.Values)item.Dispose();
            art=fresh;
        }catch(Exception e)when(e is not OutOfMemoryException){System.Diagnostics.Debug.WriteLine(e);}
        foreach(Form form in Application.OpenForms)form.Invalidate(true);
    }
    protected sealed class WindCombo:ComboBox
    {
        protected override void WndProc(ref Message m){
            base.WndProc(ref m);
            if(m.Msg is not (0xF or 0x317 or 0x318) || !IsHandleCreated || Width<28 || !dark)return;
            using var g=m.Msg==0xF || m.WParam==0?CreateGraphics():Graphics.FromHdc(m.WParam);
            int button=GetComboBoxInfoWidth();
            using var edge=new Pen(Focused?Teal:Shade(0x70869D,0xA4B4C0));
            using var fill=new SolidBrush(Shade(0x475F79,0xCCDAE6));
            g.FillRectangle(fill,Width-button-1,1,button,Height-2);
            g.DrawRectangle(edge,0,0,Width-1,Height-1);
            int x=Width-button/2-1,y=Height/2;
            using var arrow=new Pen(Enabled?Ink:Gray,1.6f);
            g.SmoothingMode=SmoothingMode.AntiAlias;
            g.DrawLines(arrow,new Point[]{new(x-4,y-2),new(x,y+2),new(x+4,y-2)});
        }
        int GetComboBoxInfoWidth()=>Math.Min(Width/3,SystemInformation.VerticalScrollBarWidth+2);
    }
    protected sealed class WindButton(bool accent):Button
    {
        bool hover;
        protected override void OnMouseEnter(EventArgs e){base.OnMouseEnter(e);hover=true;Invalidate();}
        protected override void OnMouseLeave(EventArgs e){base.OnMouseLeave(e);hover=false;Invalidate();}
        protected override void OnPaint(PaintEventArgs e){
            var g=e.Graphics;
            var r=ClientRectangle;
            if(r.Width<5 || r.Height<5)return;
            g.Clear(Parent?.BackColor??Soft);
            var fill=Enabled?accent?Gold:hover?Color.FromArgb(81,109,139):Color.FromArgb(61,81,105):Field;
            var text=Enabled?accent?DarkText:Color.White:Gray;
            int cut=5;
            Point[] outline=[new(cut,1),new(Width-cut,1),new(Width-1,cut),new(Width-1,Height-cut),
                new(Width-cut,Height-1),new(cut,Height-1),new(1,Height-cut),new(1,cut)];
            if(accent && Enabled && Art("prt_btn_story_executable_0") is {} plate){
                g.InterpolationMode=InterpolationMode.HighQualityBicubic;
                g.DrawImage(plate,new Rectangle(-Width/12,-Height/6,Width*7/6,Height*4/3));
                if(hover){using var glow=new SolidBrush(Color.FromArgb(38,Color.White));g.FillPolygon(glow,outline);}
            }else{
                g.SmoothingMode=SmoothingMode.AntiAlias;
                using var brush=new SolidBrush(fill);
                using var pen=new Pen(hover&&Enabled?Gold:Color.FromArgb(150,Gray));
                g.FillPolygon(brush,outline);g.DrawPolygon(pen,outline);
            }
            TextRenderer.DrawText(g,Text,Font,r,text,TextFormatFlags.HorizontalCenter|TextFormatFlags.VerticalCenter|
                TextFormatFlags.NoPrefix|TextFormatFlags.EndEllipsis|TextFormatFlags.SingleLine);
            if(Focused && ShowFocusCues)ControlPaint.DrawFocusRectangle(g,Rectangle.Inflate(r,-5,-5),text,fill);
        }
    }

    [DllImport("user32.dll")] static extern bool ReleaseCapture();
    [DllImport("user32.dll")] static extern nint SendMessage(nint window,int message,nint w,nint l);
    [DllImport("uxtheme.dll",CharSet=CharSet.Unicode)] static extern int SetWindowTheme(nint hwnd,string? sub,string? id);
    int Px(int value)=>value*DeviceDpi/96;
    int Bar=>Px(44);
    int hit=-1;
    int LeftOf(int i)=>Width-Px(48)*(i+1);
    int ModeX=>Width-Px(MaximizeBox?251:155);
    int Hit(Point p){
        if(p.Y<4 || p.Y>=Bar)return -1;
        if(p.X>=LeftOf(0))return 0;
        if(MaximizeBox && p.X>=LeftOf(1))return 1;
        if(MinimizeBox && p.X>=LeftOf(2))return 2;
        return p.X>=ModeX && p.X<ModeX+Px(95)?3:-1;
    }
    public WindWindow(){
        FormBorderStyle=FormBorderStyle.None;
        DoubleBuffered=true;ResizeRedraw=true;
        MinimumSize=new Size(390,260);
        BackColor=Soft;
    }
    protected override void OnLoad(EventArgs e){
        base.OnLoad(e);
        Icon??=Editor.Brand;
        var pad=Padding;
        Padding=new Padding(pad.Left+5,pad.Top+Bar+1,pad.Right+5,pad.Bottom+5);
        ApplyTheme();
        CaptureLayout();
    }
    protected override void OnPaint(PaintEventArgs e){
        base.OnPaint(e);
        var g=e.Graphics;
        using var edge=new Pen(Shade(0x93866F,0xA49379));
        using var band=new SolidBrush(Color.FromArgb(36,25,31));
        g.FillRectangle(band,0,0,Width,Bar);
        if(Art("base_chapter_title") is {} texture){
            g.InterpolationMode=InterpolationMode.HighQualityBicubic;
            g.DrawImage(texture,new Rectangle(0,0,Width,Bar));
        }
        if(Art("base_event_name") is {} title)g.DrawImage(title,0,0,Math.Min(Width,Px(510)),Bar);
        g.DrawRectangle(edge,0,0,Width-1,Height-1);
        g.DrawLine(edge,0,Bar,Width,Bar);
        if(Icon!=null)g.DrawIcon(Icon,new Rectangle(Px(14),Px(7),Px(30),Px(30)));
        using var face=new Font("맑은 고딕",Px(17),FontStyle.Bold,GraphicsUnit.Pixel);
        const TextFormatFlags align=TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPrefix;
        TextRenderer.DrawText(g,Text,face,new Rectangle(Px(54),0,Math.Max(1,ModeX-Px(60)),Bar),Gold,align|TextFormatFlags.EndEllipsis);
        for(int i=0;i<4;i++){
            if(i==1 && !MaximizeBox || i==2 && !MinimizeBox)continue;
            var rect=new Rectangle(i==3?ModeX:LeftOf(i),1,Px(i==3?95:48),Bar-2);
            if(i==hit){
                using var bg=new SolidBrush(i==0?Color.FromArgb(168,51,53):Color.FromArgb(42,Color.White));
                g.FillRectangle(bg,rect);
            }
            if(i==3){
                TextRenderer.DrawText(g,dark?"밝은 테마":"어두운 테마",Font,rect,Color.WhiteSmoke,align|TextFormatFlags.HorizontalCenter);
                continue;
            }
            int x=rect.X+rect.Width/2,y=rect.Y+rect.Height/2,k=Px(6);
            using var pen=new Pen(Color.WhiteSmoke,1.4f);
            if(i==0){g.DrawLine(pen,x-k,y-k,x+k,y+k);g.DrawLine(pen,x-k,y+k,x+k,y-k);}
            if(i==1){
                if(WindowState==FormWindowState.Maximized){
                    g.DrawRectangle(pen,x-k+3,y-k,2*k-3,2*k-3);
                    g.FillRectangle(band,x-k,y-k+3,2*k-3,2*k-3);
                    g.DrawRectangle(pen,x-k,y-k+3,2*k-3,2*k-3);
                }else g.DrawRectangle(pen,x-k,y-k,2*k,2*k);
            }
            if(i==2)g.DrawLine(pen,x-k,y,x+k,y);
        }
    }
    void Zoom(){
        if(!MaximizeBox)return;
        if(WindowState==FormWindowState.Maximized)WindowState=FormWindowState.Normal;
        else{
            var screen=Screen.FromHandle(Handle);
            var work=screen.WorkingArea;
            work.Offset(-screen.Bounds.X,-screen.Bounds.Y);
            MaximizedBounds=work;
            WindowState=FormWindowState.Maximized;
        }
    }
    protected override void OnMouseMove(MouseEventArgs e){
        base.OnMouseMove(e);
        int current=Hit(e.Location);
        if(hit!=current){hit=current;Invalidate(new Rectangle(0,0,Width,Bar));}
    }
    protected override void OnMouseLeave(EventArgs e){base.OnMouseLeave(e);hit=-1;Invalidate(new Rectangle(0,0,Width,Bar));}
    protected override void OnMouseDown(MouseEventArgs e){
        base.OnMouseDown(e);
        if(e.Button!=MouseButtons.Left || e.Y>=Bar || Hit(e.Location)>=0)return;
        ReleaseCapture();
        if(e.Clicks==2){Zoom();return;}
        var p=PointToScreen(e.Location);
        SendMessage(Handle,0xA1,2,(p.Y<<16)|(p.X&65535));
    }
    protected override void OnMouseClick(MouseEventArgs e){
        base.OnMouseClick(e);
        if(e.Button!=MouseButtons.Left)return;
        switch(Hit(e.Location)){
            case 0:Close();break;
            case 1:Zoom();break;
            case 2:WindowState=FormWindowState.Minimized;break;
            case 3:SwitchTheme();break;
        }
    }
    protected override void WndProc(ref Message m){
        const int WM_NCHITTEST=0x84;
        if(m.Msg==WM_NCHITTEST && WindowState==FormWindowState.Normal){
            var point=PointToClient(new Point(unchecked((int)m.LParam)));
            int col=point.X<5?0:point.X>=Width-5?2:1;
            int row=point.Y<5?0:point.Y>=Height-5?2:1;
            if(col!=1 || row!=1){
                m.Result=(row*3+col) switch{0=>13,1=>12,2=>14,3=>10,5=>11,6=>16,7=>15,_=>17};
                return;
            }
        }
        if(m.Msg==0xA3 && m.WParam==2){Zoom();return;}
        base.WndProc(ref m);
    }
    internal static void SwitchTheme(){
        dark=!dark;
        foreach(var window in Application.OpenForms.OfType<WindWindow>().ToArray())window.ApplyTheme();
#if !EDITOR_TESTS
        try{Directory.CreateDirectory(Path.GetDirectoryName(Preference)!);File.WriteAllText(Preference,dark?"dark":"light");}
        catch(Exception e)when(e is IOException or UnauthorizedAccessException){MessageBox.Show("이 창에만 테마를 적용했습니다. "+e.Message);}
#endif
    }
    static void DrawBoundary(object? sender,PaintEventArgs e){
        if(sender is not Panel p)return;
        using var border=new Pen(Shade(0x617792,0xBAC7D3));
        if(p.Name=="toolbar")e.Graphics.DrawLine(border,0,p.Height-1,p.Width,p.Height-1);
        else e.Graphics.DrawRectangle(border,0,0,p.Width-1,p.Height-1);
    }
    protected virtual void OnPaletteChanged(){}
    void ApplyTheme(){
        BackColor=Soft;ForeColor=Ink;
        void PaintChildren(Control host){
            foreach(Control c in host.Controls){
                switch(c){
                    case DataGridView grid:
                        grid.BackgroundColor=PanelColor;grid.GridColor=Shade(0x52667D,0xC5D2DD);
                        grid.BorderStyle=BorderStyle.FixedSingle;
                        grid.ColumnHeadersBorderStyle=DataGridViewHeaderBorderStyle.Single;
                        grid.DefaultCellStyle=new DataGridViewCellStyle(grid.DefaultCellStyle){
                            BackColor=PanelColor,ForeColor=Ink,SelectionBackColor=Selected,SelectionForeColor=Ink};
                        grid.ColumnHeadersDefaultCellStyle=new DataGridViewCellStyle(grid.ColumnHeadersDefaultCellStyle){
                            BackColor=Shade(0x425570,0xDBE4EE),ForeColor=dark?Gold:Ink,
                            SelectionBackColor=Shade(0x425570,0xDBE4EE),SelectionForeColor=dark?Gold:Ink};
                        grid.AlternatingRowsDefaultCellStyle.BackColor=Shade(0x304055,0xEFF4F8);
                        if(grid.EditingControl is {} input){input.BackColor=Field;input.ForeColor=Ink;}
                        break;
                    case WindButton:break;
                    case Button b:
                        if(b.BackColor!=Gold){b.BackColor=PanelColor;b.ForeColor=Ink;}
                        break;
                    case NumericUpDown num:
                        num.BackColor=Field;num.ForeColor=Ink;num.BorderStyle=BorderStyle.FixedSingle;
                        break;
                    case ListBox or TextBoxBase or ComboBox:
                        c.BackColor=c is ListBox?PanelColor:Field;c.ForeColor=Ink;
                        if(c is ComboBox box){
                            box.FlatStyle=FlatStyle.Flat;
                            if(box.DropDownStyle==ComboBoxStyle.DropDownList && box.DrawMode==DrawMode.Normal){
                                box.DrawMode=DrawMode.OwnerDrawFixed;
                                box.DrawItem+=(_,e)=>{
                                    bool active=e.State.HasFlag(DrawItemState.Selected);
                                    using var fill=new SolidBrush(active?Selected:Field);
                                    e.Graphics.FillRectangle(fill,e.Bounds);
                                    var text=e.Index>=0?box.GetItemText(box.Items[e.Index]):box.Text;
                                    TextRenderer.DrawText(e.Graphics,text,e.Font,e.Bounds,active?Teal:Ink,
                                        TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.EndEllipsis|TextFormatFlags.NoPrefix);
                                };
                            }
                            if(box.DrawMode==DrawMode.OwnerDrawFixed)box.ItemHeight=box.Font.Height+5;
                        }
                        if(c is RichTextBox {Name:"summary"}){
                            c.BackColor=PanelColor;
                            continue;
                        }
                        if(c is TextBoxBase tb)tb.BorderStyle=BorderStyle.FixedSingle;
                        if(c is ListBox list){
                            list.BorderStyle=BorderStyle.None;
                            if(list.DrawMode==DrawMode.Normal && !list.HorizontalScrollbar){
                                list.DrawMode=DrawMode.OwnerDrawFixed;
                                list.ItemHeight=list.Font.Height+9;
                                list.DrawItem+=(_,e)=>{
                                    if(e.Index<0)return;
                                    bool active=e.State.HasFlag(DrawItemState.Selected);
                                    using var fill=new SolidBrush(active?Selected:e.Index%2==0?PanelColor:Shade(0x304055,0xEFF4F8));
                                    e.Graphics.FillRectangle(fill,e.Bounds);
                                    TextRenderer.DrawText(e.Graphics,list.GetItemText(list.Items[e.Index]),e.Font,Rectangle.Inflate(e.Bounds,-8,0),
                                        active?Teal:Ink,TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.EndEllipsis|TextFormatFlags.NoPrefix);
                                };
                            }
                        }
                        if(c.IsHandleCreated)SetWindowTheme(c.Handle,dark?"DarkMode_Explorer":null,null);
                        break;
                    case Label label:
                        label.ForeColor=label.Name=="accent"?Teal:label.Font.Bold?Ink:Gray;
                        if(label.Name=="summary")label.BackColor=PanelColor;
                        break;
                    case Panel panel:
                        if(panel.IsHandleCreated && panel.AutoScroll)SetWindowTheme(panel.Handle,dark?"DarkMode_Explorer":null,null);
                        if(panel.Name is "toolbar" or "surface"){
                            panel.Paint-=DrawBoundary;
                            panel.Paint+=DrawBoundary;
                        }
                        c.BackColor=c.Name switch{"toolbar"=>Shade(0x304056,0xDBE4EE),"surface"=>PanelColor,_=>host.BackColor};
                        PaintChildren(c);
                        break;
                    case CheckBox check:
                        check.FlatStyle=FlatStyle.Flat;check.ForeColor=Ink;
                        check.FlatAppearance.BorderColor=Shade(0x92ACC5,0x49677E);
                        check.FlatAppearance.CheckedBackColor=Selected;
                        check.FlatAppearance.MouseOverBackColor=Field;
                        break;
                }
            }
        }
        PaintChildren(this);
        OnPaletteChanged();
        Invalidate(true);
    }
}
