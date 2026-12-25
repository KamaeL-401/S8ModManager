using S8.Scripting;

namespace S8.Soul;

internal sealed record HeirCandidate(ushort Id, bool Child, int MeritScore, bool Expected = false,
    bool Courted=false,bool Disgraced=false);

internal sealed record SuccessionCamp(ushort Lord, ushort Leader, HeirCandidate[] Candidates, ushort Support,
    bool Declared = false)
{
    internal bool Valid() => Lord is > 0 and <= 1000 && Leader <= 1000 && Candidates is { Length: <= 4 } &&
        Candidates.All(c => c != null && c.Id is > 0 and <= 1000 && c.Id != Lord && !(c.Courted && c.Disgraced)) &&
        Candidates.DistinctBy(c => c.Id).Count() == Candidates.Length &&
        !Candidates.Skip(1).Any(c => c.Expected) &&
        (Support == 0 || Candidates.Any(c => c.Id == Support && !c.Disgraced));
}

internal enum SuccessionCause : byte { Unknown, Automatic, Abdication, Chronicle, Split }

[System.Runtime.InteropServices.StructLayout(System.Runtime.InteropServices.LayoutKind.Sequential)]
internal readonly record struct SuccessionNotice(ushort Former, ushort Successor, ushort Story, byte Force,
    SuccessionCause Cause);

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<uint, uint> expectedHeir;
    private readonly delegate* unmanaged<SuccessionNotice*, uint, uint> succession;
    internal ushort ExpectedHeir(ushort lord) => (ushort)expectedHeir(lord);

    internal int Peek(Span<SuccessionNotice> rows)
    {
        fixed (SuccessionNotice* p = rows) return (int)succession(p,(uint)rows.Length);
    }

    internal void AcknowledgeSuccession(int count) => succession(null,(uint)count);
}

internal sealed record LordChange(int Date, byte Force, ushort Former, ushort Successor, ushort Leader, ushort Support,
    SuccessionCause Cause = SuccessionCause.Unknown, ushort Story = 0,SuccessionStand Stand=SuccessionStand.None)
{
    internal string Position=>Stand switch
    {
        SuccessionStand.Accepted=>"승복",SuccessionStand.Defiant=>"불복",SuccessionStand.Pending=>"계승 분쟁",_=>""
    };

    internal string Reason => Cause switch
    {
        SuccessionCause.Abdication => "양위",
        SuccessionCause.Chronicle => "연의전",
        SuccessionCause.Split => "후계 분열",
        SuccessionCause.Automatic => "자동 계승",
        _ => "군주 교체"
    };

    // 양위는 승복한 인사로 보고 낙선 불만을 면제한다. 각본과 분열은 원작의 처분만 적용한다.
    internal int Effect => Support == 0 ? 0 : Cause switch
    {
        SuccessionCause.Automatic => Support == Successor ? 1 : Stand switch
        {
            SuccessionStand.Accepted=>0,SuccessionStand.Defiant=>-2,_=>-1
        },
        SuccessionCause.Abdication when Support == Successor => 1,
        _ => 0
    };

    internal bool Valid() => Date > 0 && Former is > 0 and <= 1000 && Successor is > 0 and <= 1000 &&
        Former != Successor && Leader <= 1000 && Support <= 1000 && Enum.IsDefined(Cause) && Enum.IsDefined(Stand) &&
        (Stand==SuccessionStand.None ||
            Cause==SuccessionCause.Automatic && Leader!=0 && Support!=0 && Support!=Successor) &&
        (Cause == SuccessionCause.Chronicle ? Story is > 0 and <= 1200 : Story == 0);
}

