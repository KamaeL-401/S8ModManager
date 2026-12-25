namespace Wind;

sealed partial class Editor : WindWindow
{
        protected override bool StartMaximized=>true;
    static Font Face(float size,bool bold=false)=>
        new("맑은 고딕",size*1.43f,bold?FontStyle.Bold:FontStyle.Regular,GraphicsUnit.Pixel);
    Workspace model=new();
    string mod="",save="",fix="";
    readonly ListBox nav=new(){Dock=DockStyle.Fill,IntegralHeight=false,DrawMode=DrawMode.OwnerDrawFixed,
        BackColor=PanelColor,BorderStyle=BorderStyle.None,ItemHeight=34};

    readonly ComboBox groups=
        new WindCombo(){Dock=DockStyle.Top,DropDownStyle=ComboBoxStyle.DropDownList,FlatStyle=FlatStyle.Flat,
            BackColor=Soft,ForeColor=Teal};

    readonly NodeSearchBox find=new(){AccessibleName="이름, 항목 또는 값 검색"};
    readonly CheckBox changed=new(){Text="변경만",AutoSize=true},all=new(){Text="전체 검색",AutoSize=true};
    readonly Label title=LabelOf("",15,true), sub=LabelOf("",9),status=LabelOf("",9),detail=LabelOf("",9);

    readonly DataGridView grid=
        new(){Dock=DockStyle.Fill,AllowUserToAddRows=false,AllowUserToDeleteRows=false,AllowUserToResizeRows=false,
        BorderStyle=BorderStyle.None,BackgroundColor=PanelColor,RowHeadersVisible=false,EnableHeadersVisualStyles=false,
        ColumnHeadersHeight=38,VirtualMode=true,MultiSelect=false,SelectionMode=DataGridViewSelectionMode.CellSelect,
        CellBorderStyle=DataGridViewCellBorderStyle.SingleHorizontal,GridColor=Soft,
        EditMode=DataGridViewEditMode.EditOnEnter,
        AutoSizeColumnsMode=DataGridViewAutoSizeColumnsMode.Fill};

    readonly Button apply,export,report;
    readonly Stack<(Entry Item,string Was)> history=new();
    List<(Page Page, Entry Cell)> view=[];

    Page? current;
    bool loading;
    static Label LabelOf(string text,float size,bool bold=false)=>new(){Text=text,AutoEllipsis=true,Dock=DockStyle.Fill,
        TextAlign=ContentAlignment.MiddleLeft,ForeColor=bold?Ink:Gray,Font=Face(size,bold)};

    static Button ActionButton(string label,int width,Action action,bool accent=false){
        Button b=new WindButton(accent){FlatStyle=FlatStyle.Flat,Width=width,Height=35,Text=label,Cursor=Cursors.Hand,
            BackColor=accent?Gold:Color.FromArgb(45,68,73),ForeColor=accent?Ink:Color.White,Font=Face(9,true),
            Margin=new Padding(3,0,3,4)};

        b.FlatAppearance.BorderSize=0;
        b.Click+=(_,_)=>action();
        return b;
    }

