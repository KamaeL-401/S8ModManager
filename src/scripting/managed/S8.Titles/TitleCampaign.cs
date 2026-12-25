using S8.Scripting;

namespace S8.Titles;

// 전역(docs/design/Wind_Campaign.md). 한 지방을 두고 몇 달 이어지는 전쟁의 틀이다. 전투는 원본 출진이 한다.
// 1단계: 전역 기록, 당사자 자격, 인공지능 선포, 원군 동맹, 달마다 승패 판정.
// 2단계: 야간 평정 출진 허용, 인공지능 월별 출진(방어 쪽 먼저, 다음 공격 쪽).
// 원군은 동맹만 건다. 전투마다 원군을 보낼지 묻는 것은 원본이 한다.
public sealed class CampaignRecord
{
    public byte Attacker { get; set; }
    public byte Defender { get; set; }
    public byte Region { get; set; }
    public int Start { get; set; } // 연*12 + 월-1
    public List<byte> AttackHelpers { get; set; } = [];
    public List<byte> DefendHelpers { get; set; } = [];
    // 전역이 없었다면 원본 동맹 표에 있을 값. (세력 << 8 | 상대) → 값. 끝나면 되돌린다(CampaignTies).
    public Dictionary<int, byte> SavedAlliances { get; set; } = [];
    // 우리가 그 칸에 마지막으로 적은 값. 칸이 이보다 크거나 0 이면 원작이 바꾼 것이다.
    public Dictionary<int, byte> HeldAlliances { get; set; } = [];
    // 풍운 1.1.38 까지 쓰던 원작 연합 칸 백업. 세력 → [맹주, 표적, 남은 달]. 한 번 되돌리고 비운다.
    public Dictionary<byte, int[]> SavedCoalitions { get; set; } = [];
}

public sealed class CampaignState
{
    public List<CampaignRecord> Active { get; set; } = [];
    public List<CampaignResult> PendingResults { get; set; } = [];
    public Dictionary<byte, int> LastEnded { get; set; } = []; // 공격 세력 → 마지막 전역이 끝난 달
    public List<string> PendingNotices { get; set; } = []; // 평정 뒤 도시로 돌아와서 띄울 사자 보고
    public List<CampaignRecord> PendingCampMaps { get; set; } = []; // 사자 보고 뒤에 진영 지도를 보일 새 전역(인공지능 선포)
    public int DeclareMonth { get; set; } = -1; // 인공지능 선포를 마지막으로 굴린 달
    public int SortieMonth { get; set; } = -1; // 인공지능 월별 출진을 마지막으로 넣은 달(연*12 + 월-1)
}

public sealed partial class TitleMod
{
    private const string CampaignSaveKey = "wind-campaigns";
    private const int CampaignMonths = 6;
    private const int CampaignCooldownMonths = 12;
    private const int CampaignMinCorps = 2;
    private const int CampaignLowestRank = 31; // 관작 번호: 1 황제, 2~15 왕, 16~28 공, 29 승상, 30 대장군, 31 주목
    private const int CampaignTroopRatio = 150; // 지방 안 병력 합이 방어 쪽의 1.5배 이상

    // 세력 기록: +0x1D8 관작 기록(+8 번호), +0x149+상대 번호 동맹 표. 장수 +0x18 이 세력.
    private const int ForceRankOffset = 0x1D8, ForceAllianceOffset = 0x149;

    private void RegisterCampaign()
    {
        World.MonthChanged += AdvanceCampaigns;
        World.PlayerReady += ShowCampaignNotices;
        campaignMenu = AddMenu(MenuSurface.CouncilCampaign, "전역", OpenCampaignDeclare, templateId: 0, insertAfter: 0);

        // 선포는 야간이다(12-09). 낮 정규 평정에서는 흐리게 두고, 야간 평정실이 열릴 때만 푼다(LockNightCouncilMenus).
        SetMenuDisabled(campaignMenu, true, CampaignDayReason);
    }

    private void UnregisterCampaign()
    {
        World.MonthChanged -= AdvanceCampaigns;
        World.PlayerReady -= ShowCampaignNotices;
        CloseCampaignResult();
    }

    private const string CampaignDayReason = "전역은 야간 평정에서 선포합니다.";

    private CampaignState LoadCampaigns() => World.SaveData.Get<CampaignState>(CampaignSaveKey) ?? new();

