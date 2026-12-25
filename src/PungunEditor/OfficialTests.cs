#if EDITOR_TESTS
using Wind.Stories;

namespace Wind;

static class OfficialTests
{
    internal static void VerifyFiles(string parent){
        var events=new OfficialEvents();
        var sample=new OfficialEvent{Title="낙양의 소식",Memo="편집 메모",Priority=7,Interval=3};
        events.Add(sample);
        sample.Rows[0][0]=new(0,1,150,350);
        sample.Rows[0][1]=new(0,13,2,123);
        sample.Rows[1][0]=new(1,1,123,2);
        sample.Rows[2][0]=new(2,1){Text="봄이 왔다."};

        var silent=new OfficialEvent{Title="연출 없는 사건"};
        silent.Rows[0][0]=new(0,1);
        silent.Rows[1][0]=new(1,1,123,2);
        silent.Validate();
        Require(!EventConversion.ToWind(silent,[]).Enabled,"silent event");
        silent.Rows[0][0]=new(0,0);
        silent.Rows[2][0]=new(2,1){Text="조건 누락"};

        try{
            silent.Validate();
            throw new Exception("missing condition");
        }catch(InvalidDataException){}

        var raw=events.Encode(true);
        var runtime=events.Encode(false);
        Require(raw.Length==2174 && runtime.Length==185018,"official lengths");
        Require(BitConverter.ToInt32(raw,340)==2 && BitConverter.ToInt32(runtime,114)==3,"official comparison");
        Require(BitConverter.ToInt32(runtime,200)==123 && BitConverter.ToInt32(runtime,204)==2,"official increase");
        Require(BitConverter.ToInt16(runtime,1868)==2 && BitConverter.ToInt16(runtime,1868+64)==0,"empty record");

        var converted=EventConversion.ToWind(sample,[]);
        Require(!converted.Enabled && converted.Stages[0].Rules.Single()==new StoryRule("소지금","이상",123)
            && converted.Stages[0].EffectsA.Single()==new StoryEffect("주인공","소지금",123),"convert to wind");
        var native=EventConversion.ToOfficial(converted,0,[]);
        Require(native.Rows[0][1].Values.SequenceEqual(sample.Rows[0][1].Values) &&
            native.Rows[1][0].Values.SequenceEqual(sample.Rows[1][0].Values),"convert to native");
        native.Rows[0][2]=new(0,21,51,3,2,700);
        native.Rows[0][3]=new(0,24,12,4,85);
        native.Rows[0][4]=new(0,8,952,1,2,90);
        native.Rows[1][1]=new(1,30,1,2,120,3);
        native.Rows[1][2]=new(1,34,1,10,2);

        var rich=EventConversion.ToWind(native,[]);
        Require(rich.Stages[0].Actor==952 && rich.Stages[0].Rules.Contains(new("도시 치안","이하",85,12)) &&
            rich.Stages[0].EffectsA.Contains(new("체류 도시","상업",-120)),"city & actor conversion");
        var back=EventConversion.ToOfficial(rich,0,[]);

        for(int g=0;g<3;g++)for(int j=0;j<5;j++){
            var a=native.Rows[g][j];
            var b=back.Rows[g][j];
            Require(a.Kind==b.Kind && a.Values.SequenceEqual(b.Values) && a.Text==b.Text,"double conversion");
        }

        string folder=Path.Combine(parent,"official");
        events.Save(folder);
        var custom=new EventDirection("달빛 방","수경의 가르침","화자만 중앙",147,952,3);
        sample.Direction=custom;

        var presentationBackup=events.Save(folder);
        var runtimeSettings=
            OfficialSceneData.Match(File.ReadAllBytes(Path.Combine(folder,OfficialEvents.Scenes)),runtime,
                out bool mismatchFlag);
        Require(!mismatchFlag && runtimeSettings.Single()==(0,custom),"runtime settings bind");
        Require(OfficialSceneData.Layout("자동",runtime.AsSpan(18,1850))==0 &&
            OfficialSceneData.Layout("두 사람 좌우 반전",runtime.AsSpan(18,1850))==11,"runtime portrait layout");
        Require(OfficialEvents.Open(folder).Entries.Single().Direction==custom &&
            File.ReadAllBytes(Path.Combine(folder,OfficialEvents.Runtime)).SequenceEqual(runtime),
            "independent presentation");

        var stage=EventConversion.ToWind(sample,[]).Stages.Single();
        Require(stage.Place==custom.Place && stage.Music==custom.Music && stage.Cast==custom.Cast &&
            stage.Hero==0 && stage.City==0,"preview actors and location are not trigger restrictions");
        var copy=EventConversion.ToOfficial(new UserBook{Stages=[stage]},0,[]);
        Require(copy.Direction.Place==custom.Place && copy.Direction.Cast==custom.Cast &&
            copy.Direction.Music==custom.Music,"copy presentation");

        string external=Path.Combine(parent,"modified-in-official-editor");
        var externalCopy=OfficialEvents.Parse(raw,true);
        externalCopy.Entries[0].Title="외부 수정";
        externalCopy.Save(external);
        File.Copy(Path.Combine(folder,OfficialEvents.Scenes),Path.Combine(external,OfficialEvents.Scenes));

        var mismatch=OfficialEvents.Open(external);
        Require(mismatch.SceneWarning!=null && mismatch.Entries.Single().Direction==new EventDirection(),
            "reject unrelated presentation");

        try{
            mismatch.Save(external);
            throw new Exception("overwrote unmatched presentation");
        }catch(InvalidDataException){}

        Transactions.Restore(presentationBackup);
        events=OfficialEvents.Open(folder);
        sample=events.Entries.Single();
        Require(sample.Direction==new EventDirection(),"restore without presentation");

        var stale=OfficialEvents.Open(folder);
        sample.Title="바뀐 소식";
        string backup=events.Save(folder);

        try{
            stale.Save(folder);
            throw new Exception("official stale overwrite");
        }catch(InvalidDataException){}

        Transactions.Restore(backup);
        Require(OfficialEvents.Open(folder).Encode(true).SequenceEqual(raw),"official backup");
        raw[^1]=0;

        try{
            OfficialEvents.Parse(raw,true);
            throw new Exception("official bad terminator");
        }catch(InvalidDataException){}

        try{
            OfficialEvents.Parse(runtime[..^1],false);
            throw new Exception("official truncated");
        }catch(InvalidDataException){}

        for(int i=2;i<=100;i++){
            var item=new OfficialEvent{Title=$"이벤트 {i}",Priority=(short)i};
            events.Add(item);

            for(int g=0;g<3;g++){
                var row=new EventLine(g,1+(i-2)%(OfficialSchema.Kinds[g].Length-1));
                if(g==2)row.Text="연출";
                item.Rows[g][0]=row;
            }
        }

        try{
            events.Add(new());
            throw new Exception("over capacity");
        }catch(InvalidDataException){}

        foreach(bool source in new[]{true,false}){
            var bytes=events.Encode(source);
            Require(OfficialEvents.Parse(bytes,source).Encode(source).SequenceEqual(bytes),
                "100 records all categories");
        }
    }
}

