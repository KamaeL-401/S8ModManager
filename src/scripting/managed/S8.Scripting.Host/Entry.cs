using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Runtime.Loader;
using S8.Scripting;

namespace S8.Scripting.Host;

// JIT mod host. The native manager has already chosen one build per mod id, so
// each registered slot is a distinct mod; Register still refuses a repeated id.
public static unsafe class Entry
{
    private static readonly List<ModSlot> slots = [];

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    public static int Register(char* id, char* modDirectory, char* gameDirectory, char* assembly, char* type)
    {
        try
        {
            if (id == null || modDirectory == null || gameDirectory == null || assembly == null || type == null)
                return (int)ConnectionStatus.InvalidApi;

            var slot = new ModSlot(new string(id), new string(modDirectory), new string(gameDirectory),
                new string(assembly), new string(type));

            if (slots.Any(existing => string.Equals(existing.Id, slot.Id, StringComparison.OrdinalIgnoreCase)))
                return (int)ConnectionStatus.ScriptFailure;

            slots.Add(slot);
            return slots.Count - 1;
        }
        catch (Exception error)
        {
            System.Diagnostics.Trace.WriteLine(error);
            return (int)ConnectionStatus.ScriptFailure;
        }
    }

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    public static int Dispatch(NativeApi* api, int handle, int kind, int owner, int value)
    {
        if (handle < 0 || handle >= slots.Count)
            return (int)ConnectionStatus.InvalidApi;

        var slot = slots[handle];
        // A mod reloads its saved .lua on its own next event, which comes after the mods before it in
        // this round: the trait editor would list the effects as they were. So every mod whose scripts
        // changed reloads first. Only Lua mods have scripts, and they claim no chronicle slots (the one
        // thing the manager owns by the calling mod).
        foreach (var other in slots)
            if (!ReferenceEquals(other, slot) && other.ScriptsChanged())
                ModDispatch.Run(api, () => { other.Resolve(-1); });
        return ModDispatch.Run(api, () => slot.Resolve(kind), kind, owner, value);
    }

    // Why the mod is not running although it was sent a load event, or 0 characters when it runs.
    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    public static int LoadError(int handle, char* text, int capacity)
    {
        if (handle < 0 || handle >= slots.Count || text == null || capacity <= 0)
            return 0;

        string reason = slots[handle].LoadError ?? "";
        int length = Math.Min(reason.Length, capacity);
        reason.AsSpan(0, length).CopyTo(new Span<char>(text, length));
        return length;
    }

    // The manager switched the mod off: stop it now. The slot stays registered and
    // the next load event loads the mod again if it is switched back on.
    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    public static int Unload(NativeApi* api, int handle)
    {
        if (handle < 0 || handle >= slots.Count)
            return (int)ConnectionStatus.InvalidApi;

        var slot = slots[handle];
        return ModDispatch.Run(api, slot.Unload);
    }

    private sealed class ModSlot(string id, string modDirectory, string gameDirectory, string assembly, string type)
    {
        private AssemblyLoadContext? context;
        private IScriptModule? module;
        private Assembly? loadedAssembly;
        private string? loadedIdentity;
        private LiveSource? live;
        private bool swapPending;
        private string? loadedScripts;

        // The same marker S8.Scripting.DeveloperMode writes; read here directly because
        // the shared SDK in scripts may be older than this host.
        private bool developerMode;
        private long developerCheckedAt;
        private bool developerChecked;

        private bool DeveloperModeOn()
        {
            long now = Environment.TickCount64;
            if (!developerChecked || now - developerCheckedAt >= 1000)
            {
                developerMode = File.Exists(Path.Combine(gameDirectory, "scripts", "developer_mode"));
                developerCheckedAt = now;
                developerChecked = true;
            }
            return developerMode;
        }

        private string? scriptStamp;
        private long stampedAt;

        // Listed at most once a second: events can arrive many times a frame.
        private string ScriptStamp()
        {
            long now = Environment.TickCount64;
            if (scriptStamp == null || now - stampedAt >= 1000)
            {
                scriptStamp = string.Join(",", Directory.EnumerateFiles(modDirectory, "*.lua")
                    .Select(file => File.GetLastWriteTimeUtc(file).Ticks).Order());
                stampedAt = now;
            }
            return scriptStamp;
        }

        public string Id { get; } = id;

        private string? loadError;
        // A failed reload that keeps the old module running is not a load failure.
        public string? LoadError => module == null ? loadError : null;

        // A running mod's .lua files were saved since it loaded (developer mode only).
        public bool ScriptsChanged() => module != null && loadedScripts is { Length: > 0 } && DeveloperModeOn() &&
            ScriptStamp() != loadedScripts;

