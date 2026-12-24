namespace Wind;

sealed partial class Editor
{
    // 시나리오 창의 검사, 저장, 유저 시나리오 파일 동작
    internal sealed partial class ScenarioWindow
    {
        const string Filter="유저 시나리오|*.bin";

        void SaveBook()
        {
            if(book is not {Dirty:true})return;
            var findings=book.Check();
            if(findings.Any(f=>f.Blocks)){ShowFindings();return;}
            string note=findings.Count>0?$"\n\n검사에서 확인할 점이 {findings.Count}건 있습니다. 「검사」에서 볼 수 있습니다.":"";
            if(book.Fact)note+="\n\n사실 시나리오는 연표를 함께 쓰므로 같은 기록을 쓰는 다른 시나리오도 바뀝니다.";
            if(!Ask($"「{book.Name}」을 저장할까요?{note}"))return;
            string backup="";
            int[] changed=[];
            if(!Try(()=>backup=book.Save(out changed)))return;
            string leaders=changed.Length==0?"":$"\n\n군주, 도독, 태수가 겹치거나 빠진 자리를 게임 규칙에 맞게 고쳤습니다.\n{string.Join(", ",changed.Take(10).Select(source.PersonName))}{(changed.Length>10?" 외":"")}";
            MessageBox.Show(this,"저장했습니다."+leaders+"\n\n백업 위치\n"+backup,Text);
            Reopen(book.Entry.File,book.Entry.Slot);
        }
        void Reopen(int file,int slot)
        {
            Try(source.Refresh);
            book=null;
            ListScenarios(source.Entries.First(e=>e.File==file && (e.Slot==slot || slot<0)));
        }

        void ShowFindings()
        {
            if(book==null)return;
            var findings=book.Check();
            if(findings.Count==0){MessageBox.Show(this,"문제를 찾지 못했습니다.",Text);return;}
            using var window=new FindingWindow(findings);
            if(window.ShowDialog(this)!=DialogResult.OK || window.Chosen is not {} chosen)return;
            table=chosen.Table;showInfo=showMap=false;order=(-1,false);
            search.Text="";onlyChanged.Checked=false;
            Present();
            Fill([chosen.Id]);
        }

        void CreateNew()
        {
            if(!Discard())return;
            using var window=new NewScenarioWindow(source,book?.Entry);
            if(window.ShowDialog(this)==DialogResult.OK)Reopen(window.Number,-1);
        }
        void ToggleShown()
        {
            if(book==null || !Discard())return;
            var entry=book.Entry;
            if(Try(()=>ScenarioBook.Show(source,entry,!entry.Listed)))Reopen(entry.File,entry.Slot);
        }
        void ExportFile()
        {
            if(book==null)return;
            if(book.Dirty){Warn("먼저 변경 사항을 저장하세요.");return;}
            string name=string.Concat(book.Name.Split(Path.GetInvalidFileNameChars()));
            using var dialog=new SaveFileDialog{Filter=Filter,FileName=$"{name}_{book.Entry.File}.bin"};
            if(dialog.ShowDialog(this)==DialogResult.OK)Try(()=>File.WriteAllBytes(dialog.FileName,ScenarioBook.Export(source,book.Entry)));
        }
        void ImportFile()
        {
            if(!Discard())return;
            using var dialog=new OpenFileDialog{Filter=Filter};
            if(dialog.ShowDialog(this)!=DialogResult.OK)return;
            int number=0;
            if(Try(()=>number=ScenarioBook.Import(source,File.ReadAllBytes(dialog.FileName))))Reopen(number,-1);
        }
        void RemoveFile()
        {
            if(book==null || !Ask($"「{book.Name}」을 지울까요?\n백업 복원으로 되돌릴 수 있습니다."))return;
            var entry=book.Entry;
            string backup="";
            if(!Try(()=>backup=ScenarioBook.Delete(source,entry)))return;
            book=null;
            ListScenarios(null);
            MessageBox.Show(this,"지웠습니다.\n백업 위치\n"+backup,Text);
        }
    }

