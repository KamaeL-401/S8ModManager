using System.Runtime.InteropServices;

namespace S8.Scripting;

public enum ScenarioTabState { Pending, Applied, UnsupportedVersion, CodeMismatch, Conflict, Disabled }

// One additional tab below Fantasy. Policy belongs to the script; native UI and hooks
// belong to a generator DLL implementing scenario_tab_bridge.h, not to the manager.
public sealed record ScenarioTabOptions(string Label, ushort FirstFile = 300, ushort LastFile = 470,
    int X = 28, int Y = 124, int Width = 248, int Height = 76, int Spacing = 80, int TitleHeight = 46)
{
    internal void Validate()
    {
        if (string.IsNullOrWhiteSpace(Label) || Label.Length > 63 || Label.Contains('\0'))
            throw new ArgumentException("Tab label must contain 1–63 UTF-16 characters without NUL.", nameof(Label));
        if (FirstFile > LastFile)
            throw new ArgumentOutOfRangeException(nameof(FirstFile));
        if (X is < 0 or > 8192 || Y is < 0 or > 8192 || Width is < 1 or > 4096 ||
            Height is < 1 or > 4096 || Spacing < Height || Spacing > 4096 || TitleHeight < 1 || TitleHeight > Height)
            throw new ArgumentOutOfRangeException(nameof(Width), "Invalid tab bounds or spacing.");
    }
}

// Call within game callbacks (normally GameSetup.Configure/Dispose). Registration
// only publishes a request: Pending is not evidence that a generator is connected.
public sealed unsafe class ScenarioSelectionTab : IDisposable
{
    private readonly int owner;
    private bool disposed;

    private ScenarioSelectionTab(int owner) => this.owner = owner;

    public static ScenarioSelectionTab Register(ScenarioTabOptions options)
    {
        ArgumentNullException.ThrowIfNull(options);
        options.Validate();
        int owner = Native.NewUiId();
        Publish(owner, options);

        return new ScenarioSelectionTab(owner);
    }

    public ScenarioTabState State
    {
        get
        {
            ObjectDisposedException.ThrowIf(disposed, this);
            return (ScenarioTabState)Native.Call(Operation.ScenarioTab, (ulong)owner, 2);
        }
    }

    // A changed request takes effect at the provider's next safe UI creation point.
    public void Update(ScenarioTabOptions options)
    {
        ObjectDisposedException.ThrowIf(disposed, this);
        ArgumentNullException.ThrowIfNull(options);
        options.Validate();
        Publish(owner, options);
    }

    public void Dispose()
    {
        if (disposed)
            return;
        Native.Call(Operation.ScenarioTab, (ulong)owner, 1);
        disposed = true;
    }

    private static void Publish(int owner, ScenarioTabOptions options)
    {
        var config = new Config
        {
            Size = (uint)sizeof(Config), Version = 1, FirstFile = options.FirstFile, LastFile = options.LastFile,
            X = options.X, Y = options.Y, Width = options.Width, Height = options.Height,
            Spacing = options.Spacing, TitleHeight = options.TitleHeight
        };

        options.Label.AsSpan().CopyTo(new Span<char>(config.Label, 64));
        Native.Call(Operation.ScenarioTab, (ulong)owner, data: &config, bytes: (uint)sizeof(Config));
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct Config
    {
        public uint Size, Version;
        public ushort FirstFile, LastFile;
        public int X, Y, Width, Height, Spacing, TitleHeight;
        public fixed char Label[64];
    }
}
