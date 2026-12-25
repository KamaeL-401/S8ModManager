using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using S8.Scripting;

// Each mod has its own GameWorld, so its own WorldSaveData, over one save blob per game.
internal static unsafe class WorldSaveChecks
{
    private static byte[] saved = [];
    private static int writes;

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    private static long Invoke(int operation, ulong target, long argument, void* data, uint bytes)
    {
        if (operation == 44) // ReadWorldSaveData
        {
            if (data == null)
                return saved.Length;
            saved.CopyTo(new Span<byte>(data, (int)bytes));
            return 0;
        }

        if (operation == 45) // StageWorldSaveData
        {
            writes++;
            saved = new ReadOnlySpan<byte>(data, (int)bytes).ToArray();
            return 0;
        }

        return (int)ConnectionStatus.InvalidApi;
    }

    public static int Run()
    {
        int checks = 0;
        void Check(bool value, string message)
        {
            if (!value)
                throw new Exception(message);
            ++checks;
        }

        saved = [];
        NativeApi api = new()
        {
            Version = NativeContract.Version,
            Size = (uint)sizeof(NativeApi),
            Connection = new() { Capabilities = NativeCapability.GameData },
            Invoke = &Invoke
        };

        nint previous = Native.Enter(&api);
        try
        {
            // No setup types in the core library, so the worlds only hold save data.
            using var first = new GameWorld(scriptAssembly: typeof(int).Assembly);
            using var second = new GameWorld(scriptAssembly: typeof(int).Assembly);
            first.BeginSession(90);
            second.BeginSession(90);

            var firstData = first.SaveData;
            var secondData = second.SaveData;
            firstData.Set("first.value", 1);
            secondData.Set("second.value", 2);
            Check(secondData.Get<int>("first.value") == 1, "A mod reads what another mod saved after it loaded");
            firstData.Set("first.value", 3);

            using var reloaded = new GameWorld(scriptAssembly: typeof(int).Assembly);
            reloaded.BeginSession(90);
            Check(reloaded.SaveData.Get<int>("first.value") == 3 && reloaded.SaveData.Get<int>("second.value") == 2,
                "Saving one mod's value keeps every other mod's value");

            int oldLength = saved.Length;
            var firstSource = firstData.GetElement("first.value");
            Check(firstSource.Equals(firstData.GetElement("first.value")), "변경 없는 원본 재사용");
            secondData.Set("first.value", 7);
            Check(!firstSource.Equals(firstData.GetElement("first.value")), "같은 길이의 외부 변경 후 원본 교체");
            Check(saved.Length == oldLength && firstData.Get<int>("first.value") == 7,
                "다른 모드가 길이를 바꾸지 않고 수정한 내용 반영");
            int[] source = [1, 2, 3];
            firstData.Set("items", source);
            source[0] = 9;

            var copy = firstData.Get<int[]>("items")!;
            Check(copy[0] == 1, "저장한 뒤 원본 변경은 반영하지 않음");
            copy[0] = 8;
            Check(firstData.Get<int[]>("items")![0] == 1, "반환한 자료를 수정해도 다음 조회와 독립");

            var titles = Enumerable.Range(1, 500).ToDictionary(i => (ushort)i,
                i => new S8.Titles.TitleMod.OfficerTitle(i, "위명", ["해금"]) { PrivateSoldiers = 50 });
            titles[ushort.MaxValue] = titles[500];
            firstData.Set("titles", titles);
            var titleSource = firstData.GetElement("titles");
            long otherRead = GC.GetAllocatedBytesForCurrentThread();
            var otherSource = secondData.GetElement("titles");
            otherRead = GC.GetAllocatedBytesForCurrentThread() - otherRead;
            Console.WriteLine($"다른 모드의 위명 원본 첫 조회 할당 {otherRead}바이트");
            Check(otherSource.GetProperty("245").GetProperty("Points").GetInt32() == 245,
                "다른 모드에서 같은 저장 원본 읽기");

            var original = saved;
            firstData.Set("year", 216);
            Check(titleSource.Equals(firstData.GetElement("titles")), "연도만 바꾸면 위명 원본 유지");
            firstData.Set("titles", titles);

            var separate = saved;
            saved = original;
            int beforePair = writes;
            firstData.SetPair("year", 216, "titles", titles);
            Check(writes == beforePair + 1 && saved.AsSpan().SequenceEqual(separate),
                "시작 연도와 위명을 한 번에 저장해도 기존 자료와 일치");

            var entry = firstData.GetEntry<S8.Titles.TitleMod.OfficerTitle>("titles", ushort.MaxValue)!;
            entry.Unlocked![0] = "수정";
            Check(firstData.GetEntry<S8.Titles.TitleMod.OfficerTitle>("titles", ushort.MaxValue)?.Unlocked![0]
                == "해금" &&
                firstData.GetEntry<S8.Titles.TitleMod.OfficerTitle>("titles", 501) == null,
                "다섯 자리 번호, 독립 사본, 누락 장수");
            int titleSize = saved.Length;
            titles[245] = titles[245] with { PrivateSoldiers = 51 };
            secondData.Set("titles", titles);
            Check(saved.Length == titleSize &&
                firstData.GetEntry<S8.Titles.TitleMod.OfficerTitle>("titles", 245)?.PrivateSoldiers == 51,
                "다른 모드의 같은 길이 변경 반영");

            foreach (bool single in new[] { false, true })
            {
                long baseline = GC.GetAllocatedBytesForCurrentThread();
                int points = 0;
                for (int i = 0; i < 100; i++)
                    points += single ? firstData.GetEntry<S8.Titles.TitleMod.OfficerTitle>("titles", 245)!.Points
                        : firstData.Get<Dictionary<ushort, S8.Titles.TitleMod.OfficerTitle>>("titles")![245].Points;
                long bytes = GC.GetAllocatedBytesForCurrentThread() - baseline;
                Check(points == 24500, "위명 점수 일치");
                Console.WriteLine($"{(single ? "개별" : "전체")} 위명 100회 할당 {bytes}바이트");
            }

            saved = [];
            Check(firstData.GetEntry<S8.Titles.TitleMod.OfficerTitle>("titles", 245) == null,
                "빈 저장에서 위명 초기화");
            Check(firstData.Get<int[]>("items") is null, "빈 저장으로 전환");
            secondData.Set("padding", new string('x', 128 * 1024));
            secondData.Set("count", 42);
            Check(firstData.Get<int>("count") == 42 && firstData.Get<int[]>("items") is null,
                "빈 저장을 거친 후 크기가 다른 자료 읽기");
            firstData.Get<int>("count");

            long start = System.Diagnostics.Stopwatch.GetTimestamp();
            long before = GC.GetAllocatedBytesForCurrentThread();
            int sum = 0;
            for (int i = 0; i < 1000; ++i)
                sum += firstData.Get<int>("count");

            long allocated = GC.GetAllocatedBytesForCurrentThread() - before;
            var elapsed = System.Diagnostics.Stopwatch.GetElapsedTime(start);
            Console.WriteLine(
                $"저장 {saved.Length}바이트 1000회 조회 합계 {sum}, 할당 {allocated}바이트, {elapsed.TotalMilliseconds:F3}밀리초");
            Check(sum == 42000 && allocated < saved.Length, "같은 자료 반복 조회 시 원본 크기의 배열 재할당 방지");
        }
        finally
        {
            Native.Leave(previous);
        }

        return checks;
    }
}
