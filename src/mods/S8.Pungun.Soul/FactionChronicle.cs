namespace S8.Soul;

internal sealed partial class SoulSession
{
    internal Func<ushort,string> ChronicleName { get; init; }=id=>$"장수 {id}";
}

internal sealed partial record MarchLedger
{
    internal bool ValidChronicle()
    {
        if (Chronicle==null) return Blocs.All(b=>b is { ChronicleId:0 });

        var open=new HashSet<int>();
        for (int i=0;i<Chronicle.Length;i++)
        {
            if (Chronicle[i] is not { Id:>0,Date:>=0,Name.Length:>0,Kind.Length:>0,Text.Length:>0 } row) return false;
            if (row.Id==i+1) open.Add(row.Id);
            else if (!open.Contains(row.Id)) return false;
            if (row.Closed) open.Remove(row.Id);
        }

        return Blocs.All(b=>b!=null && open.Remove(b.ChronicleId)) && open.Count==0;
    }

    // 첫 기록의 순번이 일파 번호다. 수장 교체와 같은 이름으로 다시 결성한 경우를 구분한다.
    internal MarchLedger ChronicleSince(MarchLedger prior,ushort hero,Func<ushort,string> name,bool existing=false)
    {
        if (Blocs.Length==0 && prior.Blocs.Length==0) return this;

        int date=Council>0 ? Council : Issues.LastOrDefault()?.Date ?? 0;
        var old=prior.Blocs.ToDictionary(b=>b.ChronicleId);
        var rows=new List<FactionEntry>();
        var current=Blocs;
        string Title(MarchBloc b)=>b.Leader==0 ? "수장 추대 중" :
            $"{name(b.Leader)} {(b.Union==null ? "일파" : "연합")}";
        void Add(MarchBloc b,string kind,string text,bool closed=false,int? stamp=null,ushort witness=0)=>
            rows.Add(new(b.ChronicleId,stamp ?? date,Title(b),kind,text,closed,witness));
        string Names(IEnumerable<ushort> ids)=>string.Join("·",ids.Select(name));

        for (int i=0;i<current.Length;i++)
        {
            var b=current[i];
            if (b.ChronicleId==0)
            {
                if (ReferenceEquals(current,Blocs)) current=Blocs.ToArray();
                b=current[i]=b with { ChronicleId=(Chronicle?.Length ?? 0)+rows.Count+1 };
                var source=prior.Blocs.FirstOrDefault(p=>p.Members.Intersect(b.Members).Take(2).Count()==2);
                string origin=source==null ? "" : $"{Title(source)}에서 분리. ";
                Add(b,existing ? "기존 파벌" : "결성",$"{origin}구성원 {b.Members.Length}명 · {Names(b.Members)}");
                if (source!=null)
                    Add(source,source.Force==b.Force ? "분열" : "독립",$"{Title(b)}로 {b.Members.Length}명 분리");
            }
        }

        if (existing) return this with { Blocs=current,Chronicle=[..Chronicle ?? [],..rows] };

        MarchBloc? ByLeader(ushort id)=>id==0 ? null : prior.Blocs.FirstOrDefault(b=>b.Leader==id) ??
            current.FirstOrDefault(b=>b.Leader==id);
        foreach (var b in current)
        {
            if (!old.TryGetValue(b.ChronicleId,out var was) || ReferenceEquals(b,was)) continue;

            if (b.Leader!=was.Leader)
                Add(b,"수장 교체",
                    $"{(was.Leader==0 ? "추대" : name(was.Leader))} → {(b.Leader==0 ? "후임 선출 중" : name(b.Leader))}");
            if (b.Union!=was.Union)
                Add(b,b.Union==null ? "연합 종료" : "연합 결성",b.Union is { } u ?
                    $"대표 {name(u.Chief)} · 부대표 {name(u.Deputy)}" : "공동 지도 체제 종료");
            if (b.Members!=was.Members)
            {
                var joined=b.Members.Except(was.Members).ToArray();
                var left=was.Members.Except(b.Members).ToArray();
                if (joined.Length!=0) Add(b,"합류",Names(joined));
                if (left.Length!=0) Add(b,"이탈",Names(left));
            }

            if (b.Power!=was.Power) Add(b,"권력",b.Power is { } p ?
                $"{p.Status} · 요직 {p.Held}/{p.Total} · 군주 {name(p.Lord)}" : "요직 과반 상실");
            if (b.Contest is { } contest && was.Contest==null)
                Add(b,contest.Revolt ? "내분" : "수장 경합",
                    $"{name(contest.Candidate)} 측 {contest.Followers.Length}명");
            if (was.Contest!=null && b.Contest==null && b.Leader==was.Leader &&
                b.Members.Contains(was.Contest.Candidate))
                Add(b,"경합 종료",$"{name(b.Leader)} 수장 유임");
            if (b.Leader==hero && hero!=0 && b.Board is { } board && was.Board!=board)
            {
                if (board.Policy!=(was.Board?.Policy ?? Direction.Free))
                    Add(b,"방침 변경",FactionScreen.OrderName(board.Policy,Duty.Auto,-1));
                for (int i=0;i<4;i++)
                {
                    ushort previous=was.Board?.Seats[i] ?? 0;
                    if (previous==board.Seats[i]) continue;
                    Add(b,"자문회",board.Seats[i]!=0 ? $"{FactionScreen.Offices[i]}에 {name(board.Seats[i])} 임명" :
                        $"{FactionScreen.Offices[i]} {name(previous)} 퇴임");
                }
            }

            if (b.LastChange is { } change && change!=was.LastChange)
                Add(b,change.Reason,$"{name(change.Former)} → {name(change.Successor)} {change.Position}".TrimEnd(),
                    stamp:change.Stand is SuccessionStand.Accepted or SuccessionStand.Defiant ? date : change.Date);
            if (b.Camp is { } camp && was.Camp?.Lord==camp.Lord && camp.Support!=was.Camp.Support)
                Add(b,"후계 지지",camp.Support==0 ? "지지 철회" : $"{name(camp.Support)} 지지",witness:b.Leader);
            if (b.Goal is { Elapsed:0,Previous:GoalResult.Achieved or GoalResult.Failed } goal &&
                was.Goal?.Quarter!=goal.Quarter)
                Add(b,"장기 목표",goal.ResultText(true));
        }

        if (Issues!=prior.Issues)
            for (int i=0;i<Issues.Length;i++)
            {
                var issue=Issues[i];
                if (issue.Motion is not { } motion || i<prior.Issues.Length && prior.Issues[i]==issue) continue;

                string outcome=motion.Accepted(issue.Proceeded) switch { true=>"채택",false=>"기각",_=>"보류" };
                foreach (var id in motion.Leaders)
                    if (ByLeader(id) is { } bloc) Add(bloc,"공동 건의",$"{motion.Label} · {outcome}",stamp:issue.Date);
            }

        if (Inquiry is { } raid && raid!=prior.Inquiry &&
            prior.Blocs.FirstOrDefault(b=>b.Members.Contains(raid.Hero)) is { } victim)
            Add(victim,"자객 배후",raid.Result switch
            {
                InquiryResult.Exposed=>raid.Patron==0 ? $"의뢰인 {name(raid.Sponsor)} 공개" :
                    $"의뢰인 {name(raid.Sponsor)} · 자금 지원 {name(raid.Patron)} 일파",
                InquiryResult.Pardoned=>$"{name(raid.Sponsor)} 용서",InquiryResult.Concealed=>"배후 은폐",
                InquiryResult.Unsolved=>"추적 실패",_=>"추적 중단"
            },stamp:raid.Date,witness:raid.Hero);
        foreach (var split in (LordChanges ?? []).Skip(prior.LordChanges?.Length ?? 0))
            if (split.Cause==SuccessionCause.Split)
                foreach (var bloc in current.Where(b=>b.Force==split.Force))
                    Add(bloc,"후계 분열",$"{name(split.Former)}군에서 {name(split.Successor)} 독립",stamp:split.Date);

        foreach (var t in Treaties ?? [])
        {
            var previous=prior.Relation(t.Force,t.A,t.B);
            if (t.Result==AccordEvent.Thaw && previous.Trust<t.Trust &&
                ByLeader(t.A) is { } left && ByLeader(t.B) is { } right)
            {
                Add(left,"관계 회복",$"{Title(right)} · 신뢰 {t.Trust}");
                Add(right,"관계 회복",$"{Title(left)} · 신뢰 {t.Trust}");
            }

            if (t.Allied==previous.Allied && t.Promise==previous.Promise) continue;

            if (ByLeader(t.A) is { } a && ByLeader(t.B) is { } b)
            {
                string kind=t.Allied!=previous.Allied ? t.Allied ? "연대 체결" : "연대 해소" :
                    t.Promise!=null ? "지지 약속" : "약속 종료";
                Add(a,kind,$"{Title(b)} · 신뢰 {t.Trust}");
                Add(b,kind,$"{Title(a)} · 신뢰 {t.Trust}");
            }
        }

        foreach (var op in Operations ?? [])
        {
            if (prior.Operations?.Contains(op)==true) continue;

            string action=op.Action switch { Embassy.Leak=>"정보 유출",Embassy.Bribe=>"매수",_=>"이간" };
            string outcome=op.Traced ? "차단·역추적" : !op.Success ? "차단" : op.Detected ? "성공 후 발각" : "성공";
            if (op.Actor==hero && ByLeader(op.Actor) is { } actor)
                Add(actor,action,$"{name(op.Target)} 일파 · {outcome}",witness:hero);
            if (op.Detected && ByLeader(op.Target) is { } target)
                Add(target,"방첩",$"{name(op.Actor)} 일파의 {action} · {outcome}",witness:op.Target);
        }

        foreach (var spy in Insiders ?? [])
            if (prior.Insiders?.Contains(spy)!=true)
            {
                if (spy.Result==Betrayal.Caught && ByLeader(spy.Source) is { } source)
                    Add(source,"내통 적발",$"{name(spy.Officer)} · {name(spy.Contact)} 일파와 접촉",witness:spy.Source);
                if (spy.Contact==hero && spy.Result!=Betrayal.Caught && ByLeader(hero) is { } recipient)
                    Add(recipient,"기밀 입수",$"{name(spy.Source)} 일파의 {name(spy.Officer)}에게서 입수",witness:hero);
            }

        foreach (var p in Purges ?? [])
            if (prior.Purges?.Contains(p)!=true && ByLeader(p.Motion.Leader) is { } b)
                Add(b,p.Motion.Title,$"{name(p.Actor)} 발의 · 대상 {name(p.Motion.Target)} · {p.Report(name)}",
                    witness:p.Actor);
        if (Episode is { } scene && scene!=prior.Episode && ByLeader(scene.Hero) is { } chief)
        {
            var script=scene.Script(name);
            string people=
                scene.Speaker==scene.Peer ? name(scene.Peer) : $"{name(scene.Speaker)} · {name(scene.Peer)} 일파";
            Add(chief,script.Kind,$"{people} · {(scene.First ? script.First : script.Second)}",stamp:scene.Date,
                witness:scene.Hero);
        }

        foreach (var a in HeirBids ?? [])
            if (prior.HeirBids?.Contains(a)!=true && ByLeader(a.Leader) is { } b)
                Add(b,"후계 경쟁",$"{name(a.Candidate)} · {a.Result}",witness:a.Leader);
        foreach (var r in Uprisings ?? [])
            if (prior.Uprisings?.Contains(r)!=true && ByLeader(r.Chief) is { } b)
                Add(b,"거병",$"{name(r.Chief)} · 군주 {name(r.Lord)} · {r.Outcome} · 합류 {r.Joined.Length}명",
                    witness:r.Chief==hero || r.Lord==hero || r.Joined.Contains(hero) ? hero : r.Witness);

        foreach (var b in prior.Blocs.Where(p=>!current.Any(c=>c.ChronicleId==p.ChronicleId)))
        {
            var merged=current.FirstOrDefault(c=>c.Force==b.Force && b.Members.All(c.Members.Contains));
            if (merged==null) Add(b,"해산",$"마지막 구성원 {Names(b.Members)}",true);
            else
            {
                bool union=merged.Union?.Deputy==b.Leader;
                Add(b,union ? "연합 합류" : "흡수 합병",$"{Title(merged)}에 전원 합류",true);
                if (!union) Add(merged,"흡수 합병",$"{Title(b)} {b.Members.Length}명 흡수");
            }
        }

        return rows.Count==0 ? this : this with { Blocs=current,Chronicle=[..Chronicle ?? [],..rows] };
    }
}
