namespace Wind;

// Values in the authoring file are menu indices. The game stores IDs and comparison codes.
internal sealed record EventField(string Label,int Min,int Max,int Initial,string[]? Labels=null,int[]? Codes=null)
{
    internal int ToGame(int value){
        Require(value>=Min && value<=Max,$"{Label} 범위 오류 ({Min}~{Max})");
        return Codes==null?value:Codes[value-Min];
    }

    internal int FromGame(int value){
        if(Codes==null)return value;

        int index=Array.IndexOf(Codes,value);
        Require(index>=0,$"{Label}에 알 수 없는 게임 코드 {value}가 있습니다.");
        return index+Min;
    }

    internal string Display(int value)=>Labels==null?value.ToString():Labels[value-Min];
}

internal sealed record EventKind(string Name,params EventField[] Fields);

internal static class OfficialSchema
{
    static EventField Range(string name,int max,int min=0,int? initial=null)=>new(name,min,max,initial??min);

    static EventField Options(string name,string values,int[]? codes=null){
        string[] labels=values.Split('|');
        return new(name,1,labels.Length,1,labels,codes);
    }

    // Non-contiguous ID tables from the installed event editor 1.0.0.1.
    static int[] Series(params (int first,int last)[] ranges)=>
        ranges.SelectMany(pair=>Enumerable.Range(pair.first,pair.last-pair.first+1)).ToArray();
    static EventField Id(string name,int[] codes)=>new(name,1,codes.Length,1,null,codes);
    internal static readonly EventField Officer=Id("무장",Series((1,1000),(2001,2049),(2068,2077),(4021,4030)));
    internal static readonly EventField Item=
        Id("명품",Series((1,122),(125,129),(131,133),(137,138),(143,148),(150,182),(184,184),(186,192),(196,196),
            (199,218)));
    internal static readonly EventField Extra=
        Id("담화 전용 무장",Series((5005,5009),(5072,5074),(5077,5077),(4041,4045),(4047,4048),
        (4061,4061),(4063,4065),(4067,4067),(4071,4072),(4153,4155),(5001,5004),(5010,5013),(5016,5020),(5023,5023),
        (5025,5032),(5034,5034),(5036,5037),(5043,5044),(5046,5058),(5060,5069),(5075,5075)));
    internal static readonly EventField City=Range("도시",51,1);
    static readonly EventField Compare=Options("비교","같음|이상|초과|이하|미만",[2,3,4,1,0]);
    static readonly EventField Mode=Options("변동","설정|증가|감소");
    static readonly EventField Hero=
        Options("관계자","주인공|배우자|의형제|상생무장|상극무장|자녀|부모|형제|원수|원망하는 장수|호적수");
    static readonly EventField Force=Options("세력","임의|주인공 소속|주인공 미소속|도시 수 최대|도시 수 최소");
    static readonly EventField Follower=
        Options("세력 무장",
            "최대 세력 군주|최대 세력 무장|최소 세력 군주|최소 세력 무장|소속 군주|소속 무장|상극 세력 군주|상극 세력 무장");
    static readonly EventField Town=Options("도시 기준","주인공 소속도시|소속 군주의 도시");
    static readonly EventField Area=
        Options("도시 범위",
            "소재도시|소속세력 전체|소재지방 전체|인접 도시|최대세력 군주 소재도시|최대세력 도시|세력 지배 도시|공백도시|모든 도시");
    static readonly EventField Same=Options("같은 세력","소속|미소속");
    static readonly EventField Skill=Options("능력","통솔|무력|지력|정치|매력");
    static readonly EventField Fame=Options("명성","무명|문명|악명|가장 높은 명성");
    static readonly EventField Policy=Options("내정","개발|상업|기술|방어");
    static readonly EventField Goods=Options("물자","금|군량|병사");
    static readonly EventField Facility=Options("시설","농촌|시장|공방|성문|둔영");
    static readonly EventField Health=Options("상태","건강|경증|중증|빈사");
    static readonly EventField Bond=Options("관계","배우자|의형제|상생무장|상극무장|원수|원망하는 장수|호적수");
    static readonly EventField Ties=
        Options("관계",
            "배우자|의형제|상생무장|상극무장|자녀|원수|원망하는 장수|경애 이상|신뢰 이상|호의 이상|지기 이상|호적수");

