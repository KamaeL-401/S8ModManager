using Wind.Stories;

namespace Wind;

sealed partial class Editor
{
    internal static readonly Icon Brand = LoadIcon();

    static Icon LoadIcon(){
        using var stream=typeof(Editor).Assembly.GetManifestResourceStream("Wind.Pungun.ico")!;
        using var icon=new Icon(stream,32,32);
        return (Icon)icon.Clone();
    }

    static Size Fit(Size a,Size b)=>new(Math.Min(a.Width,b.Width),Math.Min(a.Height,b.Height));

    internal static void CenterIn(Form form,Rectangle area){
        if(form.WindowState!=FormWindowState.Normal)return;

        form.MinimumSize=Fit(form.MinimumSize,area.Size);
        form.Size=Fit(form.Size,area.Size);
        form.Location=new Point(area.Left+(area.Width-form.Width)/2,area.Top+(area.Height-form.Height)/2);
    }

    static void ConfigureWindow(Form form){
        form.Icon=Brand;
        form.MinimumSize=new Size(990,620);
        form.Size=new Size(1720,1000);
        var area=Screen.FromPoint(Cursor.Position).WorkingArea;
        form.StartPosition=FormStartPosition.Manual;
        CenterIn(form,area);
        form.Shown+=(_,_)=>CenterIn(form,area);
    }

    enum AuthoringMode { Chronicles, Events }

    void OpenStories(AuthoringMode mode){
        if(mode==AuthoringMode.Chronicles && string.IsNullOrEmpty(mod)){
            OpenMod();
            if(string.IsNullOrEmpty(mod))return;
        }

        using var stories=new StoryForm(mod,model,mode);
        stories.ShowDialog(this);
    }

    sealed partial class StoryForm : WindWindow
    {
        protected override bool StartMaximized=>true;
        readonly string root;
        readonly ListBox books=SlotList();

        static ListBox SlotList()=>new(){Dock=DockStyle.Fill,IntegralHeight=false,BorderStyle=BorderStyle.None,
            DrawMode=DrawMode.OwnerDrawFixed,ItemHeight=54,Font=Face(10)};

        void DrawSlot(object? sender,DrawItemEventArgs e){
            if(sender is not ListBox list || (uint)e.Index>=list.Items.Count)return;

            bool official=list==events,selected=e.State.HasFlag(DrawItemState.Selected);
            string label=official?EventSlot(e.Index):StorySlot(e.Index+1);
            string caption=list.Items[e.Index]?.ToString()??"";
            string description=caption.StartsWith(label)?caption[label.Length..].TrimStart():caption;
            bool vacant=!official && description=="＋ 새 연의전";
            Color accent=official?Shade(0xF5CF8A,0x804915):Teal;
            var r=e.Bounds;
            int pad=Math.Max(6,r.Height/6);
            using var bg=new SolidBrush(selected?(official?Warm:Selected):PanelColor);
            using var edge=new SolidBrush(selected?accent:Field);
            e.Graphics.FillRectangle(bg,r);
            e.Graphics.FillRectangle(edge,r.Left,r.Bottom-1,r.Width,1);
            if(selected)e.Graphics.FillRectangle(edge,r.Left,r.Top,4,r.Height);

            var first=new Rectangle(r.Left+pad,r.Top+2,r.Width-2*pad,r.Height/2-1);
            const TextFormatFlags flags=
                TextFormatFlags.SingleLine|TextFormatFlags.VerticalCenter|TextFormatFlags.NoPrefix|
                TextFormatFlags.EndEllipsis|TextFormatFlags.NoPadding;
            TextRenderer.DrawText(e.Graphics,label,list.Font,first,accent,flags);
            if(official && collection!=null && e.Index<collection.Entries.Count)
                TextRenderer.DrawText(e.Graphics,$"ID {collection.Entries[e.Index].Id:D3}",list.Font,first,Gray,
                    flags|TextFormatFlags.Right);
            first.Y+=r.Height/2-2;
            TextRenderer.DrawText(e.Graphics,description,list.Font,first,vacant?Gray:Ink,flags);
        }

        readonly Label status=LabelOf("",10);

        readonly Panel scroll=
            new(){Name="surface",Dock=DockStyle.Fill,AutoScroll=true,BackColor=PanelColor,
                Padding=new Padding(16,8,18,16)};

        readonly TableLayoutPanel fields=
            new(){Dock=DockStyle.Top,AutoSize=true,ColumnCount=2,RowCount=0,AutoSizeMode=AutoSizeMode.GrowAndShrink};
        readonly ComboBox kind=Picker(UserBook.Kinds),stage=Picker([]),time=Picker(UserBook.Times),
            place=Picker(UserBook.Places.Keys),music=Picker(UserBook.Music.Keys);
        readonly TextBox title=Box(32,300),name=Box(32,410),summary=Box(150),dialogue=Box(1500),
            question=Box(40),choiceA=Box(18,210),choiceB=Box(18,210),resultA=Box(100),resultB=Box(100);
        readonly NumericUpDown year=Number(999),month=Number(12,1),hero=Number(5199),actor=Number(5199),
            city=Number(67),fameA=Number(1000),fameB=Number(1000);
        readonly CheckBox enabled=new(){Text="게임에 등록",AutoSize=true},
            branch=new(){Text="두 선택지 사용",AutoSize=true};
        readonly Button saveStory,deleteStory,add,remove;
        UserBook book=new();
        byte[]? original;
        int slot,step;
        bool busy,dirty,invalid;

        string FileName=>UserBook.FileAt(root,slot);

        static TextBox Box(int limit,int width=0)=>
            new(){MaxLength=limit,Width=width,Anchor=AnchorStyles.Left|AnchorStyles.Right,
                BorderStyle=BorderStyle.FixedSingle};

        static NumericUpDown Number(int max,int min=0)=>new(){Minimum=min,Maximum=max,Width=85};

        static ComboBox Picker(IEnumerable<string> items){
            ComboBox box=new WindCombo(){DropDownStyle=ComboBoxStyle.DropDownList,Width=128,
                FlatStyle=FlatStyle.Standard};
            box.Items.AddRange(items.ToArray());
            return box;
        }

        static Label Hint(string text)=>new(){Text=text,AutoSize=true,ForeColor=Gray,Margin=new Padding(8,6,3,5)};

        static FlowLayoutPanel Line(params Control[] items){
            FlowLayoutPanel row=
                new(){Dock=DockStyle.Fill,AutoSize=true,AutoSizeMode=AutoSizeMode.GrowAndShrink,Margin=Padding.Empty};
            row.Controls.AddRange(items);
            return row;
        }

        void Section(string text,int index){
            int row=fields.RowCount++;
            fields.RowStyles.Add(new RowStyle(SizeType.AutoSize));
            var strip=new Panel{Dock=DockStyle.Top,Height=40,Margin=new Padding(2,9,4,4)};

            strip.Paint+=(_,e)=>{
                var g=e.Graphics;
                int h=strip.Height;
                using var bg=new SolidBrush(Shade(0x344961,0xDAE7F0));
                g.FillRectangle(bg,strip.ClientRectangle);

                var icon=Art($"prt_list_icon_0{index}_00");
                if(icon!=null)g.DrawImage(icon,7,2,(h-4)*7/9,h-4);
                using var font=Face(11*ViewScale,true);
                TextRenderer.DrawText(g,text,font,new Rectangle(icon==null?10:h+6,0,strip.Width-h-10,h),
                    Shade(0xFFDB94,0x694514),TextFormatFlags.VerticalCenter|TextFormatFlags.SingleLine);
            };

            fields.Controls.Add(strip,0,row);
            fields.SetColumnSpan(strip,2);
        }

        void Row(string label,Control field){
            int row=fields.RowCount++;
            fields.RowStyles.Add(new RowStyle(SizeType.AutoSize));
            var caption=LabelOf(label,10,true);
            caption.Margin=new Padding(3,6,5,6);
            field.Margin=new Padding(3,4,3,4);
            fields.Controls.Add(caption,0,row);
            fields.Controls.Add(field,1,row);
        }

