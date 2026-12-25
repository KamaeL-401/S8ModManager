using S8.Scripting;

namespace S8.Soul;

// 시험용 사본의 PlayerReady에만 연결한다. 장부는 메모리에서만 만들고 게임 저장소에 쓰지 않는다.
public sealed partial class SoulMod
{
    private int stageIndex;

    private void StageFactions()
    {
        if (stageIndex>=10 || World.Protagonist?.GetComponent<OfficerComponent>() is not { } actor) return;

        void Trace(string text)=>File.AppendAllText(Path.Combine(Context.ModDirectory,"stage.log"),text+"\n");
        if (World.PlayerReadyPlace!=PlayerReadyPlace.CouncilMenu || session!.NeedsDream || dreamView!=null) return;

        Trace($"시작 {World.PlayerReadyPlace} {actor.Id} {OfficerName(actor.Id)}");
        var epoch=World.SessionId;
        ushort hero=actor.Id;
        var others=Enumerable.Range(1,1000).Select(n=>(ushort)n).Where(id=>id!=hero &&
            World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is { RoleId:>=1 and <=7 })
            .Take(3).ToArray();
        ushort aide=others[0],peer=others[1],spy=others[2];
        MarchLedger raw=
            new(2401,[],[new(1,MarchDemand.Advance,5,hero,[hero,aide]),new(1,MarchDemand.Guard,5,peer,[peer,spy])]);
        var start=raw.ChronicleSince(MarchLedger.Empty,hero,OfficerName);
        var kind=Enum.GetValues<EpisodeKind>()[(stageIndex+1)%5];

        {
            var book=kind switch
            {
                EpisodeKind.Letter=>start with { Insiders=[new(2401,1,peer,hero,spy,Betrayal.Leak)] },
                EpisodeKind.Betrayal=>start with { Insiders=[new(2401,1,hero,peer,aide,Betrayal.Caught)] },
                EpisodeKind.Report=>start with { Operations=[new(2401,1,peer,hero,Embassy.Leak,0,50,60,0,0,true)] },
                EpisodeKind.Meeting=>start.RecordAccord(start.Relation(1,hero,peer) with { Trust=2 }),
                _=>start.RecordAccord(start.Relation(1,hero,peer) with { Trust=-1 })
            };

            var scene=book.ChooseEpisode(1,hero,[hero,aide,peer,spy])!;
            var script=scene.Script(OfficerName);
            Trace($"장면 {script.Title} {OfficerName(scene.Speaker)}");
            var choice=EventTalk.PlayWaitingChoice(script.Lines(hero,scene.Speaker),198,53,23,script.Title);
            Trace($"응답 {choice}");
            if (World.SessionId!=epoch || choice is not (0 or 1)) return;

            var next=book.ResolveEpisode(1,scene,choice==0).ChronicleSince(book,hero,OfficerName);
            var saved=MarchLedger.Restore(next.Pack());
            var pact=saved.Relation(1,hero,peer);
            Trace($"{saved.Chronicle![^1].Text} 신뢰 {pact.Trust} 연대 {pact.Allied} 동료 {saved.Blocs[0].Regard(aide)} 내통자 {saved.Blocs[1].Regard(spy)}");
        }

        if (++stageIndex<10) World.RequestScreenReady();
        else Trace("완료");
    }
}
