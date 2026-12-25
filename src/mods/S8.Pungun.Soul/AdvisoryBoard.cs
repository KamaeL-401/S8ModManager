namespace S8.Soul;

internal readonly record struct AdvisorAbility(int Leadership, int Strength, int Intelligence, int Politics, int Charm)
{
    internal int Score(int slot) => slot switch
    {
        0 => (7 * Intelligence + 3 * Politics) / 10,
        1 => (7 * Leadership + 3 * Strength) / 10,
        2 => (7 * Politics + 3 * Intelligence) / 10,
        3 => (4 * Politics + 6 * Charm) / 10,
        _ => throw new ArgumentOutOfRangeException(nameof(slot))
    };

    internal string Detail(int slot) => slot switch
    {
        1 => $"통솔 {Leadership}  무력 {Strength}",
        3 => $"정치 {Politics}  매력 {Charm}",
        2 => $"정치 {Politics}  지력 {Intelligence}",
        _ => $"지력 {Intelligence}  정치 {Politics}"
    };
}

internal readonly record struct AdvisorPost(byte Force, byte? City, AdvisorAbility Ability);

internal sealed record AdvisoryBoard(ushort Leader, ushort[] Seats, Direction Policy=Direction.Free,
    Assignment?[]? Jobs=null)
{
    internal bool Valid(MarchBloc bloc) => Leader != 0 && Leader == bloc.Leader &&
        Seats is { Length:4 } && Enum.IsDefined(Policy) &&
        (Jobs==null || Jobs.Length==4 && Jobs.Select((job,i)=>job==null || Seats[i]!=0 &&
            job.Work!=Duty.Auto && Enum.IsDefined(job.Work) && Assignment.Slot(job.Work)==i).All(ok=>ok)) &&
        Seats.All(id => id == 0 || id != Leader && bloc.Members.Contains(id)) &&
        Seats.Where(id => id != 0).Distinct().Count() == Seats.Count(id => id != 0);

    internal static MarchBloc Reconcile(MarchBloc bloc)
    {
        if (bloc.Board is not { } board) return bloc;
        if (bloc.Leader != board.Leader) return bloc with { Board = null };
        if (board.Seats.All(id => id == 0 || bloc.Members.Contains(id))) return bloc;

        return bloc with { Board =
            board with { Jobs =
                board.Jobs?.Select((job,i)=>bloc.Members.Contains(board.Seats[i]) ? job : null).ToArray(),
            Seats = board.Seats.Select(id =>
            bloc.Members.Contains(id) ? id : (ushort)0).ToArray() } };
    }

    internal static ushort[] Arrange(MarchBloc bloc, ushort hero, Func<ushort,bool> active,
        Func<ushort,int,int> skill)
    {
        if (bloc.Leader == 0) return new ushort[4];
        if (hero == bloc.Leader || bloc.Board?.Leader==bloc.Leader)
            return bloc.Board?.Seats.Select(id => id != 0 && active(id) ? id : (ushort)0).ToArray()
                ?? new ushort[4];
        return Rank(bloc,active,skill);
    }

    internal static ushort[] Rank(MarchBloc bloc,Func<ushort,bool> active,Func<ushort,int,int> skill)
    {
        var seats = new ushort[4];
        var candidates = bloc.Members.Where(id => id != bloc.Leader && active(id)).Order().ToList();

        for (int slot = 0; slot < seats.Length && candidates.Count > 0; ++slot)
        {
            var best = candidates.MaxBy(id => skill(id,slot)+Math.Min(0,bloc.Regard(id))*8);
            seats[slot] = best;
            candidates.Remove(best);
        }

        return seats;
    }

    internal static MarchLedger Assign(MarchLedger book,ushort hero,int slot,ushort candidate)
    {
        int index = Array.FindIndex(book.Blocs,b => b.Leader == hero && hero != 0);
        if (index < 0) return book;

        var bloc = book.Blocs[index];
        var seats = bloc.Board?.Seats.ToArray() ?? new ushort[4];
        if (candidate != 0 && (candidate == hero || !bloc.Members.Contains(candidate) || seats.Contains(candidate)))
            return book;

        seats[slot] = candidate;
        var blocs = book.Blocs.ToArray();
        var jobs=bloc.Board?.Jobs?.ToArray();
        if (jobs!=null) jobs[slot]=null;
        blocs[index] = bloc with { Board = new(hero,seats,bloc.Board?.Policy ?? Direction.Free,jobs) };

        return book with { Blocs = blocs };
    }
}