        public StoryForm(string folder,Workspace workspace,AuthoringMode mode=AuthoringMode.Chronicles){
            data=workspace;
            root=folder;
            LoadDecoration(data.Root);

            // 창을 만드는 동안 미리보기 창 장식을 뒤에서 읽어 둔다.
            chrome=Task.Run(()=>{
                var source=new SceneAssets(data.Root);
                return (source,source.LoadWindows());
            });
            books.DrawItem+=DrawSlot;
            events.DrawItem+=DrawSlot;
            Text=mode==AuthoringMode.Events?"이벤트 편집  ·  풍운 에디터":"연의전 편집  ·  풍운 에디터";
            Font=Face(11);
            ForeColor=Ink;
            BackColor=Soft;
            AutoScaleMode=AutoScaleMode.Dpi;
            AutoScaleDimensions=new SizeF(96,96);
            ConfigureWindow(this);

            var bar=new FlowLayoutPanel{Dock=DockStyle.Top,BackColor=Ink,AutoSize=true,Padding=new Padding(14,12,8,9)};
            bar.Name="toolbar";
            saveStory=ActionButton("연의전 저장   Ctrl+S",162,()=>SaveBook(),true);
            deleteStory=ActionButton("연의전 삭제",115,()=>{
                try{
                    DeleteBook(prompt=>MessageBox.Show(this,prompt,"연의전 삭제",MessageBoxButtons.YesNo,
                        MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)==DialogResult.Yes);
                }catch(Exception ex){
                    MessageBox.Show(this,ex.Message,"삭제하지 못했습니다",MessageBoxButtons.OK,MessageBoxIcon.Warning);
                }
            });
            bar.Controls.AddRange([saveStory,ActionButton("미리 보기",110,Preview),deleteStory]);

            var left=new Panel{Name="surface",Dock=DockStyle.Left,Width=255,Padding=new Padding(10,6,10,10),
                BackColor=PanelColor};
            var head=LabelOf($"연의전 슬롯    01 – {UserBook.Slots:D2}",11,true);
            head.Name="accent";
            head.Height=44;
            head.Dock=DockStyle.Top;
            left.Controls.Add(books);
            left.Controls.Add(head);
            fields.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute,108));
            fields.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,100));
            add=ActionButton("단계 추가",102,()=>ChangeCount(true));
            remove=ActionButton("마지막 삭제",115,()=>ChangeCount(false));
            fields.SuspendLayout();

            void Only(bool official,Action build){
                int start=fields.Controls.Count;
                build();

                foreach(var control in fields.Controls.Cast<Control>().Skip(start)){
                    (official?eventRows:storyRows).Add(control);
                    control.Visible=!official;
                }
            }

            Section("사건 정보",0);
            Only(true,BuildEventInfo);
            Only(false,()=>{
                Row("연의전 이름",Line(title,kind,enabled));
                Row("진행 순서",Line(stage,add,remove,Hint("이전 단계 완료 후 개방")));
                Row("사건 이름",Line(name));
                Row("사건 설명",summary);
            });
            Section("발생 조건과 등장인물",1);
            Only(true,BuildEventConditions);
            Only(false,()=>{
                Row("시작 조건",Line(year,Hint("년"),month,Hint("월부터"),time,Hint("0년이면 날짜 제한 없음")));
                Row("종료 조건",Line(endYear,Hint("년"),endMonth,Hint("월까지"),Hint("0년이면 기한 없음")));
                Row("추가 조건",Line(ActionButton("조건 편집",107,EditRules),ruleInfo));
            });

            Label StoryHint(string text){
                var hint=Hint(text);
                storyRows.Add(hint);
                return hint;
            }

            Row("도시",Line(city,cityInfo,StoryHint("0은 모든 도시")));
            Row("주인공",Line(hero,ActionButton("장수 검색",93,()=>Pick(hero)),heroInfo,StoryHint("0은 제한 없음")));
            Row("상대",Line(actor,ActionButton("장수 검색",93,()=>Pick(actor)),actorInfo,StoryHint("0은 문관")));
            music.Width=164;
            Section("장면 연출",2);
            Row("장면",Line(place,ActionButton("배경 둘러보기",126,Gallery),Hint("음악"),music));
            dialogue.Multiline=true;
            dialogue.AcceptsReturn=true;
            dialogue.HideSelection=false;
            dialogue.Height=145;
            dialogue.WordWrap=false;
            dialogue.ScrollBars=ScrollBars.Both;
            cast.Width=256;
            cast.FormattingEnabled=true;

            cast.Format+=(_,e)=>e.Value=e.ListItem switch {
                "자동"=>"자동 · 주인공 좌 / 상대 우","두 사람"=>"주인공 좌 / 상대 우",
                "두 사람 좌우 반전"=>"상대 좌 / 주인공 우","주인공만"=>"주인공 왼쪽","상대만"=>"상대 오른쪽",
                _=>e.ListItem
            };

            Row("인물 표시",Line(cast,Hint("장면 기본 배치")));
            Only(true,BuildEventDialogue);
            Only(false,()=>{
                Row("현재 대사",
                    Line(ActionButton("주인공",84,()=>SetVoice("주인공")),ActionButton("상대",75,()=>SetVoice("상대")),
                    ActionButton("내레이션",103,()=>SetVoice("내레이션"))));
                Row("중앙 독백",Line(ActionButton("주인공 중앙",123,()=>SetVoice("주인공(중앙)")),
                    ActionButton("상대 중앙",110,()=>SetVoice("상대(중앙)")),Hint("현재 줄만 한 명 표시")));
                Row("대사",dialogue);
                Row("",Line(Hint("윗단추로 현재 줄의 화자를 바꿉니다. 내레이션은 인물을 숨깁니다.")));
            });
            editA=ActionButton("",143,()=>EditOutcome(false));
            editB=ActionButton("",143,()=>EditOutcome(true));
            Only(true,BuildEventResults);
            Only(false,()=>{
                Section("선택지와 결과",3);
                Row("결과 설정",Line(branch,Hint("선택지를 끄면 첫 번째 결과만 적용됩니다.")));
                Row("선택 질문",question);
                Row("선택 1",Line(choiceA,Hint("명성"),fameA,editA));
                Row("결과 1",resultA);
                Row("선택 2",Line(choiceB,Hint("명성"),fameB,editB));
                Row("결과 2",resultB);
            });
            fields.ResumeLayout(true);
            scroll.Controls.Add(fields);
            status.Name="accent";
            status.Dock=DockStyle.Bottom;
            status.Height=42;
            status.Padding=new Padding(14,0,5,0);
            status.ForeColor=Teal;

            var body=new Panel{Dock=DockStyle.Fill};
            body.Controls.AddRange([scroll,BuildPreview()]);

            void ResizeScene(){
                int minimum=(int)(545*LayoutRatio);
                previewPanel.Width=Math.Max(240,Math.Min(body.Width*45/100,body.Width-minimum));
            }

            // 배치하기 직전에 너비를 정해 같은 배치를 되풀이하지 않는다.
            body.Layout+=(_,_)=>ResizeScene();
            ScaleChanged+=ResizeScene;
            Controls.AddRange([body,left,status,bar]);
            BuildOfficial(bar,left);
            Watch(fields);
            branch.CheckedChanged+=(_,_)=>Toggle();

            books.SelectedIndexChanged+=(_,_)=>{
                if(busy || books.SelectedIndex<0 || books.SelectedIndex+1==slot)return;

                int target=books.SelectedIndex+1;
                if(!CanLeave()){
                    busy=true;
                    books.SelectedIndex=slot-1;
                    busy=false;

                    return;
                }

                busy=true;
                books.SelectedIndex=target-1;
                busy=false;
                LoadBook(target);
            };

            stage.SelectedIndexChanged+=(_,_)=>{
                if(busy || stage.SelectedIndex<0)return;
                CaptureFields();
                ShowStage(stage.SelectedIndex);
            };

            FormClosing+=(_,e)=>e.Cancel=
                nativeMode ? !CanLeaveOfficial() || !CanLeave() : !CanLeave() || !CanLeaveOfficial();
            if(mode==AuthoringMode.Events){
                // 자료를 먼저 채워 입력 칸을 껐다 켜지 않는다. 안내 창은 창이 뜬 뒤에 띄운다.
                var failure=LoadOfficial();
                switchMode(true);

                // 열자마자 친 글자가 이름을 통째로 지우지 않게 커서만 둔다.
                Shown+=(_,_)=>eventName.Select(0,0);
                Load+=(_,_)=>{
                    if(failure!=null)Report(failure);
                    WarnSceneMismatch();
                };
            }else EnsureBooks();
        }

        void EnsureBooks(){
            if(books.Items.Count!=0)return;

            Require(!string.IsNullOrEmpty(root),"먼저 메인 화면에서 풍운 폴더를 선택하세요.");
            books.BeginUpdate();

            try{
                for(int i=1;i<=UserBook.Slots;i++)books.Items.Add(Caption(i));
                books.SelectedIndex=0;
            }finally{books.EndUpdate();}
        }

        static string StorySlot(int n)=>$"연의전 {n:D2}";

        string Caption(int n){
            var path=UserBook.FileAt(root,n);
            if(!File.Exists(path))return $"{StorySlot(n)}    ＋ 새 연의전";

            try{
                var saved=UserBook.Read(path,out _);
                return $"{StorySlot(n)}    {(saved.Enabled?"":"[끔] ")}{saved.Title}";
            }catch{return $"{StorySlot(n)}    읽기 오류";}
        }

        void Watch(Control parent){
            foreach(Control child in parent.Controls){
                if(child==stage || eventRows.Contains(child))continue;
                if(child is TextBox t)t.TextChanged+=Mark;
                else if(child is ComboBox c)c.SelectedIndexChanged+=Mark;
                else if(child is NumericUpDown num)num.ValueChanged+=Mark;
                else if(child is CheckBox check)check.CheckedChanged+=Mark;
                else Watch(child);
            }
        }

        void Mark(object? sender,EventArgs args){
            if(busy || updating)return;

            if(nativeMode){
                SaveDirection();
                return;
            }

            if(invalid)return;

            UpdateScene();
            dirty=true;
            status.Text=$"{StorySlot(slot)}   저장하지 않은 변경 사항이 있습니다.";
        }

        void Toggle(){
            question.Enabled=editB.Enabled=choiceA.Enabled=choiceB.Enabled=fameB.Enabled=resultB.Enabled=branch.Checked;
        }

        void LoadBook(int n){
            slot=n;
            choices.Remove("선행 연의전");
            original=null;
            dirty=invalid=false;
            busy=true;

            try{
                book=File.Exists(FileName)?UserBook.Read(FileName,out original):new UserBook();
                previewPanel.Visible=fields.Visible=saveStory.Enabled=true;
                title.Text=book.Title;
                kind.SelectedItem=book.Kind;
                enabled.Checked=book.Enabled;
                ShowStage(0);
                status.Text=StorySlot(slot)+"   ·   "
                    +(original==null?"새 각본 예시입니다. 연의전 저장을 눌러야 반영됩니다.":FileName);
            }catch(Exception ex){
                invalid=true;
                previewPanel.Visible=false;
                fields.Visible=saveStory.Enabled=false;
                status.Text=StorySlot(slot)+"   ·   파일 보호 중 · "+ex.Message;
            }finally{
                deleteStory.Enabled=!invalid && original!=null;
                busy=false;
                RefreshEditorTitle();
            }
        }

        void ShowStage(int index){
            busy=true;
            step=index;

            try{
                stage.Items.Clear();
                for(int i=1;i<=book.Stages.Count;i++)stage.Items.Add($"{i}단계");
                stage.SelectedIndex=index;
                add.Enabled=book.Stages.Count<UserBook.MaxStages;
                remove.Enabled=book.Stages.Count>1 && step==book.Stages.Count-1;

                var c=book.Stages[step];
                previewSeason.SelectedIndex=c.Year>0?Math.Clamp((c.Month-1)/3,0,3):0;
                previewTime.SelectedIndex=c.Time=="야간"?1:0;
                endYear.Value=c.EndYear;
                endMonth.Value=c.EndMonth;
                cast.SelectedItem=c.Cast;
                rules=[..c.Rules];
                UpdateRules();
                name.Text=c.Title;
                summary.Text=c.Summary;
                year.Value=c.Year;
                month.Value=c.Month;
                time.SelectedItem=c.Time;
                hero.Value=c.Hero;
                city.Value=c.City;
                actor.Value=c.Actor;
                place.SelectedItem=c.Place;
                music.SelectedItem=c.Music;
                dialogue.Text=c.Dialogue.ReplaceLineEndings();
                branch.Checked=c.Branch;
                Toggle();
                question.Text=c.Question;
                choiceA.Text=c.ChoiceA;
                choiceB.Text=c.ChoiceB;
                resultA.Text=c.ResultA;
                resultB.Text=c.ResultB;
                effectsA=[..c.EffectsA];
                effectsB=[..c.EffectsB];
                fameA.Value=c.FameA;
                fameB.Value=c.FameB;
            }finally{busy=false;}

            dialogue.Select(0,0);
            UpdateScene();
        }

        void CaptureFields(){
            book.Title=title.Text.Trim();
            book.Kind=kind.Text;
            book.Enabled=enabled.Checked;
            var c=book.Stages[step];
            c.EndYear=(int)endYear.Value;
            c.EndMonth=(int)endMonth.Value;
            c.Cast=(cast.SelectedItem as string??"자동");
            c.Rules=[..rules];
            c.Title=name.Text.Trim();
            c.Summary=summary.Text.Trim();
            c.Year=(int)year.Value;
            c.Month=(int)month.Value;
            c.Time=time.Text;
            c.Hero=(int)hero.Value;
            c.City=(int)city.Value;
            c.Actor=(int)actor.Value;
            c.Place=place.Text;
            c.Music=music.Text;
            c.Dialogue=dialogue.Text.ReplaceLineEndings("\n");
            c.Branch=branch.Checked;
            c.Question=question.Text.Trim();
            c.ChoiceA=choiceA.Text.Trim();
            c.ChoiceB=choiceB.Text.Trim();
            c.ResultA=resultA.Text.Trim();
            c.ResultB=resultB.Text.Trim();
            c.EffectsA=[..effectsA];
            c.EffectsB=[..effectsB];
            c.FameA=(int)fameA.Value;
            c.FameB=(int)fameB.Value;
        }

        void ChangeCount(bool more){
            CaptureFields();
            if(more)book.Stages.Add(new UserChapter{Cast="자동",Title=$"제{book.Stages.Count+1}장"});
            else{
                if(MessageBox.Show(this,"마지막 단계의 내용을 지울까요? 저장된 플레이의 완료 기록은 유지됩니다.",
                    "단계 삭제",MessageBoxButtons.YesNo)!=DialogResult.Yes)return;
                book.Stages.RemoveAt(book.Stages.Count-1);
            }

            ShowStage(book.Stages.Count-1);
            Mark(null,EventArgs.Empty);
        }

        bool CanLeave(){
            if(!dirty)return true;
            var result=MessageBox.Show(this,$"{StorySlot(slot)} 「{title.Text}」의 변경 내용을 저장할까요?",
                "연의전 편집",MessageBoxButtons.YesNoCancel,MessageBoxIcon.Question);
            return result==DialogResult.No || result==DialogResult.Yes && SaveBook();
        }

        string? DeleteBook(Func<string,bool> confirm){
            if(invalid || original==null)return null;

            var saved=StoryStore.CheckDeletion(root,slot,original);
            string prompt=$"{StorySlot(slot)} 「{saved.Title}」의 {saved.Stages.Count}개 단계를 모두 삭제할까요?\n\n"+
                "마지막 저장본은 백업 복원에서 되살릴 수 있습니다. 세이브의 완료 기록은 유지됩니다."+
                (dirty?"\n저장하지 않은 편집 내용은 사라집니다.":"");
            if(!confirm(prompt))return null;

            string backup=StoryStore.Delete(root,slot,original);
            LoadBook(slot);
            busy=true;
            try{books.Items[slot-1]=Caption(slot);}finally{busy=false;}
            status.Text=$"{StorySlot(slot)} 삭제 완료 · 게임 재시작 후 적용 · 백업 복원 → {Path.GetFileName(backup)}";

            return backup;
        }

        bool SaveBook(){
            if(invalid)return false;
            try{
                if(!nativeMode){
                    ValidateChildren();
                    CaptureFields();
                }

                byte[] bytes=book.Encode();
                string path=FileName;
                StoryStore.Save(root,slot,book,bytes,original);
                original=bytes;
                dirty=false;
                deleteStory.Enabled=true;
                busy=true;
                books.Items[slot-1]=Caption(slot);
                busy=false;
                status.Text=$"{StorySlot(slot)}   저장했습니다. 게임을 다시 시작해 적용하세요.   ·   {path}";

                return true;
            }catch(Exception e){
                busy=false;
                MessageBox.Show(this,e.Message,"저장하지 못했습니다",MessageBoxButtons.OK,MessageBoxIcon.Warning);
                return false;
            }
        }

        protected override bool ProcessCmdKey(ref Message msg, Keys keyData){
            if(keyData==(Keys.Control|Keys.S)){
                if(nativeMode)SaveOfficial();
                else SaveBook();
                return true;
            }

            if(keyData==Keys.Escape){
                Close();
                return true;
            }

            return base.ProcessCmdKey(ref msg,keyData);
        }

        readonly Workspace data;
        readonly Panel previewPanel=
            new(){Dock=DockStyle.Right,BackColor=Soft,Padding=new Padding(12,8,12,8),AutoScroll=true};
        readonly SceneView scene=new(){Dock=DockStyle.Top};
        readonly Label heroInfo=Hint(""),actorInfo=Hint(""),cityInfo=Hint(""),position=Hint("");
        static readonly string[] Seasons=["봄","여름","가을","겨울"];
        readonly ComboBox previewSeason=Picker(Seasons),previewTime=Picker(["주간","야간"]);
        readonly Label assetInfo=LabelOf("",9);
        SceneView? enlarged;

        SceneAssets.Picture PictureFor(S8.Scripting.ChronicleBackground bg)=>assets?.Background(bg,
            previewSeason.SelectedIndex,previewTime.SelectedIndex==1,(int)city.Value)??new(bg.Texture,"기본 배경");

        void PreviewChanged(object? sender,EventArgs e){
            if(busy || updating || NoScene || IsDisposed)return;
            delay.Stop();
            _=Fetch();
        }

        readonly System.Windows.Forms.Timer delay=new(){Interval=150};
        readonly Dictionary<string,Bitmap?> cache=[];
        SceneAssets? assets;
        bool working,pending;
        bool? queuedPreview;
        int cursor;
        string[] script=[];

        Control BuildPreview(){
            var heading=LabelOf("장면 미리보기",13,true);
            heading.Dock=DockStyle.Top;
            heading.Height=45;

            void Advance(int delta){
                if(delta>0 && cursor+delta>=script.Length)Preview(true);
                else Navigate(delta);
            }

            var controls=Line(ActionButton("이전",66,()=>Advance(-1)),ActionButton("다음",66,()=>Advance(1)),position,
                ActionButton("결과 보기",105,()=>Preview(true),true));
            controls.Dock=DockStyle.Top;
            controls.Padding=new Padding(0,10,0,0);
            assetInfo.Dock=DockStyle.Top;
            assetInfo.Height=76;
            outcome.Name="summary";
            previewSeason.Width=90;
            previewTime.Width=92;

            var lighting=Line(Hint("계절"),previewSeason,Hint("시간대"),previewTime);
            lighting.Dock=DockStyle.Top;
            lighting.Padding=new Padding(0,0,0,6);
            previewSeason.SelectedIndexChanged+=PreviewChanged;
            previewTime.SelectedIndexChanged+=PreviewChanged;
            previewPanel.Controls.AddRange([outcome,assetInfo,controls,scene,lighting,heading]);
            previewPanel.Resize+=(_,_)=>scene.Height=
                Math.Max(140,(previewPanel.ClientSize.Width-previewPanel.Padding.Horizontal)*9/16);
            BindScene(scene,Advance);
            dialogue.MouseUp+=(_,_)=>ReadCursor();
            dialogue.KeyUp+=(_,_)=>ReadCursor();

            delay.Tick+=(_,_)=>{
                delay.Stop();
                _ = Fetch();
            };

            return previewPanel;
        }

        void Pick(NumericUpDown box){
            using WindWindow form=
                new(){Text="장수 검색",Icon=Brand,Font=Font,StartPosition=FormStartPosition.CenterParent,
                Size=new Size(425,600),MinimizeBox=false,MaximizeBox=false,Padding=new Padding(12)};

            var query=new TextBox{PlaceholderText="이름 또는 장수 번호",Dock=DockStyle.Top};
            var list=new ListBox{Dock=DockStyle.Fill,IntegralHeight=false};
            var items=data.CastList();
            var ok=ActionButton("선택",100,()=>{
                if(list.SelectedItem is string label){
                    box.Value=int.Parse(label[..4]);
                    form.Close();
                }
            },true);
            ok.Dock=DockStyle.Bottom;
            form.AcceptButton=ok;

            void Filter(){
                list.BeginUpdate();
                list.Items.Clear();
                list.Items.AddRange(items.Where(i=>i.Contains(query.Text.Trim())).ToArray());
                if(list.Items.Count>0)list.SelectedIndex=0;
                list.EndUpdate();
            }

            query.TextChanged+=(_,_)=>Filter();
            list.DoubleClick+=(_,_)=>ok.PerformClick();
            Filter();
            form.Controls.AddRange([list,query,ok]);
            form.ActiveControl=query;
            form.ShowDialog(this);
        }

        int LeftId=>hero.Value==0?952:(int)hero.Value;
        int RightId=>nativeMode && eventActor>0?eventActor:actor.Value==0?440:(int)actor.Value;
        string HeroName=>hero.Value==0?"주인공":data.OfficerLabel(LeftId);
        string OtherName=>nativeMode && eventActor>0?eventActorName:actor.Value==0?"문관":data.OfficerLabel(RightId);

        bool NoScene=>nativeMode?CurrentEvent==null:invalid;

        void UpdateScene(){
            if(busy || updating || NoScene)return;

            if(nativeMode){
                RefreshEventPreview();
                return;
            }

            heroInfo.Text=HeroName;
            actorInfo.Text=OtherName;
            cityInfo.Text=data.CityLabel((int)city.Value);
            RefreshOutcome();
            script=dialogue.Lines;
            ReadCursor();
            delay.Stop();
            delay.Start();
        }

        void ReadCursor(){
            cursor=dialogue.GetLineFromCharIndex(dialogue.SelectionStart);
            string line=script.ElementAtOrDefault(cursor)??"";
            var parts=line.Split('>',2,StringSplitOptions.TrimEntries);
            string speaker=UserChapter.Speaker(parts[0]);
            string layout=cast.SelectedItem as string??"자동";
            var visible=UserChapter.Visible(layout,script.Select(s=>UserChapter.Speaker(s.Split('>',2)[0])));
            scene.Narrating=speaker=="내레이션";
            scene.ShowHero=visible.Hero;
            scene.ShowOther=visible.Other;
            scene.EventName=name.Text;
            scene.LeftSpeaking=UserChapter.IsHero(speaker);
            scene.Centered=UserChapter.Centered(layout,speaker);
            scene.Reverse=UserChapter.Reversed(layout);

            if(scene.Centered && !scene.Narrating){
                scene.ShowHero=scene.LeftSpeaking;
                scene.ShowOther=!scene.LeftSpeaking;
            }

            scene.Speaker=scene.LeftSpeaking?HeroName:OtherName;
            scene.Caption=StoryColors.Paint(parts.Length==2?parts[1]:line,150,HeroName,OtherName);
            if(chromeLoaded)DescribeAssets();
            position.Text=$"{cursor+1} / {Math.Max(1,script.Length)} 줄";
            scene.Invalidate();
        }

        void Navigate(int delta){
            if(nativeMode){
                NavigateEvent(delta);
                return;
            }

            if(script.Length==0)return;

            int n=Math.Clamp(cursor+delta,0,script.Length-1);
            int start=dialogue.GetFirstCharIndexFromLine(n);
            if(start<0)return;

            dialogue.Select(start,script[n].Length);
            dialogue.ScrollToCaret();
            ReadCursor();
        }

        string[] KeysForScene()=>[PictureFor(UserBook.Places[place.Text]).Key,
            $"face{data.FaceId(LeftId):D4}",$"face{data.FaceId(RightId):D4}"];

        async Task Fetch(){
            if(NoScene || IsDisposed || Disposing)return;

            if(working){
                pending=true;
                return;
            }

            working=true;
            try{
                do{
                    pending=false;
                    string game=data.Root;
                    if(!chromeLoaded){
                        chromeLoaded=true;
                        try{
                            var (source,windows)=await chrome;
                            if(IsDisposed || Disposing){
                                foreach(var bit in windows.Values)bit.Dispose();
                                return;
                            }

                            assets??=source;
                            scene.Windows=windows;
                        }catch(Exception e){System.Diagnostics.Debug.WriteLine(e.Message);}
                    }

                    if(NoScene || IsDisposed || Disposing)return;

                    var keys=KeysForScene();
                    foreach(string key in keys.Distinct()){
                        if(cache.ContainsKey(key))continue;

                        Bitmap? img=null;
                        try{img=await Task.Run(()=> (assets??=new SceneAssets(game)).Load(key));}
                        catch(Exception e)when(e is IOException or InvalidDataException or ArgumentException
                            or IndexOutOfRangeException or UnauthorizedAccessException){
                            System.Diagnostics.Debug.WriteLine(e.Message);
                        }

                        if(IsDisposed || Disposing){
                            img?.Dispose();
                            return;
                        }

                        cache[key]=img;
                    }

                    if(NoScene)break;

                    if(!keys.SequenceEqual(KeysForScene())){
                        pending=true;
                        continue;
                    }

                    Display(keys);
                }while(pending);
            }catch(Exception e){if(!IsDisposed)assetInfo.Text="미리보기 오류 · "+e.Message;}
            finally{
                working=false;
                if(queuedPreview is bool onlyResult && !IsDisposed && !Disposing){
                    queuedPreview=null;
                    if(!NoScene && KeysForScene().All(cache.ContainsKey))BeginInvoke(()=>{
                        if(!NoScene)Preview(onlyResult);
                    });
                    else status.Text="미리보기 자료를 불러올 수 없습니다.";
                }
            }
        }

        void Display(string[] keys){
            scene.Backdrop=cache[keys[0]];
            scene.Hero=cache[keys[1]];
            scene.Guest=cache[keys[2]];
            if(enlarged is {IsDisposed:false} view){
                view.Backdrop=scene.Backdrop;
                view.Hero=scene.Hero;
                view.Guest=scene.Guest;
                view.Invalidate();
            }

            scene.Invalidate();
            foreach(string old in cache.Keys.Except(keys).ToArray()){
                cache[old]?.Dispose();
                cache.Remove(old);
            }

            DescribeAssets();
        }

        void DescribeAssets(){
            var notes=new List<string>{place.Text+"   ·   "+PictureFor(UserBook.Places[place.Text]).Description
                +"   ·   "+music.Text};
            if(!scene.Narrating && scene.ShowHero && hero.Value==0)notes.Add("주인공 예시 · 유비");
            if(!scene.Narrating && scene.ShowOther && actor.Value==0 && (!nativeMode || eventActor==0))
                notes.Add("상대 예시 · 제갈량");
            if(nativeMode){
                if(CurrentLine is {Kind:2 or 3} line && !IsLead(line))notes.Add("관계에 따른 화자는 예시입니다");
                notes.Add(playScene.Checked?"게임 재생 · 풍운 연출":"게임 재생 · 공식 대사");
            }

            if(!scene.Windows.ContainsKey("090_prt_frame_paper_hole"))notes.Add("대화창 자료 없음");
            if(scene.Backdrop==null)notes.Add("배경 자료 없음");
            if(!scene.Narrating && (scene.ShowHero && scene.Hero==null || scene.ShowOther && scene.Guest==null))
                notes.Add("일부 초상화 없음");
            assetInfo.Text=string.Join("    /    ",notes);
        }

        readonly Dictionary<string,Bitmap> thumbnails=[];

        void Gallery(){
            using var gallery=
                new WindWindow{Text=
                    $"배경 둘러보기  ·  {previewSeason.Text} {previewTime.Text}  ·  장면을 클릭하면 적용됩니다",
                    Icon=Brand,Font=Font,
                StartPosition=FormStartPosition.CenterParent,
                Size=Fit(new Size(1200,810),Screen.FromControl(this).WorkingArea.Size),
                BackColor=Soft,KeyPreview=true};

            var tiles=new FlowLayoutPanel{Dock=DockStyle.Fill,AutoScroll=true,Padding=new Padding(14)};
            var query=new TextBox{PlaceholderText="배경 이름으로 찾기",Dock=DockStyle.Top,Font=Face(13)};
            var entries=UserBook.Places.Values.Select(bg=>{
                var tile=new Button{Width=270,Height=177,Text=bg.Name,
                    BackColor=bg.Name==place.Text?Gold:PanelColor,ForeColor=bg.Name==place.Text?DarkText:Ink,
                    FlatStyle=FlatStyle.Flat,
                    Margin=new Padding(6),TextImageRelation=TextImageRelation.ImageAboveText,Cursor=Cursors.Hand};

                tile.FlatAppearance.BorderSize=0;
                tile.Click+=(_,_)=>{
                    place.SelectedItem=bg.Name;
                    gallery.Close();
                };

                return tile;
            }).ToArray();
            tiles.Controls.AddRange(entries);
            gallery.Controls.AddRange([tiles,query]);

            query.TextChanged+=(_,_)=>{
                tiles.SuspendLayout();
                foreach(var tile in entries)tile.Visible=tile.Text.Contains(query.Text.Trim());
                tiles.ResumeLayout();
            };

            gallery.KeyDown+=(_,e)=>{if(e.KeyCode==Keys.Escape)gallery.Close();};
            bool closed=false;
            gallery.FormClosing+=(_,_)=>closed=true;

            gallery.Shown+=async (_,_)=>{
                SceneAssets? source=assets;
                string game=data.Root;

                foreach(var tile in entries){
                    if(closed || gallery.IsDisposed || IsDisposed)return;

                    if(source==null){
                        try{source=await Task.Run(()=>new SceneAssets(game));}
                        catch(Exception e){
                            query.PlaceholderText=e.Message;
                            return;
                        }

                        if(closed || gallery.IsDisposed || IsDisposed)return;
                    }

                    string key=source.Background(UserBook.Places[tile.Text],previewSeason.SelectedIndex,
                        previewTime.SelectedIndex==1,(int)city.Value).Key;
                    if(!thumbnails.TryGetValue(key,out var thumb)){
                        try{
                            thumb=await Task.Run(()=>{
                                using var image=source.Load(key);
                                return image==null?null:new Bitmap(image,256,144);
                            });
                        }catch(Exception){thumb=null;}

                        if(closed || gallery.IsDisposed || IsDisposed){
                            thumb?.Dispose();
                            return;
                        }

                        if(thumb!=null)thumbnails[key]=thumb;
                    }

                    if(thumb!=null)tile.Image=thumb;
                    else tile.Text+=" (자료 없음)";
                }
            };

            gallery.ShowDialog(this);
        }

        void BindScene(SceneView view,Action<int> move){
            view.MouseClick+=(_,e)=>{
                var point=view.LayoutPoint(e.Location);
                if(point.X<0 || point.X>=1920 || point.Y<0 || point.Y>=1080)return;

                if(e.Button==MouseButtons.Right){
                    move(-1);
                    return;
                }

                if(e.Button!=MouseButtons.Left)return;

                if(view.Overlay is not {Choosing:false} && point.Y is >=952 and <1004 && point.X is >=1786 and <1850){
                    MessageBox.Show(view.FindForm(),string.Join(Environment.NewLine,script),"대사 기록");
                    return;
                }

                if(view.Overlay is {} overlay){
                    if(overlay.Choosing){
                        int item=overlay.ChoiceAt(point);
                        if(item>=0)overlay.Select!(item==1);
                    }else if(OutcomeOverlay.Next.Contains(point))move(1);

                    return;
                }

                if(point.Y is >=952 and <1004 && point.X is >=1710 and <1774){
                    move(script.Length);
                    return;
                }

                move(1);
            };
        }

        void Preview()=>Preview(false);

        void Preview(bool resultOnly){
            if(NoScene)return;

            if(!nativeMode){
                try{
                    CaptureFields();
                    _=book.Encode();
                }
                catch(Exception e){
                    MessageBox.Show(this,e.Message,"각본 확인");
                    return;
                }
            }

            using var popup=
                new WindWindow{Text=nativeMode?$"{SelectedEvent}  ·  {eventName.Text}":$"{book.Title}  ·  {name.Text}",
                    Icon=Brand,Font=Font,StartPosition=FormStartPosition.CenterParent,
                Size=Fit(new Size(1936,1180),Screen.FromControl(this).WorkingArea.Size),BackColor=DarkText,
                KeyPreview=true};

            var large=new SceneView{Dock=DockStyle.Fill};
            var chapter=nativeMode?new UserChapter{Branch=false}:book.Stages[step];

            void Ending(bool second){
                if(nativeMode){
                    large.Overlay=
                        new OutcomeOverlay("이벤트 결과",eventName.Text,EventResults(),[],0,HeroName,OtherName);
                    large.Windows=scene.Windows;
                    large.Invalidate();

                    return;
                }

                var rows=second?chapter.EffectsB:chapter.EffectsA;
                int fame=second?chapter.FameB:chapter.FameA;
                large.Overlay=new OutcomeOverlay(book.Title,chapter.Title,second?chapter.ResultB:chapter.ResultA,
                    rows,fame,HeroName,OtherName);
                large.Invalidate();
            }

            void ShowChoices(){
                if(!chapter.Branch){
                    Ending(false);
                    return;
                }

                large.Overlay=new OutcomeOverlay(chapter.Question,chapter.ChoiceA,chapter.ChoiceB,Ending);
                large.Invalidate();
            }

            void MoveLine(int delta){
                if(large.Overlay is {} overlay){
                    if(!overlay.Choosing && overlay.Turn(delta)){
                        large.Invalidate();
                        return;
                    }

                    if(delta>0 && !overlay.Choosing){
                        popup.Close();
                        return;
                    }

                    if(delta>0 && overlay.Choosing){
                        Ending(overlay.Selected==1);
                        return;
                    }

                    if(delta<0 && !overlay.Choosing && chapter.Branch){
                        ShowChoices();
                        return;
                    }

                    large.Overlay=null;
                    delta=0;
                }

                if(delta>0 && cursor+delta>=script.Length){
                    if(cursor<script.Length-1)MoveLine(script.Length-1-cursor);
                    ShowChoices();
                    return;
                }

                Navigate(delta);
                large.Backdrop=scene.Backdrop;
                large.Hero=scene.Hero;
                large.Guest=scene.Guest;
                large.Windows=scene.Windows;
                large.Narrating=scene.Narrating;
                large.ShowHero=scene.ShowHero;
                large.ShowOther=scene.ShowOther;
                large.EventName=scene.EventName;
                large.Centered=scene.Centered;
                large.Reverse=scene.Reverse;
                large.Speaker=scene.Speaker;
                large.LeftSpeaking=scene.LeftSpeaking;
                large.Caption=scene.Caption;
                large.Invalidate();
            }

            var row=Line(ActionButton("이전",90,()=>MoveLine(-1)),ActionButton("다음",90,()=>MoveLine(1),true),
                ActionButton("닫기",90,popup.Close));
            row.Controls.Add(ActionButton(chapter.Branch?"①  "+choiceA.Text:"결과 보기",260,()=>Ending(false)));
            if(chapter.Branch)row.Controls.Add(ActionButton("②  "+choiceB.Text,260,()=>Ending(true)));

            Button Switch(ComboBox picker,int width){
                var button=ActionButton(picker.Text,width,
                    ()=>picker.SelectedIndex=(picker.SelectedIndex+1)%picker.Items.Count);
                button.Click+=(_,_)=>button.Text=picker.Text;
                return button;
            }

            row.Controls.Add(Switch(previewSeason,78));
            row.Controls.Add(Switch(previewTime,78));
            row.Controls.Add(Hint(nativeMode?"공식 결과를 요약한 미리보기입니다."
                :"미리보기는 설정한 증감량을 표시합니다."));
            row.Dock=DockStyle.Bottom;
            popup.Controls.AddRange([large,row]);
            BindScene(large,MoveLine);

            large.MouseMove+=(_,e)=>{
                if(large.Overlay is not {Choosing:true} menu)return;

                int item=menu.ChoiceAt(large.LayoutPoint(e.Location));
                if(item<0 || item==menu.Selected)return;

                menu.Selected=item;
                large.Invalidate();
            };

            popup.KeyDown+=(_,e)=>{
                switch(e.KeyCode){
                    case Keys.Escape:popup.Close();break;
                    case Keys.Left:MoveLine(-1);break;
                    case Keys.Right:case Keys.Enter:case Keys.Space:MoveLine(1);break;
                    case Keys.Up:case Keys.Down:
                        if(large.Overlay is not {Choosing:true} menu)return;

                        menu.Selected=1-menu.Selected;
                        large.Invalidate();
                        break;
                    default:return;
                }

                e.SuppressKeyPress=true;
            };

            if(working || KeysForScene().Any(k=>!cache.ContainsKey(k))){
                queuedPreview=resultOnly;
                status.Text="미리보기 장면을 불러오고 있습니다.";
                delay.Stop();
                _ = Fetch();

                return;
            }

            Display(KeysForScene());
            if(nativeMode && (resultOnly || script.Length==0))Ending(false);
            else {
                MoveLine(resultOnly?script.Length-1-cursor:0);
                if(resultOnly)ShowChoices();
            }

            enlarged=large;
            try{popup.ShowDialog(this);}finally{enlarged=null;}
        }

        protected override void Dispose(bool disposing){
            if(disposing){
                delay.Dispose();
                if(!chromeLoaded)chrome.ContinueWith(done=>{
                    foreach(var bit in done.Result.Windows.Values)bit.Dispose();
                },
                    TaskContinuationOptions.OnlyOnRanToCompletion);
                foreach(var bit in scene.Windows.Values)bit.Dispose();
                foreach(var thumb in thumbnails.Values)thumb.Dispose();
                foreach(var img in cache.Values)img?.Dispose();
                cache.Clear();
            }

            base.Dispose(disposing);
        }
