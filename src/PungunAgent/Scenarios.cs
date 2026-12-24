using System.Text.Json;
using Wind;
using static Wind.Codec;

namespace PungunAgent;

// 시나리오의 시작 상태. 「시나리오 편집」 창과 같은 자료와 검사를 쓴다.
sealed partial class Agent
{
    internal static readonly string[] ScenarioActions=["set","move","bring","owner_with_officers","add","delete","reset"];

    static string IdOf(ScenarioEntry e)=>$"{e.File:D3}-{e.Slot}";
    static object Describe(ScenarioEntry e)=>new{id=IdOf(e),name=e.Name,year=e.Year,month=e.Month,
        kind=e.User?"유저":e.Type switch{1=>"사실",3=>"가상",_=>"IF"},inMenu=e.Listed,usableAsBase=e.Error==null && !e.Purchased,error=e.Error};
    static ScenarioTable TableOf(string? name)=>ScenarioBook.TableNames.FirstOrDefault(p=>p.Value==name) is {Value:not null} found?found.Key
        :throw new ArgumentException($"표 이름은 {string.Join(", ",ScenarioBook.TableNames.Values)} 중 하나입니다.");
    static ScenarioTable[] TablesOf(ScenarioBook book)=>[..ScenarioBook.TableNames.Keys.Where(t=>!(book.Fact && t==ScenarioTable.Diplomacy))];
    static ScenarioTable Editable(ScenarioBook book,string? name)
    {
        var table=TableOf(name);
        Require(TablesOf(book).Contains(table),"사실 시나리오의 외교는 이 파일에 없어 편집할 수 없습니다.");
        return table;
    }
    static IEnumerable<(int,string)> People(ScenarioSource source)=>source.People.Values.Select(p=>(p.Id,p.Name)).Prepend((0,None));
    static int PickRow(ScenarioBook book,ScenarioTable table,string? text)
    {
        Require(!string.IsNullOrWhiteSpace(text),"변경할 항목의 id를 지정하세요.");
        // 목록 기록은 화면에 보이는 1번부터의 번호를 쓴다.
        if(ScenarioBook.Listed(table))return Pick(text!,book.Ids(table).Select(i=>(i+1,$"{i+1}")),ScenarioBook.TableNames[table]+" 기록")-1;
        return Pick(text!,book.Ids(table).Select(i=>(i,book.RowName(table,i))),ScenarioBook.TableNames[table]);
    }
    static int PickCity(ScenarioBook book,string? text)
    {
        Require(!string.IsNullOrWhiteSpace(text),"옮길 도시를 city에 지정하세요.");
        return Pick(text!,book.Source.Towns.Select(t=>(t.Id,t.Name)),"도시");
    }
    static int ValueFor(ScenarioBook book,ScenarioField field,string text)=>field.Choice switch{
        ScenarioChoice.Number=>Whole(text.Replace(",",""),field.Name),
        ScenarioChoice.Officer=>Pick(text,People(book.Source),field.Name),
        // 「조조 세력」 대신 군주 이름만 적어도 된다.
        ScenarioChoice.Force when book.Choices(field).Any(c=>c.Text==text.Trim()+" 세력")=>Pick(text.Trim()+" 세력",book.Choices(field),field.Name),
        _=>Pick(text,book.Choices(field),field.Name)};

