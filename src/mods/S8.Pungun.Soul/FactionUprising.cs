using S8.Scripting;

namespace S8.Soul;

internal sealed record UprisingPlan(int Date,byte Force,ushort Chief,ushort Lord,byte City,int Support);

internal sealed record UprisingResult(int Date,byte Force,ushort Chief,ushort Lord,byte City,byte? Branch,
    ushort[] Joined,
    RevoltReply Reply=RevoltReply.None,bool Prevented=false,ushort Witness=0)
{
    internal bool Valid(int now)=>Date>0 && Date<=now && Chief!=0 && Lord!=0 && Lord!=Chief && Branch!=Force &&
        Enum.IsDefined(Reply) && (!Prevented || Branch==null && Reply!=RevoltReply.None) &&
        Joined!=null && (Branch.HasValue || Joined.Length==0) && Joined.Distinct().Count()==Joined.Length &&
        Joined.All(id=>id!=0 && id!=Chief && id!=Lord);

    internal string Outcome=>Prevented ? Reply switch
    {
        RevoltReply.Purge=>"수장 축출",RevoltReply.Persuade=>"회유 성공",RevoltReply.Inform=>"고변으로 저지",
        RevoltReply.Suppress=>"진압 성공",_=>"거병 무산"
    } : Branch.HasValue ? "독립" : "독립 실패";
    internal string Report=>Prevented ? $"{Outcome}. 거병을 막았습니다." :
        Branch.HasValue ? $"독립했습니다. 일파 동료 {Joined.Length}명이 새 세력에 합류했습니다." :
        "거병 후 새 세력의 군주가 되지 못했습니다.";
}

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<uint,uint,uint,int> uprising;
    private readonly delegate* unmanaged<uint,uint,uint,int> factionUprising;
    internal bool RiseFaction(UprisingPlan plan)=>factionUprising(plan.Chief,plan.Force,plan.Lord)!=0;
    internal bool Rise(UprisingPlan plan)=>uprising(plan.Chief,plan.Force,plan.Lord)!=0;
}

internal sealed partial record MarchLedger
{
    internal UprisingPlan? PlanUprising(ushort hero,byte city,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,bool>? willing=null,Func<ushort,Profile?>? profile=null)
    {
        if (Council<=0 || !seats.TryGetValue(hero,out var post) || post.Role is not (2 or 3) ||
            Uprisings?.Any(r=>r.Chief==hero && r.Date>Council-12)==true) return null;

        var own=Blocs.FirstOrDefault(b=>b.Force==post.Force && b.Leader==hero);
        if (own is not { Contest:null,Offer:null }) return null;

        ushort lord=seats.FirstOrDefault(p=>p.Value.Force==post.Force && p.Value.Role==1).Key;
        if (lord==0 || own.Members.Contains(lord)) return null;

        bool refused=own.Power is { Stage:PowerStage.Refused } power && power.Lord==lord && Council-power.Date<6;
        if (!refused && own.Satisfaction>-2 && PolicyScore(own)>-3) return null;

        int support=own.Members.Count(id=>id!=hero && own.Regard(id)>=0 && seats.TryGetValue(id,out var seat) &&
            seat.Force==post.Force && Insiders?.Any(i=>i.Source==hero && i.Officer==id && i.Force==post.Force &&
                i.Result==Betrayal.Caught && i.Date>Council-12)!=true &&
            (willing?.Invoke(id) ?? own.Regard(id)+seat.Pursuit(profile?.Invoke(id)?.Dream).Revolt-seat.Loyalty>=0));
        return support*2>=own.Members.Length ? new(Council,post.Force,hero,lord,city,support) : null;
    }

