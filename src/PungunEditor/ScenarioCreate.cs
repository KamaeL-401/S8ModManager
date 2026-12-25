namespace Wind;

// 원작이나 유저 시나리오를 바탕으로 새 유저 시나리오 만들기.
internal sealed partial class ScenarioBook
{
    const int CodeKind=600,UserEra=8;

    // 새 파일 번호를 돌려준다. 사실 시나리오는 연도와 달을 정해 그날의 상태를 IF 형식으로 펼친다.
    internal static void CheckCreate(ScenarioSource source,ScenarioEntry from,int year,int month,string name,
        string description)
    {
        CheckText(name,description);
        Require(from.Error==null && !from.Purchased,"이 시나리오는 바탕으로 쓸 수 없습니다.");
        if(!from.Fact)return;

        Require(month is >=1 and <=12 && year<=999,"시작 날짜가 올바르지 않습니다.");
        Require(source.Entries.Any(e=>e.Fact && e.Error==null && e.Date<=year*16+month),
            "184년 1월 이후의 날짜를 고르세요.");
    }

    internal static int Create(ScenarioSource source,ScenarioEntry from,int year,int month,string name,
        string description)
    {
        CheckCreate(source,from,year,month,name,description);
        byte[] bytes=System.IO.File.ReadAllBytes(source.PathOf(from.File));
        var file=new ScenarioFile(bytes);
        byte[] rest=file.Text?.Rest??[];

        if(from.Fact)
        {
            from=source.Entries.Where(e=>e.Fact && e.Error==null && e.Date<=year*16+month).MaxBy(e=>e.Date)!;
        }
        else (year,month)=(from.Year,from.Month);

        byte[] info=(byte[])file.Info[from.Slot].Clone();
        for(int i=0;i<file.Info.Length;i++)file.Info[i]=ScenarioFile.Empty();
        file.Info[0]=info;
        int oldCode=I(info,0),code=year*1000+CodeKind+month;
        if(from.Fact)Expand(source,new ScenarioFile(bytes),file,year*16+month);
        Put(info,0,code);
        ScenarioFile.Word(info,4,year);
        info[6]=(byte)month;
        info[9]=5;
        info[10]=4;
        info[14]=UserEra;
        info[69]=(byte)(from.Fact?2:from.Type);

        for(int i=0;i<ScenarioFile.Count(ScenarioTable.Recommend);i++)
        {
            var row=file.Row(ScenarioTable.Recommend,i);
            if(BitConverter.ToInt32(row)==oldCode)BitConverter.TryWriteBytes(row,code);
            else row.Clear();
        }

        foreach(var town in source.Towns.Take(ScenarioSource.NativeCities))
        {
            var row=file.Row(ScenarioTable.City,town.Id-1);
            info[InfoColors+town.Id-1]=ColorOf(source,row[0]==town.Id?row[Owner.At]:0);
        }

        Tidy(file,year);
        file.Text=new(name,description,rest);
        return AddFile(source,file,0,0);
    }

    static void Expand(ScenarioSource source,ScenarioFile past,ScenarioFile file,int date)
    {
        foreach(var table in new[]{ScenarioTable.City,ScenarioTable.Force,ScenarioTable.Item,ScenarioTable.Officer,
            ScenarioTable.League})file.All(table).Clear();
        void Copy(ScenarioTable table,int id,byte[]? row)
        {
            if(row==null)return;
            Stamp(table,row,id,date);
            row.CopyTo(file.Row(table,Slot(table,id)));
        }

        byte[]? Last(ScenarioTable table,int id,(int From,int To) range)=>
            History(past,table,id,range).LastOrDefault(r=>DateOf(table,r)<=date);
        foreach(var town in source.Towns)
            Copy(ScenarioTable.City,town.Id,
                Last(ScenarioTable.City,town.Id,
                    town.Id<=ScenarioSource.NativeCities?town.Rows
                    :(NativeCityRows,ScenarioFile.Count(ScenarioTable.City)-1)));
        for(int force=1;force<=120;force++)
            Copy(ScenarioTable.Force,force,
                source.Forces.TryGetValue(force,out var f)
                ?Last(ScenarioTable.Force,force,f.Rows)??new byte[ScenarioFile.Size(ScenarioTable.Force)]:null);
        foreach(var (id,item) in source.Items)
            Copy(ScenarioTable.Item,id,
                Last(ScenarioTable.Item,id,item.Rows)??new byte[ScenarioFile.Size(ScenarioTable.Item)]);

        foreach(var person in source.People.Values)
        {
            byte[][] history=[..History(past,ScenarioTable.Officer,person.Id,person.Rows)];
            if(history.Length==0 || Slot(ScenarioTable.Officer,person.Id)<0)continue;

            var row=At(person,history,date,out int joined);
            Stamp(ScenarioTable.Officer,row,person.Id,joined);
            row.CopyTo(file.Row(ScenarioTable.Officer,Slot(ScenarioTable.Officer,person.Id)));
        }
    }

