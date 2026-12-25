#if EDITOR_TESTS
using System.Diagnostics;
using Wind.Stories;

namespace Wind;

// 편집기 기능마다 사용자가 기다리는 시간을 잰다. 첫 실행과 반복 실행의 중간값을 함께 적는다.
sealed partial class Editor
{
    // sample 은 시험용 세이브 사본의 경로다. 비우면 세이브 항목은 재지 않는다.
    internal static void MeasureAll(string mod,string output,TextWriter log,string sample,string only)
    {
        string game=Path.GetFullPath(Path.Combine(mod,"../../.."));
        string work=Directory.CreateDirectory(Path.Combine(output,"speed-"+Guid.NewGuid().ToString("N"))).FullName;

        void Time(string name,int count,Action run)
        {
            if(!name.Contains(only))return;

            var times=new List<double>();
            for(int i=0;i<count;i++)
            {
                long start=Stopwatch.GetTimestamp();
                run();
                times.Add(Stopwatch.GetElapsedTime(start).TotalMilliseconds);
            }

            var rest=times.Skip(1).Order().ToArray();
            log.WriteLine($"{name}\t{times[0]:F1}\t{rest[rest.Length/2]:F1}\t{rest[^1]:F1}");
        }

        void Modal(Action open,Action<Form>? use=null)
        {
            // 대화 창이 그려지고 유휴 상태가 되면 할 일을 하고 닫는다.
            void Idle(object? sender,EventArgs e)
            {
                if(Application.OpenForms.OfType<ToolForm>().LastOrDefault(f=>f.Visible) is not {} form)return;

                Application.Idle-=Idle;
                use?.Invoke(form);
                form.Close();
            }

            Application.Idle+=Idle;
            try{open();}finally{Application.Idle-=Idle;}
        }

        static void Draw(Form form)
        {
            form.Show();
            Application.DoEvents();
        }

        ApplicationConfiguration.Initialize();
        log.WriteLine("기능\t첫 실행\t중간값\t최댓값");

        Time("자료 / 설정과 원작 표 열기",7,()=>Workspace.Open(mod));
        Time("자료 / 한국어 이름표",7,()=>Workspace.Names(game));
        string copy="";
        if(sample.Length>0)
        {
            copy=Path.Combine(work,Path.GetFileName(sample));
            foreach(string ext in new[]{"",".s8mods.bin",".cities.bin"})
                if(File.Exists(sample+ext))File.Copy(sample+ext,copy+ext);
            Time("세이브 / 열기",5,()=>new Workspace().ReadSave(copy));
            Time("세이브 / 한 칸 고쳐 저장",3,()=>{
                var w=new Workspace();
                w.ReadSave(copy);
                var row=w.Pages.First().Rows[0];
                row.Set((int.Parse(row.Value)%9000+1).ToString());
                w.Commit();
            });
        }

        Time("주 화면 / 열기",3,()=>{
            using var e=new Editor(mod);
            Draw(e);
        });
        using var main=new Editor(mod);
        Draw(main);
        Time("주 화면 / 전체 검색 한 번",7,()=>{
            main.all.Checked=true;
            main.find.Text=main.find.Text=="무력"?"관우":"무력";
            Application.DoEvents();
        });
        main.find.Clear();
        main.all.Checked=false;
        Time("주 화면 / 분류 모두 넘기기",3,()=>{
            foreach(var page in main.model.Pages.ToArray())
            {
                main.nav.SelectedItem=page;
                Application.DoEvents();
            }
        });
        if(copy.Length>0)Time("주 화면 / 세이브 열기",3,()=>{
            main.OpenPath(copy,false);
            Application.DoEvents();
        });

        Time("그림 / 목록 읽기",5,()=>_=new SceneAssets(game));
        var assets=new SceneAssets(game);
        void Load(string key){using var image=assets.Load(key);}
        Time("그림 / 초상 하나",9,()=>Load("face0002"));
        Time("그림 / 배경 하나",9,()=>Load(UserBook.Places.Values.First().Texture));
        Time("그림 / 연의전 창 장식",3,()=>{foreach(var image in assets.LoadWindows().Values)image.Dispose();});
        Time("그림 / 배경 둘러보기 전체",2,()=>{
            foreach(var place in UserBook.Places.Values)
            {
                using var image=assets.Load(assets.Background(place,2,false,0).Key);
                if(image!=null)using(new Bitmap(image,256,144)){}
            }
        });
        Time("연의전 / 열고 미리보기까지",3,()=>{
            using var form=new StoryForm(mod,main.model);
            Draw(form);
            form.WaitPreview();
        });
        Time("이벤트 / 열기",3,()=>{
            using var form=new StoryForm("",main.model,AuthoringMode.Events);
            Draw(form);
        });

        string fix=Path.Combine(game,"0010_PK","fixdata.bin");
        Time("병종 / 열기",3,()=>{
            using var form=new SoldierWindow(new SoldierBook(mod,fix));
            Draw(form);
        });

        using(var form=new SoldierWindow(new SoldierBook(mod,fix)))
        {
            Draw(form);
            Time("병종 / 병종 모두 넘기기",3,form.VisitAll);
        }

        main.traitGame=game;
        Time("기재 / 자료 읽기",5,()=>_=new TraitBook(game));
        Time("기재 / 열기",3,()=>Modal(()=>main.EditTraits(new TraitBook(game))));
        Modal(()=>main.EditTraits(new TraitBook(game)),form=>{
            var list=Find<ListBox>(form);
            Time("기재 / 스무 개 넘기기",3,()=>{
                for(int i=0;i<20;i++)
                {
                    list.SelectedIndex=(list.SelectedIndex+1)%list.Items.Count;
                    Application.DoEvents();
                }
            });
            var query=Find<NodeSearchBox>(form);
            Time("기재 / 검색 한 번",5,()=>{
                query.Text=query.Text=="공격"?"방어":"공격";
                Application.DoEvents();
            });
        });

        string script=Path.Combine(game,"scripts/mods/s8.lua-effect/main.lua");
        if(File.Exists(script))
        {
            Time("루아 효과 / 자료 읽기",5,()=>_=EffectGraph.Read(new ModText(script).Original!).ToArray());
            Time("루아 효과 / 열기",3,()=>Modal(()=>main.EditGraph(new ModText(script))));
            Modal(()=>main.EditGraph(new ModText(script)),form=>{
                var choose=Descendants(form).OfType<ComboBox>().First(c=>c.Items.Count>0 && c.Items[0] is "새 효과");
                Time("루아 효과 / 효과 여덟 개 넘기기",3,()=>{
                    for(int i=0;i<8;i++)
                    {
                        choose.SelectedIndex=(choose.SelectedIndex+1)%choose.Items.Count;
                        Application.DoEvents();
                    }
                });
                var canvas=Find<GraphCanvas>(form);
                Time("루아 효과 / 캔버스 서른 번 그리기",3,()=>{
                    for(int i=0;i<30;i++)
                    {
                        canvas.Invalidate();
                        canvas.Update();
                    }
                });

                var query=Find<NodeSearchBox>(form);
                Time("루아 효과 / 노드 검색 한 번",5,()=>{
                    query.Text=query.Text=="병력"?"공격":"병력";
                    Application.DoEvents();
                });
            });
        }

        string own=Directory.CreateDirectory(Path.Combine(work,"0010_PK")).FullName;
        Directory.CreateDirectory(Path.Combine(work,"0001_PK_KR"));
        File.Copy(Path.Combine(game,"0001_PK_KR/data_msg.bin"),Path.Combine(work,"0001_PK_KR/data_msg.bin"));
        string editable=Path.Combine(own,"fixdata.bin");
        File.Copy(fix,editable);
        Time("장수 / 자료 읽기",5,()=>_=new OfficerBook(fix));
        Time("장수 / 열기",3,()=>{
            using var form=new OfficerWindow(new OfficerBook(fix));
            Draw(form);
        });

        using(var form=new OfficerWindow(new OfficerBook(fix)))
        {
            Draw(form);
            Time("장수 / 스무 명 넘기기",3,()=>form.Visit(20));
            Time("장수 / 검색 한 번",7,form.SearchOnce);
            Time("장수 / 단계 스무 번 누르기",3,()=>form.PickLevels(20));
            Time("장수 / 변경한 장수만",5,form.ToggleChanged);
            form.DiscardAll();
        }

        Time("장수 / 한 명 고쳐 저장",3,()=>{
            var book=new OfficerBook(editable);
            book.Set(147,OfficerBook.Abilities[0],book.Get(147,OfficerBook.Abilities[0])%100+1);
            book.SetLevel(147,1,35,book.Level(147,1,35)%3+1);
            book.Save();
        });
    }

