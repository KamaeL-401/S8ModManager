namespace Wind;

sealed class NodeMenu : ToolStripDropDown
{
    readonly GraphCanvas canvas;
    readonly NodeSearchBox query=new(){Name="query",AccessibleName="노드 검색"};
    readonly ListBox groups=new(){Name="groups"},results=new(){Name="results"};
    readonly Label empty=
        new(){Text="일치하는 노드가 없습니다.",Dock=DockStyle.Fill,TextAlign=ContentAlignment.MiddleCenter};
    readonly Label scope=new(){Dock=DockStyle.Fill,TextAlign=ContentAlignment.MiddleLeft};
    readonly Color ink=Color.FromArgb(229,230,233),dim=Color.FromArgb(170,173,180);
    readonly KeyValuePair<UnitKind,UnitSpec>[] entries=FlowGraph.MenuEntries.ToArray();
    Point insertion;
    float menuScale=1;

    int Pixels(int size)=>(int)Math.Round(size*menuScale);

    public NodeMenu(GraphCanvas canvas){
        this.canvas=canvas;
        Padding=Padding.Empty;
        AutoClose=true;
        DropShadowEnabled=true;
        Font=canvas.Font;
        BackColor=Color.FromArgb(43,43,46);

        var panel=new TableLayoutPanel{BackColor=BackColor,ForeColor=ink,Font=Font,
            Padding=new Padding(Pixels(8)),Size=new(Pixels(434),Pixels(457)),ColumnCount=2,RowCount=5};
        panel.ColumnStyles.Add(new(SizeType.Absolute,Pixels(136)));
        panel.ColumnStyles.Add(new(SizeType.Percent,100));
        panel.RowStyles.Add(new(SizeType.Absolute,Pixels(42)));
        panel.RowStyles.Add(new(SizeType.Absolute,Pixels(34)));
        panel.RowStyles.Add(new(SizeType.Percent,100));
        panel.RowStyles.Add(new(SizeType.Absolute,Pixels(45)));
        panel.RowStyles.Add(new(SizeType.Absolute,Pixels(30)));
        query.BackColor=Color.FromArgb(26,26,28);
        query.ForeColor=ink;

        var bar=query.Framed(DockStyle.Fill);
        panel.Controls.Add(bar,0,0);
        panel.SetColumnSpan(bar,2);
        panel.Controls.Add(new Label{Text="  노드 추가",Dock=DockStyle.Fill,TextAlign=ContentAlignment.MiddleLeft,
            ForeColor=dim},0,1);
        scope.ForeColor=dim;
        panel.Controls.Add(scope,1,1);

        foreach(var box in new[]{groups,results}){
            box.Dock=DockStyle.Fill;
            box.BorderStyle=BorderStyle.None;
            box.IntegralHeight=false;
            box.BackColor=box==groups?Color.FromArgb(36,36,39):BackColor;
            box.ForeColor=ink;
            box.DrawMode=DrawMode.OwnerDrawFixed;
            box.ItemHeight=Pixels(30);
            box.DrawItem+=DrawRow;
            box.TabStop=false;

            box.MouseMove+=(_,e)=>{
                int i=box.IndexFromPoint(e.Location);
                if(i>=0&&i!=box.SelectedIndex)box.SelectedIndex=i;
            };

            box.MouseDown+=(_,e)=>{
                int i=box.IndexFromPoint(e.Location);
                if(i<0||e.Button!=MouseButtons.Left)return;

                box.SelectedIndex=i;
                if(box==results)AcceptSelection();
                else query.Focus();
            };
        }

        panel.Controls.Add(groups,0,2);
        var right=new Panel{Dock=DockStyle.Fill,Margin=Padding.Empty};
        empty.ForeColor=dim;
        right.Controls.AddRange([results,empty]);
        panel.Controls.Add(right,1,2);

        var explanation=
            new Label{Dock=DockStyle.Fill,ForeColor=ink,TextAlign=ContentAlignment.MiddleLeft,
                Padding=new Padding(Pixels(6),0,0,0)};

        panel.Controls.Add(explanation,0,3);
        panel.SetColumnSpan(explanation,2);
        results.SelectedIndexChanged+=(_,_)=>explanation.Text=
            results.SelectedItem is UnitKind kind?FlowGraph.Explain(kind):"";
        var help=new Label{Dock=DockStyle.Fill,ForeColor=dim,TextAlign=ContentAlignment.BottomLeft,
            Text="  ↑ ↓  선택       ← →  분류       Enter  추가       Esc  닫기"};
        panel.Controls.Add(help,0,4);
        panel.SetColumnSpan(help,2);
        Items.Add(new ToolStripControlHost(panel){Margin=Padding.Empty,Padding=Padding.Empty,AutoSize=false,
            Size=panel.Size});
        groups.Items.Add("전체");

        groups.SelectedIndexChanged+=(_,_)=>Filter();
        query.TextChanged+=(_,_)=>Filter();

        query.KeyDown+=(_,e)=>{
            if(HandleKey(e.KeyData))e.SuppressKeyPress=true;
        };

        groups.SelectedIndex=0;
    }

