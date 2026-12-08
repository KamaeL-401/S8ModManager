using S8.Scripting;

namespace S8.Titles;

// 견희(4040)와 원작 견씨(459)의 1:1 교체. 설계: docs/design/Wind_Gyeonhui_Swap.md 3장.
// 갈래: free 재야·미발견 견씨 → 기 시작에 바로 교체, fake 소속·배우자가 있는 견씨 → 전 끝에 가짜 죽음으로 교체,
// appear 미등장·이미 죽은 견씨 → 459 는 두고 견희만 주인공이 있는 도시에 나타낸다.
public sealed partial class TitleMod
{
    private sealed record GyeonhuiSwap(string Branch, string State, int Month, ushort City, string? Note = null);

    private const string GyeonhuiSwapKey = "wind-gyeonhui-swap";
    private const ushort GyeonhuiId = 4040;
    private const ushort HistoricalZhenId = 459;
    private const byte RoleFree = 10, RoleUndiscovered = 11, RoleUnborn = 12, RoleDead = 13, RoleNpc = 14, RoleLord = 1;
    private const int GyeonhuiFakeGold = 1000;
    private const ushort LastOfficerId = 5199;

    private GyeonhuiSwap? LoadGyeonhuiSwap() => World.SaveData.Get<GyeonhuiSwap>(GyeonhuiSwapKey);

    private OfficerAffiliation? AffiliationOf(ushort id) =>
        World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read();

    // 저장된 갈래가 있으면 그것, 없으면 지금 견씨 상태로 정한다. null 은 닫힘.
    private string? GyeonhuiBranch(Officer hero)
    {
        if (LoadGyeonhuiSwap() is { } saved)
            return saved.Branch;
        if (hero.Id == HistoricalZhenId || World.TryGetOfficer(HistoricalZhenId) is null ||
            AffiliationOf(HistoricalZhenId) is not { } zhen)
            return null;
        var historical = World.Officer(HistoricalZhenId);
        if (hero.Relation(historical) == OfficerRelation.Spouse)
            return null;
        return zhen.RoleId switch
        {
            RoleLord => null,
            0 or RoleUnborn or RoleDead => "appear", // 등장 전 장수는 신분이 비어 0 으로 읽힐 수 있다
            RoleNpc => "fake",
            RoleFree or RoleUndiscovered when zhen.ForceId is null && historical.RelationCount(OfficerRelation.Spouse) == 0 => "free",
            _ => "fake"
        };
    }

    // 기를 열 도시: free·fake 는 견씨가 있는 도시, appear 는 아무 데나.
    private bool GyeonhuiMeetsHere(string branch, ushort city) =>
        branch == "appear" || (city != 0 && AffiliationOf(HistoricalZhenId)?.CityId == city);

    private void DecideGyeonhui(string branch, int month, ushort city)
    {
        if (LoadGyeonhuiSwap() is null)
            World.SaveData.Set(GyeonhuiSwapKey, new GyeonhuiSwap(branch, "decided", month, city));
    }

    private string GyeonhuiSwapNote() => LoadGyeonhuiSwap()?.Note ?? "사유 없음";

    private bool GyeonhuiReplaced() => LoadGyeonhuiSwap()?.State == "replaced";

    // 견씨를 물러나게 하고 견희를 city 에 재야로 세운다. 이미 된 단계는 건너뛴다(다시 불러도 된다).
    private bool SwapGyeonhui(ushort city)
    {
        var swap = LoadGyeonhuiSwap();
        if (swap is null)
            return false;
        string? note = null;
        if (swap.Branch != "appear" && AffiliationOf(HistoricalZhenId) is { } zhen && zhen.RoleId != RoleDead)
        {
            var historical = World.Officer(HistoricalZhenId);
            // 사망 처리가 배우자 칸을 정리하는지 몰라 먼저 푼다. 못 풀면 죽이지 않는다(남편 칸에 죽은 아내가 남지 않게).
            if (historical.RelationCount(OfficerRelation.Spouse) > 0)
            {
                for (ushort id = 1; id <= LastOfficerId && historical.RelationCount(OfficerRelation.Spouse) > 0; id++)
                    if (id != HistoricalZhenId && World.TryGetOfficer(id) is not null &&
                        historical.Relation(World.Officer(id)) == OfficerRelation.Spouse)
                        OfficerFate.Divorce(HistoricalZhenId, id);
                if (historical.RelationCount(OfficerRelation.Spouse) > 0)
                    note = "견씨의 혼인을 풀지 못함";
            }
            if (note is null && zhen.RoleId != RoleLord)
                OfficerFate.Kill(HistoricalZhenId);
            if (note is null && AffiliationOf(HistoricalZhenId)?.RoleId != RoleDead)
                note = $"견씨 사망 처리 뒤 신분 {AffiliationOf(HistoricalZhenId)?.RoleId}";
        }
        // 견희는 아직 세상에 없을 때만 세운다(먼저 등용되었으면 그대로 둔다).
        string before = AffiliationOf(GyeonhuiId)?.RoleId.ToString() ?? "없음";
        bool roleCalled = false;
        // 빈 칸으로 만든 4040 은 신분이 13(사망)으로 읽힌다(12-08 시험). 아직 세상에 나온 적 없는 것으로 본다.
        if (AffiliationOf(GyeonhuiId)?.RoleId is 0 or RoleUndiscovered or RoleUnborn or RoleDead or null)
        {
            roleCalled = OfficerFate.SetRole(GyeonhuiId, RoleFree);
            if (city != 0)
                OfficerStay.Move(GyeonhuiId, city);
        }
        if (AffiliationOf(GyeonhuiId) is not { RoleId: not (0 or RoleUndiscovered or RoleUnborn or RoleDead) })
            note ??= $"견희 신분 {before}→{AffiliationOf(GyeonhuiId)?.RoleId.ToString() ?? "없음"}, 720 호출 {roleCalled}";
        World.SaveData.Set(GyeonhuiSwapKey, swap with { State = note is null ? "replaced" : "pending", City = city, Note = note });
        return note is null;
    }

    // 가짜 죽음 갈래의 전: 뇌물·의원 값·배 삯.
    private bool PayGyeonhuiGold()
    {
        var resources = World.GetPlayer().Resources;
        uint before = resources.Money;
        return before >= GyeonhuiFakeGold && resources.SetMoney(before - GyeonhuiFakeGold) == before - GyeonhuiFakeGold;
    }

    private uint PlayerMoney() => World.GetPlayer().Resources.Money;
}