    // 최적화 전후에 화면과 그림 풀이 결과가 같은지 대조할 자료를 남긴다.
    internal static void CaptureAll(string mod,string output,TextWriter log)
    {
        string game=Path.GetFullPath(Path.Combine(mod,"../../.."));
        ApplicationConfiguration.Initialize();

        void Shot(Form form,string name)
        {
            for(int i=0;i<3;i++)
            {
                Application.DoEvents();
                Thread.Sleep(120);
            }

            Application.DoEvents();
            using var image=new Bitmap(form.Width,form.Height);
            form.DrawToBitmap(image,form.ClientRectangle);
            image.Save(Path.Combine(output,name+".png"));
        }

        var assets=new SceneAssets(game);
        void Digest(string name,Bitmap? image)
        {
            if(image==null)
            {
                log.WriteLine(name+"\t없음");
                return;
            }

            var bits=image.LockBits(new Rectangle(Point.Empty,image.Size),System.Drawing.Imaging.ImageLockMode.ReadOnly,
                System.Drawing.Imaging.PixelFormat.Format32bppArgb);
            var pixels=new byte[bits.Stride*bits.Height];
            System.Runtime.InteropServices.Marshal.Copy(bits.Scan0,pixels,0,pixels.Length);
            image.UnlockBits(bits);
            log.WriteLine($"{name}\t{image.Width}x{image.Height}\t{Convert.ToHexString(SHA256.HashData(pixels))}");
        }

        foreach(string key in assets.TextureKeys.Order(StringComparer.Ordinal))
        {
            try
            {
                using var image=assets.Load(key);
                Digest(key,image);
            }
            catch(Exception e)when(e is InvalidDataException or IOException or ArgumentException)
            {
                log.WriteLine(key+"\t"+e.Message);
            }
        }

        foreach(bool decoration in new[]{true,false})
            foreach(var (key,image) in assets.LoadWindows(decoration).OrderBy(p=>p.Key,StringComparer.Ordinal))
                using(image)Digest((decoration?"장식 ":"창 ")+key,image);

        using var main=new Editor(mod);
        main.Show();
        Shot(main,"main");
        main.nav.SelectedItem=main.model.Pages.Last();
        Shot(main,"main-last");

        foreach(var (title,name) in new[]{("관직","post"),("행동력","action"),("전법","tactic"),("특기","skill")})
        {
            main.nav.SelectedItem=main.model.Pages.Single(p=>p.Title==title);
            Shot(main,"main-"+name);
        }

        main.all.Checked=true;
        main.find.Text="무력";
        Shot(main,"main-search");

        using(var form=new StoryForm(mod,main.model))
        {
            form.Show();
            form.WaitPreview();
            Shot(form,"story");
        }

        using(var form=new StoryForm("",main.model,AuthoringMode.Events))
        {
            form.Show();
            Shot(form,"event");
        }

        string fix=Path.Combine(game,"0010_PK","fixdata.bin");
        using(var form=new SoldierWindow(new SoldierBook(mod,fix)))
        {
            form.Show();
            Shot(form,"soldier");
        }

        using(var form=new OfficerWindow(new OfficerBook(fix)))
        {
            form.Show();
            Shot(form,"officer");
            form.Visit(5);
            Shot(form,"officer-next");
        }

        main.traitGame=game;
        void Modal(Action open,Action<ToolForm> use)
        {
            void Idle(object? sender,EventArgs e)
            {
                if(Application.OpenForms.OfType<ToolForm>().LastOrDefault(f=>f.Visible) is not {} form)return;

                Application.Idle-=Idle;
                use(form);
                form.Close();
            }

            Application.Idle+=Idle;
            try{open();}finally{Application.Idle-=Idle;}
        }

        Modal(()=>main.EditTraits(new TraitBook(game)),form=>{
            Shot(form,"trait");
            var list=Find<ListBox>(form);
            list.SelectedIndex=Math.Min(30,list.Items.Count-1);
            Shot(form,"trait-next");
        });
        string script=Path.Combine(game,"scripts/mods/s8.lua-effect/main.lua");
        if(File.Exists(script))Modal(()=>main.EditGraph(new ModText(script)),form=>Shot(form,"graph"));
    }

    static T Find<T>(Control owner) where T:Control=>Descendants(owner).OfType<T>().First();
    static IEnumerable<Control> Descendants(Control owner)=>
        owner.Controls.Cast<Control>().SelectMany(c=>Descendants(c).Prepend(c));

    sealed partial class StoryForm
    {
        internal void WaitPreview()
        {
            delay.Stop();
            _=Fetch();
            var watch=Stopwatch.StartNew();

            while((working || scene.Backdrop==null) && watch.ElapsedMilliseconds<20000)
            {
                Application.DoEvents();
                Thread.Sleep(1);
            }

            Require(scene.Backdrop!=null,"미리보기 자료");
        }
    }
}
#endif
