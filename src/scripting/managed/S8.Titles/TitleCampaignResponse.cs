using S8.Scripting;

namespace S8.Titles;

// 전역 대응(12-10 결정 5): 인공지능이 선포한 전역에 플레이어가 끼어드는 창.
// - 플레이어가 전역 밖이면: 공격 편·방어 편 가운데 한쪽 당사자에게 참전(동맹)을 제안한다.
// - 플레이어가 한 편이면: 상대 편 원군을 회유하고, 중립 세력에게 동맹을 제안한다. 회유를 받아들인 세력은
//   상대 당사자와 원래 동맹이면 중립으로 빠지고, 아니면 우리 편으로 온다.
// 판정은 모두 원작 동맹 판정(CampaignProposalAccepted)이고, 사절은 주인공이다. 창을 닫으면 done 을 부른다.
public sealed partial class TitleMod
{
    private void OpenCampaignResponse(CampaignRecord seen, System.Action done, HashSet<byte>? asked = null)
    {
        asked ??= [];
        var state = LoadCampaigns();
        if (LiveCampaign(seen, state) is not { } campaign || PlayerForce() is not { } player)
        {
            done();
            return;
        }
        var map = ReadCampaignMap();
        bool? attackSide = campaign.Attacker == player || campaign.AttackHelpers.Contains(player) ? true
            : campaign.Defender == player || campaign.DefendHelpers.Contains(player) ? false : null;

        var rows = new List<(byte Force, string Label, string Status)>();
        if (attackSide is null)
        {
            rows.Add((campaign.Attacker, $"공격 편 참전 ({ForceName(campaign.Attacker)})", ""));
            rows.Add((campaign.Defender, $"방어 편 참전 ({ForceName(campaign.Defender)})", ""));
        }
        else
        {
            var enemy = attackSide.Value ? campaign.DefendHelpers : campaign.AttackHelpers;
            foreach (byte force in enemy)
                rows.Add((force, ForceName(force), "상대 원군, 회유"));
            foreach (byte force in CampaignCandidates(state, map, campaign).Where(f => f != player))
                rows.Add((force, ForceName(force), "중립, 동맹 제안"));
        }

        int chosen = -1;
        campaignScene?.Dispose();
        campaignScene = new UiScene();
        var list = campaignScene.Create("CampaignResponse");
        list.Selected = row => chosen = row;
        list.Closing = (decided, value) =>
        {
            campaignScene?.Dispose();
            campaignScene = null;
            if (chosen < 0)
                chosen = value;
            Guard("전역 대응", () =>
            {
                if (!decided || chosen < 0 || chosen >= rows.Count)
                {
                    done();
                    return;
                }
                void Reopen() => Guard("전역 대응", () => OpenCampaignResponse(campaign, done, asked));
                byte target = rows[chosen].Force;
                if (!asked.Add(attackSide is null ? (byte)0 : target))
                {
                    if (!World.Notify("이미 사절을 보냈습니다.", Reopen))
                        Reopen();
                    return;
                }
                string answer = RespondToCampaign(campaign, player, attackSide, target);
                if (!World.Notify(answer, Reopen))
                    Reopen();
            });
        };
        list.Show(DialogKind.List, "전역 대응",
            [.. rows.Select((r, i) => new UiRow(i, r.Label, asked.Contains(attackSide is null ? (byte)0 : r.Force) ? "사절 보냄" : r.Status))],
            caption: $"{RegionName(campaign.Region)} 전역. 사절을 보낼 곳을 고르십시오. 닫으면 진영 지도를 봅니다");
    }

