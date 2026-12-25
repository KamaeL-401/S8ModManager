using S8.Titles;
using S8.Scripting;
using System.Text.Json;
using System.Text.Json.Serialization;
using System.Text.Encodings.Web;
using System.Text.Unicode;

namespace Wind.Stories;

internal sealed class UserBook
{
    internal const int Slots = 40, MaxStages = 4;
    internal static readonly string[] Kinds = ["역사","교류","의뢰","목표","고유","지도","종극"];
    internal static readonly string[] Times = ["언제나","주간","야간"];

    static IEnumerable<T> Assets<T>() =>
        typeof(T).GetProperties(System.Reflection.BindingFlags.Static | System.Reflection.BindingFlags.Public)
        .Where(p => p.PropertyType == typeof(T)).Select(p => (T)p.GetValue(null)!);
    internal static readonly Dictionary<string,ChronicleBackground> Places = Assets<ChronicleBackground>()
        .OrderBy(b=>b.Texture).ToDictionary(b=>b.Name);
    internal static readonly Dictionary<string,ChronicleMusic> Music = Assets<ChronicleMusic>()
        .ToDictionary(m=>m.Source.Split('·')[0].Trim());

    static readonly JsonSerializerOptions Json = new()
    {
        WriteIndented=true, MaxDepth=8, UnmappedMemberHandling=JsonUnmappedMemberHandling.Disallow,
        Encoder=JavaScriptEncoder.Create(UnicodeRanges.BasicLatin,UnicodeRanges.HangulSyllables,
            UnicodeRanges.CjkUnifiedIdeographs)
    };

    [JsonRequired] public int Version { get; set; } = 1;
    [JsonRequired] public Guid Id { get; set; } = Guid.NewGuid();
    [JsonRequired] public string Title { get; set; } = "길 위의 인연";
    [JsonRequired] public string Kind { get; set; } = "교류";
    [JsonRequired] public bool Enabled { get; set; } = true;
    [JsonRequired] public List<UserChapter> Stages { get; set; } = [new(){Cast="자동"}];

    internal string Key(int i) => $"user.{Id:N}.{i}";

    internal static string FileAt(string mod, int slot)
    {
        if(slot is <1 or >Slots) throw new ArgumentOutOfRangeException(nameof(slot));
        return Path.Combine(mod,"user-chronicles",$"{slot:D2}.json");
    }

    internal static UserBook Read(string path, out byte[] original)
    {
        using var input=File.OpenRead(path);
        if(input.Length is <2 or >65536) throw new InvalidDataException("각본 파일 크기가 잘못되었습니다.");

        original=new byte[input.Length];
        input.ReadExactly(original);
        var book=JsonSerializer.Deserialize<UserBook>(original,Json) ??
            throw new InvalidDataException("빈 각본입니다.");
        book.Validate();

        return book;
    }

    internal byte[] Encode()
    {
        Validate();
        var bytes=JsonSerializer.SerializeToUtf8Bytes(this,Json);
        Check(bytes.Length<=65536,"각본 파일 크기는 64KB까지입니다.");

        return bytes;
    }

    internal static void Check(bool ok,string message)
    {
        if(!ok) throw new InvalidDataException(message);
    }

    internal static void Text(string? s,int max,string label,bool optional=false)
    {
        Check(s!=null && (optional || !string.IsNullOrWhiteSpace(s)) && s.Length<=max &&
            !s.Any(c=>char.IsControl(c) || char.IsSurrogate(c) || "<>{}".Contains(c)),
            $"{label} 입력을 확인하세요. 최대 {max}자이며 제어 문자, 태그, 중괄호는 쓸 수 없습니다.");
    }

