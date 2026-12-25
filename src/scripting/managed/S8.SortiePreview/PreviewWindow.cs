using System.Runtime.InteropServices;

namespace S8.SortiePreview;

internal sealed unsafe class PreviewWindow : IDisposable
{
    private const uint TimerMessage = 0x113, DestroyMessage = 0x82;
    private const uint RemoveMessage = 0x8000 + 0x532;
    private const nuint SubclassId = 0x53385056;
    private static readonly WindowSubclass Callback = Dispatch;
    private static readonly WindowSubclass PaintCallback = Paint;
    private readonly object sync = new();

    private readonly Func<(bool Changed, PreviewFrame? Frame)> refresh;
    private readonly MessageHook attachHook;
    private readonly Timer discovery;
    private nint owner, pendingOwner, pendingHook;
    private bool disposed;
    private GCHandle handle;
    private nint panel;
    private int lastWidth, lastHeight, panelHeight;
    private bool shown;
    private PreviewFrame? frame;

    internal PreviewWindow(Func<(bool Changed, PreviewFrame? Frame)> refresh)
    {
        this.refresh = refresh;
        attachHook = AttachOnWindowThread;
        discovery = new Timer(_ => FindGameWindow(), null, 0, 500);
    }

    private void FindGameWindow()
    {
        lock (sync)
        {
            if (disposed || owner != 0)
                return;
            if (pendingHook != 0)
            {
                if (IsWindow(pendingOwner))
                    return;
                ClearHook();
            }

            EnumWindows((window, _) =>
            {
                uint thread = GetWindowThreadProcessId(window, out uint process);
                if (process != (uint)Environment.ProcessId || !IsWindowVisible(window))
                    return true;

                Span<char> name = stackalloc char[64];
                fixed (char* buffer = name)
                    if (GetClassName(window, buffer, name.Length) is var length &&
                        !name[..length].SequenceEqual("KT_SANGOKUSHI8R_WINDOW"))
                        return true;

                // The manager can initialize mods on a different thread from the game window.
                pendingHook = SetWindowsHookEx(3, attachHook, 0, thread);
                if (pendingHook != 0)
                {
                    pendingOwner = window;
                    if (!PostMessage(window, 0, 0, 0))
                        ClearHook();
                }

                return false;
            }, 0);
        }
    }

    private nint AttachOnWindowThread(int code, nuint argument, nint data)
    {
        lock (sync)
        {
            if (code >= 0 && pendingHook != 0 &&
                GetWindowThreadProcessId(pendingOwner, out _) == GetCurrentThreadId())
            {
                nint window = pendingOwner;
                ClearHook();
                handle = GCHandle.Alloc(this);
                if (SetWindowSubclass(window, Callback, SubclassId, GCHandle.ToIntPtr(handle)))
                {
                    owner = window;
                    if (SetTimer(window, SubclassId, 80, 0) == 0)
                        Remove();
                }
                else
                    handle.Free();
            }
        }

        return CallNextHookEx(0, code, argument, data);
    }

    private void ClearHook()
    {
        UnhookWindowsHookEx(pendingHook);
        pendingHook = 0;
        pendingOwner = 0;
    }

    public void Dispose()
    {
        nint window;
        lock (sync)
        {
            disposed = true;
            discovery.Dispose();
            if (pendingHook != 0)
                ClearHook();
            window = owner;
        }

        if (window != 0)
            SendMessage(window, RemoveMessage, SubclassId, 0);
    }

    private static nint Dispatch(nint window, uint message, nuint argument, nint data, nuint id, nint reference)
    {
        var view = (PreviewWindow)GCHandle.FromIntPtr(reference).Target!;
        if (message == TimerMessage && argument == id)
        {
            try { view.Tick(); }
            catch (Exception error)
            {
                System.Diagnostics.Trace.WriteLine(error);
                view.Remove();
            }

            return 0;
        }

        if (message == DestroyMessage || (message == RemoveMessage && argument == id))
        {
            view.Remove();
            if (message == RemoveMessage)
                return 0;
        }

        return DefSubclassProc(window, message, argument, data);
    }

    private void Tick()
    {
        var (changed, next) = refresh();
        if (changed)
            frame = next;
        if (frame == null || GetForegroundWindow() != owner || IsIconic(owner))
        {
            if (shown)
                ShowWindow(panel, 0);
            shown = false;
            return;
        }

        Point origin = default;
        if (!GetClientRect(owner, out Rect client) || !ClientToScreen(owner, ref origin))
            return;

        bool created = panel == 0;
        if (created)
        {
            panel = CreateWindowEx(0x080800A0, "STATIC", "", 0x80800000, 0, 0, 0, 0, owner, 0, 0, 0);
            if (panel == 0)
                return;

            if (!SetWindowSubclass(panel, PaintCallback, SubclassId, GCHandle.ToIntPtr(handle)))
            {
                DestroyWindow(panel);
                panel = 0;
                return;
            }

            SetLayeredWindowAttributes(panel, 0, 255, 2);
        }

        int width = client.Right * 46 / 100;
        if (created || changed || width != lastWidth || client.Bottom != lastHeight)
        {
            lastWidth = width;
            lastHeight = client.Bottom;
            panelHeight = PreviewDrawing.Draw(0, width, lastHeight, frame);
            InvalidateRect(panel, 0, false);
        }

        int x = origin.X + client.Right * 48 / 100;
        int y = origin.Y + client.Bottom * 85 / 100 - panelHeight;
        SetWindowPos(panel, 0, x, y, width, panelHeight, 0x50);
        shown = true;
    }

