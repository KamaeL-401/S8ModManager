using S8.Scripting;

namespace S8.Titles;

// 공방 「전투단」: 주인공 전투단을 주인공 소지금으로 한 단계 올린다(Battle_Group.md 강화). 메뉴는 주인공이 있는 도시의
// 공방에만 보인다(도시 화면은 주인공이 있는 도시다). 고유 시설 전투단은 단계가 고정이라 대상이 아니다.
public sealed partial class TitleMod
{
    private int battleGroupWorkshopMenu;
    private ulong? pendingWorkshopSession;

    private void RegisterBattleGroupWorkshop()
    {
        World.PlayerReady += RunBattleGroupWorkshop;
        battleGroupWorkshopMenu = AddMenu(MenuSurface.Workshop, "전투단", () =>
        {
            pendingWorkshopSession = World.SessionId;
            World.RequestPlayerReady();
        }, templateId: 0, insertAfter: 0);
    }

    private void RunBattleGroupWorkshop()
    {
        if (pendingWorkshopSession is not { } session)
            return;
        pendingWorkshopSession = null;
        if (session == World.SessionId)
            Guard("전투단 강화", OpenBattleGroupWorkshop);
    }

    // 올릴 수 없으면 까닭을 띄우고 메뉴를 흐리게 둔다.
    private string? BattleGroupUpgradeRefusal(BattleGroupTable table, BattleGroupState state) =>
        state.ProtagonistKey is null ? "주인공 전투단이 아직 없습니다. 연의전 사건에서 고릅니다"
        : table.UpgradeCostFrom(state.ProtagonistLevel) is null ? $"이미 ★{table.MaxLevel} 입니다"
        : null;

    private void RefreshBattleGroupWorkshopMenu(BattleGroupTable table, BattleGroupState state)
    {
        if (battleGroupWorkshopMenu == 0)
            return;
        string? refusal = BattleGroupUpgradeRefusal(table, state);
        SetMenuDisabled(battleGroupWorkshopMenu, refusal is not null, refusal);
    }

    private void OpenBattleGroupWorkshop()
    {
        if (GroupTable() is not { } table || World.Protagonist?.GetComponent<OfficerComponent>() is not { } officer)
            return;

        var state = LoadBattleGroups();
        if (BattleGroupUpgradeRefusal(table, state) is { } refusal)
        {
            EventEffects.Say(World, officer.Id, refusal + ".");
            return;
        }

        var group = table.Find(state.ProtagonistKey!)!;
        int level = state.ProtagonistLevel, cost = table.UpgradeCostFrom(level)!.Value;
        var resources = World.GetPlayer().Resources;
        uint money = resources.Money;

        if (money < cost)
        {
            EventEffects.Say(World, officer.Id,
                $"소지금이 모자랍니다. ★{level + 1} 로 올리려면 금 {cost:N0} 이 듭니다.");
            return;
        }

        string next = DescribeBattleGroup(group, level + 1);
        ulong session = World.SessionId;
        World.Confirm(
            $"「{group.Name}」을(를) ★{level + 1} 로 올리시겠습니까?\n금 {cost:N0}(소지금 {money:N0})\n{next}", yes =>
        {
            // 묻는 동안 바뀌었을 수 있어 다시 읽는다.
            var latest = LoadBattleGroups();
            if (!yes || World.SessionId != session || latest.ProtagonistKey != group.Key
                || latest.ProtagonistLevel != level)
                return;

            uint before = resources.Money;
            if (before < cost || resources.SetMoney(before - (uint)cost) != before - (uint)cost)
                return;

            SaveBattleGroups(BattleGroups.Upgrade(latest, table));
            ProbeSchemeBattle($"전투단 강화: {group.Name} ★{level} → ★{level + 1}, 금 {cost}");
            EventEffects.Say(World, officer.Id, $"「{group.Name}」이(가) ★{level + 1} 이 되었습니다.");
        });
    }
}
