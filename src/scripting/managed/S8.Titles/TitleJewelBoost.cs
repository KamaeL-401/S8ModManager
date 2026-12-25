using System.Text;
using S8.Scripting;

namespace S8.Titles;

// 위명 효과 하나가 키우는 보주. title-jewel-effects.csv 한 줄이다.
// Kind 는 노드 효과 칸의 종류 번호이고, 0 이면 트리의 수치형 보주 전부를 키운다.
internal sealed record JewelBoost(ushort Jewel, byte Kind, int Percent)
{
    private static readonly string[] Header = ["효과", "보주", "효과종류", "비율"];

    internal static Dictionary<string, JewelBoost> Load(string path, IReadOnlySet<ushort> jewels)
    {
        var lines = File.ReadAllLines(path, Encoding.UTF8).Select((text, index) => (Text: text.Trim(), Line: index + 1))
            .Where(line => line.Text.Length > 0).ToArray();
        if (lines.Length == 0 || !lines[0].Text.Split(',').Select(cell => cell.Trim()).SequenceEqual(Header))
            throw new InvalidDataException($"{path}: 첫 줄은 {string.Join(',', Header)} 이어야 합니다.");

        var table = new Dictionary<string, JewelBoost>(StringComparer.Ordinal);
        foreach (var (text, line) in lines.Skip(1))
        {
            var cells = text.Split(',').Select(cell => cell.Trim()).ToArray();
            if (cells.Length != Header.Length || cells[0].Length == 0 || table.ContainsKey(cells[0]) ||
                !ushort.TryParse(cells[1], out ushort jewel) || !jewels.Contains(jewel) ||
                !byte.TryParse(cells[2].Length == 0 ? "0" : cells[2], out byte kind) ||
                !int.TryParse(cells[3], out int percent) || percent is < 0 or > 1000)
                throw new InvalidDataException(
                    $"{path} {line}줄: 효과 이름(겹치지 않게), 있는 보주 번호, 효과종류(0~255, 빈칸은 전부), 비율(0~1000)을 적어야 합니다.");
            table.Add(cells[0], new JewelBoost(jewel, kind, percent));
        }

        return table;
    }
}

// 명령 보주(습격·상주 등)는 수치 없이 명령을 여는 표시(값 1)라 키울 것이 없다.
// 대신 주인공 위명에 효과가 있으면, 그 효과에 대응하는 보주와 같은 트리에서 지정한 종류의 수치형 보주(값 2 이상)를 키운다.
// 게임은 열린 보주를 훑어 효과 종류별 수치를 더하므로 노드 값을 바꾸면 곧바로 반영된다.
// 노드 정의는 실행 중 고정 자료라, 원래 값을 기억해 두고 위명이 바뀌면 되돌린다.
public sealed partial class TitleMod
{
    private const int JewelNodeTable = 0xb11de;
    private const int JewelNodeCount = 193;
    private const int JewelTreeOffset = 0x0c;

    private static readonly (int Type, int Value)[] JewelEffectSlots = [(0x0e, 0x12), (0x14, 0x18), (0x1a, 0x1e)];
    // 도적 트리(9)에는 수치형 보주가 없어 같은 불법 계열인 3번 트리를 대신 키운다.
    private static readonly Dictionary<int, int> JewelTreeFallback = new() { [9] = 3 };

    private readonly Dictionary<nint, ushort> jewelOriginalValues = [];

    private void ApplyJewelBoostOnMonthChange(MonthChangedInfo _) => ApplyJewelBoost();

    private void ApplyJewelBoostOnCouncilEntry(CouncilEnteredInfo _) => ApplyJewelBoost();

    private void ApplyJewelBoost()
    {
        var officer = World.Protagonist?.GetComponent<OfficerComponent>();
        var title = officer == null ? null : World.SaveData.GetEntry<OfficerTitle>(SaveKey, officer.Id)?.Title;
        var boosts = title != null && referenceEffects.TryGetValue(title, out var effects)
                ? effects.Select(effect => jewelEffects.GetValueOrDefault(effect.TrimEnd('*')))
                .OfType<JewelBoost>().ToArray()
                : [];
        ApplyRaidLethalBonus(title);
        ApplyDuelCardFloor(officer?.Id ?? 0, title);

        // 키울 것도 되돌릴 것도 없으면 게임 메모리를 읽지 않는다(게임 밖 시험에서도 안전하다).
        if (boosts.Length == 0 && jewelOriginalValues.Count == 0 || ReadGameRoot() is not { } root)
            return;

        // (트리, 종류) 마다 비율. 종류 0 은 그 트리의 모든 종류다.
        var percents = new Dictionary<(int Tree, byte Kind), int>();
        {
            foreach (var boost in boosts)
            {
                if (JewelNode(root, boost.Jewel) is not { } node)
                    continue;

                int tree = GameCode.Read(node + JewelTreeOffset, 1)[0];
                var key = (JewelTreeFallback.GetValueOrDefault(tree, tree), boost.Kind);
                percents[key] = Math.Max(percents.GetValueOrDefault(key), boost.Percent);
            }
        }

        for (ushort id = 1; id <= JewelNodeCount; id++)
        {
            if (JewelNode(root, id) is not { } node)
                continue;
            int tree = GameCode.Read(node + JewelTreeOffset, 1)[0];

            foreach (var (typeOffset, valueOffset) in JewelEffectSlots)
            {
                nint address = node + valueOffset;
                byte kind = GameCode.Read(node + typeOffset, 1)[0];
                if (kind == 0)
                    continue;

                int percent =
                    Math.Max(percents.GetValueOrDefault((tree, kind)), percents.GetValueOrDefault((tree, (byte)0)));
                ushort current = BitConverter.ToUInt16(GameCode.Read(address, sizeof(ushort)));
                if (!jewelOriginalValues.TryGetValue(address, out ushort original))
                {
                    // 값 1은 명령을 여는 표시라 건드리지 않는다.
                    if (current < 2)
                        continue;
                    original = current;
                    jewelOriginalValues[address] = original;
                }

                ushort wanted = (ushort)(original + (original * percent + 99) / 100);
                if (current != wanted)
                    GameCode.Write(address, BitConverter.GetBytes(wanted));
            }
        }
    }

    private void RestoreJewelBoost()
    {
        RestoreRaidLethalBonus();
        RestoreDuelCardFloor();
        foreach (var (address, original) in jewelOriginalValues)
            GameCode.Write(address, BitConverter.GetBytes(original));
        jewelOriginalValues.Clear();
    }

    private static nint? ReadGameRoot()
    {
        nint root = (nint)BitConverter.ToInt64(GameCode.Read(GameCode.ModuleBase + GameRootPointer, sizeof(long)));
        return root == 0 ? null : root;
    }

    private static nint? JewelNode(nint root, ushort id)
    {
        nint node = (nint)BitConverter.ToInt64(GameCode.Read(root + sizeof(long) * (id + JewelNodeTable),
            sizeof(long)));
        return node == 0 ? null : node;
    }
}