    private static nint Paint(nint window, uint message, nuint argument, nint data, nuint id, nint reference)
    {
        if (message == 0x14)
            return 1;
        if (message != 0x0F)
            return DefSubclassProc(window, message, argument, data);

        var view = (PreviewWindow)GCHandle.FromIntPtr(reference).Target!;
        nint dc = BeginPaint(window, out PaintState paint);
        if (dc != 0 && view.frame is { } current)
            PreviewDrawing.Draw(dc, view.lastWidth, view.lastHeight, current);
        EndPaint(window, ref paint);

        return 0;
    }

    private void Remove()
    {
        lock (sync)
        {
            KillTimer(owner, SubclassId);
            RemoveWindowSubclass(owner, Callback, SubclassId);
            if (panel != 0)
                DestroyWindow(panel);
            handle.Free();
            owner = panel = 0;
            shown = false;
            lastWidth = lastHeight = 0;
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct Rect { public int Left, Top, Right, Bottom; }

    [StructLayout(LayoutKind.Sequential)]
    private struct Point { public int X, Y; }

    [StructLayout(LayoutKind.Sequential)]
    private struct PaintState
    {
        public nint Dc;
        public int Erase;
        public Rect Bounds;
        public int Restore, Update;
        public fixed byte Reserved[32];
    }

    [DllImport("user32")] private static extern bool InvalidateRect(nint window, nint rect, bool erase);
    [DllImport("user32")] private static extern nint BeginPaint(nint window, out PaintState paint);
    [DllImport("user32")] private static extern bool EndPaint(nint window, ref PaintState paint);

    private delegate bool EnumWindow(nint window, nint argument);
    private delegate nint MessageHook(int code, nuint argument, nint data);
    private delegate nint WindowSubclass(nint window, uint message, nuint argument, nint data, nuint id,
        nint reference);

    [DllImport("kernel32")] private static extern uint GetCurrentThreadId();
    [DllImport("user32")] private static extern bool EnumWindows(EnumWindow callback, nint argument);
    [DllImport("user32")] private static extern bool IsWindow(nint window);
    [DllImport("user32")] private static extern uint GetWindowThreadProcessId(nint window, out uint process);
    [DllImport("user32", EntryPoint = "GetClassNameW")] private static extern int GetClassName(nint window, char* name,
        int length);
    [DllImport("user32", EntryPoint = "SetWindowsHookExW")] private static extern nint SetWindowsHookEx(int kind,
        MessageHook callback, nint module, uint thread);
    [DllImport("user32")] private static extern bool UnhookWindowsHookEx(nint hook);
    [DllImport("user32")] private static extern nint CallNextHookEx(nint hook, int code, nuint argument, nint data);
    [DllImport("user32", EntryPoint = "PostMessageW")] private static extern bool PostMessage(nint window, uint message,
        nuint argument, nint data);
    [DllImport("user32")] private static extern bool IsWindowVisible(nint window);
    [DllImport("user32")] private static extern bool IsIconic(nint window);
    [DllImport("user32")] private static extern nint GetForegroundWindow();
    [DllImport("user32")] private static extern bool GetClientRect(nint window, out Rect rect);
    [DllImport("user32")] private static extern bool ClientToScreen(nint window, ref Point point);
    [DllImport("user32")] private static extern nuint SetTimer(nint window, nuint id, uint interval, nint callback);
    [DllImport("user32")] private static extern bool KillTimer(nint window, nuint id);
    [DllImport("user32", EntryPoint = "SendMessageW")] private static extern nint SendMessage(nint window, uint message,
        nuint arg, nint data);
    [DllImport("user32", EntryPoint = "CreateWindowExW",
        CharSet = CharSet.Unicode)] private static extern nint CreateWindowEx(uint extended, string type, string text,
        uint style, int x, int y, int w, int h, nint parent, nint menu, nint instance, nint parameter);
    [DllImport("user32")] private static extern bool DestroyWindow(nint window);
    [DllImport("user32")] private static extern bool ShowWindow(nint window, int command);
    [DllImport("user32")] private static extern bool SetLayeredWindowAttributes(nint window, uint color, byte alpha,
        uint flags);
    [DllImport("user32")] private static extern bool SetWindowPos(nint window, nint order, int x, int y, int w, int h,
        uint flags);
    [DllImport("comctl32")] private static extern bool SetWindowSubclass(nint window, WindowSubclass callback,
        nuint id, nint data);
    [DllImport("comctl32")] private static extern bool RemoveWindowSubclass(nint window,
        WindowSubclass callback, nuint id);
    [DllImport("comctl32")] private static extern nint DefSubclassProc(nint window, uint message,
        nuint argument, nint data);
}
