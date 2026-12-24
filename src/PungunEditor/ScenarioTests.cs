#if EDITOR_TESTS
using System.Diagnostics;

namespace Wind;

// 게임 폴더의 시나리오와 글 파일만 사본으로 옮겨 검사한다. 원본은 읽기만 한다.
static class ScenarioTests
{
    const ScenarioTable Officers=ScenarioTable.Officer,Cities=ScenarioTable.City;

    internal static ScenarioSource Copy(string game,string output)
    {
        string root=Path.Combine(output,"scenario-"+Guid.NewGuid().ToString("N"));
        void Take(string path){string to=Path.Combine(root,path);Directory.CreateDirectory(Path.GetDirectoryName(to)!);File.Copy(Path.Combine(game,path),to);}
        foreach(string file in Directory.EnumerateFiles(Path.Combine(game,"0010_PK"),"scenario???.bin"))Take(Path.GetRelativePath(game,file));
        foreach(string file in new[]{"0010_PK/fixdata.bin","0001_PK_KR/data_msg.bin","0001_PK_KR/GameMsg.bin","scripts/mods/s8.pungun/cities.json"})Take(file);
        return new(root);
    }

    internal static void Run(string game,string output,Action<string> log)
    {
        var clock=Stopwatch.StartNew();
        void Done(string text){log($"{text} {clock.ElapsedMilliseconds}ms");clock.Restart();}
        var source=Copy(game,output);
        Done("자료 읽기");
        Files(source);Done("파일 왕복");
        Texts(source);Done("글 파일");
        Books(source,log);Done("모든 시나리오 열기");
        Fixed(source);Done("IF 편집");
        Timeline(source);Done("사실 연표 편집");
        AddedCities(source);Done("추가 도시");
        Users(source,log);Done("유저 시나리오");
    }
    internal static void Window(string game,string output)
    {
        ApplicationConfiguration.Initialize();
        Editor.ScenarioWindow.Test(Copy(game,output),new(game),new(game,67),output);
    }

    static void Files(ScenarioSource source)
    {
        foreach(string path in Directory.EnumerateFiles(Path.Combine(source.Root,"0010_PK"),"scenario*.bin"))
        {
            byte[] bytes=File.ReadAllBytes(path);
            var file=new ScenarioFile(bytes);
            Require(file.Encode().SequenceEqual(bytes),"그대로 저장하면 원본과 같아야 함 "+path);
            file.Row(Officers,5)[8]^=1;
            var again=new ScenarioFile(file.Encode());
            Require(again.Data.SequenceEqual(file.Data) && again.Info.Zip(file.Info).All(p=>p.First.SequenceEqual(p.Second)),"고친 본문 다시 읽기 "+path);
            // 이름과 설명 칸을 다시 쓰면 의형제와 능력치처럼 편집기가 모르는 기록도 그대로 남아야 한다.
            if(file.Text is not {} text)continue;
            byte[][] before=[..file.Info.Select(b=>(byte[])b.Clone())];
            file.Text=text;
            Require(file.Info.Zip(before).All(p=>p.First.SequenceEqual(p.Second)),"유저 시나리오 글 왕복 "+path);
        }
    }

    static void Texts(ScenarioSource source)
    {
        byte[] names=File.ReadAllBytes(source.NamePath),texts=File.ReadAllBytes(source.DescriptionPath);
        string[] before=Workspace.Names(source.Root);
        int free=ScenarioText.Slots.First(n=>before[ScenarioText.Names+n]=="");
        byte[] changed=ScenarioText.SetNames(names,new Dictionary<int,string>{[ScenarioText.Names+free]="시험 이름"});
        File.WriteAllBytes(source.NamePath,changed);
        string[] after=Workspace.Names(source.Root);
        Require(after.Length==before.Length && after.Index().All(p=>p.Item==(p.Index==ScenarioText.Names+free?"시험 이름":before[p.Index])),"이름 한 칸만 바뀜");
        File.WriteAllBytes(source.NamePath,names);
        const string text="첫 줄 {관우}와 [신야]\n둘째 줄 ■12 끝";
        byte[] described=ScenarioText.SetDescriptions(texts,new Dictionary<int,string>{[free]=text});
        Require(ScenarioText.Description(described,free)==text,"설명 왕복");
        for(int i=0;i<150;i+=7)if(i!=free)Require(ScenarioText.Description(described,i)==ScenarioText.Description(texts,i),"다른 설명 유지");
    }

