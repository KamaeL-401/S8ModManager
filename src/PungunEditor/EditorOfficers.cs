namespace Wind;

sealed partial class Editor
{
    void OpenOfficers()
    {
        if(!grid.EndEdit())return;
        if(model.Changes!=0){Error("먼저 표의 변경 사항을 저장하거나 실행 취소하세요.");return;}
        string? Common()=>model.Files.FirstOrDefault(f=>Path.GetFileName(f.Path).Equals("fixdata.bin",StringComparison.OrdinalIgnoreCase))?.Path;
        if(Common()==null)OpenFixed();
        if(Common() is not {} path)return;
        try{
            using var dialog=new OfficerWindow(new OfficerBook(path));
            if(dialog.ShowDialog(this)==DialogResult.OK)
                LoadFiles(mod,save,fix,current?.Group??"",current?.Title??"");
        }catch(Exception x){Error(x.Message);}
    }

    internal sealed class OfficerWindow : WindWindow
    {
        protected override bool StartMaximized=>true;
        protected override Size LayoutSize=>new(1250,775);
        static readonly (OfficerBook.Field Field,string[] Choices)[] Choices=[
            (OfficerBook.Temper,["대담","저돌","온화","침착","나약"]),
            (OfficerBook.Strategy,["소극","보통","호전","적극","사욕"]),
            (OfficerBook.Greed,["무욕","보통","탐욕"]),
            (OfficerBook.Fame,["무명","문명","무명·문명 중 높은 쪽 (본인과 비교)","악명","명성을 따지지 않음","무명·문명 중 높은 쪽 (일정 수치 이상)"])];
        static readonly string[] Interests=["술","무구","서적","보물"];
        readonly OfficerBook book;
        readonly NodeSearchBox search=new(){AccessibleName="장수 이름 또는 번호 검색"};
        readonly ListBox list=new(){Dock=DockStyle.Fill,IntegralHeight=false};
        readonly CheckBox onlyChanged=new(){Text="변경한 장수만"};
        readonly Dictionary<OfficerBook.Field,NumericUpDown> numbers=[];
        readonly Dictionary<OfficerBook.Field,ComboBox> pickers=[];
        readonly CheckBox[] interests=[..Interests.Select(name=>new CheckBox{Text=name,Dock=DockStyle.Fill})];
        readonly LevelGrid tactics=new(OfficerBook.Tactics,3),skills=new(OfficerBook.Skills,3);
        readonly PictureBox portrait=new(){SizeMode=PictureBoxSizeMode.Zoom};
        readonly Label heading,room=SoldierWindow.Note("");
        readonly Button reset;
        SceneAssets? assets;
        int[] visible=[];
        int id;
        bool binding;

