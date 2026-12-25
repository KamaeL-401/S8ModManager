using S8.Scripting;

namespace S8.Soul;

internal enum PurgeAction { Impeach, Petition, Expel }

internal sealed record PurgeMotion(ushort Leader,PurgeAction Action,ushort Target)
{
    internal string Title=>Action switch
    {
        PurgeAction.Impeach=>"수장 탄핵", PurgeAction.Petition=>"관직 박탈 건의", _=>"일파 추방"
    };
}

internal sealed record PurgeRecord(int Date,byte Force,ushort Actor,PurgeMotion Motion,bool Passed,
    ushort Successor=0,int Votes=0,int Members=0)
{
    internal bool Valid(int now)=>Date>0 && Date<=now && Actor!=0 && Motion is { Leader:>0, Target:>0 } &&
        Actor!=Motion.Target && (Motion.Action switch
        {
            PurgeAction.Impeach=>Members>=2 && Votes>0 && Votes<Members && Passed==(Votes>Members/2) &&
                (Passed ? Successor!=0 && Successor!=Motion.Target : Successor==0),
            PurgeAction.Petition=>Successor==0 && Votes==0 && Members==0,
            PurgeAction.Expel=>Passed && Actor==Motion.Leader && Successor==0 && Votes==0 && Members==0,
            _=>false
        });

    internal string Report(Func<ushort,string> name)=>Motion.Action switch
    {
        PurgeAction.Impeach=>
            $"{Members}명 중 {Votes}명 찬성. "
            +(Passed ? $"새 수장은 {name(Successor)}입니다." : "탄핵이 부결됐습니다."),
        PurgeAction.Petition=>
            Passed ? "건의가 채택됐습니다. 여섯 달간 수장 선출에서 관직 가점을 제외합니다."
            : "군주가 건의를 기각했습니다.",
        _=>"일파에서 추방했습니다. 같은 수장 아래로 여섯 달간 돌아올 수 없습니다."
    };
}

internal sealed partial class FactionScreen
{
    private void ShowPersonnel()
    {
        var options=purgeOptions();
        var book=ledger();
        var history=(book.Purges ?? []).Where(p=>p.Force==force &&
            (p.Actor==hero || p.Motion.Leader==Group.Leader || p.Successor==Group.Leader)).Reverse().ToArray();
        var rows=new List<UiRow> { new(0,"파벌 탈퇴","현재 일파에서 나갑니다.") };
        foreach (var motion in options)
            rows.Add(new(rows.Count,motion.Title,name(motion.Target)));
        foreach (var p in history)
            rows.Add(new(rows.Count,"처분 기록",
                $"{(p.Date-1)%12+1}월  {name(p.Motion.Target)}  {p.Motion.Title}  {(p.Passed ? "가결" : "부결")}"));

        int pressureRow=rows.Count;
        var bloc=CurrentBloc!;
        bool canPress=hero==bloc.Leader && bloc.CanPressure(book.Council);
        if (bloc.Power is { } pwr)
            rows.Add(new(pressureRow,canPress ? "군주 압박" : "권력 현황",
                $"{pwr.Status}    요직 {pwr.Held}/{pwr.Total}    군주 {name(pwr.Lord)}"));

        int revoltRow=rows.Count;
        var plan=hero==bloc.Leader ? uprisingPlan() : null;
        var last=book.Uprisings?.LastOrDefault(r=>
            r.Chief==hero || r.Joined.Contains(hero) || r.Lord==hero || r.Witness==hero);
        if (plan!=null)
            rows.Add(new(revoltRow,"거병과 독립",
                $"{city(plan.City)}에서 {name(plan.Lord)}에게 반기를 듭니다. 지지 {plan.Support}명"));
        else if (last!=null)
            rows.Add(new(revoltRow,"거병 기록",$"{name(last.Chief)}  {city(last.City)}  {last.Outcome}"));
        Show($"{Group.Name}    파벌 인사",rows.ToArray(),i=>
        {
            if (i==0)
            {
                AskMembership(hero);
                return;
            }

            if (i==revoltRow)
            {
                if (plan==null)
                {
                    notify($"{name(last!.Chief)}  {last.Report}");
                    return;
                }

                confirmingMembership=
                    confirm($"군주 {name(plan.Lord)}에게 반기를 드시겠습니까?\n원작에서 실제 거병을 진행합니다. 지지자 전원이 합류하지 않을 수 있습니다.",yes=>
                {
                    confirmingMembership=false;
                    if (yes) rise(plan);
                });
                return;
            }

            if (i==pressureRow && bloc.Power is { } power)
            {
                if (!canPress)
                {
                    notify(power.Stage switch
                    {
                        PowerStage.Control=>
                            "수장 안건과 공동 건의 지지 +2, 관직 박탈 건의 채택. 1년 뒤부터 요직 3분의 2, 만족도 0 이상, 수장 경합 없음이 필요합니다.",
                        PowerStage.Weakened=>
                            $"실권을 잃었습니다. {power.Date+6-book.Council}개월 뒤부터 다시 정무 위임을 요구할 수 있습니다.",
                        PowerStage.Refused=>
                            $"군주의 요구 거절로 {power.Date+6-book.Council}개월간 군주 안건에 지지가 1 줄어듭니다.",
                        PowerStage.Delegated=>
                            "정무 위임 중입니다. 위임 후 석 달부터 여섯 달이 되기 전까지 수장이 실권을 요구할 수 있습니다.",
                        _=>"군주와 수장이 다른 경우에 일파 수장이 정무 위임을 요구할 수 있습니다."
                    });
                    return;
                }

                string request=power.Stage==PowerStage.Delegated ? "실권을 요구하시겠습니까?"
                    : "정무를 맡겨 달라고 요구하시겠습니까?";
                confirmingMembership=
                    confirm($"군주 {name(power.Lord)}에게 {request}\n거절당하면 여섯 달간 군주의 안건에 반발합니다.",
                        yes=>
                {
                    confirmingMembership=false;
                    if (!yes) return;

                    string result=pressure(power);
                    groups=rebuild();
                    Refresh();
                    notify(result);
                });
                return;
            }

            if (i>options.Length)
            {
                notify(history[i-options.Length-1].Report(name));
                return;
            }

            var motion=options[i-1];
            string detail=motion.Action switch
            {
                PurgeAction.Impeach=>
                    "과반 찬성 시 찬성자 중 새 수장을 뽑고 자문회를 해산합니다. 부결되면 발의자의 신뢰가 1 떨어집니다.",
                PurgeAction.Petition=>
                    "군주가 채택하면 여섯 달간 수장 선출에서 관직 가점을 제외합니다. 실제 관직은 유지됩니다.",
                _=>Group.Members.Length==2 ? "두 명뿐인 일파가 해산됩니다."
                    : "일파에서 제명하고 여섯 달간 재가입을 막습니다."
            };

            confirmingMembership=
                confirm($"「{name(motion.Target)}」 {motion.Title} 안건을 올리시겠습니까?\n{detail}",yes=>
            {
                confirmingMembership=false;
                if (!yes) return;

                string result=submitPurge(motion);
                groups=rebuild();
                if (groups.Length==0) close();
                else
                {
                    page=Math.Max(0,Array.FindIndex(groups,g=>g.Members.Contains(hero)));
                    this.motion=0;
                    Refresh();
                }

                notify(result);
            });
        },"숙청은 석 달에 한 번 가능합니다. 요직 두 자리 이상과 과반을 확보하면 군주를 압박할 수 있습니다.");
    }
}