    static EventField Month(int m)=>Options($"{m}월","발생|제외");
    static readonly EventField Money=Range("소지금",99999),Score=Range("명성치",9999),Level=Range("능력치",120,1),
        Age=Range("연수",100,1),Count=Range("도시 수",51,1),Order=Range("치안",100),Development=Range("내정치",6000),
        Amount=Range("수량",999999),Loyalty=Range("충성",100),Support=Range("민심",100);
    internal static readonly EventKind[][] Kinds=[
        [
            new("빈 조건"),new("현재년",Range("시작년",350,150),Range("종료년",350,150,350)),
            new("발생월",Month(1),Month(4),Month(7),Month(10)),
            new("세력의 지배 도시 수",Force,Compare,Count),new("무장 소속세력의 도시 수",Officer,Compare,Count),
            new("게임 시작 후 경과",Range("개월",1200,1)),new("발생 확률",Range("백분율",100,1)),
            new("관계자 능력",Hero,Skill,Compare,Level),new("특정 무장 능력",Officer,Skill,Compare,Level),
            new("관계자 연령",Hero,Compare,Age),new("특정 무장 연령",Officer,Compare,Age),
            new("관계자 명성",Hero,Fame,Compare,Score),new("특정 무장 명성",Officer,Fame,Compare,Score),
            new("주인공 소지금",Compare,Money),new("관계자 인원수",Ties,Compare,Range("인원수",1000)),
            new("세력의 도시 지배",Force,City),new("무장 소속세력의 도시 지배",Officer,City),
            new("조건도시 공백",Town),new("특정도시 공백",City),new("무장 소속도시 공백",Officer),
            new("조건도시 내정",Town,Policy,Compare,Development),new("특정도시 내정",City,Policy,Compare,Development),
            new("무장 소속도시 내정",Officer,Policy,Compare,Development),new("조건도시 치안",Town,Compare,Order),
            new("특정도시 치안",City,Compare,Order),new("무장 소속도시 치안",Officer,Compare,Order),
            new("조건도시 물자",Town,Goods,Compare,Amount),new("특정도시 물자",City,Goods,Compare,Amount),
            new("무장 소속도시 물자",Officer,Goods,Compare,Amount),new("두 무장의 소속세력",Officer,Officer,Same),
            new("주인공과 무장의 소속세력",Officer,Same)
        ],[
            new("빈 결과"),new("주인공 소지금",Money,Mode),
            new("관계자 능력",Hero,Skill,Level,Mode),new("세력 무장 능력",Follower,Skill,Level,Mode),
            new("특정 무장 능력",Officer,Skill,Level,Mode),
            new("관계자 관계 해소",Hero,Bond),new("세력 무장 관계 해소",Follower,Bond),
            new("특정 무장 관계 해소",Officer,Bond),
            new("주인공과 친밀 변경",Officer,Options("친밀","경애|신뢰|호의|지기|무시|혐오")),
            new("관계자 수명",Hero,Age,Mode),new("세력 무장 수명",Follower,Age,Mode),
            new("특정 무장 수명",Officer,Age,Mode),
            new("관계자 건강",Hero,Health),new("세력 무장 건강",Follower,Health),new("특정 무장 건강",Officer,Health),
            new("관계자 충성",Hero,Loyalty,Mode),new("세력 무장 충성",Follower,Loyalty,Mode),
            new("특정 무장 충성",Officer,Loyalty,Mode),
            new("우호의 증표",Range("개수",100),Mode),new("주인공 담력",Range("담력",99999),Mode),
            new("관계자 명성",Hero,Fame,Score,Mode),new("세력 무장 명성",Follower,Fame,Score,Mode),
            new("특정 무장 명성",Officer,Fame,Score,Mode),
            new("관계자 명품 몰수",Hero),new("세력 무장 명품 몰수",Follower),new("특정 무장 명품 몰수",Officer),
            new("주인공 명품 수여",Item),new("특정 무장 명품 수여",Officer,Item),
            new("조건도시 민심",Area,Facility,Support,Mode),new("특정도시 민심",City,Facility,Support,Mode),
            new("조건도시 내정",Area,Policy,Development,Mode),new("특정도시 내정",City,Policy,Development,Mode),
            new("조건도시 물자",Area,Goods,Amount,Mode),new("특정도시 물자",City,Goods,Amount,Mode),
            new("조건도시 치안",Area,Order,Mode),new("특정도시 치안",City,Order,Mode)
        ],[
            new("빈 연출"),new("내레이션"),new("주인공·관계자 대사",Hero),
            new("소속 세력 대사",Options("화자","군주|군주의 군사|도시 태수|도시 군사|도시 소속 무장")),
            new("특정 무장 대사",Officer),new("담화 전용 무장 대사",Extra)
        ]
    ];
}
