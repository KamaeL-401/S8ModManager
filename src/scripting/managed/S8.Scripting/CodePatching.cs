using System.Runtime.InteropServices;

namespace S8.Scripting;

// Code patches a mod carries as data: machine-code images placed in executable memory
// near the game module, and byte, branch and pointer patches on the game's own code.
// Every offset is relative to the game module (SAN8RPK.exe) unless Base says Cave.
public enum CodeBase { Module, Cave }

public enum CodePatchKind { Bytes, Jump, Call, Pointer }

public readonly record struct CodeBytes(ulong Offset, byte[] Bytes);

// Copied from the game into the cave image when it is built.
public readonly record struct CodeCopy(ulong Offset, ulong Source, int Size);

// The game must hold module + Target at module + Offset.
public readonly record struct CodePointerGuard(ulong Offset, ulong Target);

// Filled into the cave image: an absolute pointer, or else a rel32 from the field's end.
public readonly record struct CodeRelocation(ulong Offset, ulong Target, CodeBase Base, bool Pointer);

// Bytes: Original -> Replacement. Jump/Call: a rel32 branch to Target over Original
// (the rest is NOPs). Pointer: the 8-byte value there becomes the Target address.
public readonly record struct CodePatch(ulong Offset, CodePatchKind Kind, byte[] Original, byte[] Replacement,
    ulong Target, CodeBase Base);

// One group: an optional cave (AllocationSize > 0, placed near Anchor) and its patches.
// HasLiveObjects: the cave's first 8 bytes count game objects still using it; the group
// is not removed while that count is not zero.
public sealed record CodePatchGroup(string Name, ulong Anchor, int AllocationSize, bool HasLiveObjects,
    CodeBytes[] Pieces, CodeBytes[] Guards, CodeCopy[] Copies, CodePointerGuard[] PointerGuards,
    CodeRelocation[] Relocations, CodePatch[] Patches);

public enum CodePatchStatus { Disabled, Applied, UnsupportedVersion, AllocationFailed, LiveObjects, Changed }

// Applies a set of groups all or nothing and takes them back off. Nothing is written
// until every guard and every original byte matches. A cave the game may have run is
// never freed, since game objects can keep pointers into it.
public sealed class CodePatchSet(IReadOnlyList<CodePatchGroup> groups)
{
    private readonly List<(nint Address, byte[] Original, byte[] Replacement)> written = [];
    private readonly Dictionary<CodePatchGroup, nint> caves = [];

    public CodePatchStatus Status { get; private set; } = CodePatchStatus.Disabled;

    // The group that stopped the last Apply or Remove, for a log line.
    public string? Failed { get; private set; }

    public bool Applied => written.Count > 0;

    public CodePatchStatus Apply()
    {
        if (Applied)
            return Status = CodePatchStatus.Applied;

        nint module = GameCode.ModuleBase;
        var pending = new List<(nint Address, byte[] Original, byte[] Replacement)>();

        foreach (var group in groups)
        {
            Failed = group.Name;
            if (!Guarded(module, group))
                return Fail(CodePatchStatus.UnsupportedVersion);

            nint cave = 0;
            if (group.AllocationSize > 0)
            {
                cave = caves.GetValueOrDefault(group);
                if (cave == 0 && (cave = GameCode.AllocateNear(module + (nint)group.Anchor, group.AllocationSize)) == 0)
                    return Fail(CodePatchStatus.AllocationFailed);

                caves[group] = cave;
                GameCode.Write(cave, Image(module, cave, group));
            }

            foreach (var patch in group.Patches)
                pending.Add(Prepare(module, cave, patch));
        }

        Failed = null;
        if (pending.FirstOrDefault(entry => !GameCode.Read(entry.Address, entry.Original.Length).AsSpan()
                .SequenceEqual(entry.Original)) is { Address: not 0 } changed)
        {
            Failed = $"+0x{changed.Address - module:X}";
            return Fail(CodePatchStatus.UnsupportedVersion);
        }

        foreach (var entry in pending)
        {
            GameCode.Write(entry.Address, entry.Replacement);
            written.Add(entry);
        }

        return Status = CodePatchStatus.Applied;
    }

