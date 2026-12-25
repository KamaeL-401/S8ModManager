using S8.Scripting;

namespace S8.Titles;

// 전투단을 전투 판정에 건다. 부대장에게 붙인 전투단(저장)을 부대장 번호로 찾아, 지금 쓸 수 있는 것만 효과를 준다:
// 주인공 전투단은 부대장이 주인공일 때, 고유 시설 전투단은 부대장 세력이 그 도시를 가지고 있을 때.
public sealed partial class TitleMod
{
    private const string BattleGroupSaveKey = "battle-groups";
    private BattleGroupTable? battleGroupTable;
    // 전투 스레드가 읽으므로 통째로 바꾼다. 부대장 → (전투단, 단계).
    private volatile IReadOnlyDictionary<ushort, (BattleGroupDefinition Group, int Level)> battleGroupUnits =
        new Dictionary<ushort, (BattleGroupDefinition, int)>();

    private BattleGroupTable? GroupTable() =>
        battleGroupTable ??= File.Exists(Asset("battle-groups.json"))
        ? BattleGroupTable.Load(Asset("battle-groups.json")) : null;

    private void RegisterBattleGroups()
    {
        if (GroupTable() is null)
            return;

        World.BattleStatRequested += ApplyBattleGroups;
        World.SessionStarted += RefreshBattleGroupsOnSession;
        World.MonthChanged += RefreshBattleGroupsOnMonth;
        World.MarchStarting += RefreshAiBattleGroupsOnMarch;
        RegisterBattleGroupWorkshop();
        RegisterProtagonistBattleGroupEvent();
        if (World.Date is not null)
            RefreshBattleGroups();
    }

    private void UnregisterBattleGroups()
    {
        World.PlayerReady -= RunBattleGroupWorkshop;
        pendingWorkshopSession = null;
        World.BattleStatRequested -= ApplyBattleGroups;
        World.SessionStarted -= RefreshBattleGroupsOnSession;
        World.MonthChanged -= RefreshBattleGroupsOnMonth;
        World.MarchStarting -= RefreshAiBattleGroupsOnMarch;
        UnregisterProtagonistBattleGroupEvent();
        World.ClearBattleGroupPlaques();

        battleGroupScene?.Dispose();
        battleGroupScene = null;
    }

    private BattleGroupState LoadBattleGroups() => World.SaveData.Get<BattleGroupState>(BattleGroupSaveKey) ?? new();

    private void SaveBattleGroups(BattleGroupState state)
    {
        World.SaveData.Set(BattleGroupSaveKey, state);
        RefreshBattleGroups();
    }

    private void RefreshBattleGroupsOnSession(ulong _) => RefreshBattleGroups();

    private void RefreshBattleGroupsOnMonth(MonthChangedInfo _) => RefreshBattleGroups();

    private void RefreshBattleGroups()
    {
        if (GroupTable() is not { } table)
            return;

        var state = LoadBattleGroups();
        ushort? protagonist = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
        var units = new Dictionary<ushort, (BattleGroupDefinition, int)>();

        foreach (var (leader, key) in state.Assignments)
        {
            if (table.Find(key) is not { } group)
                continue;
            if (group.Protagonist)
            {
                if (leader == protagonist && state.ProtagonistKey == key)
                    units[leader] = (group, state.ProtagonistLevel);
                continue;
            }

            if (World.TryGetOfficer(leader)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is { } force &&
                CityAffiliationOf(group.City).ForceId == force)
                units[leader] = (group, table.UniqueLevel);
        }

        // 주인공이 일반 장수면 출진을 군주(인공지능)가 짜서 고르기 메뉴를 열 기회가 없다. 주인공 전투단이 있고 주인공에게
        // 따로 붙인 전투단이 없으면 주인공 부대에 저절로 붙인다(사용자 결정 2026-12-15).
        if (protagonist is { } hero && !state.Assignments.ContainsKey(hero) && state.ProtagonistKey is { } own &&
            table.Find(own) is { Protagonist: true } mine && state.ProtagonistLevel >= 1)
            units[hero] = (mine, state.ProtagonistLevel);
        battleGroupUnits = units;
        RefreshAiBattleGroups();
        RefreshBattleGroupChronicle();
        PushBattleGroupPlaques(units);
        RefreshBattleGroupWorkshopMenu(table, state);
    }

    // AI 세력의 고유 시설 전투단(사용자 결정 2026-11-28). 플레이어 세력은 출진 화면에서 직접 붙이므로 뺀다.
    // 세력 → 그 세력이 가진 도시의 전투단. 출진이 시작될 때마다 다시 세고, 그 출진에서 누가 무엇을 쥐었는지를 비운다.
    private volatile IReadOnlyDictionary<byte, BattleGroupDefinition[]> aiBattleGroups =
        new Dictionary<byte, BattleGroupDefinition[]>();
    private readonly System.Collections.Concurrent.ConcurrentDictionary<string, ushort> aiBattleGroupClaims = new();
    private readonly System.Collections.Concurrent.ConcurrentDictionary<ushort, BattleGroupDefinition> aiBattleGroupUnits = new();

