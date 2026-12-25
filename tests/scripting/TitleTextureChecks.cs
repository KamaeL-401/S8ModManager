using S8.Titles;
using System.Reflection;
using System.Text;

internal static class TitleTextureChecks
{
    public static int Run(string directory)
    {
        using var textures = new TitleTextures(directory);
        string folder = Path.Combine(directory, "assets", "textures");

        foreach (string name in new[] { "empty", "number-normal-2", "panel-normal-2",
                     "number-rare-1", "panel-rare-1", "number-rare-2", "panel-rare-2", "number-rare-3",
                     "panel-rare-3" })
        {
            string path = Path.Combine(folder, $"battle-group-{name}.g1t");
            string caption = name == "empty" ? "전투단" : "";
            var raw = textures.Read(path);
            var image = textures.BattleImage(path, caption) ?? throw new InvalidDataException(name);
            var data = (byte[])image.GetType()
                .GetField("Data", BindingFlags.Instance | BindingFlags.NonPublic)!.GetValue(image)!;
            if (!ReferenceEquals(image, textures.BattleImage(path, caption)) ||
                BitConverter.ToInt32(data) != raw.Length || !data.AsSpan(4, raw.Length).SequenceEqual(raw) ||
                !data.AsSpan(4 + raw.Length).SequenceEqual(Encoding.Unicode.GetBytes(caption + '\0')))
                throw new InvalidDataException(name);
        }

        Console.WriteLine("명판과 부대 표시 9개 원본 및 재사용 확인");
        string[] paths = [Path.Combine(directory, "reform-bloom", "reform-info.g1t"),
            .. new[] { "", "-mid", "-dim" }.Select(s => Path.Combine(folder, $"scheme-card-chain{s}.g1t"))];
        foreach (var path in paths)
            if (!textures.Screen(path).SequenceEqual(textures.Read(path))) throw new InvalidDataException(path);

        foreach (bool shared in new[] { false, true })
        {
            long start = GC.GetAllocatedBytesForCurrentThread();
            long count = 0;
            for (int i = 0; i < 20; ++i)
                foreach (var path in paths)
                    count += shared ? textures.Screen(path).Length : textures.Read(path).Length;
            long allocated = GC.GetAllocatedBytesForCurrentThread() - start;
            Console.WriteLine($"{(shared ? "재사용" : "직접 읽기")} 20회 자료 {count}바이트 할당 {allocated}바이트");
        }

        foreach (var path in textures.Find(folder, "scheme-card-"))
            if (!textures.Screen(path).SequenceEqual(textures.Read(path))) throw new InvalidDataException(path);
        foreach (var path in paths)
            if (!textures.Screen(path).SequenceEqual(textures.Read(path))) throw new InvalidDataException(path);
        Console.WriteLine("책략 그림 순회 및 재열람 일치");

        return 0;
    }
}
