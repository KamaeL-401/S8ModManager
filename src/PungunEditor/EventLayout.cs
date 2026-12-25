using Wind.Stories;

namespace Wind;

sealed partial class Editor
{
    sealed partial class StoryForm
    {
        static bool IsLead(EventLine row)=>row.Kind==2 && row.Values[0]==1;
        static string Role(EventLine row)=>row.Kind==1?"내레이션":IsLead(row)?"주인공":"상대";

        string EventResults(){
            string result=string.Join("\n",CurrentEvent!.Active(1).Select((row,i)=>Describe(row,i)));
            return result.Length==0?"설정한 결과가 없습니다.":result;
        }

        void RefreshEventPreview(){
            if(CurrentEvent is not {} item)return;

            var lines=item.Active(2).ToArray();
            script=lines.Select(r=>r.Text).ToArray();
            cursor=Math.Max(0,speech.SelectedIndex);
            var row=lines.ElementAtOrDefault(cursor);
            string voice=row==null?"내레이션":Role(row);
            string layout=cast.SelectedItem as string??"자동";
            var other=row!=null && Role(row)=="상대"?row:lines.FirstOrDefault(r=>Role(r)=="상대");
            eventActor=0;
            eventActorName="";

            if(other is {Kind:4 or 5}){
                var f=other.Spec.Fields[0];
                eventActor=f.ToGame(other.Values[0]);
                eventActorName=NamesFor(f)![other.Values[0]-1][4..].Trim();
            }

            heroInfo.Text=HeroName;
            actorInfo.Text=eventActor>0?"대사 지정 · "+eventActorName:actor.Value==0?"기본 예시"
                :data.OfficerLabel((int)actor.Value);
            cityInfo.Text=data.CityLabel((int)city.Value);
            conditionInfo.Text=$"{item.Active(0).Count()} / 5개";
            effectInfo.Text=$"{item.Active(1).Count()} / 5개";
            detail.Text=row==null?"대사 추가를 누르면 내레이션부터 시작합니다."
                :$"{row.Text.Length} / 150자   ·   대사 2줄, 내레이션 8줄까지 표시";
            position.Text=$"{(row==null?0:cursor+1)} / {lines.Length} 줄";

            var show=UserChapter.Visible(layout,lines.Select(Role));
            scene.ShowHero=show.Hero;
            scene.ShowOther=show.Other;
            scene.Narrating=voice=="내레이션";
            scene.LeftSpeaking=voice=="주인공";
            scene.Reverse=UserChapter.Reversed(layout);
            scene.Centered=UserChapter.Centered(layout,voice);

            if(scene.Centered && !scene.Narrating){
                scene.ShowHero=scene.LeftSpeaking;
                scene.ShowOther=!scene.LeftSpeaking;
            }

            scene.EventName=item.Title;
            scene.Speaker=scene.LeftSpeaking?HeroName:other is {Kind:2 or 3}
                ?other.Spec.Fields[0].Display(other.Values[0]):OtherName;
            scene.Caption=StoryColors.Paint(row?.Text??"",150,HeroName,OtherName);
            string conditions=string.Join("\n",item.Active(0).Select((r,i)=>Describe(r,i)));
            PaintSummary((conditions.Length==0?"발생 조건을 추가하세요.":conditions)+"\n\n"+EventResults());
            if(chromeLoaded)DescribeAssets();
            scene.Invalidate();
            delay.Stop();
            delay.Start();
        }

        void NavigateEvent(int delta){
            if(speech.Items.Count==0)return;
            int next=Math.Clamp(cursor+delta,0,speech.Items.Count-1);
            if(next!=speech.SelectedIndex)speech.SelectedIndex=next;
        }

