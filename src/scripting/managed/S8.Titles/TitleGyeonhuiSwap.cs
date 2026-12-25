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
            RoleFree or RoleUndiscovered when zhen.ForceId is null &&
                historical.RelationCount(OfficerRelation.Spouse) == 0 => "free",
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

    // 가짜 죽음의 pending은 금을 이미 낸 뒤에만 기록된다. 구판은 이 상태로 결까지 넘어갔다.
    internal static bool RetryPaidSwap(string? branch, string? state) => branch == "fake" && state == "pending";

    // 견씨를 물러나게 한다. 견희는 여기서 세우지 않고 결의 혼인 직전에 RaiseSpouse 로 세운다
    // (미등장 견희가 이야기 도중 재야로 먼저 보이지 않게, 12-12). 이미 된 단계는 건너뛴다(다시 불러도 된다).
    private bool SwapGyeonhui(ushort city)
    {
        var swap = LoadGyeonhuiSwap();
        if (swap is null)
            return false;

        string? note = null;
        var current = AffiliationOf(HistoricalZhenId);
        if (swap.Branch != "appear" && current is null)
            note = "견씨의 소속을 읽지 못함";
        else if (swap.Branch != "appear" && current is { } zhen && zhen.RoleId != RoleDead)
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
        World.SaveData.Set(GyeonhuiSwapKey,
            swap with { State = note is null ? "replaced" : "pending", City = city, Note = note });

        return note is null;
    }

    internal static bool IsStorySpouse(ushort id) => id is >= 4034 and <= 4040 or >= 4052 and <= 4059;

    // 혼인 전용 장수의 빈 칸은 판에 따라 사망(13) 또는 비등장 인물(14)로 읽힌다.
    private string? RaiseSpouse(ushort id, ushort city) =>
        PlaceSpouse(id, city, () => AffiliationOf(id), () => OfficerFate.SetRole(id, RoleFree),
            destination => OfficerStay.Move(id, destination), () => EnlistSpouse(id));

    // 시험 표식 spousenolist: 목록 등록을 빼고 이슈 46 의 수정 전 증상을 본다.
    private bool EnlistSpouse(ushort id) => ConstructionProbe("spousenolist") || OfficerFate.Enlist(id);

    internal static string? PlaceSpouse(ushort id, ushort city, Func<OfficerAffiliation?> read, Func<bool> makeFree,
        Func<ushort, int> move, Func<bool> enlist)
    {
        if (city == 0)
            return "주인공의 도시를 확인할 수 없다";
        if (read() is not { } before)
            return "상대의 소속을 읽지 못했다";

        // 등용되었거나 이미 재야로 살고 있는 상대는 현재 배치를 보존한다.
        if (before.RoleId is >= RoleLord and <= RoleFree && before.CityId is > 0)
            return enlist() ? null : "상대를 장수 목록에 등록하지 못했다";

        bool emptyNpc = before.RoleId == RoleNpc && IsStorySpouse(id) && before.CityId is null;
        if (before.ForceId != null ||
            (!emptyNpc && before.RoleId is not (0 or RoleFree or RoleUndiscovered or RoleUnborn or RoleDead)))
            return "현재 소속이나 신분으로는 상대를 재야에 배치할 수 없다";

        // 신분 명령의 반환값은 호출 여부다. 실제 신분과 소재지는 다시 읽어 확인한다.
        if (before.RoleId != RoleFree && (!makeFree() || read() is not { RoleId: RoleFree, ForceId: null }))
            return "상대의 신분을 재야로 바꾸지 못했다";
        if (move(city) < 0 || read() is not { RoleId: RoleFree, ForceId: null } after || after.CityId != city)
            return "상대를 첫 만남의 도시로 옮기지 못했다";

        return enlist() ? null : "상대를 장수 목록에 등록하지 못했다";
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
