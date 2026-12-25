using S8.Scripting;

namespace S8.Titles;

// 전역 3단계(docs/design/Wind_Campaign.md): 플레이어 군주의 선포(야간 평정 「군사」 끝 칸 「전역」, 기법 다음. 낮 정규 평정에서는 흐림), 원군 청에 답하기,
// 외출 막기(전역 지방 도시로 들어갈 수 없고, 전역 지방 도시에서 나갈 수 없다).
public sealed partial class TitleMod
{
    private int campaignMenu;
    private byte[][]? campaignTitle;

    // 선포 연출(12-10 결정): 비책 발동 연출을 붉은 「전역」 제목으로, 설명 없이 띄운다.
    private byte[][] CampaignTitle() => campaignTitle ??= new[] { "name", "white", "blur", "mask" }
        .Select(layer => textures.Read(Asset($"scheme-title-campaign-{layer}.g1t"))).ToArray();
    private UiScene? campaignScene;

    private const byte CommanderRole = 2; // 신분 「도독」(TitleTravelHud.cs 의 신분 이름표, 12-07 실측)

    // 도독이면 자기 군단 번호. 군주나 다른 신분이면 null.
    private ulong? ProtagonistCorps() =>
        World.Protagonist?.GetComponent<OfficerAffiliationComponent>()
        ?.Read() is { RoleId: CommanderRole, CityId: { } city }
            ? World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().DistrictNumber ?? 0
            : null;

    private bool ProtagonistIsLord() =>
        World.Protagonist?.GetComponent<OfficerComponent>() is { } self &&
        World.Protagonist.GetComponent<OfficerAffiliationComponent>()?.Read() is { CityId: { } city } &&
        World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().LordId == self.Id;

    // 선포를 막는 까닭. 걸 수 있으면 null. 기획서 2장의 3·4·5번과 1장의 당사자 자격만 건다.
    private string? CampaignDeclareBlocked(CampaignState state, List<CampaignCity> map, byte force, int now)
    {
        if (!ProtagonistIsLord() && ProtagonistCorps() is null)
            return "군주나 도독만 전역을 선포할 수 있습니다.";
        if (CampaignOf(state, force) is not null)
            return "이미 전역을 치르는 중입니다.";

        // 전역은 한 번에 하나다. 진행 중인 전역이 끝나야 새로 선포한다(12-10 사용자 지시).
        if (state.Active.Count > 0)
            return "진행 중인 전역이 끝나야 새 전역을 선포할 수 있습니다.";
        if (state.LastEnded.TryGetValue(force, out int ended) && now - ended < CampaignCooldownMonths)
            return $"지난 전역이 끝난 지 {CampaignCooldownMonths}개월이 지나지 않았습니다.";
        if (!CampaignEligible(force, map))
            return "군단 2개 이상과 주목 이상의 관작이 있어야 전역을 선포할 수 있습니다.";

        return null;
    }

    // 고를 수 있는 상대: 그 지방에 도시가 있고, 전역이 걸리지 않은 지방이며, 상대도 자격이 있고 전역 중이 아닌 세력.
    // 선언하는 세력도 그 지방에 도시가 있어야 한다(12-10, 내 도시 0곳인 지방은 빼라). 도독은 자기 군단 도시가 있는
    // 지방만 고른다(12-10 결정).
    private List<(byte Defender, byte Region)> CampaignChoices(CampaignState state, List<CampaignCity> map, byte force)
    {
        var corps = ProtagonistIsLord() ? null : ProtagonistCorps();
        return
    [
        .. map.Where(c => c.Force != force && !state.Active.Any(a => a.Region == c.Region))
            .Where(c => map.Any(m => m.Force == force && m.Region == c.Region))
            .Where(c => corps is not { } own ||
                map.Any(m => m.Force == force && m.Corps == own && m.Region == c.Region))
            .Select(c => (c.Force, c.Region)).Distinct()
            .Where(t => CampaignOf(state, t.Force) is null && CampaignEligible(t.Force, map))
            .OrderBy(t => t.Region).ThenBy(t => t.Force)
    ];
    }

    private void OpenCampaignDeclare()
    {
        if (PlayerForce() is not { } force || World.Date is not { } date)
            return;

        if (!nightCouncilOpen || !IsCityNight())
        {
            World.Notify(CampaignDayReason);
            return;
        }

        var state = LoadCampaigns();
        var map = ReadCampaignMap();
        int now = MonthIndex(date);
        if (CampaignDeclareBlocked(state, map, force, now) is { } reason)
        {
            World.Notify(reason);
            return;
        }

        var choices = CampaignChoices(state, map, force);
        if (choices.Count == 0)
        {
            World.Notify("전역을 걸 수 있는 상대가 없습니다.");
            return;
        }

        int chosen = -1;
        campaignScene?.Dispose();
        campaignScene = new UiScene();
        var list = campaignScene.Create("CampaignDeclare");
        list.Selected = row => chosen = row;

        list.Closing = (accepted, value) =>
        {
            ProbeSchemeBattle($"전역 선포 창 닫힘: 결정 {accepted} 값 {value} 고른 줄 {chosen}");
            campaignScene?.Dispose();
            campaignScene = null;
            if (chosen < 0)
                chosen = value; // 줄을 눌러 바로 닫히면 고름 알림 없이 값만 온다
            if (!accepted || chosen < 0 || chosen >= choices.Count)
                return;

            var (defender, region) = choices[chosen];
            void Propose() =>
                Guard("전역 동맹 제안", () => OpenCampaignProposals(force, defender, region, now, [], []));
            SetCampaignSoldiers();
            if (!World.ShowActivation(CampaignTitle(), "전역", "", overCouncilMenu: true, closed: Propose,
                soldiers: true)) // 이름이 비면 입구가 거절한다
                Propose();
        };

        var rows = choices.Select((c, row) => new UiRow(row, RegionName(c.Region),
            $"{ForceName(c.Defender)}, 그 지방 도시 {map.Count(m => m.Region == c.Region && m.Force == c.Defender)}곳, "
            +
            $"내 도시 {map.Count(m => m.Region == c.Region && m.Force == force)}곳")).ToArray();
        list.Show(DialogKind.List, "전역 선포", rows,
            caption: $"그 지방의 상대 도시를 모두 빼앗으면 이깁니다. {CampaignMonths}개월을 버티면 상대가 이깁니다");
    }

