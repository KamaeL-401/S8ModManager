using S8.Scripting;
using Wind.Stories;

namespace S8.Titles;

public sealed partial class TitleMod
{
    readonly List<UserEvent> userEvents = [];
    readonly HashSet<string> userStoriesDone = new(StringComparer.Ordinal);
    ushort? loadedStoryHero;

    void RegisterUserChronicles()
    {
        World.SessionStarted += AttachUserEvents;
        World.SessionEnded += DetachUserEvents;
        if (World.SessionId != 0) AttachUserEvents(World.SessionId);
    }

    void UnregisterUserChronicles()
    {
        World.SessionStarted -= AttachUserEvents;
        World.SessionEnded -= DetachUserEvents;
        DetachUserEvents(World.SessionId);
    }

    void DetachUserEvents(ulong _)
    {
        if(officialSceneSession!=0){
            try{EventEffects.SetOfficialScenes(officialSceneSession,[]);}
            catch(Exception e){ProbeSchemeBattle($"공식 연출 해제 · {e.Message}");}
            officialSceneSession=0;
        }

        foreach (var story in userEvents) World.Events.Detach(story.Id);
        userEvents.Clear();
        userStoriesDone.Clear();
        loadedStoryHero = null;
    }

    ulong officialSceneSession;

    void RegisterOfficialScenes(ulong session)
    {
        try{
            string folder=
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),"KoeiTecmo","SAN8R",
                    "ADD_EVENT");
            string path=Path.Combine(folder,OfficialSceneData.Scenes);
            if(!File.Exists(path))return;

            static byte[] Read(string path){
                using var input=File.OpenRead(path);
                if(input.Length is <2 or >215222)throw new InvalidDataException("공식 이벤트 또는 연출 파일 크기 오류");

                byte[] data=new byte[input.Length];
                input.ReadExactly(data);
                return data;
            }

            var runtime=Read(Path.Combine(folder,"S8RUSREV.bin"));
            var matches=OfficialSceneData.Match(Read(path),runtime,out bool mismatch);
            if(mismatch)ProbeSchemeBattle("공식 이벤트와 일치하지 않는 연출 제외");
            List<EventEffects.OfficialScene> scenes=[];

            foreach(var (index,direction) in matches){
                if(direction.Enabled==false)continue;
                var row=runtime.AsMemory(18+index*1850,1850);
                scenes.Add(new(UserBook.Places[direction.Place],UserBook.Music[direction.Music],
                    OfficialSceneData.Layout(direction.Cast,row.Span),row));
            }

            if(scenes.Count==0)return;

