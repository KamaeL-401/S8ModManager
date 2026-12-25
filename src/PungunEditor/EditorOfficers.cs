namespace Wind;

sealed partial class Editor
{
    void OpenOfficers()
    {
        if(!grid.EndEdit())return;

        if(model.Changes!=0)
        {
            Error("먼저 표의 변경 사항을 저장하거나 실행 취소하세요.");
            return;
        }

        string? Common()=>
            model.Files.FirstOrDefault(f=>
                Path.GetFileName(f.Path).Equals("fixdata.bin",StringComparison.OrdinalIgnoreCase))?.Path;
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
        readonly OfficerBook book;
        readonly NodeSearchBox search=new(){AccessibleName="장수 이름 또는 번호 검색"};
        readonly ListBox list=new(){Dock=DockStyle.Fill,IntegralHeight=false};
        readonly CheckBox onlyChanged=new(){Text="변경한 장수만"};
        readonly Dictionary<OfficerBook.Field,NumericUpDown> numbers=[];
        readonly Dictionary<OfficerBook.Field,ComboBox> pickers=[];
        readonly CheckBox[] interests=
            [..OfficerBook.Interests.Select(name=>new CheckBox{Text=name,Dock=DockStyle.Fill})];
        readonly AbilitySheet sheet;
        readonly PictureBox portrait=new(){SizeMode=PictureBoxSizeMode.Zoom};
        readonly Label heading;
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
                try{book.Reset(id);}catch(InvalidDataException x)
                {
                    Warn(x.Message);
                    return;
                }

                Bind();
                Mark();
            });
            var body=new TableLayoutPanel{Dock=DockStyle.Fill,Padding=new Padding(10),ColumnCount=3,RowCount=1};
            foreach(int width in new[]{18,35,47})body.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,width));
            body.RowStyles.Add(new RowStyle(SizeType.Percent,100));
            body.Controls.Add(SoldierWindow.Section("장수",(44,search.Framed(DockStyle.Fill)),(0,list),
                (36,onlyChanged)),0,0);
            body.Controls.Add(SoldierWindow.Section("공용 정보",(36,heading),(0,portrait),
                (38,Row(Number(OfficerBook.Abilities[0]),Number(OfficerBook.Abilities[1]))),
                (38,Row(Number(OfficerBook.Abilities[2]),Number(OfficerBook.Abilities[3]))),
                (38,Row(Number(OfficerBook.Abilities[4]),Number(OfficerBook.Compatibility))),
                (38,Row(Number(OfficerBook.Loyalty),Number(OfficerBook.Ambition))),
                (38,Row(Number(OfficerBook.Birth),Number(OfficerBook.Debut))),
                (38,Row(Number(OfficerBook.Death),Number(OfficerBook.Portrait))),
                (38,Row(Picker(0),Picker(1))),(38,Row(Picker(2),Row(interests))),(38,Picker(3)),(42,reset)),1,0);
            sheet=new AbilitySheet(book){Dock=DockStyle.Fill,Margin=new Padding(6),Ratio=()=>LayoutRatio,
                Palette=()=>(Ink,Gray,Shade(0x4A4F57,0xC4CCD4),Shade(0x8FC1F2,0x2F6FA8),PanelColor)};
            sheet.Edit+=Mark;
            sheet.Refused+=Warn;
            body.Controls.Add(sheet,2,0);

            var footer=new Panel{Dock=DockStyle.Bottom,Height=58,Padding=new Padding(18,6,18,10)};
            var save=ActionButton("장수 정보 저장",156,SaveBook,true);
            save.Dock=DockStyle.Right;
            var close=ActionButton("닫기",100,Close);
            close.Dock=DockStyle.Right;
            footer.Controls.AddRange(
                [SoldierWindow.Note(
                    "모든 시나리오의 새 게임에 적용됩니다. 진행 중인 세이브는 바뀌지 않습니다. 게임을 종료한 뒤 저장하세요."),close,save]);
            Controls.AddRange([body,footer]);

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
                if(DialogResult!=DialogResult.OK && book.ChangedIds().Length>0
                    && MessageBox.Show(this,"저장하지 않은 장수 정보 변경을 버릴까요?",Text,
                    MessageBoxButtons.YesNo,MessageBoxIcon.Question,MessageBoxDefaultButton.Button2)!=DialogResult.Yes)
                    e.Cancel=true;
            };

            try{assets=new SceneAssets(book.Root);}
            catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException)
            {
                System.Diagnostics.Debug.WriteLine(x);
            }

            id=book.Ids[0];
            Filter();
            Bind();
            if(assets!=null)Shown+=async(_,_)=>await LoadPictures(assets);
        }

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
            var (field,choices)=OfficerBook.Choices[index];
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
            visible=[..book.Ids.Where(i=>(!onlyChanged.Checked || book.Changed(i))
                && $"{i:0000} {book.NameOf(i)}".Contains(query,StringComparison.OrdinalIgnoreCase))];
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
            sheet.Bind(id);
            ShowPortrait();
            reset.Enabled=book.Changed(id);
        }

        // 공용 그림 묶음이 커서 창을 먼저 띄우고 뒤에서 읽는다.
        async Task LoadPictures(SceneAssets source)
        {
            try{
                var pictures=await Task.Run(source.LoadAbility);
                if(!IsDisposed)
                {
                    sheet.Use(pictures);
                    return;
                }

                foreach(var picture in pictures.Values)picture.Dispose();
            }catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException
                or ArgumentException or IndexOutOfRangeException)
            {System.Diagnostics.Debug.WriteLine(x);}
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
            if(changed.Length==0)
            {
                Close();
                return;
            }

            string names=string.Join(", ",changed.Take(12).Select(book.NameOf))+(changed.Length>12?" 외":"");
            if(MessageBox.Show(this,
                $"장수 {changed.Length}명의 공용 정보를 저장할까요?\n{names}\n\n모든 시나리오의 새 게임에 적용됩니다.",
                Text,
                MessageBoxButtons.YesNo,MessageBoxIcon.Question)!=DialogResult.Yes)return;

            try{
                string backup=book.Save();
                MessageBox.Show(this,"저장했습니다.\n백업 위치\n"+backup,Text);
                DialogResult=DialogResult.OK;
            }catch(Exception x)when(x is IOException or InvalidDataException or UnauthorizedAccessException)
            {
                Warn(x.Message);
            }
        }

        protected override void Dispose(bool disposing)
        {
            if(disposing)portrait.Image?.Dispose();
            base.Dispose(disposing);
        }

