using Wind.Stories;

namespace Wind;

sealed partial class Editor
{
    sealed partial class StoryForm
    {
        static string EventFolder=>Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
            "KoeiTecmo","SAN8R","ADD_EVENT");
        readonly List<Control> storyRows=[],eventRows=[];
        readonly ListBox events=SlotList();
        readonly CheckBox playScene=new(){Text="풍운 연출 사용",AutoSize=true};
        readonly Label location=LabelOf("",10),detail=Hint(""),counter=LabelOf("",10),conditionInfo=Hint(""),
            effectInfo=Hint("");
        readonly TextBox eventName=Box(30),memo=Box(100),message=Box(150);
        readonly NumericUpDown priority=Number(100),interval=Number(100,-1);
        readonly ComboBox speech=Picker([]),lineType=Picker(OfficialSchema.Kinds[2].Skip(1).Select(x=>x.Name)),
            speakerMenu=Picker([]);
        readonly Dictionary<EventField,string[]> identifiers=[];
        OfficialEvents? collection;
        bool nativeMode,updating,changed;
        int eventActor,storyCursor,storySeason,storyTime;
        string eventActorName="";
        EventDirection? storyDirection;

        OfficialEvent? CurrentEvent=>collection!=null && (uint)events.SelectedIndex<collection.Entries.Count?
            collection.Entries[events.SelectedIndex]:null;
        int[] speechSlots=[];
        EventLine? CurrentLine=>speech.SelectedIndex<0?null:CurrentEvent?.Rows[2][speechSlots[speech.SelectedIndex]];

        static string EventSlot(int index)=>$"이벤트 {index+1:D3}";
        static string EventCaption(int index,OfficialEvent item)=>$"{EventSlot(index)}    {item.Title}";
        string SelectedEvent=>
            CurrentEvent is {} item ? $"{EventSlot(events.SelectedIndex)}   ·   고유 ID {item.Id:D3}" : "공식 이벤트";

        void RefreshEditorTitle(){
            string caption=nativeMode?$"이벤트 편집  ·  {SelectedEvent}":$"연의전 편집  ·  {StorySlot(slot)}";
            string next=caption+"  |  풍운 에디터";
            if(Text!=next){
                Text=next;
                Invalidate();
            }
        }

        static readonly string[] Sections=["조건","결과","연출"];

        string Describe(EventLine row,int index){
            string prefix=$"{Sections[row.Group]} {index+1}    ";
            if(row.Kind==0)return prefix+"＋";

            string value=string.Join(" · ",
                row.Spec.Fields.Select((f,k)=>NamesFor(f)?[row.Values[k]-f.Min]??f.Display(row.Values[k])));
            return prefix+row.Spec.Name+"    "+value+(row.Group==2?"    "+row.Text.ReplaceLineEndings(" "):"");
        }

        void BuildEventInfo(){
            eventName.PlaceholderText="한국어 제목은 게임에서 15자까지 표시";
            Row("이벤트 이름",eventName);
            Row("편집 메모",memo);
            Row("발생 설정",
                Line(Hint("우선도"),priority,Hint("중지 기간"),interval,Hint("계절  ·  -1 한 번만  /  0 매 계절")));
        }

        void BuildEventConditions(){
            Row("발생 조건",Line(ActionButton("조건 편집",107,()=>EditEventGroup(0)),conditionInfo));
            Row("미리보기",Line(Hint("도시와 두 인물은 미리보기용입니다. 실제 화자는 아래 대사에서 지정하세요.")));
        }