    sealed class FindingWindow : WindWindow
    {
        readonly ListBox list=new(){Dock=DockStyle.Fill,IntegralHeight=false,HorizontalScrollbar=true};
        readonly List<ScenarioBook.Finding> findings;
        internal ScenarioBook.Finding? Chosen=>list.SelectedIndex<0?null:findings[list.SelectedIndex];
        internal FindingWindow(List<ScenarioBook.Finding> all)
        {
            findings=[..all.OrderByDescending(f=>f.Blocks)];
            Text="시나리오 검사";
            Font=Face(10);
            StartPosition=FormStartPosition.CenterParent;
            AutoScaleMode=AutoScaleMode.Dpi;
            AutoScaleDimensions=new SizeF(96,96);
            Size=new Size(900,560);
            list.Items.AddRange([..findings.Select(f=>(f.Blocks?"저장 전 수정   ":"확인   ")+f.Text)]);
            list.DoubleClick+=(_,_)=>Go();
            var go=ActionButton("이 항목으로",0,Go,true);
            Controls.Add(SoldierWindow.Section($"확인할 점 {findings.Count}건",(0,list),(42,go)));
        }
        void Go(){if(Chosen!=null)DialogResult=DialogResult.OK;}
    }

    internal sealed class NewScenarioWindow : WindWindow
    {
        readonly ScenarioSource source;
        readonly ScenarioEntry[] bases;
        readonly WindCombo from=new(){DropDownStyle=ComboBoxStyle.DropDownList,MaxDropDownItems=24,AccessibleName="바탕 시나리오"};
        readonly NumericUpDown year=new(){Minimum=184,Maximum=999,AccessibleName="시작 연도"},month=new(){Minimum=1,Maximum=12,AccessibleName="시작 월"};
        readonly TextBox name=new(){MaxLength=23,AccessibleName="이름"},description=new(){Multiline=true,ScrollBars=ScrollBars.Vertical,Dock=DockStyle.Fill,AccessibleName="설명"};
        internal int Number {get;private set;}

        internal NewScenarioWindow(ScenarioSource source,ScenarioEntry? current)
        {
            this.source=source;
            bases=[..source.Entries.Where(e=>e.Error==null && !e.Purchased).OrderBy(e=>e.Fact?0:e.User?2:1).ThenBy(e=>e.Date)];
            Text="새 유저 시나리오";
            Font=Face(10);
            StartPosition=FormStartPosition.CenterParent;
            AutoScaleMode=AutoScaleMode.Dpi;
            AutoScaleDimensions=new SizeF(96,96);
            Size=new Size(720,560);
            from.Items.AddRange([..bases.Select(e=>$"{(e.Fact?"사실":e.User?"유저":e.Type==3?"가상":"IF")}   {e.Year}년 {e.Month}월   {e.Name}")]);
            from.SelectedIndexChanged+=(_,_)=>{
                var entry=bases[from.SelectedIndex];
                year.Value=Math.Clamp(entry.Year,184,999);month.Value=Math.Clamp(entry.Month,1,12);
                year.Enabled=month.Enabled=entry.Fact;
            };
            Controls.Add(SoldierWindow.Section("바탕과 이름",(38,SoldierWindow.FieldRow("바탕",from)),(38,SoldierWindow.FieldRow("시작 연도",year)),(38,SoldierWindow.FieldRow("시작 월",month)),
                (30,SoldierWindow.Note("사실 시나리오는 시작 날짜를 바꿀 수 있습니다. 그날의 상태로 시작합니다.")),(38,SoldierWindow.FieldRow("이름",name)),(30,SoldierWindow.Note("설명")),(0,description),
                (44,ActionButton("만들기",0,Create,true))));
            from.SelectedIndex=Math.Max(0,Array.FindIndex(bases,e=>e==current));
        }
        void Create()
        {
            try{
                Number=ScenarioBook.Create(source,bases[from.SelectedIndex],(int)year.Value,(int)month.Value,name.Text.Trim(),description.Text.Replace("\r\n","\n"));
                DialogResult=DialogResult.OK;
            }catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException){MessageBox.Show(this,x.Message,Text,MessageBoxButtons.OK,MessageBoxIcon.Warning);}
        }
    }
}