    static void SetValues(ScenarioBook book,ScenarioTable table,int id,JsonElement change)
    {
        Require(change.TryGetProperty("values",out var values) && values.ValueKind==JsonValueKind.Object && values.EnumerateObject().Any(),"values에 바꿀 항목과 값을 지정하세요.");
        // 세력이 신분을 맞추므로 먼저 바꾸고, 함께 지정한 신분을 그 뒤에 넣는다.
        foreach(var (field,text) in values.EnumerateObject().Select(p=>{
            var field=ScenarioBook.Fields[table].FirstOrDefault(f=>f.Name==p.Name)??throw new ArgumentException($"{ScenarioBook.TableNames[table]} 표에 없는 항목 「{p.Name}」. scenario_options를 확인하세요.");
            Require(p.Value.ValueKind==JsonValueKind.String,$"{p.Name}: 값은 문자열로 지정하세요.");
            return (field,text:p.Value.GetString()!);
        }).OrderBy(x=>x.field==ScenarioBook.Force || x.field==ScenarioBook.Owner?0:1).ToArray())
        {
            int value=ValueFor(book,field,text);
            if(field==ScenarioBook.Owner)book.SetOwner(id,value,false);
            else if(field==ScenarioBook.Force)book.SetForce(id,value);
            else book.Set(table,id,field,value);
        }
    }
    static void ChangeScenario(ScenarioBook book,JsonElement change)
    {
        Require(change.ValueKind==JsonValueKind.Object && change.EnumerateObject().All(p=>p.Name is "table" or "action" or "id" or "city" or "values"),"변경 항목의 형식을 확인하세요.");
        var table=Editable(book,Str(change,"table"));
        string action=Str(change,"action")??"set";
        bool listed=ScenarioBook.Listed(table);
        int Row()=>PickRow(book,table,Str(change,"id"));
        switch(action)
        {
            case "set":SetValues(book,table,Row(),change);break;
            case "move" or "bring":
                Require(table==ScenarioTable.Officer,"이동은 장수 표에서만 합니다.");
                book.Move(Row(),PickCity(book,Str(change,"city")),action=="bring");
                break;
            case "owner_with_officers":
                Require(table==ScenarioTable.City && change.TryGetProperty("values",out var owner) && owner.ValueKind==JsonValueKind.Object
                    && owner.EnumerateObject().Count()==1 && Str(owner,ScenarioBook.Owner.Name)!=null,"도시 표에서 values에 세력만 지정하세요.");
                book.SetOwner(Row(),ValueFor(book,ScenarioBook.Owner,Str(change.GetProperty("values"),ScenarioBook.Owner.Name)!),true);
                break;
            case "add":
                Require(listed,"기록 추가는 외교, 혼인, 원수 표에서만 합니다.");
                SetValues(book,table,book.Add(table),change);
                break;
            case "delete":
                Require(listed,"기록 삭제는 외교, 혼인, 원수 표에서만 합니다.");
                book.Delete(table,Row());
                break;
            case "reset":
                Require(table==ScenarioTable.City && Row()>ScenarioSource.NativeCities,"풍운이 더한 도시만 기본값으로 되돌립니다.");
                book.RemoveCity(Row());
                break;
            default:throw new ArgumentException("action은 "+string.Join(", ",ScenarioActions)+" 중 하나입니다.");
        }
    }

    static IEnumerable<object> Differences(ScenarioBook old,ScenarioBook book)
    {
        foreach(var table in TablesOf(book))
            foreach(int id in old.Ids(table).Union(book.Ids(table)).Order())
            {
                var changes=ScenarioBook.Fields[table].Where(f=>old.Get(table,id,f)!=book.Get(table,id,f))
                    .Select(f=>new{field=f.Name,before=old.Describe(f,old.Get(table,id,f)),after=book.Describe(f,book.Get(table,id,f))}).ToArray();
                if(changes.Length>0)yield return new{table=ScenarioBook.TableNames[table],id=ScenarioBook.Listed(table)?id+1:id,name=book.RowName(table,id),changes,
                    alsoChanges=book.Sharing(table,id).Select(e=>$"{e.Year}년 {e.Month}월 {e.Name}").ToArray()};
            }
    }

