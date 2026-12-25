using System.Text.Json;
using Wind;
using static Wind.Codec;

namespace PungunAgent;

// 모든 시나리오가 함께 쓰는 장수 정보. 「장수 편집」 창과 같은 자료와 검사를 쓴다.
sealed partial class Agent
{
    const string None="없음",TraitField="기재";
    string GameRoot=>Path.GetFullPath(Path.Combine(mod,"../../.."));
    string CommonFile=>Path.Combine(GameRoot,"0010_PK","fixdata.bin");

    static readonly OfficerBook.Field[] OfficerFields=
        [..OfficerBook.Abilities,OfficerBook.Compatibility,OfficerBook.Loyalty,OfficerBook.Ambition,
        OfficerBook.Birth,OfficerBook.Debut,OfficerBook.Death,OfficerBook.Portrait,OfficerBook.Temper,
        OfficerBook.Strategy,OfficerBook.Greed,OfficerBook.Fame];
    static string[]? NamesOf(OfficerBook.Field field)=>OfficerBook.Choices.FirstOrDefault(c=>c.Field==field).Names;
    static string[] Split(string text)=>
        text.Split([',','，'],StringSplitOptions.TrimEntries|StringSplitOptions.RemoveEmptyEntries);

    static string ValueOf(OfficerBook book,int id,OfficerBook.Field field)
    {
        int value=book.Get(id,field);
        return NamesOf(field) is {} names && value>=1 && value<=names.Length?names[value-1]:value.ToString();
    }

    static string InterestsOf(OfficerBook book,int id)=>
        List(OfficerBook.Interests.Where((_,i)=>(book.Get(id,OfficerBook.Interest)&1<<i)!=0));
    static string TraitsOf(OfficerBook book,int id)=>List(book.TraitsOf(id).Select(book.TraitName));
    static string List(IEnumerable<string> names)=>string.Join(", ",names) is {Length:>0} text?text:None;
    static Dictionary<string,int> Levels(OfficerBook book,int id,int kind,string[] names)=>
        names.Select((name,i)=>(name,level:book.Level(id,kind,i+1))).Where(x=>x.level>0)
        .ToDictionary(x=>x.name,x=>x.level);

    // 변경 전후를 비교할 수 있게 장수 한 명을 항목 이름과 값으로 편다.
    static Dictionary<string,string> Sheet(OfficerBook book,int id)
    {
        var sheet=OfficerFields.ToDictionary(f=>f.Name,f=>ValueOf(book,id,f));
        sheet[OfficerBook.Interest.Name]=InterestsOf(book,id);
        sheet[TraitField]=TraitsOf(book,id);
        for(int i=0;i<OfficerBook.Tactics.Length;i++)sheet[OfficerBook.Tactics[i]]=book.Level(id,1,i+1).ToString();
        for(int i=0;i<OfficerBook.Skills.Length;i++)sheet[OfficerBook.Skills[i]]=book.Level(id,2,i+1).ToString();

        return sheet;
    }

    // 번호나 이름 하나를 고른다. 동명이인은 번호를 알려 준다.
    static int Pick(string text,IEnumerable<(int Value,string Text)> choices,string what)
    {
        var all=choices.ToArray();
        text=text.Trim();
        if(int.TryParse(text,out int number))
        {
            Require(all.Any(c=>c.Value==number),$"{what} {number}번은 고를 수 없습니다.");
            return number;
        }

        int[] found=[..all.Where(c=>c.Text==text).Select(c=>c.Value)];
        Require(found.Length>0,$"{what} 「{text}」을(를) 찾지 못했습니다.");
        Require(found.Length==1,
            $"{what} 「{text}」이(가) 여럿입니다. 번호로 지정하세요: {string.Join(", ",found.Take(20))}");

        return found[0];
    }

    static int PickOfficer(OfficerBook book,string text)=>Pick(text,book.Ids.Select(i=>(i,book.NameOf(i))),"장수");

    static int Whole(string text,string what)
    {
        Require(int.TryParse(text.Trim(),out int value),$"{what}: 숫자를 입력하세요.");
        return value;
    }