    public Editor(string start=""){
        Text="풍운 에디터";
        Font=Face(10);
        BackColor=Soft;
        ForeColor=Ink;
        AutoScaleMode=AutoScaleMode.Dpi;
        AutoScaleDimensions=new SizeF(96,96);
        ConfigureWindow(this);
        KeyPreview=true;
        AllowDrop=true;

        var header=new FlowLayoutPanel{Dock=DockStyle.Top,AutoSize=true,AutoSizeMode=AutoSizeMode.GrowAndShrink,
            BackColor=Ink,Padding=new Padding(16,12,12,9),WrapContents=true};
        apply=ActionButton("변경 저장",102,Commit,true);
        export=ActionButton("세이브 사본",108,Export);
        report=ActionButton("파일 상태",93,Report);
        header.Controls.AddRange([ActionButton("연의전 편집",116,()=>OpenStories(AuthoringMode.Chronicles),true),
            ActionButton("이벤트 편집",116,()=>OpenStories(AuthoringMode.Events),true),
            ActionButton("병종 편집",105,OpenSoldiers,true),ActionButton("장수 편집",105,OpenOfficers,true),
            ActionButton("시나리오 편집",128,OpenScenarios,true),ActionButton("모드 폴더",100,OpenMod),
            ActionButton("원작 파일",91,OpenFixed),
            ActionButton("세이브 열기",113,OpenSave),export,ActionButton("백업 복원",95,Restore),report,
            ActionButton("에이전트",98,AgentSettings),apply]);
        Commands.Insert(0,("파일",menu=>{
            AddItem(menu,"모드 폴더 열기",OpenMod);
            AddItem(menu,"원작 파일 열기",OpenFixed);
            AddItem(menu,"세이브 열기",OpenSave);
            menu.Items.Add(new ToolStripSeparator());
            AddItem(menu,"변경 저장",Commit,apply.Enabled);
            AddItem(menu,"세이브 사본",Export,export.Enabled);
            AddItem(menu,"백업 복원",Restore);
            AddItem(menu,"닫기",Close);
        }));
        Commands.Insert(1,("편집",menu=>{
            AddItem(menu,"실행 취소",Undo,history.Count>0);
            AddItem(menu,"원래 값",ResetCell,grid.CurrentCell!=null);
            AddItem(menu,"검색",()=>{
                find.Focus();
                find.SelectAll();
            });
        }));
        Commands.Add(("도구",menu=>{
            foreach(Button button in header.Controls.OfType<Button>()
                .Where(b=>b.Visible&&(b.Text.EndsWith("편집")||b==graphTool)))
                AddItem(menu,button.Text,button.PerformClick);
            AddItem(menu,"파일 상태",Report);
            AddItem(menu,"에이전트",AgentSettings);
        }));
        header.Name="toolbar";
        header.Controls.AddRange([traitTool,graphTool]);
        header.Controls.SetChildIndex(traitTool,3);
        header.Controls.SetChildIndex(graphTool,4);
        foreach(Control c in header.Controls)if(c.Text is "원작 파일" or "백업 복원" or "에이전트" or "세이브 사본")
            c.Visible=false;
        ShowTraitTools(null);
        traitTool.Click+=(_,_)=>OpenTraitTool(false);
        graphTool.Click+=(_,_)=>OpenTraitTool(true);

        var left=new Panel{Dock=DockStyle.Left,Width=255,Name="surface",BackColor=PanelColor,
            Padding=new Padding(8,6,8,9)};
        left.Controls.Add(nav);
        var groupBox=new Panel{Dock=DockStyle.Top,Height=39,Padding=new Padding(4,4,4,3)};
        groupBox.Controls.Add(groups);
        left.Controls.Add(groupBox);

        groups.SelectionChangeCommitted+=(_,_)=>{
            if(loading || groups.SelectedItem is not string group)return;
            int idx=nav.Items.IndexOf(group);
            if(idx>=0){
                nav.SelectedIndex=idx+1;
                nav.TopIndex=idx;
            }
        };

        var center=new Panel{Dock=DockStyle.Fill,Padding=new Padding(19,14,19,9)};
        var heading=new Panel{Dock=DockStyle.Top,Height=110};
        title.Dock=DockStyle.Top;
        title.Height=36;
        sub.Dock=DockStyle.Top;
        sub.Height=26;

        var filters=new FlowLayoutPanel{Dock=DockStyle.Bottom,Height=49,WrapContents=false,AutoScroll=true};
        all.Margin=new Padding(10,6,3,0);
        changed.Margin=new Padding(5,6,6,0);
        var searchFrame=find.Framed(DockStyle.None);
        searchFrame.Width=300;
        filters.Controls.AddRange([searchFrame,all,changed,ActionButton("실행 취소",91,Undo),
            ActionButton("원래 값",84,ResetCell)]);
        heading.Controls.AddRange([filters,sub,title]);
        status.Dock=DockStyle.Bottom;
        status.Height=35;
        status.Name="accent";
        status.ForeColor=Teal;
        detail.Dock=DockStyle.Bottom;
        detail.Height=33;

        // 목록이 테두리를 직접 그리면 4K 화면에서 그리기 시간의 절반이 든다. 한 점 큰 판에 테두리를 맡긴다.
        var frame=new Panel{Dock=DockStyle.Fill};
        grid.Dock=DockStyle.None;
        grid.Anchor=AnchorStyles.Top|AnchorStyles.Bottom|AnchorStyles.Left|AnchorStyles.Right;
        grid.Bounds=Rectangle.Inflate(frame.ClientRectangle,-1,-1);
        frame.Controls.Add(grid);

        frame.Paint+=(_,e)=>{
            var brush=SystemBrushes.ControlText;
            e.Graphics.FillRectangle(brush,0,0,frame.Width,1);
            e.Graphics.FillRectangle(brush,0,frame.Height-1,frame.Width,1);
            e.Graphics.FillRectangle(brush,0,0,1,frame.Height);
            e.Graphics.FillRectangle(brush,frame.Width-1,0,1,frame.Height);
        };

        center.Controls.AddRange([frame,detail,status,heading]);
        Controls.AddRange([center,left,header]);
        grid.RowTemplate.Height=35;
        grid.RowHeightInfoNeeded+=(_,e)=>e.Height=grid.RowTemplate.Height;
        grid.DefaultCellStyle=new(){Font=Face(9.5f),BackColor=PanelColor,ForeColor=Ink,SelectionBackColor=Selected,
            SelectionForeColor=Ink,Padding=new Padding(6,0,4,0)};
        grid.ColumnHeadersDefaultCellStyle=new(){Font=Face(9,true),Padding=new Padding(5,0,0,0)};
        string[] heads=["대상 / 경로","항목","원래 값","편집할 값","입력 범위"];
        int[] weights=[29,23,14,18,16];

        for(int i=0;i<5;i++){
            var col=new DataGridViewTextBoxColumn{HeaderText=heads[i],ReadOnly=i!=3,FillWeight=weights[i],
                MinimumWidth=60,SortMode=DataGridViewColumnSortMode.NotSortable};
            grid.Columns.Add(col);
        }

        nav.DrawItem+=DrawItem;
        nav.SelectedIndexChanged+=(_,_)=>{
            if(loading)return;

            if(nav.SelectedItem is not Page selected){
                if(nav.SelectedIndex>=0 && nav.SelectedIndex+1<nav.Items.Count)nav.SelectedIndex++;
                return;
            }

            if(!grid.EndEdit())return;

            loading=true;
            current=selected;
            groups.SelectedItem=selected.Group;
            all.Checked=false;
            changed.Checked=false;
            find.Clear();
            loading=false;
            RefreshRows();
        };

        grid.CellValueNeeded+=(_,e)=>{
            if(e.RowIndex<0||e.RowIndex>=view.Count)return;
            var (page,r)=view[e.RowIndex];
            e.Value=e.ColumnIndex switch{0=>(all.Checked?page.Title+" / ":"")+r.Path,1=>r.Name,2=>r.Initial,3=>r.Value,
                4=>r.Hint,_=>""};
        };

        grid.CellFormatting+=(_,e)=>{
            if(e.RowIndex<0 || e.RowIndex>=view.Count)return;

            var cell=e.CellStyle!;
            bool edit=e.ColumnIndex==3,dirty=view[e.RowIndex].Cell.Changed;
            cell.BackColor=dirty?Warm:edit?(e.RowIndex%2==0?Shade(0x26323F,0xDCF1EE):Shade(0x293747,0xCDE9E4)):
                e.RowIndex%2==0?PanelColor:Shade(0x252527,0xEFF4F8);
            cell.ForeColor=dirty && edit?Shade(0xFFD588,0x804200):edit?Teal:e.ColumnIndex==4?Gray:Ink;
            cell.SelectionBackColor=Shade(0x345780,0xACDED5);
            cell.SelectionForeColor=Shade(0xFFFFFF,0x132E34);
        };

        grid.CellPainting+=(_,e)=>{
            // 칸 아래 줄을 선 대신 면으로 채워 목록을 빨리 그린다.
            if(e.RowIndex<0 || e.Graphics==null)return;

            e.Paint(e.ClipBounds,e.PaintParts&~DataGridViewPaintParts.Border);
            using var line=new SolidBrush(grid.GridColor);
            e.Graphics.FillRectangle(line,e.CellBounds.X,e.CellBounds.Bottom-1,e.CellBounds.Width,1);
            e.Handled=true;
        };

        grid.EditingControlShowing+=(_,e)=>{
            e.Control.BackColor=Field;
            e.Control.ForeColor=Ink;
        };

        grid.CellValidating+=(_,e)=>{
            if(e.ColumnIndex!=3 || e.RowIndex<0 || e.RowIndex>=view.Count || loading)return;
            var row=view[e.RowIndex].Cell;

            try{row.Validate(e.FormattedValue?.ToString()??"");}
            catch(Exception x){
                e.Cancel=true;
                Error(x.Message);
            }
        };

        grid.CurrentCellDirtyStateChanged+=(_,_)=>{apply.Enabled=grid.IsCurrentCellDirty || model.Changes>0;};
        grid.CellValuePushed+=(_,e)=>{
            if(e.ColumnIndex!=3 || e.RowIndex<0 || e.RowIndex>=view.Count || loading)return;
            try{Change(view[e.RowIndex].Cell,e.Value?.ToString()??"");}
            catch(Exception x){Error(x.Message);}
        };

        grid.CurrentCellChanged+=(_,_)=>Details();
        grid.CellDoubleClick+=(_,e)=>{
            if(e.RowIndex<0 || !grid.EndEdit())return;

            var row=view[e.RowIndex].Cell;
            using var dialog=
                new WindWindow{Text=row.Name+"   ·   "+row.Path,Size=new Size(680,300),
                    StartPosition=FormStartPosition.CenterParent,Font=Font,Padding=new Padding(14)};

            var edit=new TextBox{Multiline=true,Dock=DockStyle.Fill,Text=row.Value,ScrollBars=ScrollBars.Vertical};
            var ok=ActionButton("값 적용",130,()=>{
                try{
                    Change(row,edit.Text);
                    dialog.Close();
                }catch(Exception x){Error(x.Message);}
            },true);
            ok.Dock=DockStyle.Bottom;
            dialog.Controls.AddRange([edit,ok]);
            dialog.ShowDialog(this);
            RefreshRows();
        };

        find.TextChanged+=(_,_)=>RefreshRows();
        all.CheckedChanged+=(_,_)=>RefreshRows();
        changed.CheckedChanged+=(_,_)=>RefreshRows();
        FormClosing+=(_,e)=>e.Cancel=!Discard();
        DragEnter+=(_,e)=>e.Effect=
            e.Data?.GetDataPresent(DataFormats.FileDrop)==true?DragDropEffects.Copy:DragDropEffects.None;
        DragDrop+=(_,e)=>{if(e.Data?.GetData(DataFormats.FileDrop) is string[] paths)OpenPath(paths[0]);};

        Load+=(_,_)=>{
            if(start!="")OpenPath(start,false);
            else if(Detect() is string path)OpenPath(path,false);
            else Welcome();
        };
    }

