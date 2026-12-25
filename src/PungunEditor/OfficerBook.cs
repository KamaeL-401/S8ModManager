using System.Buffers.Binary;
using Wind.Stories;

namespace Wind;

// 모든 시나리오가 함께 쓰는 장수 표(1번)와 전법·특기 습득 목록(18번)을 편집한다.
// 습득 목록은 (장수 번호, 습득 항목 번호) 줄이고, 항목의 종류·번호·단계는 17번 표에 있다.
internal sealed class OfficerBook
{
    const int OfficerSize=65,LessonSize=24,EntrySize=4;
    internal static readonly string[] Tactics=[
        "강격","난격","교란","맹돌","창금","연격","돌격","급습","기사","차현",
        "제사","난사","화시","원사","시람","화전","난전","연환","돌관","폭선",
        "열화","격류","낙석","요격","동토","분기","고무","매성","치료","천계",
        "풍변","천변","요술","환술","낙뢰"];
    internal static string[] Skills=>StoryRule.Skills;

    // 한 바이트에 값이 둘 들어 있는 칸이 있어 가림값과 자리 이동을 함께 둔다.
    internal sealed record Field(string Name,int At,int Min,int Max,int Mask=0xFF,int Shift=0);
    internal static readonly Field[] Abilities=[
        new("통솔",18,1,100),new("무력",19,1,100),new("지력",20,1,100),new("정치",21,1,100),new("매력",22,1,100)];
    internal static readonly Field Compatibility=new("상성",34,0,149),
        Loyalty=new("의리",35,0,15,0x0F),Ambition=new("야망",35,0,15,0xF0,4),
        Debut=new("등장 연도",11,100,400,0xFFFF),Birth=new("생년",13,100,400,0xFFFF),
        Death=new("몰년",15,100,400,0xFFFF),
        Portrait=new("얼굴 번호",8,0,9999,0xFFFF),
        Strategy=new("전략 성향",37,1,5),Temper=new("성격",41,1,5),Greed=new("물욕",50,1,3),
        Interest=new("흥미",51,0,15,0x0F),Fame=new("중시명성",62,1,6);

    // 값은 1부터 센 순서다.
    internal static readonly (Field Field,string[] Names)[] Choices=[
        (Temper,["대담","저돌","온화","침착","나약"]),
        (Strategy,["소극","보통","호전","적극","사욕"]),
        (Greed,["무욕","보통","탐욕"]),
        (Fame,["무명","문명","무명·문명 중 높은 쪽 (본인과 비교)","악명","명성을 따지지 않음",
            "무명·문명 중 높은 쪽 (일정 수치 이상)"])];
    // 흥미 칸의 아래 비트부터 센 순서다.
    internal static readonly string[] Interests=["술","무구","서적","보물"];
    // 게임은 세 칸을 모두 읽지만 원본은 셋째 칸을 비워 둔다. 원작 기재는 1~70번이고 0은 빈 칸이다.
    internal const int TraitCount=70;
    const int TraitText=11890,TraitHelpText=12292;
    static readonly Field[] Traits=[
        new("기재",52,0,TraitCount,0xFFFF),new("기재",54,0,TraitCount,0xFFFF),new("기재",56,0,TraitCount,0xFFFF)];

    // 게임 명판의 색 등급. 1 금색, 2 녹색, 3 적색.
    internal static int TraitGrade(int trait)=>trait is >30 and <=61?2:trait is >61 and <=TraitCount?3:1;
    internal string TraitName(int trait)=>
        trait<=TraitCount && TraitText+trait<names.Length?names[TraitText+trait]:$"기재 {trait}";

    // 설명의 %d 는 게임이 채우는 수치다. 자료에 값이 없어 수치를 뺀 문장으로 보인다.
    internal string TraitHelp(int trait)=>trait>TraitCount || TraitHelpText+trait>=names.Length?"":
        names[TraitHelpText+trait].Replace(" %d%%","").Replace("%d일째","일정 날짜").Replace("%d 이상","일정 이상")
        .Replace("%d보다","일정보다").Replace(" %d","").Replace('\uE060','·').Replace('．','.').Replace(" .",".")
        .Replace('，',',').Replace(",",", ").Replace(",  ",", ");
    internal int[] TraitsOf(int id)=>[..Traits.Select(t=>Get(id,t)).Where(n=>n!=0)];
    internal int[] InitialTraits(int id)=>[..Traits.Select(t=>Initial(id,t)).Where(n=>n!=0)];

