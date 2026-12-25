using S8.Scripting;

namespace S8.Soul;

internal sealed partial class SoulSession
{
    internal Dictionary<ushort,CouncilSeat> StageSeats()=>Roster();
    internal void SeedPolitics(MarchLedger book)=>Politics=
        book.ChronicleSince(MarchLedger.Empty,marchHero,ChronicleName);
}

public sealed partial class SoulMod
{
    private ulong? testedEpoch;

    private void StagePolitics()
    {
        if (World.PlayerReadyPlace!=PlayerReadyPlace.City || testedEpoch==World.SessionId ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } actor ||
            World.Date is not { } today || session is not { NeedsDream:false } current) return;

        var folder=Path.Combine(Context.ModDirectory,"../../../../../politics-live-1222");
        if (!File.Exists(Path.Combine(folder,"mode.txt"))) return;

        testedEpoch=World.SessionId;
        void Log(string line)=>File.AppendAllText(Path.Combine(folder,"politics.log"),line+"\n");
        string mode=File.ReadAllText(Path.Combine(folder,"mode.txt")).Trim();
        ushort hero=actor.Id;
        byte? City(ushort id)=>World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId;
        byte city=City(hero)!.Value;
        byte force=current.Seat(hero)!.Value.Force;
        int date=today.Year*12+today.Month;
        var seats=current.StageSeats();
        var ids=seats.Where(k=>k.Value.Force==force && k.Value.Role is >=2 and <=7).Select(k=>k.Key).ToArray();
        var others=ids.Where(i=>i!=hero).OrderByDescending(i=>seats[i].Role).ToArray();
        var lord=seats.First(k=>k.Value.Force==force && k.Value.Role==1).Key;
        Log($"{mode} {date} {OfficerName(hero)} {hero} {force} {city} {OfficerName(lord)} 인원 {ids.Length}");

        MarchBloc Group(ushort leader,params ushort[] members)=>new(force,MarchDemand.Guard,city,leader,members);
        MarchLedger Book(params MarchBloc[] groups)=>new MarchLedger(date,[],groups).Measure(seats);
        MarchLedger Restored()=>MarchLedger.Restore(current.Politics.Pack());
        if (mode=="auto")
        {
            var target=others.First(i=>seats[i].OfficeGrade is >=4 and <=9);
            var aide=others.First(i=>i!=target);

            foreach (var act in new[]{PurgeAction.Impeach,PurgeAction.Expel,PurgeAction.Petition})
            {
                var own=Group(target,target,hero,aide).ShiftTrust(aide,-2,date-3);
                current.SeedPolitics(Book(own) with {Council=date-3});
                current.SubmitPurge(force,current.AvailablePurges(force).First(m=>m.Action==PurgeAction.Impeach));
                if (act!=PurgeAction.Impeach)
                {
                    var previous=current.Politics.Purges![0];
                    var chief=Group(hero,ids).ShiftTrust(target,-2,date);
                    current.SeedPolitics(Book(chief) with {Purges=[previous with {Successor=hero,Date=date-6}]});
                    if (act==PurgeAction.Petition)
                    {
                        var majority=current.Politics.Blocs[0].Power!;
                        Log($"요직 {majority.Held}/{majority.Total}");
                        current.SeedPolitics(current.Politics with {Council=date-3});
                        Log(current.ResolvePressure(force,majority,null));

                        var second=current.Politics.Blocs[0].Power!;
                        Log($"즉시 재압박 {current.Politics.Blocs[0].CanPressure(date-3)}");
                        current.SeedPolitics(current.Politics with {Council=date});
                        Log(current.ResolvePressure(force,second,null));
                        Log($"복원 {Restored().Blocs.FirstOrDefault()?.Power}");
                    }

                    var motion=current.AvailablePurges(force).FirstOrDefault(m=>m.Action==act && m.Target==target);
                    if (motion==null)
                    {
                        Log($"{act} 선택 불가");
                        continue;
                    }

                    current.SubmitPurge(force,motion);
                }

                var restored=Restored();
                var p=restored.Purges?.LastOrDefault();
                Log($"{act} {OfficerName(target)} {p} {p?.Report(OfficerName)} 잔류 {restored.Blocs.Any(b=>b.Members.Contains(target))} 추방 제한 {restored.Exiled(hero,target)}");
            }

            foreach (var action in new[]{Embassy.Unite,Embassy.Federate})
            foreach (ushort rival in others.Take(60))
            {
                var rest=others.Where(i=>i!=rival).Take(3).ToArray();
                var start=Book(Group(hero,hero,rest[0],rest[1]),Group(rival,rival,rest[2]));
                current.SeedPolitics(start.RecordAccord(start.Relation(force,hero,rival) with {Trust=3,Allied=true}));
                var message=current.Negotiate(force,rival,action,OfficerName);

                if (current.Politics.Blocs.Length!=1)
                {
                    Log(message);
                    continue;
                }

                var saved=Restored().Blocs.FirstOrDefault();
                Log($"{action} {message} 복원 {saved?.Leader} 인원 {saved?.Members.Length} {saved?.Union}");
                break;
            }
        }

        UprisingPlan? plan=null;
        if (mode=="auto" || mode=="rebel")
        {
            int stamp=date-(date-1)%3;
            foreach (var chief in others.Where(i=>seats[i].Role is 2 or 3))
            {
                if (City(chief) is not byte town || town==city || town==City(lord)) continue;

                var post=World.GetCity(town).GetComponent<CityAffiliationComponent>()!.Read();
                if (post.GovernorId!=chief && post.DistrictLeaderId!=chief) continue;

                foreach (var ally in others.Where(i=>i!=chief).OrderByDescending(i=>City(i)==town))
                {
                    var b=Group(chief,chief,ally).ShiftTrust(ally,3,stamp) with {Satisfaction=-3,Focus=town};
                    current.SeedPolitics(new(stamp,[],[b]));
                    plan=current.SeekRebellion(City)?.Plan;
                    if (plan!=null) break;
                }

                if (plan!=null) break;
            }

            Log($"자율 {plan}");
            if (plan==null) return;

            Log($"{OfficerName(plan.Chief)} {World.City(plan.City).Name}");
            DiscussRebellion(current,hero);
        }
        else if (mode=="hero")
        {
            current.SeedPolitics(new(date,[],[Group(hero,hero,others[0]) with {Satisfaction=-3}]));
            plan=CurrentUprising();
            Log($"주인공 {plan}");
            if (plan==null) return;

            pendingUprising=plan;
            ExecuteUprising();
        }

        if (plan==null || session!=current) return;

        var result=Restored().Uprisings?.LastOrDefault();
        var after=World.GetCity(plan.City).GetComponent<CityAffiliationComponent>()!.Read();
        Log($"종료 {result} {result?.Report} 도시 {after.ForceId} 군주 {after.LordId} 수장 {current.Seat(plan.Chief)} 주인공 {current.Seat(hero)}");
    }
}