    private void RefreshAiBattleGroupsOnMarch(MarchInfo _) => RefreshAiBattleGroups();

    private void RefreshAiBattleGroups()
    {
        aiBattleGroupClaims.Clear();
        foreach (ushort leader in aiBattleGroupUnits.Keys)
            if (!battleGroupUnits.ContainsKey(leader))
                World.ClearBattleGroupMark(leader);
        aiBattleGroupUnits.Clear();
        if (GroupTable() is not { } table)
            return;

        byte? player = PlayerForce();
        aiBattleGroups = table.Groups.Where(group => !group.Protagonist)
            .Select(group => (Group: group, Force: CityForce(group.City)))
            .Where(entry => entry.Force is { } force && force != player)
            .GroupBy(entry => entry.Force!.Value)
            .ToDictionary(owned => owned.Key, owned => owned.Select(entry => entry.Group).ToArray());
    }

    // 이 AI 부대장이 이번 출진에서 쓰는 전투단. 병종을 아는 첫 판정에서 쥐고, 그 출진이 끝날 때까지 그대로 둔다.
    private BattleGroupDefinition? AiBattleGroupOf(BattleStatRequest request, ushort leader)
    {
        if (aiBattleGroupUnits.TryGetValue(leader, out var held))
            return held;

        var owned = aiBattleGroups;
        if (owned.Count == 0 || request.Self.Troop == 0 || SchemeUnitForce(request) is not { } force ||
            !owned.TryGetValue(force, out var groups) ||
            BattleGroups.AiChoice(groups, request.Self.Troop,
                group => aiBattleGroupClaims.TryAdd(group.Key, leader)) is not { } pick)
            return null;

        ProbeSchemeBattle($"AI 전투단: 세력 {force} 부대장 {leader} {pick.Name}");
        if (aiBattleGroupMark is { } mark)
            World.SetPreparedBattleGroupMark(leader, mark.Number, mark.Panel);
        return aiBattleGroupUnits[leader] = pick;
    }

    // 부대장 → 마지막으로 본 병종. 전투 스레드와 화면 스레드가 함께 쓴다.
    private readonly System.Collections.Concurrent.ConcurrentDictionary<ushort, byte> battleGroupTroops = new();

    private void ApplyBattleGroups(BattleStatRequest request)
    {
        if (request.Self.Officers.Count == 0)
            return;

        if (!battleGroupUnits.TryGetValue(request.Self.Officers[0], out var unit))
        {
            if (GroupTable() is not { } table || AiBattleGroupOf(request, request.Self.Officers[0]) is not { } given)
                return;
            unit = (given, table.UniqueLevel);
        }

        // 전법 목록을 만들 때(TacticGrant)는 장수만 알고 병종을 모른다. 같은 부대장의 앞선 판정(출진 상세 화면 포함)에서
        // 본 병종을 쓴다.
        ushort leader = request.Self.Officers[0];
        byte troop = request.Self.Troop;
        if (troop != 0)
            battleGroupTroops[leader] = troop;
        else if (request.Kind == BattleStatKind.TacticGrant)
            troop = battleGroupTroops.GetValueOrDefault(leader);
        var check = new BattleGroupCheck(request.Kind, request.Amount, troop, request.Tactic, request.TacticKind,
            request.Opponent?.Troop ?? 0, request.Self.Soldiers, request.Opponent?.Soldiers ?? 0,
            request.DestinationTerrain,
            request.BattleDay, request.Self.Terrain, request.Allies, request.Enemies, request.Status,
            request.StatusSource == BattleStatusSource.Direct, request.Self.Capacity, request.Self.Defending,
            request.Opponent?.Defending);
        long delta = BattleGroups.Delta(unit.Group, unit.Level, check);
        if (delta != 0)
            request.Delta += delta;
    }

    private UiScene? battleGroupScene;
    private readonly Dictionary<string, byte[]> battleGroupPictures = [];

    private byte[]? BattleGroupPicture(string name)
    {
        if (battleGroupPictures.TryGetValue(name, out var cached))
            return cached;
        string path = Asset($"battle-group-{name}.g1t");
        return textures.Exists(path) ? battleGroupPictures[name] = textures.Read(path) : null;
    }