    object Scenarios(string name,JsonElement args)
    {
        var source=new ScenarioSource(GameRoot);
        if(name=="scenario_list")return new{scenarios=source.Entries.Select(Describe)};
        string wanted=Str(args,"scenario")!;
        var entry=source.Entries.FirstOrDefault(e=>IdOf(e)==wanted)??throw new ArgumentException("scenario_list에서 id를 확인하세요.");
        string revision=Digest(new{wanted,files=new[]{source.PathOf(entry.File),CommonFile,source.NamePath,source.DescriptionPath}.Select(p=>new{p,hash=Hash(File.ReadAllBytes(p))})});
        if(name=="scenario_create")
        {
            string title=Str(args,"name")!.Trim(),text=Str(args,"description")!.Replace("\r\n","\n");
            int year=Num(args,"year",entry.Year),month=Num(args,"month",entry.Month);
            Require(entry.Fact || (year,month)==(entry.Year,entry.Month),"시작 날짜는 사실 시나리오를 바탕으로 할 때만 바꿀 수 있습니다.");
            ScenarioBook.CheckCreate(source,entry,year,month,title,text);
            // The file list is part of the token, so a repeated confirm cannot create a second copy.
            string creation=Digest(new{operation=name,revision,title,text,year,month,files=source.Entries.Select(e=>e.File).Distinct()});
            bool create=Confirmed(args,creation);
            int number=create?ScenarioBook.Create(source,entry,year,month,title,text):0;
            return new{applied=create,token=creation,from=Describe(entry),name=title,year,month,
                created=create?Describe(source.Entries.First(e=>e.File==number)):null,note="게임에서 고르려면 scenario_menu로 메뉴에 넣어야 합니다."};
        }
        if(name is "scenario_menu" or "scenario_delete")
        {
            Require(entry.User,"유저 시나리오만 다룰 수 있습니다.");
            bool remove=name=="scenario_delete",show=!remove && args.GetProperty("show").GetBoolean();
            Require(remove || entry.Error==null,entry.Error??"");
            Require(remove || entry.Listed!=show,show?"이미 게임 메뉴에 있습니다.":"게임 메뉴에 없는 시나리오입니다.");
            string request=Digest(new{operation=name,revision,show});
            bool run=Confirmed(args,request);
            string? kept=null;
            if(run && remove)kept=ScenarioBook.Delete(source,entry);
            else if(run)ScenarioBook.Show(source,entry,show);
            return new{applied=run,token=request,scenario=Describe(entry),inMenu=remove?null:(bool?)show,deleted=run && remove,backup=kept};
        }
        var book=new ScenarioBook(source,entry);
        if(name=="scenario_options")return new{scenario=Describe(entry),tables=TablesOf(book).Select(t=>new{table=ScenarioBook.TableNames[t],
            actions=ScenarioBook.Listed(t)?["set","add","delete"]:t switch{ScenarioTable.Officer=>["set","move","bring"],ScenarioTable.City=>new[]{"set","owner_with_officers","reset"},_=>["set"]},
            fields=ScenarioBook.Fields[t].Select(f=>new{name=f.Name,min=f.Min,max=f.Choice==ScenarioChoice.City?source.Towns.Length:f.Max,
                choices=f.Choice switch{ScenarioChoice.Number=>null,ScenarioChoice.Officer=>["장수 번호나 이름"],
                    // 군주가 없는 빈 세력 번호는 이름이 없어 뺀다.
                    ScenarioChoice.Force=>book.Choices(f).Where(c=>c.Value==0 || book.Lord(c.Value)!=0).Select(c=>$"{c.Value} {c.Text}").ToArray(),
                    _=>book.Choices(f).Select(c=>$"{c.Value} {c.Text}").ToArray()}})}),
            note=book.Fact?"사실 시나리오는 연표를 함께 써서 다른 사실 시나리오도 바뀔 수 있습니다. 외교는 편집할 수 없습니다.":null};
        if(name=="scenario_search")
        {
            var table=Editable(book,Str(args,"table"));
            string query=(Str(args,"query")??"").Trim();
            int offset=Num(args,"offset",0),limit=Num(args,"limit",30);
            var fields=ScenarioBook.Fields[table];
            string Number(int id)=>$"{(ScenarioBook.Listed(table)?id+1:id)}";
            int[] found=[..book.Ids(table).Where(id=>query.Length==0 || Number(id)==query || book.RowName(table,id).Contains(query) ||
                fields.Any(f=>f.Choice!=ScenarioChoice.Number && book.Describe(f,book.Get(table,id,f)).Contains(query)))];
            return new{revision,scenario=Describe(entry),book.Description,heroes=book.Heroes.Select(source.PersonName),total=found.Length,offset,
                rows=found.Skip(offset).Take(limit).Select(id=>new{id=Number(id),name=book.RowName(table,id),
                    values=fields.ToDictionary(f=>f.Name,f=>book.Describe(f,book.Get(table,id,f)))})};
        }

        Require(revision==Str(args,"revision"),"시나리오가 바뀌었습니다. 다시 검색하세요.");
        var clean=new ScenarioBook(source,entry);
        if(args.TryGetProperty("changes",out var changes))
            book.Edit(()=>{foreach(var change in changes.EnumerateArray())ChangeScenario(book,change);});
        if(Str(args,"name") is {} newName){Require(entry.User,"원작의 이름은 바꿀 수 없습니다.");book.Name=newName.Trim();}
        if(Str(args,"description") is {} newText){Require(entry.User,"원작의 설명은 바꿀 수 없습니다.");book.Description=newText.Replace("\r\n","\n");}
        if(Str(args,"heroes") is {} heroes)
        {
            int[] picked=[..Split(heroes).Select(h=>Pick(h,People(source),"주인공"))];
            Require(picked.Length==book.Heroes.Length,$"주인공은 {book.Heroes.Length}명을 모두 지정하세요.");
            picked.CopyTo(book.Heroes,0);
        }
        Require(book.Dirty,"변경 사항이 없습니다.");
        if(entry.User)ScenarioBook.CheckText(book.Name,book.Description);
        var findings=book.Check();
        var blocked=findings.Where(f=>f.Blocks).Select(f=>f.Text).ToArray();
        Require(blocked.Length==0,"저장할 수 없습니다. "+string.Join(" / ",blocked.Take(10)));
        var known=clean.Check().Select(f=>f.Text).ToHashSet();
        var statuses=ScenarioBook.Status;
        var diffs=Differences(clean,book).ToArray();
        var leaders=book.Fact?[]:book.LeaderChanges().Select(p=>new{id=p.Key,name=source.PersonName(p.Key),
            before=source.Statuses[book.Get(ScenarioTable.Officer,p.Key,statuses)],after=source.Statuses[p.Value]}).ToArray();
        var about=new{name=book.Name,description=book.Description,heroes=book.Heroes.Select(source.PersonName).ToArray()};
        string token=Digest(new{operation=name,revision,diffs,leaders,about});
        bool apply=Confirmed(args,token);
        string? backup=apply?book.Save(out _):null;
        return new{applied=apply,token,scenario=Describe(entry),about,diffs,leadersFixed=leaders,warnings=findings.Select(f=>f.Text).Where(t=>!known.Contains(t)),backup,
            note="새로 시작하는 게임에만 적용됩니다."};
    }
}