        public void Unload()
        {
            var stopped = module;
            var stoppedContext = context;
            module = null;
            context = null;
            loadedAssembly = null;
            loadedIdentity = null;
            loadedScripts = null;
            loadError = null;
            live = null;
            swapPending = false;
            if (stopped == null)
                return;
            try
            {
                stopped.Disable();
            }
            finally
            {
                stopped.Dispose();
                stoppedContext?.Unload();
            }
        }

        // Live coding: with a source\ folder, edited method bodies apply in place on
        // the next event (hot reload). Otherwise, or for structural edits, a rebuilt
        // assembly replaces the running module on the next open, unless the module
        // holds unsaved state.
        public IScriptModule? Resolve(int kind)
        {
            try
            {
                return ResolveChanges(kind);
            }
            catch (Exception error)
            {
                loadError = File.Exists(assembly) ? Reason(error) : MissingFile(assembly);
                throw;
            }
        }

        private static string MissingFile(string file) => $"파일을 찾지 못했습니다: {Path.GetFileName(file)}";

        private static string Reason(Exception error) => error switch
        {
            FileNotFoundException { FileName: { Length: > 0 } file } => MissingFile(file),
            EngineCallException { Status: ConnectionStatus.ApiVersionMismatch } =>
                "모드의 DLL이 다른 판의 모드 매니저용으로 만들어졌습니다.",
            _ => error.Message
        };

        private IScriptModule? ResolveChanges(int kind)
        {
            if (live != null && loadedAssembly != null && live.HasChanges())
            {
                swapPending |= !live.TryPatch(loadedAssembly, out string reason);
                System.Diagnostics.Trace.WriteLine($"[S8 live] {Id}: {reason}");
            }

            // A saved .lua file reloads the mod on the next event of any kind: a Lua mod
            // may have no menu, so waiting for a load event could mean never.
            // Only in developer mode (the 모드 tab's switch): players never pay for the check.
            bool developing = DeveloperModeOn();
            string scripts = developing ? ScriptStamp() : "";
            if (developing && module != null && loadedScripts == "")
                loadedScripts = scripts; // switched on now: the files as they are become the baseline
            bool scriptsChanged = developing && loadedScripts is { Length: > 0 } && scripts != loadedScripts;
            if (!ModDispatch.IsLoadEvent(kind) && !scriptsChanged)
                return module;

            string manifest = Path.Combine(modDirectory, "mod.json");
            string identity = File.GetLastWriteTimeUtc(assembly).Ticks + ":" + File.GetLastWriteTimeUtc(manifest).Ticks + ":" + scripts;
            bool stale = live != null ? swapPending : identity != loadedIdentity;

            if (module != null && (!stale || !module.CanReload))
                return module;
            if (module == null && !scriptsChanged && !ModDispatch.IsLoadEvent(kind))
                return null;

            if (module == null)
                live = LiveSource.Find(modDirectory, assembly);
            else if (live != null)
                live.Rebuild();

            var next = new ScriptContext(live == null ? assembly : null);
            using var stream = new MemoryStream(live?.Image ?? File.ReadAllBytes(assembly));
            var loaded = next.LoadFromStream(stream);
            var sdk = typeof(IScriptModule).Assembly.GetName();
            var reference = loaded.GetReferencedAssemblies().FirstOrDefault(candidate => candidate.Name == sdk.Name);

            bool compatible = sdk.Version?.Major == 23 && reference?.Version == new Version(21, 0, 0, 0) &&
                Id is "finridori.season-bg" or "s8.sortie-preview" or "s8.traitslots";
            if (reference?.Version != sdk.Version && !compatible)
            {
                next.Unload();
                throw new EngineCallException(ConnectionStatus.ApiVersionMismatch, "LoadMod");
            }

            var replacement = (IScriptModule)Activator.CreateInstance(loaded.GetType(type, throwOnError: true)!)!;

            // A script reload stops the old module first: its effects and menus hold
            // names the new one registers again. A reload that fails is not retried until
            // the next save, or every event would load and fail again.
            if (scriptsChanged)
            {
                Unload();
                loadedScripts = scripts;
            }
            replacement.Initialize(new ModContext(gameDirectory, modDirectory));
            module?.Dispose();
            context?.Unload();
            context = next;
            module = replacement;
            loadedAssembly = loaded;
            loadedIdentity = identity;
            loadedScripts = scripts;
            swapPending = false;
            return module;
        }
    }

    private sealed class ScriptContext(string? path) : AssemblyLoadContext(isCollectible: true)
    {
        private readonly AssemblyDependencyResolver? resolver = path == null ? null : new(path);

        protected override Assembly? Load(AssemblyName name)
        {
            if (name.Name == typeof(IScriptModule).Assembly.GetName().Name)
                return typeof(IScriptModule).Assembly;

            string? dependency = resolver?.ResolveAssemblyToPath(name);

            if (dependency == null)
                return null;

            using var stream = new MemoryStream(File.ReadAllBytes(dependency));

            return LoadFromStream(stream);
        }
    }
}
