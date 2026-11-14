using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private const int LargeEstateCapacityBonus = 1000;
    private const int PrivateTrainingLimit = 100;
    private const int PrivateTrainingMaximumBonus = 20;
    private System.Action? confirmPrivateRecruitment;
    private (ulong Session, ushort Officer, ushort Count, string? Message)? privateRecruitmentResult;

    public sealed record PrivateTroopDeployment(int Formation, uint Regular, ushort Private);

    private void ApplyPrivateTroops(BattleStatRequest request)
    {
        if (request.Kind is not (BattleStatKind.PrivateTroopDeployment or BattleStatKind.PrivateTroopSettlement
            or BattleStatKind.PrivateTroopSettled or BattleStatKind.PrivateTroopCapacity))
            return;

        ushort id = request.Self.Officers[0];
        var save = World.SaveData;
        var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey);
        if (titles?.GetValueOrDefault(id) is not { } title)
            return;

        if (request.Kind == BattleStatKind.PrivateTroopCapacity)
        {
            if (title.DeployedPrivateTroops is null && title.Title is { } equippedTitle &&
                CanFieldPrivateTroops(referenceEffects[equippedTitle]))
                request.Delta = Math.Min(title.PrivateSoldiers, ushort.MaxValue - (int)request.Self.Soldiers);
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

            int count = Math.Min(Math.Min(title.PrivateSoldiers, (int)request.Amount),
                ushort.MaxValue - (int)regular);
            if (count <= 0)
                return;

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
        titles[id] = title with
        {
            PrivateSoldiers = remaining,
            PrivateSoldiersAssigned = Math.Min(title.PrivateSoldiersAssigned, remaining),
            DeployedPrivateTroops = null
        };
        save.Set(SaveKey, titles);
        RefreshTitleBattleTraits(titles);
    }

    private static bool CanFieldPrivateTroops(string[] effects) =>
        effects.Any(effect => effect.AsSpan().TrimEnd('*') is
            "모병" or "모병+" or "대량모병" or "대량모병+" or "사병훈련" or "사병훈련+" or "사병연병");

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
        int gain = effects.Any(effect => effect.TrimEnd('*') is "사병훈련+" or "사병연병") ? 20
            : effects.Any(effect => effect.TrimEnd('*') == "사병훈련") ? 10 : 0;
        if (gain == 0 || current.PrivateTraining >= PrivateTrainingLimit)
        {
            EventEffects.Say(World, id, gain == 0 ? "사병 훈련 효과가 있는 위명을 착용해야 합니다."
                : "사병 훈련도가 이미 최대입니다.");
            return;
        }

        byte training = (byte)Math.Min(PrivateTrainingLimit, current.PrivateTraining + gain);
        if (!EventEffects.OpenPrivateTraining(current.PrivateSoldiers, current.PrivateTraining, training))
            return;

        confirmPrivateRecruitment = () =>
        {
            if (World.SessionId != session || World.Protagonist?.GetComponent<OfficerComponent>()?.Id != id)
                return;

            var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey);
            if (titles?.GetValueOrDefault(id) is not { } latest ||
                latest.Title != title || latest.PrivateSoldiers != current.PrivateSoldiers ||
                latest.PrivateTraining != current.PrivateTraining)
            {
                privateRecruitmentResult = (session, id, 0, "훈련 조건이 달라져 사병을 훈련하지 못했습니다.");
                return;
            }

            titles[id] = latest with { PrivateTraining = training };
            save.Set(SaveKey, titles);
            RefreshTitleBattleTraits(titles);
            privateRecruitmentResult = (session, id, 0, $"사병 훈련도가 {latest.PrivateTraining}에서 {training}(으)로 올랐습니다.");
        };
    }

    private void OpenPrivateRecruitment()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } officer)
            return;

        var (cost, standard, improved, baseCapacity) = balance.PrivateRecruitment;
        ulong session = World.SessionId;
        ushort id = officer.Id;
        var save = World.SaveData;
        var current = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(id);
        var effects = current?.Title is { } title ? referenceEffects[title] : [];
        ushort capacity = effects.Any(effect => effect.TrimEnd('*') == "대영지")
            ? (ushort)Math.Min(ushort.MaxValue, baseCapacity + LargeEstateCapacityBonus)
            : baseCapacity;
        bool advanced = effects.Any(effect => effect.TrimEnd('*') is "모병+" or "대량모병" or "대량모병+" or "사병훈련+" or "사병연병");
        int recruits = advanced ? improved
            : effects.Any(effect => effect.TrimEnd('*') is "모병" or "사병훈련") ? standard : 0;

        var resources = World.GetPlayer().Resources;
        int count = Math.Min(recruits, Math.Max(0, capacity - (current?.PrivateSoldiers ?? 0)));
        if (count == 0 || resources.Money < cost)
        {
            string reason = recruits == 0 ? "사병 모집 효과가 있는 위명을 착용해야 합니다."
                : count == 0 ? "사병 정원이 가득 찼습니다." : "소지금이 부족합니다.";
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
            if (titles?.GetValueOrDefault(id) is not { } latest ||
                latest.Title != current.Title || latest.PrivateSoldiers != before ||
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

            titles[id] = latest with { PrivateSoldiers = (ushort)(latest.PrivateSoldiers + count) };
            bool saved = false;
            try
            {
                save.Set(SaveKey, titles);
                saved = true;
                privateRecruitmentResult = (session, id, (ushort)count, null);
            }
            finally
            {
                if (!saved)
                    resources.SetMoney(money);
            }
        };
    }
}