        internal OfficerWindow(OfficerBook book)
        {
            this.book=book;
            Text="풍운 에디터    ·    장수 정보";
            Font=Face(10);
            StartPosition=FormStartPosition.Manual;
            var area=Screen.FromPoint(Cursor.Position).WorkingArea;
            Shown+=(_,_)=>CenterIn(this,area);
            AutoScaleMode=AutoScaleMode.Dpi;
            AutoScaleDimensions=new SizeF(96,96);
            MinimumSize=new Size(1030,695);
            Size=new Size(1250,775);
            CenterIn(this,area);

            heading=SoldierWindow.Note("");
            heading.Font=Face(13,true);
            reset=ActionButton("이 장수 되돌리기",180,()=>{
                try{book.Reset(id);}catch(InvalidDataException x){Warn(x.Message);return;}
                Bind();
                Mark();
            });
            var body=new TableLayoutPanel{Dock=DockStyle.Fill,Padding=new Padding(10),ColumnCount=3,RowCount=1};
            foreach(int width in new[]{19,36,45})body.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,width));
            body.RowStyles.Add(new RowStyle(SizeType.Percent,100));
            body.Controls.Add(SoldierWindow.Section("장수",(44,search.Framed(DockStyle.Fill)),(0,list),(36,onlyChanged)),0,0);
            body.Controls.Add(SoldierWindow.Section("공용 정보",(36,heading),(0,portrait),
                (38,Row(Number(OfficerBook.Abilities[0]),Number(OfficerBook.Abilities[1]))),
                (38,Row(Number(OfficerBook.Abilities[2]),Number(OfficerBook.Abilities[3]))),
                (38,Row(Number(OfficerBook.Abilities[4]),Number(OfficerBook.Compatibility))),
                (38,Row(Number(OfficerBook.Loyalty),Number(OfficerBook.Ambition))),
                (38,Row(Number(OfficerBook.Birth),Number(OfficerBook.Debut))),
                (38,Row(Number(OfficerBook.Death),Number(OfficerBook.Portrait))),
                (38,Row(Picker(0),Picker(1))),(38,Row(Picker(2),Row(interests))),(38,Picker(3)),(42,reset)),1,0);
            body.Controls.Add(SoldierWindow.Section("전법과 특기",(26,SoldierWindow.Note("전법   ·   같은 단계를 다시 누르면 지웁니다")),(58,Half(tactics)),
                (30,SoldierWindow.Note("특기")),(42,Half(skills)),(28,room)),2,0);
            // 전법 12줄과 특기 8줄이 남는 높이를 나누어 쓴다.
            var right=(TableLayoutPanel)body.GetControlFromPosition(2,0)!;
            right.RowStyles[2]=new RowStyle(SizeType.Percent,60);
            right.RowStyles[4]=new RowStyle(SizeType.Percent,40);

            var footer=new Panel{Dock=DockStyle.Bottom,Height=58,Padding=new Padding(18,6,18,10)};
            var save=ActionButton("장수 정보 저장",156,SaveBook,true);
            save.Dock=DockStyle.Right;
            var close=ActionButton("닫기",100,Close);
            close.Dock=DockStyle.Right;
            footer.Controls.AddRange([SoldierWindow.Note("모든 시나리오의 새 게임에 적용됩니다. 진행 중인 세이브는 바뀌지 않습니다. 게임을 종료한 뒤 저장하세요."),close,save]);
            Controls.AddRange([body,footer]);