        void BuildEventDialogue(){
            Row("게임 재생",Line(playScene,Hint("끄면 공식 대사로 재생 · 설정은 유지")));
            playScene.CheckedChanged+=(_,_)=>{
                if(updating || CurrentEvent is not {} item)return;
                item.Direction=item.Direction with { Enabled=playScene.Checked };
                Modified();
            };

            speech.Width=235;
            speech.DropDownWidth=470;
            Row("진행 순서",Line(speech,ActionButton("대사 추가",96,AddSpeech),ActionButton("삭제",66,DeleteSpeech),
                ActionButton("위로",65,()=>MoveLine(-1)),ActionButton("아래로",79,()=>MoveLine(1))));
            lineType.Width=193;
            speakerMenu.Width=236;
            speakerMenu.DropDownWidth=355;
            Row("화자",Line(lineType,speakerMenu));
            Row("현재 대사",Line(ActionButton("주인공",90,()=>SetSpeaker(2,1)),
                ActionButton("특정 무장",102,()=>SetSpeaker(4,1)),ActionButton("내레이션",106,()=>SetSpeaker(1,0)),
                ActionButton("화자만 중앙",117,()=>cast.SelectedItem="화자만 중앙")));
            message.Multiline=true;
            message.AcceptsReturn=true;
            message.Height=108;
            message.ScrollBars=ScrollBars.Vertical;
            message.PlaceholderText="공식 이벤트에서 표시할 대사 또는 내레이션";
            Row("대사",message);
            Row("",Line(detail));
        }

        void BuildEventResults(){
            Section("이벤트 결과",3);
            Row("결과 설정",Line(ActionButton("결과 편집",107,()=>EditEventGroup(1)),effectInfo));
        }

        void BuildOfficial(FlowLayoutPanel bar,Control left){
            var tools=new FlowLayoutPanel{Name="toolbar",Dock=DockStyle.Top,AutoSize=true,Padding=bar.Padding,
                Visible=false};
            var list=new Panel{Dock=DockStyle.Left,Name="surface",Padding=new Padding(10,6,10,10),Width=255,
                Visible=false};
            counter.Name="accent";
            counter.Dock=DockStyle.Top;
            counter.Height=44;
            list.Controls.AddRange([events,counter]);
            location.Dock=DockStyle.Bottom;
            location.Name="accent";
            location.Height=42;
            location.Padding=status.Padding;
            location.Visible=false;
            Controls.AddRange([list,location,tools]);

            void ShowMode(bool native){
                if(nativeMode==native)return;

                delay.Stop();
                queuedPreview=null;
                if(native && slot>0 && !invalid){
                    CaptureFields();
                    storyDirection=ReadDirection();
                    storyCursor=dialogue.SelectionStart;
                    storySeason=previewSeason.SelectedIndex;
                    storyTime=previewTime.SelectedIndex;
                }

                SuspendLayout();
                fields.SuspendLayout();

                try{
                    nativeMode=native;
                    left.Visible=bar.Visible=status.Visible=!native;
                    list.Visible=tools.Visible=location.Visible=native;
                    foreach(var c in storyRows)c.Visible=!native;
                    foreach(var c in eventRows)c.Visible=native;

                    if(native){
                        ShowEvent();
                        events.Focus();
                    }else{
                        EnsureBooks();
                        fields.Enabled=true;
                        fields.Visible=previewPanel.Visible=!invalid;
                        if(!invalid && storyDirection!=null){
                            Bind(()=>{
                                ApplyDirection(storyDirection);
                                previewSeason.SelectedIndex=storySeason;
                                previewTime.SelectedIndex=storyTime;
                                dialogue.SelectionStart=storyCursor;
                            });
                        }

                        UpdateScene();
                        books.Focus();
                    }

                    RefreshEditorTitle();
                }finally{
                    fields.ResumeLayout(true);
                    ResumeLayout(true);
                }

                scroll.AutoScrollPosition=Point.Empty;
            }

            switchMode=ShowMode;
            bar.Controls.AddRange([ActionButton("이벤트 편집",116,()=>OpenOfficial(false)),
                ActionButton("이벤트로 복사",145,()=>OpenOfficial(true)),ActionButton("닫기",80,Close)]);
            var wind=ActionButton("연의전 편집",116,()=>ShowMode(false));
            var copy=ActionButton("연의전으로 복사",152,CopyToWind);
            wind.Enabled=copy.Enabled=!string.IsNullOrEmpty(root);
            tools.Controls.AddRange([
                ActionButton("이벤트 저장   Ctrl+S",162,()=>SaveOfficial(),true),ActionButton("미리 보기",110,Preview),
                ActionButton("이벤트 추가",115,AddEvent),ActionButton("이벤트 삭제",115,RemoveEvent),
                ActionButton("폴더 열기",105,()=>ChooseFolder(false)),
                ActionButton("다른 폴더에 저장",155,()=>ChooseFolder(true)),
                wind,copy,ActionButton("닫기",78,Close)]);
            events.SelectedIndexChanged+=(_,_)=>{if(!updating)ShowEvent();};
            speech.SelectedIndexChanged+=(_,_)=>{if(!updating)ShowSpeech();};

            eventName.TextChanged+=(_,_)=>{
                if(updating || CurrentEvent is not {} item)return;

                item.Title=eventName.Text;
                Bind(()=>events.Items[events.SelectedIndex]=EventCaption(events.SelectedIndex,item));
                Modified();
            };

            memo.TextChanged+=(_,_)=>{
                if(!updating && CurrentEvent is {} item){
                item.Memo=memo.Text;
                Modified();
            }};

            priority.ValueChanged+=(_,_)=>{
                if(!updating && CurrentEvent is {} item){
                    item.Priority=(short)priority.Value;
                    Modified();
                }
            };

            interval.ValueChanged+=(_,_)=>{
                if(!updating && CurrentEvent is {} item){
                    item.Interval=(short)interval.Value;
                    Modified();
                }
            };

            lineType.SelectedIndexChanged+=(_,_)=>{
                if(!updating && lineType.SelectedIndex>=0)SetSpeaker(lineType.SelectedIndex+1,1);
            };

            speakerMenu.SelectedIndexChanged+=(_,_)=>{
                if(updating || CurrentLine is not {Kind:>1} row || speakerMenu.SelectedIndex<0)return;
                row.Values[0]=speakerMenu.SelectedIndex+1;
                UpdatedSpeech();
            };

            message.TextChanged+=(_,_)=>{
                if(updating || CurrentLine is not {} row)return;
                row.Text=message.Text;
                UpdatedSpeech();
            };
        }

