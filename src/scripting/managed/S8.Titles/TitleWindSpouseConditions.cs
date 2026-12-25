using S8.Scripting;

namespace S8.Titles;

// 바람 판 혼인 연의전(외전 각본집 1 「등불 아래 맺은 인연」, 4034~4039)의 발생 조건.
// 10PK 편의 주능력·지방·명성 사다리 대신 편마다 아래 하나를 쓴다. 기의 첫 만남과 결의 수락 직전에 보고,
// 두령 편은 승·전에서도 본다.
// - scheme: 비책 경험 10점 이상. 주인공이 건의·직접 사용한 비책 1건당 2점, 공방 비책 작업이 실제로 나아간 달마다 1점.
// - title:  위명을 얻으며 실제로 쓴 명성 누계 45 이상, 지금 남은 명성 15 이상.
// - leader: 지금 신분이 방랑군 두령이고 그 방랑군의 위세가 3,000 이상.
public sealed partial class TitleMod
{
    private const string WindSchemeExperienceKey = "wind-scheme-experience";
    private const int WindSchemeNeed = 10, WindTitleSpentNeed = 45, WindTitleHeldNeed = 15,
        WindLeaderPrestigeNeed = 3000;
    private const int LeaderRole = 8; // 신분 8 = 두령(TitleTravelHud.RoleNames)

    private ushort? ProtagonistOfficerId => World.Protagonist?.GetComponent<OfficerComponent>()?.Id;

    // 비책을 쓴 장수가 주인공이면 경험을 더한다. 방책에 막혀도 재고를 썼으면 인정한다(이 함수는 소비 뒤에 부른다).
    private void NoteSchemeUse(ushort officer, int points)
    {
        if (officer != ProtagonistOfficerId)
            return;

        var all = World.SaveData.Get<Dictionary<ushort, int>>(WindSchemeExperienceKey) ?? [];
        all[officer] = all.GetValueOrDefault(officer) + points;
        World.SaveData.Set(WindSchemeExperienceKey, all);
    }

    private int WindSchemeExperience(ushort officer) =>
        (World.SaveData.Get<Dictionary<ushort, int>>(WindSchemeExperienceKey) ?? []).GetValueOrDefault(officer);

    private IEnumerable<ChronicleCondition> WindSpouseConditions(string kind, Officer hero)
    {
        switch (kind)
        {
            case "scheme":
                int exp = WindSchemeExperience(hero.Id);
                yield return new($"주인공의 비책 경험이 {WindSchemeNeed}점 이상이다 (현재: {exp})",
                    exp >= WindSchemeNeed);
                break;
            case "title":
                var title = World.SaveData.GetEntry<OfficerTitle>(SaveKey, hero.Id)
                            ?? new OfficerTitle(balance.StartingPoints, null);
                int spent = title.SpentPoints, held = title.Points;
                yield return new(
                    $"위명에 쓴 명성이 {WindTitleSpentNeed} 이상이다 (현재: {spent}, 이 판에서 기록한 것부터 셈)",
                    spent >= WindTitleSpentNeed);
                yield return new($"보유 명성이 {WindTitleHeldNeed} 이상이다 (현재: {held})", held >= WindTitleHeldNeed);
                break;

            case "swap":
                // 견희의 가장 높은 능력이 매력 92 라 상대 주능력은 매력(10PK 사다리의 주능력 70).
                yield return new($"주인공의 매력이 70 이상이다 (현재: {hero.Charm})", hero.Charm >= 70);
                break;
            case "leader":
                bool leader =
                    World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().RoleId == LeaderRole;
                yield return new("주인공이 방랑군 두령이다", leader);
                int? prestige = leader ? WanderingPrestige() : null;
                yield return new(prestige is { } p
                        ? $"방랑군의 위세가 {WindLeaderPrestigeNeed:N0} 이상이다 (현재: {p:N0})"
                        : $"방랑군의 위세가 {WindLeaderPrestigeNeed:N0} 이상이다",
                    prestige >= WindLeaderPrestigeNeed);
                break;
        }
    }

    // 방랑군 위세: 장수 기록 +0x18 의 세력 객체(표지 0x2688C98) +0x284, 4바이트. 원작 연의전 조건 300
    // 「{0}의 위세가 …」(0x1B73D20)이 이 칸을 읽는다. 도시를 가진 세력은 0 이다(12-08 게임에서 확인).
    private const int OfficerTableOffset = 0x21BDF0, OfficerForceOffset = 0x18, ForcePrestigeOffset = 0x284;
    private const long ForceVtable = 0x2688C98;

    private int? WanderingPrestige()
    {
        if (ProtagonistOfficerId is not { } id)
            return null;

        nint root = (nint)BitConverter.ToInt64(GameCode.Read(GameCode.ModuleBase + GameRootPointer, sizeof(long)));
        if (root == 0)
            return null;

        nint officer = (nint)BitConverter.ToInt64(GameCode.Read(root + OfficerTableOffset + id * 8, sizeof(long)));
        nint force = officer == 0 ? 0
            : (nint)BitConverter.ToInt64(GameCode.Read(officer + OfficerForceOffset, sizeof(long)));
        if (force == 0 || BitConverter.ToInt64(GameCode.Read(force, sizeof(long))) != GameCode.ModuleBase + ForceVtable)
            return null;

        return BitConverter.ToInt32(GameCode.Read(force + ForcePrestigeOffset, sizeof(int)));
    }
}