    static void Books(ScenarioSource source,Action<string> log)
    {
        Require(source.Entries.Count(e=>e.Fact)==55,"사실 시나리오 55개");
        foreach(var entry in source.Entries)
        {
            Require(entry.Error==null && entry.Name.Length>0,"이름 "+entry);
            var book=new ScenarioBook(source,entry);
            foreach(var table in ScenarioBook.Fields.Keys)foreach(int id in book.Ids(table))foreach(var field in ScenarioBook.Fields[table])
                Require(book.Get(table,id,field) is var value && value<=field.Max,$"{entry.Name} {table} {id} {field.Name}={value}");
            Require(!book.Dirty && book.Ids(Cities).Take(51).All(id=>book.HasRow(Cities,id)),"도시 51곳 "+entry.Name);
            if(!entry.Fact || entry.Slot%20==0)log($"  {entry.File:D3} {entry.Year}.{entry.Month} {entry.Name}: 장수 {book.Ids(Officers).Length}, 세력 {book.Ids(ScenarioTable.Force).Length}, 자동 신분 {book.LeaderChanges().Count}, 검사 {book.Check().Count} 막힘 {book.Check().Count(f=>f.Blocks)}");
        }
    }

    static ScenarioBook Again(ScenarioBook book)=>new(book.Source,book.Source.Entries.First(e=>e.File==book.Entry.File && e.Slot==book.Entry.Slot));

    static void Fixed(ScenarioSource source)
    {
        var entry=source.Entries.First(e=>e.File==3);
        var book=new ScenarioBook(source,entry);
        byte[] original=File.ReadAllBytes(source.PathOf(3));
        int[] forces=book.Ids(ScenarioTable.Force);
        int city=book.Ids(Cities).First(id=>book.Get(Cities,id,ScenarioBook.Owner)==forces[0]);
        int[] stationed=[..book.Ids(Officers).Where(id=>book.Get(Officers,id,ScenarioBook.Place)==city && book.Get(Officers,id,ScenarioBook.Force)==forces[0] && book.Get(Officers,id,ScenarioBook.Status) is >=2 and <=7)];
        book.Edit(()=>book.SetOwner(city,forces[1],true));
        Require(stationed.All(id=>book.Get(Officers,id,ScenarioBook.Force)==forces[1]),"도시와 함께 옮긴 장수");
        Require(book.Dirty && book.Undo() && !book.Dirty,"실행 취소");
        int moved=book.Ids(Officers).First(id=>book.Get(Officers,id,ScenarioBook.Status)==10);
        book.Edit(()=>{book.SetOwner(city,forces[1],true);book.Set(Officers,moved,ScenarioBook.Force,forces[1]);book.Set(Officers,moved,ScenarioBook.Place,city);book.Set(Officers,moved,ScenarioBook.Status,7);});
        book.Heroes[0]=147;
        string backup=book.Save(out _);
        var again=Again(book);
        Require(again.Get(Cities,city,ScenarioBook.Owner)==forces[1] && again.Get(Officers,moved,ScenarioBook.Force)==forces[1] && again.Heroes[0]==147,"저장한 값");
        Require(again.File.Info[entry.Slot][17+city-1]==source.Forces[forces[1]].Color,"메뉴 지도 색");
        Require(U(again.File.Row(Officers,moved-1).ToArray(),2)==entry.Year,"새 세력에 들어간 날짜");
        Transactions.Restore(backup);
        Require(File.ReadAllBytes(source.PathOf(3)).SequenceEqual(original),"백업 복원");
        try{book.Set(Cities,city,ScenarioBook.Owner,121);throw new Exception("범위 밖 세력");}catch(InvalidDataException){}
        int row=0;
        book=new(source,entry);
        book.Edit(()=>row=book.Add(ScenarioTable.Marriage));
        Require(book.Ids(ScenarioTable.Marriage).Contains(row),"빈 혼인 기록 보이기");
        try{book.Save(out _);throw new Exception("빈 혼인 기록 저장");}catch(InvalidDataException){}
        Require(book.Undo() && !book.Ids(ScenarioTable.Marriage).Contains(row),"빈 혼인 기록 취소");
    }