    // 빈 칸이 사이에 끼지 않도록 첫째 칸부터 채운다.
    internal void SetTraits(int id,int[] traits)
    {
        Require(traits.Length<=Traits.Length && traits.Distinct().Count()==traits.Length,
            "기재는 서로 다른 것으로 세 개까지 넣을 수 있습니다.");
        var known=InitialTraits(id);
        Require(traits.All(n=>n is >=1 and <=TraitCount || known.Contains(n)),"원작에 있는 기재만 넣을 수 있습니다.");
        for(int i=0;i<Traits.Length;i++)
            BinaryPrimitives.WriteUInt16LittleEndian(body.AsSpan(rows[id]+Traits[i].At),
                (ushort)(i<traits.Length?traits[i]:0));
    }

    readonly record struct Lesson(int Kind,int Number,int Level);
    readonly record struct Entry(int Officer,int Item);

    readonly Document file;
    readonly byte[] body,clean;
    readonly int officers,entries,capacity;
    readonly Dictionary<int,int> rows=[];
    readonly Dictionary<int,Lesson> lessons=[];
    readonly Dictionary<Lesson,int> items=[];
    // 장수마다 습득 줄을 모아 두어 전체 목록을 훑지 않는다. 배열은 고치지 않고 새로 만들어 바꾼다.
    readonly Dictionary<int,Entry[]> firstEntries,learned;
    readonly HashSet<int> portraits=[];
    readonly string[] names;

    internal string Root {get;}
    internal byte[] Original=>file.Original;
    internal int[] Ids {get;}

    internal int Free=>capacity-learned.Values.Sum(list=>list.Length);

    internal OfficerBook(string path)
    {
        file=new Document(path);
        body=Payload(file,false);
        clean=(byte[])body.Clone();
        Root=Path.GetFullPath(Path.Combine(Path.GetDirectoryName(file.Path)!,".."));
        names=Workspace.Names(Root);

        var offsets=Workspace.FixedOffsets(body);
        officers=offsets[1];
        entries=offsets[18];
        capacity=I(body,entries-4);

        for(int i=1;i<I(body,officers-4);i++)
        {
            int at=officers+i*OfficerSize,id=U(body,at);
            // 이름이나 능력이 없는 줄은 아직 쓰지 않는 칸이다.
            if(id==0 || body.AsSpan(at+18,5).IndexOfAnyExcept((byte)0)<0)continue;

            rows[id]=at;
            if(NameOf(id).Length==0)rows.Remove(id);
            else portraits.Add(U(body,at+8));
        }

        Ids=[..rows.Keys.Order()];
        for(int i=1;i<I(body,offsets[17]-4);i++)
        {
            int at=offsets[17]+i*LessonSize;
            var lesson=new Lesson(body[at+2],U(body,at+3),body[at+5]);
            if(lesson.Kind is not (1 or 2))continue;

            lessons[U(body,at)]=lesson;
            items[lesson]=U(body,at);
        }

        for(int kind=1;kind<=2;kind++)
            for(int number=1;number<=Labels(kind).Length;number++)
                for(int level=1;level<=3;level++)
                    Require(items.ContainsKey(new(kind,number,level)),"전법·특기 습득 표의 구조가 다릅니다.");
        firstEntries=Enumerable.Range(0,capacity).Select(i=>entries+i*EntrySize).Where(at=>U(body,at)!=0)
            .Select(at=>new Entry(U(body,at),U(body,at+2))).GroupBy(e=>e.Officer).ToDictionary(g=>g.Key,g=>g.ToArray());
        learned=new(firstEntries);
    }

    static string[] Labels(int kind)=>kind==1?Tactics:Skills;

    internal string NameOf(int id)
    {
        string Text(int n)=>n<names.Length?names[n]:"";
        return Text(U(body,rows[id]+2))+Text(U(body,rows[id]+4));
    }

    internal int Get(int id,Field field)=>Read(body,rows[id]+field.At,field);
    internal int Initial(int id,Field field)=>Read(clean,rows[id]+field.At,field);
    static int Read(byte[] bytes,int at,Field field)=>((field.Mask>0xFF?U(bytes,at):bytes[at])&field.Mask)>>field.Shift;

