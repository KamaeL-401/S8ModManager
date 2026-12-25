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

        bool Activate()
        {
            current = free;
            return true;
        }

        int Move(ushort city)
        {
            current = current with { CityId = checked((byte)city) };
            return 0;
        }

        int enlisted = 0;
        bool Enlist()
        {
            ++enlisted;
            return true;
        }

        Check(PlaceSpouse(4040, 0, () => current, Activate, Move, Enlist) is not null && current == blank);
        Check(PlaceSpouse(4040, 66, () => current, () => true, Move, Enlist) is not null);
        Check(PlaceSpouse(4040, 66, () => current, Activate, _ => -1, Enlist) is not null);
        Check(PlaceSpouse(4040, 66, () => current, Activate, _ => 0, Enlist) is not null);
        Check(enlisted == 0);
        Check(PlaceSpouse(4040, 66, () => current, Activate, Move, Enlist) is null && current.CityId == 66
            && enlisted == 1);

        // 이미 배치된 상대도 전체 장수 목록에는 빠져 있을 수 있다.
        Check(PlaceSpouse(4040, 1, () => current, Activate, Move, Enlist) is null && current.CityId == 66
            && enlisted == 2);
        Check(PlaceSpouse(4040, 1, () => current, Activate, Move, () => false) is not null);
        current = blank;
        Check(PlaceSpouse(4040, 12, () => current, Activate, Move, Enlist) is null
            && current == (free with { CityId = 12 }) && enlisted == 3);
        current = blank;
        Check(PlaceSpouse(4040, 12, () => current, Activate, Move, () => false)
            == "상대를 장수 목록에 등록하지 못했다");
        Check(PlaceSpouse(4040, 12, () => null, Activate, Move, Enlist) == "상대의 소속을 읽지 못했다");
        Check(PlaceSpouse(4040, 12, () => blank, Activate, Move, Enlist) == "상대의 신분을 재야로 바꾸지 못했다");
        Check(PlaceSpouse(4040, 12, () => free, Activate, _ => -1, Enlist) == "상대를 첫 만남의 도시로 옮기지 못했다");
        Check(RetryPaidSwap("fake", "pending"));
        Check(!RetryPaidSwap("fake", "decided"));
        Check(!RetryPaidSwap("fake", "replaced"));
        Check(!RetryPaidSwap("free", "pending"));
        Check(!RetryPaidSwap("appear", null));
        Check(MarriageBlock(OfficerRelation.None, false, 1, 1) is null);
        Check(MarriageBlock(OfficerRelation.None, false, 0, 1) == "주인공의 배우자 자리가 없다");
        Check(MarriageBlock(OfficerRelation.None, false, 1, 0) == "상대의 배우자 자리가 없다");
        Check(MarriageBlock(OfficerRelation.None, true, 1, 1) == "두 사람의 성별이 같다");
        Check(MarriageBlock(OfficerRelation.SwornSibling, false, 1, 1) == "두 사람은 이미 의형제다");
        Check(MarriageBlock(OfficerRelation.Enemy, false, 1, 1) == "두 사람은 원수 사이다");
        Check(MarriageBlock(OfficerRelation.Spouse, false, 1, 0) == "두 사람은 이미 부부다");

        var npc = free with { RoleId = 14 };
        foreach (ushort id in new ushort[] { 4034, 4035, 4036, 4037, 4038, 4039, 4040, 4052, 4053, 4054, 4055, 4056,
            4057, 4058, 4059 })
        {
            current = npc;
            int previous = enlisted;
            Check(PlaceSpouse(id, 25, () => current, Activate, Move, Enlist) is null);
            Check(current == (free with { CityId = 25 }) && enlisted == previous + 1);
            Check(ResidenceFor(id, true, false, npc) == ResidenceAction.Skip);
            Check(ResidenceFor(id, false, false, npc) == ResidenceAction.Skip);

            foreach (var assigned in new[] { npc with { CityId = 45 }, npc with { ForceId = 2 } })
            {
                current = assigned;
                Check(PlaceSpouse(id, 25, () => current, Activate, Move, Enlist) is not null && current == assigned);
            }
        }

        foreach (ushort id in new ushort[] { 459, 4033, 4041, 4051, 4060 })
        {
            current = npc;
            Check(PlaceSpouse(id, 25, () => current, Activate, Move, Enlist) is not null && current == npc);
        }

        return count;
    }
}
