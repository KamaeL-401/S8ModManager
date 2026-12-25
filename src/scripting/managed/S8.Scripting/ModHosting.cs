namespace S8.Scripting;

// The C ABI guard shared by the JIT host and AOT mod exports.
public static unsafe partial class ModDispatch
{
    public static bool IsLoadEvent(int kind) => (ScriptEvent)kind is ScriptEvent.Open or ScriptEvent.Configure;

    // resolve runs with the engine API entered, so module initialization may call the engine.
    public static int Run(NativeApi* api, Func<IScriptModule?> resolve, int kind, int owner, int value) =>
        Run(api, resolve, static (get, _) => get(), kind, owner, value);

    public static int Run<TState>(NativeApi* api, TState state, Func<TState, int, IScriptModule?> resolve,
        int kind, int owner, int value)
    {
        if (api == null)
            return (int)ConnectionStatus.InvalidApi;

        if (api->Version != NativeContract.Version || api->Size != sizeof(NativeApi))
            return (int)ConnectionStatus.ApiVersionMismatch;

        if (api->Connection.Status != ConnectionStatus.Ready)
            return (int)api->Connection.Status;

        nint previous = Native.Enter(api);

        try
        {
            var module = resolve(state, kind);

            if (module == null)
                return (int)ConnectionStatus.ScriptFailure;

            if ((ScriptEvent)kind == ScriptEvent.CityIncomeRequested &&
                module is ScriptMod script && script.World.CanSkipIncome)
                return 0;

            long started = System.Diagnostics.Stopwatch.GetTimestamp();
            module.Dispatch((ScriptEvent)kind, owner, value);
            DispatchTiming.Note(started, module, (ScriptEvent)kind, owner, value);

            return 0;
        }
        catch (Exception error)
        {
            // No managed exception may unwind through the C ABI into game code.
            Report($"{(ScriptEvent)kind} {owner} {value}", error);
            return error is EngineCallException binding
                ? (int)binding.Status
                : (int)ConnectionStatus.ScriptFailure;
        }
        finally
        {
            Native.Leave(previous);
        }
    }
}

public static unsafe partial class ModDispatch
{
    private const int ReportLimit = 20;
    private static int reported;

    // A handler that throws ends its event without a word, and the handlers after it do not run. The first
    // few failures of a run go to scripts\mod_manager.log beside the game (the manager's own log) so they can be found.
    internal static void Report(string what, Exception error)
    {
        System.Diagnostics.Trace.WriteLine(error);
        int count = Interlocked.Increment(ref reported);
        if (count > ReportLimit)
            return;

        try
        {
            string log = Path.Combine(AppContext.BaseDirectory, "scripts", "mod_manager.log");
            if (!Directory.Exists(Path.GetDirectoryName(log)))
                return;

            string more =
                count == ReportLimit ? $"{Environment.NewLine}[모드 예외] 이번 실행에서는 더 적지 않습니다." : "";
            File.AppendAllText(log,
                $"[모드 예외] {DateTime.Now:HH:mm:ss} {what}{Environment.NewLine}{error}{more}{Environment.NewLine}");
        }
        catch (Exception failure) when (failure is IOException or UnauthorizedAccessException)
        {
            System.Diagnostics.Trace.WriteLine(failure);
        }
    }

    // Raises a notification to every subscriber: one that throws is reported and the ones after it still
    // run. A stale session is not a handler's failure (the game replaced its world under the event), so it
    // ends the event as before.
    internal static void Raise<T>(Action<T>? handlers, T argument, string what)
    {
        if (handlers == null)
            return;
        foreach (var handler in Delegate.EnumerateInvocationList(handlers))
        {
            long started = System.Diagnostics.Stopwatch.GetTimestamp();
            try
            {
                handler(argument);
            }
            catch (Exception error) when (error is not EngineCallException { Status: ConnectionStatus.StaleSession })
            {
                Report(what, error);
            }

            DispatchTiming.Note(started, what, handler);
        }
    }

    internal static void Raise(Action? handlers, string what)
    {
        if (handlers == null)
            return;
        foreach (var handler in Delegate.EnumerateInvocationList(handlers))
        {
            long started = System.Diagnostics.Stopwatch.GetTimestamp();
            try
            {
                handler();
            }
            catch (Exception error) when (error is not EngineCallException { Status: ConnectionStatus.StaleSession })
            {
                Report(what, error);
            }

            DispatchTiming.Note(started, what, handler);
        }
    }

    // Runs a host action (such as stopping a module) with the engine API entered.
    public static int Run(NativeApi* api, Action action)
    {
        if (api == null)
            return (int)ConnectionStatus.InvalidApi;

        nint previous = Native.Enter(api);
        try
        {
            action();
            return 0;
        }
        catch (Exception error)
        {
            Report("host action", error);
            return error is EngineCallException binding ? (int)binding.Status : (int)ConnectionStatus.ScriptFailure;
        }
        finally
        {
            Native.Leave(previous);
        }
    }
}

// Backing state for a NativeAOT mod. The mod exports S8ModLoad and S8ModDispatch
// and forwards them here; the manager calls S8ModLoad once before any event.
public static unsafe class AotModHost<TModule> where TModule : IScriptModule, new()
{
    private static ModContext? context;
    private static TModule? module;

    public static int Load(char* modDirectory, char* gameDirectory)
    {
        if (modDirectory == null || gameDirectory == null || context != null)
            return (int)ConnectionStatus.InvalidApi;

        context = new ModContext(new string(gameDirectory), new string(modDirectory));
        return 0;
    }

    public static int Dispatch(NativeApi* api, int kind, int owner, int value) =>
        ModDispatch.Run(api, () =>
        {
            if (module == null && context != null && ModDispatch.IsLoadEvent(kind))
            {
                var created = new TModule();
                created.Initialize(context);
                module = created;
            }

            return module;
        }, kind, owner, value);

    // Switched off by the manager: the next load event creates the module again.
    public static int Unload(NativeApi* api) =>
        ModDispatch.Run(api, () =>
        {
            var stopped = module;
            module = default;
            if (stopped == null)
                return;

            try
            {
                stopped.Disable();
            }
            finally
            {
                stopped.Dispose();
            }
        });
}
