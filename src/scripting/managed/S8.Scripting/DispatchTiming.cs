using System.Diagnostics;

namespace S8.Scripting;

// 렉 찾기용 시간 기록: 게임이 모드를 부른 한 번(이벤트)과 그 안의 처리기 하나하나가 SlowMs 를 넘기면
// scripts\mod_timing.log 에 걸린 시간과 이름을 적는다. 게임 스레드에서 불리므로 여기서 오래 걸리면 그대로 프레임이 멈춘다.
internal static class DispatchTiming
{
    private const double SlowMs = 8;
    private static readonly object gate = new();

    internal static void Note(long started, IScriptModule module, ScriptEvent kind, int owner, int value)
    {
        double ms = Stopwatch.GetElapsedTime(started).TotalMilliseconds;
        if (ms >= SlowMs)
            Write(ms, $"{module.GetType().Name} {kind} {owner} {value}");
    }

    internal static void Note(long started, string what, Delegate handler)
    {
        double ms = Stopwatch.GetElapsedTime(started).TotalMilliseconds;
        if (ms >= SlowMs)
            Write(ms, $"{what} {handler.Method.DeclaringType?.Name}.{handler.Method.Name}");
    }

    private static void Write(double ms, string what)
    {
        try
        {
            string log = Path.Combine(AppContext.BaseDirectory, "scripts", "mod_timing.log");
            lock (gate)
                File.AppendAllText(log, $"{DateTime.Now:HH:mm:ss.fff} {ms,8:F1}ms {what}{Environment.NewLine}");
        }
        catch (Exception failure) when (failure is IOException or UnauthorizedAccessException)
        {
            Trace.WriteLine(failure);
        }
    }
}