    private void SaveCampaigns(CampaignState state)
    {
        World.SaveData.Set(CampaignSaveKey, state);
        SyncSpyCampaignCities(state); // TitleSpyReports.cs
    }

    private static int MonthIndex(GameDate date) => date.Year * 12 + date.Month - 1;

    // 활성 전역 가운데 이 세력이 공격·방어·원군으로 낀 것.
    private static CampaignRecord? CampaignOf(CampaignState state, byte force) =>
        state.Active.FirstOrDefault(c => c.Attacker == force || c.Defender == force ||
                                         c.AttackHelpers.Contains(force) || c.DefendHelpers.Contains(force));

    private void AdvanceCampaigns(MonthChangedInfo month)
    {
        var state = LoadCampaigns();
        var map = ReadCampaignMap();
        int now = MonthIndex(month.Current);
        ReleaseOldCoalitions(state, now - 1);

        // 밤을 건너뛰어 지난달 출진을 못 넣었으면 지금 넣는다. 원본 행군 줄은 다음 개인·달력 경계에서 돈다.
        if (state.SortieMonth < now - 1 && state.Active.Count > 0)
            QueueCampaignSorties(state, map, now - 1);
        foreach (var campaign in state.Active.ToList())
        {
            int defended = map.Count(c => c.Region == campaign.Region && c.Force == campaign.Defender);
            bool won = defended == 0, held = now - campaign.Start >= CampaignMonths;
            if (won || held)
            {
                EndCampaign(state, campaign, now, won);
                continue;
            }

            // 원작 달 처리가 곧 1 을 줄인다. 하나 더 적어야 마지막 달까지 동맹이 이어진다.
            KeepCampaignAlliances(campaign, CampaignMonths - (now - campaign.Start) + 1);
            CampaignTies.PassMonth(campaign);
        }

        // 밤을 건너뛰어 지난달 인공지능 선포를 못 굴렸으면 지금 굴린다.
        if (state.DeclareMonth < now - 1)
            RollAiCampaigns(state, map, now - 1);
        SaveCampaigns(state);
    }

    private sealed record CampaignCity(ushort Id, byte Force, byte Region, long Troops, ulong Corps,
        IReadOnlyList<ushort> Links);

    private List<CampaignCity> ReadCampaignMap()
    {
        List<CampaignCity> cities = [];
        for (ushort id = 1; id <= World.MaxCityId; ++id)
        {
            if (World.TryGetCity(id) is not { } city ||
                city.GetComponent<CityComponent>() is not { IsBound: true } data)
                continue;

            var affiliation = city.GetComponent<CityAffiliationComponent>()!.Read();
            if (affiliation.ForceId is not { } force)
                continue;

            var handle = World.City(id);
            cities.Add(new(id, force, CampaignRegionOf(id), handle.Troops,
                affiliation.DistrictNumber ?? 0, handle.AdjacentCityIds));
        }

        return cities;
    }

    // 세력 기록 주소. 그 세력 도시의 군주 장수 기록 +0x18 로 찾는다.
    private nint ForceRecord(byte force)
    {
        for (ushort id = 1; id <= World.MaxCityId; ++id)
        {
            if (World.TryGetCity(id)?.GetComponent<CityAffiliationComponent>()?.Read() is not { } a ||
                a.ForceId != force ||
                a.LordId is not { } lord)
                continue;

            nint root = ReadPointer(GameCode.ModuleBase + GameRootPointer);
            nint officer = root == 0 ? 0 : ReadPointer(root + OfficerTableOffset + lord * 8);
            nint record = officer == 0 ? 0 : ReadPointer(officer + OfficerForceOffset);

            return record != 0 &&
                BitConverter.ToInt64(GameCode.Read(record, sizeof(long))) == GameCode.ModuleBase + ForceVtable
                ? record : 0;
        }

        return 0;
    }

    private static nint ReadPointer(nint address) => (nint)BitConverter.ToInt64(GameCode.Read(address, sizeof(long)));

