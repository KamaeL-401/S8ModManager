using System.IO.Compression;
using S8.Scripting;

namespace S8.Titles;

internal sealed class TitleTextures : IDisposable
{
    private readonly ZipArchive? archive;
    private readonly Dictionary<string, ZipArchiveEntry> entries = new(StringComparer.OrdinalIgnoreCase);
    private readonly Dictionary<(string Path, string Caption), BattleGroupImage> battleImages = [];

    private const int ScreenLimit = 8 * 1024 * 1024;
    private readonly Dictionary<string, byte[]> screens = new(StringComparer.OrdinalIgnoreCase);
    private readonly Queue<string> screenOrder = [];
    private int screenBytes;

    public TitleTextures(string modDirectory)
    {
        string pack = Path.Combine(modDirectory, "assets", "pungun-textures.zip");
        if (!File.Exists(pack))
            return;

        archive = ZipFile.OpenRead(pack);
        try
        {
            foreach (var entry in archive.Entries)
                entries.Add(Path.GetFullPath(entry.FullName, modDirectory), entry);
        }
        catch
        {
            archive.Dispose();
            throw;
        }
    }

    public bool Exists(string path) => entries.ContainsKey(Path.GetFullPath(path)) || File.Exists(path);

    public BattleGroupImage? BattleImage(string path, string caption = "")
    {
        lock (entries)
        {
            var key = (path, caption);
            if (battleImages.TryGetValue(key, out var cached)) return cached;

            if (entries.TryGetValue(Path.GetFullPath(path), out var entry))
            {
                using var source = entry.Open();
                return battleImages[key] = new(source, checked((int)entry.Length), caption);
            }

            if (!File.Exists(path)) return null;

            using var file = File.OpenRead(path);
            return battleImages[key] = new(file, checked((int)file.Length), caption);
        }
    }

    // 바로 그리는 압축 묶음의 그림만 공유한다. 편집용 낱개 파일은 매번 다시 읽는다.
    public ReadOnlySpan<byte> Screen(string path)
    {
        string key = Path.GetFullPath(path);
        if (!entries.TryGetValue(key, out var entry)) return File.ReadAllBytes(path);

        lock (entries)
        {
            if (screens.TryGetValue(key, out var cached)) return cached;

            var bytes = ReadEntry(entry);
            if (bytes.Length > ScreenLimit) return bytes;

            while (screenBytes + bytes.Length > ScreenLimit)
            {
                string oldest = screenOrder.Dequeue();
                screenBytes -= screens[oldest].Length;
                screens.Remove(oldest);
            }

            screens.Add(key, bytes);
            screenOrder.Enqueue(key);
            screenBytes += bytes.Length;

            return bytes;
        }
    }

    public byte[] Read(string path)
    {
        if (!entries.TryGetValue(Path.GetFullPath(path), out var entry))
            return File.ReadAllBytes(path);
        lock (entries)
            return ReadEntry(entry);
    }

    private static byte[] ReadEntry(ZipArchiveEntry entry)
    {
        var bytes = new byte[checked((int)entry.Length)];
        using var source = entry.Open();
        source.ReadExactly(bytes);

        return bytes;
    }

    public IEnumerable<string> Find(string folder, string prefix)
    {
        string directory = Path.GetFullPath(folder);
        var packed = entries.Keys.Where(path =>
            string.Equals(Path.GetDirectoryName(path), directory, StringComparison.OrdinalIgnoreCase) &&
            Path.GetFileName(path).StartsWith(prefix, StringComparison.OrdinalIgnoreCase));
        var loose = Directory.Exists(directory) ? Directory.GetFiles(directory, prefix + "*.g1t") : [];

        return packed.Union(loose, StringComparer.OrdinalIgnoreCase);
    }

    public void Dispose()
    {
        lock (entries)
        {
            screens.Clear();
            screenOrder.Clear();
            screenBytes = 0;
            battleImages.Clear();
            archive?.Dispose();
        }
    }
}
