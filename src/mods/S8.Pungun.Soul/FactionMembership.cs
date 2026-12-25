using S8.Scripting;

namespace S8.Soul;

internal sealed partial class FactionScreen
{
    private const int Membership = 40, Invite = 41;
    private int membershipLabel, inviteLabel;
    private bool canMove, canInvite, confirmingMembership;

    private void RefreshMembership()
    {
        var book = ledger();
        var own = book.Blocs.FirstOrDefault(b => b.Members.Contains(hero));
        canMove = Group.Leader != 0 && officers.Contains(Group.Leader) &&
            own?.Offer == null && own?.Contest == null &&
            !book.Blocs.Any(b => b.Leader == Group.Leader && b.Contest != null);
        canInvite = canMove && Editable;
        View.SetText(membershipLabel,own == null ? "파벌 가입" :
            own.Leader == Group.Leader ? "파벌 인사" : "파벌 이동");
        View.SetVisible(membershipLabel,canMove);
        View.SetVisible(highlights[Membership].Plain,canMove);
        View.SetVisible(highlights[Membership].Lit,false);
        View.SetVisible(inviteLabel,canInvite);
        View.SetVisible(highlights[Invite].Plain,canInvite);
        View.SetVisible(highlights[Invite].Lit,false);
    }

    private void PickRecruit()
    {
        var book = ledger();
        var candidates = book.RecruitRows(hero,officers,name);
        if (candidates.Length == 0)
        {
            notify("이번 평정에 더 권유할 무장이 없습니다.");
            return;
        }

        List = new UiScene();
        var dialog = List.Create("FactionRecruit");

        dialog.Closing = (_,id) =>
        {
            List?.Dispose();
            List = null;
            if (id > 0) AskMembership((ushort)id);
        };

        bool opened = false;
        try
        {
            dialog.ShowOfficerRecruits(candidates.Select(c => c.Id).ToArray(),hero,
                $"{Group.Name}에 영입하거나 포섭할 무장을 선택해 주십시오.",
                candidates.Select(c => c.Faction).ToArray(),candidates.Select(c => c.Kind).ToArray());
            opened = true;
        }
        finally
        {
            if (!opened)
            {
                List?.Dispose();
                List = null;
            }
        }
    }

    private void AskMembership(ushort id)
    {
        var source = ledger().Blocs.FirstOrDefault(b => b.Members.Contains(id));
        ushort leader = Group.Leader;
        bool leave = id == hero && source?.Leader == leader;
        string question = id != hero ? (source == null
            ? $"무소속 장수 「{name(id)}」 영입을 시도하시겠습니까?"
            : $"「{name(source.Leader)} 일파」의 「{name(id)}」 포섭을 시도하시겠습니까?") :
            leave ? $"「{Group.Name}」에서 탈퇴하시겠습니까?" :
            source == null ? $"「{Group.Name}」에 가입하시겠습니까?" :
            $"「{name(source.Leader)} 일파」를 떠나 「{Group.Name}」에 가입하시겠습니까?";
        if (id != hero) question += " 거절하면 다음 평정까지 다시 권할 수 없습니다.";
        if (id == hero && source != null)
            question += source.Members.Length == 2 ? " 기존 파벌은 해산됩니다." :
                source.Leader == hero ? " 남은 동료들이 새 수장을 뽑습니다." : "";
        confirmingMembership = confirm(question,yes =>
        {
            confirmingMembership = false;
            if (!yes) return;

            string result = move(id,leave ? (ushort)0 : leader);
            var updated = rebuild();
            if (updated.Length == 0) close();
            else
            {
                groups = updated;
                page = Math.Max(0,Array.FindIndex(groups,g => g.Leader == leader));
                motion = 0;
                Refresh();
            }

            notify(id == hero ? result : $"{name(id)}  {result}");
        });
    }
}

internal sealed partial record MarchLedger
{
    internal (ushort Id,string Faction,string Kind)[] RecruitRows(ushort hero,ushort[] officers,
        Func<ushort,string> name)
    {
        var leaders = Blocs.SelectMany(b => b.Members.Select(id => (id,b.Leader)))
            .ToDictionary(p => p.id,p => p.Leader);
        return officers.Where(id => CanInvite(hero,id))
            .GroupBy(id => leaders.GetValueOrDefault(id)).OrderBy(g => g.Key)
            .SelectMany(g =>
            {
                string faction = g.Key == 0 ? "무소속" : $"{name(g.Key)} 일파";
                return g.Select(id => (id,faction,g.Key == 0 ? "영입" : "포섭"));
            }).ToArray();
    }

    internal bool CanInvite(ushort hero, ushort id)
    {
        if (hero == id || Approached?.Contains(id) == true || Exiled(hero,id)) return false;
        var source = Blocs.FirstOrDefault(b => b.Members.Contains(id));
        return source == null || source.Leader != hero && source.Leader != id &&
            source.Offer == null && source.Contest == null;
    }