    public CodePatchStatus Remove()
    {
        if (!Applied)
            return Status = CodePatchStatus.Disabled;

        foreach (var (group, cave) in caves)
        {
            if (group.HasLiveObjects && BitConverter.ToUInt64(GameCode.Read(cave, 8)) != 0)
            {
                Failed = group.Name;
                return Status = CodePatchStatus.LiveObjects;
            }
        }

        bool intact = true;
        for (int index = written.Count - 1; index >= 0; --index)
        {
            var (address, original, replacement) = written[index];
            // A site another tool patched since is left to it.
            if (GameCode.Read(address, replacement.Length).AsSpan().SequenceEqual(replacement))
                GameCode.Write(address, original);
            else
                intact = false;
        }

        written.Clear();
        Failed = null;
        return Status = intact ? CodePatchStatus.Disabled : CodePatchStatus.Changed;
    }

    private CodePatchStatus Fail(CodePatchStatus status) => Status = status;

    private static bool Guarded(nint module, CodePatchGroup group) =>
        group.Guards.All(guard =>
            GameCode.Read(module + (nint)guard.Offset, guard.Bytes.Length).AsSpan().SequenceEqual(guard.Bytes)) &&
        group.PointerGuards.All(guard =>
            BitConverter.ToInt64(GameCode.Read(module + (nint)guard.Offset, 8)) == (long)(module + (nint)guard.Target));

    private static byte[] Image(nint module, nint cave, CodePatchGroup group)
    {
        int used = new[]
        {
            group.Pieces.Select(piece => (int)piece.Offset + piece.Bytes.Length).DefaultIfEmpty().Max(),
            group.Copies.Select(copy => (int)copy.Offset + copy.Size).DefaultIfEmpty().Max(),
            group.Relocations.Select(item => (int)item.Offset + (item.Pointer ? 8 : 4)).DefaultIfEmpty().Max(),
        }.Max();
        if (used > group.AllocationSize)
            throw new InvalidOperationException($"{group.Name}: 코드 이미지가 할당보다 큽니다.");

        var image = new byte[used];
        foreach (var piece in group.Pieces)
            piece.Bytes.CopyTo(image, (int)piece.Offset);
        foreach (var copy in group.Copies)
            GameCode.Read(module + (nint)copy.Source, copy.Size).CopyTo(image, (int)copy.Offset);

        foreach (var relocation in group.Relocations)
        {
            long target = (relocation.Base == CodeBase.Module ? module : cave) + (long)relocation.Target;
            byte[] value = relocation.Pointer
                ? BitConverter.GetBytes(target)
                : BitConverter.GetBytes(Rel32(cave + (nint)relocation.Offset + 4, target));
            value.CopyTo(image, (int)relocation.Offset);
        }

        return image;
    }

    private static (nint, byte[], byte[]) Prepare(nint module, nint cave, CodePatch patch)
    {
        nint address = module + (nint)patch.Offset;
        long destination = (patch.Base == CodeBase.Module ? module : cave) + (long)patch.Target;

        switch (patch.Kind)
        {
            case CodePatchKind.Bytes:
                return (address, patch.Original, patch.Replacement);
            case CodePatchKind.Jump or CodePatchKind.Call:
                if (patch.Original.Length < 5)
                    throw new InvalidOperationException("분기는 5바이트 이상을 덮어야 합니다.");

                var branch = Enumerable.Repeat((byte)0x90, patch.Original.Length).ToArray();
                branch[0] = patch.Kind == CodePatchKind.Call ? (byte)0xE8 : (byte)0xE9;
                BitConverter.GetBytes(Rel32(address + 5, destination)).CopyTo(branch, 1);
                return (address, patch.Original, branch);

            default:
                // The current pointer is the original: only the guards above vouch for it.
                return (address, GameCode.Read(address, 8), BitConverter.GetBytes(destination));
        }
    }

