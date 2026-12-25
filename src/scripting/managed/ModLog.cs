namespace S8;

internal sealed class ModLog(string path)
{
    private readonly Dictionary<string, long> recent = [];

    internal void Write(string message)
    {
        lock (recent)
        {
            long now = Environment.TickCount64;
            if (recent.TryGetValue(message, out long last) && now - last < 10000) return;

            if (recent.Count >= 128) recent.Clear();
            recent[message] = now;

            try
            {
                var file = new FileInfo(path);
                if (file.Exists && file.Length >= 2097152)
                    File.Move(path, path + ".1", true);
                File.AppendAllText(path,
                    $"{DateTimeOffset.Now:yyyy-MM-dd HH:mm:ss.fff} {message}{Environment.NewLine}");
            }
            catch (Exception error) when (error is IOException or UnauthorizedAccessException)
            {
                System.Diagnostics.Trace.WriteLine($"[S8] 로그 기록 실패 {error.GetType().Name} {message}");
            }
        }
    }
}
