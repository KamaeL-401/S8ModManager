using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    static void CheckSoulSuccession(SoulBridge bridge, WorldSaveData data)
    {
        var original = saved;
        var day = new GameDate(192, 4);
        bool dateReady = true;
        List<ushort> unlocks = [];

        var run = new SoulSession(bridge)
        {
            Today = () => dateReady ? day : null,
            ChronicleName = id => $"장수{id}",
            OpenEarned = (id, bits) => {
                unlocks.Add(id);
                return true;
            }
        };

        SoulSave Book() => data.Get<SoulSave>(SoulSession.Key)!;
        run.Begin(data);
        run.SelectPlayer(521);
        run.Commit(new Dictionary<ushort,Profile>
        {
            [521] = new(4, -31, 7), [147] = new(1, 42, 6), [4059] = new(10, -12, 0)
        }, new Dictionary<ushort,History>
        {
            [521] = new(Talk: 17), [147] = new(Trade: 8), [4059] = new(Repair: 2)
        });
        run.ChooseDream(521, 3);
        run.RecordAction(day, 521, 694, MemoryKind.Betrayal, 1, "전임자의 기억");
        run.RecordAction(day, 147, 5, MemoryKind.Rescue, 2, "후계자의 기억");
        run.Observe(new(521, 7, 1), day, false);
        run.Observe(new(521, 10, null), day, true);
        for (int m=1; m<=6; m++) run.GrowJewels(m, [new(147,0)]);
        Check(run.PendingDream==DreamReview.Fall && Book().DormantDream==7, "전임자의 기존 꿈과 미결 선택");

        var before = saved;
        run.SelectPlayer(0);
        Check(saved==before && Book().DreamHero==521, "조작 장수가 비어 있는 동안 승계 보류");
        rejectSave=true;

        Reject<EngineCallException>(()=>run.SelectPlayer(147));
        rejectSave=false;
        Check(saved==before && unlocks.Count==0 && run.AwaitingSuccession &&
            bridge.Get(147)==new Profile(1,42,6) && bridge.Get(521)==new Profile(3,-31,3),
            "승계 저장 실패 시 두 영혼과 보주 개방 상태 유지");
        run.FinishSuccession();
        Check(!run.AwaitingSuccession && !run.NeedsDream && run.LastPost==null &&
            Book() is { DreamHero:147, DormantDream:6 } && unlocks is [147] &&
            bridge.Get(147)==new Profile(1,42,1) && bridge.Get(521)==new Profile(3,-31,7),
            "후계자의 꿈·선악·보주 적용과 전임자의 보조 꿈 복원");
        Check(run.GetHistory(147)?.Trade==8 && run.GetHistory(147)?.Talk==0 && run.GetHistory(521)?.Talk==17 &&
            run.Recall(147).Any(e=>e.Text=="후계자의 기억") && !run.Recall(147).Any(e=>e.Text=="전임자의 기억") &&
            run.Recall(521).Any(e=>e.Text=="전임자의 기억") && bridge.ReadReaction(147,694)==default &&
            bridge.ReadReaction(521,694).Reason==Recollection.Betrayal, "개인 기억과 원한 분리");
        run.Observe(new(147,1,3),day,false);
        Check(run.GetHistory(147)?.Recoveries==0 && !run.NeedsDream, "전임자의 멸망을 후계자의 재기로 세지 않음");

        var writes=saveWrites;
        run.SelectPlayer(147);
        run.Begin(data);
        run.SelectPlayer(147);
        Check(writes==saveWrites && run.Recall(147,kind:MemoryKind.Succession).Single().Source=="Player.521" &&
            Book().Memories!.Count(m=>m.Text.Contains("장수521"))==1, "재호출과 불러오기 시 승계 기록 중복 방지");
        run.Observe(new(147,10,null),day,true);
        run.ChooseDream(147,2);
        dateReady=false;
        run.SelectPlayer(4059);
        Check(run.AwaitingSuccession && Book().DreamHero==147, "날짜가 준비되지 않으면 승계 보류");
        dateReady=true;
        run.FinishSuccession();
        Check(bridge.Get(147)==new Profile(2,42,6) && bridge.Get(4059)==new Profile(10,-12,10) &&
            Book() is { DreamHero:4059, DormantDream:0 }, "꿈 변경 뒤 추가 장수로 연속 승계");
        run.Begin(data);
        run.SelectPlayer(521);
        Check(bridge.Get(4059)==new Profile(10,-12,0) && bridge.Get(521)==new Profile(3,-31,3) &&
            run.GetHistory(521)?.Talk==17 && !run.NeedsDream, "기존 주인공 복귀와 보조 꿈 0 복원");
        run.End();
        saved=original;
    }
}
