using S8.Scripting;

namespace S8.Soul;

public sealed partial class SoulMod
{
    private FactionScreen? chart;
    private const int ChartRetryMs = 3000;
    private long chartRetryUntil;

    // 닫은 화면은 자원을 치우느라 0.5초 남짓 더 남아, 그사이 다시 누르면 열기가 거절된다. 다 치워지면 오는 PlayerReady 에서 한 번 더 연다.
    private void SelectFactionMenu()
    {
        try { OpenFactionChart(); }
        catch (EngineCallException error) when (error.Status == ConnectionStatus.InvalidBinding)
        {
            chartRetryUntil = Environment.TickCount64 + ChartRetryMs;
            World.RequestScreenReady();
        }
    }

    private void RetryFactionChart()
    {
        bool due = Environment.TickCount64 < chartRetryUntil && World.PlayerReadyPlace == PlayerReadyPlace.City;
        chartRetryUntil = 0;
        if (due) OpenFactionChart();
    }

    private void OpenFactionChart()
    {
        if (chart != null || dreamView != null) return;

        Flush();
        if (session == null || World.Protagonist?.GetComponent<OfficerComponent>() is not { } hero ||
            hero.GameObject.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { ForceId: { } force, RoleId: >= 1 and <= 7 } viewer)
        {
            World.Notify("세력에 소속되어야 파벌을 살펴볼 수 있습니다.");
            return;
        }

        session.RefreshHeirs();
        ushort? governor = viewer.CityId is { } city
            ? World.GetCity(city).GetComponent<CityAffiliationComponent>()?.Read().GovernorId : null;
        Dictionary<ushort,byte?> roster = [];
        for (ushort id = 1; id <= 1000; id++)
            if (World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                { RoleId: >= 1 and <= 7 } post && post.ForceId == force)
                roster.Add(id, post.CityId);

        string Place(ushort id) => World.City(id).Name;
        AdvisorAbility Stats(ushort id)
        {
            var officer = World.Officer(id);
            return new(officer.Leadership,officer.Strength,officer.Intelligence,officer.Politics,officer.Charm);
        }

        // 마지막 묶음은 무소속이다. 파벌도는 파벌만 보인다.
        ChartGroup[] Groups() => FactionChart.Build(session.Politics, force, hero.Id, viewer.LordId == hero.Id,
            governor == hero.Id ? viewer.CityId : null, roster, OfficerName, Place, Stats)[..^1];
        var groups = Groups();
        if (groups.Length == 0)
        {
            World.Notify("아직 확인된 파벌이 없습니다.");
            return;
        }

        byte[] Face(ushort id, bool small) =>
            World.TryGetOfficer(id)?.GetComponent<OfficerComponent>() is { } officer
            ? S8.Titles.TitlePortrait.Read(Context.GameDirectory,
                MemoryAccess.Read<ushort>(officer.Memory.Offset(0x2e)), small) : [];

        chart = new FactionScreen(groups, hero.Id, OfficerName, Place, Face, () => CloseFactionChart(),
            Stats,(slot,candidate) =>
            {
                var before=session.Politics;
                if (!session.AssignAdvisor(slot,candidate)) return false;

                LogPolitics(before);
                return true;
            },() => session.Politics,force,World.Confirm,candidate =>
            {
                var before = session.Politics;
                bool changed = session.DeclareHeir(candidate);
                if (changed) LogPolitics(before);
                else World.Notify("세력이나 수장이 바뀌어 지지 선언을 보류했습니다.");
            },(lord,candidate,action)=>
            {
                var before=session.Politics;
                string result=session.InfluenceHeir(lord,candidate,action);
                LogPolitics(before);

                return result;
            }, Groups, roster.Keys.ToArray(), (id,leader) =>
            {
                var before = session.Politics;
                var message = session.ChangeMembership(force,id,leader,Stats(hero.Id).Politics);
                LogPolitics(before);
                File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                    $"파벌 인사  주인공 {OfficerName(hero.Id)}  대상 {OfficerName(id)}  {(leader == 0 ? "탈퇴" : OfficerName(leader)+" 일파")}  {message}{Environment.NewLine}");

                return message;
            }, message => World.Notify(message),(officer,policy,work,slot) =>
            {
                if (!session.Direct(force,officer,policy,work,slot)) return false;
                File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                    $"파벌 지시  수장 {OfficerName(hero.Id)}  담당 {OfficerName(officer)}  {FactionScreen.OrderName(policy,work,slot)}{Environment.NewLine}");
                return true;
            },(target,action)=>
            {
                var before=session.Politics;
                var result=session.Negotiate(force,target,action,OfficerName);
                LogPolitics(before);
                if (action is Embassy.Unite or Embassy.Federate)
                    File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                        $"통합 제안 / 수장 {OfficerName(hero.Id)} / 상대 {OfficerName(target)} / {result}\n");

