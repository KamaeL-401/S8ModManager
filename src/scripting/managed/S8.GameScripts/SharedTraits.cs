using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json.Nodes;
using S8.Scripting;

namespace S8.GameScripts;

// Only use native table access for the exact builds verified below.
internal sealed unsafe class SharedTraits
{
    private readonly nint module;
    private readonly int initialize, table, assign;
    private readonly string mapping;
    internal readonly ModLog Log;
    private readonly Dictionary<string, int> numbers = new();
    private readonly Dictionary<int, string> ids = new();
    private string? registered;
    private readonly HashSet<int> appended = [];

    internal List<(ushort Type, string Name)> NativeEffects { get; } = [];
    public readonly string Path;
    public readonly int Limit;
    internal readonly Dictionary<int,int> Display = [];
    internal Func<PersonalityEffect,string> DescribeEffect = null!;

    internal bool ExtrasEnabled => Display.GetValueOrDefault(-1,1) != 0;
    internal bool Active(int id) => Enabled || ExtrasEnabled || TraitConfiguration.Official(id);
    public readonly string? ExtraPath;

    [DllImport("kernel32.dll", ExactSpelling = true, CharSet = CharSet.Unicode)]
    private static extern nint GetModuleHandleW(string name);

    public SharedTraits(ModContext context)
    {
        Log = new ModLog(System.IO.Path.Combine(context.ModDirectory, "traits.log"));
        Log.Write($"편집기 {typeof(SharedTraits).Assembly.GetName().Version} 초기화");
        Path = System.IO.Path.Combine(context.ModDirectory, TraitConfiguration.FileName);
        Limit = TraitCatalog.Count;
        mapping = System.IO.Path.Combine(context.GameDirectory, "S8RPK_lua_effect_ids.json");

        string dll = System.IO.Path.Combine(context.GameDirectory, "hid.dll");
        if (!OperatingSystem.IsWindows() || !File.Exists(dll) || (module = GetModuleHandleW(dll)) == 0)
        {
            if (File.Exists(Path + ".display"))
                foreach (var line in File.ReadLines(Path + ".display"))
                {
                    var fields = line.Split('=');
                    if (fields.Length == 2 && int.TryParse(fields[0],out int key) &&
                        int.TryParse(fields[1],out int value) && value >= 0 && value <= (key < 0 ? 1 : 5))
                        Display[key] = value;
                }

            Log.Write("독립 기재 사용");
            return;
        }

        using var stream = File.OpenRead(dll);
        switch (Convert.ToHexString(SHA256.HashData(stream)))
        {
            case "03E7316F44350462DC9D68F716E0024CD934706CBC2CA9EAD674373CAC03E966": // 1.15
                (initialize, table, assign) = (0x17eb10, 0x5c2d68, 0x1a0eb0);
                break;
            case "25738708CD9D6C7AA145722666B431987925F5890DB458DFF73DEE258941D5B2":
                (initialize, table, assign) = (0x19e8f0, 0x62df28, 0x1c3790);
                break;
            case "5E5C031BC500016FCAFB2DCAF6D4B2ED685A157312683CEC5F77071633505EE4": // 1.18
                (initialize, table, assign) = (0x1ab790, 0x667698, 0x1d1e40);
                break;
            case "9333CF40576885E963F40922D852095BB7978DA373F23FEC56D58FCCBBA0003C":
                (initialize, table, assign) = (0x19f0e0, 0x653138, 0x1c81a0);
                ExtraPath = System.IO.Path.Combine(context.GameDirectory, "S8RPK_traits_extra.json");
                break;
            default:
                Log.Write("미지원 통합치트 버전, 효과 표 등록 생략");
                string extra = System.IO.Path.Combine(context.GameDirectory, "S8RPK_traits_extra.json");
                if (File.Exists(extra)) ExtraPath = extra;
                else if (!File.Exists(System.IO.Path.Combine(context.GameDirectory,
                    "S8RPK_traits_default.json"))) return;
                break;
        }

        Path = System.IO.Path.Combine(context.GameDirectory, "S8RPK_traits_default.json");
        Enabled = true;
        Limit = 202;
        numbers.Add("s8.lua-effect.natural-recovery", 30001);
        numbers.Add("s8.lua-effect.attack-up", 30002);

        if (File.Exists(mapping))
            foreach (var (key, value) in JsonNode.Parse(File.ReadAllText(mapping))!.AsObject())
            {
                int number = value!.GetValue<int>();
                if (number is < 30001 or > 32767 || numbers.TryGetValue(key, out int stored) && stored != number)
                {
                    Log.Write($"잘못된 효과 번호 {key} {number}");
                    throw new InvalidDataException("잘못된 루아 효과 번호입니다.");
                }

                numbers[key] = number;
            }

        foreach (var (key, number) in numbers)
            if (!ids.TryAdd(number, key))
            {
                Log.Write($"효과 번호 중복 {number} {ids[number]} / {key}");
                throw new InvalidDataException($"루아 효과 번호 중복 {number}");
            }

        Log.Write($"공유 기재 사용, 확장={ExtraPath != null} 효과 번호={ids.Count}");
    }

