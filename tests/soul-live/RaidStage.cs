using S8.Scripting;

namespace S8.Soul;

internal sealed partial class SoulSession
{
    internal void StageLedger(MarchLedger book)=>Politics=book;
}

public sealed partial class SoulMod
{
    private int raidRound;

    private void StageRaid()
    {
        if (World.PlayerReadyPlace!=PlayerReadyPlace.City || raidRound>=5 ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } actor || World.Date is not { } today) return;

        var current=session!;
        var original=current.Politics;
        ushort hero=actor.Id;
        byte force=current.Seat(hero)!.Value.Force;
        var others=current.LocalCandidates(force).Where(id=>id!=hero).Take(5).ToArray();
        ushort aide=others[0],chief=others[1],agent=others[2];
        int date=today.Year*12+today.Month;
        void Trace(string message)=>
            File.AppendAllText(Path.Combine(Context.ModDirectory,"raid-stage.log"),message+"\n");
        MarchBloc own=new(force,MarchDemand.Advance,1,hero,[hero,aide],Board:new(hero,[aide,0,0,0]));
        MarchBloc peer=
            new(force,MarchDemand.Guard,1,chief,[chief,agent,others[3],others[4]],
                Board:new(chief,[agent,0,0,0],Direction.Intrigue));
        var raw=new MarchLedger(date,[],[own,peer],Silence:new(hero,force,date,5,agent,chief,
            new() { [agent]=-3,[chief]=-1 },Reprisals:3));
        var start=raw.RecordAccord(raw.Relation(force,hero,chief) with { Trust=-2 })
            .ChronicleSince(MarchLedger.Empty,hero,OfficerName);

        if (raidRound==0)
        {
            var seats=others.Append(hero).ToDictionary(id=>id,id=>current.Seat(id)!.Value);
            foreach (var action in new[]{ Embassy.Leak,Embassy.Bribe })
            foreach (var roll in new[]{ 0,99 })
            {
                var result=MarchLedger.Restore(start.Operate(force,hero,chief,action,current.OfficeSkill,roll).Pack());
                var op=result.Operations![0];
                Trace($"{action} 성공 {op.Success} 발각 {op.Detected} 신뢰 {result.Relation(force,hero,chief).Trust} 대상 {result.Blocs[1].Regard(agent)}");
            }

            var observed=new HashSet<(Embassy,bool)>();
            for (int stamp=date;stamp<date+900 && observed.Count<4;stamp+=3)
            {
                var result=(start with { Council=stamp })
                    .RunFactionPolitics(start with { Council=stamp-3 },hero,seats,(_,_)=>0,current.OfficeSkill,
                        _=>new Profile(1,-1,0));
                if (result.Operations is not [var op] || !observed.Add((op.Action,op.Success))) continue;

                var restored=MarchLedger.Restore(result.Pack());
                Trace($"자율 {op.Action} 성공 {op.Success} 발각 {op.Detected} 대상 {restored.Blocs.Single(b=>b.Leader==hero).Regard(aide)}");
            }
        }

        var scheduled=MarchLedger.Restore(start.ScheduleRaid(0).Pack());
        Trace($"시작 {raidRound} {OfficerName(hero)} 의뢰 {OfficerName(agent)} 자금 {OfficerName(scheduled.Silence!.Patron)}");
        current.StageLedger(scheduled);
        AmbushAtRest(true);
        if (session!=current) return;

        var after=MarchLedger.Restore(current.Politics.Pack());
        Trace($"종료 {raidRound} {after.Inquiry?.Result} 신뢰 {after.Relation(force,hero,chief).Trust} 보복 {after.Silence?.Reprisals} 의뢰인 {after.Silence?.Trust[agent]} 주인공 {World.Protagonist?.GetComponent<OfficerComponent>()?.Id}");
        current.StageLedger(original);
        if (++raidRound<5) World.RequestPlayerReady();
    }
}