    static void Timeline(ScenarioSource source)
    {
        var facts=source.Entries.Where(e=>e.Fact).OrderBy(e=>e.Date).ToArray();
        var entry=facts.First(e=>e.Year==200);
        var book=new ScenarioBook(source,entry);
        // 관우는 200년에 유비 세력, 여포는 이미 사망이다.
        Require(book.Get(Officers,147,ScenarioBook.Status)!=13 && source.PersonName(147)=="관우","200년 관우");
        int city=book.Ids(Cities).First(id=>book.Get(Cities,id,ScenarioBook.Owner)>0),owner=book.Get(Cities,city,ScenarioBook.Owner),other=book.Ids(ScenarioTable.Force).First(f=>f!=owner);
        var shared=book.Sharing(Cities,city);
        var before=facts.Where(e=>e!=entry).ToDictionary(e=>e.Slot,e=>new ScenarioBook(source,e).Get(Cities,city,ScenarioBook.Owner));
        book.Edit(()=>book.SetOwner(city,other,false));
        string backup=book.Save(out _);
        foreach(var e in facts)
        {
            int now=new ScenarioBook(source,e).Get(Cities,city,ScenarioBook.Owner);
            Require(now==(e==entry||shared.Contains(e)?other:before[e.Slot]),"함께 쓰는 시나리오 범위 "+e.Name);
            if(now==other)Require(new ScenarioBook(source,e).File.Info[e.Slot][17+city-1]==source.Forces[other].Color,"연표 지도 색");
        }
        Transactions.Restore(backup);
    }

    static void AddedCities(ScenarioSource source)
    {
        Require(source.Towns.Length>51,"추가 도시 목록");
        int extra=source.Towns[^1].Id;
        var population=ScenarioBook.Fields[Cities][2];
        foreach(var entry in new[]{source.Entries.First(e=>e.File==3),source.Entries.First(e=>e.Fact && e.Year==200)})
        {
            var book=new ScenarioBook(source,entry);
            int force=book.Ids(ScenarioTable.Force)[0],officer=book.Ids(Officers).First(id=>book.Get(Officers,id,ScenarioBook.Status)==10);
            Require(!book.HasRow(Cities,extra) && book.Get(Cities,extra,ScenarioBook.Owner)==0 && book.Get(Cities,extra,population)>0,"풍운 기본값");
            byte[] natives=book.File.All(Cities)[..(1740*41)].ToArray();
            book.Edit(()=>{
                book.Set(Cities,extra,ScenarioBook.Owner,force);book.Set(Cities,extra,population,123456);book.Set(Cities,52,population,65432);
                book.Set(Officers,officer,ScenarioBook.Force,force);book.Set(Officers,officer,ScenarioBook.Place,extra);book.Set(Officers,officer,ScenarioBook.Status,3);
            });
            Require(book.Get(Cities,extra,ScenarioBook.Corps)==1,"주인이 생기면 첫 군단");
            if(entry.Fact)Require(book.File.All(Cities)[..(1740*41)].SequenceEqual(natives),"원작 연표 줄 유지");
            string backup=book.Save(out _);
            var again=Again(book);
            Require(again.Get(Cities,extra,ScenarioBook.Owner)==force && again.Get(Cities,extra,population)==123456 && again.Get(Cities,52,population)==65432
                && again.Get(Officers,officer,ScenarioBook.Place)==extra,"추가 도시 저장");
            if(entry.Fact)
            {
                var facts=source.Entries.Where(e=>e.Fact).ToArray();
                Require(facts.All(e=>new ScenarioBook(source,e).HasRow(Cities,extra)==(e.Date>=entry.Date)),"추가 도시 기록은 그 날짜부터");
            }
            again.Edit(()=>again.RemoveCity(extra));
            Require(!again.HasRow(Cities,extra) && again.HasRow(Cities,52),"추가 도시를 기본값으로");
            Transactions.Restore(backup);
        }
    }

