using System.Runtime.InteropServices;
using S8.Scripting;

unsafe class Program
{
    static int owner;
    static int operation;
    static int published;
    static long action;
    static byte[] last = [];

    [UnmanagedCallersOnly(CallConvs = new[] { typeof(System.Runtime.CompilerServices.CallConvCdecl) })]
    static long Invoke(int op, ulong target, long argument, void* data, uint size)
    {
        if (target == 0 && data == null) return ++owner; // NewUiId

        operation = op;
        action = argument;
        if (argument == 0)
        {
            published++;
            last = new ReadOnlySpan<byte>(data, (int)size).ToArray();
        }

        return 0;
    }

    static void Check(bool value) { if (!value) throw new Exception("Scenario tab check failed"); }

    static void Reject(Action test)
    {
        try { test(); } catch (ArgumentException) { return; }
        throw new Exception("Expected validation rejection");
    }

    static void Main()
    {
        var api = new NativeApi { Version = NativeContract.Version, Size = (uint)sizeof(NativeApi),
            Connection = new() { Status = ConnectionStatus.Ready, Capabilities = NativeCapability.Ui },
            Invoke = &Invoke };

        nint previous = Native.Enter(&api);
        try
        {
            Reject(() => ScenarioSelectionTab.Register(new("")));
            Reject(() => ScenarioSelectionTab.Register(new("bad\0label")));
            Reject(() => ScenarioSelectionTab.Register(new("tab", 470, 300)));
            Reject(() => ScenarioSelectionTab.Register(new("tab", Spacing: 75)));
            Check(published == 0);

            var tab = ScenarioSelectionTab.Register(new("유저 시나리오"));
            Check(published == 1 && last.Length == 164 && BitConverter.ToUInt32(last) == 164);
            Check(BitConverter.ToUInt16(last, 8) == 300 && BitConverter.ToUInt16(last, 10) == 470);
            Check(BitConverter.ToInt32(last, 24) == 76 && BitConverter.ToInt32(last, 28) == 80);
            Check(System.Text.Encoding.Unicode.GetString(last, 36, 14) == "유저 시나리오");
            Check(tab.State == ScenarioTabState.Pending && action == 2);
            tab.Update(new("Custom", 400, 450));
            Check(published == 2 && BitConverter.ToUInt16(last, 8) == 400);
            tab.Dispose();
            Check(action == 1);
            tab.Dispose();

            try
            {
                _ = tab.State;
                throw new Exception("Expected disposed rejection");
            }
            catch (ObjectDisposedException) { }
        }
        finally { Native.Leave(previous); }

        Console.WriteLine("Scenario tab managed checks passed");
    }
}
