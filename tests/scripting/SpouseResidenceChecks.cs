using S8.Scripting;
using static S8.Titles.TitleMod;

internal static class SpouseResidenceChecks
{
    internal static int Run()
    {
        int count = 0;
        void Check(bool ok)
        {
            if (!ok) throw new InvalidOperationException($"Spouse residence check {count + 1}");
            ++count;
        }
        var free = new OfficerAffiliation(10, null, null, null, null);
        var blank = free with { RoleId = 13 };
        foreach (ushort id in new ushort[] { 4035, 4040, 4055 })
        {
            Check(ResidenceFor(id, true, false, free) == ResidenceAction.Repair);
            Check(ResidenceFor(id, true, false, blank) == ResidenceAction.Confirm);
            Check(ResidenceFor(id, true, true, blank) == ResidenceAction.Skip);
            Check(ResidenceFor(id, false, false, free) == ResidenceAction.Skip);
            Check(ResidenceFor(id, true, false, free with { CityId = 45 }) == ResidenceAction.MarkChecked);
            Check(ResidenceFor(id, true, true, free with { ForceId = 2 }) == ResidenceAction.Skip);
        }
        Check(ResidenceFor(459, true, false, free) == ResidenceAction.Skip);
        Check(ResidenceFor(4041, true, false, free) == ResidenceAction.Skip);
        Check(ResidenceFor(4055, true, false, free with { RoleId = 14 }) == ResidenceAction.Skip);
        var current = blank;
        bool Activate() { current = free; return true; }
        int Move(ushort city) { current = current with { CityId = checked((byte)city) }; return 0; }
        int enlisted = 0;
        bool Enlist() { ++enlisted; return true; }
        Check(!PlaceSpouse(0, () => current, Activate, Move, Enlist) && current == blank);
        Check(!PlaceSpouse(66, () => current, () => true, Move, Enlist));
        Check(!PlaceSpouse(66, () => current, Activate, _ => -1, Enlist));
        Check(!PlaceSpouse(66, () => current, Activate, _ => 0, Enlist));
        Check(enlisted == 0);
        Check(PlaceSpouse(66, () => current, Activate, Move, Enlist) && current.CityId == 66 && enlisted == 1);
        // 이미 배치된 상대도 전체 장수 목록에는 빠져 있을 수 있다.
        Check(PlaceSpouse(1, () => current, Activate, Move, Enlist) && current.CityId == 66 && enlisted == 2);
        Check(!PlaceSpouse(1, () => current, Activate, Move, () => false));
        current = blank;
        Check(PlaceSpouse(12, () => current, Activate, Move, Enlist) && current == (free with { CityId = 12 }) && enlisted == 3);
        current = blank;
        Check(!PlaceSpouse(12, () => current, Activate, Move, () => false));
        return count;
    }
}
