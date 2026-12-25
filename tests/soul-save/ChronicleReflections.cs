using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    static void CheckChronicleReflections(SoulBridge bridge, WorldSaveData data)
    {
        var lines = ChronicleReflections.Lines;
        Check(lines.Count == 144 && lines.Values.Select(x => x.Text).Distinct().Count() == 144 &&
            lines.Values.GroupBy(x => x.Category).OrderBy(g => g.Key).Select(g => g.Count())
                .SequenceEqual(new[] { 47, 38, 24, 21, 14 }), "공용 연의전 144건 분류와 고유 첫 문장");

        foreach (ushort stage in lines.Keys)
        {
            var variants = new HashSet<string>();
            for (byte dream = 0; dream < 11; dream++)
                variants.Add(ChronicleReflections.Compose(stage, new(dream, 0, dream), Recollection.None));
            bool appointment = stage is 540 or 541 or 936 or 937;
            Check(variants.Count == (appointment ? 11 : 1) &&
                variants.All(text => text.StartsWith(lines[stage].Text) &&
                    text.Split('\n').Length == (appointment ? 2 : 1) &&
                    text.Split('\n').All(row => row.Length <= 32)), $"사건 {stage} 취임 포부와 본문 길이");
        }

        foreach (ushort stage in new ushort[] { 539, 691, 693, 697, 701, 705, 709, 713, 929 })
            Check(Enum.GetValues<Recollection>().All(memory =>
                ChronicleReflections.Compose(stage, new(8, 30, 0), memory) == lines[stage].Text &&
                ChronicleReflections.Compose(stage, new(5, -30, 0), memory) == lines[stage].Text),
                $"연애·혼인 사건 {stage}의 감정선 유지");
        Check(ChronicleReflections.Compose(691, default, default).Contains("낭자군") &&
            ChronicleReflections.Compose(688, default, default).Contains("산적") &&
            ChronicleReflections.Compose(734, default, default).Contains("손을 떼자"),
            "각본의 해산·약초·구출 포기 반영");
        foreach (ushort number in new ushort[] { 3, 7, 10, 13, 61, 75, 125, 147, 357, 382 })
            Check(Enumerable.Range(0, 11)
                .All(d => GeneralReflections.Compose(number, "본문", new((byte)d, 0, 0), default)
                == "본문"), $"일반 사건 {number}에 무관한 포부 생략");
        string Line(ushort stage, sbyte good, Recollection memory = Recollection.None) =>
            ChronicleReflections.Compose(stage, new(0, good, 0), memory);
        Check(Line(529,20) != Line(529,-20) && Line(529,19) == Line(529,-19) &&
            Line(526,0,Recollection.Release) != Line(526,0), "선악 경계와 실제 석방 경험");

        var original = saved;
        var run = new SoulSession(bridge) { Today = () => new GameDate(192, 4) };
        run.Begin(data);
        run.SelectPlayer(521);
        run.ChooseDream(521, 3);
        run.Record([new(521,EventKind.ChronicleRun,501), new(521,EventKind.ChronicleDone,558),
            new(521,EventKind.ChronicleQuiet,502), new(521,EventKind.ChronicleDone,502),
            new(147,EventKind.ChronicleDone,503)]);
        Check(!run.HasReflection && run.GetHistory(521)?.Events?["ChronicleDone.502"] == 1,
            "실행 중·역사·결과만 보기·다른 장수 제외와 완료 기록 유지");
        rejectSave = true;

        Reject<EngineCallException>(() => run.Record([new(521,EventKind.ChronicleDone,501)]));
        rejectSave = false;
        Check(!run.HasReflection, "저장 실패 시 대사 보류");
        run.Record([new(521,EventKind.ChronicleDone,501), new(521,EventKind.ChronicleDone,501),
            new(147,EventKind.Release,521), new(521,EventKind.ChronicleDone,526)]);
        Check(run.TakeReflection(521)!.StartsWith(lines[501].Text) &&
            run.TakeReflection(521) == Line(526,0,Recollection.Release) && !run.HasReflection,
            "여러 사건의 순서와 은혜 반영 및 중복 방지");
        run.Record([new(521,EventKind.ChronicleDone,505)]);
        run.SelectPlayer(147);
        Check(!run.HasReflection, "주인공 변경 시 전임자 대사 제거");
        run.Begin(data);
        run.SelectPlayer(521);
        run.Record([new(521,EventKind.ChronicleDone,501)]);
        Check(!run.HasReflection, "불러오기 뒤 완료한 대사 반복 방지");

        var general =
            Enumerable.Range(1, 1200).Select(n => GeneralReflections.Line((ushort)n)).OfType<string>().ToArray();
        Check(general.Length == 287 && general.Distinct().Count() == 287 && general.All(s => s.Length <= 32),
            "일반 사건 287개 첫 문장과 길이");
        var allReflections = lines.Values.Select(x => x.Text).Concat(general).ToArray();
        var varied = new bool[allReflections.Length];

        for (ushort id = 1; id <= 1000; id++)
        {
            int changes = 0;
            for (int i = 0; i < allReflections.Length; i++)
            {
                var source = allReflections[i];
                var spoken = OfficerReflections.Apply(id, source);
                if (spoken.Length is 0 or > 32 || spoken.Contains('\n'))
                    throw new InvalidOperationException($"장수 {id}의 사건 독백 길이 오류: {spoken}");
                if (spoken == source) continue;

                changes++;
                varied[i] = true;
            }

            Check(changes > 0, $"장수 {id}의 독백 적용");
        }

        Check(varied.All(v => v), "공용 연의전과 일반 사건 431건의 화법 분기");
        foreach (var originalLine in new[] { Line(526,0,Recollection.Release), Line(529,-20), Line(540,0) })
        {
            var replies = Enumerable.Range(1, 1000)
                .Select(id => OfficerReflections.Apply((ushort)id, originalLine).Split('\n')).ToArray();
            Check(replies.All(pair => pair is [{ Length: > 0 and <= 32 }, { Length: > 0 and <= 32 }]) &&
                replies.Select(pair => pair[1]).Distinct().Count() >= 4 && replies[655][1] != replies[439][1],
                "기억·선악·취임 독백의 장수별 뒷말과 길이");
            Check(OfficerReflections.Apply(1001, originalLine) == originalLine, "명부 밖 장수의 독백 유지");
        }

        run.Record([new(521,EventKind.Event,163), new(521,EventKind.Event,195), new(521,EventKind.Event,345),
            new(521,EventKind.EventQuiet,40), new(147,EventKind.Event,41)]);
        Check(!run.HasReflection && run.GetHistory(521)?.Events?["Event.40"] == 1,
            "역사·부재·결말·보조 각본·다른 장수 제외");
        rejectSave = true;
        Reject<EngineCallException>(() => run.Record([new(521,EventKind.Event,41)]));
        rejectSave = false;
        Check(!run.HasReflection, "일반 사건 저장 실패 시 미출력");
        run.Record([new(521,EventKind.Event,41), new(521,EventKind.Event,42)]);
        Check(run.TakeReflection(521) == GeneralReflections.Line(42) && !run.HasReflection,
            "연속 일반 사건은 마지막 한 건만 표시");
        run.Record([new(521,EventKind.Event,285)]);
        Check(run.TakeReflection(521)!.Contains("결박"), "앞서 석방된 기억을 일반 사건에 반영");
        run.Record([new(521,EventKind.Event,43), new(521,EventKind.ChronicleDone,503),
            new(521,EventKind.Event,44)]);
        Check(run.TakeReflection(521)!.StartsWith(lines[503].Text) && !run.HasReflection,
            "같은 화면에서 연의전 우선");
        run.Begin(data);
        run.SelectPlayer(521);
        run.Record([new(521,EventKind.Event,42)]);
        Check(!run.HasReflection && run.GetHistory(521)?.Events?["Event.42"] == 2,
            "다시 불러온 뒤 일반 사건 횟수는 유지하고 독백은 반복하지 않음");
        Check(Enumerable.Range(0,11).Select(d => GeneralReflections.Compose(179,"뜻",new((byte)d,0,0),default))
            .Distinct().Count() == 11 && GeneralReflections.Compose(87,"선물",new(0,20,0),default) !=
            GeneralReflections.Compose(87,"선물",new(0,-20,0),default), "입지 맹세의 꿈과 뇌물 사건의 선악 분기");
        run.End();
        saved = original;
    }
}
