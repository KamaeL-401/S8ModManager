using S8.Scripting;

namespace S8.Soul;

// 시험게임의 새 회차에서만 실행한다. 각 선택은 같은 조건으로 되돌려 비교한다.
internal sealed partial class SoulSession
{
    internal int HistoryRoll;
    internal void StageBook(MarchLedger value)=>Politics=value;
    internal void ClosePeer()=>
        SavePolitics(Politics with {Blocs=[Politics.Blocs[0]],Treaties=null,Insiders=null,Operations=null});
}

public sealed partial class SoulMod
{
    private int historyRound;
    private MarchLedger? prepared;

    private void StageHistory()
    {
        if (historyRound>=12 || World.PlayerReadyPlace is not (PlayerReadyPlace.CouncilMenu or PlayerReadyPlace.City) ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } actor ||
            session is not { NeedsDream:false } s || World.Date is not { } today) return;

        void Log(string line)=>
            File.AppendAllText(Path.Combine(Context.ModDirectory,
                "../../../../../history-live-1222/history.log"),line+"\n");
        ushort hero=actor.Id;
        byte force=s.Seat(hero)!.Value.Force;
        int date=today.Year*12+today.Month;
        var archive=Path.Combine(Context.ModDirectory,"../../../../../history-live-1222/chronicle.br");
        if (World.PlayerReadyPlace==PlayerReadyPlace.CouncilMenu && historyRound==0) historyRound=2;

        var others=s.LocalCandidates(force).Where(id=>id!=hero && s.Seat(id)?.Role!=1).Take(4).ToArray();
        ushort aide=others[0],peer=others[1],spy=others[2];
        if (prepared==null)
        {
            MarchLedger raw=new(date,[],[new(force,MarchDemand.Advance,5,hero,[hero,aide]),
                new(force,MarchDemand.OpposeProposer,hero,peer,[peer,spy])]);
            s.StageBook(raw.ChronicleSince(MarchLedger.Empty,hero,OfficerName));
            s.RefreshHeirs();
            var camp=s.Politics.Blocs[0].Camp!;
            Log($"군주 {OfficerName(camp.Lord)} 후보 "
                +string.Join(" ",camp.Candidates.Select(c=>OfficerName(c.Id)+(c.Expected?"(예정)":""))));

            var other=s.Politics.Blocs[1].Camp!.Support;
            var mine=camp.Candidates.First(c=>c.Id!=hero && c.Id!=other).Id;
            Log($"{OfficerName(hero)} 지지 {OfficerName(mine)} {s.DeclareHeir(mine)} 상대 {other}");
            var seed=s.Politics;
            var rival=seed.Blocs[1];
            var target=other!=0 && other!=hero ? other : camp.Candidates.First(c=>c.Id!=hero && c.Id!=mine).Id;
            if (target!=other)
                seed=seed with {Blocs=[seed.Blocs[0],rival with {Camp=rival.Camp! with {Support=target}}]};
            seed=seed.RecordAccord(seed.Relation(force,hero,peer) with {Trust=2,Allied=true});

            foreach (var action in new[]{HeirAction.Court,HeirAction.Discredit})
            {
                var id=action==HeirAction.Court ? mine : target;
                foreach (int roll in new[]{0,99})
                {
                    s.HistoryRoll=roll;
                    s.StageBook(seed);
                    string message=s.InfluenceHeir(camp.Lord,id,action);
                    var saved=MarchLedger.Restore(s.Politics.Pack());

                    if (saved.HeirBids?.LastOrDefault() is not { } bid)
                    {
                        Log(message+" 판정 없음");
                        break;
                    }

                    var own=saved.Blocs[0];
                    var c=own.Camp!.Candidates.First(x=>x.Id==id);
                    var p=saved.Relation(force,hero,peer);
                    Log($"{OfficerName(id)} {message} 회유 {c.Courted} 실각 {c.Disgraced} 상대지지 {saved.Blocs[1].Camp!.Support} 신뢰 {p.Trust} 연대 {p.Allied} 재시도 {saved.HeirOption(own,c)}");
                    seed=seed with {Chronicle=saved.Chronicle};
                }
            }

            prepared=seed with {Treaties=null};
            s.StageBook(prepared);
        }

        var start=prepared with {Chronicle=s.Politics.Chronicle};
        var epoch=World.SessionId;
        if (historyRound<2)
        {
            var camp=start.Blocs[0].Camp!;
            LordChange loss=
                new(date,force,others[3],camp.Lord,hero,camp.Support,SuccessionCause.Automatic,
                    Stand:SuccessionStand.Pending);
            var win=loss with {Leader=peer,Support=camp.Lord,Stand=SuccessionStand.None};
            var dispute=start with {Blocs=[start.Blocs[0] with {LastChange=loss},start.Blocs[1] with {LastChange=win}],
                LordChanges=[loss,win]};
            s.StageBook(dispute.RecordAccord(dispute.Relation(force,hero,peer) with {Trust=1,Allied=true}));
            Log($"분쟁 시작 {historyRound}");
            DiscussClaim(s,force,hero);
            if (World.SessionId!=epoch) return;

            var saved=MarchLedger.Restore(s.Politics.Pack());
            var pact=saved.Relation(force,hero,peer);
            Log($"분쟁 {saved.Blocs[0].LastChange?.Position} 만족 보정 {saved.Blocs[0].SuccessionEffect(date)} 신뢰 {pact.Trust} 연대 {pact.Allied}");
        }
        else
        {
            var kind=Enum.GetValues<EpisodeKind>()[(historyRound-1)%5];
            var book=kind switch
            {
                EpisodeKind.Letter=>start with { Insiders=[new(date,force,peer,hero,spy,Betrayal.Leak)] },
                EpisodeKind.Betrayal=>start with { Insiders=[new(date,force,hero,peer,aide,Betrayal.Caught)] },
                EpisodeKind.Report=>start with { Operations=[new(date,force,peer,hero,Embassy.Leak,0,50,60,0,0,true)] },
                EpisodeKind.Meeting=>start.RecordAccord(start.Relation(force,hero,peer) with { Trust=2 }),
                _=>start.RecordAccord(start.Relation(force,hero,peer) with { Trust=-1 })
            };

            s.StageBook(book);
            Log($"장면 {historyRound} {kind}");
            DiscussEpisode(s,force,hero,[hero,aide,peer,spy]);
            if (World.SessionId!=epoch) return;

            var saved=MarchLedger.Restore(s.Politics.Pack());
            var pact=saved.Relation(force,hero,peer);
            Log($"{saved.Episode?.Kind} {saved.Chronicle![^1].Text} 신뢰 {pact.Trust} 연대 {pact.Allied} 동료 {saved.Blocs[0].Regard(aide)} 내통자 {saved.Blocs[1].Regard(spy)}");
        }

        if (++historyRound<12)
        {
            if (World.PlayerReadyPlace==PlayerReadyPlace.CouncilMenu) World.RequestScreenReady();
            else if (historyRound<2) World.RequestPlayerReady();
            else historyRound=12;
        }
        else
        {
            s.ClosePeer();
            var packed=World.SaveData.Get<byte[]>(SoulSession.PoliticsKey);
            var groups=FactionRecordBook.Read(packed);
            File.WriteAllBytes(archive,packed!);
            Log($"복원 일파 {MarchLedger.Restore(packed!).Blocs.Length}");
            foreach (var group in groups) Log($"{group[0].Name} "+string.Join("/",group.Select(e=>e.Kind)));
        }
    }
}