    void Change(Entry item,string value){
        if(item.Value==value)return;

        string was=item.Value;
        item.Set(value);
        history.Push((item,was));
        UpdateStatus();
        grid.Invalidate();
    }

    void ResetCell(){
        if(grid.CurrentRow is not { } row || !grid.EndEdit())return;

        var item=view[row.Index].Cell;
        Change(item,item.Initial);
        RefreshRows();
    }

    void Undo(){
        if(!grid.EndEdit()||!history.TryPop(out var last))return;
        last.Item.Value=last.Was;
        RefreshRows();
    }

    void Details(){
        int index=grid.CurrentCell?.RowIndex??-1;
        detail.Text=index>=0&&index<view.Count?view[index].Page.File.Path+"    •    "+view[index].Cell.Path:"";
    }

    void DrawItem(object? sender,DrawItemEventArgs e){
        if(e.Index<0)return;

        var page=nav.Items[e.Index] as Page;
        var bounds=e.Bounds;
        using var brush=new SolidBrush(page==current?Selected:PanelColor);
        e.Graphics.FillRectangle(brush,bounds);

        if(page==current && page!=null){
            using var bar=new SolidBrush(Teal);
            e.Graphics.FillRectangle(bar,bounds.X,bounds.Y+4,3,bounds.Height-8);
        }

        var font=PixelFont((page==null?8.75f:9.5f)*ViewScale*1.43f,page==null||page==current);
        string line=page==null?(string)nav.Items[e.Index]:(page.Dirty?"●  ":"")+page.Title;
        TextRenderer.DrawText(e.Graphics,line,font,Rectangle.Inflate(bounds,-9,0),
            page==null?Gray:page==current?Teal:Ink,
            TextFormatFlags.Left|TextFormatFlags.VerticalCenter|TextFormatFlags.EndEllipsis|TextFormatFlags.NoPrefix);
    }