    // 군단 2개 이상, 군주 관작 주목 이상.
    private bool CampaignEligible(byte force, List<CampaignCity> map)
    {
        if (map.Where(c => c.Force == force).Select(c => c.Corps).Distinct().Count() < CampaignMinCorps)
            return false;

        nint record = ForceRecord(force);
        nint rank = record == 0 ? 0 : ReadPointer(record + ForceRankOffset);
        int id = rank == 0 ? 0 : BitConverter.ToUInt16(GameCode.Read(rank + 8, sizeof(ushort)));

        return id is >= 1 and <= CampaignLowestRank;
    }

    // 인공지능 선포는 정기 평정 달(1·4·7·10월, MonthIndex % 3 == 0)에만 한 번, 플레이어가 야간에 들어갈 때 굴린다.
    // 무조건 선포하던 것을 설정 확률(기본 20%, 최대 50%, PungunRules.Campaign)로 줄였다(12-14 사용자 지시).
    // 통합치트 「매월 평정」을 켜도 분기 기준은 그대로다. 나머지 달은 굴린 것으로만 적는다.
    private void RollAiCampaigns(CampaignState state, List<CampaignCity> map, int month)
    {
        state.DeclareMonth = month;
        if (month % 3 == 0 && Random.Shared.Next(100) < PungunRules.Current.CampaignOrDefault.DeclarePercent)
            DeclareAiCampaigns(state, map, month);
    }

    private void DeclareAiCampaigns(CampaignState state, List<CampaignCity> map, int now)
    {
        byte? player = PlayerForce();
        foreach (byte attacker in map.Select(c => c.Force).Distinct().ToList())
        {
            // 전역은 한 번에 하나다(12-10 사용자 지시). 진행 중이거나 방금 하나를 걸었으면 더 걸지 않는다.
            if (state.Active.Count > 0)
                break;
            if (attacker == player || CampaignOf(state, attacker) is not null ||
                (state.LastEnded.TryGetValue(attacker, out int ended) && now - ended < CampaignCooldownMonths) ||
                !CampaignEligible(attacker, map))
                continue;
            if (BestCampaignTarget(state, map, attacker) is not { } target)
                continue;

            StartCampaign(state, map, attacker, target.Defender, target.Region, now);
        }
    }

    private void StartCampaign(CampaignState state, List<CampaignCity> map, byte attacker, byte defender,
        byte region, int now,
        IReadOnlySet<byte>? attackerAccepted = null)
    {
        var campaign = new CampaignRecord { Attacker = attacker, Defender = defender, Region = region, Start = now };
        CallCampaignHelpers(state, map, campaign, attackerAccepted);
        state.Active.Add(campaign);
        if (attackerAccepted is null)
            state.PendingCampMaps.Add(campaign);
    }

    // 지방마다: 자기 도시 2곳 이상, 그 지방에서 자기 도시에 붙은 적 도시가 있고, 방어 세력도 자격이 있으며,
    // 지방 안 병력 합이 방어 쪽의 1.5배 이상. 그 가운데 병력 비가 가장 큰 곳.
    private (byte Defender, byte Region)? BestCampaignTarget(CampaignState state, List<CampaignCity> map, byte attacker)
    {
        (byte, byte)? best = null;
        double bestRatio = 0;
        var byId = map.ToDictionary(c => c.Id);

        foreach (var region in map.Where(c => c.Force == attacker).GroupBy(c => c.Region))
        {
            if (region.Count() < 2 || state.Active.Any(c => c.Region == region.Key))
                continue;
            var fronts = region.SelectMany(c => c.Links)
                .Where(id => byId.TryGetValue(id, out var other) && other.Region == region.Key &&
                    other.Force != attacker &&
                             !World.City(id).AlliedWith(region.First().Id))
                .Select(id => byId[id].Force).Distinct();

            foreach (byte defender in fronts)
            {
                if (CampaignOf(state, defender) is not null || !CampaignEligible(defender, map))
                    continue;

                long own = region.Sum(c => c.Troops);
                long theirs =
                    Math.Max(1, map.Where(c => c.Region == region.Key && c.Force == defender).Sum(c => c.Troops));
                double ratio = (double)own / theirs;
                if (own * 100 >= theirs * CampaignTroopRatio && ratio > bestRatio)
                    (best, bestRatio) = ((defender, region.Key), ratio);
            }
        }

        return best;
    }

