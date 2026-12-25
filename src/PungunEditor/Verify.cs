#if EDITOR_TESTS
namespace Wind;

static class Verify
{
    static void CheckDiscovery(string output)
    {
        string root = Path.Combine(output, "discovery-" + Guid.NewGuid().ToString("N"));
        string preference = Path.Combine(root, "mod-path.txt");
        string portable = Path.Combine(root, "editor");
        string steam = Path.Combine(root, "Steam");
        string library = Path.Combine(root, "두 번째 라이브러리");
        string apps = Path.Combine(library, "steamapps");
        string game = Path.Combine(apps, "common", "SAN8 Remake");
        string registered = Path.Combine(root, "registered");

        string Install(string dir)
        {
            string mod = Path.Combine(dir, "scripts", "mods", "s8.pungun");
            Directory.CreateDirectory(mod);
            File.WriteAllText(Path.Combine(mod, "mod.json"), "{}");

            return mod;
        }

        string? Detect() => ModDiscovery.Locate(preference, portable, [registered], [steam]);
        string test = Install(Path.Combine(root, "scheme-battle-test", "game"));
        string libraryMod = Install(game);
        string registryMod = Install(registered);
        Directory.CreateDirectory(Path.Combine(steam, "steamapps"));

        string vdf = Path.Combine(steam, "steamapps", "libraryfolders.vdf");
        string escaped = library.Replace(@"\", @"\\");
        File.WriteAllText(vdf, "\"1\"\n{\n\t\"path\"\t\"" + escaped + "\"\n}");
        File.WriteAllText(Path.Combine(apps, "appmanifest_2288150.acf"), "\"installdir\" \"SAN8 Remake\"");
        Require(Detect() == test, "missing executable / test fallback");
        File.WriteAllText(Path.Combine(game, "SAN8RPK.exe"), "");
        Require(Detect() == libraryMod, "secondary Steam library");
        File.WriteAllText(vdf, "\"1\" \"" + escaped + "\"");
        Require(Detect() == libraryMod, "legacy Steam library");
        File.WriteAllText(Path.Combine(registered, "SAN8RPK.exe"), "");
        Require(Detect() == registryMod, "registry priority");

        string adjacent = Install(root);
        Require(Detect() == adjacent, "portable priority");
        File.WriteAllText(preference, libraryMod + @"\");
        Require(Detect() == libraryMod, "manual priority");
        File.WriteAllText(preference, Path.Combine(root, "missing"));
        Require(Detect() == adjacent, "stale preference");
    }

    static void CheckSoldiers(string source, string output)
    {
        string root = Path.Combine(output, "soldier-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(Path.Combine(root, "assets/data"));
        string file = Path.Combine(root, "assets/data/technique-balance.json");
        File.Copy(source, file);

        var book = new SoldierBook(root, Path.GetFullPath("out/scheme-battle-test/game/0010_PK/fixdata.bin"));
        Require(book.Rows.Count == 6 && book.Linked("s8_unique_mobilization", 25), "default catalog");
        ApplicationConfiguration.Initialize();

        using (var form = new Editor.SoldierWindow(book))
        {
            form.Show();
            Application.DoEvents();
            form.CheckExisting();
            using var image = new Bitmap(form.Width, form.Height);
            form.DrawToBitmap(image, form.ClientRectangle);
            image.Save(Path.Combine(output, "soldiers.png"));
            form.Close();
        }

        const string unique = "s8_unique_mobilization";
        string common = book.Keys.First(k => book.Name(k) == "마갑");
        var unit = book.Add() with { Name = "시험기병", Description = "새 설명", Base = 5, Model = 8 };
        book.Rows[6] = unit;
        book.Add();
        book.Add();

        bool rejected = false;
        try { book.Add(); } catch (InvalidOperationException) { rejected = true; }
        Require(rejected, "unexpected slot 30");
        book.Toggle(unique, 25);
        book.Toggle(unique, 20);
        book.Toggle(common, 20);
        book.Toggle(unique, 27);
        book.Toggle(common, 27);
        book.SetIntro(common, "새 소개");

        var backup = book.Save();
        var check = new SoldierBook(root);
        Require(check.Rows.Count == 9 && check.Rows[6] == unit && check.Intro(common) == "새 소개" &&
            !check.Linked(common, 20) && check.Linked(unique, 20) && check.Linked(common, 27) &&
            check.Linked(unique, 27) &&
            check.Linked(unique, 23) && !check.Linked(unique, 25), "soldier roundtrip");
        File.Copy(file, Path.Combine(output, "custom.json"), true);
        Require(check.Existing[0]
            == new S8.Titles.SoldierOverride(1, Attack: 142, Initiative: 0, Damage: 130, Range: 2, Name: "보병시험") &&
            check.Existing[15] == new S8.Titles.SoldierOverride(16, Cost: 0) &&
            check.Existing[19] == new S8.Titles.SoldierOverride(20, Defense: 155), "병종별 수치 보존");
        for (int i = 0; i < 20; i++) check.Existing[i] = new(i+1);

        var reset = check.Save();
        Require(!File.ReadAllText(file).Contains("soldierOverrides"), "기본값 복구");
        Transactions.Restore(reset);
        Transactions.Restore(backup);
        Require(File.ReadAllBytes(file).SequenceEqual(File.ReadAllBytes(source)), "soldier rollback");
    }

    static void CheckOfficers(string mod, string output)
    {
        string game = Path.GetFullPath(Path.Combine(mod, "../../.."));
        string source = Path.Combine(game, "0010_PK/fixdata.bin");
        string root = Path.Combine(output, "officer-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(Path.Combine(root, "0010_PK"));
        Directory.CreateDirectory(Path.Combine(root, "0001_PK_KR"));

        string copy = Path.Combine(root, "0010_PK/fixdata.bin");
        File.Copy(source, copy);
        File.Copy(Path.Combine(game, "0001_PK_KR/data_msg.bin"), Path.Combine(root, "0001_PK_KR/data_msg.bin"));
        byte[] Body(string file) => Payload(new Document(file), false);

        void Rejects(string label, Action run)
        {
            try { run(); } catch (InvalidDataException) { return; }
            throw new Exception("거절하지 않음: " + label);
        }

        var book = new OfficerBook(copy);
        Require(book.NameOf(147) == "관우" && book.Get(147, OfficerBook.Loyalty) == 15 &&
            book.Get(147, OfficerBook.Ambition) == 3, "관우 의리·야망");
        Require(book.NameOf(987) == "여포" && book.Get(987, OfficerBook.Loyalty) == 0 &&
            book.Get(987, OfficerBook.Ambition) == 14, "여포 의리·야망");
        Require(book.Level(147, 1, 1) == 3 && book.Level(147, 1, 5) == 1 && book.Level(147, 2, 24) == 2 &&
            book.Level(147, 2, 1) == 0, "관우 전법·특기");
        Rejects("변경 없는 저장", () => book.Save());
        Rejects("범위 밖 능력", () => book.Set(147, OfficerBook.Abilities[0], 101));

        // 같은 바이트를 쓰는 의리와 야망, 흥미 위쪽의 뜻을 모르는 비트가 서로 섞이지 않는다.
        book.Set(147, OfficerBook.Loyalty, 2);
        Require(book.Get(147, OfficerBook.Ambition) == 3, "야망 보존");
        byte[] before = Body(source);
        var offsets = Workspace.FixedOffsets(before);
        int people = offsets[1], learned = offsets[18];

        // 1000번을 넘으면 줄 순서와 장수 번호가 다르다.
        int RowOf(int id) =>
            Enumerable.Range(1, I(before, people - 4) - 1).Select(i => people + i * 65)
            .First(at => U(before, at) == id);
        int flagged = book.Ids.First(id => (before[RowOf(id) + 51] & 0x10) != 0);
        book.Set(flagged, OfficerBook.Interest, 0);
        book.Set(147, OfficerBook.Abilities[1], 98);
        book.SetLevel(147, 1, 1, 0);
        book.SetLevel(147, 1, 35, 3);
        book.SetLevel(147, 2, 1, 2);
        book.SetLevel(147, 2, 13, 1);
        Require(book.TraitsOf(147) is [2, 70], "관우 기재");
        book.SetTraits(147, [2, 70, 27]);

        string backup = book.Save();
        var again = new OfficerBook(copy);
        Require(again.Get(147, OfficerBook.Loyalty) == 2 && again.Get(147, OfficerBook.Ambition) == 3 &&
            again.Get(147, OfficerBook.Abilities[1]) == 98, "장수 값 왕복");
        Require(again.TraitsOf(147) is [2, 70, 27], "기재 왕복");
        Require(again.Level(147, 1, 1) == 0 && again.Level(147, 1, 35) == 3 && again.Level(147, 2, 1) == 2 &&
            again.Level(147, 2, 13) == 1, "전법·특기 왕복");
        foreach (int id in again.Ids.Where(id => id != 147))
            for (int kind = 1; kind <= 2; kind++)
                for (int n = 1; n <= (kind == 1 ? 35 : 24); n++)
                    if (id % 7 == 0)
                    Require(again.Level(id, kind, n) == book.InitialLevel(id, kind, n), "다른 장수의 전법·특기 보존");

        byte[] after = Body(copy);
        var touched = Enumerable.Range(0, before.Length).Where(i => before[i] != after[i]).ToArray();
        Require(before.Length == after.Length && touched.All(i => i >= RowOf(147) && i < RowOf(147) + 65 ||
            i == RowOf(flagged) + 51 || i >= learned && i < learned + 13001 * 4), "다른 표 보존");
        Require((after[RowOf(flagged) + 51] & 0x1F) == 0x10, "뜻을 모르는 비트 보존");

        int last = 0;
        for (int i = 0, end = 0; i < 13001; i++)
        {
            int officer = U(after, learned + i * 4);
            if (officer == 0) {
                end = 1;
                continue;
            }

            Require(end == 0 && officer >= last, "습득 목록 순서");
            last = officer;
        }

        // 넣었던 것을 손으로 되돌리면 원본과 바이트까지 같아야 한다.
        again.Set(147, OfficerBook.Loyalty, 15);
        again.Set(147, OfficerBook.Abilities[1], 97);
        again.Set(flagged, OfficerBook.Interest, new OfficerBook(source).Get(flagged, OfficerBook.Interest));
        again.SetTraits(147, [2, 70]);
        again.SetLevel(147, 1, 1, 3);
        again.SetLevel(147, 1, 35, 0);
        again.SetLevel(147, 2, 1, 0);
        again.SetLevel(147, 2, 13, 3);

        string second = again.Save();
        Require(Body(copy).SequenceEqual(before), "원래 값 재입력");
        Transactions.Restore(second);
        Transactions.Restore(backup);
        Require(File.ReadAllBytes(copy).SequenceEqual(File.ReadAllBytes(source)), "장수 정보 백업 복원");

        var invalid = new OfficerBook(copy);
        invalid.Set(147, OfficerBook.Birth, 300);
        Rejects("생년이 등장보다 늦음", () => invalid.Save());
        invalid.Reset(147);
        invalid.Set(147, OfficerBook.Portrait, 9999);
        Rejects("없는 얼굴", () => invalid.Save());
        invalid.Reset(147);
        Require(Enumerable.Range(1, OfficerBook.TraitCount)
            .All(n => book.TraitName(n).Length > 0 && book.TraitHelp(n).Length > 0 && !book.TraitHelp(n).Contains('%')),
            "기재 이름과 설명");
        Rejects("없는 기재", () => invalid.SetTraits(147, [71]));
        Rejects("겹친 기재", () => invalid.SetTraits(147, [2, 2]));
        Rejects("네 번째 기재", () => invalid.SetTraits(147, [1, 2, 3, 4]));
        Require(!invalid.Changed(147), "거절한 기재가 남지 않음");
        Rejects("가득 찬 습득 목록", () => {
            foreach (int id in invalid.Ids) for (int n = 1; n <= 35; n++) invalid.SetLevel(id, 1, n, 3);
        });
        Require(invalid.Free == 0, "습득 목록 한도");

        var stale = new OfficerBook(copy);
        stale.Set(147, OfficerBook.Abilities[1], 90);
        File.AppendAllText(copy, "x");
        Rejects("외부 변경", () => {
            try { stale.Save(); } catch (IOException e) { throw new InvalidDataException(e.Message); }
        });

        ApplicationConfiguration.Initialize();
        using var editor = new Editor(mod);
        editor.Show();
        Application.DoEvents();

        using (var image = new Bitmap(editor.Width, editor.Height))
        {
            editor.DrawToBitmap(image, editor.ClientRectangle);
            image.Save(Path.Combine(output, "officer-main.png"));
        }

        using var form = new Editor.OfficerWindow(new OfficerBook(source));
        form.Show();
        Application.DoEvents();
        form.Test(Path.Combine(output, "officers.png"));
        form.Close();
    }

    [STAThread]
    static void Main(string[] args){
        using var log=new StreamWriter(args[2],false,Encoding.UTF8){AutoFlush=true};
        try{
            if (args[0] == "--discovery") {
                CheckDiscovery(Path.GetDirectoryName(Path.GetFullPath(args[2]))!);
                log.WriteLine("Mod discovery PASS");
                return;
            }

            if (args[0] == "--speed") {
                Editor.MeasureAll(Path.GetFullPath(args[1]), Path.GetDirectoryName(Path.GetFullPath(args[2]))!, log,
                    args.ElementAtOrDefault(3) ?? "", args.ElementAtOrDefault(4) ?? "");
                return;
            }

            if (args[0] == "--capture") {
                Editor.CaptureAll(Path.GetFullPath(args[1]), Path.GetDirectoryName(Path.GetFullPath(args[2]))!, log);
                return;
            }

            if (args[0] == "--scenarios") {
                ScenarioTests.Run(Path.GetFullPath(args[1]), Path.GetDirectoryName(Path.GetFullPath(args[2]))!,
                    log.WriteLine);
                log.WriteLine("PASS");
                return;
            }

            if (args[0] == "--scenario-window") {
                ScenarioTests.Window(Path.GetFullPath(args[1]), Path.GetDirectoryName(Path.GetFullPath(args[2]))!);
                log.WriteLine("PASS");
                return;
            }

            if (args[0] == "--officers") {
                CheckOfficers(Path.GetFullPath(args[1]), Path.GetDirectoryName(Path.GetFullPath(args[2]))!);
                log.WriteLine("Officer editor PASS");
                return;
            }

            if (args[0] == "--soldiers") {
                CheckSoldiers(args[1], Path.GetDirectoryName(Path.GetFullPath(args[2]))!);
                log.WriteLine("Soldier editor PASS");
                return;
            }

            string mod=Path.GetFullPath(args[0]), saves=args[1];
            if(args.Length>3){
                var official=OfficialEvents.Open(args[3]);
                string officialCopy=
                    Path.Combine(Path.GetDirectoryName(args[2])!,"sample-"+Guid.NewGuid().ToString("N"));
                official.Save(officialCopy);

                foreach(string name in new[]{OfficialEvents.Source,OfficialEvents.Runtime}){
                    string path=Path.Combine(args[3],name);
                    if(File.Exists(path))
                        Require(File.ReadAllBytes(path)
                            .SequenceEqual(File.ReadAllBytes(Path.Combine(officialCopy,name))),"sample mismatch");
                }

                log.WriteLine($"Official sample roundtrip: {official.Entries.Count} events, identical to input");
                if(official.Entries.Count>1){
                    var first=official.Entries[0];
                    var second=official.Entries[1];
                    second.Priority=(short)((second.Priority+1)%101);
                    official.Save(officialCopy);

                    var edited=OfficialEvents.Open(officialCopy);
                    Require(edited.Entries[0].Id==first.Id && edited.Entries[1].Id==second.Id &&
                        edited.Entries[1].Priority==second.Priority,"sample edit");
                    edited.Entries.RemoveAt(0);
                    edited.Save(officialCopy);
                    Require(OfficialEvents.Open(officialCopy).Entries[0].Id==second.Id,"sample ID after deletion");
                    log.WriteLine("Official sample edit and deletion on copy PASS");
                }
            }

            OfficialTests.VerifyFiles(Path.Combine(Path.GetDirectoryName(args[2])!,
                "event-"+Guid.NewGuid().ToString("N")));
            log.WriteLine("Official binary, conversion, backup and stale writes PASS");
            var w=Workspace.Open(mod);
            log.WriteLine(string.Join("\n",w.Notes));
            log.WriteLine($"{w.Files.Count} files, {w.Pages.Count()} pages, {w.Pages.Sum(p=>p.Rows.Count)} rows");
            foreach(var p in w.Pages)log.WriteLine($"{p.Title} {p.Rows.Count} {p.Rows.FirstOrDefault()?.Path}");
            Require(w.Notes.Count==0,"config errors");
            Require(w.Files.Count==13 && w.Pages.Count()==22,"unexpected config / fixed pages");
            Require(!w.Files.Any(f=>f.Path.Contains("story")||f.Path.Contains("spouse")||
                f.Path.Contains("sage-script")),"dialogue exposed");
            Require(!w.Pages.Any(p=>p.Title=="계급"),"unverified fields");
            foreach(var (title,path) in new[]{("관직","013  정동장군"),("행동력","02  농촌 · 견문"),("전법","28  매성"),
                ("특기","24  위풍")})
                Require(w.Pages.Single(p=>p.Title==title).Rows.Any(r=>r.Path==path),"shared name "+path);
            Require(w.Pages.Single(p=>p.Title=="전국도·깃발").Rows.Count==1,"map layout");
            Require(w.Pages.Single(p=>p.Title=="위명·명성·보상").Rows.Any(r=>r.Path.StartsWith("연의전 묶음")),
                "missing reward");
            Require(w.Pages.Single(p=>p.Title=="기법 효과·한도").Rows.All(r=>!r.Path.Contains("soldierType")),
                "troop reference");

            int read=0,skipped=0;
            string? sample=null,old=null;

            foreach(string path in Directory.EnumerateFiles(saves,"*savedataPK*KR.bin")
                .OrderByDescending(File.GetLastWriteTime)){
                try{
                    var test=new Workspace();
                    test.ReadSave(path);
                    if(test.State!=null && test.State.Path.EndsWith(".s8mods"))old??=path;
                    if(test.State!=null && test.Files.Count==3 &&
                        test.Pages.First().Rows.Select(r=>r.Path).Distinct().Count()==67)sample??=path;
                    Require(test.Pages.Any(p=>p.Title.StartsWith("무장")), "officer table missing");
                    read++;
                }catch(Exception ex){
                    log.WriteLine(Path.GetFileName(path)+" "+ex.Message);
                    skipped++;
                }
            }

            log.WriteLine($"Loaded {read}, rejected {skipped}");
            string root=Directory.CreateDirectory(Path.Combine(Path.GetDirectoryName(args[2])!,
                "test-"+Guid.NewGuid().ToString("N"))).FullName;

            foreach(var path in new[]{sample!,old!}){
                string dest=Path.Combine(root,Path.GetFileName(path));
                foreach(string ext in new[]{"",".s8mods",".s8mods.bin",".cities.bin"})if(File.Exists(path+ext))
                    File.Copy(path+ext,dest+ext);
                var test=new Workspace();
                test.ReadSave(dest);

                var row=test.Pages.First().Rows[0];
                row.Set((int.Parse(row.Value)+1).ToString());
                var data=test.Pages.FirstOrDefault(p=>p.Title=="위명·장수" && p.Rows.Count>0);
                var num=data?.Rows.FirstOrDefault(r=>r.Name.Contains("Points"));
                if(num!=null)num.Set((int.Parse(num.Value)+1).ToString());
                if(path==sample)Require(num!=null,"missing mod points");
                Require(!test.Pages.Where(p=>p.Group=="모드 세이브").SelectMany(p=>p.Rows)
                    .Any(r=>r.Name.Contains("Stage") || r.Name.Contains("Officer") || r.Name.Contains("Slot")),
                    "internal state");

                var extra=test.Pages.FirstOrDefault(p=>p.Group=="도시 세이브");
                extra?.Rows.First(r=>r.Name=="이월 거리").Set("12.75");
                var receipt=test.Commit();
                var check=new Workspace();
                check.ReadSave(dest);
                Require(check.Pages.First().Rows[0].Value==row.Value,"city write");
                if(num!=null)Require(check.Pages.First(p=>p.Title==data!.Title).Rows[data!.Rows.IndexOf(num)].Value
                    ==num.Value,"state write");
                if(extra!=null)
                    Require(check.Pages.First(p=>p.Group=="도시 세이브").Rows.First(r=>r.Name=="이월 거리").Value
                        =="12.75","cities write");

                var folder=Directory.CreateDirectory(Path.Combine(root,Guid.NewGuid().ToString("N"))).FullName;
                check.Export(folder);
                log.WriteLine("Export "+folder);
                Transactions.Restore(receipt);
                Require(test.Files.All(f=>f.Original.SequenceEqual(File.ReadAllBytes(f.Path))),"rollback");
            }

            string copy=Path.Combine(root,Path.GetFileName(sample!));
            var collision=new Workspace();
            collision.ReadSave(copy);
            collision.Pages.First().Rows[0].Set("500");
            File.AppendAllText(copy,"external change");

            try{
                collision.Commit();
                throw new Exception("overwrote changed source");
            }catch(InvalidDataException){}

            File.WriteAllBytes(copy,collision.Slot!.Original);
            var cfg=Path.Combine(root,"mod");
            Directory.CreateDirectory(cfg);

            foreach(var f in w.Files.Where(f=>f.Path.StartsWith(mod))){
                string to=Path.Combine(cfg,Path.GetRelativePath(mod,f.Path));
                Directory.CreateDirectory(Path.GetDirectoryName(to)!);
                File.Copy(f.Path,to);
            }

            var fix=Path.Combine(root,"fixdata.bin");
            File.Copy(Path.Combine(w.Root,"0010_PK","fixdata.bin"),fix);
            string script=Path.Combine(cfg,"assets","data","spouse-stories.json");
            File.WriteAllText(script,"{\"spouses\":[{\"slot\":2,\"text\":\"고정 대사\",\"points\":8}]}");

            var edits=Workspace.Open(cfg,"",fix);
            Require(edits.Files.All(d=>d.Path!=script),"story file loaded");
            Page get(string title)=>edits.Pages.First(p=>p.Title==title);

            foreach(var (n,value) in new[]{(0,"0.99"),(0,"1.005"),(0,"4.01"),(1,"0"),(1,"11"),(1,"3.5")}){
                try{
                    get("도로 이동·편성").Rows[n].Set(value);
                    throw new Exception("accepted "+value);
                }catch(InvalidDataException){}
            }

            var recruit=get("위명·명성·보상").Rows.Single(r=>r.Name.EndsWith("standard"));
            recruit.Set("9999");

            try{
                edits.Plan();
                throw new Exception("accepted inconsistent recruitment");
            }catch(InvalidDataException){}

            recruit.Set(recruit.Initial);
            var reward=get("위명·명성·보상").Rows.First(r=>r.Path.StartsWith("연의전 묶음"));

            try{
                reward.Set("0");
                throw new Exception("zero chronicle reward");
            }catch(InvalidDataException){}

            reward.Set("9");
            var night=get("연구·공방·비책").Rows.Single(r=>r.Name.EndsWith("callPercent"));

            try{
                night.Set("51");
                throw new Exception("night chance");
            }catch(InvalidDataException){}

            foreach(var (title,path,name,initial,value) in new[]{
                ("관직","001  ","통솔 보정","4","7"),("관직","013  ","지휘 병사수","4000","4500"),
                ("행동력","02  ","행동력","20","15"),("행동력","77",null!,"",""),
                ("전법","01  ","필요 전의","70","60"),("전법","01  ","2단계 위력","150","165"),
                ("전법","28  ","3단계 전의 저하","-50","-60"),
                ("특기","01  ","3단계 효과량","60","75"),("특기","08  ","2단계 효과량","40","45")}){
                var found=get(title).Rows.Where(r=>r.Path.StartsWith(path) && (name==null || r.Name==name)).ToArray();
                if(name==null){
                    Require(found.Length==0,"free action");
                    continue;
                }

                Require(found.Length==1 && found[0].Initial==initial,"shared table "+path+" "+name);
                found[0].Set(value);
            }

            try{
                get("행동력").Rows[0].Set("0");
                throw new Exception("zero action cost");
            }catch(InvalidDataException){}

            Require(get("관직").Rows.Count==149*5 && get("행동력").Rows.Count==67,"shared rows");
            get("무장 기본값").Rows[0].Set("43");
            get("도로 이동·편성").Rows[0].Set("1.21");
            get("위명 개방 조건").Rows[0].Set("83");

            string backup=edits.Commit();
            var again=Workspace.Open(cfg,"",fix);
            Require(File.ReadAllText(script).Contains("고정 대사"),"lost fixed text");
            var original=get("위명·명성·보상").File;
            using var before=JsonDocument.Parse(original.Original);
            using var after=JsonDocument.Parse(File.ReadAllBytes(original.Path));

            var groups=before.RootElement.GetProperty("chronicleFameByGroup");
            foreach(var g in groups.EnumerateObject())
                Require(g.Value.GetProperty("endings")
                    .GetRawText()==after.RootElement.GetProperty("chronicleFameByGroup").GetProperty(g.Name)
                    .GetProperty("endings").GetRawText(),"ending references");
            foreach(var p in edits.Pages.Where(p=>p.Dirty))
                Require(p.Rows.Select(r=>r.Value)
                    .SequenceEqual(again.Pages.First(q=>q.Title==p.Title).Rows.Select(r=>r.Value)),
                    "roundtrip "+p.Title);
            var shared=Payload(new Document(fix),false);
            int action=Workspace.FixedOffsets(shared)[8]+2*29;
            Require(shared[action+5]==15 && shared[action+10]==15,"both action costs");
            Transactions.Restore(backup);
            Require(edits.Files.All(f=>f.Original.SequenceEqual(File.ReadAllBytes(f.Path))),"config rollback");
            ApplicationConfiguration.Initialize();
            using var editor=new Editor(mod);
            editor.Show();
            Application.DoEvents();
            editor.Smoke(Path.Combine(Path.GetDirectoryName(args[2])!,"ui.png"),copy);
            log.WriteLine("PASS");
        }catch(Exception e){
            log.WriteLine(e);
            Environment.ExitCode=1;
        }
    }
}
#endif