    static void ChangeOfficer(OfficerBook book,int id,string name,string value)
    {
        value=value.Trim();
        int at=Array.IndexOf(OfficerBook.Tactics,name),kind=1;
        if(at<0)
        {
            at=Array.IndexOf(OfficerBook.Skills,name);
            kind=2;
        }

        if(at>=0)
        {
            int level=Whole(value,name);
            Require(level is >=0 and <=3,$"{name}: 0~3단계로 입력하세요.");
            book.SetLevel(id,kind,at+1,level);
        }
        else if(name==TraitField)
        {
            var all=Enumerable.Range(1,OfficerBook.TraitCount).Concat(book.InitialTraits(id)).Distinct()
                .Select(n=>(n,book.TraitName(n))).ToArray();
            book.SetTraits(id,value==None?[]:[..Split(value).Select(t=>Pick(t,all,"기재"))]);
        }
        else if(name==OfficerBook.Interest.Name)
        {
            var all=OfficerBook.Interests.Select((text,i)=>(1<<i,text)).ToArray();
            book.Set(id,OfficerBook.Interest,value==None?0:Split(value).Aggregate(0,(sum,t)=>sum|Pick(t,all,"흥미")));
        }
        else
        {
            var field=OfficerFields.FirstOrDefault(f=>f.Name==name)
                ??throw new ArgumentException($"편집할 수 없는 항목 「{name}」. officer_options를 확인하세요.");
            book.Set(id,field,
                NamesOf(field) is {} names?Pick(value,names.Select((text,i)=>(i+1,text)),name):Whole(value,name));
        }
    }

    object Officers(string name,JsonElement args)
    {
        var book=new OfficerBook(CommonFile);
        if(name=="officer_options")return new{
            fields=OfficerFields.Select(f=>new{name=f.Name,min=f.Min,max=f.Max,choices=NamesOf(f)}),
            interests=OfficerBook.Interests,tactics=OfficerBook.Tactics,skills=OfficerBook.Skills,
            levels="0~3. 0은 배우지 않음",maxTraits=3,
            traits=Enumerable.Range(1,OfficerBook.TraitCount)
                .Select(n=>new{id=n,name=book.TraitName(n),description=book.TraitHelp(n)}),
            note="생년, 등장 연도, 몰년 순서를 지켜야 합니다. 얼굴 번호는 원작 장수가 쓰는 번호만 됩니다. 새로 시작하는 게임에만 적용됩니다."};

        string revision=Digest(new{CommonFile,hash=Hash(book.Original)});
        if(name=="officer_search")
        {
            string query=(Str(args,"query")??"").Trim();
            int offset=Num(args,"offset",0),limit=Num(args,"limit",30);
            int[] found=[..book.Ids.Where(id=>query.Length==0 || id.ToString()==query || book.NameOf(id).Contains(query)
                || book.TraitsOf(id).Any(t=>book.TraitName(t)==query))];

            return new{revision,total=found.Length,offset,
                officers=found.Skip(offset).Take(limit).Select(id=>new{id,name=book.NameOf(id),
                abilities=OfficerBook.Abilities.ToDictionary(f=>f.Name,f=>book.Get(id,f)),traits=TraitsOf(book,id)})};
        }

        if(name=="officer_read")
        {
            int id=PickOfficer(book,Str(args,"id")!);
            return new{revision,id,name=book.NameOf(id),
                fields=OfficerFields.ToDictionary(f=>f.Name,f=>ValueOf(book,id,f)),interests=InterestsOf(book,id),
                traits=TraitsOf(book,id),tactics=Levels(book,id,1,OfficerBook.Tactics),
                skills=Levels(book,id,2,OfficerBook.Skills),freeLessons=book.Free};
        }

        Require(revision==Str(args,"revision"),"장수 자료가 바뀌었습니다. 다시 검색하세요.");
        var seen=new HashSet<(int,string)>();
        var before=new Dictionary<int,Dictionary<string,string>>();

        foreach(var change in args.GetProperty("changes").EnumerateArray())
        {
            var (who,field,value)=(Str(change,"id"),Str(change,"field"),Str(change,"value"));
            Require(who!=null && field!=null && value!=null && change.EnumerateObject().Count()==3,
                "변경마다 id, field, value를 모두 문자열로 지정하세요.");
            int id=PickOfficer(book,who!);
            Require(seen.Add((id,field!)),$"{book.NameOf(id)}의 {field} 변경이 겹칩니다.");
            before.TryAdd(id,Sheet(book,id));
            ChangeOfficer(book,id,field!,value!);
        }

        var diffs=book.Check().Select(id=>{
            var after=Sheet(book,id);
            return new{id,name=book.NameOf(id),
                changes=after.Where(p=>before[id][p.Key]!=p.Value)
                    .Select(p=>new{field=p.Key,before=before[id][p.Key],after=p.Value}).ToArray()};
        }).ToArray();
        string token=Digest(new{operation=name,revision,diffs});
        bool apply=Confirmed(args,token);
        string? backup=apply?book.Save():null;

        return new{applied=apply,token,diffs,backup,
            note="모든 시나리오의 새 게임에 적용됩니다. 진행 중인 세이브는 바뀌지 않습니다."};
    }
}