    // 동맹 제안(12-10 결정 2·3): 당사자가 다른 세력에게 전역 기간 동안의 동맹을 제안하고, 받은 세력은 원작 동맹 판정
    // (Diplomacy.PredictAlliance, 인공지능이 동맹을 보내기 전에 쓰는 판정)으로 답한다. 양쪽 제안을 다 받아들이면 우호가 높은
    // 쪽, 둘 다 거절하면 중립. 플레이어가 선포한 전역은 공격 쪽 제안을 평정실에서 플레이어가 고른다(TitleCampaignPlayer.cs).
    private List<byte> CampaignCandidates(CampaignState state, List<CampaignCity> map, CampaignRecord campaign) =>
    [
        .. map.Select(c => c.Force).Distinct()
            .Where(f => f != campaign.Attacker && f != campaign.Defender && CampaignOf(state, f) is null)
    ];

    private ushort? ForceLord(byte force)
    {
        for (ushort id = 1; id <= World.MaxCityId; ++id)
            if (World.TryGetCity(id)?.GetComponent<CityAffiliationComponent>()
                ?.Read() is { ForceId: { } f, LordId: { } lord } && f == force)
                return lord;
        return null;
    }

    // proposer 쪽이 target 에게 제안했을 때 원작 판정으로 받아들이는지. envoy 가 없으면 제안하는 세력의 군주가 간다.
    private bool CampaignProposalAccepted(byte proposer, byte target, ushort? envoy = null)
    {
        if ((envoy ?? ForceLord(proposer)) is not { } sender || ForceLord(target) is not { } lord)
            return false;

        bool accepted = Diplomacy.PredictAlliance(sender, lord);
        ProbeSchemeBattle(
            $"전역 동맹 제안: {ForceName(proposer)} → {ForceName(target)} {(accepted ? "수락" : "거절")}");
        return accepted;
    }

    // 원작 동맹 표(세력 +0x149+상대 번호)에 동맹이 있는지.
    private bool CampaignAllied(byte force, byte other)
    {
        nint record = ForceRecord(force);
        return record != 0 && GameCode.Read(record + ForceAllianceOffset + other, 1)[0] > 0;
    }

    // attackerAccepted: 공격 쪽 제안을 이미 받아들인 세력(플레이어 선포). null 이면 공격 쪽도 모두에게 제안한다.
    private void CallCampaignHelpers(CampaignState state, List<CampaignCity> map, CampaignRecord campaign,
        IReadOnlySet<byte>? attackerAccepted = null)
    {
        var anyCity = map.GroupBy(c => c.Force).ToDictionary(g => g.Key, g => g.First().Id);
        byte? player = PlayerForce();

        foreach (byte helper in CampaignCandidates(state, map, campaign))
        {
            // 이미 동맹인 세력은 제안 없이 그 편으로 참전한다. 원작 판정은 동맹을 또 맺자는 제안을 거절한다(12-10 사용자 지시).
            bool alliedAttacker = CampaignAllied(campaign.Attacker, helper),
                alliedDefender = CampaignAllied(campaign.Defender, helper);
            // 플레이어 세력은 전역 대응 창에서 스스로 고른다(기존 동맹이면 그 편으로 바로 참전).
            if (helper == player && !alliedAttacker && !alliedDefender)
                continue;

            bool toAttacker = alliedAttacker || (!alliedDefender && (attackerAccepted is null
                ? CampaignProposalAccepted(campaign.Attacker, helper)
                : attackerAccepted.Contains(helper)));
            bool toDefender =
                alliedDefender || (!alliedAttacker && CampaignProposalAccepted(campaign.Defender, helper));
            if (toAttacker && toDefender)
            {
                var city = World.City(anyCity[helper]);
                bool attacker = city.ForceFriendship(campaign.Attacker) >= city.ForceFriendship(campaign.Defender);
                (toAttacker, toDefender) = (attacker, !attacker);
            }

            if (toAttacker)
                campaign.AttackHelpers.Add(helper);
            else if (toDefender)
                campaign.DefendHelpers.Add(helper);
        }

        KeepCampaignAlliances(campaign, CampaignMonths);
    }

    // 원작 연합은 그대로 두고 양쪽 모두 당사자와 각 원군 사이에만 동맹을 맺는다.
    private void KeepCampaignAlliances(CampaignRecord campaign, int months)
    {
        foreach (byte helper in campaign.AttackHelpers.ToList())
            SetCampaignAlliance(campaign, campaign.Attacker, helper, months);
        foreach (byte helper in campaign.DefendHelpers.ToList())
            SetCampaignAlliance(campaign, campaign.Defender, helper, months);
    }