    static IEnumerable<byte[]> History(ScenarioFile past,ScenarioTable table,int id,(int From,int To) range)=>
        Enumerable.Range(0,ScenarioFile.Count(table)).Where(i=>range.From>=0 && i>=range.From && i<=range.To)
        .Select(i=>past.Row(table,i).ToArray()).Where(r=>IdOf(table,r)==id);

    // 그날의 장수 상태. 죽었거나 태어나기 전이면 연표의 마지막 기록이 남아 있어도 그 신분으로 바꾼다.
    static byte[] At(ScenarioSource.Person person,byte[][] history,int date,out int joined)
    {
        int Now(byte[] r)=>DateOf(ScenarioTable.Officer,r);
        int last=Array.FindLastIndex(history,r=>Now(r)<=date);
        byte[] first=history.FirstOrDefault(r=>r[Status.At]!=Unborn && r[Place.At]!=0)??history[0];

        // 생년이 없는 인물은 도시에서 만나는 상인과 스승 같은 사람들이다.
        bool ageless=person.Birth==0 || person.Id is (>=2001 and <=2100) or (>=5101 and <=5200);
        void Leave(byte[] r,int status)
        {
            r[Status.At]=(byte)status;
            r[Force.At]=0;
            r[8]=0;
            r[16]=0;
        }

        byte[] row;
        if(!ageless && date/16>person.Death)
        {
            row=(byte[])(last>=0?history[last]:history[^1]).Clone();
            Leave(row,Dead);
        }
        else if(last<0 || !ageless && person.Birth>=date/16)
        {
            row=(byte[])first.Clone();
            Leave(row,Unborn);
        }
        else
        {
            row=(byte[])history[last].Clone();
            if(row[Status.At]==Unborn)
            {
                row[Force.At]=0;
                row[16]=0;
                if(row[Place.At]==0)row[Place.At]=first[Place.At];
            }
        }

        joined=date;
        if(row[Force.At]>0)
        {
            int start=last;
            while(start>0 && history[start-1][Force.At]==row[Force.At])start--;
            joined=Now(history[start]);
        }

        return row;
    }

    // 유저 시나리오는 시작할 때만 혼인과 원수 기록을 읽으므로, 그날 쓰이지 않는 줄은 지운다.
    static void Tidy(ScenarioFile file,int year)
    {
        int StatusOf(int id)=>
            Slot(ScenarioTable.Officer,id) is >=0
            and int at && IdOf(ScenarioTable.Officer,file.Row(ScenarioTable.Officer,at))==id
            ?file.Row(ScenarioTable.Officer,at)[Status.At]:-1;
        for(int i=0;i<ScenarioFile.Count(ScenarioTable.Marriage);i++)
        {
            byte[] r=file.Row(ScenarioTable.Marriage,i).ToArray();
            if(StatusOf(U(r,4))==Dead || StatusOf(U(r,6))==Dead || U(r,2)<=year || U(r,0)>year)
                file.Row(ScenarioTable.Marriage,i).Clear();
        }

        for(int i=0;i<ScenarioFile.Count(ScenarioTable.Enemy);i++)
        {
            byte[] r=file.Row(ScenarioTable.Enemy,i).ToArray();
            if(StatusOf(U(r,0))==Dead || StatusOf(U(r,2))==Dead || StatusOf(U(r,4))!=Dead || U(r,6)<=year)
                file.Row(ScenarioTable.Enemy,i).Clear();
        }
    }
}
