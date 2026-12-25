using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using S8.Scripting;
using S8.Titles;
using S8.ManagerMod;

internal static unsafe class SettingsRefreshChecks
{
    private static string catalog = "21\t69A67ED1\ns8.manager\t관리\t1\tjit\t1\tloaded\t\t21\t\t\t\n";
    private static int owners, registrations, firstChoice, rowCount;

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    private static long Invoke(int operation, ulong target, long argument, void* data, uint bytes)
    {
        switch ((Operation)operation)
        {
            case Operation.NewUiId: return ++owners;
            case Operation.ReadModList:
                catalog.AsSpan().TryCopyTo(new Span<char>(data, (int)bytes / 2));
                return catalog.Length;
            case Operation.SetOptionsTab:
                registrations++;
                rowCount = ((int*)data)[1];
                firstChoice = ((int*)((nint*)data)[2])[1];
                return 0;
            default: return (int)ConnectionStatus.InvalidApi;
        }
    }

    public static int Run(bool before)
    {
        var dir = Directory.CreateTempSubdirectory("s8-options-");
        var root = dir.FullName;
        var assets = Directory.CreateDirectory(Path.Combine(root, "assets", "data")).FullName;
        foreach (var file in new[] { "rules.json", "balance.json", "technique-balance.json" })
            File.Copy(Path.Combine("src/scripting/managed/S8.Titles/assets", file), Path.Combine(assets, file));

        var api = new NativeApi { Version = NativeContract.Version, Size = (uint)sizeof(NativeApi),
            Connection = new() { Capabilities = NativeCapability.GameData | NativeCapability.Ui }, Invoke = &Invoke };
        var previous = Native.Enter(&api);

        try
        {
            const BindingFlags flags = BindingFlags.Instance | BindingFlags.NonPublic;
            var manager = new ManagerMod();
            var title = new TitleMod();
            foreach (var mod in new ScriptMod[] { manager, title })
                typeof(ScriptMod).GetProperty(nameof(ScriptMod.Context))!.SetValue(mod, new ModContext(root, root));

            var refresh = typeof(ManagerMod).GetMethod("Refresh", flags)!.CreateDelegate<Action>(manager);
            var register = typeof(TitleMod).GetMethod("RegisterSettingsTab", flags)!.CreateDelegate<Action>(title);
            var change = typeof(TitleMod).GetMethod("OnSettingChanged", flags)!.CreateDelegate<Action<int, int>>(title);

            foreach (var action in new[] { refresh, register })
            {
                action();
                int count = registrations;
                long start = GC.GetAllocatedBytesForCurrentThread();
                for (int i = 0; i < 100; i++) action();

                long allocated = GC.GetAllocatedBytesForCurrentThread() - start;
                Console.WriteLine($"{action.Method.Name} 100회 재등록 {registrations-count}회 할당 {allocated}바이트");
                if (!before && count != registrations) throw new InvalidOperationException("중복 등록");
            }

            if (before) return 0;

            void Changed(Action action)
            {
                int count = registrations;
                action();
                action();
                if (registrations != count + 1) throw new InvalidOperationException("변경 시 한 번 등록");
            }

            int initialRows = rowCount;
            change(0, 1);
            Changed(register);
            if (firstChoice != 1) throw new InvalidOperationException("개인값 반영");

            File.AppendAllText(Path.Combine(assets, "balance.json"), " ");
            Changed(register);
            string map = Path.Combine(Directory.CreateDirectory(Path.Combine(root, "map-test")).FullName,
                "campaign.s8map");
            File.WriteAllBytes(map, []);
            Changed(register);
            if (rowCount != initialRows + 1) throw new InvalidOperationException("지도 항목");

            File.Delete(map);
            Changed(register);
            catalog += $"extra\t추가\t1\tjit\t1\tloaded\t\t21\t\t\t{new string('a', 8200)}\n";
            Changed(refresh);
            if (rowCount != 5) throw new InvalidOperationException("모드 추가");

            catalog = catalog.Replace("extra\t추가", "extra\t변경");
            Changed(refresh);
            UpdateCheck.Set(root, false);
            Changed(refresh);
            CheatLink.Set(root, false);
            Changed(refresh);
            Console.WriteLine("모드 목록·개인값·배포 파일·지도·갱신·치트 연결 변경 확인");

            return 0;
        }
        finally
        {
            Native.Leave(previous);
            dir.Delete(true);
        }
    }
}