sealed partial class Editor
{
    sealed partial class StoryForm
    {
        internal void TestDirectEvents(){
            Require(nativeMode && events.Visible && !books.Visible && books.Items.Count==0 &&
                slot==0 && !dirty && !changed && Text.StartsWith("이벤트 편집"),
                "direct event entry without loading chronicles");
            collection=new OfficialEvents();
            collection.Add(new(){Title="첫 사건"});
            collection.Add(new(){Title="두 번째 사건"});
            collection.Entries[1].Id=3;
            Populate(1);
            Require(events.Items[1]!.ToString()!.StartsWith("이벤트 002") && location.Text.Contains("고유 ID 003") &&
                Text.Contains("이벤트 002") && Text.Contains("고유 ID 003"),"ID separate from slot");
            collection.Entries.RemoveAt(0);
            Populate(0);
            Require(events.Items[0]!.ToString()!.StartsWith("이벤트 001") && SelectedEvent.Contains("고유 ID 003"),
                "slot after deletion");

            var rows=collection.Entries[0].Rows[2];
            rows[2]=new(2,1){Text="처음"};
            rows[4]=new(2,1){Text="나중"};
            Populate(0);
            message.Text="수정";
            Require(rows[2].Text=="수정" && rows[0].Kind==0,"sparse speech edit");
            MoveLine(1);
            SetSpeaker(2,1);
            Require(rows[4].Text=="수정" && rows[4].Kind==2 && rows[2].Text=="나중","sparse speech move");
            DeleteSpeech();
            AddSpeech();
            Require(rows[0].Text=="나중" && rows[1].Kind==1,"sparse speech add");
            collection.Entries.Clear();
            changed=false;
            Populate(0);
            Require(!eventName.Enabled && !changed && SelectedEvent=="공식 이벤트","empty list");

            Message key=default;
            Require(ProcessCmdKey(ref key,Keys.Escape) && !Visible,"escape closes event editor");
        }

