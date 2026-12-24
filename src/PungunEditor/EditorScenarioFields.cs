namespace Wind;

sealed partial class Editor
{
    // 시나리오 창의 오른쪽 입력칸과 정보 화면
    internal sealed partial class ScenarioWindow
    {
        readonly TextBox nameBox=new(){Dock=DockStyle.Fill,MaxLength=23,AccessibleName="시나리오 이름"},
            descriptionBox=new(){Multiline=true,Dock=DockStyle.Fill,ScrollBars=ScrollBars.Vertical,AccessibleName="시나리오 설명"};
        readonly PictureBox[] heroPictures=new PictureBox[3];
        readonly Button[] heroButtons=new Button[3];
        readonly Panel infoPanel;

        // 창의 배율과 색은 처음 열 때 한 번 정해지므로 모든 표의 입력칸을 미리 만들어 둔다.
        Panel BuildForm(ScenarioTable kind)
        {
            var parts=new List<Control>();
            Control? half=null;
            foreach(var field in ScenarioBook.Fields[kind])
            {
                Control input=field.Choice switch{ScenarioChoice.Number=>NumberInput(field),ScenarioChoice.Officer=>OfficerInput(kind,field),_=>ChoiceInput(field)};
                inputs[(kind,field)]=input;
                var row=SoldierWindow.FieldRow(field.Name,input);
                // 도시는 숫자 칸이 많아 한 줄에 둘씩 놓는다.
                if(kind==ScenarioTable.City && field.Choice==ScenarioChoice.Number)
                {
                    row.Controls[1].Width=46;
                    if(half==null){half=row;continue;}
                    row=Line(half,row);half=null;
                }
                parts.Add(row);
                if(field==ScenarioBook.Owner){var line=new Panel();line.Controls.Add(withOfficers);parts.Add(line);}
            }
            if(kind==ScenarioTable.City)parts.Add(inputs[(kind,Reset)]=ActionButton("추가 도시를 풍운 기본값으로",0,()=>Change(book!.RemoveCity)));
            var form=new Panel{Dock=DockStyle.Fill,AutoScroll=true};
            // 위에서 아래로 쌓으려면 마지막 것부터 넣는다.
            foreach(var part in parts.AsEnumerable().Reverse())
            {
                part.Dock=DockStyle.Top;
                part.Height=FieldHeight;
                form.Controls.Add(part);
            }
            return form;
        }
        static readonly ScenarioField Reset=new("기본값",0,0,0);

        Control NumberInput(ScenarioField field)
        {
            var input=new NumericUpDown{AccessibleName=field.Name,Minimum=field.Min,Maximum=field.Max,ThousandsSeparator=field.Max>9999};
            input.ValueChanged+=(_,_)=>{if(!binding)Change(id=>book!.Set(table,id,field,(int)input.Value));};
            return input;
        }
        Control ChoiceInput(ScenarioField field)
        {
            var input=new WindCombo{DropDownStyle=ComboBoxStyle.DropDownList,AccessibleName=field.Name,MaxDropDownItems=20};
            input.SelectedIndexChanged+=(_,_)=>{
                if(binding || input.SelectedItem is not Choice choice)return;
                Change(id=>{
                    if(field==ScenarioBook.Owner)book!.SetOwner(id,choice.Value,withOfficers.Checked);
                    else if(field==ScenarioBook.Force)book!.SetForce(id,choice.Value);
                    else book!.Set(table,id,field,choice.Value);
                });
            };
            return input;
        }
        Control OfficerInput(ScenarioTable kind,ScenarioField field)
        {
            Button input=null!;
            input=ActionButton("",0,()=>PickOfficer(input,book!.Get(table,Picked.FirstOrDefault(),field),id=>Change(row=>book!.Set(table,row,field,id))));
            if(kind!=ScenarioTable.Item)return input;
            var line=new Panel();
            var none=ActionButton("없음",64,()=>Change(row=>book!.Set(table,row,field,0)));
            none.Dock=DockStyle.Right;input.Dock=DockStyle.Fill;
            line.Controls.AddRange([input,none]);
            line.Tag=input;
            return line;
        }
        void PickOfficer(Control at,int current,Action<int> choose)=>picker.Open(at,new Point(0,at.Height),Font,DeviceDpi/96f,faces,current,id=>{
            if(source.People.ContainsKey(id))choose(id);
            else Warn($"원작 장수 목록에 {id}번이 없습니다.");
        });

        void Change(Action<int> action)
        {
            int[] picked=Picked;
            if(picked.Length==0 || !Try(()=>book!.Edit(()=>{foreach(int id in picked)action(id);}))){BindFields();return;}
            RefreshView();
        }