        Action<bool> switchMode=null!;

        void Bind(Action action){
            bool old=updating;
            updating=true;
            try{action();}finally{updating=old;}
        }

        void Modified(){
            changed=true;
            ShowLocation();
            if(nativeMode)UpdateScene();
        }

        void ShowLocation(){
            RefreshEditorTitle();
            location.Text=SelectedEvent+"   ·   "+(changed?"변경 있음   ·   ":"")+collection?.Folder;
            counter.Text=$"공식 이벤트 슬롯    {events.Items.Count} / {OfficialEvents.Slots}";
        }

        void Populate(int selected){
            Bind(()=>{
                events.Items.Clear();
                foreach(var item in collection!.Entries)events.Items.Add(EventCaption(events.Items.Count,item));
                events.SelectedIndex=Math.Min(selected,events.Items.Count-1);
            });
            if(nativeMode)ShowEvent();
        }

        EventDirection ReadDirection()=>new(place.Text,music.Text,cast.SelectedItem as string??"자동",
            (int)hero.Value,(int)actor.Value,(int)city.Value);

        void ApplyDirection(EventDirection value){
            place.SelectedItem=value.Place;
            music.SelectedItem=value.Music;
            cast.SelectedItem=value.Cast;
            hero.Value=value.Hero;
            actor.Value=value.Actor;
            city.Value=value.City;
        }

        void SaveDirection(){
            if(CurrentEvent is not {} item)return;

            var next=ReadDirection() with { Enabled=item.Direction.Enabled };
            if(next==item.Direction)return;

            item.Direction=next;
            Bind(()=>playScene.Checked=next.Enabled??(next!=new EventDirection()));
            Modified();
        }

        void ShowEvent(){
            if(!nativeMode)return;

            var item=CurrentEvent;
            Bind(()=>{
                fields.Visible=true;
                fields.Enabled=previewPanel.Visible=item!=null;
                eventName.Text=item?.Title??"";
                memo.Text=item?.Memo??"";
                priority.Value=item?.Priority??0;
                interval.Value=item?.Interval??-1;
                ApplyDirection(item?.Direction??new());
                playScene.Checked=item!=null && (item.Direction.Enabled??(item.Direction!=new EventDirection()));
                if(previewSeason.SelectedIndex<0)previewSeason.SelectedIndex=0;
                if(previewTime.SelectedIndex<0)previewTime.SelectedIndex=0;
            });
            ReloadSpeech(item?.LastLine??0);
            ShowLocation();
            if(item==null)location.Text+="   ·   이벤트 추가를 눌러 시작하세요.";
        }