                return result;
            },()=>session.AvailablePurges(force),motion=>
            {
                var before=session.Politics;
                session.SubmitPurge(force,motion);
                if (ReferenceEquals(before,session.Politics)) return "일파나 대상의 상황이 바뀌어 안건을 철회했습니다.";

                LogPolitics(before);
                return session.Politics.Purges![^1].Report(OfficerName);
            },demand=>
            {
                var before=session.Politics;
                string result=session.ResolvePressure(force,demand,null);
                LogPolitics(before);

                return result;
            },CurrentUprising,plan=>
            {
                pendingUprising=plan;
                CloseFactionChart();
                World.RequestScreenReady();
            });
        bool ready = false;

        try
        {
            chart.View.OpenHiddenUnderGameDialogs();
            chart.View.SetGlobalBarHidden(true);
            chart.Build(Context.GameDirectory);
            using var caption = typeof(FactionArt).Assembly.GetManifestResourceStream("faction-caption.g1t")!;
            byte[] text = new byte[caption.Length];
            caption.ReadExactly(text);
            World.SetHeaderCaption(text, raise: true);
            chart.View.RevealWithFade();
            SetChartAmbience(true);
            StartScreenMusic(S8.Titles.TitleEngineSound.Faction);
            ready = true;
        }
        finally
        {
            if (!ready) CloseFactionChart();
        }
    }

    private void CloseFactionChart(bool close = true)
    {
        var current = chart;
        chart = null;
        if (current == null) return;

        SetChartAmbience(false);
        chartPaused.Clear();
        StopScreenMusic(true);
        current.List?.Dispose();
        World.SetHeaderCaption(null);
        if (close) current.View.Close();
    }
}


