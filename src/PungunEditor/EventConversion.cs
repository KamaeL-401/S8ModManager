using Wind.Stories;

namespace Wind;

// Conversion always creates a draft. A warning must be shown for every omitted behavior.
internal static class EventConversion
{
    static readonly string[] Skills=["통솔","무력","지력","정치","매력"],Fames=["무명","문명","악명"];
    static readonly string[] Policy=["개발","상업","기술","방어"],Goods=["금","군량","병사"];
    static readonly string[] Tests=["같음","이상","초과","이하","미만"];

    static int Index(string[] fields,string field)=>Array.IndexOf(fields,field)+1;

    internal static OfficialEvent ToOfficial(UserBook book,int stage,List<string> warnings){
        var c=book.Stages[stage];
        var item=new OfficialEvent{Title=c.Title,Memo=c.Summary,
            Direction=new(c.Place,c.Music,c.Cast,c.Hero,c.Actor,c.City,true)};
        if(c.Title.Length>30 || c.Summary.Length>100)
            throw new InvalidDataException("사건 이름은 30자, 설명은 100자 이내로 줄인 후 복사하세요.");

        if(book.Stages.Count>1)warnings.Add($"현재 {stage+1}단계만 복사합니다. 선행 단계와 순서가 해제됩니다.");
        if(c.Hero!=0 || c.City!=0 || c.Time!="언제나")warnings.Add("주인공·도시·주야간 제한은 이전되지 않습니다.");
        if(c.Branch)warnings.Add("선택지와 두 번째 결과가 빠지고 첫 번째 결과만 남습니다.");
        if(c.FameA!=0)warnings.Add($"위명 명성 {c.FameA}점은 지급되지 않습니다.");
        warnings.Add("공식 이벤트는 계절 전환 시 발생하며 달성 결과 문구가 빠집니다. 배경·음악·배치는 풍운 연출 설정에 별도로 보관합니다.");
        int[] count=new int[3];

        void Add(EventLine row){
            int g=row.Group;
            Require(count[g]<5,"공식 형식은 조건·결과·연출이 각각 5개까지입니다. 항목을 줄인 후 다시 시도하세요.");
            row.Validate();
            item.Rows[g][count[g]++]=row;
        }

        if(c.Year!=0 || c.EndYear!=0){
            if((c.Year!=0 && c.Month!=1)||(c.EndYear!=0 && c.EndMonth!=12))
                warnings.Add("시작·종료 조건은 연도만 적용됩니다.");
            Add(new(0,1,c.Year==0?150:c.Year,c.EndYear==0?350:c.EndYear));
        }

        int Officer()=>OfficialSchema.Officer.FromGame(c.Actor);
        foreach(var rule in c.Rules){
            int cmp=Index(Tests,rule.Test);
            bool other=rule.Field.StartsWith("상대 ");
            string name=other?rule.Field[3..]:rule.Field;
            int skill=Index(Skills,name),fame=Index(Fames,name);
            string cityField=rule.Field.StartsWith("도시 ")?rule.Field[3..]:"";
            int policy=Index(Policy,cityField),goods=Index(Goods,cityField);
            bool fixedCity=rule.City is >0 and <=51;
            if(rule.Field=="소지금")Add(new(0,13,cmp,rule.Value));
            else if(skill>0)Add(new(0,other?8:7,other?Officer():1,skill,cmp,rule.Value));
            else if(fame>0)Add(new(0,other?12:11,other?Officer():1,fame,cmp,rule.Value));
            else if(fixedCity && policy>0)Add(new(0,21,rule.City,policy,cmp,rule.Value));
            else if(fixedCity && goods>0)Add(new(0,27,rule.City,goods,cmp,rule.Value));
            else if(fixedCity && cityField=="치안")Add(new(0,24,rule.City,cmp,rule.Value));
            else if(fixedCity && cityField=="지배" && rule.Test=="공백지")Add(new(0,18,rule.City));
            else if(fixedCity && cityField=="지배" && rule.Test=="주인공 세력")Add(new(0,15,2,rule.City));
            else if(fixedCity && cityField=="지배" && rule.Test=="상대 세력")Add(new(0,16,Officer(),rule.City));
            else if(rule.Field=="상대 소속" && rule.Test=="같은 세력")Add(new(0,30,Officer(),1));
            else if(rule.Field=="월" && rule.Test=="같음" && rule.Value%3==1)
                Add(new(0,2,Enumerable.Range(0,4).Select(i=>rule.Value==1+i*3?1:2).ToArray()));
            else warnings.Add($"조건 제외 · {rule.Field} {rule.Key} {rule.Test} {rule.Value}");
        }

        foreach(var effect in c.EffectsA){
            bool other=effect.Target=="상대";
            int mode=effect.Delta>0?2:3,n=Math.Abs(effect.Delta);
            int skill=Index(Skills,effect.Field),fame=Index(Fames,effect.Field);
            if(effect.Target=="주인공" && effect.Field=="소지금")Add(new(1,1,n,mode));
            else if(skill>0)Add(new(1,other?4:2,other?Officer():1,skill,n,mode));
            else if(fame>0)Add(new(1,other?22:20,other?Officer():1,fame,n,mode));
            else if(effect.Target=="체류 도시" && effect.Field=="치안")Add(new(1,34,1,n,mode));
            else if(effect.Target=="체류 도시" && Index(Policy,effect.Field)>0)
            Add(new(1,30,1,Index(Policy,effect.Field),n,mode));
            else if(effect.Target=="체류 도시" && Index(Goods,effect.Field)>0)
            Add(new(1,32,1,Index(Goods,effect.Field),n,mode));
            else warnings.Add($"결과 제외 · {effect.Target} {effect.Field} {effect.Delta}");
        }

        foreach(var (speaker,text) in c.Lines()){
            EventLine row;
            if(UserChapter.IsHero(speaker))row=new(2,2,1);
            else if(UserChapter.IsGuest(speaker)){
                Require(c.Actor!=0,"상대 대사를 공식 형식으로 내보내려면 상대 장수를 지정하세요.");
                row=new(2,4,Officer());
            }else row=new(2,1);
            row.Text=text;
            Add(row);
        }

        if(count[0]==0)warnings.Add("공식 창에서 조건을 하나 이상 추가해야 저장할 수 있습니다.");
        return item;
    }