#if EDITOR_TESTS
        void TestBackgrounds(string output){
            var backgrounds=UserBook.Places.Values.ToArray();
            var garden=UserBook.Places["정원 저택"];
            var archive=assets!;
            var pictures=new HashSet<string>();

            foreach(var bg in backgrounds)
                for(int season=0;season<4;season++)
                    foreach(bool night in new[]{false,true}){
                        var pic=archive.Background(bg,season,night,0);
                        if(pic.Key!=bg.Texture)pictures.Add(pic.Key);
                    }

            Require(pictures.Count(k=>k.StartsWith("night"))==37 && pictures.Count(k=>k.StartsWith("season"))==34,
                $"season/night selection {pictures.Count}/71");
            foreach(var key in pictures){
                using var image=archive.Load(key);
                Require(image is {Width:1920,Height:1080},$"{key} image {image?.Size}");
            }

            foreach(int town in new[]{31,49,50,51}){
                Require(archive.Background(garden,2,false,town).Key==garden.Texture,"season-exempt city");
                Require(archive.Background(garden,3,true,town).Key=="night73","wind registers winter on base slot");
            }

            Require(SceneAssets.Resolve(garden,2,true,0,false,true,_=>true).Key=="night68","night without season mod");
            Require(SceneAssets.Resolve(garden,2,true,0,true,false,_=>true).Key=="season68","season without wind");
            Require(SceneAssets.Resolve(garden,2,true,0,true,true,_=>false).Key==garden.Texture,"missing pictures");
            Require(archive.Background(UserBook.Places["숲길"],3,true,0).Key=="season79","season fallback");
            Require(archive.Background(UserBook.Places["서재"],3,true,0).Key=="night6","all-season night");
            delay.Stop();

            bool wasDirty=dirty;
            var saved=place.Text;
            var savedCity=city.Value;
            busy=true;
            place.SelectedItem=garden.Name;
            city.Value=0;
            busy=false;
            CaptureFields();

            var bytes=book.Encode();
            void Set(int season,int light){
                previewSeason.SelectedIndex=season;
                previewTime.SelectedIndex=light;
                delay.Stop();
                _ = Fetch();

                var watch=System.Diagnostics.Stopwatch.StartNew();
                while(working && watch.ElapsedMilliseconds<10000){
                    Application.DoEvents();
                    Thread.Sleep(5);
                }

                Require(!working && scene.Backdrop!=null && scene.Backdrop==cache[KeysForScene()[0]],"preview refresh");
            }

            using var proof=new Bitmap(1440,540);
            using var graphics=Graphics.FromImage(proof);

            for(int i=0;i<6;i++){
                Set(i%3==0?0:i%3+1,i/3);
                using var frame=new Bitmap(960,540);
                using var snapshot=new SceneView{Size=frame.Size,Windows=scene.Windows,Backdrop=scene.Backdrop,
                    Narrating=true,Caption=previewSeason.Text+" · "+previewTime.Text,EventName=place.Text};
                snapshot.DrawToBitmap(frame,snapshot.ClientRectangle);
                graphics.DrawImage(frame,(i%3)*480,(i/3)*270,480,270);
            }

            proof.Save(Path.Combine(Path.GetDirectoryName(output)!,"seasons.png"),
                System.Drawing.Imaging.ImageFormat.Png);
            CaptureFields();
            Require(wasDirty==dirty && bytes.SequenceEqual(book.Encode()),"preview modified chapter");

            using(var timer=new System.Windows.Forms.Timer{Interval=80}){
                int ticks=0;
                bool switched=false;

                timer.Tick+=(_,_)=>{
                    if(OwnedForms.FirstOrDefault() is not {} popup)return;
                    if(++ticks>100){
                        popup.Close();
                        return;
                    }

                    if(ticks==1){
                        var controls=popup.Controls.OfType<FlowLayoutPanel>().Single().Controls.OfType<Button>();
                        controls.Single(b=>b.Text=="겨울").PerformClick();
                        controls.Single(b=>b.Text=="야간").PerformClick();
                    }else if(!working){
                        var view=popup.Controls.OfType<SceneView>().Single();
                        switched=previewSeason.SelectedIndex==0 && previewTime.SelectedIndex==0 &&
                            view.Backdrop!=null && view.Backdrop==scene.Backdrop &&
                            view.Backdrop==cache[garden.Texture];
                        popup.Close();
                    }
                };

                timer.Start();
                Preview();
                timer.Stop();
                Require(switched && dirty==wasDirty,"large preview switches");
            }

            busy=true;
            place.SelectedItem=saved;
            city.Value=savedCity;
            busy=false;
            CaptureFields();
            Set(0,0);
        }

        internal void Test(string output){
            delay.Stop();
            assets=new SceneAssets(data.Root);
            scene.Windows=assets.LoadWindows();
            chromeLoaded=true;
            foreach(var key in new[]{"000_btn_auto_3","000_icon_auto_message_0","090_btn_skip_3",
                "090_prt_frame_paper_hole","090_prt_base_question","000_btn_hanyou_0","000_btn_hanyou_1",
                "000_btn_hanyou_1_frame","090_prt_tassei_bg_5","090_prt_txt_tassei_0","090_prt_txt_tassei_1",
                "000_btn_dlg_base_0","000_btn_dlg_txt_next_0","000_win_dlg_xl_frame","backdrop"})
                Require(scene.Windows.ContainsKey(key),"game UI archive "+key+" "+string.Join(",",scene.Windows.Keys));
            foreach(var key in KeysForScene().Distinct())cache[key]=assets.Load(key);
            Display(KeysForScene());
            Require(scene.Backdrop!=null && scene.Hero!=null && scene.Guest!=null,
                "PK background and actors: "+assetInfo.Text);
            Require(data.OfficerLabel(952)=="유비" && data.FaceId(952)==36,"officer ID/face mapping");
            Navigate(1);
            Require(scene.LeftSpeaking,"dialogue cursor");
            Navigate(-1);
            SetVoice("상대(중앙)");
            Require(scene.Centered && !scene.ShowHero && scene.ShowOther,"centered guest");

            using(var solo=new Bitmap(scene.Width,scene.Height)){
                scene.DrawToBitmap(solo,scene.ClientRectangle);
                solo.Save(Path.Combine(Path.GetDirectoryName(output)!,"center.png"),
                    System.Drawing.Imaging.ImageFormat.Png);
            }

            SetVoice("상대");
            Require(!scene.Centered && scene.ShowHero && scene.ShowOther,"restore cast");

            using(var frame=new Bitmap(scene.Width,scene.Height)){
                scene.DrawToBitmap(frame,scene.ClientRectangle);
                frame.Save(Path.Combine(Path.GetDirectoryName(output)!,"dialogue.png"),
                    System.Drawing.Imaging.ImageFormat.Png);
            }

            scroll.AutoScrollPosition=Point.Empty;
            using(var bmp=new Bitmap(Width,Height)){
                DrawToBitmap(bmp,new Rectangle(0,0,Width,Height));
                bmp.Save(output,System.Drawing.Imaging.ImageFormat.Png);
            }

            using(var timer=new System.Windows.Forms.Timer{Interval=120}){
                int ticks=0;
                timer.Tick+=(_,_)=>{
                    var picker=OwnedForms.FirstOrDefault();
                    if(picker==null)return;

                    var tile=picker.Controls.OfType<FlowLayoutPanel>().Single().Controls.OfType<Button>()
                        .Skip(1).First();
                    if(tile.Image!=null)tile.PerformClick();
                    else if(++ticks>100)picker.Close();
                };

                timer.Start();
                Gallery();
                timer.Stop();
                Require(place.Text=="붉은 대전","gallery selection");
            }

            place.SelectedItem="주점";
            using(var timer=new System.Windows.Forms.Timer{Interval=120}){
                timer.Tick+=(_,_)=>{
                    if(OwnedForms.FirstOrDefault() is not {} popup)return;

                    var view=popup.Controls.OfType<SceneView>().Single();
                    using var frame=new Bitmap(view.Width,view.Height);
                    view.DrawToBitmap(frame,view.ClientRectangle);
                    frame.Save(Path.Combine(Path.GetDirectoryName(output)!,"large.png"),
                        System.Drawing.Imaging.ImageFormat.Png);
                    popup.Close();
                };

                timer.Start();
                Preview();
                timer.Stop();
            }

            hero.Value=147;
            actor.Value=521;
            delay.Stop();
            int CastId(string who)=>data.CastList().Select(s=>int.Parse(s[..4])).First(i=>data.OfficerLabel(i)==who);
            hero.Value=CastId("손상향");
            actor.Value=CastId("마량");
            place.SelectedItem="달빛 방";
            name.Text="태수의 부름";
            dialogue.Text="주인공> 무슨 일로 오셨소?\r\n상대> 그대의 생각도 듣고 싶다 하시오.";
            question.Text="함께 평정실로 가 주겠소?";
            choiceA.Text="함께 간다";
            choiceB.Text="오늘은 사양한다";
            TestResults(output);
            delay.Stop();

            var wait=System.Diagnostics.Stopwatch.StartNew();
            while(working && wait.ElapsedMilliseconds<6000){
                Application.DoEvents();
                Thread.Sleep(10);
            }

            Require(!working,"preview loading timed out");
            foreach(var key in KeysForScene().Distinct())if(!cache.ContainsKey(key))cache[key]=assets.Load(key);
            Display(KeysForScene());
            bool sawEnding=false;

            using(var timer=new System.Windows.Forms.Timer{Interval=100}){
                timer.Tick+=(_,_)=>{
                    if(OwnedForms.FirstOrDefault() is not {} popup)return;

                    timer.Stop();
                    var view=popup.Controls.OfType<SceneView>().Single();
                    var buttons=popup.Controls.OfType<FlowLayoutPanel>().Single().Controls.OfType<Button>().ToArray();
                    void Press(string label)=>buttons.Single(b=>b.Text==label).PerformClick();

                    void Capture(string file){
                        using var frame=new Bitmap(view.Width,view.Height);
                        view.DrawToBitmap(frame,view.ClientRectangle);
                        frame.Save(Path.Combine(Path.GetDirectoryName(output)!,file+".png"),
                            System.Drawing.Imaging.ImageFormat.Png);
                    }

                    for(int i=0;i<script.Length && view.Overlay==null;i++)Press("다음");
                    Require(view.Overlay?.Choosing==true,"choice after dialogue");
                    Require(view.Overlay!.ChoiceAt(new PointF(964,693))==0 &&
                        view.Overlay.ChoiceAt(new PointF(964,753))==1 &&
                        view.Overlay.ChoiceAt(new PointF(964,722))==-1,"choice hit areas");
                    Capture("choice");
                    view.Overlay!.Select!(true);
                    Require(view.Overlay!.Text==resultB.Text,"choice B");
                    Press("이전");
                    Press("다음");
                    Require(view.Overlay!.Text==resultA.Text,"choice A");
                    Capture("ending");
                    sawEnding=true;

                    var authored=view.Overlay;
                    view.Overlay=new OutcomeOverlay("전투단 창설","직속 전투단 창설",
                        "직속 전투단 「무난영」(★1)을 창설했다.",[],0,"","");
                    Capture("comparison");
                    view.Overlay=new OutcomeOverlay("장문 확인","긴 결과","효과를 확인합니다. "+new string('가',86),
                        Enumerable.Repeat(new StoryEffect("주인공","금",200),8).ToList(),100,"","");
                    Capture("multi");
                    Require(view.Overlay.Pages>1 && view.Overlay.Turn(1) && view.Overlay.Turn(-1),"result pagination");
                    view.Overlay=authored;
                    Press("이전");
                    Press("이전");
                    Require(view.Overlay==null,"back to dialogue");
                    popup.Close();
                };

                timer.Start();
                Preview();
                timer.Stop();
            }

            Require(sawEnding,"result preview did not open");
            branch.Checked=false;
            delay.Stop();
            bool sawSingle=false;

            using(var single=new System.Windows.Forms.Timer{Interval=100}){
                single.Tick+=(_,_)=>{
                    if(OwnedForms.FirstOrDefault() is not {} popup)return;

                    single.Stop();
                    var view=popup.Controls.OfType<SceneView>().Single();
                    sawSingle=view.Overlay is {Choosing:false} end && end.Text==resultA.Text;
                    popup.Close();
                };

                single.Start();
                Preview(true);
                single.Stop();
            }

            Require(sawSingle,"single result preview");
            hero.Value=147;
            actor.Value=521;
            branch.Checked=true;

            var originalDialogue=dialogue.Text;
            dialogue.Text="주인공> 유비군의 군량이 감소했다. 명성 +20, 치안 -5";
            dialogue.Select(0,0);
            ReadCursor();
            Require(scene.Caption.Contains("^0D") && scene.Caption.Contains("^0C"),"preview colors");

            using(var sample=new Bitmap(scene.Width,scene.Height)){
                scene.DrawToBitmap(sample,scene.ClientRectangle);
                sample.Save(Path.Combine(Path.GetDirectoryName(output)!,"colors.png"),
                    System.Drawing.Imaging.ImageFormat.Png);
            }

            dialogue.Text=originalDialogue;
            scroll.AutoScrollPosition=Point.Empty;
            var originalSize=Size;
            Size=new Size(1130,720);
            FitLayout();
            PerformLayout();

            using(var compact=new Bitmap(Width,Height)){
                DrawToBitmap(compact,ClientRectangle);
                compact.Save(Path.Combine(Path.GetDirectoryName(output)!,"compact.png"),
                    System.Drawing.Imaging.ImageFormat.Png);
            }

            Size=originalSize;
            FitLayout();
            PerformLayout();

            using(var timer=new System.Windows.Forms.Timer{Interval=120}){
                timer.Tick+=(_,_)=>{
                    if(OwnedForms.FirstOrDefault() is not {} form)return;

                    timer.Stop();
                    var inputs=form.Controls.OfType<FlowLayoutPanel>()
                        .SelectMany(panel=>panel.Controls.Cast<Control>()).ToArray();
                    ComboBox Box(string key)=>inputs.OfType<ComboBox>().Single(b=>b.Name==key);

                    void SelectField(string field){
                        Box("group").SelectedItem=StoryRule.Groups.First(x=>x.Value.Contains(field)).Key;
                        Box("field").SelectedItem=field;
                    }

                    var number=inputs.OfType<NumericUpDown>().Single();
                    void Press(string text)=>inputs.OfType<Button>().Single(b=>b.Text==text).PerformClick();
                    SelectField("무력");
                    number.Value=71;
                    Press("추가");
                    number.Value=70;
                    Press("변경");
                    SelectField("상대 친밀도");
                    number.Value=45;
                    Press("추가");
                    SelectField("상대 소속");
                    Box("test").SelectedItem="같은 세력";
                    Press("추가");
                    SelectField("도시 치안");
                    Box("town").SelectedIndex=67;
                    number.Value=80;
                    Press("추가");
                    SelectField("계절");
                    Box("test").SelectedItem="가을";
                    Press("추가");
                    SelectField("특기 등급");
                    Box("target").SelectedIndex=4;
                    number.Value=2;
                    Press("추가");
                    SelectField("위명");
                    Press("추가");
                    SelectField("보주");
                    Press("추가");
                    SelectField("기법");
                    Press("추가");
                    SelectField("재고");
                    number.Value=1;
                    Press("추가");
                    SelectField("도시 시설 단계");
                    Box("town").SelectedIndex=66;
                    number.Value=2;
                    Press("추가");
                    using var frame=new Bitmap(form.ClientSize.Width,form.ClientSize.Height);
                    using(var graphics=Graphics.FromImage(frame))graphics.Clear(form.BackColor);

                    foreach(Control child in form.Controls){
                        Require(form.ClientRectangle.Contains(child.Bounds),"condition panel outside dialog");
                        child.DrawToBitmap(frame,child.Bounds);
                    }

                    foreach(var button in inputs.OfType<Button>())
                        Require(button.Parent!.ClientRectangle.Contains(button.Bounds),"clipped condition button");
                    frame.Save(Path.Combine(Path.GetDirectoryName(output)!,"conditions.png"),
                        System.Drawing.Imaging.ImageFormat.Png);
                    Press("조건 적용");
                };

                timer.Start();
                EditRules();
                timer.Stop();
                Require(rules.Count==11 && rules[10].City==66 && rules[3].City==67 && rules[5].Key=="발명" &&
                    rules.Take(3).SequenceEqual(new StoryRule[]{new("무력","이상",70),new("상대 친밀도","이상",45),
                    new("상대 소속","같은 세력")}),"condition editor");
            }

            endYear.Value=250;
            UpdateRules();
            Require(SaveBook(),"story save");
            var id=book.Id;
            for(int i=1;i<4;i++)ChangeCount(true);
            name.Text="새벽";
            branch.Checked=false;
            fameA.Value=0;
            dialogue.Text="설명> 밤이 깊었다. 멀리 성문이 닫히는 소리가 들렸다.";
            dialogue.Select(0,0);
            SetVoice("내레이션");
            Require(scene.Narrating && !scene.ShowHero && !scene.ShowOther,"narration without cast");

            using(var frame=new Bitmap(scene.Width,scene.Height)){
                scene.DrawToBitmap(frame,scene.ClientRectangle);
                frame.Save(Path.Combine(Path.GetDirectoryName(output)!,"narration.png"),
                    System.Drawing.Imaging.ImageFormat.Png);
            }

            stage.SelectedIndex=0;
            Require(hero.Value==147 && actor.Value==521 && rules.Count==11 && endYear.Value==250,"stage binding");
            Require(SaveBook(),"second save");
            var reloaded=UserBook.Read(FileName,out _);
            Require(reloaded.Stages[0].Question=="함께 평정실로 가 주겠소?" &&
                reloaded.Stages[0].EffectsA.SequenceEqual(effectsA) && effectsA.Count==2 &&
                reloaded.Stages[0].EffectsB.Count==0 &&
                reloaded.Stages[3].EffectsA.Count==0 && reloaded.Stages[0].Rules.SequenceEqual(rules) &&
                reloaded.Id==id && reloaded.Stages.Count==4 && reloaded.Stages[3].Title=="새벽" &&
                !reloaded.Stages[3].Branch && reloaded.Stages[3].FameA==0 && !add.Enabled,"roundtrip");

            foreach(var bad in new Action<UserChapter>[] {c=>c.EffectsA.Add(new("주인공","임의",1)),
                c=>c.EffectsA.Add(c.EffectsA[0]),
                c=>c.EffectsB.Add(new("체류 도시","치안",101)),c=>c.City=68,c=>c.FameA=-1,c=>c.Dialogue="잘못된 형식",
                c=>c.Cast="상대만",c=>c.Rules.Add(new("무력","이하",40)),c=>c.Actor=0,c=>c.Year=251,
                c=>c.Actor=c.Hero,c=>c.Year=1000,c=>c.Place="없는 배경",
                c=>c.Dialogue=string.Concat(Enumerable.Repeat("상대> 줄\n",11))}){
                var copy=UserBook.Read(FileName,out _);
                bad(copy.Stages[0]);
                bool refused=false;
                try{copy.Encode();}catch(InvalidDataException){refused=true;}
                Require(refused,"invalid authoring data accepted");
            }

            // Every selectable field has a serializable form. Ensure different target keys can coexist.
            foreach(var field in StoryRule.Groups.Values.SelectMany(g=>g)){
                var key=StoryRule.UsesKey(field)?field=="선행 연의전"? $"user.{Guid.NewGuid():N}.0":
                    Choices(field).First().Key:"";
                if(StoryRule.Numbers.TryGetValue(field,out var range)){
                    StoryRule.Validate([new(field,"이상",range.Min,0,key),new(field,"이하",range.Max,0,key)],521);
                }else foreach(string test in StoryRule.States[field])
                    StoryRule.Validate([new(field,test,0,StoryRule.IsCity(field)?67:0,key)],521);
            }

            var many=Enumerable.Range(1,24).Select(i=>new StoryRule("도시 치안","이상",50,i)).ToList();
            StoryRule.Validate(many,521);

            foreach(var bad in new List<StoryRule>[] {
                [..many,new("월","같음",1)], [new("월","같음",4),new("계절","겨울")],
                [new("특기 등급","이상",1,0,"없는 특기")], [new("도시 금","이하",0,68)],
                [new("도시 시설 단계","같음",1,66,"연병장"),new("도시 시설 단계","이상",2,66,"연병장")],
                [new("상대 혼인","미혼"),new("상대 배우자 수","이상",1)]}){
                bool refused=false;
                try{StoryRule.Validate(bad,521);}catch(InvalidDataException){refused=true;}
                Require(refused,"invalid condition accepted");
            }

            TestBackgrounds(output);
            int loaded=0;

            foreach(var background in UserBook.Places.Values){
                using var frame=assets.Load(background.Texture);
                if(frame!=null)loaded++;
            }

            Require(loaded==65,$"backgrounds {loaded}/65");
            using(var portrait=assets.Load("face0002"))Require(portrait!=null,"Guan Yu portrait");
            using(var portrait=assets.Load("face0060"))Require(portrait!=null,"Cao Cao portrait");
            books.SelectedIndex=39;
            Require(slot==40 && original==null,"empty slot");
            Require(!deleteStory.Enabled,"cannot delete empty slot");
            books.SelectedIndex=0;
            Require(slot==1 && book.Id==id && deleteStory.Enabled,"reopen");

            var savedBytes=File.ReadAllBytes(FileName);
            title.Text="저장 안 한 제목";
            Require(DeleteBook(prompt=>{
                Require(prompt.Contains(reloaded.Title) && prompt.Contains("4개 단계") &&
                    prompt.Contains("저장하지 않은"),"delete warning");
                return false;
            })==null && dirty && File.Exists(FileName),"cancel deletion");
            var receipt=DeleteBook(_=>true)!;
            Require(!File.Exists(FileName) && slot==1 && original==null && !dirty && !deleteStory.Enabled &&
                book.Id!=id && books.Items[0]!.ToString()!.Contains("새 연의전"),"delete saved story only");
            Require(Transactions.Restore(receipt)=="" && File.ReadAllBytes(FileName).SequenceEqual(savedBytes),
                "restore deleted story");

            try{
                Transactions.Restore(receipt);
                throw new Exception("overwrote occupied slot");
            }catch(InvalidDataException){}

            LoadBook(1);
            Require(book.Id==id && deleteStory.Enabled,"restored story identity");
            TestOfficialPane(output);
            delay.Stop();
        }