    void RefreshRows(){
        if(loading || !grid.EndEdit())return;
        loading=true;

        try{
            grid.RowCount=0;
            string query=find.Text.Trim();
            bool Match(string s)=>s.Contains(query,StringComparison.OrdinalIgnoreCase);
            view.Clear();

            foreach(var page in model.Pages){
                if(!all.Checked && page!=current)continue;
                bool match=Match(page.Title);
                foreach(var r in page.Rows)
                    if((!changed.Checked||r.Changed) && (match||Match(r.Name)||Match(r.Path)||Match(r.Value)))
                        view.Add((page,r));
            }

            grid.RowCount=view.Count;
            title.Text=all.Checked?"전체 검색":current?.Title??"파일을 선택하세요";
            sub.Text=all.Checked?"열린 파일에서 대상·항목·값을 찾습니다.":current==null?"":
                (current.Group+"   /   "+Path.GetFileName(current.File.Path)+"     ·     "+Hint(current));
            Details();
            UpdateStatus();
        }finally{loading=false;}
    }

    string Hint(Page p){
        string name=Path.GetFileName(p.File.Path);
        if(name=="balance.json")return "연의전은 지급 명성만 변경할 수 있습니다. 같은 항목은 개인 설정이 우선합니다.";
        if(name=="cities-map.json")return "깃발 배율만 편집합니다. 도시 위치와 도로 연결은 고정됩니다.";
        if(name=="road-settings.json")return "배율은 소수 둘째 자리까지 입력할 수 있습니다.";
        if(name=="settings.user.json")return "배포 설정에 우선하는 개인값입니다.";
        if(name is "rules.json" or "technique-balance.json")return "같은 항목은 개인 설정이 우선합니다.";
        if(p.Group=="모드 세이브")return "진행 단계, 장수 번호, 배치 기록은 원본을 유지합니다.";
        if(p.Group=="원작 밸런스")return "원작 공통 파일입니다. 기존 세이브에 이미 기록된 값은 따로 편집하세요.";
        if(p.Group.Contains("세이브"))return "슬롯과 연결된 파일을 함께 백업합니다.";

        return "초록색 열에서 편집합니다. 긴 값은 두 번 클릭하세요.";
    }

