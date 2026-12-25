using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    static void CheckDreamChange(SoulBridge bridge, WorldSaveData data)
    {
        var original = saved;
        var day = new GameDate(192, 4);
        var run = new SoulSession(bridge) { Today = () => day };
        run.Begin(data);
        run.SelectPlayer(521);
        run.Observe(new(521,7,1), day, false);
        run.Observe(new(521,10,null), day, false);
        Check(run.FirstDream && run.PendingDream == DreamReview.None, "첫 선택 전에 재선택을 예약하지 않음");
        run.ChooseDream(521, 10);

        var prior = bridge.Get(521)!.Value;
        var other = bridge.Get(147);
        run.Observe(new(521,3,1), day, false);
        run.Observe(new(521,7,1), day, false);
        run.Observe(new(521,7,2), day, false);
        Check(!run.NeedsDream, "사관·좌천·이적은 재선택 제외");

        Reject<InvalidOperationException>(() => run.ChooseDream(521, 0));
        rejectSave = true;
        Reject<EngineCallException>(() => run.Observe(new(521,10,null), day, false));
        rejectSave = false;
        Check(!run.NeedsDream && run.LastPost?.Force==2, "재야 전환 저장 실패 시 직전 소속 유지");
        run.Observe(new(521,10,null), day, false);
        Check(run.PendingDream==DreamReview.Leave && run.CurrentDream==10 && !run.FirstDream,
            "재야 전환 후 은둔 카드에서 시작");

        var pending = saved;
        run.Begin(data);
        run.SelectPlayer(147);
        Check(!run.NeedsDream, "다른 주인공에게 재선택 기회가 넘어가지 않음");
        saved = pending;
        run.Begin(data);
        run.SelectPlayer(521);
        Check(run.NeedsDream && run.PendingDream==DreamReview.Leave, "선택 전 저장·불러오기");

        Reject<InvalidOperationException>(() => run.ChooseDream(147, 1));
        run.ChooseDream(521,10);
        run.Observe(new(521,10,null), day, false);
        Check(!run.NeedsDream && bridge.Get(521)==prior &&
            run.Recall(521).Count(e=>e.Source=="Dream.Leave" && e.Text.Contains("지켰다"))==1,
            "현재 꿈 유지와 재호출 방지");
        run.Observe(new(521,7,3), day, false);
        run.Observe(new(521,10,null), day, true);
        run.Observe(new(521,1,4), day, false);
        Check(run.PendingDream==DreamReview.Fall && run.GetHistory(521) is { Falls:1, Recoveries:1 },
            "멸망 우선 처리와 재기 이후 선택 보존");
        rejectSave = true;

        Reject<EngineCallException>(() => run.ChooseDream(521, 0));
        rejectSave = false;
        Check(run.NeedsDream && bridge.Get(521)==prior && !run.Recall(521).Any(e=>e.Source=="Dream.Fall"),
            "꿈 변경 저장 실패 시 기존 꿈·기회 보존");
        run.ChooseDream(521,0);
        run.Begin(data);
        run.SelectPlayer(521);
        Check(!run.NeedsDream && bridge.Get(521)==new Profile(0,prior.Good,0) && bridge.Get(147)==other &&
            run.Recall(521).Single(e=>e.Source=="Dream.Fall").Text.Contains("「은둔」에서 「왕좌」") &&
            run.GetHistory(521) is { Falls:1, Recoveries:1, Demotions:1 },
            "왕좌로 변경 후 선악·기억·다른 장수 보존");

        Reject<InvalidOperationException>(() => run.ChooseDream(521, 5));
        run.Observe(new(521,7,5), day, true);
        Check(run.PendingDream==DreamReview.Fall, "다음 세력 멸망 시 다시 선택 가능");
        run.End();
        saved=original;
    }
}
