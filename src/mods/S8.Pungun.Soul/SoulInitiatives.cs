using S8.Scripting;

namespace S8.Soul;

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<uint,uint,uint,int> resign;
    internal bool Resign(ushort id,byte force,int roll)=>resign(id,force,(uint)roll)!=0;
    private readonly delegate* unmanaged<ushort, ushort, int, char*> initiativeLine;

    internal string Line(ushort from, ushort to, int scene) => new(initiativeLine(from, to, scene));
}

internal sealed partial record MarchLedger
{
    internal ushort? Resignation(int date,ushort hero,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,byte,int,bool> resign)
    {
        // 분기마다 한 명까지. 수장 경합·추대와 후계 경쟁에 들어간 장수는 제외한다.
        foreach (var bloc in Blocs)
        {
            if (bloc.Leader==0 || bloc.Contest!=null || bloc.Offer!=null || bloc.Satisfaction>-2) continue;
            foreach (ushort id in bloc.Members)
            {
                if (id==hero || id==bloc.Leader || bloc.Regard(id)!=-3 ||
                    !seats.TryGetValue(id,out var seat) || seat.Force!=bloc.Force || seat.Role!=7 ||
                    Blocs.Any(b=>b.Force==bloc.Force && b.Camp?.Candidates.Any(c=>c.Id==id)==true)) continue;
                // 같은 평정을 다시 불러와도 같은 추첨값을 쓴다.
                int roll=(date/3*37+id*17+bloc.Force*13)%100;
                if (resign(id,bloc.Force,roll)) return id;
            }
        }

        return null;
    }
}

internal sealed partial class SoulSession
{
    internal string InitiativeLine(ushort from, ushort to, int scene) => bridge.Line(from, to, scene);

    // 같은 은혜에 문안과 구원을 각각 한 번 할 수 있다. 새 사건이 생기면 순번이 달라진다.
    internal IEnumerable<Experience> Debts(ushort actor)
    {
        HashSet<ushort> seen = [];
        foreach (var e in Recall(actor))
        {
            if (e.Other != actor ||
                e.Kind is not (MemoryKind.Rescue or MemoryKind.Betrayal or MemoryKind.Release
                    or MemoryKind.Grudge)) continue;

            var pair = actor < e.Officer ? (actor, e.Officer) : (e.Officer, actor);
            var reaction = reactions.GetValueOrDefault(pair);
            if (reaction.Actor != e.Officer || !reaction.Matches(e.Kind) || !seen.Add(e.Officer)) continue;

            yield return e;
        }
    }

    internal IEnumerable<ushort> Visitors() =>
        reactions.Values.Where(r => r.Reason is Recollection.Rescue or Recollection.Release)
        .Select(r => r.Other).Distinct().Order();

    internal bool HasActed(ushort actor, ushort target, MemoryKind kind, int cause) =>
        Recall(actor, target, kind).Any(e => e.Officer == actor && e.Source == $"Memory.{cause}");

    internal void RecordAction(GameDate date, ushort actor, ushort target, MemoryKind kind, int cause, string text)
    {
        Dictionary<ushort, Profile> profiles = [];
        if (kind == MemoryKind.Relief) Score(profiles, actor, "Relief");
        Commit(profiles, new Dictionary<ushort, History>(), state!.DreamHero,
            [new(date.Year, date.Month, actor, text, kind, $"Memory.{cause}", target)]);
    }

    internal static bool InDanger(uint soldiers, uint capacity, int morale) =>
        soldiers > 0 && (morale <= 35 || (capacity > 0 && soldiers * 10L <= capacity * 4L));
}

public sealed partial class SoulMod
{
    private void VisitBenefactor(GameDate date)
    {
        if (session!.NeedsDream || World.Protagonist?.GetComponent<OfficerComponent>() is not { } hero) return;
        foreach (var visitor in session.Visitors())
        {
            if (visitor == hero.Id ||
                World.TryGetOfficer(visitor)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                    { RoleId: >= 1 and <= 10, CityId: { } home } guest) continue;
            foreach (var debt in session.Debts(visitor).Where(e => e.Kind is MemoryKind.Rescue or MemoryKind.Release))
            {
                ushort host = debt.Officer;
                if (session.HasActed(visitor, host, MemoryKind.Visit, debt.Sequence) ||
                    World.TryGetOfficer(host)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                        { RoleId: >= 1 and <= 10, CityId: { } city }) continue;

                // 재야 장수는 타지에도 찾아간다. 관직에 있는 장수는 임지를 떠나지 않는다.
                if (home != city && guest.RoleId != 10) continue;

                var a = World.Officer(visitor);
                var b = World.Officer(host);
                if (a.Relation(b) == OfficerRelation.Enemy) continue;

                var name = World.GetOfficer(host).GetComponent<OfficerComponent>()!.Name;
                int origin = home == city ? 0 : OfficerStay.Move(visitor, city);

                try
                {
                    session.RecordAction(date, visitor, host, MemoryKind.Visit, debt.Sequence,
                        $"은인 {name}의 처소를 찾아가 문안했다.");
                    a.SetIntimacy(b, a.Intimacy(b) + 3 + debt.HonorBand);
                    if (hero.Id == host)
                    {
                        EventEffects.Say(World, visitor, session.InitiativeLine(visitor, host, 0));
                        EventEffects.Say(World, host, session.InitiativeLine(host, visitor, 1));
                    }
                }
                finally
                {
                    if (origin > 0) OfficerStay.Move(visitor, (ushort)origin);
                }

                return;
            }
        }
    }

    private sealed record Pursuit(BattleUnitComponent Unit, BattleUnitComponent Target,
        ushort Actor, ushort Other, int Cause, bool Aid)
    {
        public bool Struck { get; set; }
    }

