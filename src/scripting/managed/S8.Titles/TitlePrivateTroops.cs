using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private const int LargeEstateCapacityBonus = 1000;
    private const int PrivateTrainingLimit = 100;
    private const int PrivateTrainingMaximumBonus = 20;
    private const int DrillTrainingBonus = 5;
    private const int ImprovedDrillTrainingBonus = 10;
    private const int GrandDrillTrainingBonus = 15;
    private System.Action? confirmPrivateRecruitment;

    private (ulong Session, ushort Officer, ushort Count, string? Message)? privateRecruitmentResult;

    public sealed record PrivateTroopDeployment(int Formation, uint Regular, ushort Private);

    private void ApplyPrivateTroops(BattleStatRequest request)
    {
        if (request.Kind is not (BattleStatKind.PrivateTroopDeployment or BattleStatKind.PrivateTroopSettlement
            or BattleStatKind.PrivateTroopSettled or BattleStatKind.PrivateTroopCapacity
            or BattleStatKind.PrivateTroopReserve))
            return;

        ushort id = request.Self.Officers[0];
        var save = World.SaveData;

        // 출진과 귀환 알림도 실제로 사병이 변할 때만 전체 위명을 읽는다.
        var title = save.GetEntry<OfficerTitle>(SaveKey, id);
        if (title is null)
            return;

        if (request.Kind == BattleStatKind.PrivateTroopReserve)
        {
            if (title.DeployedPrivateTroops is null && title.Title is { } reserving &&
                CanFieldPrivateTroops(referenceEffects[reserving]) &&
                PrivateReserve(id, title.PrivateSoldiers, (int)request.Amount) is > 0 and var reserve)
            {
                formedSortieCapacity[id] = (int)request.Amount;
                request.Delta = -reserve;
            }

            return;
        }

        if (request.Kind == BattleStatKind.PrivateTroopCapacity)
        {
            if (title.DeployedPrivateTroops is null && title.Title is { } equippedTitle &&
                CanFieldPrivateTroops(referenceEffects[equippedTitle]))
                request.Delta =
                Math.Min(title.PrivateSoldiers, SortiePrivateRoom(id, request.Self.Soldiers, request.Self.Capacity));
            return;
        }

        if (request.Kind == BattleStatKind.PrivateTroopDeployment)
        {
            uint regular = request.Self.Soldiers;
            if (title.DeployedPrivateTroops is { } existing)
            {
                if (existing.Formation == request.Tactic && existing.Regular == regular)
                    request.Delta = existing.Private;
                return;
            }

            if (title.Title is not { } equipped ||
                !CanFieldPrivateTroops(referenceEffects[equipped]))
                return;

            int room = formedSortieCapacity.Remove(id, out int formed)
                ? Math.Clamp(formed - (int)regular, 0, ushort.MaxValue - (int)regular)
                : SortiePrivateRoom(id, regular, request.Self.Capacity);
            int count = Math.Min(Math.Min(title.PrivateSoldiers, (int)request.Amount), room);
            if (count <= 0)
                return;

            var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)!;
            titles[id] = title with
            {
                PrivateSoldiersAssigned = (ushort)count,
                DeployedPrivateTroops = new(request.Tactic, regular, (ushort)count)
            };

            save.Set(SaveKey, titles);
            RefreshTitleBattleTraits(titles);
            request.Delta = count;

            return;
        }

        if (title.DeployedPrivateTroops is not { } deployed ||
            deployed.Regular + deployed.Private != request.Self.Soldiers)
            return;

        if (request.Kind == BattleStatKind.PrivateTroopSettlement)
        {
            request.Delta = deployed.Private;
            return;
        }

        ushort remaining = (ushort)(title.PrivateSoldiers - (deployed.Private - request.Amount));
        var settled = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)!;

        settled[id] = title with
        {
            PrivateSoldiers = remaining,
            PrivateSoldiersAssigned = Math.Min(title.PrivateSoldiersAssigned, remaining),
            DeployedPrivateTroops = null
        };

        save.Set(SaveKey, settled);
        RefreshTitleBattleTraits(settled);
    }

    private int recruitmentMenu, trainingMenu, fundingMenu;

    private bool UsesPrivateShare(byte force) => TechniqueBonusOf(force)?.PrivateShare is { Percent: > 0 };

    // 사병 모집·훈련, 도시 자금 지원 메뉴는 주인공 위명에 그 효과가 있을 때만 시설 메뉴에 띄운다.
    // 「사병운용」 세력이면 사병 모집은 띄우되 고를 수 없게 한다(기획서 7.2, 징병 때 배분받으므로).
    // 사병 수가 바뀌는 곳(모집·배분·출진·정산)에서도 다시 부른다.
    private void RefreshTitleMenus(Dictionary<ushort, OfficerTitle>? titles)
    {
        if (recruitmentMenu == 0) // 메뉴를 등록하기 전(게임 밖 시험 포함)
            return;

        var protagonist = World.Protagonist;
        var record = titles is not null && protagonist?.GetComponent<OfficerComponent>() is { } officer
            ? titles.GetValueOrDefault(officer.Id) : null;
        var effects = record?.Title is { } title && referenceEffects.TryGetValue(title, out var found) ? found : [];

        // 마우스를 올리면 설명 띠에 드는 값을, 고를 수 없을 때는 그 까닭을 보인다.
        var (cost, _, _, _, actionCost) = balance.PrivateRecruitment;
        bool tired = record is not null && protagonist?.GetComponent<OfficerComponent>()?.Id is { } actor &&
            World.Officer(actor).ActionPoints < actionCost;
        string shortage = $"행동력이 부족합니다(필요 {actionCost})";
        if (PrivateRecruitmentTier(effects) == 0)
            SetMenuHidden(recruitmentMenu, true);
        else if (protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is { } force &&
            UsesPrivateShare(force))
            SetMenuDisabled(recruitmentMenu, true,
                "「사병운용」 세력에서는 징병 때 사병을 배분받으므로 직접 모집할 수 없습니다");
        else if (tired)
            SetMenuDisabled(recruitmentMenu, true, shortage);
        else
            SetMenuDisabled(recruitmentMenu, false, $"금 {cost:N0}과 행동력 {actionCost}을 들여 사병을 모집합니다");

        // 사병 훈련은 훈련할 사병이 없거나 훈련도가 이미 최대면 띄우되 고를 수 없게 한다.
        if (PrivateTrainingGain(effects) == 0)
            SetMenuHidden(trainingMenu, true);
        else if (record is not { PrivateSoldiers: > 0 })
            SetMenuDisabled(trainingMenu, true, "훈련할 사병이 없습니다");
        else if (record.PrivateTraining >= PrivateTrainingLimit)
            SetMenuDisabled(trainingMenu, true, "사병 훈련도가 이미 최대입니다");
        else if (tired)
            SetMenuDisabled(trainingMenu, true, shortage);
        else
            SetMenuDisabled(trainingMenu, false, $"행동력 {actionCost}을 들여 사병을 훈련합니다");
        SetMenuHidden(fundingMenu,
            !effects.Any(effect => effect.AsSpan().TrimEnd('*') is "사재조달" or "사재조달+" or "국고납입"));
    }

    private static bool CanFieldPrivateTroops(string[] effects) =>
        PrivateRecruitmentTier(effects) > 0 || PrivateTrainingGain(effects) > 0;

    private static int PrivateRecruitmentTier(string[] effects) =>
        effects.Any(effect => effect.AsSpan().TrimEnd('*') is
            "모병+" or "대량모병" or "대량모병+" or "사병훈련+" or "사병연병" or "징병+" or "징집" or "의용병모집") ? 2
        : effects.Any(effect => effect.AsSpan().TrimEnd('*') is "모병" or "사병훈련" or "징병") ? 1 : 0;

    private static int PrivateTrainingGain(string[] effects) =>
        effects.Any(effect => effect.AsSpan().TrimEnd('*') is
            "사병훈련+" or "사병연병" or "집단훈련+" or "집단연병") ? 20
        : effects.Any(effect => effect.AsSpan().TrimEnd('*') is "사병훈련" or "집단훈련") ? 10 : 0;

    private void OpenPrivateTraining()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } officer)
            return;

        ushort id = officer.Id;
        ulong session = World.SessionId;
        var save = World.SaveData;
        var current = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(id);

        if (current is not { Title: { } title, PrivateSoldiers: > 0 })
        {
            EventEffects.Say(World, id, "훈련할 사병이 없습니다.");
            return;
        }

        var effects = referenceEffects[title];
        int gain = PrivateTrainingGain(effects);
        if (gain == 0 || current.PrivateTraining >= PrivateTrainingLimit)
        {
            EventEffects.Say(World, id, gain == 0 ? "사병 훈련 효과가 있는 위명을 착용해야 합니다."
                : "사병 훈련도가 이미 최대입니다.");
            return;
        }

        int actionCost = balance.PrivateRecruitment.ActionPoints;
        if (World.Officer(id).ActionPoints < actionCost)
        {
            EventEffects.Say(World, id, "행동력이 부족합니다.");
            return;
        }

        int drillBonus = 0;
        foreach (string effect in effects)
            drillBonus = Math.Max(drillBonus, effect.AsSpan().TrimEnd('*') switch
            {
                "교련" => DrillTrainingBonus,
                "교련+" or "공개 교련" => ImprovedDrillTrainingBonus,
                "대교련" => GrandDrillTrainingBonus,
                _ => 0
            });
        byte training = (byte)Math.Min(PrivateTrainingLimit, current.PrivateTraining + gain + drillBonus);
        if (!EventEffects.OpenPrivateTraining(current.PrivateSoldiers, current.PrivateTraining, training))
            return;

        confirmPrivateRecruitment = () =>
        {
            if (World.SessionId != session || World.Protagonist?.GetComponent<OfficerComponent>()?.Id != id)
                return;

            var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey);
            var actor = World.Officer(id);
            int points = actor.ActionPoints;
            if (titles?.GetValueOrDefault(id) is not { } latest ||
                latest.Title != title || latest.PrivateSoldiers != current.PrivateSoldiers ||
                latest.PrivateTraining != current.PrivateTraining || points < actionCost)
            {
                privateRecruitmentResult = (session, id, 0, "훈련 조건이 달라져 사병을 훈련하지 못했습니다.");
                return;
            }

            actor.ActionPoints = points - actionCost;
            if (actor.ActionPoints != points - actionCost)
            {
                actor.ActionPoints = points;
                privateRecruitmentResult = (session, id, 0, "행동력을 치르지 못해 사병을 훈련하지 못했습니다.");
                return;
            }

            titles[id] = latest with { PrivateTraining = training };
            save.Set(SaveKey, titles);
            RefreshTitleBattleTraits(titles);
            privateRecruitmentResult =
                (session, id, 0, $"사병 훈련도가 {latest.PrivateTraining}에서 {training}(으)로 올랐습니다.");
        };
    }

    private void OpenPrivateRecruitment()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } officer)
            return;

        var (cost, standard, improved, baseCapacity, actionCost) = balance.PrivateRecruitment;
        ulong session = World.SessionId;
        ushort id = officer.Id;
        var save = World.SaveData;
        var current = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(id);
        var effects = current?.Title is { } title ? referenceEffects[title] : [];

        // 「사병운용」 세력이면 사병 상한은 부대 병사 상한의 70%(기법 수치)다.
        byte? force = World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId;
        ushort capacity = (force is { } owner ? SharedPrivateCapacity(id, owner) : null) ??
            (effects.Any(effect => effect.TrimEnd('*') == "대영지")
                ? (ushort)Math.Min(ushort.MaxValue, baseCapacity + LargeEstateCapacityBonus)
                : baseCapacity);
        int recruits = PrivateRecruitmentTier(effects) switch { 2 => improved, 1 => standard, _ => 0 };
        int month = CurrentMonthIndex;
        bool sharedThisMonth = current is not null &&
            PrivateShare.Blocks(current.PrivateMonth, current.PrivateSource, month, PrivateSource.Personal);

        // 「사병운용」 세력의 위명은 배분형이라 개인 직접 모집을 하지 못한다(기획서 7.2).
        // 세력이 기법을 얻거나 잃으면 그때부터 바로 바뀐다(전환은 즉시).
        bool sharedMode = force is { } shareForce && UsesPrivateShare(shareForce);

        var resources = World.GetPlayer().Resources;
        int count = Math.Min(recruits, Math.Max(0, capacity - (current?.PrivateSoldiers ?? 0)));
        bool tired = World.Officer(id).ActionPoints < actionCost;
        if (count == 0 || resources.Money < cost || sharedThisMonth || sharedMode || tired)
        {
            string reason = recruits == 0 ? "사병 모집 효과가 있는 위명을 착용해야 합니다."
                : sharedMode ? "「사병운용」 세력에서는 징병 때 사병을 배분받으므로 직접 모집할 수 없습니다."
                : sharedThisMonth ? "이번 달은 징병에서 사병을 배분받아 개인 모집을 할 수 없습니다."
                : count == 0 ? "사병 정원이 가득 찼습니다."
                : resources.Money < cost ? "소지금이 부족합니다." : "행동력이 부족합니다.";
            EventEffects.Say(World, id, reason);
            return;
        }

        ushort before = current!.PrivateSoldiers;
        if (!EventEffects.OpenPrivateRecruitment(resources.Money, cost, before, (ushort)count, capacity))
            return;

        confirmPrivateRecruitment = () =>
        {
            if (World.SessionId != session ||
                World.Protagonist?.GetComponent<OfficerComponent>()?.Id != id)
                return;

            var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey);
            uint money = resources.Money;
            var actor = World.Officer(id);
            int points = actor.ActionPoints;

            if (titles?.GetValueOrDefault(id) is not { } latest || points < actionCost ||
                latest.Title != current.Title || latest.PrivateSoldiers != before ||
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is { } nowForce &&
                UsesPrivateShare(nowForce) ||
                money < cost)
            {
                privateRecruitmentResult = (session, id, 0, "모집 조건이 달라져 사병을 모으지 못했습니다.");
                return;
            }

            uint remaining = resources.AddMoney(-(int)cost);
            if (remaining != money - cost)
            {
                if (remaining != money)
                    resources.SetMoney(money);
                privateRecruitmentResult = (session, id, 0, "군자금을 지불하지 못해 사병을 모으지 못했습니다.");
                return;
            }

            actor.ActionPoints = points - actionCost;
            if (actor.ActionPoints != points - actionCost)
            {
                actor.ActionPoints = points;
                resources.SetMoney(money);
                privateRecruitmentResult = (session, id, 0, "행동력을 치르지 못해 사병을 모으지 못했습니다.");

                return;
            }

            titles[id] = latest with
            {
                PrivateSoldiers = (ushort)(latest.PrivateSoldiers + count),
                PrivateMonth = month,
                PrivateSource = PrivateSource.Personal,
            };

            bool saved = false;
            try
            {
                save.Set(SaveKey, titles);
                saved = true;
                RefreshTitleMenus(titles);
                privateRecruitmentResult = (session, id, (ushort)count, null);
            }
            finally
            {
                if (!saved)
                {
                    resources.SetMoney(money);
                    actor.ActionPoints = points;
                }
            }
        };
    }
}
