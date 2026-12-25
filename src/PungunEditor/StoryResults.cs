using Wind.Stories;

namespace Wind;

sealed partial class Editor
{
    sealed partial class StoryForm
    {
        readonly RichTextBox outcome=new(){Dock=DockStyle.Fill,ReadOnly=true,TabStop=false,DetectUrls=false,
            BorderStyle=BorderStyle.None,ScrollBars=RichTextBoxScrollBars.Vertical,Font=Face(11)};
        List<StoryEffect> effectsA=[],effectsB=[];
        readonly Button editA,editB;

        string OutcomeText(bool second){
            var list=second?effectsB:effectsA;
            var points=second?fameB.Value:fameA.Value;
            var heading=branch.Checked?(second?"②  "+choiceB.Text:"①  "+choiceA.Text):"결과";
            var effect=StoryEffect.Summary(list,(int)points,"",500);

            return heading+(effect.Length>0?"\n"+effect:"")+"\n"+(second?resultB.Text:resultA.Text);
        }

        protected override void OnPaletteChanged(){
            if(nativeMode)UpdateScene();
            else RefreshOutcome();
        }

        void RefreshOutcome(){
            editA.Text=$"결과 편집 ({effectsA.Count})";
            editB.Text=$"결과 편집 ({effectsB.Count})";
            PaintSummary(OutcomeText(false)+(branch.Checked?"\n\n"+OutcomeText(true):""));
        }

        void PaintSummary(string text){
            var spans=new List<(int Start,int Length,char Code)>();
            outcome.Text=StoryColors.Plain(StoryColors.Paint(text,3000,HeroName,OtherName),spans);
            outcome.SelectAll();
            outcome.SelectionColor=Ink;

            foreach(var span in spans){
                outcome.Select(span.Start,span.Length);
                outcome.SelectionColor=
                    span.Code switch{'D'=>Shade(0xFF9C95,0xB02A33),'B'=>Teal,_=>Shade(0xFFD788,0x865307)};
            }

            outcome.Select(0,0);
            outcome.ScrollToCaret();
        }

        void EditOutcome(bool second){
            var staged=new List<StoryEffect>(second?effectsB:effectsA);
            using var form=
                new WindWindow{Text=
                    $"결과 편집  ·  {(second?"선택 2":branch.Checked?"선택 1":"단일 결과")}  ·  {name.Text}",
                Icon=Brand,Font=Font,StartPosition=FormStartPosition.CenterParent,Padding=new Padding(20),
                MinimumSize=new Size(680,525),Size=Fit(new Size(810,630),Screen.FromControl(this).WorkingArea.Size)};

            var who=Picker(StoryEffect.Targets);
            var field=Picker([]);
            var amount=Number(100000,-100000);
            amount.Width=114;
            amount.Value=10;

            var text=Box(100);
            text.Text=second?resultB.Text:resultA.Text;
            text.Dock=DockStyle.Top;
            var fame=Number(1000);
            fame.Value=second?fameB.Value:fameA.Value;

            var info=LabelOf("",10,true);
            info.Dock=DockStyle.Bottom;
            info.Height=46;
            info.Name="accent";

            var list=new ListBox{Dock=DockStyle.Fill,IntegralHeight=false,Font=Face(12)};
            var range=Hint("");

            void Limits(){
                if(who.SelectedIndex<0 || field.SelectedIndex<0)return;

                int cap=StoryEffect.Fields(who.Text)[field.Text];
                amount.Minimum=-cap;
                amount.Maximum=cap;
                range.Text=$"±{cap:N0} 이내";
            }

            field.SelectedIndexChanged+=(_,_)=>Limits();
            who.SelectedIndexChanged+=(_,_)=>{
                field.Items.Clear();
                field.Items.AddRange(StoryEffect.Fields(who.Text).Keys.ToArray());
                field.SelectedIndex=0;
            };

            who.SelectedIndex=0;
            list.SelectedIndexChanged+=(_,_)=>{
                if(list.SelectedItem is not StoryEffect effect)return;

                who.SelectedItem=effect.Target;
                field.SelectedItem=effect.Field;
                amount.Value=effect.Delta;
            };

            void Reload(int index){
                list.Items.Clear();
                list.Items.AddRange(staged.ToArray());
                list.SelectedIndex=Math.Min(index,staged.Count-1);
                info.Text=$"효과 {staged.Count} / {StoryEffect.MaxCount}    ·    음수는 차감합니다. 수치가 부족하면 결과 전체를 보류합니다.";
            }

            void Modify(bool replace){
                int index=replace?list.SelectedIndex:staged.Count;
                if(index<0){
                    info.Text="변경할 효과를 선택하세요.";
                    return;
                }

                var item=new StoryEffect(who.Text,field.Text,(int)amount.Value);
                List<StoryEffect> trial=[..staged];
                if(replace)trial[index]=item;
                else trial.Add(item);

                try{StoryEffect.Validate(trial,(int)actor.Value);}
                catch(InvalidDataException ex){
                    info.Text=ex.Message;
                    return;
                }

                staged=trial;
                Reload(index);
            }

            void Delete(){
                int index=list.SelectedIndex;
                if(index>=0){
                    staged.RemoveAt(index);
                    Reload(index);
                }
            }

            void Accept(){
                try{
                    UserBook.Text(text.Text.Trim(),100,"결과 문장");
                    StoryEffect.Validate(staged,(int)actor.Value);
                }catch(InvalidDataException ex){
                    info.Text=ex.Message;
                    return;
                }

                if(second)effectsB=staged;
                else effectsA=staged;
                (second?resultB:resultA).Text=text.Text.Trim();
                (second?fameB:fameA).Value=fame.Value;
                Mark(null,EventArgs.Empty);
                form.DialogResult=DialogResult.OK;
            }

            var caption=LabelOf("결과 문장",12,true);
            caption.Dock=DockStyle.Top;
            caption.Height=38;
            var points=Line(Hint("위명 명성"),fame,Hint("0이면 명성 지급 없음"));
            var details=Line(who,field,amount,range);
            var actions=Line(ActionButton("추가",90,()=>Modify(false)),ActionButton("변경",90,()=>Modify(true)),
                ActionButton("삭제",90,Delete));

            foreach(var panel in new[]{points,details,actions}){
                panel.Dock=DockStyle.Top;
                panel.Padding=new Padding(0,10,0,8);
            }

            var cancel=ActionButton("취소",95,form.Close);
            var buttons=Line(ActionButton("결과 적용",124,Accept,true),cancel);
            buttons.Dock=DockStyle.Bottom;
            buttons.FlowDirection=FlowDirection.RightToLeft;
            form.CancelButton=cancel;
            form.Controls.AddRange([list,info,buttons,actions,details,points,text,caption]);
            Reload(-1);
            form.ShowDialog(this);
        }
    }
}

