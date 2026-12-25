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
    private static readonly Dictionary<string, DeveloperMarker> markers = new(StringComparer.OrdinalIgnoreCase);

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    public static int Register(char* id, char* modDirectory, char* gameDirectory, char* assembly, char* type)
    {
        try
        {
            if (id == null || modDirectory == null || gameDirectory == null || assembly == null || type == null)
                return (int)ConnectionStatus.InvalidApi;

            string root = new(gameDirectory);
            if (!markers.TryGetValue(root, out var marker))
                markers.Add(root, marker = new DeveloperMarker(root));
            var slot = new ModSlot(new string(id), new string(modDirectory), root,
                new string(assembly), new string(type), marker);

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
        slot.Marker.Refresh();
        if (slot.Marker.Enabled)
        {
            foreach (var other in slots)
                if (other != slot && other.Marker == slot.Marker && other.ScriptsChanged())
                    ModDispatch.Run(api, other.ReloadScripts);
        }

        return ModDispatch.Run(api, slot, static (target, eventKind) => target.Resolve(eventKind), kind, owner, value);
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

    // 같은 게임의 모드는 개발 모드 표식과 확인 시점을 공유한다.
    private sealed class DeveloperMarker(string root)
    {
        private readonly string path = Path.Combine(root, "scripts", "developer_mode");
        private long nextCheck;
        public bool Enabled { get; private set; }

        public void Refresh()
        {
            long now = Environment.TickCount64;
            if (now < nextCheck)
                return;

            Enabled = File.Exists(path);
            nextCheck = now + 1000;
        }
    }

    private sealed class ModSlot(string id, string modDirectory, string gameDirectory, string assembly, string type,
        DeveloperMarker marker)
    {
        public DeveloperMarker Marker { get; } = marker;
        private static readonly AssemblyName sdk = typeof(IScriptModule).Assembly.GetName();
        private AssemblyLoadContext? context;
        private IScriptModule? module;
        private Assembly? loadedAssembly;
        private string? loadedIdentity;
        private LiveSource? live;
        private bool swapPending;
        private string? loadedScripts;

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

        // A running mod's .lua files were saved since it loaded (developer mode only).
        public bool ScriptsChanged() => module != null && loadedScripts is { Length: > 0 } &&
            ScriptStamp() != loadedScripts;

        public void ReloadScripts() => Resolve(-1);

        public void Unload()
        {
            var stopped = module;
            var stoppedContext = context;
            module = null;
            context = null;
            loadedAssembly = null;
            loadedIdentity = null;
            loadedScripts = null;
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
        public IScriptModule? Resolve(int kind) =>
            live == null && !Marker.Enabled && !ModDispatch.IsLoadEvent(kind) ? module : ResolveChanges(kind);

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
            bool developing = Marker.Enabled;
            string scripts = developing ? ScriptStamp() : "";
            if (developing && module != null && loadedScripts == "")
                loadedScripts = scripts; // switched on now: the files as they are become the baseline
            bool scriptsChanged = developing && loadedScripts is { Length: > 0 } && scripts != loadedScripts;
            if (!ModDispatch.IsLoadEvent(kind) && !scriptsChanged)
                return module;

            string manifest = Path.Combine(modDirectory, "mod.json");
            string identity = File.GetLastWriteTimeUtc(assembly).Ticks + ":" + File.GetLastWriteTimeUtc(manifest).Ticks
                + ":" + scripts;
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
            var reference =
                loaded.GetReferencedAssemblies().FirstOrDefault(static candidate => candidate.Name == sdk.Name);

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