    // 통합치트는 미지정 매개변수를 0으로 저장하므로 루아의 기본값을 채워 둔다.
    public static int? DefaultParameter(string id) => id switch
    {
        "s8.lua-effect.natural-recovery" or "s8.lua-effect.nearby-allied-attack" or
        "s8.lua-effect.nearby-allied-defense" or "s8.lua-effect.nearby-enemy-attack" or
        "s8.lua-effect.nearby-enemy-defense" => 70,
        "s8.lua-effect.last-stand-defense" => 50,
        "s8.lua-effect.high-morale-attack" => 90,
        "s8.lua-effect.prey-on-weak" => 85,
        _ => null
    };

    public bool Enabled { get; }
    public int Number(string id) => numbers[id];
    public string? Id(int type) => ids.GetValueOrDefault(type);

    // Called on the game event thread. The cheat's own vector assignment copies
    // the strings. Snapshot all source strings before it releases its old storage.
    public void Register(IReadOnlyList<ScriptEffectDefinition> definitions)
    {
        if (table == 0) return;

        string signature = string.Join('\n', definitions.Select(d => d.Id + "\t" + d.Name + "\t" + d.Description));
        if (signature == registered) return;

        Log.Write($"효과 표 동기화 시작, 루아={definitions.Count}");
        int next = ids.Keys.Max();

        foreach (var definition in definitions.OrderBy(d => d.Id, StringComparer.Ordinal))
            if (!numbers.ContainsKey(definition.Id))
            {
                if (++next > 32767) throw new InvalidDataException("루아 효과 번호가 부족합니다.");
                numbers.Add(definition.Id, next);
                ids.Add(next, definition.Id);
            }

        if (definitions.Count != 0)
        {
            var json = new JsonObject();
            foreach (var pair in numbers) json[pair.Key] = pair.Value;
            string content = json.ToJsonString();
            if (!File.Exists(mapping) || File.ReadAllText(mapping) != content)
            {
                File.WriteAllText(mapping + ".tmp", content);
                File.Move(mapping + ".tmp", mapping, true);
            }
        }

        var vector = (byte**)(module + table);
        if (vector[0] == vector[1] && definitions.Count == 0) return;

        if (vector[0] == vector[1])
            ((delegate* unmanaged<void>)(module + initialize))();
        const int size = 56;
        int count = checked((int)(vector[1] - vector[0]) / size);
        if (count < 1 || count > 4096 || *(int*)vector[0] != 0)
        {
            Log.Write($"효과 표 형식 불일치, 행={count}");
            throw new InvalidDataException("통합치트 효과 표 형식이 다릅니다.");
        }

        var rows = new List<(int Type, string Name, int Value, int Param, int Flags)>();
        for (int i = 0; i < count; ++i)
        {
            byte* p = vector[0] + i * size;
            int type = *(int*)p;
            if (appended.Contains(type)) continue;

            byte* text = *(ulong*)(p + 32) > 15 ? *(byte**)(p + 8) : p + 8;
            rows.Add((type, Encoding.UTF8.GetString(text, checked((int)*(ulong*)(p + 24))),
                *(int*)(p + 40), *(int*)(p + 44), *(int*)(p + 48)));
        }

        NativeEffects.Clear();
        foreach (var row in rows)
            if (row.Type is > 0 and <= ushort.MaxValue)
                NativeEffects.Add(((ushort)row.Type, row.Name));
        if (rows.Count == count && definitions.Count == 0)
        {
            Log.Write($"기존 효과 표 유지, 행={count}");
            registered = signature;
            return;
        }

        var nativeTypes = rows.Select(row => row.Type).ToHashSet();
        foreach (var d in definitions.OrderBy(d => numbers[d.Id]))
        {
            int type = numbers[d.Id];
            string label = string.IsNullOrWhiteSpace(d.Description) ? d.Name : d.Description;
            label = label.ReplaceLineEndings(" ").Trim().Replace("{value}", "[값]").Replace("{param}", "[매개변수]");
            if (nativeTypes.Contains(type))
            {
                Log.Write($"효과 번호 충돌 {type}, 기존 효과 유지, 추가 생략 {d.Id}");
                continue;
            }

            rows.Add((type, "(lua) " + label, type == 30001 ? 5 : 1,
                DefaultParameter(d.Id) ?? (d.Description.Contains("{param}") ? 0 : -1), 15));
        }

        byte[] data = new byte[rows.Count * size + rows.Sum(r => Encoding.UTF8.GetByteCount(r.Name) + 1)];
        fixed (byte* start = data)
        {
            byte* cursor = start + rows.Count * size;
            byte* p = start;

            foreach (var row in rows)
            {
                *(int*)p = row.Type;
                int length = Encoding.UTF8.GetByteCount(row.Name);
                if (length > 15) *(byte**)(p + 8) = cursor;
                Encoding.UTF8.GetBytes(row.Name, new Span<byte>(length > 15 ? cursor : p + 8, length));
                if (length > 15) cursor += length + 1;
                *(ulong*)(p + 24) = (ulong)length;
                *(ulong*)(p + 32) = (ulong)Math.Max(15, length);
                *(int*)(p + 40) = row.Value;
                *(int*)(p + 44) = row.Param;
                *(int*)(p + 48) = row.Flags;
                p += size;
            }

            Log.Write($"효과 표 반영 직전, 기존={count} 변경 후={rows.Count}");
            ((delegate* unmanaged<byte**, byte*, nint, void>)(module + assign))(vector, start, rows.Count);
        }

        appended.Clear();
        foreach (var row in rows)
            if (!nativeTypes.Contains(row.Type)) appended.Add(row.Type);
        registered = signature;
        Log.Write($"효과 표 반영 완료, 루아={appended.Count}");
    }
}