    private readonly List<Pursuit> pursuits = [];

    private void ActInBattle(BattleWorld battle)
    {
        ReadMarchOpinions();
        pursuits.Clear();
        if (session!.NeedsDream || World.Protagonist?.GetComponent<OfficerComponent>() is not { } hero ||
            !battle.SetObjectives([])) return;

        var units = battle.EventUnits.Select(o => o.GetComponent<BattleUnitComponent>()!)
            .Where(u => u.Soldiers > 0 && u.Officers.Count > 0).ToArray();
        var positions = new Dictionary<ushort, BattleUnitComponent>();
        foreach (var unit in units)
            foreach (var member in unit.Officers) positions[member.Id] = unit;

        foreach (var unit in units)
        {
            if (!unit.Automatic || unit.Officers.Any(o => o.Id == hero.Id)) continue;
            // 목표가 시야 밖이면 전투 인공지능이 그 다음 후보를 검토한다.
            HashSet<ulong> candidates = [];

            foreach (bool aid in new[] { true, false })
            foreach (var member in unit.Officers)
            {
                ushort actor = member.Id;
                var debts = session.Debts(actor).Where(e => aid == (e.Kind is MemoryKind.Rescue or MemoryKind.Release));
                foreach (var debt in debts)
                    if (positions.TryGetValue(debt.Officer, out var target) && unit != target &&
                        (unit.Defending == target.Defending) == aid &&
                        (!aid || SoulSession.InDanger(target.Soldiers, target.Capacity, target.Morale)) &&
                        !session.HasActed(actor, debt.Officer, aid ? MemoryKind.Relief : MemoryKind.Revenge,
                            debt.Sequence) &&
                        candidates.Add(target.Id))
                        pursuits.Add(new(unit, target, actor, debt.Officer, debt.Sequence, aid));
                if (aid) continue;

                var officer = World.Officer(actor);
                foreach (var enemy in units)
                {
                    if (enemy.Defending == unit.Defending || candidates.Contains(enemy.Id)) continue;
                    foreach (var rival in enemy.Officers)
                    {
                        if (officer.Relation(World.Officer(rival.Id)) != OfficerRelation.Enemy ||
                            session.HasActed(actor, rival.Id, MemoryKind.Revenge, 0) ||
                            session.Debts(actor)
                            .Any(e => e.Officer == rival.Id && e.Kind is MemoryKind.Betrayal
                                or MemoryKind.Grudge)) continue;

                        candidates.Add(enemy.Id);
                        pursuits.Add(new(unit, enemy, actor, rival.Id, 0, false));
                        break;
                    }
                }
            }
        }

        FinishPursuits(battle);
    }

    private void ObserveStrike(BattleStatRequest request)
    {
        if (pursuits.Count == 0 || request.Opponent is not { } opponent ||
            request.Kind is not (BattleStatKind.NormalAttackCommitted or BattleStatKind.TacticDefenseCommitted)) return;
        var (source, victim) = request.Kind == BattleStatKind.NormalAttackCommitted
            ? (request.Self, opponent) : (opponent, request.Self);
        foreach (var p in pursuits)
            if (!p.Aid && source.Officers.Contains(p.Actor) && victim.Officers.Contains(p.Other))
                p.Struck = true;
    }

    private void RecordPursuit(Pursuit p, GameDate date)
    {
        string name = World.GetOfficer(p.Other).GetComponent<OfficerComponent>()!.Name;
        session!.RecordAction(date, p.Actor, p.Other, p.Aid ? MemoryKind.Relief : MemoryKind.Revenge, p.Cause,
            p.Aid ? $"위기에 처한 은인 {name}의 부대를 구원했다." : $"전장에서 원수 {name}의 부대를 공격했다.");
    }

    private void FinishPursuits(BattleWorld battle)
    {
        ulong acting = battle.CurrentEvent!.ActingUnitId;
        if (pursuits.Count == 0 || World.Date is not { } date) return;
        if (acting != 0 && !pursuits.Any(p => p.Unit.Id == acting)) return;

        if (acting != 0 &&
            !battle.SetObjectives(pursuits.Select(p => new BattleObjective(p.Unit.Id, p.Target.Id)).ToArray()))
        {
            pursuits.Clear();
            return;
        }

        foreach (var p in pursuits.Where(p => acting == 0 || p.Unit.Id == acting).ToArray())
        {
            if (!pursuits.Contains(p) || !p.Unit.Automatic || !p.Unit.IsCurrent || p.Unit.Soldiers == 0) continue;

            if (p.Aid)
            {
                var target = p.Target;
                if (!target.IsCurrent || p.Unit.Defending != target.Defending || p.Unit.DistanceTo(target) > 2 ||
                    !SoulSession.InDanger(target.Soldiers, target.Capacity, target.Morale)) continue;

                uint restored = target.RestoreSoldiers(Math.Clamp(target.Capacity / 10, 1u, (uint)ushort.MaxValue));
                if (target.AddMorale(10) == 0 && restored == 0) continue;
            }
            else if (!p.Struck) continue;

            pursuits.RemoveAll(q => q.Unit == p.Unit || (p.Aid && q.Aid && q.Target == p.Target));
            RecordPursuit(p, date);
            EventEffects.Say(World, p.Actor, session!.InitiativeLine(p.Actor, p.Other, p.Aid ? 2 : 3));
        }

        if (acting != 0) pursuits.RemoveAll(p => p.Unit.Id == acting);
        battle.SetObjectives(pursuits.Select(p => new BattleObjective(p.Unit.Id, p.Target.Id)).ToArray());
    }
}