        void TestOfficialPane(string output){
            Require(!nativeMode && books.Items.Count==40 && books.Items[0]!.ToString()!.StartsWith("연의전 01") &&
                books.Items[39]!.ToString()!.StartsWith("연의전 40"),"chronicle labels");
            collection=new OfficialEvents();
            switchMode(true);
            AddEvent();
            eventName.Text="낙양에서 온 서신";
            memo.Text="공식 호환 검증";
            message.Text="낙양에서 서신 한 통이 도착했다.";

            void SetGroup(int group){
                using var timer=new System.Windows.Forms.Timer{Interval=80};
                bool done=false;

                timer.Tick+=(_,_)=>{
                    if(OwnedForms.FirstOrDefault() is not {} popup)return;
                    timer.Stop();

                    try{
                        var list=popup.Controls.OfType<ListBox>().Single();
                        list.SelectedIndex=group==0?1:0;
                        var input=popup.Controls.OfType<FlowLayoutPanel>()
                            .Single(p=>p.FlowDirection==FlowDirection.TopDown);
                        var lines=input.Controls.OfType<FlowLayoutPanel>().ToArray();
                        var kind=lines[0].Controls.OfType<ComboBox>().Single();
                        for(int i=1;i<OfficialSchema.Kinds[group].Length;i++)kind.SelectedIndex=i;
                        kind.SelectedIndex=group==0?13:1;
                        lines[group==0?1:2].Controls.OfType<ComboBox>().Single().SelectedIndex=1;
                        lines[group==0?2:1].Controls.OfType<NumericUpDown>().Single().Value=123;
                        popup.Controls.OfType<FlowLayoutPanel>().SelectMany(p=>p.Controls.OfType<Button>())
                            .Single(x=>x.Text==Sections[group]+" 적용").PerformClick();
                        done=true;
                    }finally{if(popup.Visible)popup.Close();}
                };

                timer.Start();
                EditEventGroup(group);
                Require(done,"group editor");
            }

            SetGroup(0);
            SetGroup(1);
            AddSpeech();
            for(int i=0;i<5;i++)lineType.SelectedIndex=i;
            lineType.SelectedIndex=3;
            speakerMenu.SelectedIndex=951;
            message.Text="내가 먼저 읽어 보겠소.";
            priority.Value=7;
            interval.Value=3;

            var sample=collection.Entries[0];
            Require(sample.Title==eventName.Text && sample.Rows[0][1].Values[1]==123 &&
                sample.Rows[1][0].Values[1]==2 && sample.Rows[2][1].Values[0]==952 &&
                sample.Rows[2][0].Text.StartsWith("낙양") && changed,"official UI edit");
            MoveLine(-1);
            Require(sample.Rows[2][0].Values[0]==952,"official move up");
            MoveLine(1);
            Require(sample.Rows[2][1].Values[0]==952 && sample.Rows[2][2].Kind==0,"official reorder");

            if(new FileInfo(Path.Combine(data.Root,"S8RPK_EventEditor.exe")) is { Exists:true, Length:1095504 }){
                Require(NamesFor(OfficialSchema.Item)![0].Contains("적토마") &&
                    NamesFor(OfficialSchema.Extra)![0].Contains("사마휘") &&
                    speech.Items[1]!.ToString()!.Contains("유비"),"official names");
            }

            sample.Validate();
            AddSpeech();
            Require(speech.SelectedIndex==2,"add speech");
            DeleteSpeech();
            collection.Add(new(){Title="국경에 도착한 전령의 소식"});
            collection.Entries[1].Id=3;
            Populate(0);
            speech.SelectedIndex=1;
            hero.Value=147;
            cast.SelectedItem="두 사람";
            place.SelectedItem="달빛 방";
            music.SelectedIndex=2;

            var direction=sample.Direction;
            Require(direction.Place=="달빛 방" && direction.Cast=="두 사람" && direction.Hero==147,
                "event presentation binding");
            Require(playScene.Checked && direction.Enabled==null,"custom direction auto-enabled");
            playScene.Checked=false;
            Require(sample.Direction.Enabled==false,"native-only toggle");
            playScene.Checked=true;
            direction=sample.Direction;
            Require(direction.Enabled==true,"enable direction");
            Require(previewPanel.Visible && scene.Visible && place.Visible && !dialogue.Visible &&
                scene.Speaker=="유비","shared preview");
            Navigate(-1);
            Require(scene.Narrating,"narration");
            Navigate(1);
            events.SelectedIndex=1;
            Require(place.Text=="주점","independent event");
            events.SelectedIndex=0;
            Require(sample.Direction==direction && place.Text=="달빛 방","restore direction");
            scroll.AutoScrollPosition=Point.Empty;
            PerformLayout();
            Application.DoEvents();
            delay.Stop();

            var wait=System.Diagnostics.Stopwatch.StartNew();
            while(working && wait.ElapsedMilliseconds<6000){
                Application.DoEvents();
                Thread.Sleep(10);
            }

            Require(!working,"official scene wait");
            foreach(var key in KeysForScene().Distinct())if(!cache.ContainsKey(key))cache[key]=assets!.Load(key);
            Display(KeysForScene());
            Require(scene.Backdrop!=null && scene.Guest!=null && scene.Hero!=null,"official scene assets");

            using(var bitmap=new Bitmap(Width,Height)){
                DrawToBitmap(bitmap,ClientRectangle);
                bitmap.Save(Path.Combine(Path.GetDirectoryName(output)!,"official.png"),
                    System.Drawing.Imaging.ImageFormat.Png);
            }

            Require(message.Visible && speakerMenu.Visible && speech.Items.Count==2,"official controls");
            var windSlot=slot;
            var windTitle=title.Text;
            switchMode(false);
            Require(!nativeMode && books.Visible && !events.Visible && title.Text==windTitle && slot==windSlot &&
                Text.StartsWith("연의전 편집") && changed,"keep event draft on switch");
            OpenOfficial(false);
            Require(nativeMode && !books.Visible && events.Visible && CurrentEvent==sample &&
                speech.SelectedIndex==1 && changed && !dirty,"separate draft state");
            changed=false;
            switchMode(false);
        }
    }
}
#endif