    internal void Set(int id,Field field,int value)
    {
        if(value==Get(id,field))return;

        Require(value==Initial(id,field) || value>=field.Min && value<=field.Max,
            $"{field.Name}: {field.Min} ~ {field.Max} 범위로 입력하세요.");
        int at=rows[id]+field.At;
        if(field.Mask>0xFF)BinaryPrimitives.WriteUInt16LittleEndian(body.AsSpan(at),(ushort)value);
        else body[at]=(byte)(body[at]&~field.Mask | value<<field.Shift);
    }

    internal int Level(int id,int kind,int number)=>Level(learned,id,kind,number);
    internal int InitialLevel(int id,int kind,int number)=>Level(firstEntries,id,kind,number);

    // 게임은 줄을 차례로 덮어쓰므로 같은 항목이 겹치면 마지막 줄이 남는다.
    int Level(Dictionary<int,Entry[]> list,int id,int kind,int number)=>EntriesOf(list,id)
        .Select(e=>lessons.GetValueOrDefault(e.Item)).LastOrDefault(l=>l.Kind==kind && l.Number==number).Level;

    internal void SetLevel(int id,int kind,int number,int level)
    {
        if(level==Level(id,kind,number))return;

        bool Same(Entry e)=>lessons.TryGetValue(e.Item,out var l) && l.Kind==kind && l.Number==number;
        var old=EntriesOf(learned,id);
        Entry[] next=[..old.Where(e=>!Same(e))];
        if(level>0)
        {
            Require(Free+old.Length-next.Length>0,
                "전법·특기 습득 목록이 가득 찼습니다. 다른 장수의 전법이나 특기를 먼저 지우세요.");
            next=[..next,new(id,items[new(kind,number,level)])];
        }

        learned[id]=next;
    }

    internal void Reset(int id)
    {
        var old=EntriesOf(firstEntries,id);
        Require(old.Length<=Free+EntriesOf(learned,id).Length,
            "전법·특기 습득 목록이 가득 차서 되돌릴 수 없습니다. 다른 장수의 전법이나 특기를 먼저 지우세요.");
        clean.AsSpan(rows[id],OfficerSize).CopyTo(body.AsSpan(rows[id]));
        learned[id]=old;
    }

    static Entry[] EntriesOf(Dictionary<int,Entry[]> list,int id)=>list.GetValueOrDefault(id,[]);

    bool LessonsChanged(int id)
    {
        Entry[] now=EntriesOf(learned,id),old=EntriesOf(firstEntries,id);
        return now!=old && !now.ToHashSet().SetEquals(old);
    }

    internal bool Changed(int id)=>
        !body.AsSpan(rows[id],OfficerSize).SequenceEqual(clean.AsSpan(rows[id],OfficerSize)) ||
        LessonsChanged(id);
    internal int[] ChangedIds()=>[..Ids.Where(Changed)];

    void Validate(int id)
    {
        string who=$"{id:D4} {NameOf(id)}";
        Require(Get(id,Birth)<=Get(id,Debut) && Get(id,Debut)<=Get(id,Death),
            who+": 생년, 등장 연도, 몰년 순서로 입력하세요.");
        Require(portraits.Contains(Get(id,Portrait)),who+": 원작 장수가 사용하는 얼굴 번호를 입력하세요.");
    }

    internal int[] Check()
    {
        var changed=ChangedIds();
        Require(changed.Length>0,"변경한 장수가 없습니다.");
        foreach(int id in changed)Validate(id);

        return changed;
    }

    internal string Save()
    {
        var changed=Check();
        if(changed.Any(LessonsChanged))
        {
            // 원본처럼 장수 번호, 항목 번호 순으로 채우고 남는 줄은 비운다.
            body.AsSpan(entries,capacity*EntrySize).Clear();
            int at=entries;

            foreach(var e in learned.Values.SelectMany(list=>list).OrderBy(e=>e.Officer).ThenBy(e=>e.Item))
            {
                BinaryPrimitives.WriteUInt16LittleEndian(body.AsSpan(at),(ushort)e.Officer);
                BinaryPrimitives.WriteUInt16LittleEndian(body.AsSpan(at+2),(ushort)e.Item);
                at+=EntrySize;
            }
        }

        return Transactions.WithWriteLock(()=>
            Transactions.Replace(new(){[file.Path]=file.Encode()},new(){[file.Path]=file.Original},
            ()=>Require(File.ReadAllBytes(file.Path).SequenceEqual(file.Original),
                "외부에서 원작 파일을 변경했습니다. 다시 열어 주세요.")));
    }
}
