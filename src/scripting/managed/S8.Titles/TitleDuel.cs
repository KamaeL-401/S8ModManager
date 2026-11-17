using S8.Scripting;
using static S8.Titles.TitleLineages;

namespace S8.Titles;

// 단기접전 패는 1~5 균등으로 12장이 깔린다. 주인공 위명이 무관 계통이면 단계에 따라
// 바닥값보다 낮은 패를 바닥값으로 올린다(단계 1→2, 2→3, 3→4). 필살·압도(6·7)는 건드리지 않는다.
public sealed partial class TitleMod
{
    private static readonly int[] DuelCardFloorByRank = [0, 2, 3, 4];

    private (ushort Officer, int Floor) appliedDuelCardFloor;

    // 단기접전 설명을 붙일 효과. 이름이 일기토·무용과 가까운 것을 골랐고, 앞에 있을수록 우선한다.
    private static readonly string[] DuelEffects = ["일섬", "도전", "무기단련+", "무기단련", "만용", "용자+", "용자", "수렵경쟁"];

    private static int DuelEffectIndex(string[] effects) =>
        DuelEffects.Select(name => Array.FindIndex(effects, effect => effect.TrimEnd('*') == name)).FirstOrDefault(index => index >= 0, -1);

    private static int DuelCardFloor(string title) =>
        All.First(lineage => lineage.Name == "무관").Titles.FirstOrDefault(entry => entry.Name == title) is { } martial
            ? DuelCardFloorByRank[Math.Clamp(martial.Rank, 0, 3)] : 0;

    private static string DuelCardFloorDescription(string title) =>
        DuelCardFloor(title) is var floor and > 0 ? $"단기접전 패가 최소 {floor}로 나옵니다." : "";

    private void ApplyDuelCardFloor()
    {
        var target = (Officer: (ushort)0, Floor: 0);
        if (World.Protagonist?.GetComponent<OfficerComponent>() is { } protagonist &&
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(protagonist.Id)?.Title is { } title)
            target = (protagonist.Id, DuelCardFloor(title));
        if (target.Floor == 0)
            target = (0, 0);
        if (target == appliedDuelCardFloor)
            return;
        World.SetDuelCardFloor(target.Officer, target.Floor);
        appliedDuelCardFloor = target;
    }

    private void RestoreDuelCardFloor()
    {
        if (appliedDuelCardFloor.Floor == 0)
            return;
        World.SetDuelCardFloor(0, 0);
        appliedDuelCardFloor = (0, 0);
    }
}