    void UpdateStatus(){
        int count=model.Changes;
        apply.Enabled=count>0;
        export.Enabled=model.Slot!=null;
        status.Text=$"표시 {view.Count:N0}개     •     변경 {count:N0}개     •     "
            +(save==""?"세이브 미선택"
                :Path.GetFileName(save)+(model.State==null?""
                    :"   + 모드")+(model.Files.Any(f=>f.Path.EndsWith(".cities.bin"))?"   + 도시":""))+
          (model.Notes.Count>0?$"     •     파일 상태 {model.Notes.Count}건":"");
        nav.Invalidate();
        Text=(count>0?"* ":"")+"풍운 에디터"+(mod!=""?"   /   "+Path.GetFileName(mod):"");
    }

    internal static string? FindMod(string folder){
        foreach(var subdir in new[]{"","scripts/mods/s8.pungun","game/scripts/mods/s8.pungun",
            "scheme-battle-test/game/scripts/mods/s8.pungun"}){
            var path=Path.TrimEndingDirectorySeparator(Path.GetFullPath(Path.Combine(folder,subdir)));
            if(Path.GetFileName(path).Equals("s8.pungun",StringComparison.OrdinalIgnoreCase)
                && File.Exists(Path.Combine(path,"mod.json"))
                || File.Exists(Path.Combine(path,"assets/data/balance.json"))
                || File.Exists(Path.Combine(path,"road-settings.json")))return path;
        }

        return null;
    }

    internal static string? Detect()=>ModDiscovery.Detect();

    void Welcome(){
        RefreshRows();
        sub.Text="게임이나 모드 폴더, 원작 fixdata.bin 또는 게임 세이브를 선택하거나 이 창에 끌어 놓으세요.";
    }

    void Error(string message)=>MessageBox.Show(this,message,"풍운 에디터",MessageBoxButtons.OK,MessageBoxIcon.Warning);
    bool Confirm(string message)=>
        MessageBox.Show(this,message,"풍운 에디터",MessageBoxButtons.YesNo,MessageBoxIcon.Question,
            MessageBoxDefaultButton.Button2)==DialogResult.Yes;
    bool Discard()=>
        grid.EndEdit() && (model.Changes==0 || Confirm($"저장하지 않은 변경 {model.Changes}개를 버릴까요?"));

    void OpenMod(){
        using var dlg=
            new FolderBrowserDialog{Description="게임 폴더 또는 설치한 모드 폴더 선택",UseDescriptionForTitle=true,
                InitialDirectory=mod};

        if(dlg.ShowDialog(this)==DialogResult.OK)OpenPath(dlg.SelectedPath);
    }

    void OpenFixed(){
        using var dlg=
            new OpenFileDialog{Title="원작 PK 공통 데이터",InitialDirectory=model.Root,
                Filter="PK 원작 데이터|fixdata.bin"};

        if(dlg.ShowDialog(this)==DialogResult.OK)OpenPath(dlg.FileName);
    }