    void Validate()
    {
        Check(Version==1 && Id!=Guid.Empty && Kinds.Contains(Kind),"각본 버전, 고유 번호, 분류를 확인하세요.");
        Text(Title,32,"연의전 이름");
        if(Stages is not { Count: >=1 and <=MaxStages })
            throw new InvalidDataException("사건은 1~4개까지 등록할 수 있습니다.");

        for(int i=0;i<Stages.Count;i++)
        {
            if(Stages[i] is null) throw new InvalidDataException("빈 사건입니다.");
            try {
                Stages[i].Validate();
                Check(!Stages[i].Rules.Any(r=>r.Field=="선행 연의전" && r.Key.StartsWith($"user.{Id:N}.")),
                    "이 각본의 앞 단계는 자동으로 확인합니다. 선행 연의전은 다른 각본을 선택하세요.");
            }
            catch(InvalidDataException ex){ throw new InvalidDataException($"{i+1}단계 · {ex.Message}",ex); }
        }
    }
}

internal sealed class UserChapter
{
    [JsonRequired] public string Title {get;set;}="낯선 손님";
    public string Summary {get;set;}="주점에서 길을 묻는 손님을 만났다.";
    public int Year {get;set;}
    public int Month {get;set;}=1;
    public int EndYear {get;set;}
    public int EndMonth {get;set;}=12;
    public List<StoryRule> Rules {get;set;}=[];
    public string Cast {get;set;}="두 사람";
    public int Hero {get;set;}
    public int City {get;set;}
    public int Actor {get;set;}
    public string Time {get;set;}="언제나";
    public string Place {get;set;}="주점";
    public string Music {get;set;}="수경의 가르침";
    [JsonRequired] public string Dialogue {get;set;}=
        "상대> 성문으로 가려면 어디로 가야 합니까?\n주인공> 마침 나도 그쪽으로 가던 참이오.";
    public bool Branch {get;set;}=true;
    public string Question {get;set;}="어떻게 하시겠습니까?";
    public string ChoiceA {get;set;}="함께 간다";
    public string ChoiceB {get;set;}="길을 알려 준다";
    [JsonRequired] public string ResultA {get;set;}="손님과 동행하며 세상 돌아가는 이야기를 들었다.";
    public string ResultB {get;set;}="손님은 고맙다는 인사를 남기고 떠났다.";
    public List<StoryEffect> EffectsA {get;set;}=[];
    public List<StoryEffect> EffectsB {get;set;}=[];

    internal string Outcome(bool second,int limit=110)=>
        second?StoryEffect.Summary(EffectsB,FameB,ResultB,limit):StoryEffect.Summary(EffectsA,FameA,ResultA,limit);
    public int FameA {get;set;}=10;
    public int FameB {get;set;}
    internal static readonly string[] Casts=
        ["자동","두 사람","두 사람 좌우 반전","주인공만","상대만","주인공 중앙","상대 중앙","화자만 중앙",
            "주인공 오른쪽","상대 왼쪽","인물 없음"];

    internal static string Speaker(string token)=>token.Trim() switch {
        "나레이션" or "설명" or "내레이션" => "내레이션",var other=>other
    };

    internal static bool Centered(string cast,string voice)=>voice.EndsWith("(중앙)",StringComparison.Ordinal) ||
        cast is "주인공 중앙" or "상대 중앙" or "화자만 중앙";
    internal static bool Reversed(string cast)=>cast is "두 사람 좌우 반전" or "주인공 오른쪽" or "상대 왼쪽";
    internal static bool IsHero(string voice)=>voice is "주인공" or "주인공(중앙)";
    internal static bool IsGuest(string voice)=>voice is "상대" or "상대(중앙)";

    internal static (bool Hero,bool Other) Visible(string cast,IEnumerable<string> speakers)=>cast switch {
        "자동" => (speakers.Any(IsHero),speakers.Any(IsGuest)),
        "화자만 중앙" => (speakers.Any(IsHero),speakers.Any(IsGuest)),
        "두 사람" or "두 사람 좌우 반전" => (true,true),
        "주인공만" or "주인공 중앙" or "주인공 오른쪽" => (true,false),
        "상대만" or "상대 중앙" or "상대 왼쪽" => (false,true),_ => (false,false)
    };