        void BindFields()
        {
            if(book==null)return;
            Mark();
            int[] picked=Picked;
            fields.Enabled=picked.Length>0;
            if(showInfo || picked.Length==0)
            {
                heading.Text=showInfo?book.Name:"";
                hint.Text=showInfo?InfoHint():"";
                portrait.Image=showInfo && book.Heroes[0]>0?faces.Portrait(book.Heroes[0]):null;
                return;
            }
            int first=picked[0];
            heading.Text=(ScenarioBook.Listed(table)?ScenarioBook.TableNames[table]+" 기록 ":"")+RowName(first)+(picked.Length>1?$" 외 {picked.Length-1}개":ScenarioBook.Listed(table)?"":$"   {first}");
            binding=true;
            foreach(var ((kind,field),input) in inputs)
            {
                if(kind!=table)continue;
                if(field==Reset){input.Enabled=picked.Any(id=>id>ScenarioSource.NativeCities && book.HasRow(table,id));continue;}
                int value=book.Get(table,first,field);
                if(input is NumericUpDown number)
                {
                    // 원본 값이 권장 범위 밖이어도 그대로 보여 준다.
                    number.Minimum=Math.Min(field.Min,value);
                    number.Value=value;
                }
                else if(input is ComboBox combo)
                {
                    Choice[] choices=[..book.Choices(field).Select(c=>new Choice(c.Value,c.Text))];
                    if(!combo.Items.Cast<Choice>().SequenceEqual(choices))
                    {
                        combo.BeginUpdate();
                        combo.Items.Clear();
                        combo.Items.AddRange(choices);
                        combo.EndUpdate();
                    }
                    combo.SelectedIndex=Array.FindIndex(choices,c=>c.Value==value);
                }
                else ((Control)(input.Tag??input)).Text=value==0?"장수 고르기":$"{source.PersonName(value)}   {value}";
            }
            binding=false;
            int face=table switch{ScenarioTable.Officer=>first,ScenarioTable.Force=>book.Lord(first),ScenarioTable.City=>book.Lord(book.Get(table,first,ScenarioBook.Owner)),
                _=>ScenarioBook.Fields[table].FirstOrDefault(f=>f.Choice==ScenarioChoice.Officer) is {} person?book.Get(table,first,person):0};
            portrait.Image=face>0?faces.Portrait(face):null;
            hint.Text=Hint(picked);
        }
        string Hint(int[] picked)
        {
            if(table==ScenarioTable.City && picked.Any(id=>id>ScenarioSource.NativeCities))
                return book!.Fact?"풍운이 더한 도시입니다. 여기서 정한 값은 이 날짜 뒤의 사실 시나리오에도 이어집니다. 풍운 모드가 있어야 적용됩니다."
                    :"풍운이 더한 도시입니다. 풍운 모드가 있어야 적용됩니다.";
            if(!book!.Fact)return "";
            if(ScenarioBook.Listed(table))return "모든 사실 시나리오가 함께 쓰는 기록입니다.";
            var shared=picked.SelectMany(id=>book.Sharing(table,id)).Distinct().OrderBy(e=>e.Date).ToArray();
            return shared.Length==0?"이 시나리오에만 적용됩니다.":$"같은 기록을 쓰는 사실 시나리오 {shared.Length}개도 함께 바뀝니다. {shared[0].Year}년 {shared[0].Month}월 {shared[0].Name}"+(shared.Length>1?" 외":"");
        }

        // 이름, 설명, 고르는 화면의 주요 주인공
        Panel BuildInfo()
        {
            nameBox.TextChanged+=(_,_)=>{if(!binding){book!.Name=nameBox.Text;Mark();}};
            descriptionBox.TextChanged+=(_,_)=>{if(!binding){book!.Description=descriptionBox.Text.Replace("\r\n","\n");Mark();}};
            var heroes=new Control[heroButtons.Length];
            for(int i=0;i<heroes.Length;i++)
            {
                int slot=i;
                heroPictures[i]=new(){SizeMode=PictureBoxSizeMode.Zoom,Dock=DockStyle.Fill};
                heroButtons[i]=ActionButton("",0,()=>PickOfficer(heroButtons[slot],book!.Heroes[slot],id=>{book.Heroes[slot]=id;BindInfo();BindFields();}));
                heroButtons[i].Dock=DockStyle.Bottom;
                heroes[i]=new Panel();
                heroes[i].Controls.AddRange([heroPictures[i],heroButtons[i]]);
            }
            var panel=new TableLayoutPanel{Dock=DockStyle.Fill,ColumnCount=1};
            foreach(var (height,part) in new (int,Control)[]{(30,SoldierWindow.Note("이름")),(38,nameBox),(30,SoldierWindow.Note("설명   ·   {장수}와 [지명]은 게임에서 색이 붙습니다")),
                (190,descriptionBox),(30,SoldierWindow.Note("주요 주인공")),(190,Line(heroes)),(0,new Panel())})
            {
                panel.RowStyles.Add(height==0?new RowStyle(SizeType.Percent,100):new RowStyle(SizeType.Absolute,height));
                part.Dock=DockStyle.Fill;
                panel.Controls.Add(part);
            }
            return panel;
        }
        void BindInfo()
        {
            binding=true;
            nameBox.ReadOnly=descriptionBox.ReadOnly=!book!.Entry.User;
            nameBox.Text=book.Name;
            descriptionBox.Text=book.Description.Replace("\n","\r\n");
            for(int i=0;i<heroButtons.Length;i++)
            {
                int id=book.Heroes[i];
                heroButtons[i].Text=id==0?"장수 고르기":source.PersonName(id);
                heroPictures[i].Image=id>0?faces.Portrait(id):null;
            }
            binding=false;
        }
        string InfoHint()=>book!.Entry.User?"이름은 23자, 설명은 6줄에 한 줄 33자까지입니다.":"원작의 이름과 설명은 바꿀 수 없습니다. 주요 주인공은 바꿀 수 있습니다.";
    }
}