    internal static string SaveFolder(){
        string home=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
            "KoeiTecmo/SAN8R/SAVE_DATA");
        if(!Directory.Exists(home))
            home=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile),
                "OneDrive/Documents/KoeiTecmo/SAN8R/SAVE_DATA");
        return home;
    }

    void OpenSave(){
        string home=SaveFolder();
        using var dlg=
            new OpenFileDialog{Title="원작 세이브 선택 · 연결된 모드 파일도 함께 엽니다",
                InitialDirectory=Path.GetDirectoryName(save)??home,
            Filter="삼국지 8 리메이크 PK|*savedataPK*.bin|모든 파일|*.*"};

        if(dlg.ShowDialog(this)==DialogResult.OK)OpenPath(dlg.FileName);
    }

    void OpenPath(string path,bool remember=true){
        if(!Discard())return;
        if(Directory.Exists(path)){
            if((FindMod(path)??FindMod(TraitRoot(path)??path)) is string folder){
                if(LoadFiles(folder,save,"","풍운 설정")){
                    ShowTraitTools(TraitRoot(folder));
                    if(remember)ModDiscovery.Remember(folder);
                }
            }
            else if(TraitRoot(path) is string game){
                if(LoadFiles("","","")){
                    ShowTraitTools(game);
                    sub.Text="설치한 모드의 편집 도구를 위에서 선택하세요.   "+game;
                    if(remember)ModDiscovery.Remember(game);
                }
            }else Error("게임 폴더에서 풍운, 기재 편집기 또는 루아 효과 모드를 찾지 못했습니다.");
        }else if(Path.GetFileName(path).Equals("fixdata.bin",StringComparison.OrdinalIgnoreCase))
            LoadFiles(mod,save,path,"원작 밸런스");
        else{
            foreach(string ext in new[]{".s8mods.bin",".s8mods",".cities.bin"})
                if(path.EndsWith(ext,StringComparison.OrdinalIgnoreCase)){
                    path=path[..^ext.Length];
                    break;
                }

            LoadFiles(mod==""&&Detect() is string found?FindMod(found)??"":mod,path,fix,"게임 세이브");
        }
    }

    bool LoadFiles(string folder,string slot,string common,string group="",string page=""){
        UseWaitCursor=Visible;
        try{
            var next=Workspace.Open(folder,slot,common);
            if(group=="원작 밸런스" && !next.Pages.Any(p=>p.Group==group))
                throw new InvalidDataException(string.Join("\n",next.Notes));

            loading=true;
            nav.BeginUpdate();
            groups.BeginUpdate();

            try{
                mod=next.Mod;
                save=next.SavePath;
                fix=common;
                model=next;
                history.Clear();
                find.Clear();
                changed.Checked=all.Checked=false;
                nav.Items.Clear();
                groups.Items.Clear();
                string[] order=["게임 세이브","모드 세이브","도시 세이브","풍운 설정","원작 밸런스","지도와 도시"];

                foreach(var g in model.Pages.GroupBy(p=>p.Group).OrderBy(g=>Array.IndexOf(order,g.Key))){
                    groups.Items.Add(g.Key);
                    nav.Items.Add(g.Key);
                    foreach(var p in g)nav.Items.Add(p);
                }

                current=nav.Items.OfType<Page>().FirstOrDefault(p=>p.Group==group && (page==""||p.Title==page))
                    ??nav.Items.OfType<Page>().FirstOrDefault();
                nav.SelectedItem=current;
                groups.SelectedItem=current?.Group;
                if(current!=null)nav.TopIndex=Math.Max(0,nav.SelectedIndex-1);
            }finally{
                groups.EndUpdate();
                nav.EndUpdate();
                loading=false;
            }

            RefreshRows();
            if(model.Notes.Count>0)sub.Text+="   ·   파일 상태에서 안내를 확인하세요.";
            return true;
        }catch(Exception x){
            Error(x.Message);
            return false;
        }
        finally{UseWaitCursor=false;}
    }

    bool Review(string heading,string body,bool confirm){
        using var dlg=
            new WindWindow{Text=heading,Font=Font,Size=new Size(885,510),StartPosition=FormStartPosition.CenterParent,
                Padding=new Padding(15),BackColor=Soft};

        var txt=new TextBox{Multiline=true,ReadOnly=true,BackColor=PanelColor,ScrollBars=ScrollBars.Both,WordWrap=false,
            Dock=DockStyle.Fill,
            Text=body.ReplaceLineEndings(Environment.NewLine),Font=Face(9.5f)};

        var bar=new FlowLayoutPanel{Dock=DockStyle.Bottom,FlowDirection=FlowDirection.RightToLeft,Height=46,
            Padding=new Padding(0,10,0,0)};
        var close=ActionButton(confirm?"취소":"닫기",110,()=>dlg.DialogResult=DialogResult.Cancel);
        bar.Controls.Add(close);
        dlg.CancelButton=close;
        if(confirm)bar.Controls.Add(ActionButton("확인 후 적용",135,()=>dlg.DialogResult=DialogResult.OK,true));
        dlg.Controls.AddRange([txt,bar]);

        return dlg.ShowDialog(this)==DialogResult.OK;
    }

    void Report(){
        string msg=$"파일 {model.Files.Count}개    항목 {model.Pages.Sum(p=>p.Rows.Count):N0}개\n\n"
            +string.Join("\n",model.Notes)+"\n\n";
        Review("파일 상태",
            msg+string.Join("\n",model.Files.Select(f=>$"{f.Pages.Sum(p=>p.Rows.Count),6:N0}    {f.Path}")),false);
    }


    void Commit(){
        if(!grid.EndEdit() || model.Changes==0)return;

        var summary=new StringBuilder("게임을 종료한 뒤 적용하세요. 기존 파일은 자동 백업합니다.\n");
        if(model.Pages.Any(p=>p.Group=="원작 밸런스"&&p.Dirty))
            summary.AppendLine("원작 공통 파일의 변경은 다른 슬롯에도 영향을 줄 수 있습니다.");
        if(model.Files.Any(d=>d.Dirty&&d.Pages.Any(p=>p.Group.Contains("세이브"))))
            foreach(var d in model.Files.Where(d=>d.Pages.Any(p=>p.Group.Contains("세이브"))))
            summary.AppendLine("슬롯 묶음   "+d.Path);

        foreach(var p in model.Pages.Where(p=>p.Dirty)){
            summary.AppendLine("\n"+p.File.Path+"\n"+p.Title);
            foreach(var r in p.Rows.Where(r=>r.Changed))
                summary.AppendLine($"  {r.Path}  /  {r.Name}     {r.Initial}  →  {r.Value}");
        }

        if(!Review($"변경 {model.Changes}개 저장",summary.ToString(),true))return;

        try{
            var backup=model.Commit();
            LoadFiles(mod,save,fix,current?.Group??"",current?.Title??"");
            MessageBox.Show(this,"저장했습니다.\n\n백업 위치\n"+backup,"풍운 에디터");
        }catch(Exception x){Error(x.Message);}
    }

    void Export(){
        if(!grid.EndEdit() || model.Slot==null)return;

        using var dlg=
            new FolderBrowserDialog{Description="수정한 세이브 묶음만 내보낼 빈 폴더 선택",UseDescriptionForTitle=true};
        if(dlg.ShowDialog(this)!=DialogResult.OK)return;

        try{
            model.Export(dlg.SelectedPath);
            MessageBox.Show(this,"세이브 사본을 저장하고 다시 읽어 확인했습니다. 원본은 그대로입니다.","풍운 에디터");
        }
        catch(Exception x){Error(x.Message);}
    }

    void Restore(){
        if(!Discard())return;

        if(!Directory.Exists(Transactions.Home)){
            Error("저장한 백업이 없습니다.");
            return;
        }

        using var dlg=
            new FolderBrowserDialog{InitialDirectory=Transactions.Home,
                Description="복원할 날짜별 백업 폴더를 선택하세요.",UseDescriptionForTitle=true};

        if(dlg.ShowDialog(this)!=DialogResult.OK)return;

        try{
            string dir=dlg.SelectedPath;
            var items=Transactions.Receipt(dir);
            if(!Review("백업 복원",
                "게임을 종료한 뒤 다음 파일을 복원하세요.\n\n"+string.Join("\n",items.Select(i=>i.Path)),true))return;

            string backup=Transactions.Restore(dir);
            LoadFiles(mod,save,fix,current?.Group??"",current?.Title??"");
            MessageBox.Show(this,
                backup==""?"삭제한 각본을 원래 칸에 복원했습니다. 게임을 다시 시작해 적용하세요."
                :"복원했습니다.\n복원 전 백업\n"+backup,"풍운 에디터");
        }catch(Exception x){Error(x.Message);}
    }

    protected override bool ProcessCmdKey(ref Message msg,Keys keyData){
        switch(keyData){
            case Keys.Control|Keys.S:
                Commit();
                return true;
            case Keys.Control|Keys.O:
                OpenSave();
                return true;
            case Keys.Control|Keys.F:
                find.Focus();
                find.SelectAll();
                return true;
            case Keys.Control|Keys.Z when !find.Focused && !grid.IsCurrentCellInEditMode:
                Undo();
                return true;
        }

        return base.ProcessCmdKey(ref msg,keyData);
    }