    internal IEnumerable<(string Speaker,string Text)> Lines()
    {
        var lines=Dialogue?.ReplaceLineEndings("\n")
            .Split('\n',StringSplitOptions.TrimEntries|StringSplitOptions.RemoveEmptyEntries) ?? [];
        UserBook.Check(lines.Length is >=1 and <=10,"대사는 1~10줄 입력하세요.");

        foreach(var line in lines)
        {
            var parts=line.Split('>',2,StringSplitOptions.TrimEntries);
            var speaker=Speaker(parts[0]);
            UserBook.Check(parts.Length==2 && (IsHero(speaker) || IsGuest(speaker) || speaker=="내레이션"),
                "각 줄을 주인공>, 상대> 또는 내레이션> 으로 시작하세요.");
            UserBook.Text(parts[1],100,"대사");
            yield return (speaker,parts[1]);
        }
    }

    internal void Validate()
    {
        UserBook.Text(Title,32,"사건 이름");
        UserBook.Text(Summary,150,"설명",true);
        UserBook.Check(Year is >=0 and <=999 && Month is >=1 and <=12 && City is >=0 and <=67 &&
            Hero is >=0 and <=5199 && Actor is >=0 and <=5199 && (Actor==0 || Actor!=Hero),
            "개시일, 도시 또는 장수 번호를 확인하세요.");
        UserBook.Check(UserBook.Times.Contains(Time) && Place!=null && UserBook.Places.ContainsKey(Place) &&
            Music!=null && UserBook.Music.ContainsKey(Music),"시간대, 배경 또는 음악이 잘못되었습니다.");
        UserBook.Check(Dialogue?.Length<=1500,"전체 대사는 1,500자까지 입력하세요.");
        UserBook.Check(Casts.Contains(Cast),"인물 표시 방식을 확인하세요.");

        var speakers=Lines().Select(line=>line.Speaker).ToArray();
        var show=Visible(Cast,speakers);
        UserBook.Check((show.Hero || !speakers.Any(IsHero)) && (show.Other || !speakers.Any(IsGuest)),
            "숨긴 인물에게 대사가 있습니다. 인물 표시를 자동으로 바꾸거나 대사를 수정하세요.");
        UserBook.Check(EndYear is >=0 and <=999 && EndMonth is >=1 and <=12 &&
            (EndYear==0 || Year==0 || EndYear*12+EndMonth>=Year*12+Month),
            "종료 연월이 시작 연월보다 빠르거나 범위를 벗어났습니다.");
        StoryRule.Validate(Rules,Actor);
        StoryEffect.Validate(EffectsA,Actor);
        StoryEffect.Validate(EffectsB,Branch?Actor:1);
        UserBook.Check(FameA is >=0 and <=1000 && FameB is >=0 and <=1000,"명성은 0~1,000점까지 지급할 수 있습니다.");
        UserBook.Text(Question,40,"선택 질문",!Branch);
        UserBook.Text(ChoiceA,18,"선택 1",!Branch);
        UserBook.Text(ChoiceB,18,"선택 2",!Branch);
        UserBook.Check(!Branch || ChoiceA.Trim()!=ChoiceB.Trim(),"두 선택지의 이름을 다르게 입력하세요.");
        UserBook.Text(ResultA,100,"결과 1");
        UserBook.Text(ResultB,100,"결과 2",!Branch);
    }
}