#if EDITOR_TESTS
        internal void Visit(int count)
        {
            for(int i=0;i<count;i++)
            {
                list.SelectedIndex=(list.SelectedIndex+1)%list.Items.Count;
                Application.DoEvents();
            }
        }

        internal void SearchOnce()
        {
            search.Text=search.Text=="관"?"조":"관";
            Application.DoEvents();
        }

        internal void ToggleChanged()
        {
            onlyChanged.Checked=!onlyChanged.Checked;
            Application.DoEvents();
        }

        internal void PickLevels(int count)
        {
            for(int i=0;i<count;i++)
            {
                book.SetLevel(id,1,i+1,book.Level(id,1,i+1)%3+1);
                sheet.Bind(id);
                Mark();
                Application.DoEvents();
            }
        }

        internal void DiscardAll(){foreach(int changed in book.ChangedIds())book.Reset(changed);}

        internal void Test(string capture)
        {
            search.Text="관우";
            Require(visible.Contains(147) && id==147,"장수 검색");
            Require(numbers[OfficerBook.Abilities[1]].Value==97 && pickers[OfficerBook.Temper].SelectedIndex==0
                && portrait.Image!=null,"관우 표시");
            Require(interests[0].Checked && interests[2].Checked && !interests[3].Checked,"흥미 표시");
            search.Text="";
            Require(id==147 && list.SelectedIndex>=0,"검색 해제 뒤 선택 유지");
            foreach(Control part in numbers.Values.Cast<Control>().Concat(pickers.Values).Select(input=>input.Parent!)
                .Concat(interests))
                Require(part.Bottom<=part.Parent!.ClientSize.Height,"항목 이름이 줄 밖으로 밀림");
            numbers[OfficerBook.Abilities[1]].Value=98;
            for(var wait=System.Diagnostics.Stopwatch.StartNew();!sheet.HasPictures && wait.ElapsedMilliseconds<10000;
                Application.DoEvents())Thread.Sleep(5);
            Require(sheet.HasPictures,"게임 그림 읽기");

            Point Middle(Rectangle at)=>new(at.X+at.Width/2,at.Y+at.Height/2);
            for(int cell=0;cell<AbilitySheet.TraitCell(3);cell++)
                Require(sheet.ClientRectangle.Contains(sheet.Cell(cell))
                    && sheet.Cell(cell).Contains(sheet.BadgeOf(cell)),"명판이 칸 밖으로 나감");
            sheet.Press(Middle(sheet.Lamp(34,2)));
            Require(book.Level(147,1,35)==2,"전법 추가");
            sheet.Press(Middle(sheet.Lamp(0,3)));
            Require(book.Level(147,1,1)==0,"전법 지우기");

            int craft=AbilitySheet.SkillCell(6);
            Point Name(int cell)=>
                new(sheet.BadgeOf(cell).X+sheet.BadgeOf(cell).Width/2,
                    sheet.BadgeOf(cell).Y+sheet.BadgeOf(cell).Height/3);

            for(int level=1;level<=4;level++)
            {
                sheet.Press(Name(craft));
                Require(book.Level(147,2,6)==level%4,"명판으로 단계 올리기");
            }

            sheet.Press(Name(craft));
            sheet.Press(Name(craft));
            sheet.Press(Name(craft),MouseButtons.Right);
            Require(book.Level(147,2,6)==1 && ((string)list.SelectedItem!).StartsWith('●'),
                "오른쪽 단추로 내리기와 변경 표시");
            Require(book.TraitsOf(147) is [2,70] && book.TraitName(2)=="의협" && book.TraitName(70)=="거만"
                && book.TraitHelp(2).Length>0,"관우 기재");
            int[] Traits()=>book.TraitsOf(147);
            sheet.Press(Middle(sheet.BadgeOf(AbilitySheet.TraitCell(2))));
            Application.DoEvents();

            using(var popup=new Bitmap(sheet.Picker.Width,sheet.Picker.Height))
            {
                sheet.Picker.DrawToBitmap(popup,new(Point.Empty,popup.Size));
                popup.Save(Path.ChangeExtension(capture,".picker.png"));
            }

            sheet.Picker.Search("의협");
            sheet.Picker.Accept();
            Require(Traits() is [2,70],"이미 가진 기재 막기");
            sheet.Picker.Search("천하무쌍");
            Require(sheet.Picker.Found is [27],"기재 검색");
            sheet.Picker.Accept();
            Require(Traits() is [2,70,27],"기재 넣기");
            sheet.Press(Middle(sheet.BadgeOf(AbilitySheet.TraitCell(1))),MouseButtons.Right);
            Require(Traits() is [2,27],"기재 빼면 앞으로 당기기");
            sheet.Press(Middle(sheet.BadgeOf(AbilitySheet.TraitCell(2))));
            sheet.Picker.Search("거만");
            sheet.Picker.Accept();
            Require(Traits() is [2,27,70],"빈 칸에 다시 넣기");
            sheet.Hover(Middle(sheet.BadgeOf(AbilitySheet.TraitCell(1))));
            onlyChanged.Checked=true;
            Require(visible is [147],"변경한 장수만");
            onlyChanged.Checked=false;
            Application.DoEvents();

            using(var image=new Bitmap(Width,Height))
            {
                DrawToBitmap(image,ClientRectangle);
                image.Save(capture);
            }

            WindowState=FormWindowState.Normal;
            Size=MinimumSize;
            Application.DoEvents();
            for(int cell=0;cell<AbilitySheet.TraitCell(3);cell++)
                Require(sheet.ClientRectangle.Contains(sheet.Cell(cell))
                    && sheet.Cell(cell).Contains(sheet.BadgeOf(cell)),"작은 창에서 명판이 칸 밖으로 나감");

            using(var image=new Bitmap(Width,Height))
            {
                DrawToBitmap(image,ClientRectangle);
                image.Save(Path.ChangeExtension(capture,".small.png"));
            }

            reset.PerformClick();
            Require(!book.Changed(147) && numbers[OfficerBook.Abilities[1]].Value==97 && book.TraitsOf(147) is [2,70]
                && !reset.Enabled,"되돌리기");
        }
#endif
    }
}