#if EDITOR_TESTS
    public void Smoke(string output,string slot){
        Require(current?.Title=="도로 이동·편성" && view.Count>=8,"start page");
        agentCapture=Path.Combine(Path.GetDirectoryName(output)!,"agent-settings.png");
        AgentSettings();
        agentCapture=null;

        // 최대화된 창은 크기를 바꿀 수 없어 풀고 시작한다. 크기는 윈도 화면 배율에 맞춘다.
        Size Scaled(int width,int height)=>new(width*DeviceDpi/96,height*DeviceDpi/96);
        WindowState=FormWindowState.Normal;
        Size=Scaled(1720,1000);
        FitLayout();
        PerformLayout();

        var initial=Size;
        var first=nav.ItemHeight;
        var rowHeight=grid.Rows[0].Height;

        for(int i=0;i<2;i++){
            Size=Scaled(2240,1320);
            FitLayout();
            PerformLayout();
            Require(nav.ItemHeight>first && grid.Rows[0].Height>rowHeight,"expand");
            Size=Scaled(1110,690);
            FitLayout();
            PerformLayout();
            Require(nav.ItemHeight<first && grid.Rows[0].Height<rowHeight,"shrink");
            Size=initial;
            FitLayout();
            PerformLayout();
            Require(nav.ItemHeight==first && grid.Rows[0].Height==rowHeight,"scale drift");
        }

        SwitchTheme();
        SwitchTheme();
        Require(grid.DefaultCellStyle.BackColor==PanelColor
            && grid.AlternatingRowsDefaultCellStyle.BackColor.GetBrightness()<.5f,"dark grid");
        var toolbar=Controls.OfType<FlowLayoutPanel>().Single(panel=>panel.Name=="toolbar");
        foreach(string label in new[]{"연의전 편집","이벤트 편집"})
            Require(toolbar.Controls.OfType<Button>().Single(button=>button.Text==label).Enabled,
                "authoring entry "+label);
        DrawToBitmapAndSave();

        using(var direct=new StoryForm("",model,AuthoringMode.Events)){
            direct.Show();
            direct.TestDirectEvents();
        }

        using(var form=new StoryForm(Path.Combine(Path.GetDirectoryName(slot)!,"story-test"),model)){
            form.Show();
            form.Test(Path.Combine(Path.GetDirectoryName(output)!,"story.png"));
            form.Close();
        }

        grid.CurrentCell=grid[3,0];
        grid.BeginEdit(true);
        ((TextBox)grid.EditingControl!).Text="1.25";
        var ended=grid.EndEdit();
        Require(ended && view[0].Cell.Value=="1.25" && apply.Enabled,
            $"grid edit {ended} {view[0].Cell.Value} {apply.Enabled}");
        Require(grid[1,0].InheritedStyle.BackColor.GetBrightness()<.5f,"unreadable grid");
        Undo();
        Require(model.Changes==0,"grid undo");
        all.Checked=true;
        find.Text="거리 배율";
        Require(view.Count>=4,"global filter");
        OpenPath(slot);
        Require(export.Enabled && groups.Items.Contains("모드 세이브") && groups.Items.Contains("도시 세이브"),
            "sidecar UI");
        Require(current?.Title=="도시 자원·내정" && view.Count>=67*10,"slot view");
        nav.SelectedItem=model.Pages.First(p=>p.Title=="위명·장수");
        Require(view.Count>0 && view.Any(r=>r.Cell.Name.Contains("점수")),"mod view");

        void DrawToBitmapAndSave(){
            using var bitmap=new Bitmap(Width,Height);
            DrawToBitmap(bitmap,new Rectangle(0,0,Width,Height));
            bitmap.Save(output,System.Drawing.Imaging.ImageFormat.Png);
        }
    }