            foreach(var (sheet,kind) in new[]{(tactics,1),(skills,2)})
            {
                sheet.Palette=()=>(Ink,Gray,Shade(0x6A7480,0x9AA9B8),Shade(0x4F9BE8,0x2F7FB8),Warm,PanelColor);
                sheet.LevelPicked+=(index,level)=>{
                    try{book.SetLevel(id,kind,index+1,level);}catch(InvalidDataException x){Warn(x.Message);}
                    BindLevels();
                    Mark();
                };
            }
            for(int i=0;i<interests.Length;i++)
            {
                int bit=1<<i;
                interests[i].CheckedChanged+=(sender,_)=>{
                    if(binding)return;
                    int now=book.Get(id,OfficerBook.Interest);
                    book.Set(id,OfficerBook.Interest,((CheckBox)sender!).Checked?now|bit:now&~bit);
                    Mark();
                };
            }
            search.TextChanged+=(_,_)=>Filter();
            onlyChanged.CheckedChanged+=(_,_)=>Filter();
            list.SelectedIndexChanged+=(_,_)=>{
                if(binding || list.SelectedIndex<0)return;
                id=visible[list.SelectedIndex];
                Bind();
            };
            FormClosing+=(_,e)=>{
                if(DialogResult!=DialogResult.OK && book.ChangedIds().Length>0 && MessageBox.Show(this,"저장하지 않은 장수 정보 변경을 버릴까요?",Text,
                    MessageBoxButtons.YesNo,MessageBoxIcon.Question,MessageBoxDefaultButton.Button2)!=DialogResult.Yes)
                    e.Cancel=true;
            };
            try{assets=new SceneAssets(book.Root);}
            catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException){System.Diagnostics.Debug.WriteLine(x);}
            id=book.Ids[0];
            Filter();
            Bind();
        }

        static Panel Half(Control input){var panel=new Panel();input.Dock=DockStyle.Fill;panel.Controls.Add(input);return panel;}
        static TableLayoutPanel Row(params Control[] parts)
        {
            var row=new TableLayoutPanel{RowCount=1,ColumnCount=parts.Length};
            row.RowStyles.Add(new RowStyle(SizeType.Percent,100));
            for(int i=0;i<parts.Length;i++)
            {
                row.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,100f/parts.Length));
                parts[i].Dock=DockStyle.Fill;
                row.Controls.Add(parts[i],i,0);
            }
            return row;
        }

        Control Number(OfficerBook.Field field)
        {
            var input=new NumericUpDown{AccessibleName=field.Name};
            numbers[field]=input;
            input.ValueChanged+=(_,_)=>{
                if(binding)return;
                book.Set(id,field,(int)input.Value);
                if(field==OfficerBook.Portrait)ShowPortrait();
                Mark();
            };
            return SoldierWindow.FieldRow(field.Name,input);
        }

        Control Picker(int index)
        {
            var (field,choices)=Choices[index];
            var input=new WindCombo{DropDownStyle=ComboBoxStyle.DropDownList,AccessibleName=field.Name};
            input.Items.AddRange(choices);
            pickers[field]=input;
            input.SelectedIndexChanged+=(_,_)=>{
                if(binding || input.SelectedIndex<0)return;
                book.Set(id,field,input.SelectedIndex+1);
                Mark();
            };
            return SoldierWindow.FieldRow(field.Name,input);
        }

        string RowName(int officer)=>(book.Changed(officer)?"●  ":"")+$"{officer:0000}   {book.NameOf(officer)}";

        void Filter()
        {
            string query=search.Text.Trim();
            visible=[..book.Ids.Where(i=>(!onlyChanged.Checked || book.Changed(i)) && $"{i:0000} {book.NameOf(i)}".Contains(query,StringComparison.OrdinalIgnoreCase))];
            binding=true;
            list.BeginUpdate();
            list.Items.Clear();
            list.Items.AddRange([..visible.Select(RowName)]);
            list.SelectedIndex=Array.IndexOf(visible,id);
            list.EndUpdate();
            binding=false;
            if(list.SelectedIndex<0 && visible.Length>0)list.SelectedIndex=0;
        }

        void Mark()
        {
            reset.Enabled=book.Changed(id);
            int row=Array.IndexOf(visible,id);
            if(row<0 || (string)list.Items[row]==RowName(id))return;
            binding=true;
            list.Items[row]=RowName(id);
            binding=false;
        }

        void Bind()
        {
            binding=true;
            heading.Text=$"{book.NameOf(id)}   {id:0000}";
            foreach(var (field,input) in numbers)
            {
                int value=book.Get(id,field);
                // 원본 값이 권장 범위 밖이어도 그대로 보여 준다.
                input.Minimum=Math.Min(field.Min,value);
                input.Maximum=Math.Max(field.Max,value);
                input.Value=value;
            }
            foreach(var (field,input) in pickers)
            {
                int value=book.Get(id,field);
                input.SelectedIndex=value>=1 && value<=input.Items.Count?value-1:-1;
            }
            for(int i=0;i<interests.Length;i++)interests[i].Checked=(book.Get(id,OfficerBook.Interest)&1<<i)!=0;
            binding=false;
            BindLevels();
            ShowPortrait();
            reset.Enabled=book.Changed(id);
        }

        void BindLevels()
        {
            int[] Read(int kind,int count,Func<int,int,int,int> level)=>[..Enumerable.Range(1,count).Select(n=>level(id,kind,n))];
            tactics.Bind(Read(1,OfficerBook.Tactics.Length,book.Level),Read(1,OfficerBook.Tactics.Length,book.InitialLevel));
            skills.Bind(Read(2,OfficerBook.Skills.Length,book.Level),Read(2,OfficerBook.Skills.Length,book.InitialLevel));
            room.Text=$"공용 습득 목록   ·   {book.Free:N0}줄 더 추가할 수 있습니다";
        }

        void ShowPortrait()
        {
            var old=portrait.Image;
            try{portrait.Image=assets?.Load($"face{book.Get(id,OfficerBook.Portrait):D4}");}
            catch(Exception x)when(x is IOException or InvalidDataException){portrait.Image=null;}
            old?.Dispose();
        }

        void Warn(string message)=>MessageBox.Show(this,message,Text,MessageBoxButtons.OK,MessageBoxIcon.Warning);

        void SaveBook()
        {
            var changed=book.ChangedIds();
            if(changed.Length==0){Close();return;}
            string names=string.Join(", ",changed.Take(12).Select(book.NameOf))+(changed.Length>12?" 외":"");
            if(MessageBox.Show(this,$"장수 {changed.Length}명의 공용 정보를 저장할까요?\n{names}\n\n모든 시나리오의 새 게임에 적용됩니다.",Text,
                MessageBoxButtons.YesNo,MessageBoxIcon.Question)!=DialogResult.Yes)return;
            try{
                string backup=book.Save();
                MessageBox.Show(this,"저장했습니다.\n백업 위치\n"+backup,Text);
                DialogResult=DialogResult.OK;
            }catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException){Warn(x.Message);}
        }

        protected override void Dispose(bool disposing)
        {
            if(disposing)portrait.Image?.Dispose();
            base.Dispose(disposing);
        }