    // 사절 하나의 결과를 기록에 반영하고 알릴 글을 돌려준다.
    private string RespondToCampaign(CampaignRecord seen, byte player, bool? attackSide, byte target)
    {
        var state = LoadCampaigns();
        if (LiveCampaign(seen, state) is not { } campaign)
            return "전역이 이미 끝났습니다.";
        ushort? envoy = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
        int months = Math.Max(1, CampaignMonths - (World.Date is { } date ? MonthIndex(date) - campaign.Start : 0));
        string result;
        if (attackSide is null)
        {
            bool attack = target == campaign.Attacker;
            if (!CampaignProposalAccepted(player, target, envoy))
                return $"{ForceName(target)}이(가) 참전 제안을 거절했습니다.";
            (attack ? campaign.AttackHelpers : campaign.DefendHelpers).Add(player);
            result = $"{ForceName(target)}이(가) 받아들였습니다. 우리 세력이 {(attack ? "공격" : "방어")} 편으로 참전합니다.";
        }
        else
        {
            var ours = attackSide.Value ? campaign.AttackHelpers : campaign.DefendHelpers;
            var theirs = attackSide.Value ? campaign.DefendHelpers : campaign.AttackHelpers;
            byte enemyLeader = attackSide.Value ? campaign.Defender : campaign.Attacker;
            if (!CampaignProposalAccepted(player, target, envoy))
                return $"{ForceName(target)}이(가) 제안을 거절했습니다.";
            if (theirs.Contains(target))
            {
                bool loyal = OriginallyAllied(campaign, enemyLeader, target);
                RemoveCampaignHelper(campaign, target);
                if (loyal)
                    result = $"{ForceName(target)}이(가) {ForceName(enemyLeader)}과(와)의 동맹은 지키되 이번 전역에서는 물러나 중립을 지킵니다.";
                else
                {
                    ours.Add(target);
                    result = $"{ForceName(target)}이(가) 회유에 응해 우리 편으로 돌아섰습니다.";
                }
            }
            else
            {
                ours.Add(target);
                result = $"{ForceName(target)}이(가) 동맹을 받아들여 우리 편으로 참전합니다.";
            }
        }
        KeepCampaignAlliances(campaign, months);
        SaveCampaigns(state);
        return result;
    }

    // 전역 전 동맹 표 값으로 본 동맹(우리가 전역 동안 걸어 둔 값은 빼고).
    private bool OriginallyAllied(CampaignRecord campaign, byte force, byte other) =>
        campaign.SavedAlliances.TryGetValue(force << 8 | other, out byte saved) ? saved > 0 : CampaignAllied(force, other);

    // 원군 하나를 전역에서 뺀다. 우리가 걸어 둔 동맹·연합 칸은 전역 전 값으로 돌린다.
    private void RemoveCampaignHelper(CampaignRecord campaign, byte helper)
    {
        foreach (int key in campaign.SavedAlliances.Keys.Where(k => (k >> 8) == helper || (k & 0xFF) == helper).ToList())
        {
            if (ForceRecord((byte)(key >> 8)) is var record and not 0)
                GameCode.Write(record + ForceAllianceOffset + (key & 0xFF), [campaign.SavedAlliances[key]]);
            campaign.SavedAlliances.Remove(key);
        }
        if (campaign.SavedCoalitions.Remove(helper, out var saved) && ForceTableRecord(helper) is var table and not 0)
        {
            GameCode.Write(table + CoalitionLeaderOffset, BitConverter.GetBytes((long)ForceTableRecord(saved[0])));
            GameCode.Write(table + CoalitionTargetOffset, BitConverter.GetBytes((long)ForceTableRecord(saved[1])));
            GameCode.Write(table + CoalitionMonthsOffset, [(byte)saved[2]]);
        }
        campaign.AttackHelpers.Remove(helper);
        campaign.DefendHelpers.Remove(helper);
    }

    // 저장된 전역 기록 가운데 같은 전역(공격·지방·시작 달이 같은 것).
    private CampaignRecord? LiveCampaign(CampaignRecord seen, CampaignState? state = null) =>
        (state ?? LoadCampaigns()).Active.FirstOrDefault(c =>
            c.Attacker == seen.Attacker && c.Region == seen.Region && c.Start == seen.Start);
}