internal sealed partial record MarchLedger
{
    internal bool Exiled(ushort leader,ushort id)=>Purges?.Any(p=>p.Motion.Action==PurgeAction.Expel &&
        p.Motion.Leader==leader && p.Motion.Target==id && p.Date>Council-6)==true;

    internal IEnumerable<PurgeMotion> PurgeOptions(byte force,ushort hero,Dictionary<ushort,CouncilSeat> seats)
    {
        var own=Blocs.FirstOrDefault(b=>b.Force==force && b.Members.Contains(hero));
        if (own is not { Leader:>0, Contest:null, Offer:null } || Council<=0 ||
            !seats.TryGetValue(hero,out var actor) || actor.Force!=force ||
            Purges?.Any(p=>p.Force==force && p.Date>Council-3 &&
                (p.Actor==hero || p.Motion.Leader==own.Leader || p.Successor==own.Leader))==true)
            yield break;
        bool leader=hero==own.Leader;
        if (!leader && own.Members.All(id=>seats.TryGetValue(id,out var s) && s.Force==force))
            yield return new(own.Leader,PurgeAction.Impeach,own.Leader);
        if (!leader) yield break;

        foreach (var id in own.Members.Where(id=>id!=hero))
        {
            if (!seats.TryGetValue(id,out var member) || member.Force!=force || member.Role==1) continue;
            bool caught=Insiders?.Any(i=>i.Force==force && i.Source==hero && i.Officer==id &&
                i.Result==Betrayal.Caught && i.Date>Council-12)==true;
            if (caught || own.Regard(id)<=-2 || Purges?.Any(p=>p.Force==force && p.Date>Council-12 &&
                p.Motion.Action==PurgeAction.Impeach && p.Passed && p.Motion.Target==id && p.Successor==hero)==true)
                yield return new(hero,PurgeAction.Expel,id);
        }

        if (!seats.Values.Any(s=>s.Force==force && s.Role==1)) yield break;
        foreach (var (id,seat) in seats)
        {
            if (id==hero || seat.Force!=force || seat.Role==1 || seat.OfficeGrade is <4 or >9 ||
                Purges?.Any(p=>p.Force==force && p.Motion.Target==id && p.Motion.Action==PurgeAction.Petition &&
                    p.Date>Council-6)==true) continue;
            if (HasEvidence(force,hero,id) ||
                Insiders?.Any(i=>i.Force==force && i.Source==hero && i.Officer==id && i.Result==Betrayal.Caught &&
                    i.Date>Council-12)==true ||
                Inquiry is { Result:InquiryResult.Exposed } raid && raid.Force==force && raid.Hero==hero &&
                    raid.Date>Council-12 && (raid.Sponsor==id || raid.Patron==id) ||
                Purges?.Any(p=>p.Force==force && p.Motion.Action==PurgeAction.Impeach && p.Passed &&
                    p.Successor==hero && p.Motion.Target==id && p.Date>Council-12)==true)
                yield return new(hero,PurgeAction.Petition,id);
        }
    }

