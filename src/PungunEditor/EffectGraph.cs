using System.Text.Json;
using System.Text.RegularExpressions;


namespace Wind;

sealed record GraphStep(int Kind,int Threshold,int X,int Y);

sealed record EffectGraph(string Id,string Name,int Trigger,int Result,List<GraphStep> Steps)
{
    public string? Description { get; init; }
    public FlowGraph? Flow { get; init; }
    public static readonly string[] Triggers=["공격력","방어력","선제","매일 부상병 회복"];
    public static readonly string[] Results=
        ["배정값 더하기","배정값 빼기","기본값의 배정 비율 더하기","최대 병력의 배정 비율 회복"];
    public static readonly string[] Conditions=
        ["전의 이상","전의 이하","병력 비율 이하","수비 측","공격 측","병력 이상"];
    static readonly Regex Block=new(@"(?ms)^-- wind-graph ([^\r\n]+)\r?\n.*?^-- wind-end[ \t]*\r?$");

    static EffectGraph Parse(Match match){
        var graph=JsonSerializer.Deserialize<EffectGraph>(match.Groups[1].Value)!;
        if(!Regex.IsMatch(graph.Id,@"\As8\.lua-effect\.wind-[a-f0-9]{32}\z")||
           graph.Trigger is <0 or >3||graph.Result is <0 or >3||
           graph.Steps.Any(s=>s.Kind is <0 or >5||s.Threshold is <0 or >65535))
            throw new InvalidDataException("효과 블록 정보가 올바르지 않습니다.");

        graph.Flow?.Validate();
        return graph;
    }

    public static IEnumerable<EffectGraph> Read(string source)=>Block.Matches(source).Select(Parse);
    public override string ToString()=>Name;

    public string Code(){
        if(Flow!=null)return Flow.Compile(Id,Name,Description);

        string kind=new[]{"attack","defense","initiative","daily_recovery"}[Trigger];
        var tests=new List<string>{$"e.kind == \"{kind}\""};

        foreach(var step in Steps){
            int n=step.Threshold;
            tests.Add(step.Kind switch{
                0=>$"e.morale >= {n}",1=>$"e.morale <= {n}",2=>$"e.soldiers * 100 <= e.capacity * {n}",
                3=>"e.defending",4=>"not e.defending",_=>$"e.soldiers >= {n}"});
        }

        string value=new[]{"value","-value","math.floor(e.amount * value / 100)",
            "math.floor(e.capacity * value / 100)"}[Result];
        string escaped=Name.Replace("\\","\\\\").Replace("\"","\\\"").Replace("\r"," ").Replace("\n"," ");
        string desc=Triggers[Trigger]+" "+Results[Result]+" {value}"+(Result>1?"%":"");

        return "effect \""+escaped+"\" {\n  id = \""+Id+"\",\n  description = \""+desc+"\",\n"+
            "  battle_stat = function(officer, value, e)\n    if "+string.Join(" and\n       ",tests)+
            " then\n      return "+value+"\n    end\n  end,\n}";
    }

    public string Merge(string source){
        if(string.IsNullOrWhiteSpace(Name)||Name.Any(char.IsControl))
            throw new InvalidDataException("효과 이름을 입력하세요.");
        if(Flow==null&&(Trigger==3)!=(Result==3))
            throw new InvalidDataException("매일 회복은 최대 병력 비율 회복과 연결하세요.");

        string block="-- wind-graph "+JsonSerializer.Serialize(this)+"\n"+Code()+"\n-- wind-end";
        bool found=false;
        string next=Block.Replace(source,m=>{
            var old=Parse(m);
            if(old.Id!=Id)return m.Value;
            if(found)throw new InvalidDataException("효과 번호가 중복됩니다.");

            found=true;
            return block;
        });

        return found?next:source+"\n"+block+"\n";
    }
}