internal sealed record StoryRule(string Field,string Test,int Value=0,int City=0,string Key="")
{
    internal const int Limit=24; // The native list accepts 32 conditions including up to 8 built-in rows.
    // Names are resolved against TitleMod.Schemes before reading any stock.
    internal static readonly string[] SchemeNames=
        ["이간", "내부 단속", "봉인", "수탈", "오합", "구재", "점량", "봉인 방책", "수탈 방책", "오합 방책", "절도",
            "절도 방책", "용중", "고무", "치유", "독천", "독천 방책", "연환", "무책"];
    internal static readonly string[] Skills=[
        "경작","상재","축성","경비","발명","천성","교섭","허보","공작","화술","열변","귀모",
        "보장","기장","궁장","수군","조기","신산","원호","파성","행군","여력","과감","위풍"];
    internal static readonly string[] Roles=["군주","도독","태수","군사","일반","두령","동지","재야"];
    internal static readonly string[] Stages=["혐오","무시","미지","지기","호의","신뢰","경애"];
    internal static readonly string[] Operators=["이상","이하","같음"];

    internal static readonly Dictionary<string,(int Min,int Max)> Numbers=new();
    internal static readonly Dictionary<string,string[]> States=new();
    internal static readonly Dictionary<string,List<string>> Groups=new();

    static StoryRule()
    {
        void Number(string group,string field,int max,int min=0){
            Numbers.Add(field,(min,max));
            Add(group,field);
        }

        void Cases(string group,string field,params string[] values){
            States.Add(field,values);
            Add(group,field);
        }

        void Add(string group,string field){
            if(!Groups.TryGetValue(group,out var fields))Groups[group]=fields=[];
            fields.Add(field);
        }

        foreach(var prefix in new[]{"","상대 "}){
            string group=prefix==""?"주인공":"상대 장수";
            foreach(var field in new[]{"무명","문명","악명"})Number(group,prefix+field,99999);
            Number(group,prefix+"소지금",9999999);
            foreach(var field in new[]{"통솔","무력","지력","정치","매력"})Number(group,prefix+field,255);
            Number(group,prefix+"충성",100);
            Number(group,prefix+"행동력",255);
            Number(group,prefix+"전략P",15);
            Number(group,prefix+"배우자 수",3);
            Number(group,prefix+"의형제 수",3);
            Number(group,prefix+"특기 합계",72);
            Number(group,prefix+"특기 등급",3);
            Cases(group,prefix+"성별","남성","여성");
            Cases(group,prefix+"신분",Roles);
            Cases(group,prefix+"혼인","미혼","기혼","혼인 자리 있음","혼인 자리 없음");
            Cases(group,prefix+"작위","황제","왕");
        }

        Number("주인공","특권",255);
        Number("주인공","상주 잔여",4);
        Cases("주인공","주인공 소속","재야","세력 소속","군주");
        Number("두 사람","상대 친밀도",100,-30);
        Number("두 사람","상대의 친밀도",100,-30);
        Cases("두 사람","상대 친밀 단계",Stages);
        Cases("두 사람","상대 소속","같은 세력","다른 세력","재야");
        Cases("두 사람","상대 위치","같은 도시","다른 도시");
        Cases("두 사람","상대 관계","배우자","의형제","원수","해당 관계 없음");
        Cases("두 사람","상대 성별 비교","동성","이성");
        Cases("두 사람","상대 군신 관계","상대가 내 군주","내가 상대의 군주");
        foreach(var stat in new[]{"통솔","무력","지력","정치","매력"})
            Cases("두 사람","상대 "+stat+" 비교","주인공 우위","동일","상대 우위");
        Number("시기","월",12,1);
        Cases("시기","계절","봄","여름","가을","겨울");
        Cases("시기","평정월","정규 평정월","그 외");
        foreach(var field in new[]{"금","군량","병사","병역인구","개발","상업","기술","방어","치안","개발 상한",
            "상업 상한","기술 상한","방어 상한","병사 상한"})
            Number("도시","도시 "+field,field=="치안"?100:field=="병역인구"?3000000:9999999);
        foreach(var field in new[]{"개발","상업","기술","방어","병사"})
            Number("도시","도시 "+field+" 달성률",100);
        Number("도시","도시 시설 단계",3);
        Cases("도시","도시 건설","공사 중","대기 중");
        Cases("도시","도시 지배","공백지","점령지","주인공 세력","타 세력","상대 세력");
        Cases("도시","도시 태수","주인공","상대","태수 있음","태수 없음");
        Cases("도시","도시 군단장","주인공","상대");
        Cases("도시","도시 군주","주인공","상대");
        Cases("도시","도시 체류","주인공 있음","주인공 없음","상대 있음","상대 없음");
        foreach(var field in new[]{"보유 명성","소비 명성","비책 경험","완료 연의전 수"})Number("풍운",field,9999999);
        Number("풍운","사병 수",65535);
        Number("풍운","사병 훈련도",100);
        Number("풍운","출진 사병 수",65535);
        Number("풍운","개방 위명 수",TitleLineages.All.Sum(x=>x.Titles.Length));
        Number("풍운","장착 위명 단계",4,1);
        Number("풍운","개방 보주 수",272);
        Number("풍운","주인공 전투단 단계",3);
        Cases("풍운","장착 위명 계통",TitleLineages.All.Select(x=>TitleLineages.DisplayName(x.Name)).ToArray());
        Cases("풍운","위명","개방","미개방","장착");
        Cases("풍운","보주","개방","미개방");
        Cases("풍운","선행 연의전","완료");
        Number("비책·방책","재고",999);
        Cases("비책·방책","연구 상태","습득","미습득");
        Number("비책·방책","습득 수",SchemeNames.Length);
        Number("비책·방책","적용 중인 효과 수",9999);
        Number("비책·방책","발동 중인 효과 수",9999);
        Number("세력 기법","기법 개발서",9999999);
        Number("세력 기법","기법 점수",9999999);
        Number("세력 기법","개방 기법 수",9999);
        Cases("세력 기법","기법","개방","미개방");
    }