    internal static UserBook ToWind(OfficialEvent item,List<string> warnings){
        item.Validate();
        var c=new UserChapter{Title=item.Title,Summary=item.Memo,Cast="자동",Branch=false,FameA=0,
            ResultA="사건을 마쳤다."};
        var book=new UserBook{Title=item.Title,Enabled=false,Stages=[c]};
        warnings.Add("발생 우선도와 반복 주기는 이전되지 않습니다. 중복 실행을 막기 위해 ‘게임에 등록’을 끈 초안으로 엽니다.");

        bool UseOfficer(int id){
            if(c.Actor!=0 && c.Actor!=id)return false;
            c.Actor=id;
            return true;
        }

        List<string> lines=[];
        foreach(var row in item.Active(2)){
            int v=row.Values[0];
            string voice="내레이션";
            if(row.Kind==2 && v==1)voice="주인공";
            else if(row.Kind==4 && UseOfficer(OfficialSchema.Officer.ToGame(v)))voice="상대";
            else if(row.Kind!=1)warnings.Add($"내레이션으로 대체 · {row.Spec.Name} ({v})");

            foreach(var line in row.Text.ReplaceLineEndings("\n").Split('\n',StringSplitOptions.RemoveEmptyEntries)){
                Require(line.Length<=100,"풍운 대사는 한 줄 100자까지입니다. 긴 대사를 나눠 주세요.");
                lines.Add($"{voice}> {line}");
            }
        }

        if(lines.Count==0){
            warnings.Add("연출이 없어 임시 내레이션을 넣었습니다. 등록하기 전에 대사를 입력하세요.");
            lines.Add("내레이션> 사건이 일어났다.");
        }

        c.Dialogue=string.Join("\n",lines);
        foreach(var row in item.Active(0)){
            var v=row.Values;
            if(row.Flag!=0){
                warnings.Add($"조건 제외 · {row.Spec.Name} (추가 속성)");
                continue;
            }

            if(row.Kind==1 && c.Year==0){
                c.Year=v[0];
                c.EndYear=v[1];
                continue;
            }

            if(row.Kind==2 && v.Count(x=>x==1)==1){
                c.Rules.Add(new("월","같음",Array.IndexOf(v,1)*3+1));
                continue;
            }

            bool MatchOfficer()=>UseOfficer(OfficialSchema.Officer.ToGame(v[0]));
            if(row.Kind==18){
                c.Rules.Add(new("도시 지배","공백지",City:v[0]));
                continue;
            }

            if(row.Kind==15 && v[0]==2){
                c.Rules.Add(new("도시 지배","주인공 세력",City:v[1]));
                continue;
            }

            if(row.Kind==16 && MatchOfficer()){
                c.Rules.Add(new("도시 지배","상대 세력",City:v[1]));
                continue;
            }

            if(row.Kind==30 && v[1]==1 && MatchOfficer()){
                c.Rules.Add(new("상대 소속","같은 세력"));
                continue;
            }

            string? field=row.Kind switch{
                13=>"소지금",7 when v[0]==1=>Skills[v[1]-1],11 when v[0]==1 && v[1]<=3=>Fames[v[1]-1],
                8 when MatchOfficer()=>"상대 "+Skills[v[1]-1],12 when v[1]<=3 && MatchOfficer()=>"상대 "+Fames[v[1]-1],
                21=>"도시 "+Policy[v[1]-1],24=>"도시 치안",27=>"도시 "+Goods[v[1]-1],_=>null};

            if(field==null){
                warnings.Add($"조건 제외 · {row.Spec.Name}");
                continue;
            }

            int offset=row.Kind switch{13=>0,24=>1,_=>2};
            int cmp=v[offset],value=v[offset+1];
            if(cmp==3){
                cmp=2;
                value++;
            }

            if(cmp==5){
                cmp=4;
                value--;
            }

            c.Rules.Add(new(field,Tests[cmp-1],value,row.Kind is 21 or 24 or 27?v[0]:0));
        }

        foreach(var row in item.Active(1)){
            var v=row.Values;
            int offset=row.Kind switch{1=>0,34=>1,_=>2};
            int mode=v[offset+1],amount=v[offset];
            bool other=row.Kind is 4 or 22;
            string target=row.Kind is 30 or 32 or 34?"체류 도시":other?"상대":"주인공";
            string? field=row.Kind switch{1=>"소지금",2 or 4=>Skills[v[1]-1],20 or 22 when v[1]<=3=>Fames[v[1]-1],
                30=>Policy[v[1]-1],32 when v[1]<=2=>Goods[v[1]-1],34=>"치안",_=>null};

            if(field==null || mode is not (2 or 3) || amount==0 || amount>StoryEffect.Fields(target)[field] ||
                c.EffectsA.Any(e=>e.Target==target && e.Field==field) ||
                (row.Kind!=1 && !other && v[0]!=1) || (other && !UseOfficer(OfficialSchema.Officer.ToGame(v[0])))){
                warnings.Add($"결과 제외 · {row.Spec.Name}");
                continue;
            }

            c.EffectsA.Add(new(target,field,mode==2?amount:-amount));
        }

        c.Place=item.Direction.Place;
        c.Music=item.Direction.Music;
        c.Cast=item.Direction.Cast;
        var speakers=c.Lines().Select(l=>l.Speaker).ToArray();
        var show=UserChapter.Visible(c.Cast,speakers);

        if((!show.Hero && speakers.Any(UserChapter.IsHero)) || (!show.Other && speakers.Any(UserChapter.IsGuest))){
            c.Cast="자동";
            warnings.Add("대사 화자가 가려지는 배치를 자동으로 변경합니다.");
        }

        book.Encode();
        return book;
    }
}
