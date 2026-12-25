using System.Text.Json;
using S8.Titles;
using Wind.Stories;

namespace Wind;

sealed partial class Editor
{
    sealed partial class StoryForm
    {
        readonly Task<(SceneAssets Source,Dictionary<string,Bitmap> Windows)> chrome;
        bool chromeLoaded;
        readonly NumericUpDown endYear=Number(999),endMonth=Number(12,1);
        readonly ComboBox cast=Picker(UserChapter.Casts);
        readonly Label ruleInfo=Hint("");
        List<StoryRule> rules=[];

        void SetVoice(string speaker){
            int row=dialogue.GetLineFromCharIndex(dialogue.SelectionStart);
            int start=dialogue.GetFirstCharIndexFromLine(row);
            if(start<0)start=dialogue.TextLength;
            var text=dialogue.Lines.ElementAtOrDefault(row)??"";
            int end=text.IndexOf('>');
            int prefix=end>=0 ? text.Length-text[(end+1)..].TrimStart().Length : 0;
            dialogue.Select(start,prefix);
            dialogue.SelectedText=speaker+"> ";
            dialogue.Focus();
            ReadCursor();
        }

        void UpdateRules(){
            ruleInfo.Text=rules.Count==0?"추가 조건 없음":
                rules.Count==1?RuleLabel(rules[0]):$"{RuleLabel(rules[0])} 외 {rules.Count-1}개 · 모두 충족";
        }

        sealed record Option(string Key,string Name){
            public override string ToString()=>Name;
        }

        readonly Dictionary<string,List<Option>> choices=[];

        List<Option> Choices(string field){
            if(choices.TryGetValue(field,out var prior))return prior;

            List<Option> items=[];
            if(field=="도시 목록"){
                items.Add(new("0","현재 체류지"));
                for(int n=1;n<=67;n++)items.Add(new(n.ToString(),$"{n:D2}  {data.CityLabel(n)}"));
            }else if(StoryRule.IsSkill(field)){
                foreach(var skill in StoryRule.Skills)items.Add(new(skill,skill));
            }else if(field is "재고" or "연구 상태"){
                foreach(var scheme in StoryRule.SchemeNames)items.Add(new(scheme,scheme));
            }else if(field=="위명"){
                foreach(var branch in TitleLineages.All)
                    foreach(var rank in branch.Titles)
                        items.Add(new(rank.Name,$"{branch.Name} · {TitleLineages.DisplayName(rank.Name)}"));
            }else if(field=="선행 연의전"){
                for(int i=1;i<=UserBook.Slots;i++){
                    var path=UserBook.FileAt(root,i);
                    if(i==slot || !File.Exists(path))continue;

                    try{
                        var priorBook=UserBook.Read(path,out _);
                        if(priorBook.Id==book.Id || !priorBook.Enabled)continue;
                        for(int j=0;j<priorBook.Stages.Count;j++)
                            items.Add(new(priorBook.Key(j),
                                $"{StorySlot(i)} · {priorBook.Title} · {j+1}장 {priorBook.Stages[j].Title}"));
                    }catch(Exception ex) when(ex is IOException or JsonException or InvalidDataException
                        or UnauthorizedAccessException){
                        continue;
                    }
                }
            }else if(field is "기법" or "보주" or "도시 시설 단계"){
                try{
                    var file=field switch{"보주"=>"jewel_definitions.json",
                        "도시 시설 단계"=>"technique-facilities.json",
                        _=>"technique-balance.json"};

                    using var json=JsonDocument.Parse(File.ReadAllBytes(Path.Combine(data.Mod,"assets","data",file)));
                    if(field=="도시 시설 단계"){
                        foreach(var entry in json.RootElement.GetProperty("facilities").EnumerateArray()){
                            var line=entry.GetProperty("line").GetString()!;
                            if(!items.Any(x=>x.Key==line))items.Add(new(line,line));
                        }
                    }else if(field=="보주"){
                        foreach(var entry in json.RootElement.EnumerateArray()){
                            string id=entry.GetProperty("id").GetUInt16().ToString();
                            items.Add(new(id,id+" · "+entry.GetProperty("name").GetString()));
                        }
                    }else{
                        foreach(var entry in json.RootElement.GetProperty("techniques").EnumerateObject())
                            items.Add(new(entry.Name,
                                entry.Value.TryGetProperty("name",out var title)?title.GetString()??entry.Name
                                :entry.Name));
                    }
                }catch(Exception ex) when(ex is not OutOfMemoryException){items.Clear();}
            }

            return choices[field]=items;
        }