    private void SetCampaignAlliance(CampaignRecord campaign, byte a, byte b, int months)
    {
        foreach (var (from, to) in new[] { (a, b), (b, a) })
        {
            nint record = ForceRecord(from);
            if (record == 0)
                continue;

            nint cell = record + ForceAllianceOffset + to;
            int key = from << 8 | to;
            if (CampaignTies.Hold(campaign, key, GameCode.Read(cell, 1)[0], months) is not { } value)
            {
                ProbeSchemeBattle($"전역 원군 이탈: {ForceName(b)} (원작 외교로 동맹이 끊김)");
                RemoveCampaignHelper(campaign, b);
                return;
            }

            GameCode.Write(cell, [value]);
        }
    }

    private void ReleaseCampaignAlliance(CampaignRecord campaign, int key)
    {
        nint record = ForceRecord((byte)(key >> 8));
        nint cell = record + ForceAllianceOffset + (key & 0xFF);
        if (CampaignTies.Release(campaign, key, record == 0 ? (byte)0 : GameCode.Read(cell, 1)[0]) is { } value &&
            record != 0)
            GameCode.Write(cell, [value]);
    }

    // 예전 판이 원작 연합 칸에 적어 둔 전역을 걷는다. +0x1C8 맹주 기록, +0x1D0 표적 기록, +0x1C2 남은 달.
    // month 는 원작 달 처리를 마친 마지막 달.
    private bool ReleaseOldCoalitions(CampaignState state, int month)
    {
        var old = state.Active.Where(c => c.SavedCoalitions.Count > 0).ToList();
        if (old.Count == 0)
            return false;

        nint root = ReadPointer(GameCode.ModuleBase + GameRootPointer);
        nint Record(int force) => root == 0 || force is < 1 or > 0x78 ? 0 : ReadPointer(root + 0x557390 + force * 8);
        int Id(nint at) => ReadPointer(at) is var record and not 0 ? GameCode.Read(record + 8, 1)[0] : 0;
        var alive = ReadCampaignMap().Select(c => c.Force).ToHashSet();

        foreach (var campaign in old)
        {
            foreach (var (force, back) in CampaignTies.OldCoalitions(campaign,
                Math.Max(0, month - campaign.Start), alive,
                         f => Record(f) is var r and not 0 ? (Id(r + 0x1C8), Id(r + 0x1D0)) : (0, 0)))
            {
                nint record = Record(force);
                GameCode.Write(record + 0x1C8, BitConverter.GetBytes((long)Record(back[0])));
                GameCode.Write(record + 0x1D0, BitConverter.GetBytes((long)Record(back[1])));
                GameCode.Write(record + 0x1C2, [(byte)back[2]]);
                ProbeSchemeBattle(
                    $"예전 전역 연합 정리: {ForceName(force)} → 맹주 {back[0]} 표적 {back[1]} 남은 달 {back[2]}");
            }

            campaign.SavedCoalitions.Clear();
            // 연합 대신 동맹으로 묶는다(공격 편은 연합 칸만 있었다).
            KeepCampaignAlliances(campaign, Math.Max(1, CampaignMonths - (month - campaign.Start)));
        }

        return true;
    }

    private void EndCampaign(CampaignState state, CampaignRecord campaign, int now, bool attackerWon)
    {
        if (PlayerForce() is { } player && World.Protagonist?.GetComponent<OfficerComponent>() is { } hero)
        {
            bool attack = player == campaign.Attacker || campaign.AttackHelpers.Contains(player);
            if (attack || player == campaign.Defender || campaign.DefendHelpers.Contains(player))
            {
                state.PendingResults.Add(new(attack == attackerWon, hero.Id));
            }
        }

        foreach (int key in campaign.SavedAlliances.Keys.ToList())
            ReleaseCampaignAlliance(campaign, key);
        state.Active.Remove(campaign);
        state.LastEnded[campaign.Attacker] = now;
        string region = RegionName(campaign.Region);
        state.PendingNotices.Add(attackerWon
            ? $"보고드립니다. {ForceName(campaign.Attacker)}이(가) {region}의 {ForceName(campaign.Defender)} 도시를 모두 빼앗아 전역을 끝냈습니다."
            : $"보고드립니다. {ForceName(campaign.Defender)}이(가) {region}에서 {CampaignMonths}개월을 버텨 {ForceName(campaign.Attacker)}의 전역이 끝났습니다.");
    }