    // 선포 뒤 평정실에서 동맹을 제안한다(12-10 결정 2·5). 한 세력씩 골라 제안하면 원작 판정으로 답이 나오고, 창을 닫으면
    // 전역이 시작되며 방어 쪽이 남은 세력에게 제안한다.
    private void OpenCampaignProposals(byte force, byte defender, byte region, int now, HashSet<byte> asked,
        HashSet<byte> accepted)
    {
        var state = LoadCampaigns();
        var map = ReadCampaignMap();
        if (CampaignDeclareBlocked(state, map, force, now) is { } late)
        {
            World.Notify(late);
            return;
        }

        var probe = new CampaignRecord { Attacker = force, Defender = defender, Region = region, Start = now };
        var candidates = CampaignCandidates(state, map, probe);
        var allies = candidates.Where(f => CampaignAllied(force, f)).ToHashSet(); // 제안 없이 참전
        int chosen = -1;
        campaignScene?.Dispose();
        campaignScene = new UiScene();

        var list = campaignScene.Create("CampaignProposals");
        list.Selected = row => chosen = row;

        list.Closing = (decided, value) =>
        {
            campaignScene?.Dispose();
            campaignScene = null;
            if (chosen < 0)
                chosen = value;
            Guard("전역 동맹 제안", () =>
            {
                if (decided && chosen >= 0 && chosen < candidates.Count && !allies.Contains(candidates[chosen]) &&
                    asked.Add(candidates[chosen]))
                {
                    byte target = candidates[chosen];
                    ushort? envoy = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
                    bool yes = CampaignProposalAccepted(force, target, envoy);
                    if (yes)
                        accepted.Add(target);

                    // 답을 알린 창이 닫힌 뒤 목록을 다시 연다(선포 연출 뒤와 같은 자리).
                    if (!World.Notify(yes ? $"{ForceName(target)}이(가) 동맹을 받아들였습니다."
                        : $"{ForceName(target)}이(가) 동맹을 거절했습니다.",
                            () => Guard("전역 동맹 제안",
                                () => OpenCampaignProposals(force, defender, region, now, asked, accepted))))
                        ReopenCampaignProposals(force, defender, region, now, asked, accepted);
                    return;
                }

                if (decided && chosen >= 0 && chosen < candidates.Count)
                {
                    ReopenCampaignProposals(force, defender, region, now, asked, accepted);
                    return;
                }

                var latest = LoadCampaigns();
                StartCampaign(latest, ReadCampaignMap(), force, defender, region, now, accepted);
                SaveCampaigns(latest);

                // 선포 세력은 그 평정에서 바로 출진할 수 있다(12-20). 출진 허용은 방을 열 때 정해지므로 다시 청한다.
                if (nightCouncilOpen && ProtagonistCampaignCity())
                    CouncilRoomScene.OpenWithCommands(allowSortie: true);
                ProbeSchemeBattle(
                    $"전역 선포(플레이어): {ForceName(force)} → {ForceName(defender)} {RegionName(region)}");
                ShowCampaignCamps(latest.Active[^1], overCouncilMenu: true); // 평정실에서 바로 진영을 보인다
                RequestCampaignNotices();
            });
        };

        var rows = candidates.Select((f, row) => new UiRow(row, ForceName(f),
            allies.Contains(f) ? "기존 동맹, 참전" :
            !asked.Contains(f) ? "제안하지 않음" : accepted.Contains(f) ? "동맹 수락" : "거절")).ToArray();
        list.Show(DialogKind.List, "동맹 제안", rows,
            caption: $"{CampaignMonths}개월 전역 동안 함께 싸울 세력에게 동맹을 제안합니다. 닫으면 전역이 시작됩니다");
    }

    // 닫히는 창 안에서는 새 창을 열 수 없다(ShowDialog 가 InvalidBinding). 비책·건설처럼 평정이 한가해진 뒤 연다.
    private void ReopenCampaignProposals(byte force, byte defender, byte region, int now, HashSet<byte> asked,
        HashSet<byte> accepted)
    {
        pendingCounters.Enqueue(() =>
            Guard("전역 동맹 제안", () => OpenCampaignProposals(force, defender, region, now, asked, accepted)));
        World.RequestPlayerReady();
    }

    private bool InCampaignRegion(int city)
    {
        var state = LoadCampaigns();
        if (state.Active.Count == 0 || city <= 0 || city > World.MaxCityId)
            return false;

        byte region = CampaignRegionOf(city);
        return state.Active.Any(c => c.Region == region);
    }

    // 막는 까닭. 갈 수 있으면 null.
    private string? CampaignTravelBlocked(int from, int to)
    {
        if (InCampaignRegion(from))
            return "전역 지방이라 외출 불가";
        if (InCampaignRegion(to))
            return "전역 지방이라 진입 불가";
        return null;
    }
}