    // 명판: 붙인 것이 없는 부대장은 회색 「전투단」, 고유 시설 전투단은 초록, 주인공 전투단은 보라(구슬 = 단계).
    private void PushBattleGroupPlaques(IReadOnlyDictionary<ushort, (BattleGroupDefinition Group, int Level)> units)
    {
        World.ClearBattleGroupPlaques();
        if (textures.BattleImage(Asset("battle-group-empty.g1t"), "전투단") is not { } empty)
            return;

        World.SetBattleGroupPlaque(GameWorld.BattleGroupDefaultPlaque, empty);
        aiBattleGroupMark = LoadMark("normal-2");

        foreach (var (leader, (group, level)) in units)
        {
            if (BattleGroupPicture(group.Protagonist ? $"rare-{level}" : "normal") is { } picture)
                World.SetBattleGroupPlaque(leader, picture, group.Name);
            // 전투맵: 번호표 테두리와 정보판 용 장식(직속 ★1~★3, 도시 고유 ★2).
            var mark = group.Protagonist ? LoadMark($"rare-{level}") : aiBattleGroupMark;
            if (mark is not null)
                World.SetPreparedBattleGroupMark(leader, mark.Number, mark.Panel);
        }

        BattleMark? LoadMark(string kind) =>
            textures.BattleImage(Asset($"battle-group-number-{kind}.g1t")) is { } frame &&
            textures.BattleImage(Asset($"battle-group-panel-{kind}.g1t")) is { } panel
                ? new(frame, panel) : null;
    }

    // AI 부대장에게 붙일 전투맵 표시(도시 고유 ★2). 전투 스레드가 읽으므로 화면 쪽에서 미리 읽어 둔다.
    private sealed record BattleMark(BattleGroupImage Number, BattleGroupImage Panel);
    private volatile BattleMark? aiBattleGroupMark;

    private static string DescribeBattleGroup(BattleGroupDefinition group, int level) =>
        BattleGroups.Describe(group, level);

    // 명판을 눌렀다: 이 부대장이 쓸 수 있는 전투단을 게임 일람표로 보이고, 결정하면 붙인다(첫 줄은 떼기).
    private void OpenBattleGroupChoice(ushort leader)
    {
        if (GroupTable() is not { } table)
            return;

        var state = LoadBattleGroups();
        ushort? protagonist = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
        byte? force = World.TryGetOfficer(leader)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId;
        var choices = new List<(BattleGroupDefinition Group, int Level)>();
        if (leader == protagonist && state.ProtagonistKey is { } own && table.Find(own) is { } mine)
            choices.Add((mine, state.ProtagonistLevel));
        if (force is { } owner)
            choices.AddRange(BattleGroups.UniqueGroupsOf(table, table.Groups.Where(group => !group.Protagonist)
                    .Select(group => group.City).Where(city => CityAffiliationOf(city).ForceId == owner))
                .Select(group => (group, table.UniqueLevel)));

        string? current = state.Assignments.GetValueOrDefault(leader);
        var rows = new List<UiRow> { new(0, "붙이지 않음",
            current is null ? "지금 붙인 전투단이 없습니다" : "붙인 전투단을 뗍니다") };

        for (int index = 0; index < choices.Count; ++index)
        {
            var (group, level) = choices[index];
            string where =
                state.Assignments.FirstOrDefault(entry =>
                    entry.Value == group.Key && entry.Key != leader).Key is var other and not 0
                ? $"  (다른 부대: {World.TryGetOfficer(other)?.GetComponent<OfficerComponent>()?.Name})"
                : group.Key == current ? "  (붙어 있음)" : "";
            rows.Add(new UiRow(index + 1, group.Name, DescribeBattleGroup(group, level) + where));
        }

        battleGroupScene?.Dispose();
        battleGroupScene = new UiScene();
        var list = battleGroupScene.Create("BattleGroupList");
        int chosen = -1;
        list.Selected = row => chosen = row;

        list.Closing = (accepted, value) =>
        {
            ProbeSchemeBattle($"전투단 일람 닫힘: 부대장 {leader} 결정 {accepted} 값 {value} 고른 줄 {chosen}");
            battleGroupScene?.Dispose();
            battleGroupScene = null;
            if (!accepted || chosen < 0 || chosen > choices.Count)
                return;

            var latest = LoadBattleGroups();
            if (chosen == 0)
            {
                SaveBattleGroups(BattleGroups.Assign(latest, leader, null));
                return;
            }

            var group = choices[chosen - 1].Group;
            if (BattleGroups.Refusal(group, leader, protagonist, !group.Protagonist, latest.Assignments) is { } refusal)
            {
                EventEffects.Say(World, 5014, $"{group.Name}: {refusal}.");
                return;
            }

            SaveBattleGroups(BattleGroups.Assign(latest, leader, group.Key));
            ProbeSchemeBattle($"전투단 붙임: 부대장 {leader} {group.Name}, 효과 중인 부대장 {battleGroupUnits.Count}");
        };

        list.Show(DialogKind.List, "전투단", rows.ToArray(),
            caption: "이 부대에 붙일 전투단을 고르고 결정을 눌러 주십시오. 맞지 않는 부대에 붙이면 기본 효과는 절반, 특성은 없습니다");
    }
}