    internal MarchLedger AfterUprising(UprisingPlan plan,Dictionary<ushort,CouncilSeat> seats,
        RevoltReply reply=RevoltReply.None,ushort witness=0)
    {
        var own=Blocs.First(b=>b.Leader==plan.Chief && b.Force==plan.Force);
        byte? branch=seats.TryGetValue(plan.Chief,out var chief) && chief.Role==1 && chief.Force!=plan.Force
            ? chief.Force : null;
        var joined=own.Members.Where(id=>id!=plan.Chief && id!=plan.Lord && seats.TryGetValue(id,out var seat) &&
            seat.Force==branch).ToArray();
        var result=new UprisingResult(plan.Date,plan.Force,plan.Chief,plan.Lord,plan.City,branch,joined,reply,
            false,witness);
        var blocs=new List<MarchBloc>();
        var reset=new Dictionary<ushort,int>(ResetAt ?? []);

        // 원작의 실제 귀속을 따른다. 잔류 일파는 공석만 다시 뽑고 종전 안건을 유지한다.
        foreach (var b in Blocs)
        {
            if (b.Force!=plan.Force)
            {
                blocs.Add(b);
                continue;
            }

            var remain=b.Members.Where(id=>seats.TryGetValue(id,out var s) && s.Force==b.Force).ToArray();
            if (remain.Length==b.Members.Length)
            {
                blocs.Add(b);
                continue;
            }

            foreach (var id in b.Members.Except(remain)) reset[id]=Issues.Length;
            if (remain.Length<2)
            {
                foreach (var id in remain) reset[id]=Issues.Length;
                continue;
            }

            var kept=b with { Members=remain,Contest=null,Offer=null,Camp=null,
                Personnel=b.Personnel is { Candidate:>0 } p && !remain.Contains(p.Candidate) ? null : b.Personnel,
                Activity=b.Activity?.Where(a=>remain.Contains(a.Officer)).ToArray() };

            if (!remain.Contains(b.Leader))
                kept=Elect(kept,Issues.Skip(b.Start).Where(kept.Concerns).ToArray(),Council,seats,
                    witness==0 ? plan.Chief : witness,true);
            blocs.Add(kept);
        }

        if (branch is byte force && joined.Length>0)
            blocs.Add(new(force,MarchDemand.Guard,plan.City,plan.Chief,[plan.Chief,..joined],Start:Issues.Length,
                Goal:FactionGoal.Start(Council,Issues.Length)));
        var forces=blocs.Select(b=>b.Force).ToHashSet();
        return (this with { Blocs=blocs.ToArray(),ResetAt=reset,
            Posts=seats.Where(p=>forces.Contains(p.Value.Force)).ToDictionary(),
            Uprisings=[.. Uprisings ?? [],result] }).Measure(seats).PruneAccords();
    }
}

internal sealed partial class SoulSession
{
    internal UprisingPlan? PrepareUprising(byte city)
    {
        roster=null;
        return Politics.PlanUprising(marchHero,city,Roster(),profile:bridge.Get);
    }

    internal void FinishUprising(UprisingPlan plan)
    {
        roster=null;
        SavePolitics(Politics.AfterUprising(plan,Roster()));
    }
}

public sealed partial class SoulMod
{
    private UprisingPlan? pendingUprising;

    private UprisingPlan? CurrentUprising()
    {
        if (World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
            { RoleId:2 or 3, CityId:{ } city, LordId:{ } lord, ForceId:{ } force } ||
            World.GetCity(city).GetComponent<CityAffiliationComponent>()?.Read().ForceId!=force ||
            World.TryGetOfficer(lord)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not byte home ||
            home==city) return null;
        return session!.PrepareUprising(city);
    }

    private void ExecuteUprising()
    {
        if (pendingUprising is not { } plan) return;

        pendingUprising=null;
        if (World.PlayerReadyPlace!=PlayerReadyPlace.City || CurrentUprising()!=plan)
        {
            World.Notify("도시 또는 일파의 상황이 바뀌어 거병을 중단했습니다.");
            return;
        }

        var current=session!;
        var before=current.Politics;
        ulong epoch=World.SessionId;
        if (!current.CouncilBridge.Rise(plan))
        {
            World.Notify("원작의 거병 명령을 시작할 수 없습니다.");
            return;
        }

        if (World.SessionId!=epoch || session!=current) return;

        current.FinishUprising(plan);
        LogPolitics(before);
        World.Notify(current.Politics.Uprisings![^1].Report);
    }
}
