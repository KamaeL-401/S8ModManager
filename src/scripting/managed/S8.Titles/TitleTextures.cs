using System.IO.Compression;

namespace S8.Titles;

internal sealed class TitleTextures : IDisposable
{
    private readonly ZipArchive? archive;
    private readonly Dictionary<string, ZipArchiveEntry> entries = new(StringComparer.OrdinalIgnoreCase);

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

    public byte[] Read(string path)
    {
        if (!entries.TryGetValue(Path.GetFullPath(path), out var entry))
            return File.ReadAllBytes(path);
        lock (entries)
        {
            var bytes = new byte[checked((int)entry.Length)];
            using var source = entry.Open();
            source.ReadExactly(bytes);
            return bytes;
        }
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
            archive?.Dispose();
    }
}