        void ReloadSpeech(int selected){
            Bind(()=>{
                speech.Items.Clear();
                speechSlots=[];
                if(CurrentEvent is not {} item)return;

                var rows=item.Rows[2];
                speechSlots=Enumerable.Range(0,rows.Length).Where(i=>rows[i].Kind!=0).ToArray();
                foreach(int j in speechSlots)speech.Items.Add(Describe(rows[j],speech.Items.Count));
                speech.SelectedIndex=Math.Clamp(selected,-1,speech.Items.Count-1);
            });
            ShowSpeech();
        }

        void ShowSpeech(){
            Bind(()=>{
                var row=CurrentLine;
                if(CurrentEvent is {} item)item.LastLine=Math.Max(0,speech.SelectedIndex);
                lineType.SelectedIndex=(row?.Kind??0)-1;
                speakerMenu.BeginUpdate();

                try{
                    speakerMenu.Items.Clear();
                    if(row is {Kind:>1}){
                        var field=row.Spec.Fields[0];
                        speakerMenu.Items.AddRange(field.Labels??NamesFor(field)!);
                        speakerMenu.SelectedIndex=row.Values[0]-1;
                    }
                }finally{speakerMenu.EndUpdate();}

                speakerMenu.Visible=row is {Kind:>1};
                message.Enabled=row!=null;
                message.Text=row?.Text??"";
            });
            UpdateScene();
        }

        void SetSpeaker(int kind,int value){
            if(CurrentEvent is not {} item)return;

            if(CurrentLine==null){
                AddSpeech();
                if(CurrentLine==null)return;
            }

            int n=speech.SelectedIndex;
            if(kind==4 && CurrentLine!.Kind!=4 && actor.Value>0){
                int index=Array.IndexOf(OfficialSchema.Officer.Codes!, (int)actor.Value);
                if(index>=0)value=index+1;
            }else if(kind==4 && CurrentLine!.Kind==kind){
                speakerMenu.Focus();
                speakerMenu.DroppedDown=true;
                return;
            }

            var row=new EventLine(2,kind){Text=CurrentLine!.Text};
            if(kind>1)row.Values[0]=value;
            item.Rows[2][speechSlots[n]]=row;
            ReloadSpeech(n);
            Modified();
        }

        void UpdatedSpeech(){
            int index=speech.SelectedIndex;
            Bind(()=>speech.Items[index]=Describe(CurrentLine!,index));
            Modified();
        }

        void AddSpeech(){
            if(CurrentEvent is not {} item)return;

            int index=speechSlots.Length;
            if(index==item.Rows[2].Length){
                Report(new InvalidDataException("공식 연출은 최대 5개입니다."));
                return;
            }

            // Fill gaps only on explicit insertion. Opening a sparse file preserves its layout.
            var lines=item.Active(2).ToArray();
            for(int i=0;i<item.Rows[2].Length;i++)item.Rows[2][i]=i<index?lines[i]:new(2,i==index?1:0);
            ReloadSpeech(index);
            Modified();
            message.Focus();
        }

        void DeleteSpeech(){
            if(CurrentEvent is not {} item || CurrentLine==null)return;

            int index=speech.SelectedIndex;
            var rows=item.Rows[2];
            int slotIndex=speechSlots[index];
            Array.Copy(rows,slotIndex+1,rows,slotIndex,rows.Length-slotIndex-1);
            rows[^1]=new(2,0);
            ReloadSpeech(index);
            Modified();
        }

        void MoveLine(int delta){
            if(CurrentEvent is not {} item || CurrentLine==null)return;

            int i=speech.SelectedIndex,j=i+delta;
            if(j<0 || j>=speech.Items.Count)return;

            var rows=item.Rows[2];
            int from=speechSlots[i],to=speechSlots[j];
            (rows[from],rows[to])=(rows[to],rows[from]);
            ReloadSpeech(j);
            Modified();
        }

        // Read Korean item and actor labels from the installed 1.0.0.1 data tables.
        // Other layouts fall back to game names/IDs without executing the official editor.
        byte[]? editorData;

