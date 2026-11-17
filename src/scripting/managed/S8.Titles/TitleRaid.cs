using S8.Scripting;

namespace S8.Titles;

// 습격의 치명상(다음 분기 사망)은 날짜·무장 번호로 정해지는 굴림이 게임 기준값(50)보다 작을 때 난다.
// 주인공 위명에 습격 효과가 있으면 그 기준값을 올려 치명상 확률을 높인다.
public sealed partial class TitleMod
{
    private const int RaidBaseLethalChance = 50;

    private static readonly Dictionary<string, int> RaidLethalBonuses = new(StringComparer.Ordinal)
    {
        ["습격"] = 15,
        ["습격+"] = 30,
        // 자객의 상위 위명 암살자는 습격 대신 암살을 가진다. 기준을 100으로 올려 습격이 성립하면 반드시 치명상이다.
        ["암살"] = 100,
    };

    private int appliedRaidLethalBonus;

    private void ApplyRaidLethalBonus()
    {
        int bonus = World.Protagonist?.GetComponent<OfficerComponent>() is { } protagonist &&
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(protagonist.Id)?.Title is { } title &&
            referenceEffects.TryGetValue(title, out var effects)
                ? effects.Select(effect => RaidLethalBonuses.GetValueOrDefault(effect.TrimEnd('*'))).DefaultIfEmpty().Max()
                : 0;
        if (bonus == appliedRaidLethalBonus)
            return;
        World.SetRaidLethalBonus(bonus);
        appliedRaidLethalBonus = bonus;
    }

    private void RestoreRaidLethalBonus()
    {
        if (appliedRaidLethalBonus == 0)
            return;
        World.SetRaidLethalBonus(0);
        appliedRaidLethalBonus = 0;
    }
}