// 현장 발언이 우선이며 타 도시의 서신은 별도 표를 만들지 않는다.
internal sealed record CouncilAdvisors(MarchBloc Bloc, ushort[] Seats, int[] Skills, byte?[]? Cities = null)
{
    internal static int Office(CouncilKind kind) => kind switch
    {
        CouncilKind.March or CouncilKind.Technique => 1,
        CouncilKind.Conscription or CouncilKind.Technology => 2,
        CouncilKind.Discord or CouncilKind.Collusion => 3,
        CouncilKind.Sabotage or CouncilKind.Agitation or CouncilKind.Ambush or CouncilKind.Scheme => 0,
        _ => -1
    };

    internal void Persuade(CouncilKind kind, List<MarchVote> votes, ushort hero, List<AdvisorReport>? reports = null,
        byte origin = 0, Func<ushort,int>? letterVote = null)
    {
        int slot = Office(kind);
        if (slot < 0) return;

        ushort officer = Seats[slot];
        var advisor = officer == 0 ? null : votes.Find(v => v.Officer == officer);
        int trust = officer == 0 ? 0 : Bloc.Regard(officer);
        byte? city = Cities?[slot];
        bool letter = advisor == null && officer != 0 && origin != 0 && city is > 0 && city != origin;
        int? side = advisor?.Side;
        DutyResult? stopped = Skills[slot] < 70 ? DutyResult.LowSkill : trust <= -2 ? DutyResult.LowTrust :
            letter && Skills[slot] < 80 ? DutyResult.LowSkill :
            letter && trust < 0 ? DutyResult.LowTrust : null;
        if (stopped == null && letter) side = letterVote?.Invoke(officer);

        stopped ??= side switch { null => DutyResult.Absent, 0 => DutyResult.Undecided, _ => null };
        var report = reports == null ? null : new AdvisorReport(Bloc.Leader, slot, officer, Skills[slot], trust, side,
            letter ? city : null) { Result = stopped ?? DutyResult.NoTarget };
        if (report != null) reports!.Add(report);
        if (stopped != null) return;

        int direction = side!.Value;
        int limit = !letter && Skills[slot] >= 90 ? 2 : 1;

        var reason = slot switch
        {
            0 => MarchReason.Strategist, 1 => MarchReason.Military,
            2 => MarchReason.Administration, _ => MarchReason.Diplomacy
        };

        // 발언 순서가 바뀌어도 같은 장수가 설득되도록 한다.
        foreach (var id in Bloc.Members.Order())
        {
            if (id == hero || id == Bloc.Leader) continue;

            int index = votes.FindIndex(v => v.Officer == id && v.Side == 0);
            if (index < 0) continue;

            report?.Targets.Add(id);
            votes[index] = votes[index] with { Side = direction,
                Demand = direction > 0 ? MarchDemand.Advance : MarchDemand.Guard,
                First = reason, Second = MarchReason.None, Memory = 0 };

            if (--limit == 0) break;
        }

        if (report is { Targets.Count: > 0 }) report.Result = DutyResult.Persuaded;
    }
}

internal sealed record AdvisorReport(ushort Leader, int Slot, ushort Officer, int Skill, int Trust, int? Side,
    byte? LetterCity = null)
{
    internal DutyResult Result;
    private string? unavailable;

    internal string? Skipped
    {
        get => unavailable ?? (Officer == 0 ? "담당 공석" : Result switch
        {
            DutyResult.LowSkill => Skill < 70 ? "역량 70 미만" : "서신 역량 80 미만",
            DutyResult.LowTrust => Trust <= -2 ? "신뢰도 -2 이하" : "서신 신뢰도 0 미만",
            DutyResult.Absent => "담당자 표결 불참",
            DutyResult.Undecided => "담당자 입장 유보",
            DutyResult.NoTarget => "수장과 주인공을 제외한 같은 일파 유보자 없음",
            _ => null
        });
        init => unavailable = value;
    }

    internal readonly List<ushort> Targets = [];

    internal string Describe(Func<ushort,string> name, Func<byte,string>? place = null)
    {
        string office = Slot switch { 0 => "책사", 1 => "군사", 2 => "내정", _ => "교섭" };
        string label = Leader == 0 ? "자문회 설득" : $"자문회 설득  {name(Leader)} 일파";
        string route = LetterCity is byte city ? $"{place?.Invoke(city)} 서신" : Side.HasValue ? "현장" : "불참";
        string side = Side switch { > 0 => "찬성", < 0 => "반대", 0 => "유보", _ => "미정" };
        string details = Officer == 0 ? $"{office} 담당 {(Skipped == "담당 공석" ? "공석" : "미확인")}" :
            $"{office} 담당 {name(Officer)}  {route}  역량 {Skill}  신뢰도 {Trust:+0;-0;0}  입장 {side}";
        string outcome = Targets.Count == 0
            ? $"미발동  {Skipped}"
            : $"발동  {string.Join(", ", Targets.Select(id => $"{name(id)} 유보 → {side}"))}";

        return $"{label}  {details}  {outcome}";
    }
}

