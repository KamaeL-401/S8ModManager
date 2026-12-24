using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    static byte[] saved = [];
    static int saveWrites;
    static int checks;
    static void CheckFactionPages()
    {
        var assembly = typeof(FactionArt).Assembly;
        using var regions = assembly.GetManifestResourceStream("regions.json")!;
        var frames = System.Text.Json.JsonSerializer.Deserialize<Dictionary<string,int[]>>(regions)!;
        using var stream = new System.IO.Compression.GZipStream(assembly.GetManifestResourceStream("chart.g1t.gz")!,
            System.IO.Compression.CompressionMode.Decompress);
        var atlas = new byte[56+2048*2048*4];
        stream.ReadExactly(atlas);
        Check(stream.ReadByte()==-1 && BitConverter.ToInt32(atlas,8)==atlas.Length &&
            frames.Count==20 && frames.Values.All(r=>r[0]+r[2]<=2048 && r[1]+r[3]<=2048),
            "파벌도 내장 그림 스무 영역과 파일 길이");
        var gold = frames["assign"];
        var grey = frames["assign-disabled"];
        int Center(int[] r) => 56 + ((r[1]+r[3]/2)*2048+r[0]+r[2]/2)*4;
        var badges = Enum.GetValues<DutyState>().Select(state => frames[new DutyStrip(state,"").Style.Band]).ToArray();
        Check(badges.All(r => r[2]==144 && r[3]==72 && atlas[Center(r)+3]==255 &&
            atlas[56+(r[1]*2048+r[0])*4+3]==0) && badges.Select(r=>BitConverter.ToInt32(atlas,Center(r))).Distinct().Count()==4,
            "자문회 업무 전용 명패 네 종류의 크기와 배경색, 투명 모서리");
        int plate = Center(frames["faction-name"]), listPlate = Center(frames["faction-list"]);
        Check(atlas[plate+2]>atlas[plate] && atlas[listPlate]>atlas[listPlate+2] &&
            Enumerable.Range(0,4).All(i=>atlas[Center(frames[$"office-{i}"])+3]>230),
            "금색 일파 명패와 남색 일람 단추 및 자문회 직책 네 가지");
        Check(atlas[Center(gold)+3]>230 && atlas[Center(grey)+3]>230 &&
            atlas[Center(gold)+2]>atlas[Center(gold)]+50 &&
            Math.Abs(atlas[Center(grey)+2]-atlas[Center(grey)])<50,"금색과 회색 배정 매듭 분리");
        using var header = assembly.GetManifestResourceStream("faction-caption.g1t")!;
        byte[] prefix = new byte[56];
        header.ReadExactly(prefix);
        Check(header.Length==56+1024*256*4 && BitConverter.ToInt32(prefix,8)==header.Length &&
            prefix[37]==1 && prefix[38]==0x8a,"꿈 선택과 같은 원작 제목 띠용 글자 그림");
        Check(new ChartOutcome(false,-1).Text=="미수용  -1" && new ChartOutcome(true,null).Text=="수용",
            "최근 결정의 수용 여부와 증감 표시 분리");
        var pack = new byte[108+20+4096*4096];
        Convert.FromHexString("475431473036303034d1c801440000000a0000000a000000").CopyTo(pack,0);
        Convert.FromHexString("280000003c000001").CopyTo(pack,68);
        pack[108]=16;
        pack[^1]=99;
        var page = FactionArt.FirstPage(pack);
        Check(BitConverter.ToInt32(page,8)==page.Length && BitConverter.ToInt32(page,16)==1 &&
            page[36]==16 && page[^1]==99, "상관도 첫 장 시작과 끝 보존");
        MarchIssue Opposed(int stamp) => new(stamp, stamp, 1, 5, 6, 1, 0, 0,
            [new(2, -1, MarchDemand.Guard, MarchReason.Stability)]);
        Check(FactionChart.Topic(Opposed(1) with { Kind=CouncilKind.Technology },_=>"성도")=="기술 개발" &&
            FactionChart.Topic(Opposed(1) with { Kind=CouncilKind.Conscription },_=>"성도")=="성도 징병",
            "평정 기술은 세력 전체, 징병은 해당 도시");
        var techOpinions = Opposed(1) with { Kind=CouncilKind.Technology, Votes=[
            new(1,1,MarchDemand.Advance,MarchReason.Proposal),
            new(2,-1,MarchDemand.Guard,MarchReason.Expense,MarchReason.Priority),
            new(3,0,MarchDemand.Guard,MarchReason.None)] };
        Check(FactionChart.Opinion(techOpinions,1)==(1,"직접 안건을 건의함",""),"의견 일람 제안자 구분");
        Check(FactionChart.Opinion(techOpinions,2)==(-1,"군자금 부족","기술 개발보다 수비 병력 보충 우선"),
            "의견 일람 반대 사유 두 가지 표시");
        Check(FactionChart.Opinion(techOpinions,3).Side==0 && FactionChart.Opinion(techOpinions,4).Side==null,
            "의견 일람 유보와 미기록 구분");
        var bloc = new MarchBloc(1, MarchDemand.Advance, 5, 1, [1, 2, 3, 4], Weight: 4, Total: 20, Satisfaction: -2);
        var book = MarchLedger.Empty with { Issues = [Opposed(1), Opposed(2)],
            Blocs = [bloc, bloc with { Force = 2, Leader = 99, Members = [99, 100] }] };
        OfficerAffiliation Post(ushort id) => new(7, null, id == 4 ? (byte)2 : (byte)1, 9, id == 2 ? (byte)5 : (byte)6);
        List<FactionPage> See(ushort hero, bool governor = false, MarchLedger? data = null) =>
            FactionView.Pages(data ?? book, 1, hero, Post(hero) with { CityId = 5 }, governor ? hero : null,
                id => Post(id), id => $"장수{id}", _ => "강릉");
        var recorded = book;
        for (int i = 3; i <= 6; i++)
            recorded = FactionChart.Record(recorded, recorded with {
                Issues = [.. recorded.Issues, Opposed(i) with { Proceeded = true }],
                Blocs = [bloc with { Satisfaction = i-4 }], Council = i });
        Check(recorded.Blocs[0].Decisions is [{Index:3}, {Index:4}, {Index:5,Aligned:0,Voters:1,Change:1}],
            "파벌도 최근 세 건에 당시 투표와 실제 만족도 변화 저장");
        var restored = MarchLedger.Restore(recorded.Pack());
        Dictionary<ushort,byte?> roster = new() { [1]=6,[2]=5,[3]=6,[8]=5 };
        ChartGroup[] Chart(ushort id,byte? home=null) => FactionChart.Build(restored,1,id,id==9,home,
            roster,n=>$"장수{n}",n=>n==5?"강릉":"양양");
        Check(Chart(9)[0] is { Unity:"와해", Cohesion:1, Influence:"20%", Agenda.Length:1, Effects.Length:3 } shown &&
            shown.Effects[2].Text=="수용  +1" && shown.Decisions[2].Contains("양양"), "파벌도 저장 후 결과와 지명 복원");
        Check(Chart(8)[0] is { Members.Length:0, Agenda.Length:0, Effects.Length:0, Influence:"보통" } &&
            Chart(8)[1].Members is [8], "다른 파벌의 비공개 명단과 무소속 분리");
        Check(Chart(8,5)[0].Members is [2] && Chart(3)[0] is { Members.Length:3, Influence:"보통" },
            "관할지 태수와 타 도시 파벌원 구분");
        var cabinet = bloc with { Members = [1,2,3,4,5,6] };
        foreach (var (order,office,why) in new[] {
            (CouncilKind.Scheme,0,MarchReason.Strategist), (CouncilKind.March,1,MarchReason.Military),
            (CouncilKind.Technology,2,MarchReason.Administration), (CouncilKind.Collusion,3,MarchReason.Diplomacy) })
        {
            var advisor = new CouncilAdvisors(cabinet,[2,3,4,5],[90,90,90,90]);
            ushort speakerId = advisor.Seats[office];
            List<MarchVote> opinions = cabinet.Members.Reverse()
                .Select(id => new MarchVote(id,0,MarchDemand.None,MarchReason.None)).ToList();
            int speakerIndex = opinions.FindIndex(v => v.Officer == speakerId);
            opinions[speakerIndex] = new(speakerId,-1,MarchDemand.Guard,MarchReason.Expense);
            opinions[0] = new(6,1,MarchDemand.Advance,MarchReason.Proposal);
            advisor.Skills[office] = 69;
            List<AdvisorReport> reports = [];
            advisor.Persuade(order,opinions,6,reports);
            Check(reports.Single().Skipped == "역량 70 미만","담당자 역량 부족 기록");
            Check(opinions.Count(v=>v.Side<0)==1,"담당 능력 하한 미달은 설득 없음");
            advisor.Skills[office] = 90;
            reports.Clear();
            advisor.Persuade(order,opinions,6,reports);
            var report = reports.Single();
            var line = report.Describe(id => $"장수{id}");
            Check(report.Officer == speakerId && report.Skill == 90 && report.Trust == cabinet.Regard(speakerId)
                && report.Targets.Count == 2 && report.Targets.All(id => line.Contains($"장수{id} 유보 → 반대"))
                && line.Contains("신뢰도") && line.Contains($"장수{speakerId}"), "설득 담당과 대상별 반대 전환 기록");
            Check(opinions.Count(v=>v.First==why && v.Side==-1)==2 && opinions[0].Side==1 &&
                opinions[^1].Side==0 && opinions[speakerIndex].First==MarchReason.Expense,
                "직책별 유보자 설득과 수장·기존 찬반 보존");
        }
        var civil = new CouncilAdvisors(cabinet,[0,0,3,0],[0,0,70,0]);
        List<MarchVote> undecided = [new(4,0,MarchDemand.None,MarchReason.None),
            new(2,0,MarchDemand.None,MarchReason.None)];
        List<AdvisorReport> audit = [];
        civil.Persuade(CouncilKind.Conscription,undecided,8,audit);
        civil.Persuade(CouncilKind.March,undecided,8,audit);
        civil.Persuade(CouncilKind.Conscription,[new(3,0,MarchDemand.None,MarchReason.None)],8,audit);
        civil.Persuade(CouncilKind.Conscription,[new(3,1,MarchDemand.Advance,MarchReason.None)],8,audit);
        Check(audit[0].Skipped=="담당자 표결 불참" && audit[1].Skipped=="담당 공석" &&
            audit[2].Skipped=="담당자 입장 유보" && audit[3].Describe(id=>id.ToString()).Contains("유보자 없음"),
            "설득 불참과 공석, 담당 유보와 대상 없음 구분");
        Check(undecided.All(v=>v.Side==0),"불참한 내정 담당은 설득하지 않음");
        undecided.Add(new(3,1,MarchDemand.Advance,MarchReason.PolicySupport));
        civil.Persuade(CouncilKind.March,undecided,8);
        Check(undecided[0].Side==0 && undecided[1].Side==0,"군사 담당 공석에 내정 담당 대행 없음");
        civil.Persuade(CouncilKind.Conscription,undecided,8,audit);
        Check(audit.Last().Describe(id=>id.ToString()).Contains("2 유보 → 찬성"), "내정 담당 찬성 전환 기록");
        Check(undecided[0].Side==0 && undecided[1].Side==1,"정치 70이면 순서와 무관하게 한 명만 설득");
        var ability = new AdvisorAbility(100,80,40,90,60);
        Check(ability.Score(0)==55 && ability.Score(1)==94 && ability.Score(2)==75 && ability.Score(3)==72,
            "직책별 역량 가중치");
        Check((ability with { Intelligence=0,Politics=0 }).Score(1)==94 &&
            (ability with { Intelligence=100 }).Score(3)==72,"군사와 교섭에 관계없는 능력 제외");
        var remote = new CouncilAdvisors(cabinet,[0,3,0,0],[0,90,0,0],[null,7,null,null]);
        List<MarchVote> townVotes = [new(2,0,MarchDemand.None,MarchReason.None),
            new(4,0,MarchDemand.None,MarchReason.None),new(5,1,MarchDemand.Advance,MarchReason.Superior)];
        remote.Persuade(CouncilKind.March,townVotes,1,audit,7,_=>-1);
        Check(audit.Last().Skipped=="담당자 표결 불참","같은 도시 불참자는 서신 불가");
        remote.Skills[1]=79;
        remote.Persuade(CouncilKind.March,townVotes,1,audit,8,_=>-1);
        Check(audit.Last().Skipped=="서신 역량 80 미만","서신 역량 하한");
        remote.Skills[1]=90;
        remote.Persuade(CouncilKind.March,townVotes,1,audit,8,_=>0);
        Check(audit.Last().Skipped=="담당자 입장 유보","서신 유보는 설득하지 않음");
        remote.Persuade(CouncilKind.March,townVotes,1,audit,8,_=>-1);
        Check(townVotes.Count==3 && townVotes[0].Side==-1 && townVotes[1].Side==0 && townVotes[2].Side==1 &&
            audit.Last().Describe(id=>id.ToString(),_=>"월수").Contains("월수 서신"),"서신은 한 표만 전환하고 참석자 보존");
        var active = AdvisorActivity.Record(cabinet,Opposed(6),audit.Last());
        var savedBoard = MarchLedger.Restore((book with { Blocs=[active],Council=6 }).Pack()).Blocs.Single();
        Check(DutyStrip.For(savedBoard,1,3,90,6) is { State:DutyState.Success, Detail:"출진  서신 설득 1명" },
            "직책별 설득 결과와 서신 구분 저장");
        Check(DutyStrip.For(savedBoard,1,3,90,7).State==DutyState.Ready &&
            DutyStrip.For(savedBoard,1,4,60,6).State==DutyState.Blocked,
            "평정 변경과 담당 교체 뒤 이전 결과 숨김");
        var waiting = AdvisorActivity.Record(active,Opposed(6),audit[^2]);
        Check(waiting.Activity?.Length==1 && DutyStrip.For(waiting,1,3,90,6).State==DutyState.Waiting,
            "같은 직책의 최신 결과만 표시하고 유보를 실패로 표시하지 않음");
        Check(Enum.GetValues<DutyState>().Select(state=>new DutyStrip(state,"").Style.Text).Distinct().Count()==4,
            "업무 상태를 색 없이도 구별");
        townVotes.Add(new(3,1,MarchDemand.Advance,MarchReason.Superior));
        remote.Persuade(CouncilKind.March,townVotes,1,audit,8,_=>-1);
        Check(townVotes[1].Side==1 && audit.Last().LetterCity==null,"현장 입장이 서신보다 우선");
        int Ability(ushort id,int slot) => id switch { 2=>slot==2?95:60,3=>slot==1?99:80,4=>90,_=>50 };
        Check(AdvisoryBoard.Arrange(cabinet,8,_=>true,Ability) is [4,3,2,5],"수장 제외 직책별 역량 순 배정");
        Check(AdvisoryBoard.Arrange(cabinet,8,id=>id<=3,Ability) is [3,2,0,0],"후보 부족 시 공석");
        Check(AdvisoryBoard.Arrange(cabinet,1,_=>true,Ability) is [0,0,0,0],"주인공 수장 직접 인선");
        var appointed = AdvisoryBoard.Assign(restored,1,0,3);
        Check(AdvisoryBoard.Assign(appointed,1,1,3)==appointed &&
            AdvisoryBoard.Assign(appointed,1,1,1)==appointed &&
            AdvisoryBoard.Assign(appointed,1,1,8)==appointed &&
            AdvisoryBoard.Assign(appointed,2,1,2)==appointed,"겸직·수장·외부 무장·권한 없는 인선 차단");
        var changed = AdvisoryBoard.Assign(appointed,1,0,2);
        changed = AdvisoryBoard.Assign(changed,1,1,3);
        var vacant = MarchLedger.Restore(AdvisoryBoard.Assign(changed,1,0,0).Pack());
        Check(vacant.Blocs[0].Board?.Seats is [0,3,0,0] && changed.Blocs[0].Board?.Seats is [2,3,0,0],
            "교체와 해임 후 저장 복원");
        Check(AdvisoryBoard.Reconcile(changed.Blocs[0] with { Leader=4 }).Board==null &&
            AdvisoryBoard.Reconcile(changed.Blocs[0] with { Members=[1,3] }).Board?.Seats is [0,3,0,0],
            "수장 변경과 파벌원 이탈 시 인선 정리");
        Check(Chart(1)[0].Candidates is [2,3] && !Chart(8)[0].BoardVisible &&
            Chart(8)[0].Advisors is [0,0,0,0],"인선 후보와 외부인의 열람 제한");
        var guest = See(8);
        Check(guest.Count == 1 && guest[0].Rows is [{ Name: "장수1 일파", Duration: "비공개", Source: "보통" }],
            "다른 파벌은 수장·주장·대략적인 영향력만 공개");
        var member = See(3);
        Check(member[0].Rows[0].Duration == "불만" && member[1].Rows.Length == 3 &&
            member[1].Rows.All(r => r.Effect == "—" && r.Name != "장수4"), "일원 명단과 이적자 제외");
        var chief = See(1);
        Check(chief[0].Rows[0].Source.Contains("20%") && chief[1].Rows[1].Effect.Contains("두 평정"), "수장 상세 동향");
        var local = See(8, true);
        Check(local[1].Rows is [{ Name: "장수2", Effect: "이탈 조짐" }] && local[0].Rows[0].Duration == "불만 (-2)",
            "태수 관할만 공개");
        Check(See(3, true)[1].Rows.Count(r => r.Effect != "—") == 1, "일원과 태수 권한 중첩");
        Check(See(9)[1].Rows.Length == 3 && See(9)[1].Rows[1].Effect == "이탈 조짐", "군주 전체 명단과 제한된 동향");
        var many = book with { Blocs = [bloc with { Leader = 0, Members = [1,2,3,5,6,7,8,9,10] }] };
        var pages = See(9, data: many);
        Check(pages.Count == 3 && pages[0].Rows[0].Name == "수장 추대 중" &&
            pages[1].Rows.Length == 8 && pages[2].Rows.Length == 1, "수장 미정과 명단 장 넘김");
        Check(See(9, data: MarchLedger.Empty).Count == 0, "파벌 미결성");
    }
    static void CheckFactionEpisodes()
    {
        static string Name(ushort id)=>$"장수{id}";
        MarchLedger raw=new(2401,[],[new(1,MarchDemand.Advance,5,1,[1,2]),new(1,MarchDemand.Guard,5,5,[5,6])]);
        var book=raw.ChronicleSince(MarchLedger.Empty,1,Name);
        HashSet<ushort> present=[1,2,5,6];
        (MarchLedger yes,MarchLedger no) Play(MarchLedger before,EpisodeKind kind)
        {
            var scene=before.ChooseEpisode(1,1,present)!;
            Check(scene.Kind==kind && before.ChooseEpisode(1,1,[1])==null,"파벌 사건의 조건과 참석자");
            var script=scene.Script(Name);
            var lines=script.Lines(1,scene.Speaker);
            Check(EventTalk.Encode(lines).Length>0 && lines.Count(l=>l.Control==EventTalkControl.ButtonText)==2 &&
                lines[^1].Control==EventTalkControl.Join,"연의전 두 갈래 대사와 합류");
            MarchLedger Resolve(bool first)
            {
                var next=before.ResolveEpisode(1,scene,first).ChronicleSince(before,1,Name);
                var loaded=MarchLedger.Restore(next.Pack());
                Check(loaded.Episode==next.Episode && loaded.ChooseEpisode(1,1,present)==null &&
                    loaded.Chronicle!.Single(e=>e.Kind==script.Kind).Text.Contains(first ? script.First : script.Second),
                    "파벌 사건 결정 저장·복원 및 중복 방지");
                return loaded;
            }
            return (Resolve(true),Resolve(false));
        }
        var leak=book with { Insiders=[new(2401,1,5,1,6,Betrayal.Leak)] };
        var letter=Play(leak,EpisodeKind.Letter);
        Check(letter.yes.Blocs[1].Regard(6)==-1 && letter.no.Relation(1,1,5).Trust==1,"밀서 접수와 반환");
        Check(leak.ChooseEpisode(1,5,present)==null && (leak with { Council=2407 }).ChooseEpisode(1,1,present)==null,
            "기밀을 빼앗긴 일파에 내통자 비공개 및 기한 만료");
        var betrayal=Play(book with { Insiders=[new(2401,1,1,5,2,Betrayal.Caught)] },EpisodeKind.Betrayal);
        Check(betrayal.yes.Blocs[0].Regard(2)==2 && betrayal.no.Blocs[0].Regard(2)==-1,"배신 용서와 질책");
        SecretOperation op=new(2401,1,5,1,Embassy.Leak,0,50,60,0,0,true);
        var report=Play(book with { Operations=[op] },EpisodeKind.Report);
        Check(report.yes.Relation(1,1,5).Trust==-1 && report.no.Blocs[0].Regard(2)==1 &&
            (book with { Operations=[op with { Roll=59 }] }).ChooseEpisode(1,1,present)==null,"역추적 성공 시에만 고변");
        var meeting=Play(book.RecordAccord(new(1,1,5,2)),EpisodeKind.Meeting);
        Check(meeting.yes.Relation(1,1,5).Allied && meeting.no.Relation(1,1,5) is { Allied:false,Trust:1 },"밀회 연대와 거절");
        var peace=Play(book.RecordAccord(new(1,1,5,-1)),EpisodeKind.Peace);
        Check(peace.yes.Relation(1,1,5).Trust==1 && peace.no.Relation(1,1,5).Trust==-2 &&
            (peace.no with { Council=2407 }).ChooseEpisode(1,1,present)==null &&
            (peace.no with { Council=2413 }).ChooseEpisode(1,1,present)?.Kind==EpisodeKind.Peace,"화해 결과와 재회 간격");
    }

    static void CheckFactionChronicle()
    {
        static string Name(ushort id)=>$"장수{id}";
        var seats=Enumerable.Range(1,8).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        MarchBloc a=new(1,MarchDemand.Advance,5,1,[1,2,3,4]);
        MarchBloc b=new(1,MarchDemand.Guard,5,5,[5,6]);
        MarchLedger raw=new(2401,[],[a,b]);
        Check(FactionRecordBook.Read(null).Length==0 && FactionRecordBook.Read(raw.Pack()).Length==0,
            "파벌 기록이 없는 구판 저장의 기록서");
        var legacy=MarchLedger.Restore(raw.Pack()).ChronicleSince(MarchLedger.Empty,0,Name,true);
        Check(legacy.Chronicle is [{ Kind:"기존 파벌" },{ Kind:"기존 파벌" }],"기존 파벌의 결성 시점 추정 금지");
        var first=raw.ChronicleSince(MarchLedger.Empty,1,Name);
        var pages=FactionRecordBook.Read(first.Pack());
        var privateEvent=pages[0][0] with {Kind="밀서", Witness=2};
        Check(privateEvent.VisibleTo(2) && !privateEvent.VisibleTo(1) &&
            (privateEvent with {Kind="해산"}).VisibleTo(1) &&
            !(privateEvent with {Kind="내통 적발", Witness=null}).VisibleTo(2),
            "기록서에는 본인이 겪은 사건과 공개된 주요 사건만 표시");
        Check(pages.Length==2 && pages.All(p=>p is [{ When:"200년 1월",Kind:"결성" }]) &&
            first.Blocs[0].ChronicleId!=first.Blocs[1].ChronicleId,"사당에서 압축 장부의 연대기만 읽기");
        var changed=(first with { Blocs=[first.Blocs[0] with { Leader=2 },first.Blocs[1]] }).ChronicleSince(first,2,Name);
        var loaded=MarchLedger.Restore(changed.Pack());
        Check(loaded.Chronicle is [_,_,{ Kind:"수장 교체",Id:1 }] &&
            loaded.Measure(seats).ChronicleSince(loaded,2,Name).Chronicle!.Length==3,"수장 교체 시 이력 연결과 재계산 중복 방지");
        var dissolved=(loaded with { Council=2404,Blocs=[] }).ChronicleSince(loaded,2,Name);
        var again=(dissolved with { Council=2407,Blocs=[a] }).ChronicleSince(dissolved,1,Name);
        var archive=FactionRecordBook.Read(MarchLedger.Restore(again.Pack()).Pack());
        Check(archive.Length==3 && !archive[0][0].Closed && archive[0][0].Id!=1 &&
            archive.Any(g=>g is [{ Kind:"해산",Closed:true },{ Kind:"수장 교체" },{ Kind:"결성" }]),
            "해산 후 같은 수장이 재결성한 파벌을 구분하고 최근 사건부터 열람");
        var allied=first.RecordAccord(new(1,1,5,2,true)).ChronicleSince(first,1,Name);
        var merged=allied.Unite(1,1,5,seats,(_,_)=>0,_=>null,out _).ChronicleSince(allied,1,Name);
        Check(FactionRecordBook.Read(merged.Pack()).All(g=>g[0].Kind=="흡수 합병") &&
            merged.Chronicle!.Count(e=>e.Closed)==1,"흡수한 일파와 합류한 일파 양측 기록");
        var split=(first with { Blocs=[first.Blocs[0] with { Members=[1,2] },first.Blocs[1],
            a with { Leader=3,Members=[3,4] }] }).ChronicleSince(first,1,Name);
        Check(MarchLedger.Restore(split.Pack()).Blocs.Select(x=>x.ChronicleId).Distinct().Count()==3 &&
            split.Chronicle!.Any(e=>e.Id==1 && e.Kind=="분열"),"분리한 일파에 별도 연대기 부여");
        var secret=first.Operate(1,5,1,Embassy.Leak,(_,_)=>80,0).ChronicleSince(first,1,Name);
        Check(secret.Chronicle!.Length==2,"미발각 공작은 피해자 기록서에 노출하지 않음");
        var caught=first.Operate(1,5,1,Embassy.Leak,(_,_)=>80,99).ChronicleSince(first,1,Name);
        var expired=(caught with { Council=2416,Operations=[] }).ChronicleSince(caught,1,Name);
        Check(MarchLedger.Restore(expired.Pack()).Chronicle is [_,_,{ Kind:"방첩",Id:1 }],
            "공작 판정 자료가 만료된 뒤에도 방첩 사건 유지");
        Check(!(first with { Chronicle=[new(99,2401,"일파","결성","기록")] }).ValidChronicle(),
            "존재하지 않는 일파 기록 번호 거부");
    }

    static void CheckHeirRivalry()
    {
        var posts=Enumerable.Range(1,7).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        posts[1]=new(1,1);
        posts[4]=new(1,3);
        MarchBloc a=new(1,MarchDemand.Guard,10,4,[4,5]);
        MarchBloc b=new(1,MarchDemand.BackProposer,3,6,[6,7]);
        MarchLedger Review(MarchLedger ledger)=>ledger.ReviewSuccession(posts,4,(id,_)=>id is 2 or 3,
            (_,_)=>0,_=>3);
        var start=Review(new MarchLedger(100,[],[a,b])).Pledge(4,2).RecordAccord(new(1,4,6,1,true));
        Check(start.Blocs[1].Camp!.Support==3 && start.HeirOption(a,new(2,true,0))==null,
            "경쟁 파벌의 지지와 지지 미정 수장 제외");
        HeirTemper ambitious=new(new CouncilSeat(1,7){Temperament=0x1f0},-40);
        HeirTemper loyal=new(new CouncilSeat(1,7){Temperament=0x10f},40);
        var hostile=start.RecordAccord(new(1,4,6,-2));
        var chief=hostile.Blocs[0];
        Check(hostile.CampaignTarget(chief,ambitious)?.Id==3 && hostile.CampaignTarget(chief,loyal)?.Id==2 &&
            hostile.CampaignTarget(chief,default)?.Id==2,"적대 후보 실각과 자기 후보 회유의 성향별 우선순위");
        Check(start.CampaignTarget(chief,ambitious)?.Id==2 &&
            start.RecordAccord(new(1,4,6,-2,Promise:Embassy.March)).CampaignTarget(chief,ambitious)?.Id==2,
            "연대 또는 지지 약속을 맺은 파벌의 후보에 대한 자율 모함 금지");
        var schemer=chief with { Board=new(4,[5,0,0,0],Direction.Intrigue),
            Camp=chief.Camp! with { Candidates=chief.Camp!.Candidates.Select(c=>c.Id==2 ? c with { Courted=true } : c).ToArray() } };
        Check(hostile.CampaignTarget(schemer,default)?.Id==3 && hostile.CampaignTarget(schemer,loyal)==null &&
            hostile.CampaignTarget(schemer,ambitious with { Good=40 })==null,"회유가 끝나도 의리 높거나 선한 수장은 모함 자제");
        var eager=start.Campaign(4,2,HeirAction.Court,60,0,55,ambitious,ambitious);
        var wary=start.Campaign(4,2,HeirAction.Court,60,0,55,ambitious,loyal);
        Check(MarchLedger.Restore(eager.Pack()).HeirBids is [{ Chance:70,Won:true }] &&
            wary.HeirBids is [{ Chance:40,Won:false }],"후보 야망·의리와 수장과의 선악 일치에 따른 회유 및 복원");
        Check(start.Campaign(4,3,HeirAction.Discredit,60,0,45,ambitious,loyal).HeirBids is [{ Chance:45,Won:false }] &&
            start.Campaign(4,3,HeirAction.Discredit,60,0,45,ambitious,ambitious).HeirBids is [{ Chance:65,Won:true }],
            "의리와 평판이 높은 경쟁 후보의 모함 저항");
        Check(start.Campaign(4,2,HeirAction.Court,100,2,90,ambitious,ambitious).HeirBids is [{ Chance:90,Won:false }] &&
            start.Campaign(4,3,HeirAction.Discredit,0,0,9,loyal,loyal).HeirBids is [{ Chance:10,Won:true }],
            "주인공의 직접 행동과 성공률 상하한 보존");
        Check(ambitious.Resists(false,0,-1) && !loyal.Resists(true,-2,1) &&
            default(HeirTemper).Resists(true,0,0) && !default(HeirTemper).Resists(false,0,0),
            "낙선 후 수장 성향과 중립 성향의 기존 승복 판단");
        var election=new MarchLedger(100,[],[a,b with { Demand=MarchDemand.Guard }]);
        posts[6]=ambitious.Seat;
        Check(Review(election).Blocs[1].Camp?.Support==2,"의리가 낮은 수장은 비슷한 공적에서 예정 후보보다 다른 자녀 선호");
        posts[6]=loyal.Seat;
        Check(Review(election).Blocs[1].Camp?.Support==3 && Review(start).Blocs[0].Camp is { Declared:true,Support:2 } &&
            Review(start.Pledge(4,0)).Blocs[0].Camp is { Declared:true,Support:0 },"예정 후보 지지와 주인공의 지지·중립 선언 유지");
        posts[6]=new(1,7);
        Check(election.ReviewSuccession(posts,4,(id,_)=>id is 2 or 3,(_,_)=>0,_=>3,
            id=>new Profile(0,(sbyte)(id==3 ? -40 : 40),0)).Blocs[1].Camp?.Support==2,
            "수장과 후보의 선악 성향에 따른 파벌 지지 변경");
        var court=Review(MarchLedger.Restore(start.Campaign(4,2,HeirAction.Court,80,1,0).Pack()));
        Check(court.Blocs[0].HeirBias(2)==2 && court.Blocs[1].Camp!.Support==2 &&
            court.HeirBids is [{ Won:true,Action:HeirAction.Court }],"후보 회유로 타 일파 지지 전환과 평정 가산");
        Check(start.Campaign(4,3,HeirAction.Court,80,1,0)==start &&
            start.Campaign(4,2,HeirAction.Discredit,80,1,0)==start &&
            start.Campaign(5,2,HeirAction.Court,80,1,0)==start,"미지지 후보 회유, 자기 후보 실각, 일반 장수 발의 차단");
        var failed=start.Campaign(4,3,HeirAction.Discredit,80,0,99);
        Check(failed.Relation(1,4,6) is { Trust:-1,Allied:false } && failed.Blocs[1].Camp!.Support==3 &&
            failed.Campaign(4,2,HeirAction.Court,80,1,0)==failed &&
            (failed with { Council=103 }).Campaign(4,2,HeirAction.Court,80,1,0).HeirBids!.Length==2,
            "실각 실패 시 연대 해소와 석 달간 재시도 차단");
        var fallen=Review(MarchLedger.Restore(start.Campaign(4,3,HeirAction.Discredit,80,0,0).Pack()));
        Check(fallen.Blocs.All(x=>x.Camp!.Candidates[0] is { Id:3,Expected:true,Disgraced:true } && x.Camp.Support!=3) &&
            fallen.Pledge(4,3)==fallen && fallen.Blocs[0].HeirBias(3)==-2,
            "실각한 후보의 원작 자동 선출 순위 유지와 지지 차단");
        var expired=Review(fallen with { Council=106 });
        Check(expired.Pledge(4,3).Blocs[0].Camp!.Support==3 && Review(court with { Council=106 }).Blocs[0].HeirBias(2)==1,
            "여섯 달 뒤 실각과 회유 종료");
        posts.Remove(1);
        posts[3]=new(1,1);
        MarchLedger Change(MarchLedger book,SuccessionCause cause)=>Review((book with { Council=103 })
            .ObserveSuccession(103,[new(1,3,0,1,cause)]));
        var pending=MarchLedger.Restore(Change(start,SuccessionCause.Automatic).Pack());
        Check(pending.Blocs[0].LastChange?.Stand==SuccessionStand.Pending &&
            Change(fallen,SuccessionCause.Automatic).Blocs[0].LastChange?.Stand==SuccessionStand.Pending &&
            Change(start,SuccessionCause.Abdication).Blocs[0].LastChange?.Stand==SuccessionStand.None,
            "실각 후보 즉위와 지지파 대립 시 분쟁 발생, 양위 제외");
        var accepted=pending.SettleClaim(4,SuccessionStand.Accepted,posts);
        Check(accepted.Blocs[0].Satisfaction==0 && accepted.Relation(1,4,6).Trust==2 &&
            accepted.SettleClaim(4,SuccessionStand.Defiant,posts)==accepted,"승복 시 계승 불만 해소와 중복 정산 방지");
        var defiant=MarchLedger.Restore(pending.SettleClaim(4,SuccessionStand.Defiant,posts).Pack());
        Check(defiant.Blocs[0].Satisfaction==-2 && defiant.Relation(1,4,6) is { Trust:-1,Allied:false } &&
            defiant.LordChanges!.Any(c=>c.Stand==SuccessionStand.Defiant) && defiant.PlanUprising(4,10,posts)!=null &&
            Review(defiant with { Council=109 }).Blocs[0].Satisfaction==0,"불복 시 연대 해소와 거병 조건 연결 및 만료");
    }

    static void CheckLordSuccession()
    {
        Dictionary<ushort,CouncilSeat> posts = new()
        {
            [1]=new(1,1),[2]=new(1,7),[3]=new(1,7),[4]=new(1,7),
            [5]=new(1,7),[6]=new(1,7),[7]=new(1,7),[8]=new(2,2),[9]=new(1,2)
        };
        MarchBloc first = new(1,MarchDemand.Advance,5,4,[4,5]);
        MarchBloc second = new(1,MarchDemand.BackProposer,3,6,[6,7]);
        var start=new MarchLedger(2401,[],[first,second]);
        MarchLedger Review(MarchLedger book) => book.ReviewSuccession(posts,4,
            (id,lord)=>lord==1 && id is 2 or 3, (a,b)=>b==3 ? 2 : 0);
        var opened=Review(start);
        var camp=opened.Blocs[0].Camp!;
        Check(camp.Candidates.Length==4 && camp.Candidates.Take(2).All(c=>c.Child) &&
            camp.Candidates.All(c=>c.Id is not (1 or 8)),"후계 경쟁 자녀 우선과 군주·외부인 제외");
        Check(camp.Support==0 && opened.Blocs[1].Camp!.Support==3,"주인공 선택 대기와 다른 파벌의 자동 지지");
        int queries=0;
        MarchLedger WithExpected(ushort candidate) => start.ReviewSuccession(posts,4,
            (id,lord)=>id is 2 or 3, (a,b)=>0, lord=>{ ++queries; return candidate; });
        var preferred=WithExpected(7);
        Check(queries==1 && preferred.Blocs.All(b=>b.Camp!.Candidates.Length==4 &&
            b.Camp.Candidates[0] is { Id:7, Expected:true } && b.Camp.Candidates[1].Child),
            "세력당 한 번 조회하고 하위권 자동 선출자를 첫 후보로 유지");
        Check(WithExpected(2).Blocs[0].Camp!.Candidates.Count(c=>c.Id==2)==1 &&
            new ushort[]{0,1,8,1001}.All(id=>WithExpected(id).Blocs[0].Camp!.Candidates.All(c=>!c.Expected)),
            "후계자 중복과 공석·현 군주·외부인 제외");
        Check(MarchLedger.Restore(preferred.Pledge(4,7).Pack()).Blocs[0].Camp is
            { Support:7, Candidates:[{Expected:true,Id:7}, ..] },"자동 선출 예정자와 수장 지지 저장");
        Check(opened.Pledge(5,2)==opened && opened.Pledge(4,8)==opened && opened.Pledge(4,1)==opened,
            "수장 외 선언과 부적격 후보 차단");
        var declared=Review(MarchLedger.Restore(opened.Pledge(4,2).Pack()));
        Check(declared.Blocs[0].HeirBias(2)==1 && declared.Blocs[0].HeirBias(3)==-1 &&
            declared.Blocs[0].HeirBias(8)==0 && Review(declared.Pledge(4,0)).Blocs[0].HeirBias(2)==0,
            "저장 후 지지 유지와 경쟁자 견제·중립 선언");
        var ballot=CommandReview.Vote(CouncilKind.Conscription,5,default,false,default,MarchDemand.None,
            0,false,false,false,heirBias:declared.Blocs[0].HeirBias(2));
        Check(ballot is { Side:1, First:MarchReason.HeirSupport },"후계 지지 사유로 유보에서 찬성 전환");
        posts.Remove(1);
        Check(Review(declared).LordChanges!.Length==0,"군주 공석은 교체 미확정");
        posts[2]=new(1,1);
        MarchLedger Change(SuccessionCause cause,ushort story=0) =>
            Review((declared with { Council=2404 }).ObserveSuccession(2404,[new(1,2,story,1,cause)]));
        var result=Change(SuccessionCause.Automatic);
        Check(result.LordChanges!.Length==2 && result.Blocs[0].Satisfaction==1 &&
            result.Blocs[1].Satisfaction==-1,"실제 군주 교체 시 직전 지지에 따라 정산");
        var restored=Review(MarchLedger.Restore(result.Pack()));
        Check(restored.LordChanges!.Length==2 && restored.Blocs[0].LastChange!.Support==2 &&
            restored.Blocs[0].Camp!.Lord==2,"승계 이력 저장 복원과 재정산 방지");
        Check(Review(restored with { Council=2410 }).Blocs.All(b=>b.Satisfaction==0),
            "계승 여섯 달 뒤 보정 종료");
        var yielded=Change(SuccessionCause.Abdication);
        Check(yielded.Blocs[0].Satisfaction==1 && yielded.Blocs[1].Satisfaction==0 &&
            yielded.Blocs[0].LastChange!.Reason=="양위","양위는 낙선 불만 없음");
        var storyBook=MarchLedger.Restore(Change(SuccessionCause.Chronicle,624).Pack());
        Check(storyBook.Blocs.All(b=>b.Satisfaction==0 && b.LastChange is
            { Cause:SuccessionCause.Chronicle,Story:624 }),"연의전 교체는 중복 불이익 없이 사건 저장");
        var split=result.ObserveSuccession(2404,[new(2,3,0,1,SuccessionCause.Split),
            new(2,3,0,1,SuccessionCause.Split)]);
        Check(split.LordChanges!.Length==3 && split.Blocs[0].Camp!.Lord==2 &&
            split.Blocs[0].LastChange!.Cause==SuccessionCause.Automatic &&
            split.Blocs[0].Satisfaction==1,"후계 분열은 군주 교체 없이 한 번만 기록");
        Check(Review(declared with { Council=2404 }).Blocs.All(b=>b.LastChange is
            { Cause:SuccessionCause.Unknown,Effect:0 }),"관측하지 못한 교체는 추정 페널티 없음");
        Check(ReferenceEquals(result,result.ObserveSuccession(2404,[new(1,2,0,1,SuccessionCause.Automatic),
            new(2,3,0,2,SuccessionCause.Abdication)])),"이전 교체 중복과 타 세력 양위 무시");
        posts[2]=new(1,7);
        posts[1]=new(1,1);
        posts.Remove(2);
        Check(Review(declared).Blocs[0].Camp is { Support:0,Declared:false },
            "후계 후보가 세력을 떠나면 수장 재선택 대기");
    }
    static void CheckFactionGoals()
    {
        const int start = 2401;
        var goal = FactionGoal.Start(start,0);
        var bloc = new MarchBloc(1,MarchDemand.Advance,5,1,[1,2],Goal:goal);
        MarchIssue Order(int month,bool? result) => new(start+month,start+month,1,5,6,3,0,0,[],Proceeded:result);
        MarchIssue[] orders = [Order(0,true),Order(1,true),Order(3,true),Order(6,false)];
        var quarter = goal.Close(bloc,orders,start+3);
        Check(goal.Progress(bloc,orders)==("봄 우세","관철 (0/2)","무산 0회") &&
            quarter.Progress(bloc,orders)==("여름 우세","관철 (1/2)","무산 0회"),
            "현재 계절의 우세는 마감 후에만 관철 횟수에 반영");
        var autumn = FactionGoal.Start(start+6,0);
        Check(autumn.Progress(bloc,[]).Season=="가을 미정" &&
            autumn.Close(bloc,[],start+9).Progress(bloc,[]).Season=="겨울 미정" &&
            autumn.Close(bloc,[],start+12).Progress(bloc,[]).Season=="봄 미정",
            "목표 시작 계절과 해가 바뀐 뒤의 진행 순서 구분");
        Check(quarter is { Wins:1, Elapsed:1, First:2 } && quarter.Close(bloc,orders,start+3)==quarter,
            "장기 목표 같은 분기 반복 명령·재진입 중복 방지");
        Check(goal.Balance(bloc,[Order(0,true),Order(1,false)],goal.Quarter)==0 &&
            goal.Balance(bloc,[Order(0,null),Order(0,true) with { Kind=CouncilKind.Technology },
                Order(1,true) with { Origin=4 },Order(1,true) with { Force=2 }],goal.Quarter)==0,
            "상반된 결정 상쇄, 보류·기술·다른 도시·타 세력 제외");
        var completed = quarter.Close(bloc,orders,start+12);
        Check(completed is { Adjustment:1, Elapsed:0, Wins:0, First:4 } &&
            completed.Close(bloc,orders,start+24).Previous==GoalResult.Inconclusive,
            "두 분기 관철 후 달성, 다음 기간 안건 부족 시 보정 소멸");
        Check(goal.Close(bloc with { Demand=MarchDemand.Guard },orders,start+12).Adjustment==-1 &&
            goal.Close(bloc, [Order(0,false)],start+12).Adjustment==0,
            "수비파 두 분기 무산과 한 분기만 평가한 경우 구분");
        var personal=bloc with { Demand=MarchDemand.OpposeProposer, Focus=3 };
        var motion=Order(3,false) with { Kind=CouncilKind.Discussion,
            Motion=new(9,MarchDemand.BackProposer,3,[1],JointAction.Oppose) };
        Check(goal.Close(personal,[Order(0,false) with {Kind=CouncilKind.Discord},motion],start+12).Adjustment==1 &&
            goal.Close(personal with {Demand=MarchDemand.BackProposer},[Order(0,false),motion],start+12).Adjustment==-1,
            "인물 지지·견제와 공동 건의 방향 구분");
        var seats=new Dictionary<ushort,CouncilSeat>{{1,new(1,7)},{2,new(1,7)}};
        var book=new MarchLedger(start,orders,[bloc]);
        var fresh=MarchLedger.Restore((book with {Blocs=[bloc with {Goal=null}]}).Pack());
        Check(fresh.Blocs[0].Goal?.First==orders.Length,"구판 저장에 과거 장기 실적 소급 금지");
        var measured=MarchLedger.Restore(book.Reorganize(start+12,seats).Pack()).Measure(seats);
        Check(measured.Blocs[0].Goal==completed && measured.Blocs[0].Satisfaction==2 &&
            measured.Measure(seats).Blocs[0].Satisfaction==2,"장기 목표 보정 저장 복원 및 중복 방지");
        Check(FactionPolicy.Notified(measured,new(start+12,1,2)).Blocs[0].Satisfaction==1,
            "원작 인사 불만과 목표 달성 동시 반영");
        var roster=new Dictionary<ushort,byte?>{{1,5},{2,5},{3,5}};
        ChartGroup ViewGoal(ushort hero) => FactionChart.Build(measured,1,hero,false,null,roster,
            id=>id.ToString(),_=>"성도")[0];
        Check(ViewGoal(1).GoalResultText.Contains("+1") && ViewGoal(2).GoalResultText=="직전 달성" &&
            ViewGoal(3).GoalProgress is null,"수장·구성원·외부인 장기 목표 공개 범위");
    }
    static void CheckJointCouncil()
    {
        MarchBloc a = new(2, MarchDemand.Advance, 37, 10, [10, 11], Weight: 2, Total: 10);
        MarchBloc ally = a with { Leader = 12, Members = [12, 13] };
        MarchBloc rival = a with { Demand = MarchDemand.Guard, Leader = 14, Members = [14, 15], Weight = 4 };
        MarchBloc personal = a with { Demand = MarchDemand.BackProposer, Leader = 16, Members = [16, 17] };
        var book = new MarchLedger(2533, [], [a, ally, rival, personal]);
        HashSet<ushort> here = [10, 11, 12, 14, 16, 37, 40];
        var meeting = JointCouncil.Select(book, 2, 37, 40, here)!;
        var envoyBoard = new CouncilAdvisors(a,[0,0,0,11],[0,0,0,80]);
        Profile? Quiet(ushort id) => id switch
        {
            11 or 19 or 40 => new Profile(10,0,10),
            18 or 20 => new Profile(8,0,8),
            _ => null
        };
        var quiet=JointCouncil.Select(book,2,37,40,[..here,18,19,20],Quiet,18)!
            .Negotiate([envoyBoard],here,40,18);
        Check(quiet.AllyEnvoy==0 && quiet.Mediator==19 && !quiet.Abstaining.ContainsKey(40),
            "은둔 교섭자 불참, 무소속 은둔 중재 우선, 주인공 제외");
        var mediated=quiet.Decide(2533,37,40,7,JointAction.Observe,MarchDebate.None);
        Check(mediated.Proceeded==null && mediated.Votes.Any(v=>v.Officer==19 && v.First==MarchReason.Mediation) &&
            MarchLedger.Restore((book with { Issues=[mediated] }).Pack()).Issues[0].Votes.Last().Side==0,
            "접전 방관 시 중재와 중립 기록 복원");
        Check((quiet with { Mediator=0 }).Decide(2533,37,40,7,JointAction.Observe,MarchDebate.None).Proceeded==false &&
            quiet.Decide(2533,37,40,1,JointAction.Adopt,MarchDebate.None).Proceeded==true,
            "은둔 구성원의 지지 제외와 주인공 결정 보존");
        Check(JointCouncil.Select(book,2,37,40,[..here,18,20],Quiet,18)!.Mediator==20 &&
            JointCouncil.Select(book,2,37,40,here,_=>new Profile(10,0,10))==null,
            "안전 중재와 은둔 수장 불참");
        var negotiated = meeting.Negotiate([envoyBoard],here,40,18);
        var resolution = negotiated.Decide(2533,37,40,7,JointAction.Observe,MarchDebate.None);
        Check(resolution.Proceeded==true && resolution.Votes.Count(v=>v.First==MarchReason.Alliance)==1,
            "교섭 담당이 연대를 주선해 동률 해소");
        Check(MarchLedger.Restore((book with { Issues=[resolution] }).Pack()).Issues[0].Votes
            .Any(v=>v.Officer==11 && v.First==MarchReason.Alliance),"저장 후 교섭 담당의 발언 복원");
        Check(meeting.Negotiate([envoyBoard with { Skills=[0,0,0,79] }],here,40,18).AllyEnvoy==0 &&
            (meeting with { Allies=[a] }).Negotiate([envoyBoard],here,40,18).AllyEnvoy==0,
            "교섭 능력 미달과 단독 파벌은 연대 가점 없음");
        Check(negotiated.Decide(2533,37,40,1,JointAction.Reject,MarchDebate.None).Proceeded==false &&
            negotiated.Decide(2533,37,40,1,JointAction.Debate,MarchDebate.Lost).Proceeded==false,
            "교섭으로 군주의 거절이나 설전 패배를 뒤집지 않음");
        Check(meeting.Negotiate([envoyBoard],here,11,18).AllyEnvoy==0 &&
            meeting.Negotiate([envoyBoard],here,40,11).AllyEnvoy==0 &&
            meeting.Negotiate([envoyBoard],[],40,18).AllyEnvoy==0,"주인공·태수·부재자 자동 교섭 제외");
        Check(meeting.Allies.SequenceEqual([a, ally]) && meeting.Rivals.SequenceEqual([rival]),
            "같은 도시 연대와 대립, 같은 번호의 장수 지지 분리");
        Check(JointCouncil.Select(book, 3, 37, 40, here) == null &&
            JointCouncil.Select(book, 2, 37, 40, [11, 13, 40]) == null, "다른 세력과 수장 부재 제외");
        Check(meeting.Options(40, 40, 3).Contains(JointAction.Debate) &&
            meeting.Options(40, 18, 1).Contains(JointAction.Adopt) &&
            meeting.Options(40, 18, 5).Contains(JointAction.Mediate) &&
            meeting.Options(40, 18, 7).SequenceEqual([JointAction.Support, JointAction.Oppose, JointAction.Observe]),
            "결정권자·군사·일반 장수 선택지");
        var guard = JointCouncil.Select(book, 2, 37, 14, here)!;
        Check(guard.Lead == rival && guard.Options(14, 40, 7).SequenceEqual([JointAction.Present, JointAction.Hold]),
            "수장 직접 건의 권한");
        MarchIssue Decide(JointAction action, MarchDebate debate = MarchDebate.None) =>
            meeting.Decide(2533, 37, 40, 3, action, debate);
        var won = Decide(JointAction.Debate, MarchDebate.Won);
        Check(won.Proceeded == true && Decide(JointAction.Debate, MarchDebate.Lost).Proceeded == false &&
            Decide(JointAction.Debate, MarchDebate.Draw).Proceeded == null &&
            Decide(JointAction.Debate, MarchDebate.Unavailable).Proceeded == null, "설전 승패와 무승부·불가 보류");
        Check(won.Votes.Length == 4 && !won.Votes.Any(v => v.Officer == 11) &&
            Decide(JointAction.Observe).Votes.Length == 3, "발언하지 않은 구성원 및 방관자 제외");
        Check(Decide(JointAction.Hold).Proceeded == null && Decide(JointAction.Mediate).Proceeded == null &&
            Decide(JointAction.Support).Proceeded == true && Decide(JointAction.Oppose).Proceeded == false,
            "영향력 동률에서 지지·반대 및 중재");
        var seats = book.Blocs.SelectMany(b => b.Members).ToDictionary(id => id, id => new CouncilSeat(2, 7));
        var updated = book.Add(won).Measure(seats);
        Check(updated.Blocs.Select(b => b.Satisfaction).SequenceEqual([1, 1, -1, 0]), "연대 양측 만족도와 불참 파벌 분리");
        var defense = guard.Decide(2533, 37, 14, 3, JointAction.Adopt, MarchDebate.None);
        Check(defense.Proceeded == false && defense.Motion!.Accepted(defense.Proceeded) == true &&
            book.Add(defense).Measure(seats).Blocs[2].Satisfaction == 1, "수비 채택 방향");
        var restored = MarchLedger.Restore(updated.Pack());
        Check(restored.Issues.Single().Motion!.Leaders.SequenceEqual((ushort[])[10, 12, 14]) &&
            restored.Add(won) == restored && CouncilStory.AlreadyDiscussed(restored) &&
            CommandReview.RestingMask(restored, 2533, 40) == 0 &&
            CommandReview.RestingMask(restored, 2534, 40) == null, "공동 건의 저장과 같은 평정 중복 간언 방지");
        var following = JointCouncil.Select(restored with { Council = 2536 }, 2, 37, 40, here)!;
        Check(following.Lead.Leader == personal.Leader && following.Lead.Demand == personal.Demand &&
            following.Lead.Focus == personal.Focus, "다음 평정의 다른 요구 우선");
    }
    static void CheckDreamAmbition()
    {
        CouncilSeat high=new(1,3){Temperament=0x1f8},low=new(1,3){Temperament=0x108};
        CouncilSeat typical=new(1,3){Temperament=0x188};
        MarchBloc party=new(1,MarchDemand.Advance,1,1,[1,2,3,4,5]);
        MarchBloc Govern(byte dream,CouncilSeat chief,bool allied=false)=>
            party.Govern(100,new(dream,0,dream),(_,_)=>90,_=>true,allied,true,chief);
        Direction[] policy=[Direction.Advance,Direction.Develop,Direction.Develop,Direction.Advance,
            Direction.Advance,Direction.Advance,Direction.Guard,Direction.Guard,Direction.Guard,Direction.Recruit,Direction.Develop];
        for (byte dream=0;dream<policy.Length;dream++)
        {
            var middle=typical.Pursuit(dream);
            Check(Govern(dream,high).Board?.Policy==policy[dream] && middle.Policy(false,false)==null &&
                middle.Power==0 && middle.Career==0 && middle.Revolt==0 &&
                Enum.GetValues<CouncilKind>().All(k=>middle.Aim(k,true)==0),$"꿈 {dream}의 높은 야망과 보통 야망 구분");
        }
        Check(Govern(3,low).Board?.Policy==Direction.Develop && Govern(4,low).Board?.Policy==Direction.Develop &&
            Govern(4,typical).Board?.Policy==Direction.Advance,"패권과 정복의 야망이 낮으면 내실부터 다짐");
        Check(Govern(2,high).Working(Duty.Recommend) && Govern(5,high).Working(Duty.Recommend) &&
            Govern(9,high,true).Working(Duty.Coalition) && !Govern(10,high).Working(Duty.Disrupt),
            "재간·출세는 인재 추천, 의협은 연대, 은둔은 공작 회피");
        Check((party with { Satisfaction=-2 }).Govern(100,new(4,0,4),(_,_)=>90,_=>true,false,false,high).Board?.Policy==Direction.Guard,
            "정복 야망보다 극심한 내부 불만 우선");
        MarchVote Order(byte dream,CouncilKind kind)=>CommandReview.Vote(kind,2,new(dream,0,dream),false,default,
            MarchDemand.None,0,false,false,false,seat:high);
        Check(Order(1,CouncilKind.Sabotage) is { Side:-1,First:MarchReason.DreamAim } &&
            Order(9,CouncilKind.Collusion).Side==-1 && Order(4,CouncilKind.Sabotage).Side==1,
            "같은 높은 야망에서 대의·의협과 정복의 공작 판단 차이");
        Check(Order(2,CouncilKind.Technology).Side==1 && Order(8,CouncilKind.Technology).Side==1 &&
            Order(10,CouncilKind.Conscription).Side==-1,"재간과 안전은 기술 개발 지지, 은둔은 징병 반대");
        Check(MarchLedger.Judge(2,new(6,0,6),3,false,150,100,30,false,default,0,false,seat:high)
            is { Side:-1,First:MarchReason.DreamAim },"할거는 출진보다 자기 기반을 지킴");
        Check(!high.PursuesPower(100,2,0) && high.PursuesPower(100,2,3) &&
            high.Pursuit(6).Revolt>high.Pursuit(3).Revolt,"왕좌의 군주 보좌와 패권의 압박 및 할거의 독립 선호");
        Check(high.Grievance(5)==2 && high.Grievance(2)==1 && high.Grievance(10)==0,
            "높은 야망에서 출세·재간·은둔의 승진 누락 불만 구분");
        HeirTemper throne=new(high,new Profile(0,0,0)),dominance=new(high,new Profile(3,0,3));
        Check(throne.Endorsement(default,false,true,false)>dominance.Endorsement(default,false,true,false) &&
            throne.Risk<dominance.Risk,"왕좌는 예정 후계자를 우선하고 패권은 주도권을 추구");
        var seats=Enumerable.Range(1,5).ToDictionary(n=>(ushort)n,_=>high);
        seats[9]=new(1,1);
        MarchLedger conflict=new(100,[],[party with { Satisfaction=-2 }]);
        Check(conflict.PlanUprising(1,11,seats,profile:_=>new Profile(6,0,6))?.Support==4 &&
            conflict.PlanUprising(1,11,seats,profile:_=>new Profile(0,0,0))==null,
            "주인공의 거병에 할거와 왕좌 장수의 동조 차이");
        Check(conflict.FindRebellion(9,seats,id=>(byte)(id==9 ? 10 : 11),(_,_)=>0,_=>new Profile(6,0,6))!=null &&
            conflict.FindRebellion(9,seats,id=>(byte)(id==9 ? 10 : 11),(_,_)=>0,_=>new Profile(0,0,0))==null,
            "자율 거병에서도 수장과 동료의 꿈을 함께 반영");
    }

    static void CheckFactionPolicy()
    {
        CouncilSeat boldSeat=new(2,7){Temperament=0x1f0}, steadySeat=new(2,7){Temperament=0x10f};
        CouncilSeat dutifulSeat=new(2,7){Temperament=0x18f}, balancedSeat=new(2,7){Temperament=0x1ff};
        MarchVote MarchOpinion(CouncilSeat seat,int home=150)=>MarchLedger.Judge(11,default,3,false,home,100,30,
            false,default,0,false,seat:seat);
        Check(MarchOpinion(boldSeat) is { Side:1,First:MarchReason.Expediency } &&
            MarchOpinion(steadySeat) is { Side:-1,First:MarchReason.DutyBound } &&
            MarchOpinion(balancedSeat).Side==0,"출진의 야망과 수비 책임 상쇄");
        Check(MarchOpinion(boldSeat,80) is { Side:-1,First:MarchReason.Exposed } &&
            MarchOpinion(steadySeat,200).Side==1,"성향보다 뚜렷한 병력 차이를 우선");
        MarchVote CommandOpinion(CouncilKind kind,CouncilSeat seat,bool unrest=false,int order=0)=>
            CommandReview.Vote(kind,11,default,false,default,MarchDemand.None,0,false,unrest,false,order:order,seat:seat);
        Check(CommandOpinion(CouncilKind.Technology,steadySeat) is { Side:1,First:MarchReason.Consolidation } &&
            CommandOpinion(CouncilKind.Technology,boldSeat).Side==-1,"내실을 중시하는 장수의 기술 개발 지지");
        foreach (var kind in new[]{CouncilKind.Discord,CouncilKind.Collusion,CouncilKind.Sabotage,CouncilKind.Agitation})
            Check(CommandOpinion(kind,dutifulSeat) is { Side:-1,First:MarchReason.DutyBound } &&
                CommandOpinion(kind,boldSeat).Side==1 && CommandOpinion(kind,balancedSeat).Side==0,
                $"{kind} 안건의 신의와 실리 판단");
        foreach (var kind in new[]{CouncilKind.Conscription,CouncilKind.Technique,CouncilKind.Ambush,CouncilKind.Scheme})
            Check(CommandOpinion(kind,boldSeat).Side==1 && CommandOpinion(kind,steadySeat).Side==-1 &&
                CommandOpinion(kind,default).Side==0,$"{kind} 안건의 진출 성향과 중립 유지");
        Check(CommandOpinion(CouncilKind.Conscription,boldSeat,true) is { Side:-1,First:MarchReason.Unrest } &&
            CommandOpinion(CouncilKind.Discord,dutifulSeat,order:1).Side==0 &&
            CommandOpinion(CouncilKind.Discord,dutifulSeat,order:2).First==MarchReason.Directive,
            "민심 불안과 지지 약속을 각각 한 번만 반영");
        Check(boldSeat.RefusalChance(0)==0 && boldSeat.RefusalChance(25)==35 && steadySeat.RefusalChance(25)==15 &&
            steadySeat.RefusalChance(10)==0 && boldSeat.RefusalChance(50)==50,"기존 협력 거부 사유와 상하한 유지");
        Check(Enumerable.Range(-3, 7).Select(FactionPolicy.Bias).SequenceEqual([-3, -2, -1, 0, 0, 1, 2]),
            "파벌 만족도별 정책 보정");
        Check(Enumerable.Range(-3, 7).Select(FactionPolicy.Refusal).SequenceEqual([50, 25, 10, 0, 0, 0, 0]),
            "협력 사양률은 원작 성공에만 적용");
        MarchVote Vote(int mood) => CommandReview.Vote(CouncilKind.Technology, 11, new(0, 0, 0),
            false, default, MarchDemand.None, 0, false, false, false, mood);
        Check(Vote(-2) is { Side: -1, First: MarchReason.Discontent } && Vote(0).Side == 0 &&
            Vote(3) is { Side: 1, First: MarchReason.Confidence }, "군사 명령의 만족도별 입장과 사유");
        Check(MarchLedger.Judge(11, new(0, 0, 0), 3, false, 150, 100, 30, false, default, 0, false,
            satisfaction: -3).First == MarchReason.Discontent, "출진 안건 파벌 불만");
        var posts = new Dictionary<ushort, CouncilSeat>
        {
            [10] = new(2, 7, 5, Merit: 400), [11] = new(2, 7, 5, Merit: 1200),
            [12] = new(2, 7, 5, Merit: 800), [13] = new(3, 7, 5, Merit: 150)
        };
        var vote = new MarchVote(10, 1, MarchDemand.Advance, MarchReason.Proposal);
        var issue = new MarchIssue(2533, 2533, 2, 37, 38, 10, 0, 0, [vote], Proceeded: false);
        var book = new MarchLedger(2533, [issue], [new(2, MarchDemand.Advance, 37, 10, [10, 11])]);
        Check(FactionScreen.OrderCell("설명",true,true)=="○\t설명" &&
            FactionScreen.OrderCell("설명",false,true)=="\t설명" &&
            FactionScreen.OrderCell("설명",true,false).StartsWith("\t수행 불가"),"시행 중 열과 수행 불가 구분");
        var baseline = FactionPolicy.ComparePosts(book, posts);
        Check(FactionPolicy.Notified(baseline,new(2536,2,11),boldSeat).Blocs[0].Personnel?.Adjustment==-2 &&
            FactionPolicy.Notified(baseline,new(2536,2,11),steadySeat).Blocs[0].Personnel?.Adjustment==0,
            "원작의 인사 불만 통지에 당사자 성향 반영");
        Check(baseline.Blocs[0].Personnel == null && baseline.Posts!.Count == 3, "첫 평정 인사 비교 기준과 세력 분리");
        posts[12] = posts[12] with { Grade = 4 };
        var skipped=new Dictionary<ushort,CouncilSeat>(posts){[11]=posts[11] with { Temperament=boldSeat.Temperament }};
        var overlooked=FactionPolicy.ComparePosts(baseline with { Council=2536 },skipped);
        Check(MarchLedger.Restore(overlooked.Pack()).Blocs[0].Personnel is { Candidate:11,Adjustment:-2 },
            "승진 누락 당사자의 성향별 인사 불만 저장 복원");
        var actual = FactionPolicy.Notified(baseline, new(2536, 2, 10));
        Check(actual.Blocs[0] is { Satisfaction: -2, Personnel: { Native: true, Candidate: 10, Promoted: 0 } },
            "원작이 지목한 장수를 공적 비교보다 우선");
        var multiple = FactionPolicy.Notified(actual, new(2536, 2, 11));
        Check(multiple.OfficeNotices!.Length == 2 && multiple.Blocs[0].Satisfaction == -2,
            "같은 파벌 다수 불만은 한 번만 감점");
        var afterNotice = FactionPolicy.ComparePosts(MarchLedger.Restore(multiple.Pack()) with { Council = 2536 }, posts);
        Check(afterNotice.Blocs[0].Personnel == actual.Blocs[0].Personnel &&
            FactionPolicy.Notified(afterNotice, new(2536, 2, 10)) == afterNotice,
            "평정 직전 저장 복원 후 원작 안내와 인사 추정 중복 방지");
        var outsider = FactionPolicy.Notified(baseline, new(2535, 2, 12));
        Check(FactionPolicy.ComparePosts(outsider with { Council = 2536 }, posts).Blocs[0].Personnel == null,
            "직전 달 원작 안내에 포함되지 않은 파벌은 제외");
        Check(FactionPolicy.ComparePosts(FactionPolicy.Notified(baseline, new(2536, 3, 12)) with { Council = 2536 },
            posts).Blocs[0].Personnel?.Candidate == 11, "다른 세력 안내와 분리");
        var next = FactionPolicy.ComparePosts(baseline with { Council = 2536 }, posts);
        var unhappy = next.Blocs[0];
        Check(unhappy is { Satisfaction: -2, Personnel: { Candidate: 11, Promoted: 12 } }, "같은 신분과 품계에서 공적 역전");
        Check(FactionPolicy.Protest(next, 2, 20, [10, 11]) == unhappy &&
            FactionPolicy.Protest(next, 2, 20, [10]) == null && FactionPolicy.Protest(next, 2, 10, [10, 11]) == null &&
            FactionPolicy.Protest(next with { Blocs = [unhappy with { Total = 100 }] }, 2, 20, [10, 11]) == null,
            "집단 항의 출석과 영향력 제한");
        var promised = MarchLedger.Restore(FactionPolicy.Answer(next, unhappy, 20, PetitionReply.Promise, posts).Pack());
        Check(CommandReview.RestingMask(promised, 2536, 20) == 0 && CommandReview.RestingMask(promised, 2539, 20) == null &&
            FactionPolicy.Protest(promised, 2, 20, [10, 11]) == null, "항의 뒤 간언 간격과 저장 복원");
        var broken = FactionPolicy.ComparePosts(promised with { Council = 2539 }, posts);
        Check(broken.Blocs[0] is { Satisfaction: -3, Personnel.Reply: PetitionReply.Broken } &&
            FactionPolicy.Protest(broken, 2, 20, [10, 11]) == null, "미이행 추가 반발과 동일 사안 재항의 금지");
        posts[11] = posts[11] with { Role = 3 };
        Check(FactionPolicy.ComparePosts(promised with { Council = 2539 }, posts).Blocs[0] is
            { Satisfaction: 0, Personnel.Reply: PetitionReply.Fulfilled }, "태수 임명 약속 이행");
        Check(FactionPolicy.ComparePosts(baseline with { Council = 2536 }, posts).Blocs[0].Personnel == null,
            "본인도 승진했다면 인사 불만 제외");
        Check(FactionPolicy.Advanced(new(2, 7, 5), new(2, 7, 5, 7)) &&
            !FactionPolicy.Advanced(new(2, 7, 5), new(3, 3, 3)), "관직 임명과 세력 이적 구분");
    }
    static void CheckCouncils(SoulSession session, GameWorld world, SoulBridge bridge, nint module)
    {
        CheckDreamAmbition();
        CheckFactionPolicy();
        CheckFactionGoals();
        CheckLordSuccession();
        CheckHeirRivalry();
        CheckFactionEpisodes();
        CheckFactionChronicle();
        CheckJointCouncil();
        CheckFactionPages();
        var commands = (delegate* unmanaged<uint, uint>)NativeLibrary.GetExport(module, "SoulCommandsV1");
        Check(bridge.PlotAdvice() == null && CommandReview.Lines((107, "반대"), null).Length == 1, "결정창 밖 참모 대사 없음");
        Check(CommandReview.Lines((107, "반대"), (440, "달리 할 일은 없습니까?")) is
            [(107, "반대"), (440, "달리 할 일은 없습니까?")], "실제 참모와 반대자 구분");
        Check(CommandReview.Lines((440, "반대"), (440, "첫줄\n둘째줄")) is
            [(440, "반대"), (440, "첫줄\n둘째줄")], "같은 화자의 별도 조언과 줄바꿈 유지");
        Check(CommandReview.Lines((440, "반대"), (440, "반대")).Length == 1, "완전히 같은 대사 중복 방지");
        Check(!CommandReview.CanForce(565, 952, 7) && CommandReview.CanForce(565, 565, 7) &&
            CommandReview.CanForce(565, 952, 1) && CommandReview.CanForce(565, 952, 3), "평정 명령 강행 권한");
        var reviews = MarchLedger.Empty with { Council = 2533 };
        uint bits = 0;
        for (var kind = CouncilKind.Conscription; kind <= CouncilKind.Scheme; ++kind)
        {
            var bit = CommandReview.Bit(kind);
            bits |= bit;
            bridge.SetCommands(bit);
            Check(commands(bit) == bit && bridge.TakeCommand() == bit && bridge.TakeCommand() == 0, "간언 한 번만 처리");
            bridge.SetCommands(bit << 16);
            Check(commands(bit) == bit << 16 && bridge.TakeCommand() == 0, "철회 명령 재논의 금지");
            var against = CommandReview.Vote(kind, 107, new(8, 60, 0), false, default,
                MarchDemand.Guard, 0, true, true, true);
            var support = CommandReview.Vote(kind, 323, new(3, 0, 0), true, default,
                MarchDemand.Advance, 0, false, false, false);
            Check(against.Side < 0 && support.Side > 0 && CommandReview.Advice(kind, against.First, SpeechLevel.Up)
                .Contains(CommandReview.Name(kind)), "명령별 찬반과 간언 대사");
            var agenda = new MarchIssue(2533, 2533, 2, 37, 0, 565, 0, 0,
                [new(565, 1, MarchDemand.Advance, MarchReason.Proposal), against, support], Speaker: 107, Kind: kind);
            Check(agenda.Reason(MarchReason.Proposal, 565) == $"{CommandReview.Name(kind)} 제안" &&
                agenda.Reason(MarchReason.Proposal, 107) == agenda.Reason(MarchReason.PolicySupport, 107) &&
                !agenda.Reason(MarchReason.PolicySupport, 107).Contains("출진") &&
                !agenda.Reason(against.First, 107).Contains("출진"), "기존 저장과 신규 명령의 제안자·찬성자 구분");
            var policy = CommandReview.Vote(kind, 107, new(3, 0, 0), false, default,
                MarchDemand.None, 0, false, false, kind == CouncilKind.Conscription);
            if (kind != CouncilKind.Technology)
                Check(policy.Side > 0 && policy.First == MarchReason.PolicySupport, "명령 자체에 대한 찬성");
            if (kind is CouncilKind.Sabotage or CouncilKind.Agitation)
                Check(!agenda.Reason(MarchReason.Humane, 107).Contains("병력"), "백성 피해와 출진 손실 구분");
            Check((agenda with { Kind = CouncilKind.March }).Reason(MarchReason.Proposal, 565) == "출진 제안",
                "출진 제안 문구 유지");
            var withdrawn = CommandReview.Decide(agenda, MarchDebate.Accepted, false);
            var quiet = CommandReview.Confirm(agenda, null);
            var silent = MarchLedger.Empty.Add(quiet).Add(quiet);
            Check(silent.Issues.Length == 1 && quiet is { Speaker: 0, Proceeded: true, Debate: MarchDebate.None } &&
                quiet.Votes.SequenceEqual(agenda.Votes) && CommandReview.RestingMask(silent, 2533, 565) == null,
                "간언 없이도 확정한 명령의 찬반을 한 번만 저장하고 간언 기회 유지");
            Check(!CommandReview.CanSpeak([], 5, false) && !CommandReview.CanSpeak([against], 5, false) &&
                CommandReview.CanSpeak([against], 4, false) && !CommandReview.CanSpeak([against], 4, true),
                "전원 찬성·소수 반대·간언 휴식은 대화만 생략");
            var approved = CommandReview.Decide(agenda, MarchDebate.Won, false);
            Check(CommandReview.Confirm(agenda, approved) == approved &&
                CommandReview.Confirm(agenda, approved with { Council = 2530 }) == quiet,
                "승인한 명령만 실제 확정 때 설전 결과와 결합");
            Check(withdrawn.Proceeded == false && CommandReview.Decide(agenda, MarchDebate.Won, false).Proceeded == true &&
                CommandReview.Decide(agenda, MarchDebate.Lost, false).Proceeded == false &&
                CommandReview.Decide(agenda, MarchDebate.Draw, false).Proceeded == false &&
                CommandReview.Decide(agenda, MarchDebate.None, true) is { Proceeded: true, Penalty: 1 },
                "간언 수용과 설전 승패 및 강행");
            reviews = reviews.Add(withdrawn).Add(withdrawn);
        }
        bridge.SetCommands(0);
        var joined = MarchLedger.Empty;
        foreach (int stamp in new[] { 2533, 2536, 2539 })
        {
            var ballot = new MarchIssue(stamp, stamp, 2, 37, 0, 565, 0, 0,
                [new(565, 1, MarchDemand.Advance, MarchReason.Proposal),
                 new(107, 1, MarchDemand.Advance, MarchReason.Trust),
                 new(323, stamp == 2533 ? -1 : 1, MarchDemand.Guard, MarchReason.Stability)],
                Kind: stamp == 2533 ? CouncilKind.Technology : CouncilKind.Sabotage);
            joined = joined.Add(CommandReview.Confirm(ballot, null));
        }
        var restoredQuiet = MarchLedger.Restore(joined.Pack());
        Check(restoredQuiet.Blocs.Length == 1 && restoredQuiet.Blocs[0].Members.Length == 2 &&
            restoredQuiet.Issues.All(i => i.Speaker == 0), "간언 없는 기술·파괴 공동 입장으로 결성 및 복원");
        var locked = restoredQuiet.Add(reviews.Issues[0] with { Date = 2539, Council = 2539 });
        Check(CommandReview.RestingMask(locked, 2539, 565) == 1u << 16, "조용한 안건과 철회 잠금 공존");
        reviews = MarchLedger.Restore(reviews.Pack());
        Check(CommandReview.RestingMask(reviews, 2533, 565) == bits << 16 &&
            CommandReview.RestingMask(reviews, 2536, 565) == null &&
            CommandReview.RestingMask(reviews, 2533, 107) == null, "같은 평정의 철회만 복원하고 다음 평정과 다른 주인공은 분리");
        var firstAdvice = reviews.Issues[0];
        foreach (var result in new[] { MarchDebate.Won, MarchDebate.Lost, MarchDebate.Draw, MarchDebate.None })
        {
            var heard = CommandReview.Decide(firstAdvice, result, result == MarchDebate.None);
            Check(CommandReview.RestingMask(MarchLedger.Empty.Add(heard), 2533, 565) ==
                (heard.Proceeded == false ? 1u << 16 : 0u), "승패와 강행 모두 추가 간언 생략, 철회만 잠금");
        }
        Check(CommandReview.RestingMask(MarchLedger.Empty.Add(firstAdvice with { Debate = MarchDebate.Unavailable }),
            2533, 565) == null, "열리지 않은 설전은 간언 횟수에서 제외");
        Check(bits == 511 && reviews.Issues.Length == 9 && !CouncilStory.AlreadyDiscussed(reviews) &&
            reviews.WithdrawnDate == 0 && reviews.Blocs.Length == 0, "아홉 명령의 독립 저장과 출진·평정 사건 분리");
        Check(sizeof(CouncilRow) == 16 && bridge.PeekCouncil() == null, "평정 사건 자료 배치");
        var scripts = new HashSet<string>();
        for (byte story = 0; story < 8; story++)
        {
            for (uint part = 0; part < 6; part++)
                Check(scripts.Add(bridge.Line(story, part)), "설득 각본 여덟 편과 개별 대사");
        }
        var dispute = new CouncilRow(2533, 565, 107, 323, 2, 37, CouncilKind.Dispute, 1, 0);
        var petition = dispute with { Kind = CouncilKind.Petition, Second = 0 };
        foreach (byte option in new byte[]{0,1,2})
        {
            var conflict = CouncilStory.Issue(dispute with { Choice = option });
            var draft = CouncilStory.Issue(petition with { Choice = option });
            Check(conflict.Divided && conflict.Votes.FirstOrDefault(v => v.Officer == 565)?.Side ==
                (option == 2 ? (int?)null : option == 0 ? -1 : 1), "중재·진군 건의·방관 구분");
            Check(draft.Proposer == (option == 0 ? 565 : 107) && draft.Votes.Length == (option == 2 ? 1 : 2),
                "대신 제안·지지·관망 구분");
        }
        var firstVote = CouncilStory.Issue(dispute);
        var early = MarchLedger.Empty.Add(firstVote).Add(firstVote).Add(CouncilStory.Issue(petition));
        Check(early.Issues.Length == 2 && early.Blocs.Length == 0, "원작 사건 중복 제외 및 서로 다른 사건 유지");
        var moved = CouncilStory.Issue(dispute with { City = 29, Date = 2536, Story = 1 });
        Check(early.Add(moved with { Force = 3 }).Blocs.Length == 0, "세력이 다르면 누적 금지");
        var afterMove = MarchLedger.Restore(early.Pack()).Add(moved,
            () => new() { [565] = new(2, 7, 3), [107] = new(2, 7, 9) }, 565);
        Check(afterMove.Blocs.Single() is { Focus: 29, Offer.Hero: 565 }, "이동 후 세 번째 공동 입장과 주인공 추대");
        foreach (int percent in new[] { 5, 10, 15, 20, 25, 30 })
        {
            bridge.SetRate(percent);
            int opened = 0;
            for (uint draw = 0; draw < 100; draw++)
            {
                int stamp = 1000 + 3 * (int)draw;
                bool selected = bridge.Selected(stamp, draw);
                if (selected) opened++;
                Check(bridge.Selected(stamp, 99 - draw) == selected, "같은 평정 재추첨 금지");
            }
            Check(opened == percent, "평정 사건 확률 " + percent);
        }
        foreach (var kind in new[] { CouncilKind.Dispute, CouncilKind.Petition, CouncilKind.Discussion, CouncilKind.FollowUp })
        {
            var seen = MarchLedger.Restore((MarchLedger.Empty with { Council = firstVote.Date,
                Issues = [firstVote with { Kind = kind }] }).Pack());
            Check(CouncilStory.AlreadyDiscussed(seen) &&
                !CouncilStory.AlreadyDiscussed(seen with { Council = seen.Council + 3 }), "같은 평정 중복 제외 " + kind);
        }
        Check(sizeof(MarchFrame) == 14040 && sizeof(MarchMember) == 6 && sizeof(MarchBallot) == 8 &&
            Marshal.OffsetOf<MarchFrame>(nameof(MarchFrame.Members)).ToInt32() == 40, "출진 자료 배치");
        var neutral = new Profile(0, 0, 0);
        MarchVote Vote(byte dream, int home, int away, bool governor = false, Reaction memory = default) =>
            MarchLedger.Judge(2, neutral with { Dream = dream }, 3, governor, home, away, 30, false, memory, 0, false);
        Check(Vote(4, 1500, 1000).Side == 1 && Vote(8, 1500, 1000).Side == -1 &&
            Vote(0, 1500, 1000).Side == 0, "같은 안건에서 꿈에 따른 찬반과 유보");
        Check(Vote(4, 500, 1000, true).First == MarchReason.Governor, "태수의 수비 부담");
        Check(Vote(4, 1500, 1000, false, new(1, 2, Recollection.Betrayal, -8)).Side == -1 &&
            Vote(8, 1500, 1000, false, new(1, 2, Recollection.Rescue, 6)).Side == 1, "배신과 구조의 방향");
        MarchVote agree = new(1, 1, MarchDemand.Advance, MarchReason.Expansion);
        MarchVote oppose = new(4, -1, MarchDemand.Guard, MarchReason.Stability);
        MarchIssue Issue(int n, int council, params MarchVote[] votes) =>
            new(2300+n, council, 1, 2, 3, 1, 3000, 2000, votes);
        var two = agree with { Officer = 2 };
        var three = agree with { Officer = 3 };
        var first = Issue(1, 1, agree, two, oppose);
        var book = MarchLedger.Empty.Add(first);
        var historical = first with { Speaker = 4, Choice = MarchOverride.Insist, Debate = MarchDebate.Lost };
        Check(MarchLedger.Restore(MarchLedger.Empty.Add(historical).Pack()).Issues[0].Choice == MarchOverride.Insist,
            "이전 건의 고수 기록 복원");
        var forced = first with { Speaker = 4, Choice = MarchOverride.Force, Penalty = 3, Debate = MarchDebate.Lost };
        var opposition = MarchLedger.Restore(book.Add(forced).Pack());
        Check(opposition.Issues.Length == 1 && opposition.Issues[0].Speaker == 4 &&
            opposition.Issues[0].Debate == MarchDebate.Lost && opposition.Resistance(2304,1,1,4) == 3,
            "철회 후 재시도 강행 시 안건 한 건과 설전 결과 보존");
        Check(opposition.Resistance(2302,1,1,2) == 0 && opposition.Resistance(2302,1,3,4) == 0 &&
            opposition.Resistance(2302,2,1,4) == 0, "찬성 장수와 다른 제안자 및 세력은 불이익 제외");
        Check(opposition.Resistance(2305,1,1,4) == 2 && opposition.Resistance(2307,1,1,4) == 2 &&
            opposition.Resistance(2308,1,1,4) == 0, "강행 반감 완화 및 해소");
        Check(opposition.Add(forced with { Date = 2302 }).Resistance(2303,1,1,4) == 3,
            "연속 강행 반감 합산 금지");
        Check(MarchLedger.Judge(4, neutral, 3, false, 1500, 1000, 30, false, default, 0, false,
            resistance: 2).First == MarchReason.Overruled, "강행 기억이 실제 다음 찬반에 반영");
        Check(ReferenceEquals(book, book.Add(first with { Proposer = 2 })), "같은 달 같은 출발지와 목표 중복 방지");
        book = book.Add(Issue(2, 1, agree, two, oppose)).Add(Issue(3, 1, agree, two, oppose));
        Check(book.Blocs.Length == 0, "한 평정만으로 결성 금지");
        foreach (byte dream in new byte[]{7,8,10})
        {
            var cautiousBook=MarchLedger.Empty;
            int required=dream==8 ? 4 : dream==10 ? 6 : 3;
            for (int turn=1;turn<=required;turn++)
            {
                cautiousBook=cautiousBook.Add(Issue(turn,turn,agree,two,oppose),
                    profile:id=>id==2 ? new Profile(dream,0,dream) : null);
                Check(cautiousBook.Blocs.Length==(turn==required ? 1 : 0),"꿈별 자동 결성 기준");
            }
        }
        var merged = book.Add(Issue(4, 2, agree, two, three, oppose));
        Check(merged.Blocs.Single().Members.SequenceEqual(new ushort[] {1,2}) && merged.Blocs[0].Leader == 1,
            "두 평정과 세 안건, 공동 요구와 실제 이견, 대표 동률 처리");
        var restored = MarchLedger.Restore(merged.Pack());
        Check(restored.Issues[0].Votes[2] == oppose && restored.Blocs.Single().Members.Length == 2, "파벌과 근거 압축 복원");
        var unanimous = MarchLedger.Empty;
        var distinct = MarchLedger.Empty;
        for (int i = 1; i <= 3; i++)
        {
            unanimous = unanimous.Add(Issue(i, i, agree, two));
            distinct = distinct.Add(Issue(i, i, agree, two with { Demand = MarchDemand.BackProposer }, oppose));
            restored = restored.Add(Issue(i+4, i+2, two, three, oppose));
        }
        Check(unanimous.Blocs.Length == 0 && distinct.Blocs.Length == 0, "전원 찬성 또는 서로 다른 요구로 결성 금지");
        Check(restored.Blocs.Single().Members.SequenceEqual(new ushort[] {1,2}), "두 쌍을 연쇄 합병하지 않음");
        Dictionary<ushort, CouncilSeat> posts = new()
        {
            [1] = new(1, 7), [2] = new(1, 3), [3] = new(1, 7),
            [4] = new(1, 7), [5] = new(2, 3)
        };
        Check(sizeof(CouncilSeat) == 14 && bridge.ReadSeat(0) == null, "대표 후보 자료 배치와 빈 장수 제외");
        var sample = LeaderScore.Rate(new(2, 7, 3, 8, 209, 16856, 6070, 4960), 211, 2, 3);
        Check(sample.Years == 3 && sample.Service == 4.5m && sample.Activity == 20 &&
            sample.Grade == 70m / 9 && sample.Office == 20m / 6 && sample.Merit == 16856m / 6000 &&
            sample.Fame == 6.07m, "손상향의 삼품관·호위장군·사관 3년 차·공적·명성");
        Check(LeaderScore.Rate(new(1, 1, 20), 211, 0, 0) is { Grade: 0, Service: 0, Office: 0 },
            "군주 전용 계급값과 미지정 사관 연도 제외");
        Check(LeaderScore.Rate(new(1, 1, 1, 4, 180, 35000, 12000), 211, 3, 3).Total == 100,
            "선출 배점 상한");
        foreach (var candidate in new CouncilSeat[] { new(1, 3), new(1, 7, Grade: 3), new(1, 7, OfficeGrade: 8),
            new(1, 7, Year: 191), new(1, 7, Merit: 500), new(1, 7, Martial: 500), new(1, 7, Civil: 1000) })
        {
            var electorate = new Dictionary<ushort, CouncilSeat> { [1] = new(1, 7), [2] = candidate, [3] = new(1, 7) };
            var elected = book.Add(Issue(4, 2, agree, two, three, oppose), () => electorate);
            Check(elected.Blocs.Single().Leader == 2, "활동 동률 시 최초 대표 선출 " + candidate);
            var incumbent = elected.Blocs.Single() with { Leader = 3, Members = [1,2,3] };
            electorate.Remove(3);
            var successor = (elected with { Blocs = [incumbent] }).Reorganize(2305, electorate);
            Check(MarchLedger.Restore(successor.Pack()).Blocs.Single() is { Leader: 2, Election.Years: >= 0 },
                "같은 기준으로 대표 승계와 저장 복원 " + candidate);
        }
        var group = merged.Measure(posts).Blocs.Single();
        // 211년 1월 강릉의 실제 장수 수치. 찬반과 평정 일자는 선출 시험용이다.
        Dictionary<ushort, CouncilSeat> candidates = new()
        {
            [565] = new(2, 7, 3, 8, 209, 16856, 6070, 4960),
            [5] = new(2, 7, 6, 6, 208, 4538, 1432, 0),
            [147] = new(2, 7, 6, 6, 201, 6901, 140, 2964)
        };
        var trial = MarchLedger.Empty;
        foreach (int stamp in new[] { 2533, 2536, 2539 })
            trial = trial.Add(new(stamp, stamp, 2, 37, 34, 565, 89332, 66310,
                [agree with { Officer = 565 }, two with { Officer = 5 }, oppose with { Officer = 147 }]),
                () => candidates, 565);
        var nomination = MarchLedger.Restore(trial.Pack());
        var offer = nomination.Blocs.Single().Offer!;
        Check(nomination.Blocs[0].Leader == 0 && offer is { Hero: 565, Deputy: 5, Succession: false } &&
            offer.Score.Total > offer.DeputyScore.Total, "손상향 최초 추대, 수락 전 공석과 차순위 보존");
        Console.WriteLine($"모의 선출 · 손상향 {offer.Score.Total:F2} · 이적 {offer.DeputyScore.Total:F2}");
        var cause = LeadershipScene.Cause(MarchDemand.Advance, "강릉", false);
        foreach (var answer in new[] { -1, 0, 1 })
        {
            leadershipChoice = answer;
            leadershipSpeaker = 0;
            bool? picked = LeadershipScene.Ask(offer, cause, 1, SpeechLevel.Level);
            Check(leadershipSpeaker == 5 && picked == (answer == -1 ? (bool?)null : answer == 0),
                "추대 장수 초상화 대사와 선택 결과");
        }
        var accepted = nomination.Answer(offer, true);
        var refused = nomination.Answer(offer, false);
        Check(MarchLedger.Restore(accepted.Pack()).Blocs.Single() is { Leader: 565, Offer: null } &&
            ReferenceEquals(accepted, accepted.Answer(offer, false)), "수락 후 저장과 중복 응답 방지");
        Check(MarchLedger.Restore(refused.Pack()).Blocs.Single() is { Leader: 5, Offer: null } declined &&
            declined.Members.Contains((ushort)565) && declined.Election == offer.DeputyScore, "사양 후 차순위 승계와 소속 유지");
        var vacated = accepted with { Blocs = [accepted.Blocs[0] with { Leader = 147, Members = [565,5,147] }] };
        {
            var councilSeats = new Dictionary<ushort, CouncilSeat>
            {
                [189] = new(2, 3, 7, 7, 209, 2630, 80, 665),
                [565] = new(2, 4, 1, 7, 209, 31267, 8510, 7470),
                [801] = new(2, 3, 9, 9, 209, 768, 20, 0),
                [834] = new(2, 7, 9, 0, 210, 675, 20, 0)
            };
            var priorBook = MarchLedger.Empty with
            {
                Council = 2557,
                Issues = [.. Enumerable.Range(0, 7).Select(i => new MarchIssue(2551 + i, 2551, 2, 29, 34, 565, 1, 1,
                    [agree with { Officer = 565 }, agree with { Officer = 189,
                        Demand = i < 3 ? MarchDemand.Advance : MarchDemand.None }]))],
                Blocs = [new(2, MarchDemand.Advance, 29, 189, [189,801,834,565],
                    Personnel: new(2557, 834, 1, -1))]
            };
            var regular = priorBook.Reorganize(2560, councilSeats, 565);
            int Bonds(ushort who, ushort whom) => (who, whom) switch
            {
                (801,189) => 3, (834,565) => 1, _ => 0
            };
            var leaderReview = MarchLedger.Restore(regular.ReviewLeaders(priorBook, councilSeats, 565, Bonds).Pack());
            var party = leaderReview.Blocs.Single();
            var contest = party.Contest!;
            Check(party.Leader == 189 && contest is { Candidate:565, Resists:true } &&
                contest.CandidateScore.Total == 78.01m && Math.Round(contest.IncumbentScore.Total, 2) == 43.79m,
                "정기평정 위연 현임 유지와 손상향 교체 추대 저장 복원");
            Check(contest.Debate(565, MarchDebate.Won) == LeadershipResult.Transfer &&
                contest.Debate(189, MarchDebate.Lost) == LeadershipResult.Transfer &&
                contest.Debate(189, MarchDebate.Won) == LeadershipResult.Stay &&
                contest.Debate(565, MarchDebate.Lost) == LeadershipResult.Stay &&
                contest.Debate(565, MarchDebate.Draw) == LeadershipResult.Stay &&
                contest.Debate(189, MarchDebate.Unavailable) == LeadershipResult.Stay, "설전 양측 승패와 무승부");
            var stayed = leaderReview.ResolveLeadership(party, LeadershipResult.Stay, councilSeats);
            var won = leaderReview.ResolveLeadership(party, LeadershipResult.Transfer, councilSeats);
            Check(stayed.Blocs.Single() is { Leader:189, Contest:null } && won.Blocs.Single() is { Leader:565, Contest:null }
                && ReferenceEquals(stayed, stayed.ReviewLeaders(stayed, councilSeats, 565, Bonds))
                && ReferenceEquals(won, won.ResolveLeadership(party, LeadershipResult.Stay, councilSeats)),
                "사양과 승계 후 같은 평정 재추대 및 중복 응답 방지");
            var dividedBook = MarchLedger.Restore(leaderReview.ResolveLeadership(party, LeadershipResult.Split, councilSeats).Pack());
            Check(dividedBook.Blocs is [{ Leader:189, Members:[189,801], Personnel:null },
                { Leader:565, Members:[565,834], Personnel.Candidate:834 }] &&
                dividedBook.Blocs.Sum(b => b.Weight) == party.Weight, "분열 후 의형제·친밀 관계와 인사 불만 귀속");
            Check(regular.ReviewLeaders(priorBook, councilSeats, 0, Bonds).Blocs.Length == 2 &&
                regular.ReviewLeaders(priorBook, councilSeats, 0, (_,_) => 3).Blocs.Single().Leader == 565,
                "주인공 외 파벌 분열 또는 승복");
            var closeRace = regular with { Issues = [] };
            Check(closeRace.ReviewLeaders(priorBook, councilSeats, 565, Bonds).Blocs.Single().Contest == null,
                "현직 가산 후 10점 미만이면 유임");
        }
        candidates.Remove(147);
        var succession = vacated.Reorganize(2542, candidates, 565);
        Check(succession.Blocs.Single().Offer is { Hero: 565, Succession: true, Deputy: 5 } successorOffer &&
            succession.Answer(successorOffer, false).Blocs.Single().Leader == 5, "전임자 이적 후 후임 추대와 사양");
        candidates.Remove(5);
        Check(succession.Reorganize(2545, candidates, 565).Blocs.Length == 0, "추대 중 해산 시 선택 폐기");
        Check(group.Weight == 3 && group.Total == 5 && group.Influence == 60 && group.Satisfaction == 0,
            "무소속 포함, 다른 세력 제외, 태수 가중, 이전 결정 미상은 중립");
        var reverse = oppose with { Officer = 1 };
        var large = merged with { Blocs = [group with { Members = [1,2,3] }] };
        var split = large.Add(Issue(5, 3, reverse, two, three, oppose) with { Proceeded = true })
            .Add(Issue(6, 3, reverse, two, three, oppose) with { Proceeded = false })
            .Reorganize(4, posts);
        Check(split.Blocs.Single().Members.Length == 3 && split.Blocs[0].Satisfaction == 0,
            "한 평정의 두 반대만으로 이탈하지 않음");
        var mixed = split.Add(Issue(7, 4, reverse, two, three) with { Proceeded = true })
            .Add(Issue(8, 4, agree, two, three) with { Proceeded = true }).Reorganize(5, posts);
        Check(mixed.Blocs.Single().Members.Length == 3 && mixed.Blocs[0].Satisfaction == 1,
            "찬반 혼재 시 연속 반대 중단, 최근 세 결정만 합산");
        var changedBloc = MarchLedger.Restore(split.Pack())
            .Add(Issue(7, 4, reverse, two, three) with { Proceeded = false })
            .Add(Issue(8, 4, agree, two, three) with { Origin = 9, Proceeded = true })
            .Reorganize(5, posts);
        Check(changedBloc.Blocs.Single() is { Leader: 2, Weight: 3, Satisfaction: -1 } remaining &&
            remaining.Members.SequenceEqual(new ushort[] { 2, 3 }), "두 평정 연속 반대 후 이탈·대표 승계, 다른 도시 제외");
        var reorganized = MarchLedger.Restore(changedBloc.Pack()).Add(Issue(9, 5, agree, two, three, oppose));
        Check(reorganized.Blocs.Single().Members.Length == 2, "이탈 전 안건으로 즉시 복귀 금지");
        reorganized = reorganized.Add(Issue(10, 5, agree, two, three, oppose))
            .Add(Issue(11, 6, agree, two, three, oppose));
        Check(reorganized.Blocs.Single().Members.Length == 3, "새로 뜻이 모이면 재가입");
        var defenders = large with { Blocs = [group with { Demand = MarchDemand.Guard }] };
        Check(defenders.Add(Issue(5, 3, reverse, two) with { Proceeded = false }).Measure(posts)
            .Blocs.Single().Satisfaction == 1, "수비파는 철회가 요구 수용");
        session.OpenCouncil(new(192, 1));
        MarchFrame frame = new() { Year = 192, Month = 1, Proposer = 521, Hero = 959, Force = 1,
            Origin = 2, Target = 3, Home = 10000, Away = 30000, Governor = 521 };
        MarchMember[] officers = [new(147, 5, 40, 0, 7), new(694, 5, 40, 0, 7)];
        session.RecordMarch(frame, officers);
        Check(session.Politics.Issues.Single().Votes.All(v => v.Officer != 959), "원작이 질문하지 않은 주인공의 표 제외");
        frame.Month = 4;
        frame.Vote = -1;
        frame.Result = MarchDebate.Lost;
        session.OpenCouncil(new(192, 4));
        rejectSave = true;
        Reject<EngineCallException>(() => session.RecordMarch(frame, officers));
        rejectSave = false;
        Check(session.Politics.Issues.Length == 1, "저장 실패 시 이전 안건 유지");
        var beforeGovernor = saved;
        var veto = (delegate* unmanaged<int, int, int, int, int, int>)NativeLibrary.GetExport(module, "SoulGovernorWithdrawnV1");
        var governor = frame;
        governor.Result = MarchDebate.Won;
        governor.GovernorAction = GovernorDecision.Withdraw;
        session.RecordMarch(governor, officers);
        session.Begin(world.SaveData);
        Check(session.Politics.Issues.Last().Proceeded == false && veto(2308,1,2,3,0) == 1 &&
            veto(2308,1,2,4,0) == 0 && veto(2308,1,4,3,0) == 0 && veto(2308,2,2,3,0) == 0 &&
            veto(2311,1,2,3,0) == 0, "철회한 평정·세력·출발지·목표만 저장 복원 후 차단");
        saved = beforeGovernor;
        session.Begin(world.SaveData);
        Check(veto(2308,1,2,3,0) == 0, "이전 저장으로 돌아가면 철회 해제");
        governor.GovernorAction = GovernorDecision.Overrule;
        session.RecordMarch(governor, officers);
        session.Begin(world.SaveData);
        Check(session.Politics.Issues.Last() is { Proceeded: true, Debate: MarchDebate.Won,
            Choice: MarchOverride.Force, Penalty: 3 } && veto(2308,1,2,3,0) == 0 &&
            session.Politics.Resistance(2309, 1, 521, 959) == 3, "태수가 설전 패배 후 강행하면 출진과 반감 기록");
        saved = beforeGovernor;
        session.Begin(world.SaveData);
        session.RecordMarch(frame, officers);
        Check(session.Politics.Issues[1].Votes.Single(v => v.Officer == 959).Side == -1, "주인공의 원작 반대 선택");
        frame.Month = 7;
        frame.Direct = 1;
        frame.Result = MarchDebate.None;
        frame.Hero = 521;
        frame.Vote = 1;
        session.OpenCouncil(new(192, 7));
        session.RecordMarch(frame, officers);
        session.Begin(world.SaveData);
        Check(session.Politics.Issues[1].Debate == MarchDebate.Lost &&
              session.Politics.Issues[1].Votes.Single(v => v.Officer == 959).Side == -1,
              "설전에서 패하고 출진이 강행되어도 주인공의 반대 표 보존");
        foreach (var result in Enum.GetValues<MarchDebate>())
        {
            var changed = first with { Debate = result };
            Check(MarchLedger.Restore(MarchLedger.Empty.Add(changed).Pack()).Issues.Single().Debate == result,
                "설전 결과 저장과 복원");
        }
        Check(session.Politics.Issues.Length == 3 && session.Politics.Blocs.Single().Members.Length == 2,
            "주인공 제안과 태수 출진에서 형성된 연대를 불러오기");
        Check(session.Politics.Blocs.Single().Satisfaction == -1 && session.Politics.Issues[1].Proceeded == true,
            "다른 태수와의 설전 패배는 출진, 수비파 결성 시 출진으로 불만");
        int reads = advisorReads;
        MarchFrame direct = frame;
        direct.Command = 1;
        direct.Count = 2;
        officers.CopyTo(new Span<MarchMember>(direct.Members,2));
        char* advice = stackalloc char[128];
        Check(reads > 0 && session.Advisors(1,521).Single().Skills.Contains(90),
            "저장 복원 직후 자문위원 능력치 확보");
        Check(bridge.Poll(&direct,advice)==1 && direct.Polled==1 && advisorReads==reads,
            "파벌이 있는 주인공의 직접 출진 표결 중 게임 정보 재조회 없음");
        transferred = true;
        session.OpenCouncil(new(192, 10));
        transferred = false;
        Check(session.Politics.Blocs.Length == 0, "이적 뒤 한 명만 남은 연대 해산");
        Check(MarchLedger.Judge(2, neutral, 3, false, 1500, 1000, 30, false, default, 0, false,
            MarchDemand.Guard).Side == -1, "수비 파벌의 공동 입장 반영");
        MarchFrame order = frame;
        order.Month = 10;
        order.Command = 1;
        order.Count = 2;
        var seats = new Span<MarchMember>(order.Members, 2);
        officers.CopyTo(seats);
        char* reason = stackalloc char[128];
        Check(bridge.Poll(&order, reason) == 1 && order.Speaker is 147 or 694 && order.Opposed == 2 && reason[0] != 0,
            "태수의 출진 명령 전에 부하 장수의 반대와 간언 생성");
        MarchFrame proposal = order;
        proposal.Governor = 694;
        proposal.Command = proposal.Polled = 0;
        proposal.Speaker = 0;
        Check(bridge.Poll(&proposal, reason) == 1 && proposal.Speaker == 147 && proposal.Opposed == 1 &&
            ((MarchBallot*)proposal.Ballots)[1].First == MarchReason.Approval,
            "승인한 태수의 찬성은 유지하고 동료가 반대");
        MarchFrame ruler = proposal;
        ruler.Governor = ruler.Speaker = 0;
        ruler.Polled = 0;
        ruler.Count = 1;
        *(MarchMember*)ruler.Members = new MarchMember(694, 5, 40, 0, 1);
        Check(bridge.Poll(&ruler, reason) == 1 && ruler.Speaker == 0 && ruler.Opposed == 0 &&
            ((MarchBallot*)ruler.Ballots)->First == MarchReason.Approval, "군주 승인 후 반대자가 없으면 설전 생략");
        order.Result = MarchDebate.Won;
        order.Home = 999999;
        session.RecordMarch(order, seats);
        session.Begin(world.SaveData);
        var decision = session.Politics.Issues.Last();
        var repeatOrder = order;
        Check(bridge.Poll(&repeatOrder, reason) == 1 && repeatOrder.Speaker == 0 && repeatOrder.Opposed == 2,
            "설전 승리 후 저장 복원 시 같은 평정의 출진 반대 표는 남기고 간언만 생략");
        Check(decision.Speaker == order.Speaker && decision.Debate == MarchDebate.Won &&
            decision.Votes.Single(v => v.Officer == decision.Speaker).Side < 0, "설전 뒤에도 출진 전 반대 표와 대표 유지");
        MarchFrame alone = new() { Direct = 1, Hero = 521, Proposer = 521 };
        Check(bridge.Poll(&alone, reason) == 1 && alone.Speaker == 0, "반대자가 없으면 간언 생략");
        var blocked = (delegate* unmanaged<int>)NativeLibrary.GetExport(module, "SoulMarchBlockedV1");
        var review = (delegate* unmanaged<int, int, int>)NativeLibrary.GetExport(module, "SoulReviewMarchV1");
        Check(review(49, 51) == 0 && blocked() == 0, "확정된 주인공 안건이 없으면 출진 제한 없음");
        session.SelectPlayer(order.Hero);
        Check(blocked() == 0, "설전 승리와 다른 태수 상대 패배는 출진 제한 없음");
        order.Month = 4;
        order.Target = 5;
        order.Result = MarchDebate.Lost;
        order.Choice = MarchOverride.Force;
        order.Penalty = 3;
        session.RecordMarch(order, seats);
        Check(blocked() == 0 && session.Politics.WithdrawnHero == 0, "패배 후 강행은 출진 잠금 제외");
        order.Choice = MarchOverride.None;
        order.Penalty = 0;
        var unlocked = saved;
        foreach (var outcome in new[] { MarchDebate.Accepted, MarchDebate.Lost, MarchDebate.Draw })
        {
            saved = unlocked;
            session.Begin(world.SaveData);
            session.SelectPlayer(order.Hero);
            Check(blocked() == 0, "철회 이전 저장을 불러오면 잠금 초기화");
            order.Target++;
            order.Result = outcome;
            session.RecordMarch(order, seats);
            Check(blocked() == 1, "간언 수용 또는 설전 패배·무승부 철회 시 출진 잠금");
            session.Begin(world.SaveData);
            session.SelectPlayer(order.Hero);
            Check(blocked() == 1, "같은 평정 저장 복원 후 출진 잠금 유지");
            session.SelectPlayer(694);
            Check(blocked() == 0, "다른 주인공에게 출진 잠금이 이어지지 않음");
            session.SelectPlayer(order.Hero);
            session.OpenCouncil(new(192, 7));
            Check(blocked() == 0, "다음 평정 출진 잠금 해제");
        }
        session.SelectPlayer(player);
    }
    static bool transferred;
    static int advisorReads;
    static int leadershipChoice;
    static ushort leadershipSpeaker;
    static ushort player = 521;
    static uint generation = 1;
    static bool rejectSave;
    static int readyRequests, openMode;
    static bool simulate;
    static int intimacy = 30;
    static int speeches;
    static readonly ushort[] officers = [147, 959, 694, 987, 11, 12];
    static readonly int[] morale = [70, 25, 60, 80, 45, 50];
    static readonly uint[] soldiers = [900, 300, 900, 900, 900, 900];
    static int reliefDistance = 3;
    static ulong acting;
    static bool tactics, manual, finalAttack;
    static ushort source, victim;
    static readonly List<(ulong, ulong)> orders = [];
    static string factionLabel = "", factionContent = "";

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    static long Invoke(int op, ulong target, long generation, void* data, uint bytes)
    {
        switch (op)
        {
            case 13: // 궁성 메뉴 등록
            case 24: // 모드 종료 시 메뉴 해제
                return 0;
            case 167 when target == 1:
                factionLabel = bytes == 0 ? "" : new string((char*)data, 0, (int)bytes / 2);
                return 0;
            case 168 when target is 1 or 2:
                factionContent = new string((char*)data, 0, (int)bytes / 2);
                return 0;
            case 152: // ShowTalkLines
                if (generation == 1) leadershipSpeaker = *(ushort*)data;
                return 1;
            case 158: // AskTalkChoice
                return leadershipChoice;
            case 25:
                if (data == null) return officers.Length;
                for (int i = 0; i < officers.Length; ++i)
                {
                    byte* unit = (byte*)data + 64 * i;
                    new Span<byte>(unit, 64).Clear();
                    *(ulong*)unit = (ulong)i + 1;
                    *(ulong*)(unit + 8) = (ulong)i + 101;
                    *(uint*)(unit + 16) = soldiers[i];
                    *(uint*)(unit + 20) = 1000;
                    *(ushort*)(unit + 24) = officers[i];
                    *(ushort*)(unit + 26) = *(ushort*)(unit + 28) = ushort.MaxValue;
                    *(int*)(unit + 48) = morale[i];
                    *(int*)(unit + 56) = i == 1 ? reliefDistance : i * 5 - (i % 2 == 1 ? 4 : 0);
                    unit[60] = (byte)(i is 3 or 5 ? 1 : 0);
                    unit[61] = (byte)(i == 0 && manual ? 0 : 1);
                }
                return officers.Length;
            case 26:
                soldiers[(int)target - 1] = (uint)generation;
                return 0;
            case 28:
                new Span<byte>(data, (int)bytes).Clear();
                *(ulong*)data = 22;
                *(ulong*)((byte*)data + 8) = 1;
                *(ulong*)((byte*)data + 16) = acting;
                *(int*)((byte*)data + 24) = (int)(acting == 0 ? ScriptEvent.BattleTurnStarted : ScriptEvent.BattleUnitActionEnded);
                *(ulong*)((byte*)data + 32) = 1;
                return 0;
            case 32:
                if (*(char*)data != 0) speeches++;
                return 1;
            case 33 when simulate && *(uint*)((byte*)data + 8) == 19:
                return intimacy;
            case 33 when simulate && *(uint*)((byte*)data + 8) == 20:
                return (target == 11 && *(uint*)((byte*)data + 12) == 12) ||
                    (finalAttack && target == 12 && *(uint*)((byte*)data + 12) == 11) ? (int)OfficerRelation.Enemy : 0;
            case 34 when simulate:
                return intimacy = (int)*(long*)((byte*)data + 16);
            case 55:
                return soldiers[(int)target - 1];
            case 75:
                return 0;
            case 77:
                new Span<byte>(data, (int)bytes).Clear();
                for (int i = 0; i < 2; i++)
                {
                    byte* side = (byte*)data + i * 80;
                    *(ushort*)(side + 24) = i == 0 ? source : victim;
                    *(ushort*)(side + 26) = *(ushort*)(side + 28) = ushort.MaxValue;
                    *(int*)(side + 68) = 1;
                }
                return 1;
            case 174:
                orders.Clear();
                if (!tactics || target != 22) return 0;
                for (int i = 0; i < bytes / 8; i += 2)
                    orders.Add((((ulong*)data)[i], ((ulong*)data)[i + 1]));
                return 1;
            case 78:
                return morale[(int)target - 1] += (int)generation;
            case 89:
                *(char*)data = '유';
                return 1;
            case 33: // 게임 날짜
                return (4 << 16) | 192;
            case 37:
                new Span<byte>(data, (int)bytes).Clear();
                if (simulate)
                {
                    ((byte*)data)[8] = 7;
                    ((byte*)data)[10] = 5;
                    ((byte*)data)[11] = 2;
                }
                return 0;
            case 105: // RequestPlayerReady
                readyRequests++;
                return 0;
            case 68: // NewUiId
                return 100;
            case 88 when generation == 0: // Canvas.Open
                openMode = data == null ? -1 : *(int*)data;
                return 1; // 화면 생성 요청까지만 검사한다.
        }
        if (op is 29 or 30)
        {
            new Span<byte>(data, (int)bytes).Clear();
            if (op == 29)
            {
                *(ulong*)data = 1;
                *(ushort*)((byte*)data + 8) = player;
                *(uint*)((byte*)data + 12) = Program.generation;
                return 0;
            }
            *(ulong*)data = 0x100000 + target * 0x1000;
            *(ulong*)((byte*)data + 8) = 1;
            *(ushort*)((byte*)data + 16) = (ushort)target;
            return 1;
        }
        if (op == 44)
        {
            if (data == null) return saved.Length;
            saved.CopyTo(new Span<byte>(data, (int)bytes));
            return 0;
        }
        if (op == 45 && !rejectSave && bytes <= 1024 * 1024)
        {
            saved = new ReadOnlySpan<byte>(data, (int)bytes).ToArray();
            saveWrites++;
            return 0;
        }
        return (int)ConnectionStatus.InvalidApi;
    }

    static void Check(bool ok, string label)
    {
        if (!ok) throw new Exception(label);
        checks++;
    }

    static void Reject<T>(Action action) where T : Exception
    {
        try { action(); }
        catch (T) { ++checks; return; }
        throw new Exception("Expected " + typeof(T).Name);
    }

    static void TestFactionMembership()
    {
        var seats = Enumerable.Range(1,9).ToDictionary(n => (ushort)n,n => new CouncilSeat((byte)(n==9?2:1),7));
        MarchBloc a = new(1,MarchDemand.Advance,1,1,[1,2,3]);
        MarchBloc b = new(1,MarchDemand.Guard,1,4,[4,5,6],Board:new(4,[5,0,0,0]),
            Personnel:new(90,5,6,-1));
        MarchLedger initial = new(100,[],[a,b]);
        Profile? Values(ushort id) => id switch
        {
            1 or 4 or 8 => new Profile(1,40,1),
            7 or 5 => new Profile(1,-40,1),
            _ => null
        };
        var safe=Admission.Assess(a,7,_=>new Profile(8,0,8));
        var secluded=Admission.Assess(a,7,_=>new Profile(10,0,10));
        Check(safe.Independence==1 && secluded.Independence==3 &&
            initial.MoveMember(1,1,7,1,seats,(_,_)=>1,0,0,out _,safe).Blocs[0].Members.Length==4 &&
            initial.MoveMember(1,1,7,1,seats,(_,_)=>1,0,0,out var refusalLine,secluded).Blocs[0].Members.Length==3 &&
            refusalLine.Contains("조용히"),"같은 신뢰에서 안전은 가입하고 은둔은 거절");
        var opposed=Admission.Assess(a,7,Values);
        var declined=initial.MoveMember(1,7,7,1,seats,(_,_)=>3,0,100,out var why,opposed);
        Check(declined==initial && why.Contains("어진 정치"),"선악 양극은 친분과 같은 꿈보다 우선");
        Check(Admission.Assess(a,7,id=>id==1 ? Values(7) : Values(1)).Objection(3)?.Contains("명분")==true,
            "악한 수장의 반대 방향 거절");
        Check(Admission.Assess(a,7,id=>id==7 ? new Profile(1,-39,1) : Values(id)).Objection(3)==null,
            "선악 경계 미만은 공통된 꿈과 친분으로 보완");
        Check(Admission.Assess(a,7,_=>null)==default,"영혼 자료 미확인 시 왕좌로 오인하지 않음");
        var clash=Admission.Assess(a,7,id=>id switch { 1=>new Profile(4,0,4),7=>new Profile(8,0,8),_=>null });
        Check(clash.Objection(0)?.Contains("꿈")==true && clash.Objection(1)==null,
            "정복과 안전의 충돌 및 친분에 따른 완화");
        var pressure=Admission.Assess(a with { Board=new(1,new ushort[4],Direction.Advance) },
            7,id=>id==7 ? new Profile(8,0,8) : new Profile(4,0,4));
        Check(pressure.Adjustment==-4 && pressure.Objection(2)!=null,"진출 우선 정책과 일파 구성원의 반대");
        var rejectedTransfer=initial.MoveMember(1,5,5,1,seats,(_,_)=>3,0,100,out _,Admission.Assess(a,5,Values));
        Check(rejectedTransfer==initial && rejectedTransfer.Blocs[1].Board!.Seats[0]==5,
            "파벌 이동 거절 시 원소속과 직책 유지");
        var blocked=initial.MoveMember(1,1,5,1,seats,(_,_)=>3,0,100,out _,Admission.Assess(a,5,Values));
        Check(!blocked.CanInvite(1,5) && blocked.Blocs[1].Board!.Seats[0]==5,"성향 충돌로 포섭 거절 후 재권유 차단");
        var matched=Admission.Assess(a,8,Values);
        Check(initial.MoveMember(1,1,8,1,seats,(_,_)=>0,0,0,out _,matched).Blocs[0].Members.Contains((ushort)8)
            && initial.MoveMember(1,8,8,1,seats,(_,_)=>-1,0,0,out _,matched)==initial,
            "뜻이 맞으면 영입에 유리해도 기존 원한은 무시하지 않음");
        var seasonal=(initial with { Council=103 }).RunFactionPolitics(initial,1,seats,
            (id,chief)=>chief==4 && id==7 ? 3 : chief==4 && id==8 ? 1 : 0,(_,_)=>70,Values);
        Check(seasonal.Blocs[1].Members.Contains((ushort)8) && seasonal.CanInvite(4,7),
            "자동 영입 시 선악이 충돌하는 후보를 건너뛰고 다음 후보를 영입");
        var rows = initial.RecruitRows(1,[5,1,7,4,2,6],id=>id==4?"곽준":"손상향");
        Check(rows is [(7,"무소속","영입"),(5,"곽준 일파","포섭"),(6,"곽준 일파","포섭")],
            "영입 후보별 일파 이름과 권유 구분, 소속 동료와 수장 제외");
        MarchLedger Move(MarchLedger book,ushort hero,ushort id,ushort leader,int relation=1) =>
            book.MoveMember(1,hero,id,leader,seats,(_,other)=>other==leader?relation:0,1,80,out _);
        var joined = Move(initial,7,7,1);
        Check(joined.Blocs[0].Members is [1,2,3,7] && joined.Blocs[0].Weight==4,"자진 가입과 영향력 반영");
        var moved = MarchLedger.Restore(Move(joined,7,7,4).Pack());
        Check(moved.Blocs[0].Members is [1,2,3] && moved.Blocs[1].Members is [4,5,6,7],"파벌 이동 저장");
        var left = Move(moved,7,7,0);
        Check(left.Blocs.All(g=>!g.Members.Contains((ushort)7)) && left.ResetAt!.ContainsKey(7),"자진 탈퇴");
        var resigned = Move(initial,1,1,0);
        Check(resigned.Blocs[0].Leader==2 && resigned.Blocs[0].Members is [2,3],"수장 탈퇴 후 후임 선출");
        Check(Move(resigned,2,2,0).Blocs is [{Leader:4}],"한 명 남으면 해산");
        Check(Move(initial,2,7,1)==initial && Move(initial,1,9,1)==initial &&
            Move(initial,1,4,1)==initial,"수장 아닌 영입과 다른 세력 및 타 파벌 수장 포섭 차단");
        var recruited = Move(initial,1,7,1);
        Check(recruited.RecruitRows(1,[5,7],_=>"곽준") is [(5,"곽준 일파","포섭")],
            "영입 후 명단에서 제외하고 남은 후보의 소속 유지");
        Check(recruited.Blocs[0].Members is [1,2,3,7],"무소속 영입");
        var won = MarchLedger.Restore(Move(initial,1,5,1,3).Pack());
        Check(won.Blocs[0].Members is [1,2,3,5] && won.Blocs[1].Members is [4,6] &&
            won.Blocs[1].Board!.Seats[0]==0 && won.Blocs[1].Personnel==null,"포섭 후 이전 직책과 인사 불만 정리");
        var refused = MarchLedger.Restore(Move(initial,1,5,1,0).Pack());
        Check(!refused.CanInvite(1,5) && Move(refused,1,5,1,3)==refused &&
            refused.Blocs[1].Board!.Seats[0]==5,"거절 후 저장해도 재권유 차단과 기존 직책 유지");
        Check(refused.Reorganize(103,seats,1).CanInvite(1,5),"다음 평정 재권유");
        Check(Move(joined,7,7,4,-1)==joined,"가입 거부 시 기존 소속 보존");
        MarchIssue Against(int date) => new(date,date,1,1,2,1,10,20,[new(7,-1,MarchDemand.Guard,MarchReason.Stability)]);
        var past = initial with { Issues = [Against(94),Against(97)] };
        var kept = Move(past,7,7,1).Reorganize(103,seats,7);
        Check(kept.Blocs[0].Members.Contains((ushort)7),"가입 전 반대 표결로 이탈하지 않음");
        Check(!(kept with { Issues = [.. kept.Issues,Against(103),Against(106)] })
            .Reorganize(109,seats,7).Blocs[0].Members.Contains((ushort)7),"가입 후 연속 반대는 이탈");
    }

    static void TestAutonomousRebellion()
    {
        var seats=Enumerable.Range(1,9).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        seats[1]=new(1,3);
        seats[9]=new(1,1);
        MarchBloc revolt=new(1,MarchDemand.Advance,11,1,[1,2,3,4],Satisfaction:-2);
        MarchBloc guard=new(1,MarchDemand.Guard,10,5,[5,6],Board:new(5,[6,0,0,0],Jobs:[new(Duty.Unity,90),null,null,null]));
        MarchLedger book=new(100,[],[revolt,guard]);
        var unhappy=book with { Blocs=[revolt.ShiftTrust(2,-3,100).ShiftTrust(3,-3,100).ShiftTrust(4,-3,100),guard] };
        int attempts=0;
        var retired=unhappy.Resignation(103,2,seats,(id,force,roll)=>
        {
            attempts++;
            return id==3 && force==1 && roll is >=0 and <100;
        });
        Check(retired==3 && attempts==1 && book.Resignation(103,9,seats,(_,_,_)=>true)==null,
            "주인공을 제외하고 극심한 불만을 품은 일반 장수 한 명만 사직");
        var protectedSeats=new Dictionary<ushort,CouncilSeat>(seats){[3]=new(1,3),[4]=new(2,7)};
        Check(unhappy.Resignation(103,2,protectedSeats,(_,_,_)=>true)==null &&
            unhappy.Resignation(103,2,seats,(_,_,_)=>false)==null,"지휘직·이적자 제외 및 원작 사직 실패 시 미처리");
        var candidates=unhappy with { Blocs=[unhappy.Blocs[0] with { Camp=new(9,1,[new(3,true,1),new(4,true,1)],3) }] };
        Check(candidates.Resignation(103,2,seats,(_,_,_)=>true)==null,"군주 후계 후보의 자율 하야 제외");
        var remaining=new Dictionary<ushort,CouncilSeat>(seats);
        remaining.Remove(3);
        Check(!MarchLedger.Restore(unhappy.Reorganize(103,remaining,2).Pack()).Blocs.Any(x=>x.Members.Contains((ushort)3)),
            "사직 후 파벌에서 제외하고 저장 복원");
        static byte? City(ushort id)=>(byte)(id==1 ? 11 : 10);
        RebelPlot? Seek(MarchLedger ledger,ushort hero)=>ledger.FindRebellion(hero,seats,City,(_,_)=>0,_=>null);
        seats[1]=new(1,3){Temperament=0x10f};
        Check(Seek(book,9)==null,"야망이 낮고 의리가 높은 수장은 군주와 중립이면 반란 유보");
        seats[1]=new(1,3){Temperament=0x1f0};
        seats[2]=seats[3]=new(1,7){Temperament=0x18f};
        Check(Seek(book,9)==null && book.PlanUprising(1,11,seats)==null,"수장 야망이 높아도 의리 높은 동료가 빠지면 거병 불가");
        seats[2]=seats[3]=new(1,7);
        Check(Seek(book,9)!=null,"동료가 중립이면 반란 정족수 충족");
        seats[1]=new(1,3);
        Check(Seek(book,1)==null && Seek(book with { Council=101 },9)==null &&
            book.FindRebellion(9,seats,_=>11,(_,_)=>0,_=>null)==null,"주인공 거병과 자율 반란 분리, 정기평정과 군주 소재지 확인");
        Check(book.FindRebellion(9,seats,City,(_,to)=>to==9 ? 1 : 0,_=>null)==null &&
            book.FindRebellion(9,seats,City,(_,_)=>0,id=>new Profile(0,(sbyte)(id==1 ? 50 : -50),0))==null,
            "군주와의 친분 및 꿈·선악 충돌로 동조자가 부족하면 거병 보류");
        var detected=Seek(book,5)!;
        var invited=Seek(book,2)!;
        var lord=Seek(book,9)!;
        var hidden=Seek(book,8)!;
        Check(detected is { Detected:true,Witness:5,Invited:false } && invited is { Invited:true,Witness:2 } &&
            lord.Witness==9 && hidden.Witness==0,"방첩 적발, 가담 권유, 군주 보고 및 정보 비공개");
        int calls=0;
        var after=new Dictionary<ushort,CouncilSeat>(seats) { [1]=new(2,1),[2]=new(2,7) };
        MarchLedger Decide(RebelPlot plot,RevoltReply reply,int ability=80)=>book.ResolveRebellion(plot,reply,seats,
            (_,_)=>0,(id,_)=>id==1 ? 80 : ability,_=>{ calls++; return true; },()=>after);
        var stopped=MarchLedger.Restore(Decide(detected,RevoltReply.Inform).Pack());
        Check(stopped.Uprisings is [{ Prevented:true,Branch:null,Witness:5 }] &&
            stopped.Relation(1,1,5).Trust==-2 && Seek(stopped,5)==null,"고변으로 반란 차단과 관계 악화 및 저장 복원");
        var purged=Decide(lord,RevoltReply.Purge);
        Check(purged.Blocs[0].Leader!=1 && !purged.Blocs[0].Members.Contains((ushort)1) &&
            purged.Uprisings is [{ Prevented:true,Reply:RevoltReply.Purge }],"군주의 반란 수장 축출");
        Check(Decide(lord,RevoltReply.Persuade).Uprisings![0].Prevented &&
            Decide(lord,RevoltReply.Suppress,95).Uprisings![0].Prevented && calls==0,"회유와 진압 성공 시 원작 거병 호출 안 함");
        var independent=MarchLedger.Restore(Decide(hidden,RevoltReply.Observe).Pack());
        Check(calls==1 && independent.Uprisings is [{ Branch:2,Joined:[2],Witness:0 }] &&
            independent.Blocs.Any(b=>b.Force==2 && b.Leader==1),"발각되지 않은 일파의 독립과 실제 귀속 반영");
        Check(Decide(lord,RevoltReply.Suppress,40).Uprisings![0].Branch==2 && calls==2,"진압 실패 시 거병 실행");
        var small=book with { Blocs=[revolt with { Members=[1,2] },guard] };
        var invite=Seek(small,2)!;
        MarchLedger Answer(RevoltReply reply)=>small.ResolveRebellion(invite,reply,seats,(_,_)=>0,(_,_)=>70,
            _=>{ calls++; return true; },()=>after);
        Check(Answer(RevoltReply.Observe).Uprisings![0].Prevented && calls==2 &&
            Answer(RevoltReply.Join).Uprisings![0].Branch==2 && calls==3,"핵심 동조자의 관망과 가담 분기");
        Check(book.ResolveRebellion(hidden,RevoltReply.Observe,seats,(_,_)=>0,(_,_)=>70,_=>false,
            ()=>throw new Exception("미실행 상태에서 귀속 조회"))==book,"원작 호출 불가 시 허위 독립 기록 방지");
    }

    static void TestUprising()
    {
        var seats=Enumerable.Range(1,9).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        seats[1]=new(1,3);
        seats[2]=new(1,4);
        seats[9]=new(1,1);
        MarchBloc chief=new(1,MarchDemand.Advance,11,1,[1,2,3,4],Board:new(1,[2,3,4,0]));
        MarchBloc other=new(1,MarchDemand.Guard,9,5,[5,6,7],Board:new(5,[6,0,0,0]));
        MarchLedger start=new(100,[],[chief,other],Treaties:[new(1,1,5,-2)]);
        var stable=start.Measure(seats);
        Check(stable.PlanUprising(1,11,seats)==null,"요직 독점만으로 거병 금지");
        var refused=stable.PressLord(1,1,9,false,(_,_)=>0);
        var plan=refused.PlanUprising(1,11,seats)!;
        Check(plan==new UprisingPlan(100,1,1,9,11,3) && refused.PlanUprising(2,11,seats)==null,
            "군주 압박 거절 이후 태수 수장의 거병과 일반 구성원 제외");
        var unhappy=chief with { Satisfaction=-2 };
        var severe=start with { Blocs=[unhappy,other] };
        Check(severe.PlanUprising(1,11,seats)!=null &&
            (severe with { Blocs=[unhappy.ShiftTrust(2,-2,100),other],Insiders=[new(100,1,1,5,3,Betrayal.Caught)] })
                .PlanUprising(1,11,seats)==null,"극단적 대립과 내통자 및 불신 장수의 지지 제외");
        var failed=MarchLedger.Restore(refused.AfterUprising(plan,seats).Pack());
        Check(failed.Uprisings is [{ Branch:null,Joined.Length:0 }] && failed.Blocs[0].Members.Length==4 &&
            failed.PlanUprising(1,11,seats)==null,"미독립 시 기존 소속 보존과 재시도 제한");
        seats[1]=new(2,7);
        Check(refused.AfterUprising(plan,seats).Uprisings![0].Branch==null,"다른 세력으로 이적한 경우 독립 불인정");
        seats[1]=new(2,1);
        var alone=refused.AfterUprising(plan,seats);
        Check(alone.Uprisings is [{ Branch:2,Joined.Length:0 }] && alone.Blocs.All(b=>b.Force==1),
            "단독 독립은 한 명짜리 파벌을 만들지 않음");
        seats[2]=new(2,3);
        seats[6]=new(2,7);
        var split=MarchLedger.Restore(refused.AfterUprising(plan,seats).Pack());
        Check(split.Uprisings is [{ Branch:2,Joined:[2] }] && split.Blocs.Length==3 &&
            split.Blocs[0].Members is [3,4] && split.Blocs[0].Leader==3 && split.Blocs[0].Board==null &&
            split.Blocs[1].Members is [5,7] && split.Blocs[1].Board!.Seats[0]==0 &&
            split.Blocs[2] is { Leader:1,Force:2,Members:[1,2],Focus:11,Power:null } &&
            split.Treaties!.Length==0 && split.Posts![9].Role==1,"실제 귀속별 분리와 잔류 수장 선출, 직책·조약 정리 및 저장 복원");
    }

    static void TestFactionPower()
    {
        var seats=Enumerable.Range(1,8).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        seats[2]=new(1,2);
        seats[3]=new(1,3);
        seats[5]=new(1,6,OfficeGrade:4);
        seats[7]=new(1,1);
        seats[8]=new(2,4);
        MarchBloc own=new(1,MarchDemand.Advance,1,1,[1,2,3]);
        MarchBloc peer=new(1,MarchDemand.Guard,1,5,[4,5,6]);
        MarchLedger start=new(100,[],[own,peer],Insiders:[new(100,1,1,5,2,Betrayal.Caught)]);
        var majority=start.Measure(seats);
        seats[1]=seats[1] with { Temperament=0x10f };
        Check(majority.ReviewPressure(6,(_,_)=>0,seats)==majority,"의리 높은 소극적 수장의 압박 유보");
        seats[1]=seats[1] with { Temperament=0 };
        Check(majority.Blocs[0].Power is { Held:2,Total:3,Lord:7,Stage:PowerStage.Majority } &&
            majority.Blocs[1].Power==null,"도독·태수·군사 집계와 타 세력 제외");
        Check(majority.ReviewPressure(1,(_,_)=>0,seats)==majority && majority.ReviewPressure(7,(_,_)=>0,seats)==majority &&
            majority.PressLord(1,1,6,true,(_,_)=>0)==majority,"주인공의 수장 및 군주 선택 보존과 군주 교체 확인");
        var delegated=MarchLedger.Restore(majority.ReviewPressure(6,(_,_)=>0,seats).Pack());
        Check(delegated.Blocs[0].Power is { Stage:PowerStage.Delegated,Date:100 } &&
            delegated.Mandate(delegated.Blocs[0],CouncilKind.March,1)==1 &&
            !delegated.Blocs[0].CanPressure(102) && delegated.Blocs[0].CanPressure(103),
            "다른 일파의 정무 위임과 두 번째 압박 시점");
        var next=delegated with { Council=103 };
        var refused=MarchLedger.Restore(next.PressLord(1,1,7,false,(_,_)=>3).Pack());
        Check(refused.Mandate(refused.Blocs[0],CouncilKind.Technology,7)==-1 &&
            refused.Mandate(refused.Blocs[0],CouncilKind.Technology,1)==0 &&
            (refused with { Council=109 }).Measure(seats).Blocs[0].Power?.Stage==PowerStage.Majority &&
            (delegated with { Council=106 }).Measure(seats).Blocs[0].Power?.Stage==PowerStage.Majority,
            "거절 시 군주 안건 반발과 여섯 달 만료");
        var control=MarchLedger.Restore(next.PressLord(1,1,7,true,(_,_)=>-1).Pack());
        var dominant=control.Blocs[0];
        Check(dominant.Power?.Stage==PowerStage.Control && !dominant.CanPressure(112) &&
            control.Mandate(dominant,CouncilKind.March,1)==2 && control.Mandate(dominant,CouncilKind.March,2)==0,
            "두 차례 수용 후 실권 장악과 수장 안건 가산");
        PurgeMotion petition=new(1,PurgeAction.Petition,5);
        Check(control.Purge(1,1,petition,seats,(_,to)=>to==5 ? 2 : 0).Purges is [{ Passed:true }] &&
            majority.Purge(1,1,petition,seats,(_,to)=>to==5 ? 2 : 0).Purges is [{ Passed:false }],
            "실권을 장악한 수장의 관직 박탈 건의");
        var opposition=peer with { Weight=5 };
        bool? Vote(MarchBloc lead)=>new JointCouncil([lead],[opposition]).Decide(103,1,7,1,JointAction.Observe,MarchDebate.None).Proceeded;
        Check(Vote(majority.Blocs[0])==false && Vote(dominant)==true,"실권 장악에 따른 공동 건의 결과 변경");
        Check((control with { Blocs=[dominant with { Leader=2 },peer] }).Measure(seats).Blocs[0].Power?.Stage==PowerStage.Majority,
            "수장 교체 시 실권 소멸");
        seats[7]=new(1,7);
        seats[4]=new(1,1);
        Check(control.Measure(seats).Blocs[0].Power is { Lord:4,Stage:PowerStage.Majority },"군주 승계 시 실권 소멸");
        seats[6]=new(1,4);
        Check(control.Measure(seats).Blocs[0].Power==null,"요직 절반만 보유하면 실권 상실");
        seats[5]=new(1,7);
        seats[6]=new(1,7);
        Check(majority.Measure(seats).Blocs[0].Power?.Status=="요직 독점","요직 전부 독점");
        seats[3]=new(1,7);
        Check(control.Measure(seats).Blocs[0].Power==null,"요직 한 자리만으로 압박 금지");
    }

    static void TestMergers()
    {
        var seats=Enumerable.Range(1,8).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        MarchBloc first=new(1,MarchDemand.Advance,1,1,[1,2,3,4],
            Board:new(1,[2,3,0,0],Direction.Advance,[new(Duty.Unity,85),null,null,null]));
        MarchBloc second=new(1,MarchDemand.Guard,1,5,[5,6],
            Board:new(5,[0,6,0,0],Direction.Guard,[null,new(Duty.Military,90),null,null]));
        MarchBloc third=new(1,MarchDemand.Guard,1,7,[7,8]);
        MarchLedger start=new(100,[],[first,second,third],Treaties:[new(1,1,5,1,true)]);
        start=start.Measure(seats);
        MarchLedger Merge(MarchLedger book,bool federation=true)=>book.Unite(1,1,5,seats,(_,_)=>0,_=>null,out _,federation);
        var weak=MarchLedger.Restore(Merge(start,false).Pack());
        Check(weak.Blocs.Length==2 && weak.Blocs[0].Members.Length==6 && weak.Blocs[0].Union==null &&
            weak.Blocs[0].Board!.Seats[1]==3 && Merge(start)==start,"영향력 두 배인 연대 일파만 신뢰 1로 흡수");
        var equal=(start with { Blocs=[first with { Members=[1,2],Board=null },second] }).Measure(seats);
        Check(Merge(equal,false)==equal,"대등한 일파는 기존 통합 조건 유지");
        var allied=start.RecordAccord(new(1,1,5,2,true)).RecordAccord(new(1,1,7,1)).RecordAccord(new(1,5,7,-1));
        seats[5]=new(1,7){Temperament=0x1f8};
        Check(Merge(start,false).Relation(1,1,5).Result==AccordEvent.Rejected &&
            Merge(allied).Blocs.Length==2,"야망 높은 수장은 약한 연대의 흡수보다 공동 대표 체제를 선호");
        seats[5]=new(1,7){Temperament=0x1f0};
        Check(Merge(allied).Relation(1,1,5).Result==AccordEvent.Rejected &&
            Merge(allied.RecordAccord(new(1,1,5,3,true))).Blocs.Length==2,"낮은 의리와 높은 야망은 연합에도 높은 신뢰 요구");
        seats[5]=new(1,7){Temperament=0x10f};
        Check(Merge(start)==start && Merge(start,false).Blocs.Length==2,"의리가 높아도 연합의 최소 신뢰 유지");
        seats[5]=new(1,7);
        var joined=MarchLedger.Restore(Merge(allied).Pack());
        var group=joined.Blocs[0];
        Check(group.Union==new Federation(100,1,5) && group.Board!.Seats is [2,6,0,0] &&
            group.Working(Duty.Unity) && group.Working(Duty.Military) && group.Weight==6 &&
            joined.Treaties is [{ A:1,B:7 }] && joined.Mandate(group,CouncilKind.Discord,5)==1,
            "연합의 대표와 부대표, 공동 자문회, 업무와 외교 관계 복원");
        var left=MarchLedger.Restore(joined.MoveMember(1,5,5,0,seats,(_,_)=>0,0,0,out _).Pack());
        Check(left.Blocs[0].Union==null && left.Blocs[0].Members.Length==5 &&
            left.Mandate(left.Blocs[0],CouncilKind.Discord,5)==0,"부대표 이탈 후 연합 지위 종료");
        var promised=allied.RecordAccord(new(1,1,7,1,Promise:Embassy.March));
        Check(Merge(promised)==promised && Merge(allied with { Purges=[new(98,1,1,new(1,PurgeAction.Expel,6),true)] }).Blocs.Length==3,
            "제안자의 지지 약속과 상대의 추방자 확인");
        seats[5]=new(1,2);
        var reversed=MarchLedger.Restore(Merge(allied).Pack());
        Check(reversed.Blocs[0].Union==new Federation(100,5,1) && reversed.Blocs[0].Demand==MarchDemand.Guard &&
            reversed.Treaties is [{ A:5,B:7 }] && reversed.ResetAt!.ContainsKey(1) &&
            reversed.Blocs[0].Members.Distinct().Count()==6,"상대 수장이 대표로 선출되면 상대 방침과 교섭 관계 유지");
    }

    static void TestPurge()
    {
        var seats=Enumerable.Range(1,7).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        seats[7]=new(1,1);
        seats[3]=new(1,7,OfficeGrade:4);
        MarchBloc own=new(1,MarchDemand.Advance,1,1,[1,2,3,4],Board:new(1,[3,0,0,0]));
        MarchBloc peer=new(1,MarchDemand.Guard,1,5,[5,6]);
        MarchLedger start=new(100,[],[own,peer],Treaties:[new(1,1,5,-1)]);
        PurgeMotion impeach=new(1,PurgeAction.Impeach,1);
        seats[4]=new(1,7){Temperament=0x1f0};
        Check(start.Purge(1,2,impeach,seats,(id,to)=>id==3 && to==2 ? 1 : 0).Purges is [{ Passed:true,Votes:3 }],
            "야망 높은 장수의 동참으로 탄핵 가결");
        seats[4]=new(1,7){Temperament=0x10f};
        Check(start.Purge(1,2,impeach,seats,(_,to)=>to==2 ? 1 : 0).Purges is [{ Passed:false,Votes:2 }],
            "의리 높은 장수의 수장 지지로 탄핵 부결");
        seats[4]=new(1,7);
        var tie=start.Purge(1,2,impeach,seats,(id,to)=>id==3 && to==2 ? 1 : 0);
        Check(tie.Purges is [{ Passed:false,Votes:2 }] && tie.Blocs[0].Leader==1 && tie.Blocs[0].Regard(2)==-1,
            "탄핵 동수 부결과 발의자 신뢰 하락");
        var elected=MarchLedger.Restore(start.Purge(1,2,impeach,seats,(_,to)=>to==2 ? 1 : 0).Pack());
        Check(elected.Purges is [{ Passed:true,Votes:3,Successor:3 }] && elected.Blocs[0] is { Leader:3,Board:null } &&
            elected.Blocs[0].Regard(1)==-2 && elected.Treaties!.Length==0 &&
            !elected.PurgeOptions(1,3,seats).Any(),"탄핵 가결과 새 수장 선출 및 교섭 정리");
        var exposed=start with { Insiders=[new(100,1,1,5,3,Betrayal.Caught)] };
        PurgeMotion petition=new(1,PurgeAction.Petition,3);
        PurgeMotion expel=new(1,PurgeAction.Expel,3);
        seats[7]=new(1,1){Temperament=0x10f};
        Check(exposed.Purge(1,1,petition,seats,(_,_)=>0).Purges is [{ Passed:false }],"의리 높은 군주는 친분 동률에서 박탈 기각");
        seats[7]=new(1,1){Temperament=0x1f0};
        Check(exposed.Purge(1,1,petition,seats,(_,to)=>to==3 ? 1 : 0).Purges is [{ Passed:true }],"야망 높은 군주의 박탈 채택");
        seats[7]=new(1,1);
        seats[2]=new(1,7){Temperament=0x10f};
        seats[4]=new(1,7){Temperament=0x1f0};
        var discontent=start with { Blocs=[own.ShiftTrust(3,-2,100),peer] };
        var reaction=MarchLedger.Restore(discontent.Purge(1,1,expel,seats,(id,to)=>id==4 && to==1 ? 1 : 0).Pack());
        Check(reaction.Blocs[0].Regard(2)==-1 && reaction.Blocs[0].Regard(4)==1 && reaction.Exiled(1,3) &&
            exposed.Purge(1,1,expel,seats,(_,_)=>0).Blocs[0].Regard(2)==0,"추방 명령 보존과 동료별 반응 및 내통 증거 예외");
        seats[2]=seats[4]=new(1,7);
        Check(start.Purge(1,1,petition,seats,(_,_)=>0)==start && start.Purge(1,1,expel,seats,(_,_)=>0)==start &&
            exposed.Purge(1,2,expel,seats,(_,_)=>0)==exposed,"증거와 수장 권한 없이 숙청 금지");
        var denied=exposed.Purge(1,1,petition,seats,(_,to)=>to==3 ? 2 : 0);
        var accepted=MarchLedger.Restore(exposed.Purge(1,1,petition,seats,(_,_)=>0).Pack());
        ushort ElectAfterDeparture(MarchLedger book)=>book.MoveMember(1,1,1,0,seats,(_,_)=>0,0,0,out _).Blocs[0].Leader;
        Check(denied.Purges is [{ Passed:false }] && ElectAfterDeparture(denied)==3 &&
            accepted.Purges is [{ Passed:true }] && ElectAfterDeparture(accepted)==2 &&
            ElectAfterDeparture(accepted with { Council=106 })==3 && seats[3].OfficeGrade==4,"건의 기각과 채택 및 관직 가점 회복");
        var expelled=MarchLedger.Restore(exposed.Purge(1,1,expel,seats,(_,_)=>0).Pack());
        Check(expelled.Blocs[0].Board!.Seats[0]==0 && !expelled.Blocs[0].Members.Contains((ushort)3) &&
            !expelled.CanInvite(1,3) && expelled.CanInvite(5,3) &&
            expelled.MoveMember(1,3,3,1,seats,(_,_)=>0,0,0,out _)==expelled &&
            (expelled with { Council=106 }).CanInvite(1,3),"추방자의 공석과 복귀 제한 및 타 일파 영입");
        var pair=exposed with { Blocs=[own with { Members=[1,3] },peer] };
        var dissolved=pair.Purge(1,1,expel,seats,(_,_)=>0);
        Check(dissolved.Blocs is [{ Leader:5 }] && dissolved.Treaties!.Length==0,"두 명인 일파의 추방 후 해산");
    }

    static void TestCounterintelligence()
    {
        var seats=Enumerable.Range(1,7).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        MarchBloc own=new(1,MarchDemand.Advance,1,1,[1,2,3,4]);
        MarchBloc rival=new(1,MarchDemand.Guard,1,5,[5,6,7]);
        own=own.ShiftTrust(2,-2,100);
        MarchLedger book=new(100,[],[own,rival],Treaties:[new(1,1,5,-2)]);
        MarchLedger Review(MarchLedger ledger,ushort hero=1)=>ledger.ReviewInsiders(hero,seats,(_,_)=>0);
        MarchLedger Attack(MarchLedger ledger,int roll)=>ledger.Operate(1,5,1,Embassy.Divide,(_,_)=>80,roll);
        int Attempts(sbyte good) => Enumerable.Range(0,6).Count(n =>
            (book with { Council=100+n*3 }).ReviewInsiders(1,seats,(_,_)=>0,
                id=>new Profile(3,id==2 ? good : (sbyte)0,0)).Insiders!=null);
        Check(new CouncilSeat(1,7){Temperament=0x100} is { Ambition:0,Honor:0 } &&
            default(CouncilSeat) is { Ambition:8,Honor:8 },"원작 영점과 미조회 구분");
        seats[2]=new(1,7){Temperament=0x1f0};
        Check(Attempts(0)==4 && Attempts(40)==3,"높은 야망과 낮은 의리의 내통 증가 및 선행 보정");
        seats[2]=new(1,7){Temperament=0x10f};
        Check(Attempts(0)==0 && Attempts(-40)==1,"낮은 야망과 높은 의리의 내통 억제 및 악행 보정");
        seats[2]=new(1,7){Temperament=0x1ff};
        var large=own with { Members=[1,2,3,4,5] };
        Check(Attempts(0)==2 && large.Govern(100,new Profile(0,-10,0),(_,_)=>80,_=>true,false,true,seats[2]).Board?.Policy==Direction.Advance,
            "야망과 의리가 모두 높으면 내통은 중립이고 공작보다 진출을 선호");
        seats[2]=new(1,7){Temperament=0x188};
        Check(Attempts(40)==1 && Attempts(39)==2 && Attempts(-39)==2 && Attempts(-40)==3,
            "불만 장수의 선악별 내통 횟수와 경계");
        var leak=MarchLedger.Restore(Review(book).Pack());
        Check(leak.Insiders is [{ Officer:2,Result:Betrayal.Leak }] && Review(leak).Insiders!.Length==1 &&
            Review(book,2).Insiders==null,"불만 장수의 내통 저장과 중복 및 주인공 제외");
        Check(Attack(leak,70).Operations![0].Success && !Attack(book,70).Operations![0].Success &&
            !Attack(leak with { Council=106 },70).Operations![0].Success,"유출 정보로 두 계절 동안 공작 성공률 상승");
        var guard=own with { Board=new(1,[4,0,0,0],Jobs:[new(Duty.Unity,95),null,null,null]) };
        var defended=book with { Blocs=[guard,rival] };
        var capture=MarchLedger.Restore(Review(defended).Pack());
        Check(capture.Insiders is [{ Officer:2,Result:Betrayal.Caught }] && capture.Relation(1,1,5).Trust==-3 &&
            capture.HasEvidence(1,1,5) && !capture.HasEvidence(1,1,0) && !capture.HasEvidence(1,5,1) &&
            !(capture with { Council=112 }).HasEvidence(1,1,5),"내통자 색출과 자객 배후 단서의 대상 및 기한");
        var detected=Attack(defended,40);
        Check(detected.Operations is [{ Success:true,Detected:true,Traced:false }] &&
            detected.Blocs[0].Regard(2)==-3 && detected.Relation(1,1,5).Trust==-3,"침투 감지 시 실제 피해 반영");
        var blocked=Attack(defended,50);
        Check(blocked.Operations is [{ Success:false,Traced:false }] && blocked.Blocs[0].Regard(2)==-2 &&
            Attack(book,50).Operations![0].Success,"방첩 차단 시 피해 없음");
        var trace=MarchLedger.Restore(Attack(defended,60).Pack());
        Check(trace.Operations is [{ Traced:true }] && trace.HasEvidence(1,1,5),"역추적 기록 복원");
        var lost=own.ShiftTrust(2,-1,100) with { Board=new(1,[2,0,0,0]) };
        var escape=MarchLedger.Restore(Review(book with { Blocs=[lost,rival] }).Pack());
        Check(escape.Insiders is [{ Result:Betrayal.Escape }] && !escape.Blocs[0].Members.Contains((ushort)2) &&
            escape.Blocs[0].Board!.Seats[0]==0 && escape.Blocs[0].Regard(2)==0,"기밀 유출 후 이탈과 직책 정리");
    }

    static void TestBoardPolitics()
    {
        var seats=Enumerable.Range(1,8).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        int Skill(ushort id,int slot) => id switch { 2=>85,3=>60,4=>95,5=>90,_=>70 };
        MarchBloc a=new(1,MarchDemand.Advance,1,1,[1,2,3,4]);
        MarchBloc b=new(1,MarchDemand.Guard,1,5,[5,6,7]);
        MarchLedger start=new(100,[],[a,b]);
        var network=start with { Blocs=[a,b with { Board=new(5,[6,0,0,0]) }] };
        var bribed=MarchLedger.Restore(network.Operate(1,1,5,Embassy.Bribe,Skill,0).Pack());
        Check(bribed.Blocs[1].Regard(6)==-2 && network.Blocs[1].Regard(6)==0 &&
            bribed.Operations is [{ Member:6,Success:true }],"매수 성공과 저장 복원");
        Check(bribed.Operate(1,1,5,Embassy.Divide,Skill,0)==bribed &&
            start.Operate(1,1,5,Embassy.Bribe,Skill,0)==start,"공작 중복과 공석 제외");
        var leaked=network.Operate(1,1,5,Embassy.Leak,Skill,0);
        Check(leaked.Operations is [{ Member:0,Success:true }] && leaked.Blocs==network.Blocs,"정보 유출은 장수 신뢰 유지");
        var divided=network.Operate(1,1,5,Embassy.Divide,Skill,0);
        Check(divided.Blocs[1].Regard(6)==-1,"이간에 따른 개인 신뢰 하락");
        var caught=network.Operate(1,1,5,Embassy.Divide,Skill,99);
        Check(caught.Relation(1,1,5).Trust==-2 && caught.Blocs[1].Regard(6)==0,"발각 시 관계 악화");
        var pactBook=network.RecordAccord(new(1,1,5,2,true));
        Check(pactBook.Operate(1,1,5,Embassy.Leak,Skill,0)==pactBook,"연대 일파에 대한 공작 금지");
        CouncilSilence grievance=new(1,1,100,5,6,2,new(){[6]=-3,[2]=-1},Reprisals:3);
        int vengeful=ReprisalMotive.Score(new(1,7){Temperament=0x1f0},-40);
        int merciful=ReprisalMotive.Score(new(1,7){Temperament=0x10f},40);
        Check(vengeful==3 && merciful==-3 && ReprisalMotive.Score(new(1,7){Temperament=0x1ff},39)==0 &&
            ReprisalMotive.Score(default,-39)==0,"사주 성향의 야망·의리 상쇄와 선악 경계");
        var raidBook=caught with { Silence=grievance };
        for (int intent=-3;intent<=3;intent++)
        {
            int attempts=Enumerable.Range(0,100).Count(n=>raidBook.ScheduleRaid(n,new(intent,intent),_=>0,out _).Silence!.RaidRoll!=null);
            Check(attempts==(intent switch { -3=>0,-2=>1,-1=>3,_=>5 }),$"사주 성향 {intent}의 자객 파견 분포");
        }
        var complaint=raidBook with { Silence=grievance with { Pending=true,Reprisals=2 } };
        var anger=complaint.ResolveSilence(SilenceReply.Refuse,MarchDebate.None,0,new(merciful,vengeful));
        Check(anger.Silence!.Trust[6]==-2 && anger.Silence.Trust[2]==-2 &&
            anger.ScheduleRaid(4,new(merciful,vengeful),_=>0,out int odds).Silence is { Sponsor:2,Patron:0 } && odds==5,
            "거절 후 원한 완화와 심화에 따라 사주자 교체");
        Check((raidBook with { Silence=grievance with { LastRaid=89 } }).ScheduleRaid(0,new(3,3),_=>3,out _).Silence!.RaidRoll==null &&
            (raidBook with { Silence=grievance with { Reprisals=2 } }).ScheduleRaid(0,new(3,3),_=>3,out _).Silence!.RaidRoll==null,
            "최대 보복 성향도 재습격 제한과 보복 단계를 넘지 못함");
        var unsupported=MarchLedger.Restore(raidBook.ScheduleRaid(4,new(vengeful,0),_=>merciful,out _).Pack());
        Check(unsupported.Silence is { Sponsor:6,Patron:0,RaidRoll:4 } &&
            unsupported.ScheduleRaid(0,new(0,3),_=>3,out _)==unsupported,"수장의 지원 거부 후 개인 사주 저장 및 재추첨 금지");
        Check(raidBook.ScheduleRaid(4,new(vengeful,0),id=>id==5 ? vengeful : merciful,out _).Silence?.Patron==5 &&
            raidBook.RecordAccord(new(1,1,5,1,true)).ScheduleRaid(0,new(3,0),_=>3,out _).Silence?.Patron==0 &&
            raidBook.RecordAccord(new(1,1,5,-2,Promise:Embassy.March)).ScheduleRaid(0,new(3,0),_=>3,out _).Silence?.Patron==0,
            "수장 성향에 따른 자금 지원과 연대·약속 보호");
        var legacy=network with { Silence=grievance with { Reprisals=2,RaidRoll=39,Sponsor=6 } };
        Check(MarchLedger.Restore(legacy.Pack()).Silence?.RaidRoll==39,"구판에서 확정한 자객 예약 보존");
        Check(Enumerable.Range(0,256).All(n=>CouncilSilence.AssassinStrength(n)==(n<81 ? 81 : n>95 ? 95 : n)),
            "주인공의 기본 무력에 따른 자객 무력 하한과 상한");
        for (int stage=1;stage<=3;stage++)
        {
            var trial=network with { Silence=grievance with { Reprisals=stage } };
            Check(Enumerable.Range(0,100).Count(n=>trial.ScheduleRaid(n).Silence!.RaidRoll.HasValue)==(stage==3 ? 5 : 0),
                $"보복 {stage}단계의 자객 예약 분포");
        }
        var privateRaid=(network with { Silence=grievance }).ScheduleRaid(3);
        Check(privateRaid.Silence is { Sponsor:6,Patron:0 },"중립 일파에 개인 원한 전가 금지");
        var funded=MarchLedger.Restore((caught with { Silence=grievance }).ScheduleRaid(3).Pack());
        Check(funded.Silence is { Sponsor:6,Patron:5,RaidRoll:3 },"적대 일파의 사주 저장 복원");
        var consumed=funded.ScheduleRaid(null);
        RaidInquiry evidence=new(100,1,1,6,5,70,5,InquiryResult.Exposed);
        var exposed=consumed.ResolveInquiry(evidence);
        Check(exposed.Relation(1,1,5).Trust==-3 && exposed.Silence is { Reprisals:2,RaidRoll:null } &&
            MarchLedger.Restore(exposed.Pack()).Inquiry==evidence && exposed.ResolveInquiry(evidence)==exposed,
            "배후 폭로와 중복 처리 방지");
        var pardoned=consumed.ResolveInquiry(evidence with { Result=InquiryResult.Pardoned });
        Check(pardoned.Relation(1,1,5).Trust==-1 && pardoned.Silence!.Trust[6]==0,"용서로 관계 회복");
        var unsolved=consumed.ResolveInquiry(evidence with { Result=InquiryResult.Unsolved,Roll=70 });
        Check(unsolved.Silence==consumed.Silence && unsolved.Treaties==consumed.Treaties,"추적 실패 시 관계 유지");
        var auto=(start with { Council=103 }).RunFactionPolitics(start,1,seats,(_,_)=>-1,Skill,_=>new Profile(3,0,0));
        Check(auto.Blocs[0].Board==null && auto.Blocs[1].Board is { Policy:Direction.Advance,Seats:[6,7,0,0] } &&
            auto.Blocs[1].Working(Duty.March),"다른 일파의 꿈과 직책에 따른 자율 운영");
        var guardAuto=(auto with { Council=106 }).RunFactionPolitics(auto,1,seats,(_,_)=>-1,Skill,_=>new Profile(7,0,0));
        Check(guardAuto.Blocs[1].Board?.Policy==Direction.Guard && guardAuto.Blocs[1].Working(Duty.Military),
            "다른 일파의 정책 전환과 군사 업무 변경");
        var entrusted=start.Appoint(1,0,2,Skill,seats).Direct(1,1,1,Direction.Intrigue,Duty.Auto,-1,0).Direct(1,1,2,Direction.Free,Duty.Disrupt,0,85);
        var keptOrders=(entrusted with { Council=103 }).RunFactionPolitics(entrusted,1,seats,(_,_)=>-1,Skill);
        Check(keptOrders.Blocs[0].Board?.Policy==Direction.Intrigue && keptOrders.Blocs[0].Working(Duty.Disrupt),
            "자율 운영 중 주인공의 정책과 업무 유지");
        var refused=start.Talk(1,1,5,Embassy.Alliance,0,out _);
        Check(refused.Relation(1,5,1).Result==AccordEvent.Rejected &&
            refused.Talk(1,1,5,Embassy.Conciliate,0,out _)==refused,"교섭 거절 후 중복 방지");
        Check(start.Talk(2,1,5,Embassy.Conciliate,1,out _)==start &&
            start.Talk(1,1,1,Embassy.Conciliate,1,out _)==start,"다른 세력과 자기 일파 교섭 차단");
        var friendly=start.Talk(1,1,5,Embassy.Conciliate,0,out _);
        CouncilSeat faithful=new(1,7){Temperament=0x10f}, ambitious=new(1,7){Temperament=0x1f0};
        var talks=friendly with { Council=103 };
        Check(talks.Talk(1,1,5,Embassy.Alliance,0,out _,faithful).Relation(1,1,5).Allied &&
            !talks.Talk(1,1,5,Embassy.Alliance,1,out _,ambitious).Relation(1,1,5).Allied,"교섭 상대 수장의 성향별 연대 수락");
        var allied=(friendly with { Council=103 }).Talk(1,1,5,Embassy.Alliance,1,out _);
        var summit=entrusted with { Council=109,DiscussionDate=109,
            Blocs=[entrusted.Blocs[0] with { Members=[1,2] },b with { Members=[5,6] },
                new MarchBloc(1,MarchDemand.Advance,1,3,[3,4,7,8])] };
        summit=summit.Measure(seats).RecordAccord(new(1,1,5,2,true,LastTalk:103));
        var offer=summit.SeekMeeting(1,1,[5],(_,_)=>0,_=>null);
        var hesitant=summit.RecordAccord(new(1,1,5,0));
        Check(hesitant.SeekMeeting(1,1,[5],(_,_)=>0,_=>null,_=>ambitious)!=null &&
            hesitant.SeekMeeting(1,1,[5],(_,_)=>0,_=>null,_=>faithful)==null,"밀담 제안자의 야망과 의리에 따른 공동 견제 제의");
        Check(offer==new SecretMeeting(5,3) && summit.SeekMeeting(1,1,[],(_,_)=>0,_=>null)==null &&
            summit.SeekMeeting(1,2,[5],(_,_)=>1,_=>null)==null,"밀담은 자리에 있는 상대 수장과 주인공 수장만");
        Check(summit.SeekMeeting(1,1,[5],(_,_)=>2,id=>new Profile(0,(sbyte)(id==1 ? 50 : -50),0))==null &&
            summit.RecordAccord(new(1,3,5,1,true)).SeekMeeting(1,1,[5],(_,_)=>1,_=>null)==null,
            "영혼 성향 충돌과 연대 상대 견제 금지");
        var resisted=MarchLedger.Restore(summit.AnswerMeeting(1,1,offer!,MeetingReply.Resist).Pack());
        Check(resisted.Mandate(resisted.Blocs[1],CouncilKind.March,3)==-1 &&
            resisted.Relation(1,1,3).Trust==-2 && resisted.Relation(1,1,5).Allied &&
            resisted.AnswerMeeting(1,1,offer!,MeetingReply.Inform)==resisted &&
            (resisted with { Council=112 }).SeekMeeting(1,1,[5],(_,_)=>1,_=>null)==null,
            "공동 견제 찬반 보정과 밀담 중복 방지");
        var informed=summit.AnswerMeeting(1,1,offer!,MeetingReply.Inform);
        Check(!informed.Relation(1,1,5).Allied && informed.Relation(1,1,3).Trust==2 &&
            informed.Relation(1,3,5).Trust==-2,"밀고로 제안자와 결별하고 상대에게 신뢰 획득");
        var declined=summit.AnswerMeeting(1,1,offer!,MeetingReply.Decline);
        Check(declined.Relation(1,1,5) is { Allied:true,Trust:2 } && declined.Treaties!.Length==1,
            "밀담 거절 시 기존 관계 유지");
        var union=MarchLedger.Restore(summit.RecordAccord(new(1,3,5,-1))
            .Unite(1,1,5,seats,(_,_)=>0,_=>null,out _).Pack());
        Check(union.Blocs.Length==2 && union.Blocs[0].Members is [1,2,5,6] &&
            union.Blocs[0].Board!.Seats[0]==2 && union.Blocs[0].Working(Duty.Disrupt) &&
            union.Treaties!.Length==0 && union.ResetAt!.ContainsKey(6) && union.DiscussionDate==109,
            "통합 후 자문회와 업무 유지, 종전 조약 정리, 저장 복원");
        var obligated=summit.RecordAccord(new(1,3,5,1,Promise:Embassy.March));
        Check(obligated.Unite(1,1,5,seats,(_,_)=>3,_=>null,out _)==obligated &&
            start.Unite(1,1,5,seats,(_,_)=>3,_=>null,out _)==start &&
            summit.Unite(1,1,5,seats,(_,_)=>-1,_=>null,out _).Relation(1,1,5).Result==AccordEvent.Rejected,
            "이행할 약속, 연대 부족, 상호 반감에 따른 통합 차단");
        Check(allied.Relation(1,1,5).Allied && allied.Mandate(b,CouncilKind.March,1)==1 &&
            allied.Mandate(b,CouncilKind.March,5)==0,"연대 수장 안건만 가산");
        var pact=MarchLedger.Restore((allied with { Council=106 }).Talk(1,1,5,Embassy.Develop,0,out _).Pack());
        Check(pact.Relation(1,5,1).Promise==Embassy.Develop && pact.Mandate(b,CouncilKind.Technology,7)==1 &&
            pact.Mandate(b,CouncilKind.March,7)==0,"기술 개발 지지 약속 저장과 안건 한정");
        var decision=new MarchIssue(106,106,1,1,0,1,0,0,[
            new(1,1,MarchDemand.Advance,MarchReason.Proposal),new(5,1,MarchDemand.Advance,MarchReason.Trust)],
            Proceeded:true,Kind:CouncilKind.Technology);
        Check(pact.HonorPromises(decision with { Proceeded=null })==pact &&
            pact.HonorPromises(decision with { Votes=[decision.Votes[0]] })==pact,"보류와 미참여는 위반에서 제외");
        var fulfilled=pact.HonorPromises(decision);
        Check(fulfilled.Relation(1,1,5) is { Trust:2,Promise:null,Result:AccordEvent.Kept } &&
            fulfilled.HonorPromises(decision)==fulfilled,"약속 이행은 한 번만 반영");
        var breach=pact.HonorPromises(decision with { Votes=[decision.Votes[0],decision.Votes[1] with { Side=-1 }] });
        Check(breach.Relation(1,1,5) is { Trust:-1,Allied:false,Promise:null,Result:AccordEvent.Broken } &&
            pact.Talk(1,1,5,Embassy.Renounce,0,out _).Relation(1,1,5).Trust==-1,"약속 위반과 자발적 파기");
        Check(pact.Mandate(b,CouncilKind.Technology,7,faithful)==2 && pact.Mandate(b,CouncilKind.Technology,7,ambitious)==0 &&
            pact.Mandate(b,CouncilKind.March,7,faithful)==0,"약속한 안건에만 장수별 지지 가중치 적용");
        Check((pact with { Council=109 }).ReviewAccords(1,(_,_)=>0,seats).Relation(1,1,5).Result==AccordEvent.Expired &&
            (pact with { Blocs=[a] }).PruneAccords().Treaties?.Length==0,"기한 만료와 해산 정리");
        var stolen=allied.MoveMember(1,1,6,1,seats,(_,leader)=>leader==1?3:0,0,90,out _);
        Check(stolen.Relation(1,1,5) is { Allied:false,Result:AccordEvent.Poached,Trust:-2 } &&
            stolen.Mandate(b,CouncilKind.March,1)==-1,"연대 일파 인재 포섭과 적대 전환");
        var same=(friendly with { Council=109,Issues=[decision] }).ReviewAccords(8,(_,_)=>1,seats);
        Check(same.Relation(1,1,5).Allied && !(friendly with { Council=109,Issues=[decision] })
            .ReviewAccords(1,(_,_)=>1,seats).Relation(1,1,5).Allied,"자율 연대 및 주인공 동의 보존");
        var opposite=allied with { Council=109,Issues=[decision with { Votes=[decision.Votes[0],decision.Votes[1] with { Side=-1 }] }] };
        var chiefs=new Dictionary<ushort,CouncilSeat>{[1]=faithful,[5]=ambitious};
        Check(!(friendly with { Council=109,Issues=[decision] }).ReviewAccords(8,(_,_)=>1,chiefs).Relation(1,1,5).Allied &&
            opposite.ReviewAccords(8,(_,_)=>1,chiefs).Relation(1,1,5).Result==AccordEvent.Leave &&
            opposite.ReviewAccords(1,(_,_)=>1,chiefs).Relation(1,1,5).Allied,"자율 연대 거부와 의견 충돌 시 결별 및 주인공 선택 보존");
        var coalition=new JointCouncil([a,b with { Demand=MarchDemand.Advance }],[]);
        Check(coalition.Decide(103,1,8,7,JointAction.Observe,MarchDebate.None).Proceeded==null &&
            (coalition with { Treaties=allied.Treaties! }).Decide(103,1,8,7,JointAction.Observe,MarchDebate.None).Proceeded==true,
            "연대 공동 건의에 지지 한 점 반영");
        var first=start.Appoint(1,0,2,Skill,seats);
        Check(first.Blocs[0].Regard(2)==1 && first.Blocs[0].Satisfaction==1,"임명 신뢰와 만족도");
        var dismissed=first.Appoint(1,0,0,Skill,seats);
        Check(dismissed.Blocs[0].Regard(2)==-2 && dismissed.Blocs[0].Satisfaction==-1,"해임 불만");
        Check(FactionScreen.TrustDetail(first.Blocs[0],2)=="만족  +1" &&
              FactionScreen.TrustDetail(dismissed.Blocs[0],2)=="불만  -2" &&
              FactionScreen.TrustDetail(a,3)=="보통  0","자문회와 일파 신뢰 표기");
        Check(FactionScreen.TrustDetail(a,1)=="해당 없음" && FactionScreen.TrustDetail(null,2)=="비공개",
              "수장 자신과 비공개 신뢰 구분");
        var petition=new JointCouncil([dismissed.Blocs[0]],[dismissed.Blocs[1]]);
        Check(petition.Decide(100,1,8,7,JointAction.Observe,MarchDebate.None).Proceeded==null,
            "항의 중인 장수가 공동 건의에서 빠져 동수 보류");
        var motionTrust=new MarchIssue(100,100,1,1,2,1,10,10,[
            new(1,1,MarchDemand.Advance,MarchReason.Proposal),
            new(2,1,MarchDemand.Advance,MarchReason.Trust),
            new(3,-1,MarchDemand.Guard,MarchReason.Cautious),
            new(4,0,MarchDemand.None,MarchReason.None)],Proceeded:true);
        var trusted=start.Add(motionTrust,hero:1);
        Check(trusted.Blocs[0].Regard(2)==1 && trusted.Blocs[0].Regard(3)==-1 &&
            trusted.Blocs[0].Regard(4)==0 && trusted.Blocs[0].Regard(1)==0 && trusted.Blocs[0].BoardMood==0,
            "수장 출진 찬반과 유보 구분, 인사 만족도 분리");
        var again=MarchLedger.Restore(trusted.Pack()).Add(motionTrust with { Kind=CouncilKind.Scheme },hero:1);
        Check(again.Blocs[0].Regard(2)==1 && again.Blocs[0].Regard(3)==-1 &&
            again.Add(motionTrust,hero:1)==again,"같은 평정 안건 합산 및 저장 후 중복 방지");
        var withdrawn=start.Add(motionTrust with { Proceeded=false },hero:1);
        var forced=motionTrust with { Choice=MarchOverride.Force,Penalty=1,
            Votes=[motionTrust.Votes[0],motionTrust.Votes[1] with { First=MarchReason.Approval }] };
        var revised=MarchLedger.Restore(withdrawn.Pack()).Add(forced,hero:1);
        Check(revised.Blocs[0].Regard(2)==0 && revised.Blocs[0].Regard(3)==0 &&
            revised.Add(forced,hero:1)==revised,"강행 시 승인으로 바뀌거나 빠진 장수의 이전 표 취소");
        var retained=again.Add(forced,hero:1).Blocs[0];
        Check(retained.Internal!.Opinions[2].Net==1 && retained.Internal.Opinions[3].Net==-1,
            "강행으로 출진 표를 취소해도 같은 평정의 계략 표는 유지");
        var balanced=trusted.Add(motionTrust with { Kind=CouncilKind.Technology,Proceeded=false },hero:1);
        Check(balanced.Blocs[0].Regard(2)==0 && balanced.Blocs[0].Regard(3)==0,"철회 시 반대 의견 수용");
        var lasting=again.Add(motionTrust with { Date=103,Council=103 },hero:1)
            .Add(motionTrust with { Date=106,Council=106 },hero:1);
        Check(lasting.Blocs[0].Regard(2)==3 && lasting.Blocs[0].Regard(3)==-3 &&
            lasting.BoardSpeaker(1,[3],Skill).Id==0,"연속 찬반 누적과 인사 항의 분리");
        var inactive=lasting.Blocs[0].Internal!.Opinions[3];
        Check(inactive.Age(117)?.Trust==-3 && inactive.Age(118)?.Trust==-2 && inactive.Age(130)?.Trust==-1 &&
            inactive.Age(142)==null,"일 년간 유지 후 한 단계씩 완화");
        Check(start.Add(motionTrust with { Proceeded=null },hero:1).Blocs[0].Regard(2)==0 &&
            start.Add(motionTrust,hero:2).Blocs[0].Regard(2)==0,"미결정과 다른 수장의 안건 제외");
        var guard=first.Direct(1,1,1,Direction.Guard,Duty.Auto,-1,0);
        var research=guard.Direct(1,1,2,Direction.Free,Duty.Research,0,85);
        var orders=MarchLedger.Restore(research.Pack());
        var directed=orders.Blocs[0];
        Check(directed.OrderBias(CouncilKind.March)==-2 && directed.OrderBias(CouncilKind.Conscription)==2 &&
            directed.OrderBias(CouncilKind.Technology)==0 && first.Blocs[0].OrderBias(CouncilKind.March)==0,
            "수비 우선과 정책 연구 저장, 이전 장부 불변");
        Check(guard.Direct(1,1,3,Direction.Free,Duty.Research,0,85)==guard &&
            guard.Direct(1,1,2,Direction.Free,Duty.Scout,0,85)==guard &&
            guard.Direct(1,2,1,Direction.Advance,Duty.Auto,-1,0)==guard &&
            guard.Direct(3,1,3,Direction.Advance,Duty.Auto,-1,0)==guard,"담당자·직책·세력·수장 권한 일치");
        Check(!guard.Direct(1,1,2,Direction.Free,Duty.Research,0,69).Blocs[0].Working(Duty.Research) &&
            !research.Direct(1,1,2,Direction.Free,Duty.Auto,0,85).Blocs[0].Working(Duty.Research),
            "역량 미달과 업무 해제");
        Check(orders.Appoint(1,0,4,Skill,seats).Blocs[0].OrderBias(CouncilKind.March)==-1 &&
            orders.Appoint(1,0,0,Skill,seats).Blocs[0].Board!.Jobs![0]==null &&
            AdvisoryBoard.Reconcile(directed with { Leader=4 }).OrderBias(CouncilKind.March)==0,
            "해임과 교체는 업무만 해제, 수장 변경은 정책도 해제");
        MarchBloc Job(Duty task)
        {
            int slot=Assignment.Slot(task);
            return start.Appoint(1,slot,2,Skill,seats).Direct(1,1,2,Direction.Free,task,slot,85).Blocs[0];
        }
        foreach (var duty in Enum.GetValues<Duty>().Skip(1))
        {
            var post=Job(duty);
            Check(post.Working(duty) && DutyStrip.For(post,Assignment.Slot(duty),2,85,100).Detail==
                FactionScreen.Tasks[(int)duty].Name,"직책별 전담 업무 표시 "+duty);
        }
        Check(Job(Duty.Military).OrderBias(CouncilKind.Technology)==1 &&
            Job(Duty.March).OrderBias(CouncilKind.March)==1,"군무 지시별 안건 분리");
        Check(Job(Duty.Invite).RecruitmentBonus(true)==1 && Job(Duty.Invite).RecruitmentBonus(false)==0 &&
            Job(Duty.Scout).RecruitmentBonus(false)==1 && Job(Duty.Scout).RecruitmentBonus(true)==0,
            "무소속 영입과 다른 일파 포섭 분리");
        Check((Job(Duty.Assist) with { Satisfaction=-3 }).CooperationRefusal(3)==25,"내정 협력 거부 완화");
        var plot=start.Direct(1,1,1,Direction.Intrigue,Duty.Auto,-1,0).Blocs[0];
        Check(CommandReview.Vote(CouncilKind.Discord,3,default,false,default,MarchDemand.None,0,false,false,false,
            order:plot.OrderBias(CouncilKind.Discord)) is { Side:1,First:MarchReason.Directive },"계략 정책 찬성 사유");
        var envoy=Job(Duty.Negotiate);
        Check(new JointCouncil([envoy,b],[]).Negotiate([new(envoy,[0,0,0,2],[0,0,0,75])],[2],1,5).AllyEnvoy==2,
            "교섭 업무의 연대 대표 역량 기준 완화");
        var motion=new JointCouncil([Job(Duty.Disrupt) with { Weight=3 }],[b with { Weight=3 }]);
        Check(motion.Decide(100,1,8,7,JointAction.Observe,MarchDebate.None).Proceeded==true,"반대파 공작의 공동 건의 효과");
        var posted=dismissed.Appoint(1,2,4,Skill,seats).Direct(1,1,4,Direction.Free,Duty.Reconcile,2,95);
        var healed=(posted with { Council=103 }).RunFactionPolitics(posted,1,seats,(_,_)=>-1,Skill);
        Check(healed.Blocs[0].Regard(2)==-1 && healed.RunFactionPolitics(healed,1,seats,(_,_)=>-1,Skill)==healed,
            "불만 해소 정기평정 한 번만 반영");
        var better=first.Appoint(1,0,4,Skill,seats);
        Check(better.Blocs[0].Regard(2)==-1,"역량이 높은 후임에 승복");
        var worse=MarchLedger.Restore(first.Appoint(1,0,3,Skill,seats).Pack());
        Check(worse.Blocs[0].Regard(2)==-3 && worse.BoardSpeaker(1,[2],Skill)==(2,0,false),"낮은 역량 후임과 항의 저장");
        List<AdvisorReport> audit = [];
        new CouncilAdvisors(worse.Blocs[0],[0,2,0,0],[0,90,0,0]).Persuade(CouncilKind.March,[],1,audit);
        Check(audit.Last().Skipped=="신뢰도 -2 이하" && audit.Last().Trust==-3,"신뢰도 미달 사유와 실제 수치 기록");
        new CouncilAdvisors(better.Blocs[0],[0,2,0,0],[0,80,0,0],[null,7,null,null])
            .Persuade(CouncilKind.March,[],1,audit,8,_=>1);
        Check(audit.Last().Skipped=="서신 신뢰도 0 미만","서신 신뢰도 -1은 설득 불가");
        Check(worse.BoardSpeaker(1,[4],Skill).Id==0,"다른 도시에 있는 항의자 제외");
        Check(worse.RespondToBoard(1,2,0,true,seats).Blocs[0].Regard(2)==0,"설전으로 불만 해소");
        var ignored=dismissed.RespondToBoard(1,2,0,false,seats);
        Check(ignored.Blocs[0].Regard(2)==-3 && ignored.BoardSpeaker(1,[2],Skill).Id==0,"항의 일축과 재항의 방지");
        Check((first with { Council=106 }).BoardSpeaker(1,[2,3,4],Skill)==(4,1,true),"두 계절 공석에 능력자 지원");
        var hired=start.MoveMember(1,1,6,1,seats,(_,leader)=>leader==1?3:0,0,90,out _)
            .Appoint(1,0,6,Skill,seats);
        Check(hired.Blocs[0].Regard(2)<0 && hired.Blocs[0].Regard(3)==0,"포섭 인재 우대에 기존 적임자만 반발");
        var raid=(worse with { Council=103 }).RunFactionPolitics(worse,1,seats,(_,_)=>0,Skill);
        Check(raid.Blocs[1].Members.Contains((ushort)2) && !raid.Blocs[0].Members.Contains((ushort)2) &&
            raid.Blocs[0].Regard(2)==0,"경쟁 수장이 불만 장수 포섭");
        var raided=(first with { Council=103 }).RunFactionPolitics(first,1,seats,
            (id,leader)=>id==2 && leader==5 ? 3 : 0,Skill);
        Check(raided.Blocs[1].Members.Contains((ushort)2) && raided.Blocs[0].Board!.Seats[0]==0,
            "경쟁 파벌이 자문위원을 포섭하면 이전 직책 해제");
        var invited=(start with { Council=103 }).RunFactionPolitics(start,1,seats,
            (id,leader)=>id==8 && leader==5 ? 2 : 0,Skill);
        Check(invited.Blocs[1].Members.Contains((ushort)8) &&
            ReferenceEquals(invited,invited.RunFactionPolitics(invited,1,seats,(_,_)=>3,Skill)),"자동 영입과 같은 평정 중복 방지");
        var crisis=worse.Appoint(1,1,4,Skill,seats).Appoint(1,1,0,Skill,seats);
        var challenge=(crisis with { Council=103 }).ReviewLeaders(crisis,seats,1,(_,_)=>0);
        var party=challenge.Blocs[0];
        Check(party.Contest?.CanSplit(party)==true,"불만 장수 연대로 수장 교체 요구");
        var split=MarchLedger.Restore(challenge.ResolveLeadership(party,LeadershipResult.Split,seats).Pack());
        Check(split.Blocs.Length==3 && split.Blocs[1].Members is [2,4] &&
            split.Blocs[1].Internal==null && split.Blocs[0].Regard(2)==0,"독립 파벌과 이전 수장 불만 분리");
        Check(challenge.ResolveLeadership(party,LeadershipResult.Stay,seats).Blocs[0].Regard(2)==-1,
            "수장 승복 뒤 같은 갈등 반복 방지");
        Check(MarchLedger.Restore(challenge.Pack()).Blocs[0].Contest is { Revolt:true,Candidate:2 },
            "수장 교체 요구 저장 복원");
        Check(party.Reporter(_=>true)==3 && party.Reporter(_=>false)==0,"동조자를 제외한 보고자 선정");
        var seated=party with { Board=new AdvisoryBoard(1,[2,0,0,0]) };
        var majority=party with { Contest=party.Contest! with { Followers=[2,3,4] } };
        var voted=party with { Internal=new BoardPolitics(1,new() { [2]=inactive },[0,0,0,0]) };
        MarchBloc[] scenes=[party,seated,majority,voted,party with { Internal=null }];
        Check(scenes.Select(DissentScenes.Title).Distinct().Count()==5,"수장 교체 요구 도입 다섯 갈래");
        foreach (var scene in scenes)
        {
            var lines=DissentScenes.Opening(scene,0,id=>id.ToString(),_=>true);
            Check(lines.Length is >=2 and <=10 && lines.All(l=>l.Speaker is 1 or 2 && l.Text.Length>0),
                "보고자 없는 대면 "+DissentScenes.Title(scene));
        }
        Check(party.Persuasion(75,1)-party.Persuasion(75,-1)==20,"수장과의 관계에 따른 회유 보정");
        var peace=DissentPlan.Decide(party,DissentAction.Persuade,75);
        var settledBook=challenge.AnswerDissent(party,peace,seats,Skill);
        Check(settledBook.Blocs[0].Contest==null && settledBook.Blocs[0].Regard(2)==0 &&
            settledBook.Blocs[0].Regard(4)==0 && ReferenceEquals(settledBook,settledBook.AnswerDissent(party,peace,seats,Skill)),
            "회유 성공과 지난 사건 재적용 차단");
        Check(DissentPlan.Decide(party,DissentAction.Persuade,74).Outcome==DissentOutcome.Divided &&
            DissentPlan.Decide(majority,DissentAction.Observe).Outcome==DissentOutcome.Transferred,
            "회유 실패 시 분열과 과반 추대 구분");
        foreach (var duel in new[]{MarchDebate.Won,MarchDebate.Lost,MarchDebate.Draw,MarchDebate.Unavailable})
        {
            var verdict=DissentPlan.Decide(party,DissentAction.Debate,debate:duel);
            var resolved=MarchLedger.Restore(challenge.AnswerDissent(party,verdict,seats,Skill).Pack()).Blocs[0];
            Check(resolved.Contest==null && resolved.Leader==(duel==MarchDebate.Lost ? 2 : 1) &&
                resolved.Regard(2)==(duel==MarchDebate.Won ? -1 : duel==MarchDebate.Lost ? 0 : -3),
                "설전 후 수장과 신뢰 "+duel);
        }
        var staffed=challenge with { Blocs=[seated,b] };
        var removed=staffed.AnswerDissent(seated,DissentPlan.Decide(seated,DissentAction.Dismiss),seats,Skill);
        Check(removed.Blocs[0].Board!.Seats[0]==0 && removed.Blocs[0].Members.Contains((ushort)2),
            "직책 해임 후 일파 잔류");
        var expelled=MarchLedger.Restore(staffed.AnswerDissent(seated,DissentPlan.Decide(seated,DissentAction.Expel),seats,Skill).Pack());
        Check(!expelled.Blocs[0].Members.Contains((ushort)2) && expelled.Blocs[0].Regard(2)==0 &&
            expelled.Blocs[0].Board!.Seats[0]==0 && expelled.Approached!.Contains((ushort)2),"제명 후 공석과 재영입 제한");
    }

    static void TestCouncilSilence()
    {
        var seats=Enumerable.Range(1,8).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        MarchBloc a=new(1,MarchDemand.Advance,1,1,[1,2,3]);
        MarchBloc b=new(1,MarchDemand.Guard,1,4,[4,5]);
        MarchLedger initial=new(100,[],[a,b]);
        CouncilRow row=new(100,1,2,3,1,1,CouncilKind.Dispute,2,0);
        Profile? Read(ushort id)=>new Profile((byte)(id==3?8:3),0,0);
        var one=initial.ObserveSilence(row,7,Read);
        Check(one.Silence is { Count:1,Trust.Count:0 } && one.Blocs==initial.Blocs,"첫 방관 중립");
        Check(one.ObserveSilence(row,7,Read)==one &&
            one.ObserveSilence(row with { Date=103,Kind=CouncilKind.Petition },7,Read)==one,"중복 및 건의 제외");
        var second=row with { Date=103,Kind=CouncilKind.Discussion };
        var two=(one with { Council=103 }).ObserveSilence(second,7,Read);
        Check(two.SilenceTrust(1,1,2)==-2 && two.SilenceTrust(1,1,3)==1 &&
            two.SilenceTrust(2,1,2)==0 && two.SilenceTrust(1,4,2)==0,"방관 당사자별 평가");
        Check((one with { Blocs=[] }).ObserveSilence(second,7,Read).SilenceTrust(1,1,2)==-1,"일반 장수 방관");
        var third=row with { Date=106 };
        var three=(two with { Council=106 }).ObserveSilence(third,7,Read);
        Check(three.Blocs[0].Regard(2)==-1 && three.Blocs[1].Regard(5)==0 &&
            three.SilenceTrust(1,1,3)==-1 && three.PersuasionLoss(1,1,3)==5 &&
            three.PersuasionLoss(1,4,5)==0 && three.PersuasionLoss(1,4,1)==5,"일파 신뢰와 설득 저하");
        Check(two.ObserveSilence(third,3,Read).Blocs[0].Regard(2)==-2 &&
            two.ObserveSilence(third,1,Read).Blocs[1].Regard(5)==-1,"태수와 군주의 중재 책임");
        var four=(three with { Council=109 }).ObserveSilence(row with { Date=109 },7,Read);
        Check(initial.MoveMember(1,1,6,1,seats,(_,_)=>0,0,80,out _).Blocs[0].Members.Contains((ushort)6) &&
            !four.MoveMember(1,1,6,1,seats,(_,_)=>0,0,80,out _).Blocs[0].Members.Contains((ushort)6),"반복 방관 영입 불이익");
        var active=four.ObserveSilence(row with { Date=112,Choice=1 },7,Read);
        Check(active.Silence==null && active.Blocs[0].Regard(2)==-2,"개입 시 연속 기록만 해제");
        var five=MarchLedger.Restore((four with { Council=112 }).ObserveSilence(row with { Date=112 },7,Read).Pack());
        Check(five.Silence is { Count:5,Pending:true } && five.SilenceTrust(1,1,2)==-3,"침묵의 대가 저장 복원");
        Check(five.ResolveSilence(SilenceReply.Mediate,MarchDebate.None,70).Silence==null &&
            five.ResolveSilence(SilenceReply.Mediate,MarchDebate.None,69).Silence?.Count==2 &&
            five.ResolveSilence(SilenceReply.Debate,MarchDebate.Won,0).Silence==null &&
            five.ResolveSilence(SilenceReply.Debate,MarchDebate.Lost,0).Silence?.Count==4,"중재와 설전 결과");
        var refused=MarchLedger.Restore(five.ResolveSilence(SilenceReply.Refuse,MarchDebate.None,0).Pack());
        Check(refused.Silence is { Reprisals:1,RaidChance:0 } && refused.SilenceTrust(1,1,5)==-4 &&
            refused.SilenceTrust(2,1,5)==0 && refused.SilenceTrust(1,4,5)==0,"문책 거부 시 주인공에 대한 세력 내 반발");
        Check(!five.Silence!.Blocks(1,1,3,3) && !refused.Silence!.Blocks(1,1,2,4) &&
            refused.Silence.Blocks(1,1,3,4) && !refused.Silence.Blocks(1,4,3,4),"보복 저지 과반과 대상");
        var severe=refused;
        foreach (int date in new[]{115,118,121})
            severe=(severe with { Council=date }).ObserveSilence(row with { Date=date },7,Read)
                .ResolveSilence(SilenceReply.Refuse,MarchDebate.None,0);
        Check(severe.Silence is { Reprisals:3,RaidChance:5 } && severe.SilenceTrust(1,1,2)==-9 &&
            severe.ObserveSilence(row with { Date=124,Choice=0 },7,Read).Silence==null,"보복 상한과 중재");
        int backlash=severe.SilenceTrust(1,1,5);
        for (int stage=1;stage<=3;stage++)
        {
            var raid=refused.Silence! with { Reprisals=stage };
            Check(raid.RaidChance==(stage==3 ? 5 : 0) && raid.DeathChance==stage*10 &&
                Enumerable.Range(0,100).Count(roll=>raid.RaidOutcome(2,roll)==RaidResult.Fatal)==stage*10,
                $"보복 {stage}단계 일기토 패배 시 사망 확률");
            Check(raid.RaidOutcome(2,raid.DeathChance-1)==RaidResult.Fatal &&
                raid.RaidOutcome(2,raid.DeathChance)==RaidResult.Escaped,$"보복 {stage}단계 생사 경계");
            Check(raid.RaidOutcome(1,-1)==RaidResult.Won && raid.RaidOutcome(3,-1)==RaidResult.Draw &&
                new long[]{0,10,11,12,20}.All(code=>raid.RaidOutcome(code,-1)==RaidResult.Failed),
                $"보복 {stage}단계 승리, 무승부, 미개시 사망 제외");
        }
        Check(MarchLedger.Judge(5,default,3,false,300,100,30,false,default,0,false,silence:backlash)
            is { Side:-1,First:MarchReason.Silence },"우세한 출진에도 반발");
        for (var kind=CouncilKind.Conscription;kind<=CouncilKind.Scheme;kind++)
        {
            var vote=CommandReview.Vote(kind,5,default,false,default,MarchDemand.Advance,0,false,false,false,silence:backlash);
            Check(vote is { Side:-1,First:MarchReason.Silence },$"{kind} 방관 반발");
            var blocked=CommandReview.Decide(new(121,121,1,1,0,1,0,0,[vote],Speaker:5,Kind:kind),MarchDebate.Blocked,false);
            var saved=MarchLedger.Restore((severe with { Issues=[blocked] }).Pack());
            Check(saved.Issues[0].Proceeded==false && CommandReview.RestingMask(saved,121,1)==(CommandReview.Bit(kind)<<16) &&
                CommandReview.RestingMask(saved,124,1)==null,$"{kind} 해당 평정만 강제 취소");
        }
        Check(refused.Silence is { Count:5,Pending:false } &&
            refused.ResolveSilence(SilenceReply.Admit,MarchDebate.None,0)==refused &&
            five.ResolveSilence(SilenceReply.Admit,MarchDebate.None,0).SilenceTrust(1,1,2)==-2,"책임 인정과 문책 중복 방지");
    }

    static void CheckMonthly()
    {
        var empty = MarchLedger.Empty with { Council = 2596 };
        long first = GC.GetAllocatedBytesForCurrentThread();
        var packed = empty.Pack();
        long bytes = GC.GetAllocatedBytesForCurrentThread() - first;
        Console.WriteLine($"첫 평정 저장 할당 {bytes}바이트");
        var restored = MarchLedger.Restore(packed);
        Check(restored.Council == 2596 && restored.Issues.Length == 0 && restored.Blocs.Length == 0,
            "첫 평정 날짜 복원");
        Check(MarchLedger.Restore((empty with { DiscussionDate = 2596 }).Pack()).DiscussionDate == 2596,
            "일파가 없어도 토론 날짜 보존");
        var seats = new Dictionary<ushort, CouncilSeat>();
        var blocs = new MarchBloc[12];
        for (int b = 0; b < blocs.Length; b++)
        {
            var ids = Enumerable.Range(1 + b * 20, 20).Select(i => (ushort)i).ToArray();
            byte force = (byte)(1 + b / 3);
            foreach (ushort id in ids) seats[id] = new(force, (byte)(id % 60 == 1 ? 1 : id % 5 == 0 ? 3 : 7));
            blocs[b] = new(force, MarchDemand.Advance, (ushort)(b + 1), ids[0], ids);
        }
        var issues = new List<MarchIssue>();
        for (int round = 0; round < 12; round++)
            foreach (var bloc in blocs)
                for (int part = 0; part < 2; part++)
                {
                    var votes = bloc.Members.Select((id, i) => new MarchVote(id,
                        i == 19 || (i == 18 && part == 0) ? -1 : 1, MarchDemand.Advance, MarchReason.Proposal)).ToArray();
                    issues.Add(new(2500 + round, 2500 + round, bloc.Force, (byte)bloc.Focus, 50,
                        bloc.Leader, 100, 80, votes, Proceeded: round % 3 != 0));
                }
        var ledger = new MarchLedger(2511, issues.ToArray(), blocs);
        var result = ledger.Reorganize(2512, seats);
        Check(result.Blocs.Length == 12 && result.Blocs.All(b => b.Members.Length == 19 &&
            b.Members[^1] % 20 == 19 && b.Total == 72), "연속 반대 이탈과 혼합 표결 잔류");
        long startBytes = GC.GetAllocatedBytesForCurrentThread();
        long startTime = System.Diagnostics.Stopwatch.GetTimestamp();
        for (int trial = 0; trial < 100; trial++) result = ledger.Reorganize(2512, seats);
        var duration = System.Diagnostics.Stopwatch.GetElapsedTime(startTime);
        long total = GC.GetAllocatedBytesForCurrentThread() - startBytes;
        Console.WriteLine($"파벌 12개 장수 240명 안건 288개 100회 {total}바이트 {duration.TotalMilliseconds:F3}밀리초");
        Console.WriteLine(Convert.ToHexString(System.Security.Cryptography.SHA256.HashData(result.Pack())));
    }

    static void Main(string[] args)
    {
        if (args is ["--monthly"])
        {
            CheckMonthly();
            return;
        }
        if (args is ["--dream-images", var imageDirectory])
        {
            foreach (string name in new[] { "back.g1t", "cards.g1t", "caption.g1t" })
            {
                string path = Path.Combine(imageDirectory, name);
                byte[] original = File.ReadAllBytes(path);
                bool Matches(ReadOnlySpan<byte> bytes) => bytes.SequenceEqual(original);
                Check(SoulMod.LoadDreamImage(path, Matches), name);
                long start = GC.GetAllocatedBytesForCurrentThread();
                bool same = SoulMod.LoadDreamImage(path, Matches);
                long allocated = GC.GetAllocatedBytesForCurrentThread() - start;
                Check(same && allocated < original.Length, name);
                Console.WriteLine($"{name} 원본 {original.Length}바이트 일치, 재호출 할당 {allocated}바이트");
            }
            return;
        }
        if (args is ["--balance"])
        {
            SimulateFactions();
            return;
        }
        TestLongTermBalance();
        TestCouncilSilence();
        TestCounterintelligence();
        TestPurge();
        TestMergers();
        TestFactionPower();
        TestUprising();
        TestAutonomousRebellion();
        TestBoardPolitics();
        TestFactionMembership();
        var module = NativeLibrary.Load(Path.GetFullPath(args[0]));
        var bridge = new SoulBridge(module);
        Check(!bridge.Rise(new(100,1,1,9,11,3)),"게임이 연결되지 않은 상태에서 거병 호출 차단");
        Check(!bridge.RiseFaction(new(100,1,1,9,11,3)),"게임이 연결되지 않은 상태에서 자율 반란 호출 차단");
        Check(!bridge.Resign(3,1,0),"게임이 연결되지 않은 상태에서 사직 호출 차단");
        Check(bridge.Selected(901, 19) && !bridge.Selected(904, 20), "평정 사건 기본 확률 20%");
        NativeApi api = new() { Version = NativeContract.Version, Size = (uint)sizeof(NativeApi),
            Connection = new() { Capabilities = NativeCapability.GameData | NativeCapability.Ui }, Invoke = &Invoke };
        var previous = Native.Enter(&api);
        try
        {
            using var world = new GameWorld(scriptAssembly: typeof(int).Assembly);
            using var other = new GameWorld(scriptAssembly: typeof(int).Assembly);
            var session = new SoulSession(bridge)
            {
                Today = () => new GameDate(192, 4),
                AdvisorStats = id => { advisorReads++; return new AdvisorPost(1,5,new(90,90,90,90,90)); },
                Seat = id => new CouncilSeat(transferred && id == 147 ? (byte)2 : (byte)1, 7)
            };
            world.SessionStarted += _ => session.Begin(world.SaveData);
            world.SessionEnded += _ => session.End();
            other.BeginSession(1);
            other.SaveData.Set("other", 123);
            var legacy = saved;
            world.BeginSession(1);
            int size = saved.Length - legacy.Length;
            var defaults = bridge.Defaults();
            for (ushort id = 1; id <= 1000; id++)
            {
                int i = (id - 1) * 3;
                Check(bridge.Get(id) == new Profile(defaults[i], (sbyte)defaults[i+1], defaults[i+2]), "초안");
            }
            CheckSoulSuccession(bridge,world.SaveData);
            CheckChronicleReflections(bridge, world.SaveData);
            CheckCouncilDialogue();
            CheckOfficerSpeech();
            CheckContest(bridge, world.SaveData);
            CheckMemoryHonor(bridge, world.SaveData);
            if (args.Length > 1)
                CheckMorality(bridge, world.SaveData, other.SaveData, Path.Combine(Path.GetDirectoryName(args[1])!, "soul-rules.json"));
            CheckDreamChange(bridge,world.SaveData);
            CheckJewelGrowth(bridge,world.SaveData);
            session.Begin(world.SaveData);
            Check(bridge.Get(4034) is null, "신무장 기본값");
            other.SaveData.Set("other", 456);
            var history = new History(2, 1, 2, 3, 4, 5, 6, 7);
            var hero = new Profile(10, -100, 4);
            session.Commit(new Dictionary<ushort, Profile> { [521] = hero, [4034] = hero },
                new Dictionary<ushort, History> { [521] = history });
            var sameProfiles = new Dictionary<ushort, Profile> { [4034] = hero, [521] = hero };
            var sameHistory = new Dictionary<ushort, History> { [521] = history with { } };
            session.Commit(sameProfiles, sameHistory);
            int writesBefore = saveWrites;
            long allocatedBefore = GC.GetAllocatedBytesForCurrentThread();
            long started = System.Diagnostics.Stopwatch.GetTimestamp();
            for (int i = 0; i < 1000; i++)
                session.Commit(sameProfiles, sameHistory);
            var elapsed = System.Diagnostics.Stopwatch.GetElapsedTime(started);
            long allocated = GC.GetAllocatedBytesForCurrentThread() - allocatedBefore;
            Console.WriteLine($"동일 자료 1000회 쓰기 {saveWrites - writesBefore}회 할당 {allocated}바이트 {elapsed.TotalMilliseconds:F3}밀리초");
            if (args is [_, _, "--measure-only"]) return;
            Check(saveWrites == writesBefore, "동일한 장수와 이력 재저장 방지");
            var beforeDream = saved;
            Check(Marshal.SizeOf<AdditionalOfficer>()==10 && bridge.Additional().IsEmpty,
                "추가 장수 자료 배치와 게임 미실행 상태");
            AdditionalOfficer calm = new(1001,50,40,90,65,85,3,1,2);
            AdditionalOfficer ambitious = new(5200,45,45,45,90,50,2,3,4);
            AdditionalOfficer unnamedTraits = new(4059,76,86,48,44,70,0,0,0);
            Check(calm.Initial() is { Dream:10, Good:40, Secondary:1 } &&
                ambitious.Initial() is { Dream:5, Good:-50 } && unnamedTraits.Initial().Good==0,
                "무욕·온화, 탐욕·악명 중시, 성향 미지정의 초기 영혼");
            var priorWrites = saveWrites;
            session.AddOfficers([calm, calm with { Id=4034 }, unnamedTraits, ambitious]);
            Check(saveWrites==priorWrites+1 && bridge.Get(4034)==hero && bridge.Get(521)==hero &&
                bridge.Get(1001)==calm.Initial() && bridge.Get(5200)==ambitious.Initial() &&
                bridge.Get(4059)==unnamedTraits.Initial() && session.GetHistory(521)==history && session.NeedsDream,
                "기존 영혼 사이에 번호순 일괄 삽입과 주인공 선택 유지");
            world.BeginSession(2);
            priorWrites=saveWrites;
            session.AddOfficers([ambitious with { Id=1001 }, calm with { Id=5200 }]);
            Check(saveWrites==priorWrites && bridge.Get(1001)==calm.Initial() && bridge.Get(5200)==ambitious.Initial(),
                "불러온 장수의 능력 변화에 따른 재추첨·재저장 방지");
            session.AddOfficers([calm with { Id=2008 }]);
            Check(bridge.Get(2008)==(calm with { Id=2008 }).Initial() && bridge.Get(4034)==hero,
                "뒤늦게 등장한 장수의 중간 번호 삽입");
            var fullRoster=Enumerable.Range(1001,4200).Select(n=>unnamedTraits with { Id=(ushort)n }).ToArray();
            session.AddOfficers(fullRoster);
            Check(fullRoster.All(o=>bridge.Get(o.Id) is { Dream:<11, Secondary:<11 } p && p.Dream!=p.Secondary),
                "추가 장수 전체 범위의 서로 다른 두 꿈");
            saved=beforeDream;
            world.BeginSession(1);
            Check(bridge.Get(1001)==null && bridge.Get(5200)==null && bridge.Get(4034)==hero,
                "이전 저장으로 전환 시 자동 부여한 영혼 격리");
            session.Commit(new Dictionary<ushort, Profile> { [4035] = default }, new Dictionary<ushort, History>());
            Check(bridge.Get(4035) == default(Profile), "값이 모두 0인 신무장 추가");
            session.ChooseDream(4035, 0);
            world.BeginSession(2);
            Check(!session.NeedsDream && bridge.Get(4035) == default(Profile), "장수 값이 같은 꿈 확정과 복원");
            saved = beforeDream;
            world.BeginSession(1);
            session.Commit(new Dictionary<ushort, Profile> { [1001] = new(1, 100, 8), [4034] = new(0, 1, 2) },
                new Dictionary<ushort, History>());
            Check(other.SaveData.Get<int>("other") == 456, "다른 모드 보존");
            foreach (var kind in Enum.GetValues<Activity>()) session.Completed(521, kind);
            session.Completed(521, Activity.Talk);
            session.Completed(4034, Activity.Present);
            session.Completed(0, Activity.Present);
            history = history with { Cultivate = 1, Trade = 1, Repair = 1, Order = 1, Technology = 1, Talk = 2, Present = 1 };
            Check(session.GetHistory(521) == history && session.GetHistory(0) is null, "행동별 누계");
            var slotA = saved;
            world.EndSession();
            Check(bridge.Get(4034) is null, "종료 초기화");
            saved = legacy;
            world.BeginSession(2);
            Check(bridge.Get(521) != hero && bridge.Get(1001) is null && session.GetHistory(521) is null, "슬롯 격리");
            world.EndSession();
            saved = slotA;
            world.BeginSession(3);
            Check(bridge.Get(521) == hero && session.GetHistory(521) == history, "꿈, 선악, 경험, 파벌 복원");
            Check(session.GetHistory(4034) == new History(Present: 1), "주인공 교체 후 분리");
            Check(bridge.Get(1001) == new Profile(1, 100, 8) && bridge.Get(4034) == new Profile(0, 1, 2), "추가 장수");
            Check(saved == slotA, "불러오기 불필요한 쓰기 없음");
            Reject<EngineCallException>(() => session.Commit(new Dictionary<ushort,Profile> { [521] = new(0,0,0) },
                Enumerable.Range(1, 12000).ToDictionary(i => (ushort)i, _ => history)));
            Check(saved == slotA && bridge.Get(521) == hero, "용량 초과 시 이전 상태 유지");
            foreach (var invalid in new byte[][] { [], defaults[..2999], [.. defaults, 1], [.. defaults, 1, 0, 0, 0, 0],
                [.. defaults, 1, 5, 11, 0, 1], [.. defaults, 1, 5, 1, 101, 0], [.. defaults, 1, 5, 1, 0, 11] })
                Reject<InvalidDataException>(() => bridge.Publish(invalid));
            Check(bridge.Get(521) == hero, "손상 자료 거절");
            other.SaveData.Set(SoulSession.Key, new SoulSave(2, defaults, []));
            var future = saved;
            Reject<InvalidDataException>(() => session.Begin(world.SaveData));
            Check(saved == future && bridge.Get(4034) is null, "새 버전 보존");
            world.EndSession();
            saved = legacy;
            using (IScriptModule mod = new SoulMod())
            {
                var folder = Path.GetDirectoryName(Path.GetFullPath(args[0]))!;
                mod.Initialize(new ModContext(folder, folder));
                Check(factionLabel == "파벌", "비책과 분리해 파벌 등록");
                other.SaveData.Set(SoulSession.Key, new SoulSave(1, defaults, [], DreamHero: player));
                generation++;
                readyRequests = openMode = 0;
                mod.Dispatch(ScriptEvent.SaveRestoring, 0, 0);
                Check(readyRequests == 0 && openMode == 0, "꿈을 고른 저장은 화면 요청 없이 복원");
                mod.Dispatch(ScriptEvent.PlayerReady, 0, (int)PlayerReadyPlace.CouncilOpening);
                mod.Dispatch(ScriptEvent.PlayerReady, 0, (int)PlayerReadyPlace.CouncilEntry);
                Check(readyRequests == 0, "꿈 선택 완료 후 평정 입장 보고를 다시 요청하지 않음");
                mod.Dispatch(ScriptEvent.CouncilEntered, 0, (4 << 16) | 192);
                Check(readyRequests == 1, "평정 입장 완료 후 명령창 준비를 한 번 요청");
                mod.Dispatch(ScriptEvent.PlayerReady, 0, (int)PlayerReadyPlace.CouncilEntry);
                Check(readyRequests == 1, "평정 논의가 대기 중이어도 입장 보고를 반복하지 않음");
                mod.Dispatch(ScriptEvent.PlayerReady, 0, (int)PlayerReadyPlace.CouncilMenu);
                Check(readyRequests == 1, "명령창에서 간언 준비 후 추가 대기 없음");
                mod.Dispatch(ScriptEvent.ForceFactionsRequested, 0, 2);
                Check(factionContent == "파벌 일람\0소속 세력의 파벌만 살펴볼 수 있습니다.", "외부 세력 명단 비공개");
                mod.Dispatch(ScriptEvent.ForceDetailsRequested, 0, 2);
                Check(factionContent == "파벌 일람\0소속 세력의 파벌만 살펴볼 수 있습니다.", "비책 조회에는 파벌 응답 없음");
                readyRequests = 0;
                var take = (delegate* unmanaged<byte, byte, ushort, ushort, ushort, byte, int>)
                    NativeLibrary.GetExport(module, "SoulTakeMarchV1");
                const int formation = 1 << 24;
                mod.Dispatch(ScriptEvent.MarchStarting, 49, 51 | (player << 8) | formation);
                Check(take(49, 51, player, player, player, 3) == 1, "건녕에서 교지로 태수의 직접 출진 감지");
                Check(take(49, 51, player, player, player, 3) == 0, "한 출진에 간언 중복 방지");
                mod.Dispatch(ScriptEvent.MarchEnded, 49, 51);
                mod.Dispatch(ScriptEvent.MarchStarting, 49, 51 | formation);
                Check(take(49, 50, player, player, 694, 7) == 0, "목표 도시가 다른 출진 제외");
                mod.Dispatch(ScriptEvent.MarchStarting, 49, 51 | (player << 8));
                Check(take(49, 51, player, player, 694, 7) == 0, "도중에 들어온 자동 출진 제외");
                mod.Dispatch(ScriptEvent.MarchEnded, 49, 51);
                Check(take(49, 51, player, player, 694, 7) == 2, "공용 총대장이 비어 있는 일반 장수 건의 감지");
                mod.Dispatch(ScriptEvent.MarchEnded, 49, 51);
                mod.Dispatch(ScriptEvent.MarchStarting, 49, 51 | (player << 8) | formation);
                Check(take(49, 51, player, player, 694, 7) == 2, "총대장이 있는 일반 장수의 건의 감지");
                mod.Dispatch(ScriptEvent.MarchEnded, 49, 51);
                mod.Dispatch(ScriptEvent.MarchStarting, 49, 51 | formation);
                mod.Dispatch(ScriptEvent.MarchEnded, 49, 51);
                Check(take(49, 51, player, player, 694, 7) == 0, "취소한 출진의 감지 정보 폐기");
                mod.Dispatch(ScriptEvent.MarchStarting, 49, 51 | (694 << 8) | formation);
                Check(take(49, 51, 694, player, 694, 7) == 0, "다른 태수의 출진을 주인공 건의와 구별");
                mod.Dispatch(ScriptEvent.MarchEnded, 49, 51);
                saved = legacy;
                generation++;
                mod.Dispatch(ScriptEvent.SaveRestoring, 0, 0);
                Check(readyRequests == 1, "미선택 저장은 원작 장면 진입 전에 화면 요청");
                mod.Dispatch(ScriptEvent.PlayerReady, 0, (int)PlayerReadyPlace.SaveOpening);
                Check(openMode == 5 && readyRequests == 2, "저장 복원 중 화면 생성 거절 시 같은 단계에서 재요청");
                openMode = 0;
                foreach (var kind in Enum.GetValues<DomesticActivityKind>())
                    mod.Dispatch(ScriptEvent.DomesticActivityCompleted, player, (int)kind);
                mod.Dispatch(ScriptEvent.TalkCompleted, player, 124);
                mod.Dispatch(ScriptEvent.PresentCompleted, player, (251 << 16) | 124);
                mod.Dispatch(ScriptEvent.TalkCompleted, 124, player);
                var records = other.SaveData.Get<SoulSave>(SoulSession.Key)!.History;
                Check(records.Count == 1 && records[player] == new History(Cultivate: 1, Trade: 1, Repair: 1,
                    Order: 1, Technology: 1, Talk: 1, Present: 1), "실제 API 알림 경로와 주인공 필터");
                player = 4034;
                mod.Dispatch(ScriptEvent.TalkCompleted, player, 521);
                Check(other.SaveData.Get<SoulSave>(SoulSession.Key)!.History[4034].Talk == 1, "주인공 전환");
                readyRequests = 0;
                mod.Dispatch(ScriptEvent.PlayerReady, 0, (int)PlayerReadyPlace.CouncilEntry);
                Check(readyRequests == 0 && openMode == 5, "평정 대사 전 입장에서 평정 전용 화면으로 꿈 선택");
                mod.Dispatch(ScriptEvent.CouncilEntered, 0, (4 << 16) | 192);
                Check(readyRequests == 1, "평정 진입 후 명령 대기 요청 한 번");
                mod.Dispatch(ScriptEvent.PlayerReady, 0, (int)PlayerReadyPlace.CouncilMenu);
                Check(openMode == 5, "도시 화면 대신 평정 전용 화면 요청");
                generation++;
                saved = slotA;
                mod.Dispatch(ScriptEvent.TalkCompleted, player, 521);
                Check(bridge.Get(521) == hero && other.SaveData.Get<SoulSave>(SoulSession.Key)!.History[4034]
                    == new History(Present: 1, Talk: 1), "같은 세션에서 저장 세대 전환");
                mod.Dispatch(ScriptEvent.ChronicleSceneClosed, 0, 5);
                mod.Dispatch(ScriptEvent.PlayerReady, 0, 0);
                Check(other.SaveData.Get<SoulSave>(SoulSession.Key)!.History[4034].Events is null,
                    "선택 통지만으로는 기록하지 않음");
                other.SaveData.Set("spouse-chronicle-4038", new { Stage = 2, Choice = 2, ChoiceHero = 4034 });
                mod.Dispatch(ScriptEvent.ChronicleSceneClosed, 0, 1);
                mod.Dispatch(ScriptEvent.PlayerReady, 0, 0);
                Check(other.SaveData.Get<SoulSave>(SoulSession.Key)!.History[4034].Events!["Spouse.4038.B"] == 1,
                    "실제 장면 종료와 조작 복귀 알림에서 확정 선택을 반영");
                Check(other.SaveData.Get<SoulSave>(SoulSession.Key)!.Memories is [{ Officer: 4034, Year: 192, Month: 4 }],
                    "확정된 선택만 기록서에 남김");
            }
            Check(bridge.Get(4034) is null, "모드 종료");
            saved = slotA;
            world.BeginSession(4);
            SoulEvent[] batch = [new(521, EventKind.ChronicleRun, 501), new(521, EventKind.ChronicleDone, 501),
                new(521, EventKind.ChronicleDone, 501), new(521, EventKind.Event, 40),
                new(521, EventKind.Tavern, 600), new(521, EventKind.Tavern, 600),
                new(0, EventKind.Tavern, 5), new(521, EventKind.Tavern, 601), new(521, EventKind.Event, 0)];
            session.Record(batch);
            var counts = session.GetHistory(521)!.Events!;
            Check(counts.Count == 4 && counts["ChronicleRun.501"] == 1 && counts["ChronicleDone.501"] == 1 &&
                counts["Event.40"] == 1 && counts["Tavern.600"] == 2 && bridge.Get(521) == hero, "기본 중립 및 중복 방지");
            string file = Path.GetTempFileName();
            try
            {
                File.WriteAllText(file, """{"ChronicleRun.501":10}""");
                Reject<InvalidDataException>(() => session.LoadRules(file));
                File.WriteAllText(file, """{"ChronicleDone.501":10,"Event.40":8,"Tavern.600":-2,"Talk":200}""");
                session.LoadRules(file);
            }
            finally { File.Delete(file); }
            saved = slotA;
            world.BeginSession(5);
            rejectSave = true;
            Reject<EngineCallException>(() => session.Record(batch));
            rejectSave = false;
            Check(session.GetHistory(521)!.Events is null && bridge.Get(521) == hero, "저장 실패 시 합산 취소");
            session.Record(batch);
            Check(bridge.Get(521)?.Good == -86 && session.GetHistory(521)!.Events!["Tavern.600"] == 2, "재시도");
            world.BeginSession(6);
            session.Record([new(521, EventKind.ChronicleDone, 501)]);
            Check(bridge.Get(521)?.Good == -86, "불러온 뒤 중복 방지");
            session.Completed(521, Activity.Talk);
            Check(bridge.Get(521)?.Good == 100 && bridge.Get(521)?.Secondary == hero.Secondary, "선악 상한과 보조 꿈 유지");
            session.Record([new(1099, EventKind.Event, 40)]);
            Check(bridge.Get(1099) is null && session.GetHistory(1099)!.Events!["Event.40"] == 1, "미지정 신무장");
            var draft = args.Length > 1 ? args[1] : Path.Combine(Path.GetDirectoryName(args[0])!, "soul-rules.draft.json");
            if (File.Exists(draft))
            {
                session.LoadRules(draft);
                session.Record([new(521, EventKind.ChronicleDone, 529), new(521, EventKind.Tavern, 577)]);
                Check(bridge.Get(521)?.Good == 95, "증감표 초안 사건 및 의뢰");
            }
            const string story = "user.1234567890abcdef1234567890abcdef.2";
            const string rule = "User.1234567890abcdef1234567890abcdef.2.B";
            var path = Path.GetTempFileName();
            try
            {
                File.WriteAllText(path, """{"Spouse.4036.A":2,"Spouse.4036.B":7,"Spouse.4036.Friend":0,"User.1234567890abcdef1234567890abcdef.2.B":3}""");
                session.LoadRules(path);
            }
            finally { File.Delete(path); }
            saved = slotA;
            world.BeginSession(7);
            const string key = "spouse-chronicle-4036";
            other.SaveData.Set(key, new { Stage = 1, Choice = 1, ChoiceHero = 521 });
            other.SaveData.Set("spouse-chronicle-4052", new { Stage = 4, Choice = 2, End = "married" });
            void Story(bool done) => other.SaveData.Set("s8.titles.officers.v1", new Dictionary<ushort, object>
            {
                [521] = new { CompletedStories = done ? new[] { story } : Array.Empty<string>(),
                    StoryChoices = new Dictionary<string, byte> { [story] = 2 } }
            });
            Story(false);
            session.ReconcileChoices();
            Check(session.GetHistory(521)!.Events is null, "취소, 미완료, 과거 주인공 불명 제외");
            other.SaveData.Set(key, new { Stage = 2, Choice = 1, ChoiceHero = 521 });
            Story(true);
            other.SaveData.Set($"s8.pungun.record.{story}", "길 위의 인연 · 낯선 손님");
            rejectSave = true;
            Reject<EngineCallException>(session.ReconcileChoices);
            rejectSave = false;
            Check(bridge.Get(521) == hero, "결과 적용 실패 시 선악 불변");
            session.ReconcileChoices();
            Check(bridge.Get(521)?.Good == -95 && session.GetHistory(521)!.Events![rule] == 1,
                "혼인 승 선택과 사용자 연의전 B");
            other.SaveData.Set("s8.pungun.record.1098", "길 위의 인연 · 낯선 손님");
            session.Record([new(521, EventKind.ChronicleDone, 1098)]);
            other.SaveData.Set("s8.pungun.record.1098", "교체된 각본");
            world.BeginSession(8);
            Check(session.Recall(521).Any(e => e.Text == "연의전 「길 위의 인연 · 낯선 손님」 완료") &&
                session.Recall(521).Any(e => e.Text == "창작 연의전 「길 위의 인연 · 낯선 손님」에서 두 번째 길을 택했다."),
                "사용자 연의전 교체 후에도 완료와 선택 당시 제목 보존");
            Check(session.Recall(521, 4036, MemoryKind.Choice).Single().Outcome == "A" &&
                session.Recall(521).Any(e => e.Source == rule && e.Outcome == "B"), "상대와 창작 연의전 분기 복원");
            other.SaveData.Set(key, new { Stage = 3, Choice = 1, ChoiceHero = 521, End = "friend", EndHero = 4034 });
            session.ReconcileChoices();
            Check(bridge.Get(521)?.Good == -95 && session.GetHistory(4034)!.Events is null, "재진입과 결말 보류");
            other.SaveData.Set(key, new { Stage = 4, Choice = 1, ChoiceHero = 521, End = "friend", EndHero = 4034 });
            session.ReconcileChoices();
            Check(session.GetHistory(4034)!.Events!["Spouse.4036.Friend"] == 1, "결말 실제 주인공");
            Check(bridge.ReadReaction(4036, 4034) == new Reaction(4034, 4036, Recollection.Friend, 3) &&
                bridge.ReadReaction(521, 4036) == default, "친구 결말만 신뢰에 반영하고 취향 선택은 제외");
            var afterChoice = saved;
            session.ReconcileChoices();
            Check(saved == afterChoice, "완료 재조회 무쓰기");
            Check(session.NeedsDream, "기존 저장에서 꿈 선택 대기");
            var previousProfile = bridge.Get(521)!.Value;
            Reject<InvalidOperationException>(() => session.ChooseDream(521, 11));
            rejectSave = true;
            Reject<EngineCallException>(() => session.ChooseDream(521, 1));
            rejectSave = false;
            Check(session.NeedsDream && bridge.Get(521) == previousProfile, "꿈 저장 실패 시 원상 유지");
            session.ChooseDream(521, 1);
            session.Completed(521, Activity.Trade);
            world.BeginSession(9);
            Check(!session.NeedsDream && bridge.Get(521) == (previousProfile with { Dream = 1, Secondary = 1 }),
                  "꿈 확정 후 활동 및 불러오기, 주인공 보조 꿈 없음");
            Reject<InvalidOperationException>(() => session.ChooseDream(521, 3));
            for (byte i=0; i<11; i++)
            {
                saved = legacy;
                world.BeginSession((ulong)(10+i));
                session.ChooseDream(4059, i);
                Check(bridge.Get(4059) == new Profile(i, 0, i), "등록무장 꿈 선택");
            }
            Check(SoulMod.CanShowDreams(PlayerReadyPlace.CouncilEntry, 521), "평정 입장에서 꿈 선택");
            Check(SoulMod.CanShowDreams(PlayerReadyPlace.CouncilOpening, 521), "평정 여는 대사 전에 꿈 선택");
            Check(SoulMod.CanShowDreams(PlayerReadyPlace.CouncilMenu, 521), "평정 명령에서 꿈 선택");
            Check(SoulMod.CanShowDreams(PlayerReadyPlace.City, 521), "도시에서 꿈 선택");
            Check(SoulMod.CanShowDreams(PlayerReadyPlace.SaveOpening, 521), "저장 장면 진입 전 꿈 선택");
            foreach (var place in Enum.GetValues<PlayerReadyPlace>())
                Check(SoulMod.BeforeScene(place) == (place is PlayerReadyPlace.SaveOpening or PlayerReadyPlace.CouncilOpening),
                    $"장면 진입 전만 꿈 영상 허용 {place}");
            Check(!SoulMod.CanShowDreams(PlayerReadyPlace.War, 521), "전쟁 진행 유지");
            Check(!SoulMod.CanShowDreams(PlayerReadyPlace.Exchange, 521), "교류 진행 유지");
            Check(!SoulMod.CanShowDreams(PlayerReadyPlace.CouncilMenu, 0), "주인공 없는 평정 진행 유지");
            Check(DreamLayout.NextPage(10,1)==0 && DreamLayout.NextPage(0,-1)==8 &&
                  DreamLayout.NextPage(5,1)==8 && DreamLayout.X(10)==1191 && DreamLayout.X(3)==1400, "꿈 페이지 이동");
            saved = legacy;
            world.BeginSession(30);
            SoulSave Book() => other.SaveData.Get<SoulSave>(SoulSession.Key)!;
            CheckCouncils(session, world, bridge, module);
            session.Record([new(521, EventKind.ChronicleRun, 735), new(521, EventKind.Event, 40)]);
            Check(Book().Memories is null, "실행 중인 사건은 기억에서 제외");
            SoulEvent[] important = [new(521, EventKind.ChronicleDone, 735), new(521, EventKind.ChronicleDone, 558)];
            rejectSave = true;
            Reject<EngineCallException>(() => session.Record(important));
            rejectSave = false;
            Check(Book().Memories is null && session.GetHistory(987) is null, "기억과 경험 저장 실패 시 함께 취소");
            Check(bridge.ReadReaction(987, 694) == default, "저장 실패한 배신은 실제 판정에 반영하지 않음");
            session.Record(important);
            world.BeginSession(31);
            session.Record(important);
            Check(bridge.ReadReaction(987, 694) == new Reaction(987, 694, Recollection.Betrayal, -8)
                && bridge.ReadReaction(694, 987) == bridge.ReadReaction(987, 694)
                && bridge.ReadReaction(521, 694) == default, "배신 당사자만 불신하고 순서를 바꿔도 행위자 유지");
            Check(Book().Memories is [{ Officer: 521, Text: "두목을 구출했다." }, { Officer: 987 }] &&
                session.GetHistory(521) is { Rescues: 1, Betrayals: 0 } && session.GetHistory(987)?.Betrayals == 1,
                "불러온 연의전 중복 제외 및 실제 당사자 구분");
            var day = new GameDate(192, 4);
            session.Observe(new(521, 7, 1), day, false);
            session.Observe(new(521, 3, 1), day, false);
            world.BeginSession(32);
            session.Observe(new(521, 3, 1), day, false);
            session.Observe(new(521, 7, 1), day, false);
            session.Observe(new(521, 7, 2), day, false);
            Check(session.GetHistory(521) is { Promotions: 1, Demotions: 1, Falls: 0 }, "승진·좌천과 이적 구분");
            session.Observe(new(521, 10, null), day, true);
            session.Observe(new(521, 1, 3), day, false);
            Check(bridge.ReadReaction(521, 0).Reason == Recollection.Recovery &&
                bridge.ReadReaction(521, 147) == default, "재기는 개인 화제만 교체");
            Check(session.GetHistory(521) is { Falls: 1, Recoveries: 1 }, "세력 멸망과 재기");
            var promise = new { Year = 192, Month = 4, Hero = 521, Officer = 147, Kind = 3, Done = false, Completion = Guid.NewGuid() };
            other.SaveData.Set("s8.pungun.duel-promise.v3", promise);
            session.CheckPromise();
            Check(session.GetHistory(521)?.Promises == 0, "미이행 약속 제외");
            other.SaveData.Set("s8.pungun.duel-promise.v3", promise with { Done = true });
            session.CheckPromise();
            world.BeginSession(33);
            session.CheckPromise();
            Check(session.GetHistory(521)?.Promises == 1 && Book().Memories![^1].Text.Contains("책"), "약속 이행 한 번");
            session.Record(Enumerable.Repeat(new SoulEvent(521, EventKind.Tavern, 577), 25).ToArray());
            Check(Book().Memories is { Length: 24 } latest && latest.All(m => m.Text.Contains("우물")) &&
                session.GetHistory(521)!.Events!["Tavern.577"] == 25, "최근 기억 한도와 누계 분리");
            world.BeginSession(34);
            Check(bridge.ReadReaction(147, 521) == new Reaction(521, 147, Recollection.Promise, 1) &&
                bridge.ReadReaction(694, 987).Trust == -8, "기록서에서 사라진 약속과 배신을 다시 판정에 반영");
            Check(session.Recall(521).Count() == 31 && session.Recall(521, kind: MemoryKind.Tavern).Count() == 25 &&
                session.Recall(521).Last().Kind == MemoryKind.Rescue, "표시 한도 밖의 첫 사건도 복원");
            Check(session.Recall(694, 987).Single() == session.Recall(987, 694, MemoryKind.Betrayal).Single() &&
                session.Recall(694).Single().Officer == 987, "행위자와 상대의 기억 방향 유지");
            Check(session.Recall(147, 521).Single().Outcome == "Fulfilled" &&
                session.Recall(521, kind: MemoryKind.Promotion).Single().Outcome == "Role.7.3", "약속과 직책 변화의 결과 복원");
            var beforeFailure = saved;
            rejectSave = true;
            Reject<EngineCallException>(() => session.Record([new(521, EventKind.ChronicleDone, 907)]));
            rejectSave = false;
            Check(!session.Recall(147, 959).Any() && saved == beforeFailure, "저장 거절 시 양쪽 색인 불변");
            session.Record([new(521, EventKind.ChronicleDone, 907)]);
            world.BeginSession(35);
            Check(bridge.ReadReaction(147, 959) == new Reaction(959, 147, Recollection.Rescue, 6), "구조 방향과 보정값 복원");
            for (int i = 0; i < 6; i++)
            {
                other.SaveData.Set("s8.pungun.duel-promise.v3", promise with { Done = true, Completion = Guid.NewGuid() });
                session.CheckPromise();
            }
            Check(bridge.ReadReaction(147, 521).Trust == 3, "반복 약속 신뢰 상한");
            other.SaveData.Set("s8.pungun.duel-promise.v3",
                promise with { Hero = 147, Officer = 959, Done = true, Completion = Guid.NewGuid() });
            session.CheckPromise();
            Check(bridge.ReadReaction(147, 959) == new Reaction(959, 147, Recollection.Rescue, 6), "후속 약속으로 은혜의 방향이 바뀌지 않음");
            Check(session.Recall(147).TakeLast(2).Select(e => e.Officer).SequenceEqual(new ushort[] { 959, 521 }) &&
                session.Recall(959).Last().Sequence == 33, "다른 장수 사이의 순서와 재시도");
            saved = legacy;
            other.SaveData.Set(SoulSession.Key, new SoulSave(1, defaults, [], Memories:
                [new(191, 12, 521, "이전 기억"), new(192, 1, 987, "두 번째 기억")]));
            world.BeginSession(36);
            Check(bridge.ReadReaction(959, 147) == default && bridge.ReadReaction(521, 0) == default &&
                bridge.ReadReaction(987, 694) == default, "저장 칸 교체 시 개인과 상대별 반응 초기화");
            Check(session.Recall(521).Single() is { Kind: MemoryKind.Legacy, Other: 0, Text: "이전 기억" } &&
                !session.Recall(147).Any(), "이전 기억 이전과 저장 칸 격리");
            session.Record(Enumerable.Range(0, 10000).Select(i => new SoulEvent(521, EventKind.Tavern,
                (ushort)(574 + i % 27))).ToArray());
            var packedSize = Book().MemoryArchive![521].Length;
            var totalSize = saved.Length;
            world.BeginSession(37);
            Check(session.Recall(521).Count() == 10001 && session.Recall(987).Count() == 1 &&
                session.Recall(521).Last().Text == "이전 기억" && Book().Memories!.Length == 24,
                "만 건 후에도 이전 기억 보존 및 중복 이전 방지");
            Check(session.Recall(521).Take(10000).Select(e => e.Source).SequenceEqual(
                Enumerable.Range(0, 10000).Reverse().Select(i => $"Tavern.{574 + i % 27}")), "전체 사건 순서 대조");
            Check(packedSize < 100000 && totalSize < 1024 * 1024, "반복 의뢰 만 건 압축");
            saved = legacy;
            world.BeginSession(38);
            session.ChooseDream(959, 1);
            session.Record([new(521, EventKind.ChronicleDone, 907), new(521, EventKind.ChronicleDone, 558)]);
            world.EndSession();
            player = 959;
            simulate = true;
            generation++;
            using (IScriptModule actions = new SoulMod())
            {
                var directory = Path.GetDirectoryName(Path.GetFullPath(args[0]))!;
                actions.Initialize(new ModContext(directory, directory));
                actions.Dispatch(ScriptEvent.MonthChanged, 192 | (3 << 16), 192 | (4 << 16));
                Check(intimacy == 33 && speeches == 2 && Book().Memories![^1].Officer == 147, "은인 방문과 양쪽 대화");
                actions.Dispatch(ScriptEvent.MonthChanged, 192 | (4 << 16), 192 | (5 << 16));
                Check(intimacy == 33, "같은 은혜로 다시 방문하지 않음");
                actions.Dispatch(ScriptEvent.BattleTurnStarted, 0, 0);
                Check(orders.Count == 0 && speeches == 2, "전투 전술을 끄면 독립 명령 없음");
                tactics = manual = true;
                actions.Dispatch(ScriptEvent.BattleTurnStarted, 0, 0);
                Check(!orders.Contains((101,102)), "수동 조작 부대 제외");
                manual = false;
                actions.Dispatch(ScriptEvent.BattleTurnStarted, 0, 0);
                Check(orders.Contains((101,102)) && orders.Contains((103,104)) && orders.Contains((105,106)),
                    "먼 은인과 배신자, 원작 원수의 전투 부대 식별자 전달");
                Check(soldiers[1] == 300 && morale.SequenceEqual(new[] {70,25,60,80,45,50}) && speeches == 2,
                    "구원 도착 전과 원수 인접 시에는 효과 없음");
                reliefDistance = 2;
                acting = 101;
                actions.Dispatch(ScriptEvent.BattleUnitActionEnded, 0, 0);
                Check(soldiers[1] == 400 && morale[1] == 35 && speeches == 3, "이동 완료 후 구원");
                acting = 103;
                source = 694;
                victim = 12;
                actions.Dispatch(ScriptEvent.BattleStatRequested, (int)BattleStatKind.NormalAttackCommitted, 0);
                actions.Dispatch(ScriptEvent.BattleUnitActionEnded, 0, 0);
                Check(speeches == 3, "다른 적을 공격하면 복수 미완료");
                acting = 0;
                actions.Dispatch(ScriptEvent.BattleTurnStarted, 0, 0);
                acting = 103;
                victim = 987;
                actions.Dispatch(ScriptEvent.BattleStatRequested, (int)BattleStatKind.NormalAttackCommitted, 0);
                actions.Dispatch(ScriptEvent.BattleUnitActionEnded, 0, 0);
                Check(speeches == 4, "원수에게 일반 공격 확정");
                acting = 105;
                source = 12;
                victim = 11;
                actions.Dispatch(ScriptEvent.BattleStatRequested, (int)BattleStatKind.TacticDefenseCommitted, 0);
                actions.Dispatch(ScriptEvent.BattleUnitActionEnded, 0, 0);
                Check(speeches == 5 && orders.Count == 0, "원수에게 전법 공격 확정");
                acting = 0;
                generation++;
                actions.Dispatch(ScriptEvent.BattleTurnStarted, 0, 0);
                Check(soldiers[1] == 400 && morale[1] == 35 && morale[3] == 80 && morale[5] == 50 && speeches == 5 && orders.Count == 0,
                    "저장 복원 뒤 자동 행동 중복 방지");
                finalAttack = true;
                actions.Dispatch(ScriptEvent.BattleTurnStarted, 0, 0);
                Check(orders.Contains((106,105)), "다른 방향의 원수 관계는 독립적으로 추적");
                actions.Dispatch(ScriptEvent.BattleStatRequested, (int)BattleStatKind.NormalAttackCommitted, 0);
                actions.Dispatch(ScriptEvent.BattleSessionEnded, 0, 0);
                Check(Book().Memories![^1].Officer == 12 && Book().Memories![^1].Text.Contains("원수") &&
                    speeches == 5, "마지막 공격으로 전투가 끝나도 별도 대사 없이 복수 기록");
            }
            simulate = false;
            Console.WriteLine($"의뢰 만 건과 이전 기억 한 건 압축 {packedSize}바이트, 시험 저장 전체 {totalSize}바이트");
            Console.WriteLine($"Soul save tests: {checks} passed, initial overhead {size} bytes");
        }
        finally { Native.Leave(previous); }
    }
}
