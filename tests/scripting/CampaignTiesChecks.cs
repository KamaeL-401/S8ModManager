using S8.Titles;

// 전역 동맹이 원작 동맹·연합을 지우지 않는지. 달마다 우리 처리 → 원작 달 처리(1 감소) 순서로 돈다.
internal static class CampaignTiesChecks
{
    private const int Key = 3 << 8 | 5;

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    // before 에서 시작한 여섯 달 전역. change 는 그달 처리 뒤 원작이 칸에 적는 값. 끝난 뒤(달 처리 전) 칸 값과 이탈한 달을 준다.
    private static (byte Cell, int Left) Play(byte before, int changeMonth = 0, byte change = 0)
    {
        var campaign = new CampaignRecord { Attacker = 3, Defender = 4, Start = 100 };
        byte cell = CampaignTies.Hold(campaign, Key, before, 6)!.Value;

        for (int passed = 1; passed < 6; ++passed)
        {
            if (CampaignTies.Hold(campaign, Key, cell, 6 - passed + 1) is not { } held)
            {
                CampaignTies.Release(campaign, Key, cell);
                return (cell, passed);
            }

            cell = held;
            CampaignTies.PassMonth(campaign);
            cell = (byte)Math.Max(0, cell - 1);
            Expect(cell > 0, $"{passed}번째 달에 전역 동맹이 먼저 끊김");
            if (passed == changeMonth)
                cell = change;
        }

        cell = CampaignTies.Release(campaign, Key, cell) ?? cell;
        Expect(campaign.SavedAlliances.Count == 0 && campaign.HeldAlliances.Count == 0, "끝난 전역에 동맹 기록이 남음");
        return (cell, 0);
    }

    public static int Run()
    {
        Expect(Play(0) == (0, 0), "동맹이 없던 세력은 전역 뒤에도 없어야 한다");
        Expect(Play(12) == (7, 0), "원래 동맹 12달은 다섯 달 처리 뒤 7달이어야 한다");
        Expect(Play(3) == (0, 0), "전역 중에 끝날 동맹은 전역 뒤에 없어야 한다");
        Expect(Play(0, 2, 24) == (21, 0), "전역 중 새로 맺은 동맹이 남아야 한다");
        Expect(Play(0, 5, 24) == (24, 0), "마지막 달에 맺은 동맹이 남아야 한다");
        Expect(Play(12, 2, 0) == (0, 3), "원작이 끊은 동맹은 되살리지 않고 원군에서 빠져야 한다");
        Expect(Play(12, 5, 0) == (0, 0), "마지막 달에 끊긴 동맹을 되살리면 안 된다");

        // 예전 판 저장: 세력 3 이 4 를 노린 전역(원군 5·6·7). 5·6 은 원래 세력 5 가 맹주인 대(對) 8 연합 10달이었다.
        var old = new CampaignRecord { Attacker = 3, Defender = 4, AttackHelpers = [5, 6, 7] };
        old.SavedCoalitions = new() { [3] = [0, 0, 0], [5] = [5, 8, 10], [6] = [5, 8, 10], [7] = [0, 0, 0] };
        HashSet<byte> alive = [3, 4, 5, 6, 7, 8];
        var ours = CampaignTies.OldCoalitions(old, 4, alive, f => f is 3 or 5 or 6 or 7 ? (3, 4) : (0, 0));
        Expect(ours.Count == 4 && ours[3].SequenceEqual([0, 0, 0]) && ours[5].SequenceEqual([5, 8, 6]) &&
               ours[6].SequenceEqual([5, 8, 6]) && ours[7].SequenceEqual([0, 0, 0]),
               "예전 연합을 남은 달까지 되돌려야 한다");

        var changed = CampaignTies.OldCoalitions(old, 4, alive, f => f is 5 or 6 ? (6, 4) : (3, 4));
        Expect(changed.Count == 2 && !changed.ContainsKey(5) && !changed.ContainsKey(6),
            "원작이 바꾼 연합은 건드리면 안 된다");
        var dead = CampaignTies.OldCoalitions(old, 4, new HashSet<byte> { 3, 4, 5, 6, 7 }, _ => (3, 4));
        Expect(dead.Values.All(v => v[0] == 0), "표적이 망한 연합은 되살리면 안 된다");
        Expect(CampaignTies.OldCoalitions(old, 10, alive, _ => (3, 4)).Values.All(v => v[0] == 0),
            "기간이 지난 연합은 되살리면 안 된다");

        return 11;
    }
}
