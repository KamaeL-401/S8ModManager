using S8.Scripting;

namespace S8.Soul;

internal enum RevoltReply { None, Join, Inform, Persuade, Observe, Purge, Suppress }
internal sealed record RebelPlot(UprisingPlan Plan,ushort Witness,bool Invited,bool Detected);

internal sealed partial record MarchLedger
{
    internal RebelPlot? FindRebellion(ushort hero,Dictionary<ushort,CouncilSeat> seats,Func<ushort,byte?> cityOf,
        Func<ushort,ushort,int> bond,Func<ushort,Profile?> profile)
    {
        if (Council%3!=1 || Uprisings?.Any(r=>r.Date==Council)==true) return null;

        var viewer=Blocs.FirstOrDefault(b=>b.Members.Contains(hero));
        var home=seats.GetValueOrDefault(hero).Force;

        foreach (var (b,resolve) in Blocs.Where(b=>b.Leader!=0 && b.Leader!=hero && b.Contest==null &&
                     (b.Power?.Stage==PowerStage.Refused || b.Satisfaction<=-2 || PolicyScore(b)==-3))
                 .Select(b=>
                 {
                     var chief=seats.GetValueOrDefault(b.Leader);
                     return (Bloc:b,Resolve:chief.Pursuit(profile(b.Leader)?.Dream).Revolt-chief.Loyalty);
                 })
                 .OrderByDescending(x=>x.Bloc.Force==home).ThenBy(x=>x.Bloc.Satisfaction)
                 .ThenByDescending(x=>x.Resolve).ThenByDescending(x=>x.Bloc.Weight).ThenBy(x=>x.Bloc.Leader))
        {
            if (Uprisings?.Any(r=>(r.Force==b.Force || r.Branch==b.Force) &&
                Council-r.Date<(r.Branch.HasValue ? 12 : 6))==true) continue;
            if (seats.GetValueOrDefault(b.Leader).Role is not (2 or 3) || cityOf(b.Leader) is not byte city) continue;

            ushort lord=seats.FirstOrDefault(p=>p.Value.Force==b.Force && p.Value.Role==1).Key;
            if (lord==0 || cityOf(lord) is not byte capital || city==capital) continue;

            bool Willing(ushort id)
            {
                if (id==hero) return true; // 응답 전에는 가담할 수 있는 인원으로만 센다.

                int tie=bond(id,b.Leader);
                var fit=Admission.Assess(b,id,profile);
                var seat=seats[id];
                int support=seat.Pursuit(fit.ApplicantDream).Revolt-seat.Loyalty;

                return tie>=0 && fit.Objection(tie)==null && tie+b.Regard(id)+fit.Adjustment+support>=bond(id,lord);
            }

            var plan=PlanUprising(b.Leader,city,seats,Willing);
            if (plan==null) continue;

            // 소극적인 수장은 가담자가 최소 정족수를 넘거나 군주와 사이가 나빠야 움직인다.
            if (resolve<0 && plan.Support-(b.Members.Length+1)/2-Math.Min(0,bond(b.Leader,lord))+resolve<0) continue;

            bool invited=viewer==b && b.Regard(hero)>=0 && Insiders?.Any(i=>i.Force==b.Force && i.Source==b.Leader &&
                i.Officer==hero && i.Result==Betrayal.Caught && i.Date>Council-12)!=true;
            bool detected=Blocs.Any(d=>d.Force==b.Force && d.Leader!=0 && d.Leader!=b.Leader &&
                (d.Working(Duty.Unity) || HasEvidence(b.Force,d.Leader,b.Leader)) &&
                (d.Members.Contains(lord) || d==viewer));
            bool knows=hero==lord || invited || b.Force==home && (detected || cityOf(hero)==city);

            return new(plan,knows ? hero : (ushort)0,invited,detected);
        }

        return null;
    }