    // 수장이 0이면 탈퇴. 이동은 전 소속 정리와 새 소속 등록을 한 번에 저장한다.
    internal MarchLedger MoveMember(byte force, ushort hero, ushort id, ushort leader,
        Dictionary<ushort,CouncilSeat> seats, Func<ushort,ushort,int> affinity,
        int trust, int politics, out string message, Admission admission=default)
    {
        message = "소속이나 수장이 바뀌어 진행할 수 없습니다.";
        bool Active(ushort who) => seats.TryGetValue(who,out var seat) && seat.Force == force &&
            seat.Role is >= 1 and <= 7;
        var source = Blocs.FirstOrDefault(b => b.Members.Contains(id));
        var target = leader == 0 ? null : Blocs.FirstOrDefault(b => b.Leader == leader && b.Force == force);

        if (leader!=0 && Exiled(leader,id))
        {
            message="추방된 지 여섯 달이 지나야 이 일파로 돌아올 수 있습니다.";
            return this;
        }

        if (!Active(hero) || !Active(id) || source == target ||
            source != null && (source.Force != force || source.Offer != null || source.Contest != null) ||
            leader != 0 && (target == null || target.Contest != null || !Active(leader))) return this;

        var next = this;
        if (id != hero)
        {
            if (leader != hero || !CanInvite(hero,id)) return this;
            next = this with { Approached = [.. Approached ?? [], id] };
        }

        if (target != null)
        {
            int bond = affinity(id,leader);
            if (bond < 0 || id == hero && affinity(leader,hero) < 0)
            {
                message = "서로의 반감이 깊어 뜻을 함께할 수 없습니다.";
                return next;
            }

            if (admission.Objection(bond) is { } refusal)
            {
                message=refusal;
                return next;
            }

            if (id != hero)
            {
                int agreement = Issues.Skip(target.Start).Where(target.Concerns)
                    .Select(i => i.Votes.FirstOrDefault(v => v.Officer == id)?.Side ?? 0)
                    .Where(side => side != 0).TakeLast(3).Sum() * target.Side;
                int score = admission.Adjustment + bond * 2 + Math.Clamp(trust,-2,
                    2) + agreement + politics / 40 + target.RecruitmentBonus(source==null);
                var seat=seats[id];
                score+=seat.Pursuit(admission.ApplicantDream).Career-(source==null ? 0 : seat.Loyalty);

                int loss=Silence?.Penalty(hero,force) ?? 0;
                if (loss>=2) score-=loss;
                int need = source == null ? 2 + admission.Independence : 4 + Math.Sign(source.Satisfaction)
                    + Math.Max(0,affinity(id,source.Leader)) + source.Regard(id)
                    + (source.Board?.Seats.Contains(id) == true ? 1 : 0);
                if (target.Dominant) need+=2;
                if (source is { Members.Length:2 } && source.Regard(id)>=0 && target.Weight>source.Weight) need+=2;

                if (score < need)
                {
                    message = source==null && score+admission.Independence>=need
                        ? admission.Independence==3 ? "일파에 얽매이지 않고 조용히 지내고 싶다며 거절했습니다."
                            : "파벌 다툼에 휘말릴까 염려해 거절했습니다." :
                        target.Dominant && score+2>=need ? "한 일파에 힘이 쏠리는 것을 경계하며 거절했습니다." :
                        loss>=2 && score+loss>=need ? "평정에서 번번이 침묵한 수장을 믿기 어렵다며 거절했습니다." :
                        admission.Adjustment<0 && score-admission.Adjustment>=need ? admission.Reason! :
                        agreement < 0 ? "파벌의 방침에 동의하지 않아 거절했습니다." :
                        source != null ? "기존 동료들과의 의리를 택했습니다." : "아직 신뢰가 부족해 거절했습니다.";
                    return next;
                }
            }
        }

        var reset = ResetAt == null ? new Dictionary<ushort,int>() : new(ResetAt);
        reset[id] = Issues.Length;
        var blocs = Blocs.ToList();
        if (source != null)
        {
            var members = source.Members.Where(m => m != id).ToArray();
            if (members.Length < 2)
            {
                blocs.Remove(source);
                foreach (var other in members) reset[other] = Issues.Length;
            }
            else
            {
                var remaining =
                    source with { Members = members,Activity=source.Activity?.Where(row=>row.Officer!=id).ToArray(),
                    Personnel = source.Personnel?.Candidate == id ? null : source.Personnel };

                if (source.Leader == id)
                    remaining = Elect(remaining with { Camp = null },
                        Issues.Skip(source.Start).Where(source.Concerns).ToArray(),Council,seats,hero,true);
                blocs[blocs.IndexOf(source)] = AdvisoryBoard.Reconcile(remaining);
            }
        }

        if (target != null)
        {
            var joined=target with { Members = [.. target.Members,id] };
            if (source != null)
            {
                var state=target.BoardState(Council);
                joined=joined with { Internal=state with { Opinions=new(state.Opinions)
                    { [id]=new(0,Council,0,BoardCause.Joined) } } };
            }

            blocs[blocs.IndexOf(target)] = joined;
        }

        message = target == null ? "파벌에서 탈퇴했습니다." : id == hero ? "파벌에 가입했습니다." :
            source == null ? "영입에 성공했습니다." : "포섭에 성공했습니다.";
        if (source?.Members.Length == 2) message += " 기존 파벌은 해산했습니다.";
        if (id!=hero && source!=null && target!=null)
        {
            var pact=next.Relation(force,source.Leader,target.Leader);
            next=next.RecordAccord(pact.Shift(pact.Allied || pact.Promise!=null ? -3 : -1,AccordEvent.Poached)
                with { Allied=false,Promise=null,LastTalk=Council });
        }

        return (next with { Blocs = blocs.ToArray(), ResetAt = reset }).Measure(seats).PruneAccords();
    }
}

internal sealed partial class SoulSession
{
    internal string ChangeMembership(byte force, ushort id, ushort leader, int politics)
    {
        roster = null;
        var target=leader==0 ? null : Politics.Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==leader);
        var review=target==null ? default : Admission.Assess(target,id,bridge.Get);
        SavePolitics(Politics.MoveMember(force,marchHero,id,leader,Roster(),PoliticalBond,
            0,politics,out string message,review));

        return message;
    }
}
