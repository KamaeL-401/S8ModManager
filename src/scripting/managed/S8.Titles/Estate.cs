#if PUNGUN_NEXT_ESTATE
namespace S8.Titles;

// 본채가 별채 자리와 실내 증설 자리를 연다. 공사는 개인별 한 건, 원래 시설은 준공 전까지 유지한다.
internal enum EstateBuilding { Empty, House, Study, GuestHall, Yard, Garden, Workshop, Library, Reception, Pavilion }
internal sealed record EstateLot(EstateBuilding Kind, int Level);
internal sealed record EstateWork(int Slot, EstateLot Target, int FinishMonth);

internal sealed record EstateState(ushort City, EstateLot[] Lots, EstateBuilding[] Rooms, EstateWork? Work)
{
    public static EstateState Empty(ushort city) =>
        new(city, Enumerable.Repeat(new EstateLot(EstateBuilding.Empty, 0), 5).ToArray(), [], null);

    public int Annexes => Lots[0].Level == 0 ? 0 : Lots[0].Level + 1;

    // 절대 월을 사용해 저장·재개나 월 경과 알림 중복에도 한 번만 완공한다.
    public EstateState At(int month)
    {
        if (Work is not { } work || work.FinishMonth > month)
            return this;
        if (Estate.IsRoom(work.Target.Kind))
            return this with { Rooms = [.. Rooms, work.Target.Kind], Work = null };

        var next = Lots.ToArray();
        next[work.Slot] = work.Target;
        return this with { Lots = next, Work = null };
    }
}

internal sealed record EstatePlan(int Slot, EstateLot Target, uint Gold, int Months, string Name, string Effect)
{
    public string Details => $"금 {Gold:N0}   {Months}개월   {Effect}";
}

internal static class Estate
{
    private sealed record Building(string Name, uint Price, string Purpose);

    private static readonly Dictionary<EstateBuilding, Building> Catalog = new()
    {
        [EstateBuilding.House] = new("본채", 500, "주거"),
        [EstateBuilding.Study] = new("서재", 250, "독서와 학문"),
        [EstateBuilding.GuestHall] = new("객당", 250, "손님 접대"),
        [EstateBuilding.Yard] = new("연무장", 300, "무예 수련"),
        [EstateBuilding.Garden] = new("정원", 200, "산책과 휴양"),
        [EstateBuilding.Workshop] = new("공방", 300, "기물 제작"),
        [EstateBuilding.Library] = new("장서실", 150, "서책 보관"),
        [EstateBuilding.Reception] = new("다실", 150, "벗과 차담"),
        [EstateBuilding.Pavilion] = new("침실", 200, "가족의 거처")
    };

    public static bool IsRoom(EstateBuilding kind) =>
        kind is EstateBuilding.Library or EstateBuilding.Reception or EstateBuilding.Pavilion;

    // Work saved in v1 only records the target and completion month.
    internal static int Months(EstateLot target) => IsRoom(target.Kind) ? 1 : target.Level;

    private static string HouseName(int level) => level switch { 1 => "초당", 2 => "저택", _ => "대저택" };
    internal static string Name(EstateLot lot) => lot.Kind == EstateBuilding.House
        ? HouseName(lot.Level) : Catalog[lot.Kind].Name;

    internal static string RoomList(EstateState state) =>
        state.Rooms.Length == 0 ? ""
        : "본채 안   " + string.Join(" · ", state.Rooms.Select(kind => Catalog[kind].Name));

    internal static string Purpose(EstateBuilding kind) => Catalog[kind].Purpose;

    public static IEnumerable<EstatePlan> Options(EstateState state, int slot)
    {
        if (state.Work is not null || slot < 0 || slot > state.Annexes)
            yield break;
        var lot = state.Lots[slot];

        foreach (var (kind, building) in Catalog)
        {
            if (IsRoom(kind))
            {
                if (slot == 0 && state.Rooms.Length < lot.Level && !state.Rooms.Contains(kind))
                {
                    var room = new EstateLot(kind, 1);
                    yield return new(slot, room, building.Price, Months(room), $"{building.Name} 증설",
                        building.Purpose);
                }

                continue;
            }

            if ((slot == 0) != (kind == EstateBuilding.House) ||
                (lot.Kind == EstateBuilding.Empty ? state.Lots.Any(other => other.Kind == kind) : lot.Kind != kind))
                continue;

            int level = lot.Level + 1;
            if (level > 3 || (slot > 0 && level > state.Lots[0].Level))
                continue;

            var next = new EstateLot(kind, level);
            string effect = slot == 0 ? $"별채 {level + 1}곳 · 실내 {level}칸" : $"{building.Purpose}  {level}단계";
            yield return new(slot, next, building.Price * (uint)level, Months(next),
                Name(next) + (level == 1 ? " 신축" : " 증축"), effect);
        }
    }

    // 결정 직전 다시 읽은 상태에 이 공사가 가능한지 검증한다. 목록에서 본 값으로 비용을 확정하지 않는다.
    public static EstateState? Start(EstateState state, EstatePlan choice, int month, uint money) =>
        money >= choice.Gold && Options(state, choice.Slot).Contains(choice)
            ? state with { Work = new(choice.Slot, choice.Target, month + choice.Months) } : null;

}
#endif