    // 인공지능 선포를 알리는 전령 대사. 플레이어가 선포한 전역은 전령 대사를 내지 않는다(12-10 사용자 지시).
    private string CampaignAnnouncement(CampaignRecord campaign)
    {
        string helpers = string.Join(" ", new[]
        {
            campaign.AttackHelpers.Count > 0
                ? $"{string.Join(", ", campaign.AttackHelpers.Select(ForceName))}이(가) 공격 쪽 원군으로," : "",
            campaign.DefendHelpers.Count > 0
                ? $"{string.Join(", ", campaign.DefendHelpers.Select(ForceName))}이(가) 방어 쪽 원군으로 섰습니다."
                : "",
        }.Where(s => s.Length > 0));
        return $"큰일입니다! {ForceName(campaign.Attacker)}이(가) {RegionName(campaign.Region)}에서 {ForceName(campaign.Defender)}에게 전역을 선포했습니다. {helpers}".TrimEnd();
    }

    // 평정실 안에서는 사자 대사가 뜨지 않아, 선포·종결 보고는 모아 두었다가 도시로 돌아왔을 때 띄운다.
    // 도시 시설 메뉴가 열릴 때(평정이 끝나 도시로 나온 뒤) 쌓인 보고가 있으면 준비 알림을 청한다.
    private void RequestCampaignNotices()
    {
        if (World.SessionId != 0 && resultQueue.Count == 0 && LoadCampaigns() is { } state &&
            (state.PendingResults.Count > 0 || state.PendingNotices.Count > 0 || state.PendingCampMaps.Count > 0))
            World.RequestPlayerReady();
    }

    private void ShowCampaignNotices()
    {
        if (World.SessionId == 0 || World.PlayerReadyPlace != PlayerReadyPlace.City || resultQueue.Count > 0)
            return;

        var state = LoadCampaigns();
        if (World.Date is { } today && ReleaseOldCoalitions(state, MonthIndex(today)))
            SaveCampaigns(state);
        if (state.PendingResults.Count > 0)
        {
            var result = state.PendingResults[0];
            state.PendingResults.RemoveAt(0);
            SaveCampaigns(state);
            PlayCampaignResults([result]);

            return;
        }

        if (state.PendingNotices.Count == 0 && state.PendingCampMaps.Count == 0)
            return;

        var notices = state.PendingNotices.ToList();
        var camps = new Queue<CampaignRecord>(state.PendingCampMaps);
        state.PendingNotices.Clear();
        state.PendingCampMaps.Clear();
        SaveCampaigns(state);
        foreach (var notice in notices)
            EventEffects.Say(World, MessengerOfficer, notice);

        // 전역 연출부터 마지막 진영 지도까지 원작 도시 사건이 끼어들지 못하게 한다(12-12 사용자 지시).
        if (camps.Count > 0)
            World.HoldCityEvents(true);
        ShowAiCampaigns(camps);
    }

    // 인공지능 선포(12-10 결정 5): 전역 연출 → 전령 대사 → 전역 대응(회유·참전) → 진영 지도. 여럿이면 차례로.
    // 다 끝나거나 한 단계가 실패하면 도시 사건 보류를 푼다(안 풀면 도시 화면이 멈춘다).
    private void ShowAiCampaigns(Queue<CampaignRecord> camps)
    {
        if (!camps.TryDequeue(out var campaign))
        {
            World.HoldCityEvents(false);
            return;
        }

        void Step(System.Action action) => Guard("전역 알림", () =>
        {
            try { action(); }
            catch
            {
                World.HoldCityEvents(false);
                throw;
            }
        });
        void Next() => Step(() => ShowAiCampaigns(camps));
        void After() => Step(() =>
        {
            EventEffects.Say(World, MessengerOfficer, CampaignAnnouncement(campaign));
            OpenCampaignResponse(campaign,
                () => ShowCampaignCamps(LiveCampaign(campaign) ?? campaign, overCouncilMenu: false, Next));
        });
        Step(() =>
        {
            SetCampaignSoldiers();
            if (!World.ShowActivation(CampaignTitle(), "전역", "", closed: After, soldiers: true))
                After();
        });
    }