// 자리와 크기는 원작 상관도 화면(1920x1080)에서 잰 값을 따른다: 왼쪽 큰 초상 판 296x414(120,128),
// 오른쪽 판 547~1797, 판 머리띠 44, 무장 칸 144(간격 171), 아래 가운데 「뒤로」.
internal sealed partial class FactionScreen(ChartGroup[] groups, ushort hero, Func<ushort,string> name,
    Func<ushort,string> city, Func<ushort,bool,byte[]> read, Action close,
    Func<ushort,AdvisorAbility> stats, Func<int,ushort,bool> assign,
    Func<MarchLedger> ledger, byte force, Func<string,Action<bool>,bool> confirm, Action<ushort> pledge,
    Func<ushort,ushort,HeirAction,string> influenceHeir,
    Func<ChartGroup[]> rebuild, ushort[] officers, Func<ushort,ushort,string> move, Action<string> notify,
    Func<ushort,Direction,Duty,int,bool> direct, Func<ushort,Embassy,string> negotiate,
    Func<PurgeMotion[]> purgeOptions,Func<PurgeMotion,string> submitPurge,Func<FactionPower,string> pressure,
    Func<UprisingPlan?> uprisingPlan,Action<UprisingPlan> rise)
{
    internal readonly GameCanvas View = new();
    internal UiScene? List;
    private Dictionary<string,int> art = null!;

    private readonly Dictionary<(ushort,bool),int> faces = [];
    private readonly Dictionary<int,(int Plain,int Lit)> highlights = [];
    private readonly int[] decisions = new int[3], accepted = new int[3], rejected = new int[3];
    private readonly int[] knots = new int[5];

    private readonly (int Strip,int Text)[] tallies = new (int,int)[3];
    private readonly (int Back,int Face,int Frame,int Shadow,int Name)[] cards = new (int,int,int,int,int)[3];
    private int page, motion, title, number, heading, leader, caption, demand, influence, unity, mood, proposal;
    private int goalTitle, goalSeason, goalWins, goalLosses, goalResult, goalLine1, goalLine2;
    private ChartGroup Group => groups[page];

    private MarchIssue? Issue => Group.Agenda.ElementAtOrDefault(motion);
    private const int Previous = 1, Next = 2, Browse = 3, Officers = 5, Agenda = 6, Votes = 7, Back = 8;
    private const int Left = 120, Top = 128, FrameWidth = 296, FrameHeight = 414;
    private const int PanelLeft = 547, FullWidth = 1250, PanelWidth = (FullWidth-18)/2, Band = 44, NavTop = 40;
    private const int DemandTop = 128, DemandHeight = 168, VoteTop = 310, VoteHeight = 240;
    private const int RecentTop = 576, RecentHeight = 188, LowerBottom = 936;
    private const int HalfWidth = (PanelLeft+FullWidth-Left-19)/2;
    private const int BoxMargin = 16, BoxGap = 12, BoxWidth = (PanelWidth - 2*BoxMargin - 2*BoxGap) / 3;
    private const int BoxTop = VoteTop + Band + 10, Strip = 36, CardTop = BoxTop + Strip + 10, BoxHeight = Strip + 136;
    private const int Card = 116, Inset = 9;
    // 찬성은 파랑, 반대는 빨강, 기타는 유보·발언 없음.
    private static readonly int[] Sides = [1, -1, 0];

    private int Label(string text,int x,int y,int width,int height,int size,int color = 1) =>
        View.Text(text,x,y,width,height,size | 0x100,palette:color);
    private int Picture(string key,int x,int y,int width,int height) =>
        View.Image(art[key],x,y,width,height);

    private void Button(int sprite,int x,int y,int w,int h,int action)
    {
        int lit = View.NativeImage(sprite+1,x,y,w,h,action);
        int plain = View.NativeImage(sprite,x,y,w,h,action);
        highlights.Add(action,(plain,lit));
        View.SetVisible(lit,false);
    }

    internal void Build(string directory)
    {
        art = FactionArt.Load(View,directory);
        Picture("council-background",0,0,1920,1080);
        BuildNavigation();
        BuildLeader();
        BuildDemand();
        BuildVotes();
        BuildRecent();

        const int goalTop = RecentTop+RecentHeight+18;
        Panel("navy",Left,goalTop,HalfWidth,LowerBottom-goalTop);
        goalTitle = Label("",Left+8,goalTop,HalfWidth-16,Band,21,36);
        const int third = HalfWidth/3, y = goalTop+Band+5;
        goalSeason = Label("",Left,y,third,48,21);
        goalLine1 = Picture("divider",Left+third-2,y+5,4,38);
        goalWins = Label("",Left+third,y,third,48,21);
        goalLine2 = Picture("divider",Left+2*third-2,y+5,4,38);
        goalLosses = Label("",Left+2*third,y,third,48,21);
        goalResult = Label("",Left+8,goalTop+Band+54,HalfWidth-16,47,20);
        BuildSuccession();
        BuildBoard();
        Button(0x93,678,974,190,60,Relations);
        Label("일파 관계",678,974,190,60,22,0);
        Button(0x93,1052,974,190,60,Envoy);
        envoyLabel=Label("교섭 제안",1052,974,190,60,22,0);
        Button(0x70,915,958,90,90,Back);
        View.NativeImage(0x482,922,974,76,60);
        Refresh();
    }

    private void BuildNavigation()
    {
        Button(232,PanelLeft,NavTop+10,45,40,Previous);
        Picture("faction-name",PanelLeft+50,NavTop,248,60);
        title = Label("",PanelLeft+98,NavTop,152,60,22);
        Button(226,PanelLeft+303,NavTop+10,45,40,Next);
        number = Label("",PanelLeft+358,NavTop,130,60,24);
        Button(0x93,1050,NavTop,190,60,Membership);
        membershipLabel = Label("",1050,NavTop,190,60,22,0);
        Button(0x93,1260,NavTop,190,60,Invite);
        inviteLabel = Label("영입 및 포섭",1260,NavTop,190,60,22,0);

        const int browse = PanelLeft+FullWidth-248;
        int plain = View.Image(art["faction-list"],browse,NavTop,248,60,action:Browse);
        int lit = View.Image(art["faction-list"],browse-8,NavTop-2,264,64,action:Browse);
        highlights.Add(Browse,(plain,lit));
        View.SetVisible(lit,false);
        View.NativeImage(0x295,browse+56,NavTop+17,26,26);
        Label("파벌 일람",browse+84,NavTop,110,60,22,0);
    }

    private void BuildLeader()
    {
        Picture("leader",Left+8,Top+8,FrameWidth-16,FrameHeight-16);
        leader = Picture("leader",Left+8,Top+8,FrameWidth-16,FrameHeight-16);
        int plate = Top+FrameHeight-24-68;
        Picture("caption",Left+10,plate,FrameWidth-20,68);
        leaderBorder=Picture("border",Left,Top,FrameWidth,FrameHeight);
        policyHit=View.Image(art["border"],Left,Top,FrameWidth,FrameHeight,action:SetPolicy);
        policyBand=View.Image(art["faction-list"],Left+24,Top+FrameHeight-34,248,54,action:SetPolicy);
        policyText=Label("",Left+40,Top+FrameHeight-34,216,54,20,0);
        caption = Label("",Left+18,plate+12,FrameWidth-36,48,25,0);
    }

    // 띠 그림은 좌우 끝 약 6.4픽셀(그림 너비 1136 기준)과 위 모서리가 투명하다. 판 바탕을 그만큼 안으로 들이고
    // 띠 아래로 내려 깔아, 띠 끝과 둥근 모서리 밖으로 바탕이 삐져나오지 않게 한다(12-18 갈무리에서 잰 값).
    private void Panel(string band,int x,int top,int width,int height)
    {
        int inset = (int)Math.Round(6.4 * width / 1136);
        View.NativeImage(0x452,x+inset,top+Band/2,width-2*inset,height-Band/2);
        Picture(band,x,top,width,Band);
    }

    private void BuildDemand()
    {
        Panel("navy",PanelLeft,DemandTop,PanelWidth,DemandHeight);
        heading = Label("",PanelLeft+60,DemandTop,PanelWidth-120,Band,28,36);
        Button(0xd1,PanelLeft+PanelWidth-50,DemandTop+2,40,40,Officers);
        int row = DemandTop+Band+8;
        Picture("demand",PanelLeft+24,row,196,58);
        Label("공통 요구",PanelLeft+24,row,196,58,23);
        demand = Label("",PanelLeft+240,row,PanelWidth-264,58,27);

        int y = row+64, third = PanelWidth/3;
        influence = Label("",PanelLeft,y,third,50,20);
        Picture("divider",PanelLeft+third-2,y+4,4,42);
        unity = Label("",PanelLeft+third,y,third-50,50,19);
        for (int i=0;i<knots.Length;i++)
            knots[i] = Picture($"cohesion-{i+1}",PanelLeft+2*third-50,y+5,40,40);
        Picture("divider",PanelLeft+2*third-2,y+4,4,42);
        mood = Label("",PanelLeft+2*third,y,PanelWidth-2*third,50,20);
    }

    private void BuildVotes()
    {
        Panel("navy",PanelLeft,VoteTop,PanelWidth,VoteHeight);
        View.HitArea(PanelLeft+6,VoteTop+1,PanelWidth-64,Band-2,Agenda);
        proposal = Label("",PanelLeft+12,VoteTop,PanelWidth-68,Band,20,36);
        Button(0xd1,PanelLeft+PanelWidth-50,VoteTop+2,40,40,Votes);

        for (int i=0;i<3;i++)
        {
            int x = PanelLeft+BoxMargin+i*(BoxWidth+BoxGap);
            View.NativeImage(0x452,x,BoxTop,BoxWidth,BoxHeight);
            tallies[i] = (Picture(i switch {0=>"navy",1=>"red",_=>"gold"},x,BoxTop,BoxWidth,Strip),
                Label("",x,BoxTop,BoxWidth,Strip,21,i == 2 ? 1 : 36));
        }

        for (int i=0;i<cards.Length;i++)
        {
            int x = PanelLeft+BoxMargin+i*(BoxWidth+BoxGap)+(BoxWidth-Card)/2;
            cards[i] = (Picture("face",x+Inset,CardTop+Inset,Card-2*Inset,Card-2*Inset),
                Picture("face",x+Inset,CardTop+Inset,Card-2*Inset,Card-2*Inset),
                Picture(i switch {0=>"blueFrame",1=>"redFrame",_=>"frame"},x,CardTop,Card,Card),
                Picture("shadow",x+Inset,CardTop+Card-Inset-31,Card-2*Inset,31),
                Label("",x+Inset,CardTop+Card-Inset-28,Card-2*Inset,27,18,0));
        }
    }

    private void BuildRecent()
    {
        Panel("navy",Left,RecentTop,HalfWidth,RecentHeight);
        Label("최근 결정",Left,RecentTop,HalfWidth,Band,24,36);

        for (int i=0;i<3;i++)
        {
            int y = RecentTop+Band+3+i*46;
            decisions[i]=Label("",Left+8,y,HalfWidth-214,44,21);
            accepted[i]=Label("",Left+HalfWidth-202,y,194,44,21,11);
            rejected[i]=Label("",Left+HalfWidth-202,y,194,44,21,9);
        }
    }

    private void Portrait(int node,ushort id,bool small)
    {
        if (id != 0 && !faces.ContainsKey((id,small)))
        {
            var bytes = read(id,small);
            int image = bytes.Length == 0 ? -1 : View.LoadImage(bytes);
            if (image >= 0)
                image = small ? View.LoadImageRegion(image,512,512,34,24,416,416)
                    : View.LoadImageRegion(image,1024,1024,155,0,714,1024);
            faces.Add((id,small),image);
        }

        int face = faces.GetValueOrDefault((id,small),-1);
        if (face >= 0) View.SetImage(node,face);
        View.SetVisible(node,face >= 0);
    }

    private int Side(ushort id) => Issue?.Votes.FirstOrDefault(v => v.Officer == id)?.Side ?? 0;
    private static string Stance(int side) => side switch { -1=>"반대",1=>"찬성",_=>"유보" };

    private void Refresh()
    {
        var g = Group;
        RefreshMembership();
        RefreshDiplomacy();
        View.SetText(title,g.Name);
        View.SetText(number,$"{page+1} / {groups.Length}");

        var current=CurrentBloc;
        string officersText=current?.Union is { } union ? $"부대표 {name(union.Deputy)}" : $"확인 {g.Members.Length}명";
        View.SetText(heading,
            $"{g.Name}    {officersText}"
            +(current?.Power is { } power ? $"    {power.Status} {power.Held}/{power.Total}" : ""));
        Portrait(leader,g.Leader,false);
        View.SetVisible(leaderBorder,!Editable);
        View.SetVisible(policyHit,Editable);
        View.SetVisible(policyBand,Editable);
        View.SetVisible(policyText,Editable);
        if (Editable)
            View.SetText(policyText,"정책   "+Directions[(int)(CurrentBloc?.Board?.Policy ?? Direction.Free)].Name);
        View.SetText(caption,g.Leader == 0 ? g.Name : $"대표  {name(g.Leader)}");
        View.SetText(demand,g.Demand);
        View.SetText(goalTitle,g.GoalTitle);

        var progress = g.GoalProgress;
        View.SetVisible(goalLine1,progress.HasValue);
        View.SetVisible(goalLine2,progress.HasValue);
        View.SetText(goalSeason,progress?.Season ?? "");
        View.SetText(goalWins,progress?.Wins ?? (g.BoardVisible ? "다음 평정부터 집계" : "비공개"));
        View.SetText(goalLosses,progress?.Losses ?? "");
        View.SetText(goalResult,g.GoalResultText);
        RefreshSuccession();
        View.SetText(influence,$"영향력  {g.Influence}");
        View.SetText(unity,$"결속  {g.Unity}");
        for (int i=0;i<knots.Length;i++) View.SetVisible(knots[i],g.Cohesion == i+1);
        View.SetText(mood,$"만족도  {g.Mood}");
        View.SetText(proposal,Issue is { } issue ?
            $"파벌 목표: {FactionChart.Topic(issue,city)}"
            + (g.Agenda.Length > 1 ? $"    {motion+1} / {g.Agenda.Length}" : "") :
            "파벌 목표: 확인된 목표 없음");

        for (int i=0;i<3;i++)
        {
            View.SetText(decisions[i],
                g.Decisions.ElementAtOrDefault(i) ?? (i==1 && g.Decisions.Length==0 ? "확인된 결정 없음" : ""));
            var result = g.Effects.ElementAtOrDefault(i);
            View.SetText(accepted[i],result is { Accepted:true } ? result.Text : "");
            View.SetText(rejected[i],result is { Accepted:false } ? result.Text : "");
        }

        RefreshCards(g);
        RefreshBoard();
    }

    private void RefreshCards(ChartGroup g)
    {
        for (int i=0;i<3;i++)
        {
            var row = g.Members.Where(id => Side(id) == Sides[i]).ToArray();
            View.SetText(tallies[i].Text,$"{(i == 2 ? "기타" : Stance(Sides[i]))}  {row.Length}명");
            var c = cards[i];
            bool shown = row.Length > 0;
            View.SetVisible(c.Shadow,shown);
            View.SetVisible(c.Name,shown);

            if (shown)
            {
                Portrait(c.Face,row[0],true);
                View.SetText(c.Name,name(row[0]));
            }
            else
            {
                View.SetImage(c.Face,art["vacant"]);
                View.SetVisible(c.Face,true);
            }
        }
    }

    internal void Input(ScriptEvent kind,int action)
    {
        if (confirmingHeir || confirmingMembership) return;

        if (kind == ScriptEvent.Select)
        {
            FocusBoard(action);
            FocusHeirs(action);

            foreach (var (id,button) in highlights)
            {
                if (id == Envoy && !canTalk) continue;
                if (id == Neutral && !canEndorse) continue;
                if (id == Membership && !canMove || id == Invite && !canInvite) continue;

                View.SetVisible(button.Plain,id != action);
                View.SetVisible(button.Lit,id == action);
            }

            return;
        }

        if (kind != ScriptEvent.Click || List != null) return;
        if (BoardClick(action)) return;

        if (action==SetPolicy)
        {
            Orders(-1);
            return;
        }

        if (action < 0)
        {
            close();
            return;
        }

        var g = Group;
        switch (action)
        {
            case Relations:
                ShowRelations();
                return;
            case Envoy:
                if (canTalk) ShowTalks();
                return;
            case Membership:
                if (canMove && Group.Members.Contains(hero)) ShowPersonnel();
                else if (canMove) AskMembership(hero);
                return;
            case Invite:
                if (canInvite) PickRecruit();
                return;
            case >= Endorse and < Endorse+4:
                ChooseHeir(action-Endorse);
                return;
            case Neutral:
                ChooseHeir(-1);
                return;
            case Back:
                close();
                return;
            case Previous:
            case Next:
                if (groups.Length < 2) return;

                page = (page + groups.Length + (action == Next ? 1 : -1)) % groups.Length;
                break;
            case Browse:
                Show("파벌 일람",
                    groups.Select((b,i) =>
                        new UiRow(i,b.Name,
                            b.BoardVisible && b.Leader!=0 &&
                            ledger().Blocs.FirstOrDefault(x=>x.Leader==b.Leader)?.Board is { } board
                            ? $"{b.Demand}    정책  {Directions[(int)board.Policy].Name}" : b.Demand)).ToArray(),
                    i => {
                        page = i;
                        motion = 0;
                    });
                return;

            case Agenda:
                if (g.Agenda.Length > 1)
                    Show("파벌 목표",g.Agenda.Select((a,i) => new UiRow(i,FactionChart.Topic(a,city),
                        a.Proceeded switch { true=>"실행",false=>"철회",_=>"논의 중" })).ToArray(),i => motion=i);
                return;
            case Officers:
                if (g.Members.Length == 0) return;

                if (g.Leader == 0) View.ShowSocialList(g.Members);
                else ShowTrustList(g);
                return;
            case Votes:
                if (g.Members.Length == 0 || Issue is not { } issue) return;

                ShowOpinionList(g,issue);
                return;
            default: return;
        }

        motion = 0;
        Refresh();
    }

    private void ShowTrustList(ChartGroup g)
    {
        var bloc=CurrentBloc;
        var ids=g.Members.OrderByDescending(id=>id==g.Leader).ThenByDescending(id=>bloc?.Regard(id)).ToArray();
        var trust=ids.Select(id=>TrustDetail(bloc,id)).ToArray();
        var roles=ids.Select(id=>{
            if (id==g.Leader) return "수장";
            int slot=Array.IndexOf(g.Advisors,id);
            return slot>=0 ? Offices[slot] : "구성원";
        }).ToArray();
        ShowMemberTable("FactionTrustList",
            dialog=>dialog.ShowOfficerTrust(ids,hero,$"{g.Name}    수장에 대한 신뢰",trust,roles));
    }

    private void Show(string title,UiRow[] rows,Action<int> select,string prompt="살펴볼 항목을 선택하십시오.",
        bool orders=false)
    {
        List = new UiScene();
        var dialog = List.Create("FactionList");
        dialog.OrderColumns=orders;
        int chosen = -1;
        dialog.Selected = i => chosen = i;

        dialog.Closing = (accepted,_) =>
        {
            List?.Dispose();
            List = null;
            if (!accepted || chosen < 0) return;

            select(chosen);
            Refresh();
        };

        dialog.Show(DialogKind.List,title,rows,caption:prompt);
    }

    // 원작 장수 일람을 「의견」 탭 하나로 띄운다. 무장을 골라도 할 일은 없다.
    private void ShowOpinionList(ChartGroup g,MarchIssue issue)
    {
        var stances = new string[g.Members.Length];
        var reasons = new string[g.Members.Length];

        for (int i=0;i<g.Members.Length;i++)
        {
            var (side,reason,second)=FactionChart.Opinion(issue,g.Members[i]);
            stances[i]=side switch { null=>"기록 없음",1 or -1=>Stance(side.Value),_=>"유보" };
            reasons[i]=second.Length==0 ? reason : $"{reason} {second}";
        }

        ShowMemberTable("FactionOpinionList",dialog=>dialog.ShowOfficerOpinions(g.Members,hero,
            $"{g.Name}    {FactionChart.Topic(issue,city)}",stances,reasons));
    }

    private void ShowMemberTable(string key,Action<DialogComponent> open)
    {
        List = new UiScene();
        var dialog = List.Create(key);

        dialog.Closing = (_,_) => {
            List?.Dispose();
            List = null;
        };

        try { open(dialog); }
        catch (InvalidOperationException)
        {
            List?.Dispose();
            List = null;
        }
    }
}