        void EditEventGroup(int group){
            if(CurrentEvent is not {} item)return;

            var rows=item.Rows[group].Select(r=>new EventLine(group,r.Kind,r.Values){Flag=r.Flag}).ToArray();
            string label=Sections[group];

            using var form=new WindWindow{Text=$"{label} 편집  ·  {SelectedEvent}  ·  {item.Title}",Icon=Brand,
                Font=Font,StartPosition=FormStartPosition.CenterParent,Padding=new Padding(18),
                MinimumSize=new Size(700,535),Size=Fit(new Size(860,645),Screen.FromControl(this).WorkingArea.Size)};

            var list=new ListBox{Font=Face(11),Dock=DockStyle.Fill,HorizontalScrollbar=true,IntegralHeight=false};
            var kind=Picker(OfficialSchema.Kinds[group].Select(k=>k.Name));
            kind.Width=260;
            var inputs=new FlowLayoutPanel{Dock=DockStyle.Bottom,FlowDirection=FlowDirection.TopDown,
                WrapContents=false,Height=259,AutoScroll=true,Padding=new Padding(0,8,0,0)};
            var fields=new FlowLayoutPanel[4];
            var names=new Label[4];
            var menus=new ComboBox[4];
            var numbers=new NumericUpDown[4];
            bool binding=false;

            void RefreshEntry(){
                int i=list.SelectedIndex;
                binding=true;
                try{list.Items[i]=Describe(rows[i],i);}finally{binding=false;}
            }

            void LoadEntry(){
                if(binding || list.SelectedIndex<0)return;
                binding=true;

                try{
                    var row=rows[list.SelectedIndex];
                    kind.SelectedIndex=row.Kind;

                    for(int k=0;k<4;k++){
                        fields[k].Visible=k<row.Spec.Fields.Length;
                        if(k>=row.Spec.Fields.Length)continue;

                        var f=row.Spec.Fields[k];
                        var options=f.Labels??NamesFor(f);
                        names[k].Text=f.Label;
                        var menu=menus[k];
                        var num=numbers[k];
                        menu.Visible=options!=null;
                        num.Visible=options==null;

                        if(options!=null){
                            menu.BeginUpdate();
                            try{
                                menu.Items.Clear();
                                menu.Items.AddRange(options);
                                menu.SelectedIndex=row.Values[k]-f.Min;
                            }
                            finally{menu.EndUpdate();}
                        }else{
                            num.Minimum=f.Min;
                            num.Maximum=f.Max;
                            num.Value=row.Values[k];
                            names[k].Text+=$" ({f.Min}~{f.Max})";
                        }
                    }
                }finally{binding=false;}
            }

            void PopulateList(int index){
                binding=true;
                list.Items.Clear();
                for(int i=0;i<5;i++)list.Items.Add(Describe(rows[i],i));
                list.SelectedIndex=index;
                binding=false;
                LoadEntry();
            }

            void Move(int delta){
                int i=list.SelectedIndex,j=i+delta;
                if(j<0 || j>=5 || rows[i].Kind==0 || rows[j].Kind==0)return;

                (rows[i],rows[j])=(rows[j],rows[i]);
                PopulateList(j);
            }

            var typeRow=Line(Hint(label+" 종류"),kind,ActionButton("위로",70,()=>Move(-1)),
                ActionButton("아래로",80,()=>Move(1)),
                ActionButton("행 비우기",108,()=>kind.SelectedIndex=0));
            typeRow.Dock=DockStyle.None;
            inputs.Controls.Add(typeRow);

            for(int k=0;k<4;k++){
                int at=k;
                var menu=menus[k]=Picker([]);
                menu.Width=360;
                var num=numbers[k]=Number(999999);
                num.Width=150;

                var line=fields[k]=Line(names[k]=Hint(""),menu,num);
                line.Dock=DockStyle.None;
                inputs.Controls.Add(line);

                menu.SelectedIndexChanged+=(_,_)=>{
                    if(binding || menu.SelectedIndex<0)return;

                    var row=rows[list.SelectedIndex];
                    row.Values[at]=menu.SelectedIndex+row.Spec.Fields[at].Min;
                    RefreshEntry();
                };

                num.ValueChanged+=(_,_)=>{
                    if(!binding){
                        rows[list.SelectedIndex].Values[at]=(int)num.Value;
                        RefreshEntry();
                    }
                };
            }

            list.SelectedIndexChanged+=(_,_)=>LoadEntry();
            kind.SelectedIndexChanged+=(_,_)=>{
                if(binding || kind.SelectedIndex<0)return;

                int i=list.SelectedIndex;
                if(rows[i].Kind==kind.SelectedIndex)return;

                if(kind.SelectedIndex==0){
                    Array.Copy(rows,i+1,rows,i,4-i);
                    rows[4]=new(group,0);
                }else{
                    if(rows[i].Kind==0)i=Array.FindIndex(rows,r=>r.Kind==0);
                    rows[i]=new(group,kind.SelectedIndex);
                }

                PopulateList(i);
            };

            var buttons=Line(ActionButton(label+" 적용",120,()=>{
                try{
                    foreach(var r in rows)r.Validate();
                    item.Rows[group]=rows;
                    Modified();
                    form.Close();
                }catch(Exception ex){MessageBox.Show(form,ex.Message,label+" 확인");}
            },true),ActionButton("취소",95,form.Close),
            Hint($"＋ 행에서 새 {label}을 선택하세요. 최대 5개까지 저장됩니다."));
            buttons.Dock=DockStyle.Bottom;
            form.Controls.AddRange([list,inputs,buttons]);
            PopulateList(0);
            form.ShowDialog(this);
        }
    }
}