#endif
    }

    sealed class SceneView : Control
    {
        public OutcomeOverlay? Overlay;
        public Bitmap? Backdrop,Hero,Guest;
        public Dictionary<string,Bitmap> Windows=[];
        public bool LeftSpeaking,Narrating,ShowHero,ShowOther,Centered,Reverse;
        public string EventName="";
        public string Caption="",Speaker="";

        public SceneView(){
            DoubleBuffered=true;
            ResizeRedraw=true;
            BackColor=DarkText;
            Cursor=Cursors.Hand;
        }

        // Keep hit testing and drawing in the same 1920×1080 coordinate space.
        Rectangle Stage(){
            int w=Math.Min(Width,Height*16/9),h=w*9/16;
            return new Rectangle((Width-w)/2,(Height-h)/2,w,h);
        }

        public PointF LayoutPoint(Point point){
            var stage=Stage();
            return new PointF((point.X-stage.X)*1920f/stage.Width,(point.Y-stage.Y)*1080f/stage.Height);
        }

        protected override void OnPaint(PaintEventArgs e){
            base.OnPaint(e);
            if(Width<50 || Height<40)return;

            var g=e.Graphics;
            var stage=Stage();
            g.SetClip(stage);
            g.TranslateTransform(stage.X,stage.Y);
            g.ScaleTransform(stage.Width/1920f,stage.Height/1080f);
            g.InterpolationMode=System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic;
            g.PixelOffsetMode=System.Drawing.Drawing2D.PixelOffsetMode.HighQuality;
            g.TextRenderingHint=System.Drawing.Text.TextRenderingHint.AntiAliasGridFit;

            if(Overlay is {Choosing:false}){
                Overlay.Draw(g,Windows);
                return;
            }

            if(Backdrop!=null){
                float scale=Math.Max(1920f/Backdrop.Width,1080f/Backdrop.Height)*1.25f;
                float w=Backdrop.Width*scale,h=Backdrop.Height*scale;
                g.DrawImage(Backdrop,new RectangleF((1920-w)/2,(1080-h)*.34f,w,h));
            }

            void Person(Bitmap? image,bool left,bool active){
                if(image==null)return;

                // Centre the cropped portrait in its stage slot, retaining the native aspect ratio.
                int ph=810,pw=image.Width*ph/image.Height;
                left=left!=Reverse;
                int x=(Centered?960:left?650:1260)-pw/2;
                using var flags=new System.Drawing.Imaging.ImageAttributes();
                if(!active)flags.SetColorMatrix(new System.Drawing.Imaging.ColorMatrix{Matrix00=.56f,Matrix11=.56f,
                    Matrix22=.56f});
                g.DrawImage(image,new Rectangle(x,222,pw,ph),0,0,image.Width,image.Height,GraphicsUnit.Pixel,flags);
            }

            if(!Narrating){
                if(ShowHero && !LeftSpeaking)Person(Hero,true,false);
                if(ShowOther && LeftSpeaking)Person(Guest,false,false);
                if(LeftSpeaking && ShowHero)Person(Hero,true,true);
                if(!LeftSpeaking && ShowOther)Person(Guest,false,true);
            }

            // The Engiden frame covers the portraits. The paper below its cutout is the dialogue surface.
            bool paper=Windows.TryGetValue("090_prt_frame_paper_hole",out var frame);
            if(paper)g.DrawImage(frame!,0,0,1920,1080);
            else g.FillRectangle(Brushes.Black,0,840,1920,240);

            void Part(string key,int x,int y){
                if(Windows.TryGetValue(key,out var img))g.DrawImage(img,x,y,img.Width,img.Height);
            }

            Part("090_base_event_name",0,48);
            Part("090_prt_talk_okuri",1490,958);
            if(Overlay is {Choosing:true} && Windows.TryGetValue("000_icon_auto_message_0",out var auto)){
                Part("000_btn_auto_3",1634,952);
                using var dim=new System.Drawing.Imaging.ImageAttributes();
                dim.SetColorMatrix(new System.Drawing.Imaging.ColorMatrix{Matrix33=.6f});
                g.DrawImage(auto,new Rectangle(1647,964,38,26),0,0,auto.Width,auto.Height,GraphicsUnit.Pixel,dim);
            }else Part("090_btn_fast_0",1634,952);

            Part(Overlay is {Choosing:true}?"090_btn_skip_3":"090_btn_skip_0",1710,952);
            Part("090_btn_log_0",1786,952);
            using var ink=new SolidBrush(paper?Color.FromArgb(49,33,26):Color.White);

            void Write(string value,RectangleF rect,bool centered,Brush brush){
                var spans=new List<(int Start,int Length,char Code)>();
                value=StoryColors.Plain(value,spans);
                using var format=new StringFormat{Alignment=centered?StringAlignment.Center:StringAlignment.Near,
                    LineAlignment=StringAlignment.Center,Trimming=StringTrimming.EllipsisCharacter};

                for(int size=31;size>=21;size-=2){
                    using var font=new Font("바탕",size,FontStyle.Bold,GraphicsUnit.Pixel);
                    if(size>21 && g.MeasureString(value,font,(int)rect.Width,format).Height>rect.Height)continue;

                    g.DrawString(value,font,brush,rect,format);
                    foreach(var span in spans){
                        format.SetMeasurableCharacterRanges([new CharacterRange(span.Start,span.Length)]);
                        using var region=g.MeasureCharacterRanges(value,font,rect,format)[0];
                        var state=g.Save();
                        g.SetClip(region,System.Drawing.Drawing2D.CombineMode.Intersect);
                        using var tint=new SolidBrush((span.Code,paper) switch{
                            ('B',true)=>Color.FromArgb(21,125,34),('D',true)=>Color.Firebrick,
                            (_,true)=>Color.FromArgb(162,88,9),
                            ('B',false)=>Color.LightSkyBlue,('D',false)=>Color.LightCoral,_=>Color.Gold});
                        g.DrawString(value,font,tint,rect,format);
                        g.Restore(state);
                    }

                    break;
                }
            }

            Write(EventName,new RectangleF(18,48,690,84),false,Brushes.White);
            if(!Narrating)Write(Speaker,new RectangleF(264,901,226,56),true,ink);
            Write(Caption,Narrating?new RectangleF(300,854,1170,152):new RectangleF(492,854,978,152),Narrating,ink);
            Overlay?.Draw(g,Windows);
        }
    }
}