    // 전역 연출의 창병 그림(campaign-soldiers.g1t, tools/scheme-title/build_campaign_soldiers.py). 이름 앞의
    // "soldiers/" 는 창병을 청한 연출에서만 쓰라는 표시다. 한 번 넘기면 모드가 들고 있다.
    private bool campaignSoldiersSet;

    private void SetCampaignSoldiers()
    {
        if (campaignSoldiersSet)
            return;
        campaignSoldiersSet = true;
        World.SetActivationPictures(new Dictionary<string, byte[]>
        {
            ["soldiers/045_prt_vignetting"] = textures.Read(Asset("campaign-soldiers.g1t")),
        });
    }

    // 진영 명단은 전역 기록에서 읽고 지도 색은 원작 외교 관계를 따른다. 노란 깃발은 전역 지방
    // 도시에만 꽂는다(12-10 사용자 지시). 알림이 닫힌 뒤 지도를 연다(평정실에서는 둘이 차례대로 쌓이지 않았다).
    private void ShowCampaignCamps(CampaignRecord campaign, bool overCouncilMenu, System.Action? done = null)
    {
        var map = ReadCampaignMap();
        var attack = campaign.AttackHelpers.Prepend(campaign.Attacker).ToList();
        var defend = campaign.DefendHelpers.Prepend(campaign.Defender).ToList();
        var neutral = map.Select(c => c.Force).Distinct().Except(attack).Except(defend).ToList();
        string Names(IEnumerable<byte> forces) => string.Join(", ", forces.Select(ForceName));
        string text = $"{RegionName(campaign.Region)} 전역\n공격 편: {Names(attack)}\n방어 편: {Names(defend)}" +
                      (neutral.Count > 0 ? $"\n중립: {Names(neutral)}" : "");

        // 원작 지도는 지금 고른 도시 주인의 시점으로 범례(동맹·표적·연합)를 칠한다(12-10 확인). 처음 고르는 도시는
        // 목록 순서와 상관없이 지도가 정한다(형초에서는 양양). 플레이어 도시를 누르면 플레이어 시점이 된다.
        var region = map.Where(c => c.Region == campaign.Region).Select(c => c.Id).ToArray();
        void Map()
        {
            World.ShowCityMap(region, overCouncilMenu);
            done?.Invoke();
        }

        if (!World.Notify(text, Map))
            Map();
    }

    // 밤에 들어오면 이번 달 출진을 넣는다(시설 메뉴가 열릴 때마다 묻는다. 달마다 한 번).
    private void RunCampaignNightSorties()
    {
        if (!IsCityNight() || World.Date is not { } date)
            return;

        var state = LoadCampaigns();
        int now = MonthIndex(date);
        bool declare = state.DeclareMonth < now;
        if (declare)
            RollAiCampaigns(state, ReadCampaignMap(), now);

        if (state.Active.Count == 0 || state.SortieMonth >= now)
        {
            if (declare)
            {
                SaveCampaigns(state);
                RequestCampaignNotices();
            }

            return;
        }

        QueueCampaignSorties(state, ReadCampaignMap(), now);
        SaveCampaigns(state);

        // 넣은 행군은 다음 경계에서 돈다. 곧바로 경계를 불러 플레이어가 고르는 다음 일(야간 평정 등)과 겹치지 않게 한다.
        World.RequestPlayerReady();
    }

    // 전역마다 공격 쪽(선포 세력과 원군) 먼저, 그다음 방어 쪽 순서로 원본 행군을 넣는다. 선포한 달에는 선포 세력만
    // 나선다. 플레이어 세력 도시는 빼고
    // (플레이어는 야간 평정에서 직접 출진한다), 도시마다 한 번. 대상은 그 지방 안의 맞은편 도시 가운데 병력이 가장 적은 곳,
    // 자기 병력이 그 1.2배 이상일 때만.
    private void QueueCampaignSorties(CampaignState state, List<CampaignCity> map, int month)
    {
        state.SortieMonth = month;
        byte? player = PlayerForce();
        var byId = map.ToDictionary(c => c.Id);
        var used = new HashSet<ushort>();

        foreach (var campaign in state.Active)
        {
            var attackers = campaign.AttackHelpers.Append(campaign.Attacker).ToHashSet();
            var defenders = campaign.DefendHelpers.Append(campaign.Defender).ToHashSet();
            // 선공은 선포한 세력의 것이다. 선포한 달(그달 새벽까지)에는 선포 세력만 나서고, 동맹 원군과 방어 쪽은
            // 다음 달부터 나선다. 플레이어가 선포했으면 그달 자동 출진은 없다(플레이어가 직접 나설 때만 싸움이 난다).
            if (campaign.Start >= month)
            {
                QueueSideSorties(campaign, map, byId, [campaign.Attacker], defenders, player, used);
                continue;
            }

            QueueSideSorties(campaign, map, byId, attackers, defenders, player, used);
            QueueSideSorties(campaign, map, byId, defenders, attackers, player, used);
        }
    }