    static void Users(ScenarioSource source,Action<string> log)
    {
        byte[] names=File.ReadAllBytes(source.NamePath),texts=File.ReadAllBytes(source.DescriptionPath);
        foreach(var entry in source.Entries.Where(e=>e.User && e.Listed).ToArray())ScenarioBook.Show(source,entry,false);
        byte[] cleanNames=File.ReadAllBytes(source.NamePath);
        var fact=source.Entries.First(e=>e.Fact && e.Year==200);
        ScenarioEntry Find(int number)=>source.Entries.Single(e=>e.File==number);
        int made=ScenarioBook.Create(source,fact,fact.Year,fact.Month,"검사 시나리오","{관우}의 이야기\n둘째 줄");
        var user=Find(made);
        Require(user is {Listed:false,Type:2,Year:200,Name:"검사 시나리오"},"새 유저 시나리오");
        var old=new ScenarioBook(source,fact);
        var now=new ScenarioBook(source,user);
        int different=0;
        foreach(int id in old.Ids(Officers))foreach(var field in ScenarioBook.Fields[Officers])if(old.Get(Officers,id,field)!=now.Get(Officers,id,field)){if(now.Get(Officers,id,ScenarioBook.Status) is not (12 or 13))log($"  {source.PersonName(id)} {id} {source.People[id].Birth}~{source.People[id].Death} {field.Name}: {old.Get(Officers,id,field)} -> {now.Get(Officers,id,field)}, 신분 {old.Get(Officers,id,ScenarioBook.Status)} -> {now.Get(Officers,id,ScenarioBook.Status)}");different++;break;}
        foreach(int id in old.Ids(Cities).Take(51))foreach(var field in ScenarioBook.Fields[Cities])Require(old.Get(Cities,id,field)==now.Get(Cities,id,field),"펼친 도시");
        foreach(int id in old.Ids(ScenarioTable.Item))Require(old.Get(ScenarioTable.Item,id,ScenarioBook.Fields[ScenarioTable.Item][0])==now.Get(ScenarioTable.Item,id,ScenarioBook.Fields[ScenarioTable.Item][0]),"펼친 명품");
        Require(old.Ids(ScenarioTable.Force).SequenceEqual(now.Ids(ScenarioTable.Force)),"펼친 세력");
        log($"  사실과 다르게 펼쳐진 장수 {different}명, 검사 {now.Check().Count}건");
        ScenarioBook.Show(source,user,true);
        user=Find(made);
        Require(user.Listed && source.Name(ScenarioText.Names+user.Text)=="검사 시나리오","메뉴에 켜기");
        now=new(source,user){Name="바꾼 이름",Description="바꾼 설명"};
        now.Save(out _);
        source.Refresh();user=Find(made);
        Require(user is {Listed:true,Name:"바꾼 이름"} && ScenarioText.Description(File.ReadAllBytes(source.DescriptionPath),user.Text)=="바꾼 설명","켠 채 이름 바꾸기");
        byte[] exported=ScenarioBook.Export(source,user);
        int copied=ScenarioBook.Import(source,exported);
        Require(copied!=made && Find(copied) is {Listed:false,Name:"바꾼 이름"},"가져오기");
        int again=ScenarioBook.Create(source,user,0,0,"다시 만들기","");
        Require(Find(again) is {Year:200,Type:2},"유저 바탕");
        string backup=ScenarioBook.Delete(source,user);
        Require(!File.Exists(source.PathOf(made)) && Workspace.Names(source.Root)[ScenarioText.Names+user.Text]=="","지우기");
        Require(ScenarioText.SetNames(cleanNames,new Dictionary<int,string>()).SequenceEqual(File.ReadAllBytes(source.NamePath)),"끈 뒤 이름 파일 원래대로");
        Transactions.Restore(backup);source.Refresh();
        Require(Find(made).Name=="바꾼 이름","지운 시나리오 복원");
        try{ScenarioBook.Create(source,fact,200,1,new string('가',24),"");throw new Exception("긴 이름");}catch(InvalidDataException){}
        File.WriteAllBytes(source.NamePath,names);File.WriteAllBytes(source.DescriptionPath,texts);
    }
}