    internal MarchLedger ResolveRebellion(RebelPlot plot,RevoltReply reply,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,ushort,int> bond,Func<ushort,int,int> skill,Func<UprisingPlan,bool> rise,
        Func<Dictionary<ushort,CouncilSeat>> readAfter)
    {
        var plan=plot.Plan;
        ushort chief=plan.Chief,hero=plot.Witness;
        var b=Blocs.FirstOrDefault(b=>b.Force==plan.Force && b.Leader==chief);
        if (b==null || plan.Date!=Council || Uprisings?.Any(r=>r.Date==Council)==true) return this;

        int support=plan.Support-(plot.Invited && reply!=RevoltReply.Join ? 1 : 0);
        int defense=plot.Detected ? 15 : 0;
        int force=skill(chief,1)+5*(support-1);
        bool withdrawn=support*2<b.Members.Length;
        bool stopped=withdrawn || (reply switch
        {
            RevoltReply.Purge=>true,
            RevoltReply.Persuade=>skill(hero,2)+10*bond(chief,hero)+defense>=skill(chief,2),
            RevoltReply.Suppress=>skill(plan.Lord,1)+defense>=force,
            RevoltReply.Inform=>skill(plan.Lord,1)+defense+15>=force,
            _=>plot.Detected && skill(plan.Lord,1)+defense>=force
        });
        var next=this;

        if (plot.Invited && reply!=RevoltReply.Observe)
        {
            var changed=b.ShiftTrust(hero,reply==RevoltReply.Join ? 1 : -1,Council);
            next=this with { Blocs=Blocs.Select(x=>x==b ? changed : x).ToArray() };
        }
        else if (hero!=0 && reply is RevoltReply.Inform or RevoltReply.Suppress or RevoltReply.Purge &&
            Blocs.FirstOrDefault(x=>x.Members.Contains(hero)) is { Leader:>0 } observer && observer!=b)
            next=RecordAccord(Relation(b.Force,observer.Leader,chief).Shift(-2,AccordEvent.Disclosed)
                with { Allied=false,Promise=null,LastTalk=Council });

        if (!stopped)
        {
            if (!rise(plan)) return this;
            return next.AfterUprising(plan,readAfter(),reply,hero);
        }

        if (reply==RevoltReply.Purge)
            next=next.MoveMember(b.Force,chief,chief,0,seats,bond,0,0,out _);
        if (reply==RevoltReply.Persuade && !withdrawn)
            next=next with { Blocs=next.Blocs.Select(x=>x.Leader==chief ? x with { Power=null } : x).ToArray() };
        var result=new UprisingResult(Council,b.Force,chief,plan.Lord,plan.City,null,[],reply,true,hero);

        return (next with { Uprisings=[.. Uprisings ?? [],result] }).Measure(seats);
    }
}

internal sealed partial class SoulSession
{
    internal RebelPlot? SeekRebellion(Func<ushort,byte?> cityOf)
    {
        roster=null;
        if (Politics.Blocs.Length == 0) return null;
        return Politics.FindRebellion(marchHero,Roster(),cityOf,PoliticalBond,bridge.Get);
    }

    internal void SettleRebellion(RebelPlot plot,RevoltReply reply,Func<bool> sameSession)
    {
        var before=Politics;
        var next=before.ResolveRebellion(plot,reply,Roster(),PoliticalBond,OfficeSkill,
            plan=>bridge.RiseFaction(plan) && sameSession(),()=>{
                roster=null;
                return Roster();
            });
        if (next!=before && sameSession()) SavePolitics(next);
    }
}

public sealed partial class SoulMod
{
    private bool DiscussRebellion(SoulSession current,ushort hero)
    {
        byte? CityOf(ushort id)=>World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId;
        var plot=current.SeekRebellion(CityOf);
        if (plot==null) return false;

        var plan=plot.Plan;
        var before=current.Politics;
        ulong epoch=World.SessionId;
        bool SameSession()=>session==current && World.SessionId==epoch;
        string chief=OfficerName(plan.Chief);
        string place=World.City(plan.City).Name;
        RevoltReply reply=RevoltReply.Observe;

        if (plot.Witness!=0)
        {
            string source=plot.Invited ? "밀서가 도착했습니다." : plot.Detected ? "방첩을 맡은 책사가 고했습니다."
                : "급보가 도착했습니다.";
            if (!OfficerDialogue.ShowKeep((hero,$"{source}\n{chief} 일파가 {place}에서 거병하려 한다니…"))) return true;
            if (hero==plan.Lord)
                reply=BoardAnswer("반란 모의에 어떻게 대응하시겠습니까?","일파 수장을 축출한다","회유한다",
                    "진압한다") switch
                { 0=>RevoltReply.Purge,1=>RevoltReply.Persuade,2=>RevoltReply.Suppress,_=>RevoltReply.None };
            else
            {
                int choice=BoardAnswer("반란 모의에 어떻게 대응하시겠습니까?","군주에게 고한다","회유한다",
                    plot.Invited ? "다른 대응" : "관망한다");
                if (choice==2 && plot.Invited)
                    choice=BoardAnswer("거병을 지지하시겠습니까? 실제 소속은 원작에서 결정합니다.","가담한다",
                        "관망한다") switch
                    { 0=>3,1=>2,_=>-1 };

                reply=choice switch { 0=>RevoltReply.Inform,1=>RevoltReply.Persuade,2=>RevoltReply.Observe,
                    3=>RevoltReply.Join,_=>RevoltReply.None };
            }
        }

        if (reply==RevoltReply.None || !SameSession() || current.LeadershipHero!=hero ||
            current.Politics!=before || current.SeekRebellion(CityOf)!=plot) return true;

        var post=World.GetCity(plan.City).GetComponent<CityAffiliationComponent>()?.Read();
        if (post?.ForceId!=plan.Force || post.Value.LordId!=plan.Lord ||
            post.Value.GovernorId!=plan.Chief && post.Value.DistrictLeaderId!=plan.Chief) return true;

        current.SettleRebellion(plot,reply,SameSession);
        if (!SameSession()) return true;

        if (current.Politics==before)
        {
            File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                $"거병 실행 보류 / {chief} / {place}\n");
            if (plot.Witness!=0) World.Notify("거병 명령을 시작하지 못했습니다.");
            return true;
        }

        LogPolitics(before);
        var result=current.Politics.Uprisings![^1];
        if (plot.Witness!=0 || result.Branch.HasValue) World.Notify($"{place} · {chief} 일파  {result.Report}");

        return true;
    }
}