internal sealed partial record MarchLedger
{
    internal MarchLedger ObserveSuccession(int date, ReadOnlySpan<SuccessionNotice> notices)
    {
        if (Blocs.Length == 0) return this;

        var blocs = Blocs.ToArray();
        var history = new List<LordChange>(LordChanges ?? []);

        foreach (var n in notices)
        {
            if (n.Former is 0 or > 1000 || n.Successor is 0 or > 1000 || n.Former == n.Successor) continue;

            if (n.Cause == SuccessionCause.Split)
            {
                // 원 세력의 군주는 그대로다. 분가한 군주를 원 세력의 새 군주로 대입하지 않는다.
                if (blocs.Any(b => b.Force == n.Force))
                {
                    var split = new LordChange(date,n.Force,n.Former,n.Successor,0,0,n.Cause);
                    if (!history.Contains(split)) history.Add(split);
                }

                continue;
            }

            bool contested=n.Cause==SuccessionCause.Automatic && (blocs.Any(b=>b.Force==n.Force &&
                b.Camp?.Lord==n.Former && b.Camp.Support==n.Successor) || HeirBids?.Any(a=>a.Force==n.Force &&
                a.Lord==n.Former && a.Candidate==n.Successor && a.Date>date-6 && a.Won)==true);
            for (int i = 0; i < blocs.Length; ++i)
            {
                var b = blocs[i];
                if (b.Force != n.Force || b.Camp is not { } old || old.Lord != n.Former) continue;

                var stand=contested && old.Support!=0 && old.Support!=n.Successor && old.Leader!=0 &&
                    old.Leader!=n.Successor
                    ? SuccessionStand.Pending : SuccessionStand.None;
                var change = new LordChange(date,n.Force,n.Former,n.Successor,old.Leader,old.Support,n.Cause,
                    n.Story,stand);
                history.Add(change);
                blocs[i] = b with { LastChange = change, Camp = new(n.Successor,b.Leader,[],0) };
            }
        }

        return history.Count == (LordChanges?.Length ?? 0) ? this :
            this with { Blocs = blocs, LordChanges = history.ToArray() };
    }

    internal MarchLedger ReviewSuccession(Dictionary<ushort,CouncilSeat> seats, ushort hero,
        Func<ushort,ushort,bool> child, Func<ushort,ushort,int> affinity, Func<ushort,ushort>? expectedHeir = null,
        Func<ushort,Profile?>? profile=null)
    {
        var history = new List<LordChange>(LordChanges ?? []);
        var blocs = Blocs.ToArray();

        foreach (byte force in Blocs.Select(b => b.Force).Distinct())
        {
            var officers = seats.Where(p => p.Value.Force == force).ToArray();
            var lords = officers.Where(p => p.Value.Role == 1).ToArray();
            if (lords.Length != 1) continue;

            ushort lord = lords[0].Key;
            ushort expected = expectedHeir?.Invoke(lord) ?? 0;
            var bids=HeirBids?.Where(a=>a.Force==force && a.Lord==lord && a.Won && a.Date>Council-6)
                .GroupBy(a=>a.Candidate).ToDictionary(g=>g.Key,g=>g.Last().Action);
            var candidates = officers.Where(p => p.Value.Role is >= 2 and <= 7)
                .Select(p => new HeirCandidate(p.Key,child(p.Key,lord),
                    (int)LeaderScore.Rate(p.Value,(Council-1)/12,0,0).Total,p.Key == expected))
                .OrderByDescending(c => c.Expected).ThenByDescending(c => c.Child).ThenByDescending(c => c.MeritScore)
                .ThenByDescending(c => Blocs.FirstOrDefault(b => b.Force == force && b.Leader == c.Id)?.Influence ?? 0)
                .ThenBy(c => c.Id).Take(4).Select(c=>bids!=null && bids.TryGetValue(c.Id,out var action)
                    ? c with { Courted=action==HeirAction.Court,Disgraced=action==HeirAction.Discredit } : c).ToArray();
            HeirTemper Temper(ushort id)=>new(seats.GetValueOrDefault(id),profile?.Invoke(id));
            var traits=Array.ConvertAll(candidates,c=>Temper(c.Id));
            var endorsements=new Dictionary<ushort,int>();

            foreach (int i in Enumerable.Range(0,blocs.Length).Where(i=>blocs[i].Force==force)
                         .OrderByDescending(i=>blocs[i].Leader==hero).ThenBy(i=>blocs[i].Leader))
            {
                var b = blocs[i];
                var old = b.Camp;
                var last = b.LastChange;
                if (old != null && old.Lord != lord)
                {
                    last = new LordChange(Council,force,old.Lord,lord,old.Leader,old.Support);
                    history.Add(last);
                    old = null;
                }

                bool manual = b.Leader == hero && hero != 0 && hero != lord;
                bool retained = old != null && old.Leader == b.Leader &&
                    (old.Support == 0 || candidates.Any(c => c.Id == old.Support && !c.Disgraced));
                bool declared = manual && retained && old!.Declared;
                ushort pick = declared ? old!.Support : (ushort)0;

                if (!manual && b.Leader != 0 && b.Leader != lord)
                {
                    int best = int.MinValue;
                    var chief=Temper(b.Leader);

                    for (int j=0;j<candidates.Length;j++)
                    {
                        var c=candidates[j];
                        if (c.Disgraced) continue;

                        int tie = c.Id == b.Leader ? 3 : affinity(b.Leader,c.Id);
                        if (tie < 0) continue;

                        int backing = b.Members.Sum(id => id == c.Id ? 3 : affinity(id,c.Id));
                        int score = c.MeritScore + (c.Child ? 15 : 0) + tie*6 + 12*backing/b.Members.Length;
                        score+=chief.Endorsement(traits[j],c.Id==b.Leader,c.Expected,retained && old!.Support==c.Id);
                        if (c.Courted) score+=24;
                        if (tie==0 && endorsements.GetValueOrDefault(c.Id)>=2) score-=10;
                        if (retained && old!.Support == c.Id) score += 6;
                        if (b.Focus == c.Id && b.Demand == MarchDemand.BackProposer) score += 15;
                        if (b.Focus == c.Id && b.Demand == MarchDemand.OpposeProposer) continue;
                        if (score <= best) continue;

                        best = score;
                        pick = c.Id;
                    }
                }

                if (pick!=0) endorsements[pick]=endorsements.GetValueOrDefault(pick)+1;
                blocs[i] = b with { Camp = new(lord,b.Leader,candidates,pick,declared), LastChange = last };
            }
        }

        return (this with { Blocs=blocs, LordChanges=history.ToArray() }).Measure(seats);
    }

