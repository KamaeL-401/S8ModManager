using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    static void CheckContest(SoulBridge bridge, WorldSaveData data)
    {
        var original = saved;
        var run = new SoulSession(bridge);
        run.Begin(data);
        run.SelectPlayer(521);
        run.ChooseDream(521, 3);
        run.Commit(new Dictionary<ushort, Profile> { [521]=new(3,20,3), [147]=new(1,-20,1) },
            new Dictionary<ushort, History>());

        var before = saved;
        foreach (var kind in new[] { EventKind.DuelWon, EventKind.DuelLost, EventKind.DuelDraw,
            EventKind.DebateWon, EventKind.DebateLost, EventKind.DebateDraw })
        {
            run.Record([new(521,kind,147)]);
            var match = run.TakeContest(521)!.Value;
            var lines = run.ContestLines(match,false)!;
            bool won = kind is EventKind.DuelWon or EventKind.DebateWon;
            Check(lines[0].Speaker == (won ? 147 : 521) && lines[1].Speaker == (won ? 521 : 147) &&
                lines[0].Text != lines[1].Text && !run.HasContest, "승패에 맞는 발화 순서와 한 번만 출력");
            Check(run.ContestLines(match,true)![0].Text.Contains("원한") ||
                run.ContestLines(match,true)![0].Text.Contains("앙금"), "원수의 대사 우선");
        }

        Check(saved == before,"승패 대화가 원작 기록과 영혼 저장을 변경하지 않음");
        run.Record([new(521,EventKind.DuelWon,521),new(147,EventKind.DebateWon,521)]);
        Check(!run.HasContest,"자기 자신과 다른 주인공의 대결 제외");
        run.Record([new(521,EventKind.DuelDraw,147),new(521,EventKind.DebateLost,147)]);
        Check(run.TakeContest(521)?.Kind == EventKind.DebateLost && !run.HasContest,"연속 승부는 마지막 대결만 표시");
        run.Record([new(521,EventKind.DuelWon,147)]);
        run.SelectPlayer(147);
        Check(!run.HasContest,"주인공 변경 뒤 대결 대사 제거");
        run.End();
        saved = original;
    }
}
