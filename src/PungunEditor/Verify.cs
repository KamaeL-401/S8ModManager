#if EDITOR_TESTS
namespace Wind;
static class Verify
{
    static void CheckSoldiers(string source, string output)
    {
        string root = Path.Combine(output, "soldier-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(Path.Combine(root, "assets/data"));
        string file = Path.Combine(root, "assets/data/technique-balance.json");
        File.Copy(source, file);
        var book = new SoldierBook(root);
        Require(book.Rows.Count == 6 && book.Linked("s8_unique_mobilization", 25), "default catalog");
        ApplicationConfiguration.Initialize();
        using (var form = new Editor.SoldierWindow(book))
        {
            form.Show();
            Application.DoEvents();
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
        book.Toggle(unique, 27);
        book.Toggle(common, 27);
        book.SetIntro(common, "새 소개");
        var backup = book.Save();
        var check = new SoldierBook(root);
        Require(check.Rows.Count == 9 && check.Rows[6] == unit && check.Intro(common) == "새 소개" &&
            check.Linked(common, 20) && check.Linked(common, 27) && check.Linked(unique, 27) &&
            check.Linked(unique, 23) && !check.Linked(unique, 25), "soldier roundtrip");
        File.Copy(file, Path.Combine(output, "custom.json"), true);
        Transactions.Restore(backup);
        Require(File.ReadAllBytes(file).SequenceEqual(File.ReadAllBytes(source)), "soldier rollback");
    }

    [STAThread]
    static void Main(string[] args){
        using var log=new StreamWriter(args[2],false,Encoding.UTF8){AutoFlush=true};
        try{
            if (args[0] == "--soldiers") {
                CheckSoldiers(args[1], Path.GetDirectoryName(Path.GetFullPath(args[2]))!);
                log.WriteLine("Soldier editor PASS");
                return;
            }
            string mod=Path.GetFullPath(args[0]), saves=args[1];
            if(args.Length>3){
                var official=OfficialEvents.Open(args[3]);
                string officialCopy=Path.Combine(Path.GetDirectoryName(args[2])!,"sample-"+Guid.NewGuid().ToString("N"));
                official.Save(officialCopy);
                foreach(string name in new[]{OfficialEvents.Source,OfficialEvents.Runtime}){
                    string path=Path.Combine(args[3],name);
                    if(File.Exists(path))Require(File.ReadAllBytes(path).SequenceEqual(File.ReadAllBytes(Path.Combine(officialCopy,name))),"sample mismatch");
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
            OfficialTests.VerifyFiles(Path.Combine(Path.GetDirectoryName(args[2])!,"event-"+Guid.NewGuid().ToString("N")));
            log.WriteLine("Official binary, conversion, backup and stale writes PASS");
            var w=Workspace.Open(mod);
            log.WriteLine(string.Join("\n",w.Notes));
            log.WriteLine($"{w.Files.Count} files, {w.Pages.Count()} pages, {w.Pages.Sum(p=>p.Rows.Count)} rows");
            foreach(var p in w.Pages)log.WriteLine($"{p.Title} {p.Rows.Count} {p.Rows.FirstOrDefault()?.Path}");
            Require(w.Notes.Count==0,"config errors");
            Require(w.Files.Count==13 && w.Pages.Count()==18,"unexpected config / fixed pages");
            Require(!w.Files.Any(f=>f.Path.Contains("story")||f.Path.Contains("spouse")||f.Path.Contains("sage-script")),"dialogue exposed");
            Require(!w.Pages.Any(p=>p.Title=="계급"),"unverified fields");
            Require(w.Pages.Single(p=>p.Title=="전국도·깃발").Rows.Count==1,"map layout");
            Require(w.Pages.Single(p=>p.Title=="위명·명성·보상").Rows.Any(r=>r.Path.StartsWith("연의전 묶음")),"missing reward");
            Require(w.Pages.Single(p=>p.Title=="기법 효과·한도").Rows.All(r=>!r.Path.Contains("soldierType")),"troop reference");
            int read=0,skipped=0;
            string? sample=null,old=null;
            foreach(string path in Directory.EnumerateFiles(saves,"*savedataPK*KR.bin").OrderByDescending(File.GetLastWriteTime)){
                try{
                    var test=new Workspace();test.ReadSave(path);
                    if(test.State!=null && test.State.Path.EndsWith(".s8mods"))old??=path;
                    if(test.State!=null && test.Files.Count==3 && test.Pages.First().Rows.Select(r=>r.Path).Distinct().Count()==67)sample??=path;
                    Require(test.Pages.Any(p=>p.Title.StartsWith("무장")), "officer table missing");
                    read++;
                }catch(Exception ex){log.WriteLine(Path.GetFileName(path)+" "+ex.Message);skipped++;}
            }
            log.WriteLine($"Loaded {read}, rejected {skipped}");
            string root=Directory.CreateDirectory(Path.Combine(Path.GetDirectoryName(args[2])!,"test-"+Guid.NewGuid().ToString("N"))).FullName;
            foreach(var path in new[]{sample!,old!}){
                string dest=Path.Combine(root,Path.GetFileName(path));
                foreach(string ext in new[]{"",".s8mods",".s8mods.bin",".cities.bin"})if(File.Exists(path+ext))File.Copy(path+ext,dest+ext);
                var test=new Workspace();test.ReadSave(dest);
                var row=test.Pages.First().Rows[0];row.Set((int.Parse(row.Value)+1).ToString());
                var data=test.Pages.FirstOrDefault(p=>p.Title=="위명·장수" && p.Rows.Count>0);
                var num=data?.Rows.FirstOrDefault(r=>r.Name.Contains("Points"));
                if(num!=null)num.Set((int.Parse(num.Value)+1).ToString());
                if(path==sample)Require(num!=null,"missing mod points");
                Require(!test.Pages.Where(p=>p.Group=="모드 세이브").SelectMany(p=>p.Rows)
                    .Any(r=>r.Name.Contains("Stage") || r.Name.Contains("Officer") || r.Name.Contains("Slot")),"internal state");
                var extra=test.Pages.FirstOrDefault(p=>p.Group=="도시 세이브");
                extra?.Rows.First(r=>r.Name=="이월 거리").Set("12.75");
                var receipt=test.Commit();
                var check=new Workspace();check.ReadSave(dest);
                Require(check.Pages.First().Rows[0].Value==row.Value,"city write");
                if(num!=null)Require(check.Pages.First(p=>p.Title==data!.Title).Rows[data!.Rows.IndexOf(num)].Value==num.Value,"state write");
                if(extra!=null)Require(check.Pages.First(p=>p.Group=="도시 세이브").Rows.First(r=>r.Name=="이월 거리").Value=="12.75","cities write");
                var folder=Directory.CreateDirectory(Path.Combine(root,Guid.NewGuid().ToString("N"))).FullName;
                check.Export(folder);log.WriteLine("Export "+folder);
                Transactions.Restore(receipt);
                Require(test.Files.All(f=>f.Original.SequenceEqual(File.ReadAllBytes(f.Path))),"rollback");
            }
            string copy=Path.Combine(root,Path.GetFileName(sample!));
            var collision=new Workspace();collision.ReadSave(copy);
            collision.Pages.First().Rows[0].Set("500");
            File.AppendAllText(copy,"external change");
            try{collision.Commit();throw new Exception("overwrote changed source");}catch(InvalidDataException){}
            File.WriteAllBytes(copy,collision.Slot!.Original);
            var cfg=Path.Combine(root,"mod");Directory.CreateDirectory(cfg);
            foreach(var f in w.Files.Where(f=>f.Path.StartsWith(mod))){
                string to=Path.Combine(cfg,Path.GetRelativePath(mod,f.Path));
                Directory.CreateDirectory(Path.GetDirectoryName(to)!);File.Copy(f.Path,to);
            }
            var fix=Path.Combine(root,"fixdata.bin");File.Copy(Path.Combine(w.Root,"0010_PK","fixdata.bin"),fix);
            string script=Path.Combine(cfg,"assets","data","spouse-stories.json");
            File.WriteAllText(script,"{\"spouses\":[{\"slot\":2,\"text\":\"고정 대사\",\"points\":8}]}");
            var edits=Workspace.Open(cfg,"",fix);
            Require(edits.Files.All(d=>d.Path!=script),"story file loaded");
            Page get(string title)=>edits.Pages.First(p=>p.Title==title);
            foreach(var (n,value) in new[]{(0,"0.99"),(0,"1.005"),(0,"4.01"),(1,"0"),(1,"11"),(1,"3.5")}){
                try{get("도로 이동·편성").Rows[n].Set(value);throw new Exception("accepted "+value);}catch(InvalidDataException){}
            }
            var recruit=get("위명·명성·보상").Rows.Single(r=>r.Name.EndsWith("standard"));
            recruit.Set("9999");
            try{edits.Plan();throw new Exception("accepted inconsistent recruitment");}catch(InvalidDataException){}
            recruit.Set(recruit.Initial);
            var reward=get("위명·명성·보상").Rows.First(r=>r.Path.StartsWith("연의전 묶음"));
            try{reward.Set("0");throw new Exception("zero chronicle reward");}catch(InvalidDataException){}
            reward.Set("9");
            var night=get("연구·공방·비책").Rows.Single(r=>r.Name.EndsWith("callPercent"));
            try{night.Set("51");throw new Exception("night chance");}catch(InvalidDataException){}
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
                Require(g.Value.GetProperty("endings").GetRawText()==after.RootElement.GetProperty("chronicleFameByGroup").GetProperty(g.Name).GetProperty("endings").GetRawText(),"ending references");
            foreach(var p in edits.Pages.Where(p=>p.Dirty))
                Require(p.Rows.Select(r=>r.Value).SequenceEqual(again.Pages.First(q=>q.Title==p.Title).Rows.Select(r=>r.Value)),"roundtrip "+p.Title);
            Transactions.Restore(backup);
            Require(edits.Files.All(f=>f.Original.SequenceEqual(File.ReadAllBytes(f.Path))),"config rollback");
            ApplicationConfiguration.Initialize();
            using var editor=new Editor(mod);
            editor.Show();Application.DoEvents();
            editor.Smoke(Path.Combine(Path.GetDirectoryName(args[2])!,"ui.png"),copy);
            log.WriteLine("PASS");
        }catch(Exception e){log.WriteLine(e);Environment.ExitCode=1;}
    }
}
#endif