#if EDITOR_TESTS
        internal void Visit(int count){for(int i=0;i<count;i++){list.SelectedIndex=(list.SelectedIndex+1)%list.Items.Count;Application.DoEvents();}}
        internal void SearchOnce(){search.Text=search.Text=="관"?"조":"관";Application.DoEvents();}
        internal void ToggleChanged(){onlyChanged.Checked=!onlyChanged.Checked;Application.DoEvents();}
        internal void PickLevels(int count)
        {
            for(int i=0;i<count;i++){book.SetLevel(id,1,i+1,book.Level(id,1,i+1)%3+1);BindLevels();Mark();Application.DoEvents();}
        }
        internal void DiscardAll(){foreach(int changed in book.ChangedIds())book.Reset(changed);}
        internal void Test(string capture)
        {
            search.Text="관우";
            Require(visible.Contains(147) && id==147,"장수 검색");
            Require(numbers[OfficerBook.Abilities[1]].Value==97 && pickers[OfficerBook.Temper].SelectedIndex==0 && portrait.Image!=null,"관우 표시");
            Require(interests[0].Checked && interests[2].Checked && !interests[3].Checked,"흥미 표시");
            search.Text="";
            Require(id==147 && list.SelectedIndex>=0,"검색 해제 뒤 선택 유지");
            foreach(Control part in numbers.Values.Cast<Control>().Concat(pickers.Values).Select(input=>input.Parent!).Concat(interests))
                Require(part.Bottom<=part.Parent!.ClientSize.Height,"항목 이름이 줄 밖으로 밀림");
            numbers[OfficerBook.Abilities[1]].Value=98;
            void Click(LevelGrid sheet,int index,int level)
            {
                var pip=sheet.Pip(index,level);
                Require(pip.Width>=6 && sheet.Cell(index).Contains(pip),"단계 칸 크기");
                typeof(Control).GetMethod("OnMouseDown",System.Reflection.BindingFlags.Instance|System.Reflection.BindingFlags.NonPublic)!
                    .Invoke(sheet,[new MouseEventArgs(MouseButtons.Left,1,pip.X+pip.Width/2,pip.Y+pip.Height/2,0)]);
            }
            Click(tactics,34,2);
            Require(book.Level(147,1,35)==2,"전법 추가");
            Click(tactics,0,3);
            Require(book.Level(147,1,1)==0,"전법 지우기");
            Click(skills,0,1);
            Require(book.Level(147,2,1)==1 && ((string)list.SelectedItem!).StartsWith('●'),"특기 추가와 변경 표시");
            onlyChanged.Checked=true;
            Require(visible is [147],"변경한 장수만");
            onlyChanged.Checked=false;
            Application.DoEvents();
            using(var image=new Bitmap(Width,Height)){DrawToBitmap(image,ClientRectangle);image.Save(capture);}
            reset.PerformClick();
            Require(!book.Changed(147) && numbers[OfficerBook.Abilities[1]].Value==97 && !reset.Enabled,"되돌리기");
        }
#endif
    }
}