    internal static bool IsCity(string field)=>field.StartsWith("도시 ",StringComparison.Ordinal);
    internal static bool IsSkill(string field)=>field is "특기 등급" or "상대 특기 등급";
    internal static bool UsesKey(string field)=>
        IsSkill(field) || field is "도시 시설 단계" or "재고" or "연구 상태" or "위명" or "보주" or "기법"
        or "선행 연의전";
    internal bool NeedsActor=>Field.StartsWith("상대",StringComparison.Ordinal) ||
        IsCity(Field) && Test.StartsWith("상대",StringComparison.Ordinal);

    internal string Describe(string? cityName=null,string? item=null){
        string field=IsCity(Field)?(City==0?"체류지":cityName??$"도시 {City}")+" "+Field[3..]:Field;
        if(Key.Length>0)field+=" "+(item??Key);
        return Numbers.ContainsKey(Field)?$"{field} {Value}{(Field.EndsWith("달성률")?"%":"")} {Test}"
            :$"{field} · {Test}";
    }

    internal string Label=>Describe();
    internal bool Meets(long n)=>Test switch{"이상"=>n>=Value,"이하"=>n<=Value,"같음"=>n==Value,_=>false};

    internal static void Validate(List<StoryRule>? rules,int actor)
    {
        if(rules==null || rules.Count>Limit)
            throw new InvalidDataException($"추가 조건은 {Limit}개까지 설정할 수 있습니다.");

        Dictionary<(string,int,string),(int Min,int Max)> bounds=[];
        HashSet<(string,int,string,string)> seen=[];

        foreach(var rule in rules){
            if(rule==null || string.IsNullOrWhiteSpace(rule.Field) || string.IsNullOrEmpty(rule.Test) || rule.Key==null)
                throw new InvalidDataException("빈 조건입니다.");

            var (field,test,value,city,key)=rule;
            UserBook.Check(!rule.NeedsActor || actor>0,"상대 조건을 사용하려면 상대 장수를 지정하세요.");
            UserBook.Check(city>=0 && city<=(IsCity(field)?67:0),"조건 도시를 확인하세요.");
            UserBook.Check(field switch{
                "재고" or "연구 상태"=>SchemeNames.Contains(key),
                "도시 시설 단계"=>key.Length is >0 and <=24 && key.All(c=>char.IsLetterOrDigit(c) || c==' '),
                "보주"=>ushort.TryParse(key,out var id) && id>0 && key==id.ToString(),
                "위명"=>TitleLineages.All.Any(x=>x.Titles.Any(y=>y.Name==key)),
                "기법"=>key.Length is >0 and <=80 && key.All(c=>char.IsAsciiLetterOrDigit(c) || c is '_' or '-'),
                "선행 연의전"=>key.Length==39 && key.StartsWith("user.",StringComparison.Ordinal) &&
                    Guid.TryParseExact(key[5..37],"N",out _) && key[37]=='.' && key[38] is >= '0' and <= '3',
                _=>IsSkill(field)?Skills.Contains(key):key==""
            },"조건의 대상 항목을 확인하세요.");

            if(Numbers.TryGetValue(field,out var limits)){
                var target=(field,city,key);
                var range=bounds.GetValueOrDefault(target,limits);
                UserBook.Check(Operators.Contains(test) && value>=range.Min && value<=range.Max &&
                    seen.Add((field,city,key,test)),
                    $"{field} 조건의 범위가 맞지 않거나 중복입니다.");
                bounds[target]=(test=="이하"?range.Min:value,test=="이상"?range.Max:value);
            }else{
                UserBook.Check(States.TryGetValue(field,out var cases) && cases.Contains(test) &&
                    seen.Add((field,city,field=="위명" && test=="장착"?"":key,"")) && value==0,
                    $"{field} 조건이 잘못되었거나 중복입니다.");
            }
        }

        bool Has(string f,string v)=>rules.Any(r=>r.Field==f && r.Test==v);
        UserBook.Check(!Has("주인공 소속","재야") || !rules.Any(r=>r.Field=="상대 소속" && r.Test!="재야" ||
            r.Field=="신분" && r.Test!="재야" || r.Field=="상대 군신 관계" || Groups["세력 기법"].Contains(r.Field) ||
            Groups["비책·방책"].Contains(r.Field)),
            "재야 주인공은 소속 세력이 필요한 조건을 사용할 수 없습니다.");
        UserBook.Check(!rules.Any(r=>
            r.Field=="위명" && r.Test=="장착" && rules.Any(x=>x.Field=="위명" && x.Key==r.Key && x.Test=="미개방")),
            "미개방 위명을 장착할 수 없습니다.");
        UserBook.Check(!(Has("신분","재야") && (Has("주인공 소속","세력 소속") || Has("주인공 소속","군주")) ||
            Has("주인공 소속","군주") && rules.Any(r=>r.Field=="신분" && r.Test!="군주")),
            "주인공 신분과 소속 조건이 충돌합니다.");
        UserBook.Check(!rules.Any(r=>r.Field=="도시 체류" && r.City==0 && r.Test=="주인공 없음"),
            "현재 체류지에는 주인공이 있습니다. 다른 도시를 선택하세요.");

        var months=bounds.GetValueOrDefault(("월",0,""),(Min:1,Max:12));
        UserBook.Check(Enumerable.Range(months.Min,months.Max-months.Min+1).Any(month=>
            rules.All(r=>r.Field switch{
                "계절"=>States["계절"][(month-1)/3]==r.Test,
                "평정월"=>(month%3==1)==(r.Test=="정규 평정월"),_=>true})),
            "월과 계절 또는 평정월 조건이 충돌합니다.");

        foreach(var prefix in new[]{"","상대 "}){
            var range=bounds.GetValueOrDefault((prefix+"배우자 수",0,""),(Min:0,Max:3));
            UserBook.Check(!(Has(prefix+"혼인","미혼") && range.Min>0 || Has(prefix+"혼인","기혼") && range.Max==0 ||
                Has(prefix+"성별","여성") && range.Min>1),"혼인 조건과 배우자 수가 충돌합니다.");
        }
    }
}
