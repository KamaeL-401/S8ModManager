using System.Runtime.CompilerServices;
using S8.Scripting;
using S8.Scripting.Host;

// 별도 실행에서만 호스트에 두 모드를 등록한다. 각 모드는 독립된 로드 문맥에서 실행된다.
public sealed class DispatchProbe : IScriptModule
{
    private string log = "";
    private string id = "";

    public void Initialize(ModContext context)
    {
        log = Path.Combine(context.GameDirectory, "order.txt");
        id = Path.GetFileName(context.ModDirectory);
        File.AppendAllText(log, "+" + id);
    }

    public void Dispatch(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.Select && owner == 7 && value == 42)
            File.AppendAllText(log, ">" + id);
    }

    public void Dispose() => File.AppendAllText(log, "-" + id);
}

internal static unsafe class DispatchChecks
{
    public static int Run()
    {
        var game = Directory.CreateTempSubdirectory("S8Dispatch-");
        var scripts = game.CreateSubdirectory("scripts");
        string log = Path.Combine(game.FullName, "order.txt");
        string input = Path.Combine(scripts.FullName, "B", "test.lua");
        string marker = Path.Combine(scripts.FullName, "developer_mode");
        File.WriteAllText(marker, "");

        var register = (delegate* unmanaged[Cdecl]<char*, char*, char*, char*, char*, int>)&Entry.Register;
        var send = (delegate* unmanaged[Cdecl]<NativeApi*, int, int, int, int, int>)&Entry.Dispatch;
        var api = new NativeApi { Version = NativeContract.Version, Size = (uint)sizeof(NativeApi),
            Connection = new EngineConnection { Status = ConnectionStatus.Ready } };

        foreach (string name in new[] { "A", "B" })
        {
            var mod = scripts.CreateSubdirectory(name);
            if (name == "B") File.WriteAllText(input, "-- first");

            fixed (char* id = name, folder = mod.FullName, root = game.FullName,
                   assembly = typeof(DispatchProbe).Assembly.Location, type = nameof(DispatchProbe))
            {
                int handle = register(id, folder, root, assembly, type);
                if (handle < 0 || send(&api, handle, (int)ScriptEvent.Configure, 0, 0) != 0)
                    throw new InvalidOperationException("시험 모드 등록 실패");
            }
        }

        File.SetLastWriteTimeUtc(input, DateTime.UtcNow.AddMinutes(1));
        Thread.Sleep(1100);
        if (send(&api, 0, (int)ScriptEvent.Select, 7, 42) != 0 || File.ReadAllText(log) != "+A+B-B+B>A")
            throw new InvalidOperationException("변경된 모드가 먼저 다시 로드되지 않음");

        int sequence = 0;
        Action<int> handlers = n => sequence = n;
        handlers += n => sequence = sequence * 10 + n;
        Action notify = () => sequence *= 10;
        notify += () => sequence++;

        for (int pass = 0; pass < 2; pass++)
        {
            long start = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; i++)
            {
                if (send(&api, 0, (int)ScriptEvent.Select, 0, 0) != 0)
                    throw new InvalidOperationException("사건 전달 실패");

                ModDispatch.Raise(handlers, 3, "값");
                ModDispatch.Raise(notify, "알림");
                if (sequence != 331) throw new InvalidOperationException("처리기 순서 오류");
            }

            long bytes = GC.GetAllocatedBytesForCurrentThread() - start;
            Console.WriteLine($"전달 1만 회와 알림 2만 회 할당 {bytes}바이트");
            if (pass == 1 && bytes > 4096) throw new InvalidOperationException("반복 전달 중 할당 증가");
        }

        File.Delete(marker);
        File.SetLastWriteTimeUtc(input, DateTime.UtcNow.AddMinutes(2));
        Thread.Sleep(1100);
        if (send(&api, 0, (int)ScriptEvent.Select, 7, 42) != 0 || File.ReadAllText(log) != "+A+B-B+B>A>A")
            throw new InvalidOperationException("개발 모드를 꺼도 스크립트를 다시 읽음");

        if (Environment.GetEnvironmentVariable("S8_MEASURE_DETECTION") == "1")
        {
            for (int count = 2; count <= 16; ++count)
            {
                if (count > 2)
                {
                    string name = $"Extra{count}";
                    var mod = scripts.CreateSubdirectory(name);

                    fixed (char* id = name, folder = mod.FullName, root = game.FullName,
                           assembly = typeof(DispatchProbe).Assembly.Location, type = nameof(DispatchProbe))
                    {
                        int handle = register(id, folder, root, assembly, type);
                        if (handle < 0 || send(&api, handle, (int)ScriptEvent.Configure, 0, 0) != 0)
                            throw new InvalidOperationException("추가 모드 등록 실패");
                    }
                }

                if (count is not (2 or 16))
                    continue;
                for (int round = 0; round < 6; ++round)
                {
                    long start = System.Diagnostics.Stopwatch.GetTimestamp();
                    for (int i = 0; i < 500000; ++i)
                        if (send(&api, 0, (int)ScriptEvent.Select, 0, 0) != 0)
                            throw new InvalidOperationException("사건 전달 실패");
                    var elapsed = System.Diagnostics.Stopwatch.GetElapsedTime(start);
                    Console.WriteLine($"모드 {count}개 사건 50만 회 {elapsed.TotalMilliseconds:F3}밀리초");
                }
            }
        }

        string beforeEnable = File.ReadAllText(log);
        File.WriteAllText(marker, "");
        Thread.Sleep(1100);
        if (send(&api, 0, (int)ScriptEvent.Select, 7, 42) != 0 ||
            File.ReadAllText(log) != beforeEnable + "-B+B>A")
            throw new InvalidOperationException("개발 모드 재활성화 시 변경 반영 순서 오류");

        Console.WriteLine("개발 모드 전환 및 스크립트 변경 반영 순서 확인");
        game.Delete(recursive: true);
        return 0;
    }
}