            int count=EventEffects.SetOfficialScenes(session,scenes);
            officialSceneSession=session;
            ProbeSchemeBattle($"공식 이벤트 풍운 연출 {count}건 등록");
        }catch(Exception e){ProbeSchemeBattle($"공식 이벤트 기본 연출 유지 · {e.Message}");}
    }

    void AttachUserEvents(ulong session)
    {
        DetachUserEvents(session);
        RegisterOfficialScenes(session);
        var ids = new HashSet<Guid>();

        for (int n = 1; n <= UserBook.Slots; ++n)
        {
            string path = UserBook.FileAt(Context.ModDirectory, n);
            if (!File.Exists(path)) continue;

            int first = userEvents.Count;
            try
            {
                var book = UserBook.Read(path, out _);
                if (!book.Enabled) continue;
                if (!ids.Add(book.Id)) throw new InvalidDataException("다른 각본과 고유 번호가 같습니다.");

                for (int i = 0; i < book.Stages.Count; i++)
                    userEvents.Add(World.Events.Attach(new UserEvent(this, book, n, i)));
            }
            catch (Exception e)
            {
                for (int i = userEvents.Count - 1; i >= first; i--)
                {
                    World.Events.Detach(userEvents[i].Id);
                    userEvents.RemoveAt(i);
                }

                ProbeSchemeBattle($"사용자 연의전 {n:D2} 등록 제외 · {e.Message}");
            }
        }

        // A prerequisite may occupy a higher-numbered slot and have been absent on the first pass.
        foreach(var story in userEvents.Where(e=>e.HasPrerequisite))
        {
            try { story.Refresh(); }
            catch(Exception e) { ProbeSchemeBattle($"선행 연의전 갱신 보류 · {e.Message}"); }
        }
    }

    bool UserStoryDone(string key)
    {
        var hero = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
        if (hero != loadedStoryHero)
        {
            userStoriesDone.Clear();
            if (hero is ushort id && World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)
                ?.GetValueOrDefault(id)?.CompletedStories is { } done)
                userStoriesDone.UnionWith(done);
            loadedStoryHero = hero;
        }

        return userStoriesDone.Contains(key);
    }

    sealed class UserEvent(TitleMod mod, UserBook book, int number, int index)
        : ChronicleScript("s8.pungun." + book.Key(index), ChronicleEvents.LegacySlots + number - 1, index)
    {
        int Index => Slot % ChronicleEvents.Stages;
        UserChapter Chapter => book.Stages[Index];
        protected override bool IsComplete(GameWorld world) => mod.UserStoryDone(book.Key(Index));
        OfficerComponent? Actor(GameWorld world) => Chapter.Actor == 0 ? null :
            world.TryGetOfficer((ushort)Chapter.Actor)?.GetComponent<OfficerComponent>();

        internal bool HasPrerequisite => Chapter.Rules.Any(r=>r.Field=="선행 연의전");
        internal string Caption => $"{book.Title} · {Chapter.Title}";

        protected override ChronicleDefinition Describe(GameWorld world)
        {
            var c = Chapter;
            var hero = world.Protagonist?.GetComponent<OfficerComponent>();
            var actor = Actor(world);
            List<ChronicleCondition> rows = [new("주인공이 정해졌다",hero != null,true)];
            if (Index > 0) rows.Add(new($"「{book.Stages[Index-1].Title}」 완료",mod.UserStoryDone(book.Key(Index-1))));
            if (c.Year > 0) rows.Add(new($"{c.Year}년 {c.Month}월 이후",world.Date is {} date &&
                date.Year*12+date.Month >= c.Year*12+c.Month));
            if (c.EndYear > 0) rows.Add(new($"{c.EndYear}년 {c.EndMonth}월까지",world.Date is {} end &&
                end.Year*12+end.Month <= c.EndYear*12+c.EndMonth));
            if (c.Hero != 0)
                rows.Add(new($"주인공이 {world.TryGetOfficer((ushort)c.Hero)?.GetComponent<OfficerComponent>()?.Name ?? $"장수 {c.Hero}"}",hero?.Id == c.Hero));

            if (c.City != 0)
            {
                var city=world.TryGetCity((ushort)c.City)?.GetComponent<CityComponent>()?.Name;
                rows.Add(new($"{city ?? $"도시 {c.City}"}에 체류",mod.ProtagonistCity()==c.City));
            }

            if (c.Time != "언제나") rows.Add(new($"{c.Time}에 진행",IsCityNight() == (c.Time=="야간")));
            if (c.Actor != 0)
                rows.Add(new("상대 장수가 존재하고 주인공과 다르다",actor != null && actor.Id != hero?.Id));
            if(c.Rules.Count>0){
                var facts=new StoryFacts(mod,world,hero,actor);
                foreach(var rule in c.Rules)rows.Add(facts.Evaluate(rule));
            }

            return new((ChronicleKind)(Array.IndexOf(UserBook.Kinds,book.Kind)+1),book.Title,c.Title,
                Representatives: actor == null ? null : [actor.Id],
                ResultPreview: c.Branch ? $"{c.ChoiceA} · {c.Outcome(false,53)}\n{c.ChoiceB} · {c.Outcome(true,53)}"
                : c.Outcome(false,150))
                { Summary=c.Summary, Conditions=rows };
        }

        internal static ChronicleScene ComposeScene(UserChapter c,SceneActor other)=>ColoredScene(c,other,false);

        // ask: 선택지 단계는 원작 연의전처럼 마지막 대사 뒤 같은 장면 안에서 두 단추로 묻는다.
        static ChronicleScene ColoredScene(UserChapter c,SceneActor other,bool ask,params string?[] names)
        {
            var lines=c.Lines().ToArray();
            var show=UserChapter.Visible(c.Cast,lines.Select(l=>l.Speaker));
            bool reverse=UserChapter.Reversed(c.Cast);
            var left=show.Hero ? SceneActor.Protagonist : SceneActor.Empty;
            var right=show.Other ? other : SceneActor.Empty;
            var scene=new ChronicleStage(UserBook.Places[c.Place],UserBook.Music[c.Music],
                reverse ? right : left,reverse ? left : right);
            var talk=lines.Select(line=>{
                var body=StoryColors.Paint(line.Text,150,names);
                if(line.Speaker=="내레이션")return EventTalkLine.Narration(body);

                bool hero=UserChapter.IsHero(line.Speaker);
                if(UserChapter.Centered(c.Cast,line.Speaker))
                    return (hero ? SceneActor.Protagonist : other).Center(body);

                return new EventTalkLine(0,0,hero!=reverse,body);
            }).ToList();
            if(ask && c.Branch)
                talk.AddRange([
                    ..EventTalkLine.Question(0,0,StoryColors.Paint(c.Question,150,names),c.ChoiceA,c.ChoiceB),
                    EventTalkLine.Branch(0,0,EventTalkControl.FirstAnswer),
                    EventTalkLine.Branch(0,0,EventTalkControl.SecondAnswer),
                    EventTalkLine.Branch(0,0,EventTalkControl.Join)]);

            return scene.PlayLines(talk);
        }

        protected override IEnumerable<ChronicleStep> Run(GameWorld world)
        {
            var c = Chapter;
            var hero = world.Protagonist?.GetComponent<OfficerComponent>()?.Id;
            var actor = Actor(world);
            if (hero == null || (actor == null && c.Actor != 0)) yield break;
            string?[] names=[world.Protagonist?.GetComponent<OfficerComponent>()?.Name,actor?.Name];

            var scene = ColoredScene(c, actor==null ? SceneActor.CivilOfficer : SceneActor.FromOfficer(actor),
                true,names);
            yield return scene;
            if (c.Branch && scene.Answer is not (0 or 1)) yield break; // 고르지 않으면 완료로 적지 않는다.
            bool second = c.Branch && scene.Answer == 1;
            if (world.Protagonist?.GetComponent<OfficerComponent>()?.Id != hero ||
                Describe(world).Conditions!.Any(row => !row.Met) || IsComplete(world)) yield break;

            int points = second ? c.FameB : c.FameA;
            string key = book.Key(Index);
            if (!mod.ApplyUserOutcome(hero.Value,c,second,key,points,out var report)){
                yield return new ChronicleResult("결과를 적용할 수 없습니다. 대상과 보유 수치를 확인하세요.");
                yield break;
            }

            mod.userStoriesDone.Add(key);
            // 편집기에서 작품을 바꾸거나 옮겨도 완료 당시의 제목을 남긴다.
            world.SaveData.Set($"s8.pungun.record.{ChronicleEvents.EventId(Slot)}", Caption);
            world.SaveData.Set($"s8.pungun.record.{key}", Caption);

            foreach (var next in mod.userEvents)
                if (next.Id == "s8.pungun." + book.Key(Index+1) ||
                    next.Chapter.Rules.Any(rule=>rule.Field=="선행 연의전" && rule.Key==key)){
                    try{next.Refresh();}
                    catch(Exception e){mod.ProbeSchemeBattle($"다음 연의전 갱신 보류 · {e.Message}");}
                }

            var outcome = second ? c.ResultB : c.ResultA;
            report.Insert(0,outcome);
            if(points>0)report.Add($"명성 +{points}");
            yield return new ChronicleResult(report.Select(line=>StoryColors.Paint(line,279,names)).ToArray());
        }
    }
}
