using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    static void CheckMemoryHonor(SoulBridge bridge, WorldSaveData data)
    {
        var original = saved;
        var day = new GameDate(192, 4);
        int reads = 0;

        var run = new SoulSession(bridge)
        {
            Honor = id =>
            {
                ++reads;
                return id switch { 217 => 4, 147 => 5, 959 => 10, 5021 => 11,
                    _ => throw new InvalidOperationException() };
            }
        };

        using var old = new MemoryStream();
        using (var writer =
            new BinaryWriter(new System.IO.Compression.ZLibStream(old,
                System.IO.Compression.CompressionLevel.Fastest, true)))
        {
            writer.Write((byte)1);
            writer.Write7BitEncodedInt(1);
            writer.Write((ushort)191);
            writer.Write((byte)3);
            writer.Write((byte)MemoryKind.Rescue);
            writer.Write((ushort)5021);
            writer.Write("Legacy");
            writer.Write("Completed");
            writer.Write("구원");
            writer.Write7BitEncodedInt(0);
        }

        data.Set(SoulSession.Key,
            new SoulSave(1, bridge.Defaults(), [], MemoryArchive: new() { [521] = old.ToArray() }));
        run.Begin(data);
        Check(bridge.ReadReaction(521,5021).Trust == 6 && reads == 0, "이전 기억은 현재 의리와 무관하게 복원");

        foreach (ushort id in new ushort[] { 217, 147, 959, 5021 })
        {
            run.RecordAction(day, 35, id, MemoryKind.Rescue, 0, "구원");
            run.RecordAction(day, 35, id, MemoryKind.Release, 0, "석방");
            run.RecordAction(day, 987, id, MemoryKind.Release, 0, "석방");
            run.RecordAction(day, 694, id, MemoryKind.Betrayal, 0, "배신");
            run.RecordAction(day, 736, id, MemoryKind.Grudge, 0, "가족 처형");
            run.RecordAction(day, 736, id, MemoryKind.Release, 0, "석방");
        }

        run.RecordAction(day, 521, 147, MemoryKind.Visit, 1, "문안");
        run.Begin(data);
        Check(reads == 24 && bridge.ReadReaction(521,5021).Trust == 6,
            "재압축한 이전 기억 보존과 복원 시 의리 재조회 방지");

        foreach (ushort id in new ushort[] { 217, 147, 959, 5021 })
        {
            int band = id == 217 ? -1 : id == 5021 ? 1 : 0;
            var rescue = bridge.ReadReaction(35,id);
            Check(rescue.Trust == 6 + 2 * band && bridge.ReadReaction(987,id).Trust == 4 + 2 * band &&
                bridge.ReadReaction(694,id).Trust == -8 - 2 * band &&
                bridge.ReadReaction(736,id).Trust == -10 - 2 * band &&
                run.Debts(id).Single(e => e.Officer == 35).HonorBand == band, $"의리 구간별 은혜와 원한 보존 {id}");
            Check(MarchLedger.Judge(id,new(0,0,0),3,false,150,100,30,false,rescue,1,false,resistance:4).Side == band,
                $"구원받은 장수의 의리별 출진 찬반 {id}");
        }

        run.End();
        saved = original;
    }

    static void CheckMorality(SoulBridge bridge, WorldSaveData data, WorldSaveData other, string path)
    {
        var original = saved;
        var day = new GameDate(192, 4);
        int lookups = 0;

        var run = new SoulSession(bridge)
        {
            Today = () => day,
            ExecutionKin = (victim, executor) =>
            {
                ++lookups;
                return victim == 35 && executor == 521 ? [217, 959] : [];
            }
        };

        run.LoadRules(path);
        run.Begin(data);
        run.Commit(new Dictionary<ushort, Profile>
        {
            [521] = new(3, 0, 3), [987] = new(3, 0, 3), [959] = new(3, 99, 3),
            [217] = new(3, -98, 3), [147] = new(3, 0, 3)
        }, new Dictionary<ushort, History>());
        SoulEvent[] decisions = [
            new(521, EventKind.Release, 5021), new(521, EventKind.Release, 5021),
            new(521, EventKind.Release, 147), new(521, EventKind.Execution, 35),
            new(521, EventKind.Execution, 521), new(521, EventKind.Release, 5201),
            new(521, EventKind.ChronicleRun, 558)
        ];
        rejectSave = true;

        Reject<EngineCallException>(() => run.Record(decisions));
        rejectSave = false;
        Check(!run.Recall(521).Any() && bridge.Get(521)?.Good == 0 && bridge.ReadReaction(521,217) == default,
            "처분 저장 실패 시 선악과 기억 유지");
        run.Record(decisions);
        run.Begin(data);
        run.Record(decisions);
        Check(lookups == 2 && data.Get<SoulSave>(SoulSession.Key)!.Memories!.Length == 3 &&
            bridge.ReadReaction(521, 217) == new Reaction(521,217,Recollection.Grudge,-10) &&
            bridge.ReadReaction(959, 521) == new Reaction(521,959,Recollection.Grudge,-10) &&
            bridge.ReadReaction(35,521) == default && bridge.ReadReaction(521,987) == default,
            "처형 당시 친족 복원과 무관한 장수 제외 및 기록서 중복 방지");
        Check(bridge.Get(521)?.Good == -4 && run.Recall(521).Count() == 5 &&
            run.Recall(5021).Single().Kind == MemoryKind.Release, "일괄 석방과 처형 대상별 계산 및 복원");
        day = new GameDate(192, 5);
        run.Record(decisions);
        Check(bridge.Get(521)?.Good == 2, "다음 달 재석방만 반영");
        run.Record([new(521, EventKind.ChronicleDone, 558), new(147, EventKind.ChronicleDone, 558),
            new(521, EventKind.ChronicleDone, 574), new(521, EventKind.ChronicleDone, 619),
            new(521, EventKind.ChronicleDone, 907), new(521, EventKind.ChronicleDone, 735)]);
        run.Begin(data);
        run.Record([new(217, EventKind.ChronicleDone, 558)]);
        Check(bridge.Get(521)?.Good == 8 && bridge.Get(987)?.Good == -16 && run.GetHistory(987)?.Betrayals == 2 &&
            bridge.Get(959)?.Good == 100 && bridge.Get(217)?.Good == -100,
            "연의전 당사자별 증감과 중복 방지 및 상하한");
        run.RecordAction(day, 147, 521, MemoryKind.Relief, 1, "구원했다.");
        other.Set("s8.pungun.duel-promise.v3", new { Year = 192, Month = 5, Hero = 521, Officer = 147,
            Kind = 3, Done = true, Completion = Guid.NewGuid() });
        run.CheckPromise();
        run.Begin(data);
        run.CheckPromise();
        Check(bridge.Get(147)?.Good == 4 && bridge.Get(521)?.Good == 10, "전장 구원과 약속 이행의 행위자 구분 및 복원");
        run.SelectPlayer(521);
        SoulEvent[] autonomous = [new(987, EventKind.Release, 147), new(987, EventKind.Execution, 694),
            new(147, EventKind.Release, 5021)];
        run.Record(autonomous);
        run.Begin(data);
        run.Record(autonomous);
        Check(bridge.Get(521)?.Good == 10 && bridge.Get(987)?.Good == -23 && bridge.Get(147)?.Good == 7 &&
            run.Recall(987, 694, MemoryKind.Execution).Single().Officer == 987 &&
            run.Recall(147, 5021, MemoryKind.Release).Single().Officer == 147,
            "같은 달 같은 포로라도 처분 군주별로 선악과 기억을 분리하고 복원");
        run.Record([new(521, EventKind.Event, 216), new(521, EventKind.Event, 221),
            new(521, EventKind.Event, 217), new(521, EventKind.Tavern, 577),
            new(521, EventKind.Tavern, 579), new(521, EventKind.Tavern, 582), new(521, EventKind.Tavern, 583)]);
        Check(bridge.Get(521)?.Good == 17, "일반 사건 두 건과 의뢰 네 건 및 중립 사건");
        other.Set("spouse-chronicle-4036", new { Stage = 2, Choice = 1, ChoiceHero = 521 });
        foreach (int partner in new[] { 4034, 4038, 4053 })
            other.Set($"spouse-chronicle-{partner}", new { Stage = 2, Choice = 2, ChoiceHero = 521 });
        run.ReconcileChoices();
        run.Begin(data);
        run.ReconcileChoices();
        Check(bridge.Get(521)?.Good == 22, "배우자 선택 네 건과 재접속 중복 방지");
        run.Record([new(521, EventKind.ChronicleDone, 526), new(521, EventKind.ChronicleDone, 529)]);
        Check(bridge.Get(521)?.Good == 18, "속죄 요구와 악덕관리 묵인 기본값");
        run.Record([new(521, EventKind.Release, 217)]);
        run.Begin(data);

        var grudge = run.Debts(217).Single(e => e.Officer == 521);
        var grace = run.Debts(147).Single(e => e.Officer == 521);
        Check(grudge.Kind == MemoryKind.Grudge && grudge.Source == "Execution.35" &&
            grace.Kind == MemoryKind.Release && grace.Month == 5 && run.Visitors().Contains((ushort)147) &&
            !run.Debts(521).Any(e => e.Officer == 217 || e.Officer == 147),
            "석방 후 원한 보존과 최신 은혜의 문안·구원 방향");
        Check(MarchLedger.Judge(217,new(0,0,0),3,false,150,100,30,false,
            bridge.ReadReaction(217,521),grudge.Sequence,false) is { Side:-1, First:MarchReason.Grudge } &&
            MarchLedger.Judge(147,new(0,0,0),3,false,150,100,30,false,
            bridge.ReadReaction(147,521),grace.Sequence,false) is { Side:1, First:MarchReason.Release },
            "가족 처형과 석방에 따른 평정 찬반");
        run.End();
        saved = original;
    }
}