        string RuleLabel(StoryRule rule){
            string? item=StoryRule.UsesKey(rule.Field)
                ?Choices(rule.Field).Find(x=>x.Key==rule.Key)?.Name??"목록에 없는 항목":null;
            return rule.Describe(rule.City==0?null:data.CityLabel(rule.City),item);
        }

        void EditRules(){
            choices.Remove("선행 연의전");
            using var form=new WindWindow{Text="사건 조건 · "+name.Text,Font=Font,Icon=Brand,BackColor=Soft,
                StartPosition=FormStartPosition.CenterParent,
                Size=Fit(new Size(815,610),Screen.FromControl(this).WorkingArea.Size),
                MinimumSize=new Size(640,475),Padding=new Padding(15)};

            var help=LabelOf("",12,true);
            help.Dock=DockStyle.Top;
            help.Height=42;
            var group=Picker(StoryRule.Groups.Keys);
            group.Width=144;
            group.Name="group";

            var options=Picker([]);
            options.Width=192;
            options.Name="field";
            var town=Picker([]);
            town.Name="town";
            town.Width=155;
            town.Items.AddRange(Choices("도시 목록").ToArray());

            var target=Picker([]);
            target.Width=322;
            target.DropDownWidth=490;
            target.Name="target";

            var test=Picker([]);
            test.Width=176;
            test.Name="test";
            var number=Number(9999999);
            number.Width=144;

            var list=new ListBox{Dock=DockStyle.Fill,IntegralHeight=false,HorizontalScrollbar=true,
                BorderStyle=BorderStyle.FixedSingle,Font=Face(12)};
            var hint=LabelOf("",10);
            hint.Dock=DockStyle.Top;
            hint.Height=56;

            var copy=rules.ToList();
            void RefreshList(){
                help.Text=$"발생 조건   {copy.Count} / {StoryRule.Limit}     ·     등록한 조건을 모두 충족해야 합니다.";
                list.Items.Clear();
                foreach(var rule in copy)list.Items.Add(RuleLabel(rule));
            }

            void ChangeField(){
                if(options.SelectedIndex<0)return;

                string field=options.Text;
                bool numeric=StoryRule.Numbers.TryGetValue(field,out var range);
                test.Items.Clear();
                test.Items.AddRange(numeric?StoryRule.Operators:StoryRule.States[field]);
                test.SelectedIndex=0;
                number.Visible=numeric;
                number.Minimum=numeric?range.Min:0;
                number.Maximum=numeric?range.Max:0;
                number.Value=Math.Max(0,number.Minimum);
                target.Items.Clear();
                town.Visible=StoryRule.IsCity(field);
                town.SelectedIndex=0;

                bool keyed=StoryRule.UsesKey(field);
                target.Visible=keyed;
                if(keyed){
                    target.Items.AddRange(Choices(field).ToArray());
                    if(target.Items.Count>0)target.SelectedIndex=0;
                }

                hint.Text=field switch {
                    "선행 연의전"=>"다른 각본의 완료 기록을 확인합니다. 먼저 다른 각본을 저장하고 게임 등록을 켜세요.",
                    _ when keyed && target.Items.Count==0=>"선택할 대상이 없습니다. 모드 자료를 확인하세요.",
                    "상대 친밀도" or "상대 친밀 단계"=>
                        "주인공이 상대에게 느끼는 친밀도입니다. 지기 1 · 호의 15 · 신뢰 45 · 경애 100",
                    "상대의 친밀도"=>"상대가 주인공에게 느끼는 친밀도입니다.",
                    "충성" or "상대 충성"=>"군주와 소속 없는 장수의 충성은 0으로 조회됩니다.",
                    "계절" or "평정월"=>
                        "1~3월 봄 · 4~6월 여름 · 7~9월 가을 · 10~12월 겨울. 정규 평정월은 1·4·7·10월입니다.",
                    "도시 시설 단계"=>"시설 계열을 고르세요. 기존 시설은 기본 1단계, 미건설 특수 시설은 0단계입니다.",
                    "적용 중인 효과 수"=>"주인공 세력에 적용 중인 기간제 비책의 수입니다.",
                    "발동 중인 효과 수"=>"주인공 세력이 사용한 기간제 비책 중 아직 유효한 수입니다.",
                    "소비 명성"=>"위명 개방에 쓴 누적 명성입니다. 기록을 시작하기 이전의 소비는 포함되지 않습니다.",
                    "장착 위명 단계"=>"첫 위명은 1단계, 마지막 위명은 4단계입니다.",
                    "완료 연의전 수"=>"풍운에서 주인공별로 완료 기록을 남긴 사건과 단계만 집계합니다.",
                    _ when StoryRule.IsCity(field)=>
                        "현재 체류지 또는 지정 도시를 고르세요. 달성률은 상한 대비 현재 수치의 백분율입니다.",
                    _ when numeric=>$"{field}   ·   입력 범위 {range.Min:N0} ~ {range.Max:N0}",
                    _ when group.Text=="세력 기법"=>"주인공이 속한 세력의 풍운 기법을 확인합니다.",
                    _=>"장수 조건은 해당 장수를 지정한 뒤 추가하세요. 조건을 바꿀 때는 목록에서 선택하고 변경을 누르세요."
                };
            }

            void ApplyRule(bool replace){
                int i=list.SelectedIndex;
                if(replace && i<0){
                    hint.Text="바꿀 조건을 먼저 선택하세요.";
                    return;
                }

                var next=copy.ToList();
                var pick=target.SelectedItem as Option;
                string field=options.Text;
                if(StoryRule.UsesKey(field) && pick==null){
                    hint.Text="대상을 선택하세요.";
                    return;
                }

                var rule=new StoryRule(field,test.Text,(int)number.Value,
                    StoryRule.IsCity(field)?town.SelectedIndex:0,StoryRule.UsesKey(field)?pick!.Key:"");
                if(replace)next[i]=rule;
                else next.Add(rule);

                try{StoryRule.Validate(next,(int)actor.Value);}
                catch(InvalidDataException ex){
                    hint.Text=ex.Message;
                    return;
                }

                copy=next;
                RefreshList();
                list.SelectedIndex=replace?i:copy.Count-1;
            }

            options.SelectedIndexChanged+=(_,_)=>ChangeField();
            group.SelectedIndexChanged+=(_,_)=>{
                options.Items.Clear();
                options.Items.AddRange(StoryRule.Groups[group.Text].ToArray());
                options.SelectedIndex=0;
            };

            group.SelectedIndex=0;
            list.SelectedIndexChanged+=(_,_)=>{
                if(list.SelectedIndex<0)return;

                var rule=copy[list.SelectedIndex];
                group.SelectedItem=StoryRule.Groups.First(x=>x.Value.Contains(rule.Field)).Key;
                options.SelectedItem=rule.Field;
                test.SelectedItem=rule.Test;
                number.Value=rule.Value;
                town.SelectedIndex=rule.City;

                string key=rule.Key;
                target.SelectedItem=target.Items.OfType<Option>().FirstOrDefault(x=>x.Key==key);
            };

            var filters=Line(group,options,target);
            filters.Dock=DockStyle.Top;
            var top=Line(town,number,test,ActionButton("추가",85,()=>ApplyRule(false),true),
                ActionButton("변경",85,()=>ApplyRule(true)));
            top.Dock=DockStyle.Top;

            var cancel=ActionButton("취소",90,form.Close);
            form.CancelButton=cancel;
            var bottom=Line(ActionButton("선택 삭제",110,()=>{
                if(list.SelectedIndex>=0){
                    copy.RemoveAt(list.SelectedIndex);
                    RefreshList();
                }
            }),ActionButton("조건 적용",106,()=>{
                rules=copy;
                UpdateRules();
                Mark(null,EventArgs.Empty);
                form.Close();
            },true),cancel);
            bottom.Dock=DockStyle.Bottom;
            bottom.Padding=new Padding(0,10,0,0);
            RefreshList();
            form.Controls.AddRange([list,hint,top,filters,help,bottom]);
            form.ShowDialog(this);
        }
    }
}