    internal MarchLedger Purge(byte force,ushort hero,PurgeMotion motion,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,ushort,int> bond)
    {
        if (!PurgeOptions(force,hero,seats).Contains(motion)) return this;

        var own=Blocs.First(b=>b.Leader==motion.Leader && b.Force==force);
        var target=motion.Target;
        var next=this;
        PurgeRecord record=new(Council,force,hero,motion,true);

        if (motion.Action==PurgeAction.Impeach)
        {
            var votes=own.Members.Where(id=>
            {
                if (id==hero || id==target) return id==hero;

                int shift=seats[id].Defection;
                int incumbent=bond(id,target);
                return own.Regard(id)<=-2 || bond(id,hero)+shift>incumbent ||
                    own.Satisfaction<0 && own.Regard(id)<=0 && incumbent<=shift;
            }).ToArray();
            bool passed=votes.Length>own.Members.Length/2;
            record=record with { Passed=passed,Votes=votes.Length,Members=own.Members.Length };
            MarchBloc changed;

            if (passed)
            {
                var winner=Rank(own,Issues.Skip(own.Start).Where(own.Concerns).ToArray(),Council,seats)
                    .First(c=>votes.Contains(c.Id));
                record=record with { Successor=winner.Id };
                changed=own with { Leader=winner.Id,Election=winner.Score,Board=null,Internal=null,Camp=null,
                    Activity=null };
                changed=changed.ShiftTrust(target,-2,Council);
            }
            else changed=own.ShiftTrust(hero,-1,Council);

            next=(this with { Blocs=Blocs.Select(b=>b==own ? changed : b).ToArray() }).Measure(seats).PruneAccords();
        }
        else if (motion.Action==PurgeAction.Expel)
        {
            next=MoveMember(force,target,target,0,seats,bond,0,0,out _);
            if (next==this) return this;

            // 수장의 추방 명령은 그대로 집행한다. 내통이 발각된 경우에는 동료의 반발이 없다.
            var remaining=next.Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==hero);
            if (remaining!=null && Insiders?.Any(i=>i.Force==force && i.Source==hero && i.Officer==target &&
                i.Result==Betrayal.Caught && i.Date>Council-12)!=true)
            {
                var changed=remaining;
                foreach (ushort id in remaining.Members)
                {
                    if (id==hero) continue;
                    int shift=seats.GetValueOrDefault(id).Defection;
                    if (shift<0 && bond(id,target)>=bond(id,hero)) changed=changed.ShiftTrust(id,-1,Council);
                    else if (shift>0 && bond(id,target)<bond(id,hero)) changed=changed.ShiftTrust(id,1,Council);
                }

                if (!ReferenceEquals(changed,remaining))
                    next=next with { Blocs=next.Blocs.Select(b=>b==remaining ? changed : b).ToArray() };
            }
        }
        else
        {
            ushort lord=seats.First(p=>p.Value.Force==force && p.Value.Role==1).Key;
            bool passed=lord==hero || own.Power?.Stage==PowerStage.Control ||
                bond(lord,hero)+Math.Sign(seats[lord].Defection)>=bond(lord,target);
            record=record with { Passed=passed };
            if (own.Members.Contains(target))
                next=this with { Blocs=Blocs.Select(b=>b==own ? b.ShiftTrust(target,-1,Council) : b).ToArray() };
            else if (Blocs.Any(b=>b.Force==force && b.Leader==target))
                next=RecordAccord(Relation(force,hero,target)
                    .Shift(-1,AccordEvent.Disclosed) with { Allied=false,Promise=null });
        }

        return next with { Purges=[.. Purges ?? [],record] };
    }
}

internal sealed partial class SoulSession
{
    internal PurgeMotion[] AvailablePurges(byte force)
    {
        roster=null;
        return Politics.PurgeOptions(force,marchHero,Roster()).ToArray();
    }

    internal void SubmitPurge(byte force,PurgeMotion motion)
    {
        roster=null;
        SavePolitics(Politics.Purge(force,marchHero,motion,Roster(),PoliticalBond));
    }
}
