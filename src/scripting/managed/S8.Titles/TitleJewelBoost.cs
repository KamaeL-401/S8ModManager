using S8.Scripting;

namespace S8.Titles;

// 명령 보주(습격·상주 등)는 수치 없이 명령을 여는 표시(값 1)라 키울 것이 없다.
// 대신 주인공 위명에 그 명령 효과가 있으면, 같은 보주 트리에 있는 수치형 보주(값 2 이상)의 값을 키운다.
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
    private const int BoostPercent = 50, StrongBoostPercent = 100;

    private readonly Dictionary<nint, ushort> jewelOriginalValues = [];

    private void ApplyJewelBoostOnMonthChange(MonthChangedInfo _) => ApplyJewelBoost();

    private void ApplyJewelBoostOnCouncilEntry(CouncilEnteredInfo _) => ApplyJewelBoost();

    private void ApplyJewelBoost()
    {
        if (ReadGameRoot() is not { } root)
            return;

        var percentByTree = new Dictionary<int, int>();
        if (World.Protagonist?.GetComponent<OfficerComponent>() is { } protagonist &&
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(protagonist.Id)?.Title is { } title &&
            referenceEffects.TryGetValue(title, out var effects))
        {
            foreach (string raw in effects)
            {
                string effect = raw.TrimEnd('*');
                if (!EffectJewels.TryGetValue(effect, out ushort jewel) || JewelNode(root, jewel) is not { } node)
                    continue;
                int tree = GameCode.Read(node + JewelTreeOffset, 1)[0];
                tree = JewelTreeFallback.GetValueOrDefault(tree, tree);
                int percent = effect.EndsWith('+') ? StrongBoostPercent : BoostPercent;
                percentByTree[tree] = Math.Max(percentByTree.GetValueOrDefault(tree), percent);
            }
        }

        for (ushort id = 1; id <= JewelNodeCount; id++)
        {
            if (JewelNode(root, id) is not { } node)
                continue;
            int percent = percentByTree.GetValueOrDefault(GameCode.Read(node + JewelTreeOffset, 1)[0]);
            foreach (var (typeOffset, valueOffset) in JewelEffectSlots)
            {
                nint address = node + valueOffset;
                if (GameCode.Read(node + typeOffset, 1)[0] == 0)
                    continue;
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
        nint node = (nint)BitConverter.ToInt64(GameCode.Read(root + sizeof(long) * (id + JewelNodeTable), sizeof(long)));
        return node == 0 ? null : node;
    }
}
