using System.Runtime.CompilerServices;
using S8.Scripting;
using S8.Scripting.Host;

internal static unsafe class DispatchChecks
{
    // 파일이 빠졌거나 main.lua 가 틀린 모드는 사유를 남기고, 고치면 사유가 사라져야 한다.
    // 실행 파일은 모드 폴더 밖(매니저 공용)에 있고 모드 폴더에는 main.lua 만 둔다.
    private static void CheckLoadErrors(DirectoryInfo scripts, string game, NativeApi* api)
    {
        var register = (delegate* unmanaged[Cdecl]<char*, char*, char*, char*, char*, int>)&Entry.Register;
        var send = (delegate* unmanaged[Cdecl]<NativeApi*, int, int, int, int, int>)&Entry.Dispatch;
        var ask = (delegate* unmanaged[Cdecl]<int, char*, int, int>)&Entry.LoadError;
        var mod = scripts.CreateSubdirectory("Lua");
        string script = Path.Combine(mod.FullName, "main.lua");
        string shared = typeof(S8.LuaHost.LuaMod).Assembly.Location;

        int Add(string name, string path)
        {
            fixed (char* id = name, folder = mod.FullName, root = game, assembly = path, type = "S8.LuaHost.LuaMod")
                return register(id, folder, root, assembly, type);
        }

        string Reason(int handle)
        {
            char* text = stackalloc char[512];
            return new string(text, 0, ask(handle, text, 512));
        }

        void Expect(int handle, bool loads, string reason)
        {
            bool loaded = send(api, handle, (int)ScriptEvent.Configure, 0, 0) == 0;
            string actual = Reason(handle);
            if (loaded != loads || (loads ? actual.Length != 0 : !actual.Contains(reason)))
                throw new InvalidOperationException($"불러오기 결과가 다름: {loaded} '{actual}'");
        }

        Expect(Add("missing", Path.Combine(mod.FullName, "S8.LuaHost.dll")), false, "찾지 못했습니다: S8.LuaHost.dll");
        int lua = Add("lua", shared);
        Expect(lua, false, "main.lua");
        File.WriteAllText(script, "menu.add('nowhere', 'x', function() end)");
        Expect(lua, false, "알 수 없는 메뉴 위치");
        File.WriteAllText(script, "log('공용 실행 파일')");
        Expect(lua, true, "");
        if (!File.ReadAllText(Path.Combine(mod.FullName, "lua.log")).Contains("공용 실행 파일"))
            throw new InvalidOperationException("모드 폴더의 main.lua 를 실행하지 않음");
        Console.WriteLine("불러오기 실패 사유와 공용 루아 실행 파일 확인");
    }

    public static int Run()
    {
        var game = Directory.CreateTempSubdirectory("S8Dispatch-");
        var api = new NativeApi { Version = NativeContract.Version, Size = (uint)sizeof(NativeApi),
            Invoke = &LuaChecks.Invoke, Connection = new EngineConnection { Status = ConnectionStatus.Ready,
                Capabilities = NativeCapability.Ui | NativeCapability.GameData } };
        CheckLoadErrors(game.CreateSubdirectory("scripts"), game.FullName, &api);
        return 0;
    }
}