internal sealed partial class SoulSession
{
    internal Func<ushort,AdvisorPost?>? AdvisorStats { get; init; }

    // 출진 표결은 게임 정보 조회가 허용되지 않는 원작 호출에서 들어온다.
    // 갱신 중에도 표결은 직전의 완성된 자료만 읽는다.
    private volatile Dictionary<ushort,AdvisorPost> advisorPosts = [];

    private void RefreshAdvisorPosts()
    {
        if (AdvisorStats == null) return;

        var posts = new Dictionary<ushort,AdvisorPost>();
        foreach (var bloc in Politics.Blocs)
        {
            if (bloc.Leader == 0) continue;
            foreach (ushort id in bloc.Members)
                if (AdvisorStats(id) is { } post && post.Force == bloc.Force)
                    posts[id] = post;
        }

        advisorPosts = posts;
    }

    // 원작 표결 중에는 이름을 조회하지 않는다. 확정된 표결을 기록할 때만 이름으로 바꾼다.
    internal readonly System.Runtime.CompilerServices.ConditionalWeakTable<MarchVote[], List<AdvisorReport>> AdvisorReports = new();
    private ((int Date, byte Force, ushort Hero, byte Origin, byte Target) Key,
        List<AdvisorReport> Reports)? pendingPoll;

    internal List<AdvisorReport> StartReports(byte force, CouncilKind kind, CouncilAdvisors[] boards)
    {
        int slot = CouncilAdvisors.Office(kind);
        List<AdvisorReport> reports = [];
        foreach (var bloc in Politics.Blocs)
            if (bloc.Force == force && bloc.Leader != 0 && !boards.Any(b => b.Bloc == bloc))
                reports.Add(new(bloc.Leader,slot,0,0,0,null) { Skipped = "수장 능력 자료 미확보" });
        if (reports.Count == 0 && boards.Length == 0)
            reports.Add(new(0,slot,0,0,0,null) { Skipped = "수장이 있는 파벌 없음" });

        return reports;
    }

    internal CouncilAdvisors[] Advisors(byte force, ushort hero)
    {
        var posts = advisorPosts;
        if (posts.Count == 0) return [];

        var result = new List<CouncilAdvisors>();
        foreach (var bloc in Politics.Blocs)
        {
            if (bloc.Force != force || bloc.Leader == 0) continue;

            var stats = new Dictionary<ushort,AdvisorPost>();
            foreach (ushort id in bloc.Members)
                if (posts.TryGetValue(id,out var post) && post.Force == force)
                    stats[id] = post;
            if (!stats.ContainsKey(bloc.Leader)) continue;

            var seats = AdvisoryBoard.Arrange(bloc,hero,stats.ContainsKey,(id,i) => stats[id].Ability.Score(i));
            var skills = seats.Select((id,i) => id == 0 ? 0 :
                Math.Max(0,stats[id].Ability.Score(i)-Politics.PersuasionLoss(force,bloc.Leader,id))).ToArray();
            result.Add(new(bloc,seats,skills,seats.Select(id => stats.GetValueOrDefault(id).City).ToArray()));
        }

        return result.ToArray();
    }

    internal bool AssignAdvisor(int slot,ushort candidate)
    {
        var next = Politics.Appoint(marchHero,slot,candidate,OfficeSkill,Roster());
        if (ReferenceEquals(next,Politics)) return false;

        SavePolitics(next);
        return true;
    }
}
