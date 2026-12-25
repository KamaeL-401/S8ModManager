using S8.Titles;
using static S8.Titles.TitleLineages;

internal static class TitleAffinityChecks
{
    internal static void Run(string output)
    {
        var pools = All.Select(lineage => new[] { lineage }).Prepend(All).ToArray();
        int[] stats = new int[5];
        var picks = new byte[5200 * pools.Length * 4 * 2];
        int offset = 0;
        TitleAffinity.Choose(All, stats, false, 1, 1);

        long start = GC.GetAllocatedBytesForCurrentThread();
        long ticks = System.Diagnostics.Stopwatch.GetTimestamp();

        for (int id = 1; id <= 5200; id++)
        {
            for (int j = 0; j < stats.Length; j++)
                stats[j] = id % 5 == 0 ? 85 : (id * (17 + j * 2) + j * j) % 101;
            foreach (var pool in pools)
                for (int mode = 0; mode < 4; mode++)
                {
                    int rank = 1 + mode % 2;
                    var (lineage, title) = TitleAffinity.Choose(pool, stats, mode >= 2, rank, id);
                    if (title.Rank != rank) throw new InvalidOperationException("위명 단계 불일치");

                    picks[offset++] = checked((byte)Array.IndexOf(All, lineage));
                    picks[offset++] = checked((byte)Array.IndexOf(lineage.Titles, title));
                }
        }

        var elapsed = System.Diagnostics.Stopwatch.GetElapsedTime(ticks);
        long bytes = GC.GetAllocatedBytesForCurrentThread() - start;
        File.WriteAllBytes(output, picks);
        Console.WriteLine($"위명 선택 {offset / 2}건 할당 {bytes}바이트 {elapsed.TotalMilliseconds:F3}밀리초");
    }
}