    internal MarchLedger Pledge(ushort hero, ushort candidate)
    {
        int index = Array.FindIndex(Blocs,b => b.Leader == hero && hero != 0);
        if (index < 0 || Blocs[index].Camp is not { } camp || camp.Leader != hero || camp.Lord == hero ||
            candidate != 0 && !camp.Candidates.Any(c => c.Id == candidate && !c.Disgraced)) return this;

        var blocs = Blocs.ToArray();
        blocs[index] = blocs[index] with { Camp=camp with { Support=candidate, Declared=true } };
        return this with { Blocs=blocs };
    }
}

internal sealed partial class SoulSession
{
    internal Func<ushort,ushort,bool>? LordChild { get; init; }

    private void FlushSuccession()
    {
        Span<SuccessionNotice> rows = stackalloc SuccessionNotice[64];
        while (bridge.Peek(rows) is int n && n > 0)
        {
            int stamp = Today() is { } d ? d.Year * 12 + d.Month : Politics.Council;
            var next = Politics.ObserveSuccession(stamp,rows[..n]);
            if (next != Politics)
            {
                roster = null;
                SavePolitics(next.Measure(Roster()));
            }

            bridge.AcknowledgeSuccession(n);
        }
    }

    internal void RefreshHeirs()
    {
        if (LordChild == null || Politics.Blocs.Length == 0) return;
        roster = null;
        SavePolitics(Politics.ReviewSuccession(Roster(),marchHero,LordChild,LeadershipAffinity,bridge.ExpectedHeir,
            bridge.Get));
    }

    internal bool DeclareHeir(ushort candidate)
    {
        var next = Politics.Pledge(marchHero,candidate);
        if (ReferenceEquals(next,Politics)) return false;

        var bloc = next.Blocs.First(b => b.Leader == marchHero);
        if (Seat(marchHero)?.Force != bloc.Force || Seat(bloc.Camp!.Lord) is not { Role:1 } lord ||
            lord.Force != bloc.Force || candidate != 0 && Seat(candidate)?.Force != bloc.Force) return false;

        SavePolitics(next);
        return true;
    }
}

public sealed partial class SoulMod
{
    private bool IsLordChild(ushort id,ushort lord)
    {
        if (World.TryGetOfficer(id)?.GetComponent<OfficerComponent>() is not { } officer ||
            World.TryGetOfficer(lord)?.GetComponent<OfficerComponent>() is not { } ruler) return false;

        var person = officer.Memory;
        ulong parent = ruler.Memory.Address;
        return MemoryAccess.Read<ulong>(person.Offset(0x48)) == parent ||
            MemoryAccess.Read<ulong>(person.Offset(0x50)) == parent;
    }
}
