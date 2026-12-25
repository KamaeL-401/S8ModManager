using System.Drawing.Drawing2D;
using System.Runtime.InteropServices;

namespace Wind;

partial class WindWindow : Form
{
    static readonly string Preference=
        Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"PungunEditor",
            "theme.txt");

    static bool ReadDark(){
#if EDITOR_TESTS
        return true;
#else
        try{
            return File.ReadAllText(Preference).Trim()!="light";
        }catch(Exception e)when(e is IOException or UnauthorizedAccessException){return true;}
#endif
    }

    static bool dark=ReadDark();
    protected static Color Shade(int night,int day)=>Color.FromArgb(255,Color.FromArgb(dark?night:day));
    protected static Color Ink=>Shade(0xE7EBF0,0x1F3136);
    protected static Color Gray=>Shade(0xBABBC1,0x536571);
    protected static Color Teal=>Shade(0x94C5FF,0x106C62);
    protected static Color Gold=>Color.FromArgb(245,207,138);
    protected static Color Soft=>Shade(0x1E1E20,0xEDF1F5);
    protected static Color PanelColor=>Shade(0x2A2A2C,0xFFFFFF);
    protected static Color Selected=>Shade(0x334D70,0xD3F1EB);
    protected static Color Warm=>Shade(0x533F2A,0xFFF1D7);
    protected static Color DarkText=>Color.FromArgb(26,21,21);
    protected static Color Field=>Shade(0x18181A,0xF6F8FB);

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
        // 항목을 하나 넣을 때마다 목록을 다시 그리지 않게 한다.
        protected override void OnHandleCreated(EventArgs e){
            BeginUpdate();
            try{base.OnHandleCreated(e);}finally{EndUpdate();}
        }

        Rectangle requested;

        // 콤보 높이는 글꼴이 정하므로 표가 요청한 높이와 늘 다르다. 같은 요청이 되풀이되면 다시 배치하고 그리지 않는다.
        protected override void SetBoundsCore(int x,int y,int width,int height,BoundsSpecified specified){
            var next=new Rectangle(x,y,width,height);
            if(IsHandleCreated && Dock!=DockStyle.None && next==requested && Left==x && Top==y && Width==width)return;

            requested=next;
            base.SetBoundsCore(x,y,width,height,specified);
        }

        // 창이 만들어지기 전에는 기본 동작이 모든 항목을 문화권 규칙으로 비교한다. 그동안은 고른 항목의 글을 바로 쓴다.
        bool Early=>DropDownStyle==ComboBoxStyle.DropDownList && !IsHandleCreated && SelectedIndex>=0;

        [System.Diagnostics.CodeAnalysis.AllowNull]
        public override string Text{
            get=>Early?GetItemText(SelectedItem)??"":base.Text;
            set{
                if(Early && value==GetItemText(SelectedItem))return;
                base.Text=value;
            }
        }

        protected override void WndProc(ref Message m){
            base.WndProc(ref m);
            if(m.Msg is not (0xF or 0x317 or 0x318) || !IsHandleCreated || Width<28 || !dark)return;

            using var g=m.Msg==0xF || m.WParam==0?CreateGraphics():Graphics.FromHdc(m.WParam);
            int button=GetComboBoxInfoWidth();
            using var edge=new Pen(Focused?Teal:Shade(0x48484A,0xA4B4C0));
            using var fill=new SolidBrush(Shade(0x38383B,0xCCDAE6));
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
        // 탭처럼 쓰는 단추는 고른 것을 강조색으로 바꾼다.
        internal void SetAccent(bool on){
            accent=on;
            Invalidate();
        }

        bool hover;

        protected override void OnMouseEnter(EventArgs e){
            base.OnMouseEnter(e);
            hover=true;
            Invalidate();
        }

        protected override void OnMouseLeave(EventArgs e){
            base.OnMouseLeave(e);
            hover=false;
            Invalidate();
        }

        protected override void OnPaint(PaintEventArgs e){
            var g=e.Graphics;
            var r=ClientRectangle;
            if(r.Width<5 || r.Height<5)return;

            g.Clear(Parent?.BackColor??Soft);
            var fill=Enabled?accent?(hover?Color.FromArgb(74,139,240):Color.FromArgb(46,109,206)):
                (hover?Shade(0x505054,0xD8DFE8):Shade(0x38383B,0xE4E7EB)):Shade(0x2F2F31,0xEFF1F4);
            var text=Enabled?accent?Color.White:Ink:Gray;
            using var brush=new SolidBrush(fill);
            using var pen=new Pen(accent&&Enabled?Color.FromArgb(84,147,238):Shade(0x48484B,0xCAD0D8));
            g.FillRectangle(brush,r);
            g.DrawRectangle(pen,0,0,r.Width-1,r.Height-1);
            TextRenderer.DrawText(g,Text,Font,r,text,TextFormatFlags.HorizontalCenter|TextFormatFlags.VerticalCenter|
                TextFormatFlags.NoPrefix|TextFormatFlags.EndEllipsis|TextFormatFlags.SingleLine);
            if(Focused && ShowFocusCues)ControlPaint.DrawFocusRectangle(g,Rectangle.Inflate(r,-5,-5),text,fill);
        }
    }

    [DllImport("user32.dll")] static extern bool ReleaseCapture();
    [DllImport("user32.dll")] static extern nint SendMessage(nint window,int message,nint w,nint l);
    [DllImport("uxtheme.dll",CharSet=CharSet.Unicode)] static extern int SetWindowTheme(nint hwnd,string? sub,
        string? id);
    int Px(int value)=>value*DeviceDpi/96;
    int Bar=>Px(34);

    int hit=-1;
    int LeftOf(int i)=>Width-Px(48)*(i+1);
    int ModeX=>Width-Px(MaximizeBox?251:155);

    int Hit(Point p){
        if(p.Y<4 || p.Y>=Bar)return -1;
        if(p.X>=Px(36)&&p.X<Px(36+Commands.Count*54)&&p.X<ModeX)return 4+(p.X-Px(36))/Px(54);
        if(p.X>=LeftOf(0))return 0;
        if(MaximizeBox && p.X>=LeftOf(1))return 1;
        if(MinimizeBox && p.X>=LeftOf(2))return 2;

        return p.X>=ModeX && p.X<ModeX+Px(95)?3:-1;
    }

    protected virtual bool StartMaximized=>false;
    protected virtual Size LayoutSize=>StartMaximized?new(1720,1000):Size;
    protected virtual bool FixedPalette=>false;

    protected readonly List<(string Title,Action<ContextMenuStrip> Fill)> Commands=[];

    protected static void AddItem(ContextMenuStrip menu,string text,Action run,bool enabled=true){
        var item=menu.Items.Add(text,null,(_,_)=>run());
        item.Enabled=enabled;
    }

    readonly ContextMenuStrip commandMenu=new(){ShowImageMargin=false};

    void ShowCommands(int index){
        var menu=commandMenu;
        while(menu.Items.Count>0)menu.Items[0].Dispose();
        menu.BackColor=PanelColor;
        menu.ForeColor=Ink;
        menu.Font=Font;
        Commands[index].Fill(menu);
        menu.Show(this,new Point(Px(36+index*54),Bar));
    }

    public WindWindow(){
        Icon=Editor.Brand;
        Commands.Add(("보기",menu=>{
            AddItem(menu,dark?"밝은 테마":"어두운 테마",SwitchTheme);
            if(MaximizeBox)AddItem(menu,WindowState==FormWindowState.Maximized?"이전 크기":"최대화",Zoom);
            AddItem(menu,"가운데 정렬",()=>Editor.CenterIn(this,Screen.FromControl(this).WorkingArea));
        }));
        FormBorderStyle=FormBorderStyle.None;
        DoubleBuffered=true;
        ResizeRedraw=true;
        MinimumSize=new Size(390,260);
        BackColor=Soft;
    }

    bool prepared;

    protected override void CreateHandle(){
        // 처음부터 최대화한 크기로 만들어 보통 크기로 배치한 뒤 다시 배치하지 않는다.
        if(StartMaximized && !prepared && WindowState==FormWindowState.Normal)Zoom(Screen.FromRectangle(Bounds));
        base.CreateHandle();
    }

    protected override void OnHandleCreated(EventArgs e){
        base.OnHandleCreated(e);
        // 자식 창이 생성되기 전에 그리기 방식과 최종 배율을 결정한다.
        if(StartMaximized&&!prepared&&Controls.Count!=0)
            PrepareLayout(Screen.FromHandle(Handle).WorkingArea.Size);
    }

    void PrepareLayout(Size target){
        prepared=true;
        SuspendLayout();

        try{
            var pad=Padding;
            Padding=new Padding(pad.Left+5,pad.Top+Bar+1,pad.Right+5,pad.Bottom+5);
            List<ComboBox> waiting=[];
            ApplyTheme(waiting);
            CaptureLayout(target);
            foreach(var box in waiting)
                if(box.ItemHeight!=box.Font.Height+5)box.ItemHeight=box.Font.Height+5;
        }finally{ResumeLayout(true);}
    }

    protected override void OnLoad(EventArgs e){
        if(!prepared)PrepareLayout(Size);
        if(StartMaximized&&WindowState==FormWindowState.Normal)Zoom();
        base.OnLoad(e);
    }

    protected override void OnPaint(PaintEventArgs e){
        base.OnPaint(e);
        var g=e.Graphics;
        using var edge=new Pen(Shade(0x111112,0xACB1B8));
        using var band=new SolidBrush(Color.FromArgb(24,24,25));
        g.FillRectangle(band,0,0,Width,Bar);
        g.DrawRectangle(edge,0,0,Width-1,Height-1);
        g.DrawLine(edge,0,Bar,Width,Bar);
        g.DrawIcon(Editor.Brand,new Rectangle(Px(8),Px(6),Px(22),Px(22)));
        using var face=new Font("맑은 고딕",Px(14),FontStyle.Regular,GraphicsUnit.Pixel);

        const TextFormatFlags align=
            TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPrefix|TextFormatFlags.HorizontalCenter;
        using var hoverBrush=new SolidBrush(Color.FromArgb(63,63,66));

        for(int i=0;i<Commands.Count;i++){
            var r=new Rectangle(Px(36)+Px(54)*i,1,Px(54),Bar-2);
            if(hit==4+i)g.FillRectangle(hoverBrush,r);
            TextRenderer.DrawText(g,Commands[i].Title,face,r,Color.WhiteSmoke,align);
        }

        int start=Px(40+Commands.Count*54);
        int margin=Math.Max(start,Width-ModeX);
        int left=Width-2*margin>Px(200)?margin:start;
        int right=left==margin?Width-margin:ModeX;
        TextRenderer.DrawText(g,Text,face,new Rectangle(left,0,Math.Max(1,right-left),Bar),Color.FromArgb(186,186,190),
            align|TextFormatFlags.EndEllipsis);

        for(int i=0;i<4;i++){
            if(i==1 && !MaximizeBox || i==2 && !MinimizeBox)continue;

            var rect=new Rectangle(i==3?ModeX:LeftOf(i),1,Px(i==3?95:48),Bar-2);
            if(i==hit){
                using var bg=new SolidBrush(i==0?Color.FromArgb(168,51,53):Color.FromArgb(42,Color.White));
                g.FillRectangle(bg,rect);
            }

            if(i==3){
                TextRenderer.DrawText(g,dark?"밝은 테마":"어두운 테마",Font,rect,Color.WhiteSmoke,
                    align|TextFormatFlags.HorizontalCenter);
                continue;
            }

            int x=rect.X+rect.Width/2,y=rect.Y+rect.Height/2,k=Px(6);
            using var pen=new Pen(Color.WhiteSmoke,1.4f);
            if(i==0){
                g.DrawLine(pen,x-k,y-k,x+k,y+k);
                g.DrawLine(pen,x-k,y+k,x+k,y-k);
            }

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
        else Zoom(Screen.FromHandle(Handle));
    }

    void Zoom(Screen screen){
        var work=screen.WorkingArea;
        work.Offset(-screen.Bounds.X,-screen.Bounds.Y);
        MaximizedBounds=work;

        // 크기가 바뀌는 동안 여러 번 배치하지 않고 끝난 뒤 한 번만 배치한다.
        SuspendLayout();
        try{WindowState=FormWindowState.Maximized;}finally{ResumeLayout(true);}
    }

    protected override void OnMouseMove(MouseEventArgs e){
        base.OnMouseMove(e);
        int current=Hit(e.Location);
        if(hit!=current){
            hit=current;
            Invalidate(new Rectangle(0,0,Width,Bar));
        }
    }

    protected override void OnMouseLeave(EventArgs e){
        base.OnMouseLeave(e);
        hit=-1;
        Invalidate(new Rectangle(0,0,Width,Bar));
    }

    protected override void OnMouseDown(MouseEventArgs e){
        base.OnMouseDown(e);
        if(e.Button!=MouseButtons.Left || e.Y>=Bar || Hit(e.Location)>=0)return;

        ReleaseCapture();
        if(e.Clicks==2){
            Zoom();
            return;
        }

        var p=PointToScreen(e.Location);
        SendMessage(Handle,0xA1,2,(p.Y<<16)|(p.X&65535));
    }

    protected override void OnMouseClick(MouseEventArgs e){
        base.OnMouseClick(e);
        if(e.Button!=MouseButtons.Left)return;

        int action=Hit(e.Location);
        if(action>=4&&action-4<Commands.Count){
            ShowCommands(action-4);
            return;
        }

        switch(action){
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

        if(m.Msg==0xA3 && m.WParam==2){
            Zoom();
            return;
        }

        base.WndProc(ref m);
    }

    internal static void SwitchTheme(){
        dark=!dark;
        foreach(var window in Application.OpenForms.OfType<WindWindow>().ToArray())window.ApplyTheme();
#if !EDITOR_TESTS
        try{
            Directory.CreateDirectory(Path.GetDirectoryName(Preference)!);
            File.WriteAllText(Preference,dark?"dark":"light");
        }
        catch(Exception e)when(e is IOException or UnauthorizedAccessException){
            MessageBox.Show("이 창에만 테마를 적용했습니다. "+e.Message);
        }
#endif
    }

    static void DrawBoundary(object? sender,PaintEventArgs e){
        if(sender is not Panel p)return;

        // 선 그리기는 화면에 바로 그릴 때 느려서 한 점 두께의 면으로 채운다.
        using var border=new SolidBrush(Shade(0x141415,0xBAC7D3));
        e.Graphics.FillRectangle(border,0,p.Height-1,p.Width,1);
        if(p.Name=="toolbar")return;

        e.Graphics.FillRectangle(border,0,0,p.Width,1);
        e.Graphics.FillRectangle(border,0,0,1,p.Height);
        e.Graphics.FillRectangle(border,p.Width-1,0,1,p.Height);
    }

    protected virtual void OnPaletteChanged(){}

    static void ThemeHandle(object? sender,EventArgs e){
        SetWindowTheme(((Control)sender!).Handle,dark?"DarkMode_Explorer":null,null);
    }

    static void ThemeScrollbars(Control control){
        control.HandleCreated-=ThemeHandle;
        control.HandleCreated+=ThemeHandle;
        if(control.IsHandleCreated)ThemeHandle(control,EventArgs.Empty);
    }

    // 항목 높이를 정하면 콤보 창이 바로 만들어진다. waiting 을 받으면 최종 글꼴이 정해진 뒤로 미룬다.
    void ApplyTheme(List<ComboBox>? waiting=null){
        BackColor=Soft;
        ForeColor=Ink;

        void PaintChildren(Control host){
            foreach(Control c in host.Controls){
                switch(c){
                    case DataGridView grid:
                        grid.BackgroundColor=PanelColor;
                        grid.GridColor=Shade(0x39393C,0xC5D2DD);
                        grid.BorderStyle=BorderStyle.None;
                        foreach(var bar in grid.Controls.OfType<ScrollBar>())ThemeScrollbars(bar);
                        grid.ColumnHeadersBorderStyle=DataGridViewHeaderBorderStyle.Single;
                        grid.DefaultCellStyle=new DataGridViewCellStyle(grid.DefaultCellStyle){
                            BackColor=PanelColor,ForeColor=Ink,SelectionBackColor=Selected,SelectionForeColor=Ink};

                        grid.ColumnHeadersDefaultCellStyle=
                            new DataGridViewCellStyle(grid.ColumnHeadersDefaultCellStyle){
                            BackColor=Shade(0x343437,0xDBE4EE),ForeColor=Ink,
                            SelectionBackColor=Shade(0x343437,0xDBE4EE),SelectionForeColor=Ink};

                        grid.AlternatingRowsDefaultCellStyle.BackColor=Shade(0x252527,0xEFF4F8);
                        if(grid.EditingControl is {} input){
                            input.BackColor=Field;
                            input.ForeColor=Ink;
                        }

                        break;

                    case WindButton:break;
                    case Button b:
                        if(b.BackColor!=Gold){
                            b.BackColor=PanelColor;
                            b.ForeColor=Ink;
                        }

                        break;

                    case NumericUpDown num:
                        num.BackColor=Field;
                        num.ForeColor=Ink;
                        num.BorderStyle=BorderStyle.FixedSingle;
                        break;
                    case ListBox or TextBoxBase or ComboBox:
                        c.BackColor=c is ListBox?PanelColor:Field;
                        c.ForeColor=Ink;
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

                            if(box.DrawMode==DrawMode.OwnerDrawFixed){
                                if(waiting!=null)waiting.Add(box);
                                else box.ItemHeight=box.Font.Height+5;
                            }
                        }

                        if(c is RichTextBox {Name:"summary"}){
                            c.BackColor=PanelColor;
                            continue;
                        }

                        if(c is TextBoxBase tb)
                            tb.BorderStyle=c is NodeSearchBox?BorderStyle.None:BorderStyle.FixedSingle;
                        if(c is ListBox list){
                            list.BorderStyle=BorderStyle.None;
                            if(list.DrawMode==DrawMode.Normal && !list.HorizontalScrollbar){
                                list.DrawMode=DrawMode.OwnerDrawFixed;
                                list.ItemHeight=list.Font.Height+9;

                                list.DrawItem+=(_,e)=>{
                                    if(e.Index<0)return;

                                    bool active=e.State.HasFlag(DrawItemState.Selected);
                                    using var fill=
                                        new SolidBrush(active?Selected:e.Index%2==0?PanelColor
                                            :Shade(0x252527,0xEFF4F8));
                                    e.Graphics.FillRectangle(fill,e.Bounds);
                                    TextRenderer.DrawText(e.Graphics,list.GetItemText(list.Items[e.Index]),e.Font,
                                        Rectangle.Inflate(e.Bounds,-8,0),
                                        active?Teal:Ink,
                                        TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.EndEllipsis|TextFormatFlags.NoPrefix);
                                };
                            }
                        }

                        if(c is ListBox or ComboBox or TextBoxBase{Multiline:true})ThemeScrollbars(c);
                        break;

                    case Label label:
                        label.ForeColor=label.Name=="accent"?Teal:label.Font.Bold?Ink:Gray;
                        if(label.Name=="summary")label.BackColor=PanelColor;
                        break;
                    case Panel panel:
                        if(panel.AutoScroll)ThemeScrollbars(panel);
                        if(panel.Name is "toolbar" or "surface"){
                            panel.Paint-=DrawBoundary;
                            panel.Paint+=DrawBoundary;
                        }

                        c.BackColor=c.Name switch{"toolbar"=>Shade(0x242426,0xDBE4EE),"surface"=>PanelColor,
                            _=>host.BackColor};
                        c.SuspendLayout();
                        PaintChildren(c);
                        c.ResumeLayout(true);
                        break;

                    case CheckBox check:
                        check.FlatStyle=FlatStyle.Flat;
                        check.ForeColor=Ink;
                        check.FlatAppearance.BorderColor=Shade(0x92ACC5,0x49677E);
                        check.FlatAppearance.CheckedBackColor=Selected;
                        check.FlatAppearance.MouseOverBackColor=Field;
                        break;
                }
            }
        }

        if(!FixedPalette)PaintChildren(this);
        OnPaletteChanged();
        Invalidate(true);
    }
}