sealed partial class Editor
{
    internal sealed partial class ScenarioWindow
    {
        internal static void Test(ScenarioSource source,OfficerFaces faces,ScenarioMapArt art,string output)
        {
            using var form=new ScenarioWindow(source,faces,art);
            form.Show();Application.DoEvents();
            void Shot(Form window,string name)
            {
                Application.DoEvents();window.Refresh();Application.DoEvents();
                using var image=new Bitmap(window.Width,window.Height);
                window.DrawToBitmap(image,new(Point.Empty,window.Size));
                image.Save(Path.Combine(output,$"scenario-{name}.png"));
            }
            void Choose(ScenarioField field,int value){var combo=(ComboBox)form.inputs[(form.table,field)];combo.SelectedIndex=combo.Items.Cast<Choice>().ToList().FindIndex(c=>c.Value==value);Application.DoEvents();}
            void Find(string text,int id){form.search.Text=text;Application.DoEvents();form.Fill([id]);Require(form.Picked is [var one] && one==id,"고르기 "+text);}

            form.ListScenarios(source.Entries.First(e=>e.Fact && e.Year==200));
            void Press(Point at,MouseButtons button=MouseButtons.Left)
            {
                typeof(Control).GetMethod("OnMouseDown",System.Reflection.BindingFlags.Instance|System.Reflection.BindingFlags.NonPublic)!.Invoke(form.map,[new MouseEventArgs(button,1,at.X,at.Y,0)]);
                Application.DoEvents();
            }
            Shot(form,"map");
            foreach(var town in source.Towns){Press(form.map!.PlaceOf(town.Id));Require(form.city==town.Id && form.heading.Text.Contains(town.Name),"지도에서 고르기 "+town.Name);}
            form.search.Text="관우";
            Require(form.Residents is [147] && form.book is {} at && form.city==at.Get(ScenarioTable.Officer,147,ScenarioBook.Place),"장수로 도시 찾기");
            Shot(form,"map-city");
            int brush=form.book!.Get(ScenarioTable.Officer,147,ScenarioBook.Force),blank=source.Towns.First(t=>form.book.Get(ScenarioTable.City,t.Id,ScenarioBook.Owner)==0).Id;
            form.map!.Hold(brush);
            Press(form.map.PlaceOf(blank));
            Require(form.book.Get(ScenarioTable.City,blank,ScenarioBook.Owner)==brush,"세력으로 칠하기");
            Press(form.map.PlaceOf(1),MouseButtons.Right);
            Require(form.map.Brush==ScenarioMap.NoBrush && form.book.Get(ScenarioTable.City,1,ScenarioBook.Owner)!=brush,"붓 내려놓기");
            form.MoveOfficers([147],blank,false);
            Require(form.book.Get(ScenarioTable.Officer,147,ScenarioBook.Place)==blank && form.city==blank && form.residents.Items.Contains(147),"장수 옮기기");
            Shot(form,"map-painted");
            while(form.book.Undo()){}
            Require(!form.book.Dirty,"지도 편집 되돌리기");
            form.ListScenarios(source.Entries.First(e=>e.File==51));
            Shot(form,"map-many");
            form.ListScenarios(source.Entries.First(e=>e.Fact && e.Year==200));
            form.WindowState=FormWindowState.Normal;form.Size=form.MinimumSize;
            Shot(form,"map-small");
            form.WindowState=FormWindowState.Maximized;
            form.Open(ScenarioTable.Officer);
            Find("관우",147);
            Require(form.portrait.Image!=null && form.hint.Text.Length>0,"장수 표시");
            Shot(form,"officer");
            int force=form.book!.Ids(ScenarioTable.Force).First(f=>f!=form.book.Get(ScenarioTable.Officer,147,ScenarioBook.Force));
            Choose(ScenarioBook.Force,force);
            Require(form.book.Get(ScenarioTable.Officer,147,ScenarioBook.Force)==force && form.save.Enabled,"세력 바꾸기");
            form.Undo();
            Require(!form.book.Dirty && !form.save.Enabled,"되돌리기");

            form.ListScenarios(source.Entries.First(e=>e.File==3));
            form.Open(ScenarioTable.City);
            form.search.Text="";
            int extra=source.Towns[51].Id;
            form.Fill([extra]);
            Choose(ScenarioBook.Owner,force);
            ((NumericUpDown)form.inputs[(ScenarioTable.City,ScenarioBook.Fields[ScenarioTable.City][2])]).Value=77777;
            Require(form.book!.Get(ScenarioTable.City,extra,ScenarioBook.Owner)==force && form.inputs[(ScenarioTable.City,Reset)].Enabled,"추가 도시 주인");
            Shot(form,"city");
            form.Fill([1,2,3]);
            ((NumericUpDown)form.inputs[(ScenarioTable.City,ScenarioBook.Fields[ScenarioTable.City][3])]).Value=4321;
            Require(new[]{1,2,3}.All(id=>form.book.Get(ScenarioTable.City,id,ScenarioBook.Fields[ScenarioTable.City][3])==4321),"여러 줄 함께 바꾸기");
            form.Fill([extra]);
            ((Button)form.inputs[(ScenarioTable.City,Reset)]).PerformClick();
            Require(!form.book.HasRow(ScenarioTable.City,extra),"추가 도시 기본값");
            foreach(var kind in Tables){form.Open(kind);Application.DoEvents();Require(form.visible.Length>0 && form.inputs.Count>0,"표 "+kind);Shot(form,kind.ToString().ToLowerInvariant()+"-list");}
            form.AddRow();
            Require(form.Picked.Length==1 && form.book.Check().Any(f=>f.Blocks),"빈 원수 기록");
            Shot(form,"added");
            form.DeleteRows();
            while(form.book.Undo()){}
            Require(!form.book.Dirty,"모두 되돌리기");
            form.showInfo=true;form.Present();
            Shot(form,"info");
            using(var window=new NewScenarioWindow(source,form.book.Entry)){window.Show();Shot(window,"new");}
            form.ListScenarios(source.Entries.First(e=>e.File==108));
            using(var window=new FindingWindow(form.book.Check())){window.Show();Shot(window,"check");}
            form.ListScenarios(source.Entries.First(e=>e.User));
            form.showInfo=true;form.Present();
            form.nameBox.Text="새 이름";
            Require(form.book.Dirty,"유저 시나리오 이름 바꾸기");
            form.nameBox.Text=form.book.Entry.Name;
            Shot(form,"user");
        }
    }
}
#endif
