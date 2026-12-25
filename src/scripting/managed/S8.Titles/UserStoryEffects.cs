using System.Text;
using System.Text.RegularExpressions;

namespace Wind.Stories;

internal sealed record StoryEffect(string Target,string Field,int Delta)
{
    internal const int MaxCount=8;
    internal static readonly string[] Targets=["주인공","상대","체류 도시"];

    static readonly Dictionary<string,int> Officer=new(){
        ["소지금"]=100000,["무명"]=1000,["문명"]=1000,["악명"]=1000,
        ["통솔"]=10,["무력"]=10,["지력"]=10,["정치"]=10,["매력"]=10
    };

    static readonly Dictionary<string,int> Hero=new(Officer){["행동력"]=200,["전략P"]=15};

    static readonly Dictionary<string,int> Town=new(){
        ["금"]=100000,["군량"]=100000,["개발"]=1000,["상업"]=1000,["기술"]=1000,["방어"]=1000,["치안"]=100
    };

    internal static Dictionary<string,int> Fields(string who)=>who switch{
        "주인공"=>Hero,"상대"=>Officer,"체류 도시"=>Town,
        _=>throw new InvalidDataException("알 수 없는 결과 대상입니다.")};

    internal static void Validate(List<StoryEffect>? items,int actor){
        if(items==null || items.Count>MaxCount)
            throw new InvalidDataException("한 결과에는 효과를 8개까지 넣을 수 있습니다.");
        HashSet<(string,string)> keys=[];

        foreach(var item in items){
            if(item==null || string.IsNullOrWhiteSpace(item.Field)
                || !Fields(item.Target).TryGetValue(item.Field,out int max))
                throw new InvalidDataException("지원하지 않는 결과 항목입니다.");

            UserBook.Check(item.Target!="상대" || actor>0,"상대에게 효과를 주려면 장수를 지정하세요.");
            UserBook.Check(item.Delta!=0 && Math.Abs((long)item.Delta)<=max,
                $"{item.Field} 증감량은 0을 제외한 ±{max} 이내여야 합니다.");
            UserBook.Check(keys.Add((item.Target,item.Field)),"같은 대상과 항목의 효과가 중복됩니다.");
        }
    }

    public override string ToString()=>$"{Target} {Field} {Delta:+0;-0;0}";

    internal static string Summary(IEnumerable<StoryEffect> items,int points,string fallback,int limit=110){
        List<string> parts=[];
        if(points>0)parts.Add($"명성 +{points}");
        parts.AddRange(items.Select(i=>i.ToString()));
        var text=parts.Count>0?string.Join(" · ",parts):fallback;

        return text.Length<=limit?text:text[..(limit-1)]+"…";
    }
}

// Keep author input plain. Reserve room for the native opening and reset codes as a pair.
internal static class StoryColors
{
    static readonly Regex Words=
        new(@"(?<warning>[-−]\d[\d,]*%?|감소|하락|손실|실패|패배|악명)|(?<force>(?<=「)[가-힣A-Za-z0-9· ]{1,24}(?=」)|[가-힣]{2,4}군(?=의|을|이|과|에|은|\s|$|[.,!])|세력|동맹|군단)|(?<key>[+]\d[\d,]*%?|주인공|행동력|전략P|소지금|명성|무명|문명|통솔|무력|지력|정치|매력|군량|개발|상업|기술|방어|치안|체류 도시|비책|기법|위명|보주|전투단(?!\s*「)|승리|성공|획득|상승|증가|(?<![가-힣])금(?=[ +\-]))",RegexOptions.CultureInvariant);
    static readonly Regex Codes=new(@"\^0([BCD])([^^]+)\^00");

    internal static string Paint(string text,int limit,params string?[] names){
        text=text.Replace('^','＾');
        int budget=(limit-text.Length)/6;
        if(budget<=0)return text;

        var tokens=names.Where(n=>!string.IsNullOrWhiteSpace(n) && n.Length>=2)
            .OrderByDescending(n=>n!.Length).ToArray();
        var builder=new StringBuilder();
        int start=0;

        while(start<text.Length && budget>0){
            var m=Words.Match(text,start);
            int at=m.Success?m.Index:text.Length,len=m.Length;
            char color=m.Groups["warning"].Success?'D':m.Groups["force"].Success?'B':'C';

            foreach(var name in tokens){
                int index=text.IndexOf(name!,start,StringComparison.Ordinal);
                if(index>=0 && (index<at || index==at && name!.Length>=len)){
                    at=index;
                    len=name!.Length;
                    color='C';
                }
            }

            if(at==text.Length)break;

            builder.Append(text,start,at-start).Append("^0").Append(color).Append(text,at,len).Append("^00");
            start=at+len;
            budget--;
        }

        return builder.Append(text,start,text.Length-start).ToString();
    }

    internal static string Plain(string marked,List<(int Start,int Length,char Code)> spans){
        int removed=0;
        return Codes.Replace(marked,m=>{
            spans.Add((m.Index-removed,m.Groups[2].Length,m.Groups[1].Value[0]));
            removed+=6;
            return m.Groups[2].Value;
        });
    }
}

internal sealed class StoryChanges
{
    sealed record Change(Func<long> Read,Action<long> Write,long Old,long Next);
    readonly List<Change> changes=[];
    public readonly List<string> Report=[];

    internal void Plan(StoryEffect effect,Func<long> read,Action<long> write,long max,long min=0){
        long old=read();
        if(old<min || old>max || old+effect.Delta<min)
            throw new InvalidDataException($"{effect.Target} {effect.Field} 수치를 확인하세요.");

        long next=Math.Min(max,checked(old+effect.Delta));
        if(next!=old)changes.Add(new(read,write,old,next));
        Report.Add(next==old?$"{effect.Target} {effect.Field} 상한 도달"
            :(effect with {Delta=checked((int)(next-old))}).ToString());
    }

    internal bool Commit(Func<bool> complete,Action<string> log){
        int started=0;
        bool saved=false;

        try{
            foreach(var change in changes){
                if(change.Read()!=change.Old)return false;

                started++;
                change.Write(change.Next);
                if(change.Read()!=change.Next)return false;
            }

            return saved=complete();
        }finally{
            if(!saved)while(started>0){
                var change=changes[--started];
                try{
                    if(change.Read()!=change.Old)change.Write(change.Old);
                    if(change.Read()!=change.Old)log("결과 복구값 불일치");
                }catch(Exception error){log("결과 복구 실패 · "+error.Message);}
            }
        }
    }
}
