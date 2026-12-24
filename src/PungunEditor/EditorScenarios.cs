namespace Wind;

sealed partial class Editor
{
    void OpenScenarios()
    {
        if(!grid.EndEdit())return;
        if(model.Changes!=0){Error("먼저 표의 변경 사항을 저장하거나 실행 취소하세요.");return;}
        string? Common()=>model.Files.FirstOrDefault(f=>Path.GetFileName(f.Path).Equals("fixdata.bin",StringComparison.OrdinalIgnoreCase))?.Path;
        if(Common()==null)OpenFixed();
        if(Common() is not {} path)return;
        try{
            var source=new ScenarioSource(Path.GetDirectoryName(Path.GetDirectoryName(path)!)!);
            using var faces=new OfficerFaces(source.Root);
            using var dialog=new ScenarioWindow(source,faces,MapArt(source));
            dialog.ShowDialog(this);
        }catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException){Error(x.Message);}
    }

    // 지도 그림을 읽지 못해도 표로는 편집할 수 있다.
    ScenarioMapArt? MapArt(ScenarioSource source)
    {
        try{return new(source.Root,source.Towns.Length);}
        catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException or ArgumentException or KeyNotFoundException or JsonException)
        {Error("지도를 열지 못해 표로 엽니다.\n"+x.Message);return null;}
    }

    internal sealed partial class ScenarioWindow : WindWindow
    {
        const int MainWidth=1320,MainHeight=800,FieldHeight=38;
        static readonly string[] Groups=["사실 시나리오","IF·가상 시나리오","유저 시나리오"];
        static readonly ScenarioTable[] Tables=[..ScenarioBook.TableNames.Keys];
        protected override bool StartMaximized=>true;
        protected override Size LayoutSize=>new(MainWidth,MainHeight);

        sealed record Choice(int Value,string Text){public override string ToString()=>Text;}

        readonly ScenarioSource source;
        readonly OfficerFaces faces;
        readonly OfficerPicker picker=new();
        readonly WindCombo groups=new(){DropDownStyle=ComboBoxStyle.DropDownList,AccessibleName="시나리오 종류"};
        readonly ListBox list=new(){Dock=DockStyle.Fill,IntegralHeight=false,AccessibleName="시나리오 목록"};
        readonly NodeSearchBox search=new(){AccessibleName="이름, 세력, 도시 검색"};
        readonly CheckBox onlyChanged=new(){Text="변경한 항목만",AutoSize=true};
        readonly DataGridView rows=new(){VirtualMode=true,ReadOnly=true,AllowUserToAddRows=false,AllowUserToDeleteRows=false,AllowUserToResizeRows=false,RowHeadersVisible=false,
            SelectionMode=DataGridViewSelectionMode.FullRowSelect,MultiSelect=true,BorderStyle=BorderStyle.None,CellBorderStyle=DataGridViewCellBorderStyle.SingleHorizontal,
            EnableHeadersVisualStyles=false,ColumnHeadersHeightSizeMode=DataGridViewColumnHeadersHeightSizeMode.DisableResizing,ColumnHeadersHeight=36,
            AutoSizeColumnsMode=DataGridViewAutoSizeColumnsMode.Fill,Dock=DockStyle.Fill,AccessibleName="시나리오 자료"};
        readonly Dictionary<ScenarioTable,Button> tabs=[];
        readonly Button info,mapTab,add,delete,toggle,export,remove,undo,save;
        readonly Label heading=SoldierWindow.Note(""),hint=SoldierWindow.Note(""),place=SoldierWindow.Note(""),status=SoldierWindow.Note("");
        readonly PictureBox portrait=new(){SizeMode=PictureBoxSizeMode.Zoom,Dock=DockStyle.Fill};
        readonly Panel fields=new(){Dock=DockStyle.Fill},center=new(){Dock=DockStyle.Fill};
        readonly CheckBox withOfficers=new(){Text="주인을 바꾸면 그 도시의 장수도 함께 옮기기",Checked=true,Dock=DockStyle.Fill};
        readonly Dictionary<(ScenarioTable,ScenarioField),Control> inputs=[];
        readonly Dictionary<ScenarioTable,Panel> forms=[];
        ScenarioEntry[] shown=[];
        ScenarioBook? book;
        ScenarioTable table=ScenarioTable.Officer;
        bool showInfo;
        int[] visible=[];
        (int Column,bool Down) order=(-1,false);
        bool binding;

        internal ScenarioWindow(ScenarioSource source,OfficerFaces faces,ScenarioMapArt? art)
        {
            this.source=source;
            this.faces=faces;
            this.art=art;
            showMap=art!=null;
            if(showMap)table=ScenarioTable.City;
            Text="풍운 에디터    ·    시나리오 편집";
            Font=Face(10);
            StartPosition=FormStartPosition.Manual;
            var area=Screen.FromPoint(Cursor.Position).WorkingArea;
            Shown+=(_,_)=>CenterIn(this,area);
            AutoScaleMode=AutoScaleMode.Dpi;
            AutoScaleDimensions=new SizeF(96,96);
            MinimumSize=new Size(1100,700);
            Size=new Size(MainWidth,MainHeight);
            CenterIn(this,area);
            heading.Font=Face(13,true);

            groups.Items.AddRange(Groups);
            toggle=ActionButton("게임 메뉴에 넣기",0,ToggleShown);
            export=ActionButton("내보내기",0,ExportFile);
            remove=ActionButton("지우기",0,RemoveFile);
            var body=new TableLayoutPanel{Dock=DockStyle.Fill,Padding=new Padding(10),ColumnCount=3,RowCount=1};
            foreach(int width in new[]{17,57,26})body.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,width));
            body.RowStyles.Add(new RowStyle(SizeType.Percent,100));
            body.Controls.Add(SoldierWindow.Section("시나리오",(40,groups),(0,list),(42,ActionButton("새 유저 시나리오",0,CreateNew,true)),
                (42,Line(ActionButton("가져오기",0,ImportFile),export)),(42,Line(toggle,remove))),0,0);

            var bar=new FlowLayoutPanel{Dock=DockStyle.Fill,WrapContents=false};
            mapTab=ActionButton("지도",70,OpenMap);
            if(art!=null)bar.Controls.Add(mapTab);
            foreach(var kind in Tables)bar.Controls.Add(tabs[kind]=ActionButton(ScenarioBook.TableNames[kind],70,()=>Open(kind)));
            bar.Controls.Add(info=ActionButton("정보",70,()=>{showInfo=true;showMap=false;Present();}));
            add=ActionButton("기록 추가",96,AddRow);
            delete=ActionButton("기록 지우기",108,DeleteRows);
            var tools=new FlowLayoutPanel{Dock=DockStyle.Fill,WrapContents=false};
            var frame=search.Framed(DockStyle.None);
            frame.Width=260;
            onlyChanged.Margin=new Padding(10,8,10,0);
            guide.Dock=DockStyle.None;guide.Size=new Size(560,40);guide.Margin=new Padding(8,0,0,0);
            tools.Controls.AddRange([frame,onlyChanged,add,delete,guide]);
            center.Controls.AddRange([rows,infoPanel=BuildInfo()]);
            foreach(var kind in Tables)fields.Controls.Add(forms[kind]=BuildForm(kind));
            BuildResidents();
            fields.Controls.Add(stationed);
            if(art!=null)
            {
                map=new(art){Dock=DockStyle.Fill};
                map.Picked+=PickCity;
                map.Painted+=PaintCity;
                map.Dropped+=(to,people)=>MoveOfficers(people,to,false);
                center.Controls.Add(map);
            }
            body.Controls.Add(SoldierWindow.Section("시작 상태",(44,bar),(44,tools),(0,center),(30,status)),1,0);
            body.Controls.Add(SoldierWindow.Section("고른 항목",(36,heading),(110,portrait),(0,fields),(64,hint)),2,0);

            var footer=new Panel{Dock=DockStyle.Bottom,Height=58,Padding=new Padding(18,6,18,10)};
            save=ActionButton("시나리오 저장",138,SaveBook,true);
            undo=ActionButton("실행 취소",100,Undo);
            Button[] actions=[ActionButton("닫기",90,Close),undo,ActionButton("검사",80,ShowFindings),save];
            foreach(var button in actions)button.Dock=DockStyle.Right;
            footer.Controls.AddRange([place,..actions]);
            Controls.AddRange([body,footer]);

            rows.RowTemplate.Height=32;
            rows.DefaultCellStyle=new(){Font=Face(9.5f),BackColor=PanelColor,ForeColor=Ink,SelectionBackColor=Selected,SelectionForeColor=Ink,Padding=new Padding(6,0,4,0)};
            rows.CellValueNeeded+=(_,e)=>{if(e.RowIndex<visible.Length)e.Value=Cell(visible[e.RowIndex],e.ColumnIndex);};
            rows.CellFormatting+=(_,e)=>{if(e.RowIndex<visible.Length && book!.Changed(table,visible[e.RowIndex]))e.CellStyle!.BackColor=Warm;};
            rows.SelectionChanged+=(_,_)=>{if(!binding)BindFields();};
            rows.ColumnHeaderMouseClick+=(_,e)=>{order=(e.ColumnIndex,order.Column==e.ColumnIndex && !order.Down);Fill();};
            search.TextChanged+=(_,_)=>{if(showMap)Locate();else Fill();};
            onlyChanged.CheckedChanged+=(_,_)=>Fill();
            groups.SelectedIndexChanged+=(_,_)=>{if(!binding)ListScenarios(null);};
            list.SelectedIndexChanged+=(_,_)=>{if(!binding && list.SelectedIndex>=0)Choose(shown[list.SelectedIndex]);};
            FormClosing+=(_,e)=>e.Cancel=!Discard();
            groups.SelectedIndex=0;
        }

        static TableLayoutPanel Line(params Control[] parts)
        {
            var row=new TableLayoutPanel{RowCount=1,ColumnCount=parts.Length,Margin=Padding.Empty,Dock=DockStyle.Fill};
            row.RowStyles.Add(new RowStyle(SizeType.Percent,100));
            for(int i=0;i<parts.Length;i++)
            {
                row.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,100f/parts.Length));
                parts[i].Dock=DockStyle.Fill;
                row.Controls.Add(parts[i],i,0);
            }
            return row;
        }
        void Warn(string message)=>MessageBox.Show(this,message,Text,MessageBoxButtons.OK,MessageBoxIcon.Warning);
        bool Ask(string message)=>MessageBox.Show(this,message,Text,MessageBoxButtons.YesNo,MessageBoxIcon.Question,MessageBoxDefaultButton.Button2)==DialogResult.Yes;
        // 파일을 다루는 동작에서 난 오류는 창을 닫지 않고 알린다.
        bool Try(Action action)
        {
            try{action();return true;}
            catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException){Warn(x.Message);return false;}
        }
        bool Discard()=>book is not {Dirty:true} || Ask($"「{book.Name}」의 저장하지 않은 변경을 버릴까요?");

        // 시나리오 목록
        static int GroupOf(ScenarioEntry e)=>e.Fact?0:e.User?2:1;
        static string Kind(ScenarioEntry e)=>e.Type switch{1=>"사실",3=>"가상",_=>"IF"};
        static string Line(ScenarioEntry e)=>e.Error!=null?$"{e.File:D3}   읽을 수 없음":
            (e.User?(e.Listed?"●  ":"○  "):"")+$"{e.Year}년 {e.Month}월   {e.Name}"+(e.Fact?"":$"   ({Kind(e)})");
        void ListScenarios(ScenarioEntry? choose)
        {
            binding=true;
            if(choose!=null)groups.SelectedIndex=GroupOf(choose);
            shown=[..source.Entries.Where(e=>GroupOf(e)==groups.SelectedIndex).OrderBy(e=>e.User?e.File:e.Date).ThenBy(e=>e.File)];
            list.BeginUpdate();
            list.Items.Clear();
            list.Items.AddRange([..shown.Select(Line)]);
            list.SelectedIndex=book==null && choose==null?-1:Array.FindIndex(shown,e=>e.File==(choose??book!.Entry).File && e.Slot==(choose??book!.Entry).Slot);
            list.EndUpdate();
            binding=false;
            if(choose!=null)Read(choose);
            else if(book==null && shown.Length>0)list.SelectedIndex=0;
            Mark();
        }
        void Choose(ScenarioEntry entry)
        {
            if(book!=null && entry==book.Entry)return;
            if(!Discard()){ListScenarios(null);return;}
            Read(entry);
        }
        void Read(ScenarioEntry entry)
        {
            if(!Try(()=>book=new(source,entry)))return;
            // 원작의 사실 시나리오는 외교 관계를 다른 자료에서 읽는다.
            tabs[ScenarioTable.Diplomacy].Visible=!entry.Fact;
            if(entry.Fact && table==ScenarioTable.Diplomacy)table=ScenarioTable.Officer;
            Present();
        }
        void Open(ScenarioTable kind){table=kind;showInfo=showMap=false;order=(-1,false);Present();}

        // 표
        void Present()
        {
            if(book==null)return;
            foreach(var (kind,tab) in tabs)Highlight(tab,!showInfo && !showMap && kind==table);
            Highlight(mapTab,showMap);
            Highlight(info,showInfo);
            add.Visible=delete.Visible=!showInfo && ScenarioBook.Listed(table);
            search.Parent!.Visible=!showInfo;
            onlyChanged.Visible=rows.Visible=!showInfo && !showMap;
            stationed.Visible=guide.Visible=showMap;
            guide.Text="장수나 도시 이름을 치면 찾아갑니다. 장수는 지도로 끌어 옮깁니다.";
            if(map!=null)map.Visible=showMap;
            infoPanel.Visible=showInfo;
            foreach(var (kind,form) in forms)form.Visible=!showInfo && kind==table;
            // 지도에서는 도시 입력칸 아래에 그 도시의 장수 목록을 둔다.
            var town=forms[ScenarioTable.City];
            town.Dock=showMap?DockStyle.Top:DockStyle.Fill;
            if(showMap)stationed.BringToFront();
            else inputs[(ScenarioTable.City,Reset)].Visible=true;
            if(showInfo)BindInfo();
            if(showMap){RefreshView();return;}
            if(!showInfo)
            {
                binding=true;
                rows.RowCount=0;
                rows.Columns.Clear();
                var names=ScenarioBook.Fields[table].Select(f=>f.Name).Prepend(ScenarioBook.Listed(table)?"번호":"이름").ToArray();
                for(int i=0;i<names.Length;i++)rows.Columns.Add(new DataGridViewTextBoxColumn{HeaderText=names[i],MinimumWidth=50,FillWeight=Weight(i),SortMode=DataGridViewColumnSortMode.Programmatic});
                binding=false;
                Fill();
            }
            else BindFields();
            Mark();
        }
        static void Highlight(Button tab,bool on)=>((WindButton)tab).SetAccent(on);
        float Weight(int column)=>column==0?(ScenarioBook.Listed(table)?45:120):ScenarioBook.Fields[table][column-1].Choice switch{
            ScenarioChoice.Force=>125,ScenarioChoice.Officer or ScenarioChoice.City or ScenarioChoice.Post or ScenarioChoice.Kingdom=>100,ScenarioChoice.Number=>62,_=>80};
        string RowName(int id)=>book!.RowName(table,id);
        string Cell(int id,int column)
        {
            if(column==0)return RowName(id);
            var field=ScenarioBook.Fields[table][column-1];
            return book!.Describe(field,book!.Get(table,id,field));
        }

        int[] Picked=>showInfo?[]:showMap?[city]:[..rows.SelectedRows.Cast<DataGridViewRow>().Select(r=>r.Index).Where(i=>i<visible.Length).Order().Select(i=>visible[i])];
        void Fill()=>Fill(Picked);
        void Fill(int[] keep)
        {
            if(book==null || showInfo)return;
            if(showMap)
            {
                if(keep.Length>0)city=keep[0];
                RefreshView();
                return;
            }
            string query=search.Text.Trim();
            int columns=rows.Columns.Count;
            // 숫자 칸은 값이 우연히 맞을 수 있으므로 이름이 나오는 칸만 찾는다.
            bool Match(int id)=>query.Length==0 || $"{id}"==query || Enumerable.Range(0,columns).Any(c=>(c==0 || ScenarioBook.Fields[table][c-1].Choice!=ScenarioChoice.Number) && Cell(id,c).Contains(query,StringComparison.OrdinalIgnoreCase));
            var found=book.Ids(table).Where(id=>(!onlyChanged.Checked || book.Changed(table,id)) && Match(id));
            if(order.Column>=0)
            {
                bool number=order.Column>0 && ScenarioBook.Fields[table][order.Column-1].Choice==ScenarioChoice.Number;
                found=number?found.OrderBy(id=>book.Get(table,id,ScenarioBook.Fields[table][order.Column-1])):found.OrderBy(id=>Cell(id,order.Column),StringComparer.CurrentCulture);
                if(order.Down)found=found.Reverse();
            }
            visible=[..found];
            binding=true;
            rows.RowCount=visible.Length;
            rows.ClearSelection();
            var selected=keep.Select(id=>Array.IndexOf(visible,id)).Where(i=>i>=0).ToArray();
            if(selected.Length==0 && visible.Length>0)selected=[0];
            if(selected.Length>0)
            {
                rows.CurrentCell=rows[0,selected[0]];
                foreach(int i in selected)rows.Rows[i].Selected=true;
            }
            binding=false;
            rows.Invalidate();
            BindFields();
        }

        void RefreshView()
        {
            if(showMap)BindMap();else rows.Invalidate();
            BindFields();
        }

        void Mark()
        {
            bool dirty=book?.Dirty==true;
            save.Enabled=dirty;
            undo.Enabled=dirty && !showInfo;
            var entry=book?.Entry;
            toggle.Enabled=export.Enabled=remove.Enabled=entry?.User==true;
            toggle.Text=entry is {User:true,Listed:true}?"게임 메뉴에서 빼기":"게임 메뉴에 넣기";
            place.Text=entry==null?"":(dirty?"●  ":"")+$"{Kind(entry)}   ·   {entry.Year}년 {entry.Month}월   ·   {book!.Name}   ·   새 게임부터 적용됩니다. 게임을 종료한 뒤 저장하세요.";
            status.Text=showInfo || book==null?"":showMap?map!.Brush==ScenarioMap.NoBrush?"도시를 누르면 오른쪽에서 고칩니다. 지도 옆의 세력을 누르고 도시를 누르면 주인이 바뀝니다.":
                "누르는 도시의 주인이 고른 세력으로 바뀝니다. 오른쪽 단추나 「도시 고르기」로 끝냅니다.":$"{visible.Length:N0}개 표시   ·   {Picked.Length:N0}개 선택   ·   여러 줄을 고르면 함께 바뀝니다";
        }

        void Undo()
        {
            if(book?.Undo()!=true)return;
            Fill();
            Mark();
        }
        void AddRow()
        {
            int row=-1;
            if(!Try(()=>book!.Edit(()=>row=book.Add(table))))return;
            search.Text="";
            Fill([row]);
            Mark();
        }
        void DeleteRows()
        {
            int[] picked=Picked;
            book!.Edit(()=>{foreach(int row in picked)book.Delete(table,row);});
            Fill([]);
            Mark();
        }

        protected override void Dispose(bool disposing)
        {
            if(disposing){picker.Dispose();statusMenu.Dispose();art?.Dispose();}
            base.Dispose(disposing);
        }
    }
}