    void DrawRow(object? sender,DrawItemEventArgs e){
        var box=(ListBox)sender!;
        if(e.Index<0||e.Index>=box.Items.Count)return;

        bool selected=e.State.HasFlag(DrawItemState.Selected);
        var bounds=e.Bounds;
        using var bg=new SolidBrush(selected?Color.FromArgb(61,93,122):box.BackColor);
        e.Graphics.FillRectangle(bg,bounds);

        var spec=box==results?FlowGraph.Library[(UnitKind)box.Items[e.Index]]:null;
        string group=spec?.Group??(string)box.Items[e.Index];
        Color accent=group=="전체"?ink:GraphCanvas.Accent(group);
        using var mark=new SolidBrush(accent);

        int cy=bounds.Top+bounds.Height/2;
        e.Graphics.FillEllipse(mark,Pixels(10),cy-Pixels(4),Pixels(8),Pixels(8));
        var area=Rectangle.FromLTRB(Pixels(26),bounds.Top,bounds.Right-Pixels(10),bounds.Bottom);
        const TextFormatFlags flags=TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine|TextFormatFlags.NoPrefix;
        TextRenderer.DrawText(e.Graphics,spec?.Name??group,Font,area,ink,flags);
        TextRenderer.DrawText(e.Graphics,spec==null?"›":group,Font,area,selected?ink:dim,flags|TextFormatFlags.Right);
    }

    void Filter(){
        if(groups.SelectedItem is not string group)return;

        query.AccessibleName=group+" 노드 검색";
        results.BeginUpdate();
        results.Items.Clear();

        foreach(var pair in entries){
            var spec=pair.Value;
            if(groups.SelectedIndex!=0&&spec.Group!=group)continue;
            if(canvas.Graph.Matches(pair.Key,query.Text))results.Items.Add(pair.Key);
        }

        int count=results.Items.Count;
        if(count>0)results.SelectedIndex=0;
        results.EndUpdate();
        results.Visible=count>0;
        empty.Visible=count==0;
        scope.Text=$"  {group}   ·   {count}개";
    }

    bool HandleKey(Keys key){
        switch(key){
            case Keys.Escape:
                Close();
                return true;
            case Keys.Enter:
                AcceptSelection();
                return true;
            case Keys.Up:case Keys.Down:
                if(results.Items.Count>0)
                    results.SelectedIndex=
                    Math.Clamp(results.SelectedIndex+(key==Keys.Down?1:-1),0,results.Items.Count-1);
                return true;
            case Keys.Left:case Keys.Right:
                if(query.Text.Length!=0)return false;

                groups.SelectedIndex=Math.Clamp(groups.SelectedIndex+(key==Keys.Right?1:-1),0,groups.Items.Count-1);
                return true;
            default:return false;
        }
    }

    protected override bool ProcessCmdKey(ref Message m,Keys keyData)=>
        HandleKey(keyData)||base.ProcessCmdKey(ref m,keyData);

    public void AcceptSelection(){
        if(results.SelectedItem is not UnitKind kind)return;
        Close();
        canvas.Insert(kind,insertion,true);
    }

    public void OpenAt(Point world,Point client){
        var area=Screen.FromControl(canvas).WorkingArea;
        menuScale=Math.Min(((WindWindow)canvas.FindForm()!).LayoutRatio,Math.Min(area.Width/450f,area.Height/480f));
        Font=canvas.Font;
        var host=(ToolStripControlHost)Items[0];
        var panel=(TableLayoutPanel)host.Control;
        panel.SuspendLayout();
        panel.Padding=new Padding(Pixels(8));
        panel.ColumnStyles[0].Width=Pixels(136);
        panel.RowStyles[0].Height=Pixels(42);
        panel.RowStyles[1].Height=Pixels(34);
        panel.RowStyles[3].Height=Pixels(56);
        panel.RowStyles[4].Height=Pixels(30);
        groups.ItemHeight=results.ItemHeight=Pixels(30);
        host.Size=panel.Size=new Size(Pixels(434),Pixels(466));
        panel.ResumeLayout(true);
        insertion=world;
        groups.BeginUpdate();
        while(groups.Items.Count>1)groups.Items.RemoveAt(groups.Items.Count-1);
        foreach(string group in entries.Where(p=>canvas.Graph.Available(p.Key)).Select(p=>p.Value.Group).Distinct())
            groups.Items.Add(group);
        groups.EndUpdate();
        groups.SelectedIndex=0;
        query.Clear();
        Filter();
        Show(canvas,client);
        query.Focus();
    }
}