#if EDITOR_TESTS
sealed partial class Editor
{
    sealed partial class StoryForm
    {
        void TestResults(string output){
            using var timer=new System.Windows.Forms.Timer{Interval=100};
            timer.Tick+=(_,_)=>{
                if(OwnedForms.FirstOrDefault() is not {} form)return;

                timer.Stop();
                var inputs=form.Controls.OfType<FlowLayoutPanel>().SelectMany(p=>p.Controls.Cast<Control>()).ToArray();
                var picks=inputs.OfType<ComboBox>().ToArray();
                void Press(string text)=>inputs.OfType<Button>().Single(b=>b.Text==text).PerformClick();
                var amount=inputs.OfType<NumericUpDown>().Single(n=>n.Minimum<0);
                picks[1].SelectedItem="무력";
                amount.Value=2;
                Press("추가");
                amount.Value=3;
                Press("변경");
                picks[0].SelectedItem="체류 도시";
                picks[1].SelectedItem="치안";
                amount.Value=-5;
                Press("추가");
                Press("추가");
                Require(form.Controls.OfType<ListBox>().Single().Items.Count==2,"duplicate effect");
                Press("삭제");
                picks[0].SelectedItem="체류 도시";
                picks[1].SelectedItem="치안";
                amount.Value=-5;
                Press("추가");
                using var frame=new Bitmap(form.Width,form.Height);
                form.DrawToBitmap(frame,form.ClientRectangle);
                frame.Save(Path.Combine(Path.GetDirectoryName(output)!,"results.png"),
                    System.Drawing.Imaging.ImageFormat.Png);
                Press("결과 적용");
            };

            timer.Start();
            editA.PerformClick();
            Require(effectsA.SequenceEqual(new StoryEffect[]{new("주인공","무력",3),new("체류 도시","치안",-5)}) &&
                effectsB.Count==0,"results editor");
            string plain="유비군의 유비, 명성 +20 치안 -5";
            var spans=new List<(int Start,int Length,char Code)>();
            string mark=StoryColors.Paint(plain,150,"유비");
            Require(StoryColors.Plain(mark,spans)==plain && mark.Contains("^0B유비군^00") &&
                mark.Contains("^0C유비^00") &&
                mark.Contains("^0D-5^00") && StoryColors.Paint(plain,plain.Length+5,"유비")==plain,"keyword budget");

            long a=98,b=10;
            var plan=new StoryChanges();
            plan.Plan(effectsA[0],()=>a,v=>a=v,100);
            plan.Plan(effectsA[1],()=>b,v=>b=v,100);
            Require(!plan.Commit(()=>false,_=>{}) && a==98 && b==10,"rollback");
            Require(plan.Commit(()=>true,_=>{}) && a==100 && b==5 && plan.Report[0].EndsWith("+2"),"capped effects");

            bool rejected=false;
            try{plan.Plan(effectsA[1],()=>2,v=>b=v,100);}catch(InvalidDataException){rejected=true;}
            Require(rejected && b==5,"insufficient amount");
        }
    }
}
#endif