        string[]? InstalledLabels(EventField field){
            string file=Path.Combine(data.Root,"S8RPK_EventEditor.exe");
            int table=field==OfficialSchema.Officer?0x261f0:field==OfficialSchema.Item?0x1db90:
                field==OfficialSchema.Extra?0x1fb70:0x20af0;

            try{
                if(editorData==null){
                    if(!File.Exists(file) || new FileInfo(file).Length!=1095504)return null;
                    editorData=File.ReadAllBytes(file);
                }

                const int rawDelta=0xc00;
                var labels=new string[field.Max];

                for(int i=0;i<labels.Length;i++){
                    long offset=BitConverter.ToInt64(editorData,table-rawDelta+i*40+24)-0x140000000L-rawDelta;
                    if(offset<0 || offset+128>editorData.Length)return null;

                    string text=Encoding.Unicode.GetString(editorData,(int)offset,128).Split('\0')[0];
                    if(!text.StartsWith($"[{i+1:D4}] ",StringComparison.Ordinal))return null;

                    labels[i]=$"{field.ToGame(i+1):D4}   {text[7..]}";
                }

                return labels;
            }catch(Exception ex)when(ex is IOException or UnauthorizedAccessException){return null;}
        }

        string[]? NamesFor(EventField f){
            if(f!=OfficialSchema.Officer && f!=OfficialSchema.City && f!=OfficialSchema.Item && f!=OfficialSchema.Extra)
                return null;
            if(identifiers.TryGetValue(f,out var names))return names;
            if(InstalledLabels(f) is {} labels)return identifiers[f]=labels;

            string Name(int id)=>
                f==OfficialSchema.City?data.CityLabel(id):f==OfficialSchema.Item?"명품":data.OfficerLabel(id);
            return identifiers[f]=
                Enumerable.Range(1,f.Max).Select(i=>$"{f.ToGame(i):D4}   {Name(f.ToGame(i))}").ToArray();
        }

        bool Ask(string caption,string text)=>MessageBox.Show(this,text,caption,MessageBoxButtons.YesNo,
            MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)==DialogResult.Yes;
        void Report(Exception e)=>
            MessageBox.Show(this,e.Message,"공식 이벤트",MessageBoxButtons.OK,MessageBoxIcon.Warning);

        bool CanLeaveOfficial(){
            if(!changed)return true;
            var answer=MessageBox.Show(this,$"공식 이벤트 목록 전체의 변경 내용을 저장할까요? ({events.Items.Count}개)",
                "공식 이벤트",MessageBoxButtons.YesNoCancel,MessageBoxIcon.Question);
            return answer==DialogResult.No || answer==DialogResult.Yes && SaveOfficial();
        }

        void WarnSceneMismatch(){
            if(collection?.SceneWarning is {} warning)
                MessageBox.Show(this,warning,"풍운 연출 설정",MessageBoxButtons.OK,MessageBoxIcon.Warning);
        }

        Exception? LoadOfficial(){
            Exception? failure=null;
            try{collection=OfficialEvents.Open(EventFolder);}
            catch(Exception e){
                failure=e;
                collection=new OfficialEvents();
            }

            Populate(0);
            return failure;
        }

        void OpenOfficial(bool copy){
            try{
                if(collection==null){
                    if(LoadOfficial() is {} failure)Report(failure);
                    WarnSceneMismatch();
                }

                if(copy){
                    Require(collection!.Entries.Count<OfficialEvents.Slots,"공식 이벤트 슬롯이 가득 찼습니다.");
                    if(invalid)throw new InvalidDataException("현재 각본을 읽을 수 없습니다.");

                    ValidateChildren();
                    CaptureFields();
                    book.Encode();
                    List<string> warnings=[];
                    var item=EventConversion.ToOfficial(book,step,warnings);
                    if(!Ask("공식 이벤트로 복사",
                        string.Join("\n",warnings)
                        +$"\n\n{StorySlot(slot)}의 {step+1}단계를 {EventSlot(collection.Entries.Count)}에 복사할까요?"))
                        return;

                    collection.Add(item);
                    Modified();
                    Populate(collection.Entries.Count-1);
                }

                switchMode(true);
            }catch(Exception e){Report(e);}
        }