#endif
}
#if !EDITOR_TESTS
static class Program
{
    [System.Runtime.InteropServices.DllImport("user32.dll")] static extern nint GetLastActivePopup(nint window);
    [System.Runtime.InteropServices.DllImport("user32.dll")] static extern bool AllowSetForegroundWindow(int pid);
    [System.Runtime.InteropServices.DllImport("user32.dll")] static extern bool SetForegroundWindow(nint window);
    [System.Runtime.InteropServices.DllImport("user32.dll")] static extern bool ShowWindow(nint window,int mode);
    [System.Runtime.InteropServices.DllImport("user32.dll")] static extern bool IsIconic(nint window);

    [STAThread]
    static void Main(string[] args){
        using var instance=new Mutex(true,@"Local\PungunEditor.1",out bool first);
        using var activate=new EventWaitHandle(false,EventResetMode.AutoReset,@"Local\PungunEditor.Activate.1");
        if(!first){
            using var self=System.Diagnostics.Process.GetCurrentProcess();
            foreach(var process in System.Diagnostics.Process.GetProcessesByName(self.ProcessName)){
                using(process){
                    try{
                        if(process.Id!=self.Id && process.SessionId==self.SessionId)
                            AllowSetForegroundWindow(process.Id);
                    }
                    catch(InvalidOperationException){}
                }
            }

            activate.Set();
            return;
        }

        ApplicationConfiguration.Initialize();
        using var main=new Editor(args.FirstOrDefault()??"");
        using var timer=new System.Windows.Forms.Timer{Interval=175};

        timer.Tick+=(_,_)=>{
            if(!activate.WaitOne(0))return;

            var popup=GetLastActivePopup(main.Handle);
            if(IsIconic(main.Handle))ShowWindow(main.Handle,9);
            if(IsIconic(popup))ShowWindow(popup,9);
            var area=Screen.FromPoint(Cursor.Position).WorkingArea;
            Editor.CenterIn(main,area);
            if(popup!=main.Handle && Control.FromHandle(popup) is Form dialog)
                Editor.CenterIn(dialog,area);
            SetForegroundWindow(popup);
        };

        timer.Start();
        Application.Run(main);
        instance.ReleaseMutex();
    }
}
#endif