    private void QueueSideSorties(CampaignRecord campaign, List<CampaignCity> map,
        Dictionary<ushort, CampaignCity> byId,
        HashSet<byte> side, HashSet<byte> enemy, byte? player, HashSet<ushort> used)
    {
        foreach (var source in map.Where(c => side.Contains(c.Force) && c.Force != player && !used.Contains(c.Id)))
        {
            var target = source.Links.Select(id => byId.GetValueOrDefault(id))
                .Where(t => t is not null && t.Region == campaign.Region && enemy.Contains(t.Force))
                .MinBy(t => t!.Troops);
            if (target is null || source.Troops * 10 < target.Troops * 12)
                continue;

            try
            {
                World.GetCity(source.Id)!.GetComponent<CityAiComponent>()!.RequestCampaignMarch(
                    World.GetCity(target.Id)!);
                used.Add(source.Id);
                ProbeSchemeBattle($"전역 출진: {ForceName(source.Force)} 도시 {source.Id} → {target.Id}");
            }
            catch (Exception error)
            {
                ProbeSchemeBattle($"전역 출진 실패: 도시 {source.Id} → {target.Id}: {error.Message}");
            }
        }
    }

    // 야간 평정: 주인공 세력이 전역에 끼어 있고 주인공 도시가 그 지방이거나 그 지방에 붙어 있으면 출진을 허용한다.
    private bool ProtagonistCampaignCity()
    {
        if (PlayerForce() is not { } force || ProtagonistCity() is not { } city)
            return false;
        if (CampaignOf(LoadCampaigns(), force) is not { } campaign)
            return false;

        var map = ReadCampaignMap();
        var here = map.FirstOrDefault(c => c.Id == city);
        return here is not null && (here.Region == campaign.Region ||
                                    here.Links.Any(id => map.Any(c => c.Id == id && c.Region == campaign.Region)));
    }

    // 도시정보 「지리」 탭의 지방(도시 번호 1~67). 번호는 10PK 순서(0 하북 1 중원 2 서북 3 오월 4 형초 5 파촉)라
    // 혼인 사연 자료(`regions`)와 같다. 도시 +0x289 는 이 지방이 아니다(12-09 화면 대조).
    private static readonly byte[] CityRegions =
    [
        255,
        0, 0, 0, 0, 0, 0, 1, 1, 0, 0,   // 1 양평 ~ 10 상당
        1, 1, 1, 1, 1, 1, 1, 1, 1, 2,   // 11 하비 ~ 20 장안
        2, 2, 3, 2, 5, 5, 5, 5, 5, 5,   // 21 천수 ~ 30 강주
        5, 4, 4, 4, 4, 4, 4, 4, 4, 4,   // 31 영창 ~ 40 무릉
        4, 3, 3, 3, 3, 3, 3, 3, 5, 5,   // 41 계양 ~ 50 운남
        3, 1, 0, 0, 0, 1, 1, 2, 2, 5,   // 51 교지 ~ 60 장가
        5, 3, 3, 3, 3,   // 61 월수 ~ 65 합포
        5, 4,            // 66 파서, 67 이릉
    ];

    private static readonly string[] RegionNames = ["하북", "중원", "서북", "오월", "형초", "파촉"];

    private static byte CampaignRegionOf(int city) =>
        city > 0 && city < CityRegions.Length ? CityRegions[city] : (byte)255;

    private static string RegionName(byte region) => region < RegionNames.Length ? RegionNames[region] : "그 지방";
}
