using S8.Scripting;
using Wind.Stories;

namespace S8.Titles;

public sealed partial class TitleMod
{
    bool ApplyUserOutcome(ushort hero,UserChapter chapter,bool second,string key,int points,out List<string> report)
    {
        var plan=new StoryChanges();
        report=plan.Report;

        try{
            foreach(var effect in second?chapter.EffectsB:chapter.EffectsA){
                void Add(Func<long> read,Action<long> write,long max,long min=0)=>plan.Plan(effect,read,write,max,min);
                if(effect.Target=="체류 도시"){
                    if(ProtagonistCity() is not {} id || World.TryGetCity(id)==null)return false;

                    var city=World.City(id);
                    switch(effect.Field){
                        case "금":Add(()=>city.Gold,v=>city.Gold=v,uint.MaxValue);break;
                        case "군량":Add(()=>city.Grain,v=>city.Grain=v,uint.MaxValue);break;
                        case "개발":Add(()=>city.Development,v=>city.Development=v,city.DevelopmentLimit);break;
                        case "상업":Add(()=>city.Commerce,v=>city.Commerce=v,city.CommerceLimit);break;
                        case "기술":Add(()=>city.Technology,v=>city.Technology=v,city.TechnologyLimit);break;
                        case "방어":Add(()=>city.Defense,v=>city.Defense=v,city.DefenseLimit);break;
                        case "치안":Add(()=>city.PublicOrder,v=>city.PublicOrder=v,100);break;
                        default:return false;
                    }

                    continue;
                }

                var person=World.Officer(effect.Target=="주인공"?hero:checked((ushort)chapter.Actor));
                switch(effect.Field){
                    case "소지금":Add(()=>person.Gold,v=>person.Gold=v,uint.MaxValue);break;
                    case "무명":Add(()=>person.MartialFame,v=>person.MartialFame=(int)v,ushort.MaxValue);break;
                    case "문명":Add(()=>person.CivilFame,v=>person.CivilFame=(int)v,ushort.MaxValue);break;
                    case "악명":Add(()=>person.Infamy,v=>person.Infamy=(int)v,ushort.MaxValue);break;
                    case "통솔":Add(()=>person.Leadership,v=>person.Leadership=(int)v,255,1);break;
                    case "무력":Add(()=>person.Strength,v=>person.Strength=(int)v,255,1);break;
                    case "지력":Add(()=>person.Intelligence,v=>person.Intelligence=(int)v,255,1);break;
                    case "정치":Add(()=>person.Politics,v=>person.Politics=(int)v,255,1);break;
                    case "매력":Add(()=>person.Charm,v=>person.Charm=(int)v,255,1);break;
                    case "행동력":Add(()=>person.ActionPoints,v=>person.ActionPoints=(int)v,255);break;
                    case "전략P":Add(()=>person.StrategyPoints,v=>person.StrategyPoints=(int)v,15);break;
                    default:return false;
                }
            }

            byte choice = chapter.Branch ? (byte)(second ? 2 : 1) : (byte)0;
            return plan.Commit(()=>AwardStoryFame(new FameStory(key,points), choice),msg=>ProbeSchemeBattle(msg));
        }catch(Exception ex){
            ProbeSchemeBattle($"사용자 연의전 {key} 결과 보류 · {ex.Message}");
            return false;
        }
    }
}