    private static int Rel32(long next, long target)
    {
        long distance = target - next;
        if (distance is < int.MinValue or > int.MaxValue)
            throw new InvalidOperationException("분기 거리가 rel32 범위를 넘습니다.");
        return (int)distance;
    }
}

// Raw access to the game's code, for mods that patch it.
public static class GameCode
{
    private const uint MemCommit = 0x1000, MemReserve = 0x2000, MemFree = 0x10000;
    private const uint PageExecuteReadWrite = 0x40;
    private const long Reach = 0x70000000;

    public static nint ModuleBase => GetModuleHandleW(null);

    public static byte[] Read(nint address, int length)
    {
        var bytes = new byte[length];
        Marshal.Copy(address, bytes, 0, length);
        return bytes;
    }

    public static void Write(nint address, byte[] bytes)
    {
        if (!VirtualProtect(address, (nuint)bytes.Length, PageExecuteReadWrite, out uint old))
            throw new InvalidOperationException($"코드 보호를 풀지 못했습니다: 0x{address:X}");

        Marshal.Copy(bytes, 0, address, bytes.Length);
        VirtualProtect(address, (nuint)bytes.Length, old, out _);
        FlushInstructionCache(GetCurrentProcess(), address, (nuint)bytes.Length);
    }

    // Executable memory within rel32 reach of target: the free region closest below it,
    // then the closest above.
    public static nint AllocateNear(nint target, int size)
    {
        const long granularity = 0x10000;
        long low = Math.Max((long)target - Reach, granularity), high = (long)target + Reach;

        for (long cursor = (long)target; cursor > low;)
        {
            if (VirtualQuery((nint)cursor, out var region, (nuint)Marshal.SizeOf<MemoryInfo>()) == 0)
                break;

            long start = (long)region.BaseAddress;
            if (region.State == MemFree)
            {
                long candidate = (start + (long)region.RegionSize - size) & ~(granularity - 1);
                if (candidate >= Math.Max(start, low) &&
                    VirtualAlloc((nint)candidate, (nuint)size, MemCommit | MemReserve,
                        PageExecuteReadWrite) is var block and not 0)
                    return block;
            }

            cursor = start - 1;
        }

        for (long cursor = (long)target; cursor < high;)
        {
            if (VirtualQuery((nint)cursor, out var region, (nuint)Marshal.SizeOf<MemoryInfo>()) == 0)
                break;

            long start = (long)region.BaseAddress, end = start + (long)region.RegionSize;
            if (region.State == MemFree)
            {
                long candidate = (start + granularity - 1) & ~(granularity - 1);
                if (candidate + size <= Math.Min(end, high) &&
                    VirtualAlloc((nint)candidate, (nuint)size, MemCommit | MemReserve,
                        PageExecuteReadWrite) is var block and not 0)
                    return block;
            }

            cursor = end;
        }

        return 0;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct MemoryInfo
    {
        public nint BaseAddress, AllocationBase;
        public uint AllocationProtect;
        public ushort PartitionId;
        public nuint RegionSize;
        public uint State, Protect, Type;
    }

    [DllImport("kernel32", CharSet = CharSet.Unicode)] private static extern nint GetModuleHandleW(string? name);
    [DllImport("kernel32")] private static extern nint VirtualAlloc(nint address, nuint size, uint type, uint protect);
    [DllImport("kernel32")] private static extern nuint VirtualQuery(nint address, out MemoryInfo info, nuint length);
    [DllImport("kernel32")] private static extern bool VirtualProtect(nint address, nuint size, uint protect,
        out uint old);
    [DllImport("kernel32")] private static extern bool FlushInstructionCache(nint process, nint address, nuint size);
    [DllImport("kernel32")] private static extern nint GetCurrentProcess();
}