        void AddEvent(){
            try{
                var item=new OfficialEvent{Title="새 이벤트"};
                item.Rows[0][0]=new(0,1);
                item.Rows[2][0]=new(2,1);
                collection!.Add(item);
                Modified();
                Populate(collection.Entries.Count-1);
                eventName.Focus();
                eventName.SelectAll();
            }catch(Exception e){Report(e);}
        }

        void RemoveEvent(){
            if(CurrentEvent is not {} item ||
                !Ask("공식 이벤트 삭제",
                    $"{SelectedEvent} 「{item.Title}」을 삭제할까요?\n뒤의 슬롯은 앞으로 당겨지며 고유 ID는 유지됩니다. 이벤트 저장 시 파일에 반영됩니다."))return;

            int i=events.SelectedIndex;
            collection!.Entries.RemoveAt(i);
            Modified();
            Populate(i);
        }

        void ChooseFolder(bool export){
            using var dlg=
                new FolderBrowserDialog{Description=
                    export?"공식 이벤트와 연출 설정을 저장할 빈 폴더 선택":"공식 편집 이벤트가 있는 폴더 선택",
                UseDescriptionForTitle=true,InitialDirectory=collection!.Folder};

            if(dlg.ShowDialog(this)!=DialogResult.OK)return;
            try{
                if(export){
                    SaveOfficial(dlg.SelectedPath);
                    return;
                }

                if(!CanLeaveOfficial())return;

                collection=OfficialEvents.Open(dlg.SelectedPath);
                changed=false;
                Populate(0);
                WarnSceneMismatch();
            }catch(Exception e){Report(e);}
        }

        bool SaveOfficial(string? folder=null){
            if(collection==null)return false;

            if(folder==null && collection.Folder==""){
                ChooseFolder(true);
                return !changed && collection.Folder!="";
            }

            folder??=collection.Folder;
            try{
                if(collection.Entries.Any(item=>item.Title.Length>15) &&
                !Ask("제목 표시 길이",
                    "한국어 제목이 15자를 넘으면 게임에서 잘릴 수 있습니다. 전체 제목을 그대로 저장할까요?"))
                    return false;

                string extra=collection.WritesScenes(folder)
                    ? "배경·음악·인물 배치는 S8RUSREV.pungun.json에 따로 저장합니다. 풍운 모드와 호환 매니저가 설치된 경우 체크한 이벤트에 적용됩니다.\n":"";
                if(!Ask("공식 이벤트 저장",
                    $"{folder}\n\n공식 이벤트 목록 전체({collection.Entries.Count}개)를 S8RUSREV.usd1과 S8RUSREV.bin에 저장할까요?\n"+
                    extra+"게임과 공식 툴을 종료한 상태에서 저장하세요. 기존 파일은 변경 전에 백업합니다."))
                    return false;

                string backup=collection.Save(folder);
                changed=false;
                ShowLocation();
                MessageBox.Show(this,"이벤트를 저장했습니다. 새 게임의 각종설정에서 편집이벤트를 선택하세요."+
                    (backup==""?"":"\n백업 폴더\n"+backup),"공식 이벤트");

                return true;
            }catch(Exception e){
                Report(e);
                return false;
            }
        }

        void CopyToWind(){
            if(CurrentEvent is not {} item)return;
            try{
                List<string> warnings=[];
                var draft=EventConversion.ToWind(item,warnings);
                if(!CanLeave())return;

                int target=Enumerable.Range(1,UserBook.Slots).FirstOrDefault(n=>!File.Exists(UserBook.FileAt(root,n)));
                Require(target>0,"풍운 연의전의 빈 칸이 없습니다.");
                if(!Ask("풍운 연의전으로 복사",
                    string.Join("\n",warnings)+$"\n\n{SelectedEvent}을 {StorySlot(target)}에 복사할까요?"))return;

                switchMode(false);
                busy=true;
                try{books.SelectedIndex=target-1;}finally{busy=false;}
                LoadBook(target);
                Require(!invalid && original==null,"이미 사용 중인 칸입니다. 다시 시도하세요.");
                book=draft;
                busy=true;

                try{
                    title.Text=book.Title;
                    kind.SelectedItem=book.Kind;
                    enabled.Checked=book.Enabled;
                }finally{busy=false;}

                ShowStage(0);
                Mark(null,EventArgs.Empty);
            }catch(Exception e){Report(e);}
        }
    }
}
