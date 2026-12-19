namespace S8.Titles;

// 전역 원군 동맹의 규칙(게임 메모리는 부르는 쪽이 읽고 쓴다). 원작은 달 처리(1C7943F)에서 동맹 달수를 매달 1 줄이고,
// 그 처리는 우리 MonthChanged 뒤에 온다. 0 이면 동맹이 없다. 전역 동안 원작이 바꾼 동맹은 원작 것을 남긴다.
public static class CampaignTies
{
    // 이번에 칸에 적을 값. 원작이 우리 동맹을 끊었으면 null(그 원군은 전역에서 빠진다).
    public static byte? Hold(CampaignRecord campaign, int key, byte cell, int months)
    {
        if (!campaign.SavedAlliances.ContainsKey(key))
            campaign.SavedAlliances[key] = cell;
        else if (campaign.HeldAlliances.TryGetValue(key, out byte held))
        {
            if (cell == 0)
                return null;
            if (cell > held)
                campaign.SavedAlliances[key] = cell; // 원작이 새로 맺거나 늘린 동맹
        }
        return campaign.HeldAlliances[key] = (byte)Math.Max(months, campaign.SavedAlliances[key]);
    }

    // 기록을 지우고 되돌릴 값을 준다. 원작이 끊었거나 새로 맺었으면 null(칸을 건드리지 않는다).
    public static byte? Release(CampaignRecord campaign, int key, byte cell)
    {
        campaign.SavedAlliances.Remove(key, out byte saved);
        return campaign.HeldAlliances.Remove(key, out byte held) && (cell == 0 || cell > held) ? null : saved;
    }

    // 이어지는 전역은 곧 올 달 처리만큼 전역 전 동맹의 남은 달도 줄인다.
    public static void PassMonth(CampaignRecord campaign)
    {
        foreach (int key in campaign.SavedAlliances.Keys.ToList())
            campaign.SavedAlliances[key] = (byte)Math.Max(0, campaign.SavedAlliances[key] - 1);
    }

    // 풍운 1.1.38 까지는 공격 편을 원작 연합 칸에 적었다. 아직 그 값이 남은 세력마다 되돌릴 [맹주, 표적, 남은 달].
    // current 는 지금 칸의 (맹주, 표적), passed 는 전역이 시작된 뒤 지난 달 처리 수.
    public static Dictionary<byte, int[]> OldCoalitions(CampaignRecord campaign, int passed, IReadOnlySet<byte> alive,
        Func<byte, (int Leader, int Target)> current)
    {
        var ours = campaign.SavedCoalitions.Where(s => current(s.Key) == (campaign.Attacker, campaign.Defender))
            .ToDictionary(s => s.Key, s => s.Value);
        bool Leads(int leader, int target) => ours.TryGetValue((byte)leader, out var own)
            ? own[0] == leader && own[1] == target
            : current((byte)leader) == (leader, target);
        return ours.ToDictionary(s => s.Key, s =>
        {
            int leader = s.Value[0], target = s.Value[1], months = s.Value[2] - passed;
            return months > 0 && alive.Contains((byte)leader) && alive.Contains((byte)target) && Leads(leader, target)
                ? new[] { leader, target, months } : [0, 0, 0];
        });
    }
}
