using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private readonly Dictionary<ushort, ushort> ambushPanickedTargets = [];
    private sealed record TitleBonuses(int Attack, int Defense, int Initiative, bool OutnumberedAttack,
        int InspectionDiscount, int Sabotage, bool Incite, bool ProtectsAgainstIncite, bool DefensiveFormation,
        bool OffensiveMomentum, bool RecklessAttack, int PrivateAttack, int PrivateDefense, int PrivateTrainingBonus,
        bool ForestMovement, bool RoughTerrainMovement, bool LastStandDefense, bool TrapMoraleLoss,
        int FirstDayMove, int FirstDayInitiative, int FirstDayDefense, bool CavalryAdvance,
        int OpeningRecovery, bool RallyLowMorale, bool RallyLowTroops, bool RallyNeighbors,
        bool OpeningStatusGuard, bool FirstStatusGuard, bool WoundedRelief, bool DesperateRecovery, bool RestRecovery,
        bool RecoverNeighbors, bool ExpandDisruption, bool OpeningBowRange, bool OpeningFireRange,
        bool OpeningAttackRange, bool LongbowAttack, bool TigerAttack, bool CavalryOpeningAttack, bool MomentumAttack,
        bool PreemptiveAttack, bool BowFallback, bool OutnumberedOpening, bool SpearOpening, bool OpeningOffensive,
        bool RallyOnDefeat, bool SurpriseAttack, bool OpeningConfusion, bool OpeningStatusChance,
        bool BowAmbushConfusion, bool SpearAmbushConfusion, bool OpeningBowAttack, bool OpeningInfantryAttack,
        bool FormedOpening, bool RallyAfterFirstTactic, bool WoundedDefense,
        bool WaitingDefense, bool FirstWaitDefense, bool WaitingTargetTactic,
        bool WaitingMoraleGuard, bool WaitingFireGuard, bool BowAmbushAttack, bool InfantryAmbushAttack);

    private volatile Dictionary<ushort, TitleBonuses> titleBattleTraits = [];
    private volatile Dictionary<ushort, int> normalAttackOrders = [];
    private volatile HashSet<ushort> firstNormalAttackLords = [];
    private volatile Dictionary<ushort, int> defenseOrders = [];
    private volatile Dictionary<BattleStatKind, Dictionary<ushort, int>> firstDayOrders = [];
    private volatile Dictionary<ushort, int> firstDayMoraleOrders = [];
    private ulong moraleBattleSession;
    private readonly HashSet<ulong> openingMoraleApplied = [];
    private readonly HashSet<ushort> usedStatusGuard = [];
    private readonly HashSet<ushort> usedWoundedRelief = [];
    [Flags]
    private enum OpeningRange { Bow = 1, Fire = 2, Attack = 4, PreemptiveBow = 8 }
    private readonly Dictionary<ushort, OpeningRange> usedOpeningRange = [];
    private readonly HashSet<ushort> completedNormalAttacks = [];
    private readonly HashSet<ushort> usedWoundedDefense = [];
    private readonly HashSet<ushort> committedAttackTactics = [];
    private readonly HashSet<ushort> pendingTacticRally = [];
    private readonly HashSet<ushort> usedTacticRally = [];

    private readonly HashSet<(ushort Officer, int Family)> committedTacticFamilies = [];
    private readonly HashSet<ushort> withoutBowTactics = [];
    // The game has no defend command and keeps no wait state: a unit waited when its
    // action ended without a normal attack or tactic. It stays waiting until its next action.
    private readonly HashSet<ushort> attackedThisAction = [];
    private readonly HashSet<ushort> endedActions = [];
    private readonly HashSet<ushort> waitingUnits = [];
    private readonly HashSet<ushort> waitedFirstAction = [];
    private ushort lastDefender = ushort.MaxValue;
    private readonly HashSet<ushort> usedWaitingMoraleGuard = [];
    private readonly Dictionary<ushort, uint> recoveryStartingSoldiers = [];
    private readonly HashSet<ulong> usedNeighborRecovery = [];
    private readonly Dictionary<ulong, uint> neighborRecoveryStartingSoldiers = [];

    private volatile Dictionary<ushort, (IncomeKind Kind, int Percent, bool ScaleByDevelopment, uint MinimumTroops)[]> titleIncomeBonuses = [];
    private const int BraveAttack = 5;
    private const int ImprovedBraveAttack = 10;
    private const int ResourcefulDefense = 10;
    private const int SpiritedInitiative = 10;
    private const int OutnumberedAttack = 15;
    private const int SurveyInspectionDiscount = 2;
    private const int PatrolInspectionDiscount = 4;
    private const int SchemeBonusPercent = 20;
    private const int PlotSabotagePercent = 10;
    private const int TreasuryIncomePercent = 5;
    private const int ImprovedTreasuryIncomePercent = 10;
    private const int TaxAdministrationPercent = 5;
    private const int FormationDefense = 10;
    private const int WaitingDefense = 10;
    private const int MomentumInitiative = 10;
    private const int RecklessAttackBonus = 15;
    private const int BodyguardDefense = 15;
    private const int ElitePrivateAttack = 10;

    private void OnTitleSessionStarted(ulong session)
    {
        ResetDeployablePrivates();
        ReconcileChronicleFame();
        RefreshTitleBattleTraits(World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? []);
        ApplyJewelBoost();
    }

    private void OnTitleSessionEnded(ulong session)
    {
        RestoreJewelBoost();
        RefreshTitleMenus(null);
        confirmPrivateRecruitment = null;
        privateRecruitmentResult = null;
        titleBattleTraits = [];
        normalAttackOrders = [];
        firstNormalAttackLords = [];
        defenseOrders = [];
        firstDayOrders = [];
        firstDayMoraleOrders = [];
        openingMoraleApplied.Clear();
        usedStatusGuard.Clear();
        usedWoundedRelief.Clear();
        usedOpeningRange.Clear();
        completedNormalAttacks.Clear();
        ClearWaitingState();
        usedWoundedDefense.Clear();
        committedAttackTactics.Clear();
        pendingTacticRally.Clear();
        usedTacticRally.Clear();
        committedTacticFamilies.Clear();
        withoutBowTactics.Clear();
        recoveryStartingSoldiers.Clear();
        usedNeighborRecovery.Clear();
        neighborRecoveryStartingSoldiers.Clear();
        moraleBattleSession = 0;
        titleIncomeBonuses = [];
    }

    private void RefreshTitleBattleTraits(Dictionary<ushort, OfficerTitle> titles)
    {
        RefreshTitleMenus(titles);
        RefreshTacticBoosts(titles);
        PublishDeployablePrivates(titles);
        Dictionary<ushort, TitleBonuses> bonuses = [];
        Dictionary<ushort, int> attackOrders = [];
        HashSet<ushort> firstAttackLords = [];
        Dictionary<ushort, int> defendingOrders = [];
        Dictionary<ushort, int> openingAttack = [], openingInitiative = [], openingMove = [];
        Dictionary<ushort, int> openingMorale = [];
        Dictionary<ushort, (IncomeKind Kind, int Percent, bool ScaleByDevelopment, uint MinimumTroops)[]> incomeBonuses = [];

        foreach (var (id, equipped) in titles)
        {
            if (equipped.Title is not { } name || !referenceEffects.TryGetValue(name, out var effects))
                continue;

            var battle = referenceBattle.GetValueOrDefault(name);
            var order = battle?.Order;
            bool forestMovement = battle?.Tactics.Contains("암중행군") == true;
            bool roughTerrainMovement = battle?.Tactics.Any(tactic => tactic is "지중잠행" or "은밀행군") == true;
            bool lastStandDefense = battle?.Tactics.Contains("배수지진") == true;
            bool trapMoraleLoss = battle?.Tactics.Any(tactic => tactic is "낙석쇄로" or "천라지망") == true;
            bool rallyNeighbors = battle?.Tactics.Contains("삼군진작") == true;
            bool woundedRelief = battle?.Tactics.Contains("부상구호") == true;
            bool desperateRecovery = battle?.Tactics.Contains("구사일생") == true;
            bool restRecovery = battle?.Tactics.Contains("휴양생식") == true;
            bool recoverNeighbors = battle?.Tactics.Contains("회생기사회") == true;
            bool expandDisruption = battle?.Tactics.Contains("팔진쇄로") == true;
            bool openingBowRange = battle?.Tactics.Any(tactic => tactic is "장궁원사" or "백보천양") == true;
            bool openingFireRange = battle?.Tactics.Contains("차도살인") == true;
            bool openingAttackRange = battle?.Tactics.Contains("성동격서") == true;
            bool tigerAttack = battle?.Tactics.Contains("맹호출림") == true;
            bool preemptiveAttack = battle?.Tactics.Contains("선성탈인") == true;
            bool outnumberedOpening = battle?.Tactics.Contains("고군분투") == true;
            bool spearOpening = battle?.Tactics.Contains("예봉돌진") == true;
            bool openingOffensive =
                battle?.Tactics.Any(tactic => tactic is "토붕와해" or "파죽지세" or "인적취량") == true;
            bool surpriseAttack = battle?.Tactics.Contains("출기불의") == true;
            bool openingConfusion = battle?.Tactics.Any(tactic => tactic is "교병계책" or "의병현혹") == true;
            bool openingStatusChance = battle?.Tactics.Contains("독기잠복") == true;
            bool bowAmbushConfusion = battle?.Tactics.Contains("잠궁기습") == true;
            bool spearAmbushConfusion = battle?.Tactics.Contains("잠창기습") == true;
            bool openingBowAttack = battle?.Tactics.Contains("암궁쇄로") == true;
            bool openingInfantryAttack = battle?.Tactics.Contains("암창돌진") == true;
            int openingRecovery = rallyNeighbors ||
                battle?.Tactics.Any(tactic =>
                    tactic is "고무진작" or "심기일전" or "진정자약" or "전화위복" or "일고작기") == true ? 5 : 0;
            int firstDayMove = battle?.Tactics.Contains("경행질주") == true ? 4 :
                battle?.Tactics.Any(tactic => tactic is "철기분진" or "지중잠행" or "암중행군" or "은밀행군" or
                    "전수위공" or "기세파죽") == true ? 2 : 0;
            int firstDayInitiative =
                battle?.Tactics.Any(tactic => tactic is "선발제인" or "정병선진" or "기병선봉") == true
                ? 10 : 0;
            int firstDayDefense = battle?.Tactics.Any(tactic => tactic is
                "견벽청야" or "전수위공" or "낙석쇄로" or "유적심입" or "불퇴철진" or "동장철벽" or
                "은궁수진" or "은창수진" or "팔진쇄로" or "도광양회" or "천라지망" or "배수지진") == true ? 10 : 0;

            switch (order)
            {
                case "용호상박": attackOrders.Add(id, 5); break;
                case "용호상박＋": attackOrders.Add(id, 10); break;
                case "용전분투": firstAttackLords.Add(id); break;
                case "위풍당당": defendingOrders.Add(id, 5); break;
                case "위풍당당＋": defendingOrders.Add(id, 10); break;
                case "질풍노도": openingAttack.Add(id, 5); break;
                case "질풍노도＋": openingAttack.Add(id, 10); break;
                case "기세등등": openingInitiative.Add(id, 5); break;
                case "기세등등＋": openingInitiative.Add(id, 10); break;
                case "선기제승": openingMove.Add(id, 2); break;
                case "선기제승＋": openingMove.Add(id, 4); break;
                case "용기백배":
                case "일심동체": openingMorale.Add(id, 5); break;
                case "용기백배＋":
                case "일심동체＋": openingMorale.Add(id, 10); break;
            }
            (IncomeKind Kind, int Percent, bool ScaleByDevelopment, uint MinimumTroops)[]? incomeBonus = order switch
            {
                "절용축재" => [(IncomeKind.Gold, 10, false, 0)],
                "절용축재＋" => [(IncomeKind.Gold, 20, false, 0)],
                "연병양졸" => [(IncomeKind.Troops, 10, false, 0)],
                "연병양졸＋" => [(IncomeKind.Troops, 20, false, 0)],
                "변법강병" => [(IncomeKind.Troops, 10, false, 0)],
                "절용애민" => [(IncomeKind.Salary, -10, false, 0)],
                "절량유군" => [(IncomeKind.GrainUpkeep, -10, false, 0)],
                "절량유군＋" => [(IncomeKind.GrainUpkeep, -20, false, 0)],
                "엄군정기" => [(IncomeKind.GrainUpkeep, -15, false, 10000)],
                "엄군정기＋" => [(IncomeKind.GrainUpkeep, -30, false, 10000)],
                "적곡양병" => [(IncomeKind.Grain, 10, false, 0), (IncomeKind.GrainUpkeep, -10, false, 0)],
                "권농흥업" => [(IncomeKind.Grain, 10, true, 0)],
                "권농흥업＋" => [(IncomeKind.Grain, 20, true, 0)],
                "암도진창" => [(IncomeKind.Gold, 10, false, 0)],
                "암도진창＋" => [(IncomeKind.Gold, 20, false, 0)],
                "가렴주구" => [(IncomeKind.Gold, 20, false, 0)],
                _ => null
            };

            int treasury = 0;
            bool taxAdministration = false;

            int attack = 0;
            int defense = 0;
            int privateAttack = 0;
            int privateDefense = 0;
            int initiative = 0;
            bool outnumberedAttack = false;
            int inspectionDiscount = 0;

            int sabotage = order switch
            {
                "암도진창" => 10,
                "암도진창＋" => 30,
                _ => 0
            };

            bool incite = false;
            bool defensiveFormation = false;
            bool offensiveMomentum = false;
            bool recklessAttack = false;

            foreach (string effect in effects)
            {
                switch (effect.AsSpan().TrimEnd('*'))
                {
                    case "국고정사":
                        treasury = Math.Max(treasury, TreasuryIncomePercent);
                        break;
                    case "국고정사+":
                        treasury = Math.Max(treasury, ImprovedTreasuryIncomePercent);
                        break;
                    case "세제관리":
                        taxAdministration = true;
                        break;
                    case "용자":
                        attack = Math.Max(attack, BraveAttack);
                        break;
                    case "용자+":
                        attack = Math.Max(attack, ImprovedBraveAttack);
                        break;
                    case "정예사병" when equipped.DeployedPrivateTroops is { Private: > 0 }:
                        privateAttack = ElitePrivateAttack;
                        break;
                    case "기지":
                        defense = Math.Max(defense, ResourcefulDefense);
                        break;
                    case "친위대" when equipped.DeployedPrivateTroops is { Private: > 0 }:
                        privateDefense = BodyguardDefense;
                        break;
                    case "기백":
                        initiative = SpiritedInitiative;
                        break;
                    case "일기당천":
                        outnumberedAttack = true;
                        break;
                    case "요충조사":
                        inspectionDiscount = Math.Max(inspectionDiscount, SurveyInspectionDiscount);
                        break;
                    case "요충시찰":
                        inspectionDiscount = PatrolInspectionDiscount;
                        break;
                    case "책모":
                        sabotage = Math.Max(sabotage, PlotSabotagePercent);
                        break;
                    case "책모+":
                    case "조략":
                        sabotage = Math.Max(sabotage, SchemeBonusPercent);
                        break;
                    case "유언비어":
                    case "풍설유포":
                        incite = true;
                        break;
                    case "진법":
                        defensiveFormation = true;
                        break;
                    case "파죽":
                        offensiveMomentum = true;
                        break;
                    case "만용":
                        recklessAttack = true;
                        break;
                }
            }

            if (treasury > 0)
                incomeBonus = [.. incomeBonus ?? [], (IncomeKind.Gold, treasury, false, 0)];
            if (taxAdministration)
                incomeBonus = [.. incomeBonus ?? [], (IncomeKind.Salary, -TaxAdministrationPercent, false, 0)];
            if (incomeBonus is not null)
                incomeBonuses.Add(id, incomeBonus);

            int trainingBonus = equipped.DeployedPrivateTroops is { Private: > 0 }
                ? equipped.PrivateTraining * PrivateTrainingMaximumBonus / PrivateTrainingLimit
                : 0;
            if (attack != 0 || defense != 0 || initiative != 0 || outnumberedAttack ||
                inspectionDiscount != 0 || sabotage != 0 || incite || order == "허장성세" ||
                defensiveFormation || offensiveMomentum || recklessAttack ||
                privateAttack != 0 || privateDefense != 0 || trainingBonus != 0 ||
                forestMovement || roughTerrainMovement || lastStandDefense || trapMoraleLoss ||
                firstDayMove != 0 || firstDayInitiative != 0 || firstDayDefense != 0 || openingRecovery != 0 ||
                woundedRelief || desperateRecovery || restRecovery || recoverNeighbors || openingBowRange ||
                openingFireRange || openingAttackRange || tigerAttack || preemptiveAttack ||
                outnumberedOpening || spearOpening || openingOffensive || surpriseAttack ||
                openingConfusion || openingStatusChance || bowAmbushConfusion || spearAmbushConfusion ||
                openingBowAttack || openingInfantryAttack)
                bonuses.Add(id, new(attack, defense, initiative, outnumberedAttack, inspectionDiscount,
                    sabotage, incite, order == "허장성세", defensiveFormation, offensiveMomentum, recklessAttack,
                    privateAttack, privateDefense,
                    trainingBonus, forestMovement, roughTerrainMovement, lastStandDefense, trapMoraleLoss,
                    firstDayMove, firstDayInitiative, firstDayDefense,
                    battle?.Tactics.Contains("기병선봉") == true, openingRecovery,
                    battle?.Tactics.Contains("고무진작") == true,
                    battle?.Tactics.Contains("심기일전") == true, rallyNeighbors,
                    battle?.Tactics.Contains("진정자약") == true,
                    battle?.Tactics.Contains("전화위복") == true, woundedRelief, desperateRecovery, restRecovery,
                    recoverNeighbors, expandDisruption, openingBowRange, openingFireRange, openingAttackRange,
                    battle?.Tactics.Contains("장궁원사") == true,
                    tigerAttack, battle?.Tactics.Contains("철기분진") == true,
                    battle?.Tactics.Contains("기세파죽") == true, preemptiveAttack,
                    battle?.Tactics.Contains("백보천양") == true, outnumberedOpening, spearOpening, openingOffensive,
                    battle?.Tactics.Any(tactic => tactic is "파죽지세" or "인적취량") == true, surpriseAttack,
                    openingConfusion, openingStatusChance, bowAmbushConfusion, spearAmbushConfusion,
                    openingBowAttack, openingInfantryAttack, battle?.Tactics.Contains("정병선진") == true,
                    battle?.Tactics.Contains("일고작기") == true,
                    battle?.Tactics.Contains("도광양회") == true,
                    battle?.Tactics.Any(tactic => tactic is "견벽청야" or "전수위공") == true,
                    battle?.Tactics.Contains("유적심입") == true,
                    battle?.Tactics.Contains("토붕와해") == true,
                    battle?.Tactics.Contains("불퇴철진") == true,
                    battle?.Tactics.Contains("동장철벽") == true,
                    openingBowAttack || battle?.Tactics.Contains("은궁수진") == true,
                    openingInfantryAttack || battle?.Tactics.Contains("은창수진") == true));
        }

        titleBattleTraits = bonuses;
        normalAttackOrders = attackOrders;
        firstNormalAttackLords = firstAttackLords;
        defenseOrders = defendingOrders;
        firstDayMoraleOrders = openingMorale;

        firstDayOrders = new()
        {
            [BattleStatKind.Attack] = openingAttack,
            [BattleStatKind.Initiative] = openingInitiative,
            [BattleStatKind.Move] = openingMove
        };

        titleIncomeBonuses = incomeBonuses;
    }

    private void ApplyTitleIncome(in CityIncomeContext request, ref long adjustment)
    {
        var bonuses = titleIncomeBonuses;
        if (bonuses.Count == 0 || World.TryGetCity(request.CityId) is not { } city ||
            request.SessionId != World.SessionId)
            return;

        var affiliation = city.GetComponent<CityAffiliationComponent>()!.Read();
        if (affiliation.LordId is { } lord && bonuses.TryGetValue(lord, out var adjustments))
        {
            foreach (var (kind, percent, scaleByDevelopment, minimumTroops) in adjustments)
            {
                if (request.Kind != kind)
                    continue;

                long delta = request.Amount * percent / 100;
                if (minimumTroops != 0 &&
                    city.GetComponent<CityAdministrationComponent>()!.Get(CityValue.Troops) < minimumTroops)
                    continue;

                if (scaleByDevelopment)
                {
                    var administration = city.GetComponent<CityAdministrationComponent>()!;
                    uint limit = administration.Get(CityValue.DevelopmentLimit);
                    uint development = Math.Min(limit, administration.Get(CityValue.Development));
                    delta = limit == 0 ? 0 : delta * development / limit;
                }

                adjustment += delta;
            }
        }
    }

    private void ApplyTitleScheme(SchemeRequest request)
    {
        var bonuses = titleBattleTraits;
        var bonus = bonuses.GetValueOrDefault(request.OfficerId);

        int percent = request.Kind switch
        {
            SchemeKind.Sabotage => bonus?.Sabotage ?? 0,
            SchemeKind.Incite when bonus?.Incite == true => SchemeBonusPercent,
            _ => 0
        };

        if (request.Kind == SchemeKind.Incite && bonuses.Values.Any(value => value.ProtectsAgainstIncite) &&
            World.TryGetCity(request.CityId) is { } city)
        {
            if (request.SessionId != World.SessionId)
                return;

            var target = city.GetComponent<CityAffiliationComponent>()!.Read();
            if (target.LordId is { } lord && bonuses.GetValueOrDefault(lord)?.ProtectsAgainstIncite == true)
            {
                var attacker =
                    World.TryGetOfficer(request.OfficerId)?.GetComponent<OfficerAffiliationComponent>()?.Read();
                if (request.SessionId != World.SessionId)
                    return;

                if (target.ForceId is { } force && attacker is { ForceId: { } attackingForce } &&
                    force != attackingForce)
                    percent -= 20;
            }
        }

        request.Delta += request.Amount * percent / 100;
    }

    private void ApplyTitleInspectionCost(InspectionCostRequest request)
    {
        if (titleBattleTraits.TryGetValue(request.OfficerId, out var bonus))
            request.Delta -= Math.Min(request.Amount, bonus.InspectionDiscount);
    }

    private void ApplyTitleBattleTraits(BattleStatRequest request)
    {
        if (request.Kind is BattleStatKind.MapAttack or BattleStatKind.MapDefense)
            return;

        if (request.Kind == BattleStatKind.AmbushPanicSucceeded)
        {
            if (request.Opponent is { } panickedUnit && panickedUnit.Defending != request.Self.Defending)
                ambushPanickedTargets[panickedUnit.Officers[0]] = request.Self.Officers[0];
            return;
        }

        if (request.Kind == BattleStatKind.StatusChance)
        {
            const int Confusion = 3;
            ushort officer = request.Self.Officers[0];
            if (!titleBattleTraits.TryGetValue(officer, out var openingStatus))
                return;

            bool ambush = request.Tactic == 0 && request.Status == Confusion &&
                (openingStatus.BowAmbushConfusion && request.Self.Troop is >= 9 and <= 12 ||
                 openingStatus.SpearAmbushConfusion && request.Self.Troop is >= 1 and <= 4);
            bool openingTactic = request.Tactic is >= 1 and <= 25 && !committedAttackTactics.Contains(officer) &&
                (openingStatus.OpeningConfusion && request.Status == Confusion ||
                 openingStatus.OpeningStatusChance && request.Status is >= 1 and <= 3);
            if (ambush || openingTactic)
                request.Delta += 20;

            return;
        }

        if (request.Kind == BattleStatKind.BowTacticAvailability)
        {
            ushort officer = request.Self.Officers[0];
            if (request.Amount != 0)
                withoutBowTactics.Remove(officer);
            else if (titleBattleTraits.GetValueOrDefault(officer)?.BowFallback == true)
                withoutBowTactics.Add(officer);
            return;
        }

        if (request.Kind == BattleStatKind.NormalAttackCommitted)
        {
            completedNormalAttacks.Add(request.Self.Officers[0]);
            attackedThisAction.Add(request.Self.Officers[0]);
            waitingUnits.Remove(request.Self.Officers[0]);

            return;
        }

        if (request.Kind == BattleStatKind.TacticDefenseCommitted)
        {
            if (WoundedDefenseBonus(request.Self) != 0)
                usedWoundedDefense.Add(request.Self.Officers[0]);
            return;
        }

        const int BowTactics = 3;
        if (request.Kind is BattleStatKind.TacticRange or BattleStatKind.TacticCommitted)
        {
            ushort officer = request.Self.Officers[0];
            if (request.Kind == BattleStatKind.TacticCommitted)
            {
                attackedThisAction.Add(officer);
                waitingUnits.Remove(officer);
            }

            if (request.Kind == BattleStatKind.TacticCommitted &&
                titleBattleTraits.GetValueOrDefault(officer)?.RallyAfterFirstTactic == true &&
                usedTacticRally.Add(officer))
                pendingTacticRally.Add(officer);
            if (request.Kind == BattleStatKind.TacticCommitted && request.Tactic is >= 1 and <= 25)
            {
                committedAttackTactics.Add(officer);
                if (request.TacticKind is 1 or BowTactics)
                    committedTacticFamilies.Add((officer, request.TacticKind));
            }

            if (titleBattleTraits.TryGetValue(officer, out var range))
            {
                var matching = (range.OpeningBowRange && request.TacticKind == BowTactics ? OpeningRange.Bow : 0) |
                    (range.OpeningFireRange && request.Tactic is 13 or 16 or 21 ? OpeningRange.Fire : 0) |
                    (range.OpeningAttackRange && request.Tactic is >= 1 and <= 25 ? OpeningRange.Attack : 0) |
                    (range.PreemptiveAttack && request.TacticKind == BowTactics && request.Self.Troop is >= 9
                        and <= 12 &&
                        !completedNormalAttacks.Contains(officer) ? OpeningRange.PreemptiveBow : 0);
                var used = usedOpeningRange.GetValueOrDefault(officer);
                if ((matching & ~used) == 0)
                    return;

                if (request.Kind == BattleStatKind.TacticCommitted)
                    usedOpeningRange[officer] = used | matching;
                else
                    request.Delta += 1;
            }

            return;
        }

        if (request.Kind == BattleStatKind.DailyRecovery)
        {
            ushort officer = request.Self.Officers[0];
            uint soldiers = request.Self.Soldiers;
            uint capacity = request.Self.Capacity;
            if (soldiers > 0 && soldiers < capacity &&
                recoveryStartingSoldiers.TryGetValue(officer, out uint starting) && soldiers < starting &&
                titleBattleTraits.TryGetValue(officer, out var recovery) &&
                (recovery.WoundedRelief || recovery.DesperateRecovery || recovery.RestRecovery) &&
                usedWoundedRelief.Add(officer))
            {
                bool improved = recovery.DesperateRecovery && soldiers <= capacity / 2 ||
                    recovery.RestRecovery && request.BattleDay >= 2;
                request.Delta += Math.Min(capacity - soldiers, Math.Max(1u, capacity / (improved ? 5u : 10u)));
            }

            return;
        }

        if (request.Kind == BattleStatKind.StatusReceive)
        {
            ushort officer = request.Self.Officers[0];
            if (request.StatusSource == BattleStatusSource.Direct && request.Status is >= 1 and <= 3 &&
                titleBattleTraits.TryGetValue(officer, out var guard) && request.Delta <= 0)
            {
                if (request.BattleDay == 1 && guard.OpeningStatusGuard)
                    request.Delta = 1;
                else if (guard.FirstStatusGuard &&
                    (request.IsExecuting ? usedStatusGuard.Add(officer) : !usedStatusGuard.Contains(officer)))
                    request.Delta = 1;
            }

            return;
        }

        if (request.Kind == BattleStatKind.Move)
        {
            if (request.BattleDay == 1 && titleBattleTraits.TryGetValue(request.Self.Officers[0], out var movement))
            {
                int cavalryMove = movement.CavalryAdvance && request.Self.Troop is >= 5 and <= 8 ? 2 : 0;
                request.Delta += Math.Max(movement.FirstDayMove, cavalryMove);
            }

            request.Delta += TitleBattleOrderBonus(request);
            return;
        }

        if (request.Kind == BattleStatKind.TrapMorale)
        {
            if (titleBattleTraits.GetValueOrDefault(request.Self.Officers[0])?.TrapMoraleLoss == true)
                request.Delta += request.Amount / 2;
            return;
        }

        if (request.Kind == BattleStatKind.MoveCost)
        {
            if (titleBattleTraits.TryGetValue(request.Self.Officers[0], out var movement) &&
                (movement.ForestMovement && request.DestinationTerrain == 5 ||
                 movement.RoughTerrainMovement && request.DestinationTerrain is 3 or 5 or 6 or 7))
                request.Delta -= Math.Max(0, request.Amount - request.StepCost);
            return;
        }

        if (request.Kind is BattleStatKind.BurnDamage or BattleStatKind.BurnMorale or BattleStatKind.MoraleLoss)
        {
            // 동장철벽 halves fire troop losses and 불퇴철진 blocks one morale loss, both while waiting.
            ushort burning = request.Self.Officers[0];
            if (!waitingUnits.Contains(burning) || !titleBattleTraits.TryGetValue(burning, out var guard))
                return;

            if (request.Kind == BattleStatKind.BurnDamage && guard.WaitingFireGuard)
                request.Delta -= request.Amount / 2;
            else if (request.Kind is (BattleStatKind.BurnMorale or BattleStatKind.MoraleLoss) &&
                guard.WaitingMoraleGuard && !request.PreventLoss &&
                (request.IsExecuting ? usedWaitingMoraleGuard.Add(burning) : !usedWaitingMoraleGuard.Contains(burning)))
                request.PreventLoss = true;
            return;
        }

        if (request.Kind is not (BattleStatKind.Attack or BattleStatKind.Defense or BattleStatKind.Initiative))
            return;

        int strongest = 0;
        ushort leader = request.Self.Officers[0];

        // The commit events arrive after the whole exchange. An exchange runs attack, defense,
        // then the counter's attack and defense, so an attack from the unit that just defended is
        // its counter; any other attack comes from the acting unit, which no longer waits.
        if (request.IsExecuting && request.Kind == BattleStatKind.Defense)
            lastDefender = leader;
        else if (request.IsExecuting && request.Kind == BattleStatKind.Attack && leader != lastDefender)
            waitingUnits.Remove(leader);
        bool outnumbered = request.Kind == BattleStatKind.Attack &&
            request.Opponent is { } opponent && opponent.Defending != request.Self.Defending &&
            opponent.Soldiers > request.Self.Soldiers;
        bool lowerMorale = request.Kind == BattleStatKind.Attack &&
            request.Opponent is { } target && target.Defending != request.Self.Defending &&
            target.Morale > request.Self.Morale;

        foreach (ushort officerId in request.Self.Officers)
        {
            if (!titleBattleTraits.TryGetValue(officerId, out var bonus))
                continue;

            strongest = Math.Max(strongest, request.Kind switch
            {
                BattleStatKind.Attack =>
                    Math.Max(Math.Max(bonus.Attack, officerId == leader ? bonus.PrivateAttack : 0), Math.Max(
                    bonus.OutnumberedAttack && outnumbered ? OutnumberedAttack : 0,
                    bonus.RecklessAttack && lowerMorale ? RecklessAttackBonus : 0)),
                BattleStatKind.Defense =>
                    Math.Max(Math.Max(bonus.Defense, officerId == leader ? bonus.PrivateDefense : 0),
                    bonus.DefensiveFormation && request.Self.Defending ? FormationDefense : 0),
                _ => bonus.OffensiveMomentum && !request.Self.Defending
                    ? Math.Max(bonus.Initiative, MomentumInitiative)
                    : bonus.Initiative
            });
        }

        int trainingBonus = request.Kind is BattleStatKind.Attack or BattleStatKind.Defense
            ? titleBattleTraits.GetValueOrDefault(leader)?.PrivateTrainingBonus ?? 0
            : 0;
        int lastStandBonus = request.Kind == BattleStatKind.Defense &&
            request.Self.Soldiers > 0 && request.Self.Soldiers <= request.Self.Capacity / 2 &&
            titleBattleTraits.GetValueOrDefault(leader)?.LastStandDefense == true ? 10 : 0;
        int openingBonus = 0;
        if (request.BattleDay == 1 && titleBattleTraits.TryGetValue(leader, out var opening))
        {
            openingBonus = request.Kind switch
            {
                BattleStatKind.Defense => opening.FirstDayDefense,
                BattleStatKind.Initiative when opening.MomentumAttack && request.Self.Troop is >= 5 and <= 8 =>
                    Math.Max(opening.FirstDayInitiative, 10),
                BattleStatKind.Initiative => opening.FirstDayInitiative,
                _ => 0
            };
        }

        const int LongRangeShot = 14;
        int longbowBonus = request.Kind == BattleStatKind.Attack && request.Tactic == LongRangeShot &&
            titleBattleTraits.GetValueOrDefault(leader)?.LongbowAttack == true ? 10 : 0;
        int firstNormalBonus = 0;
        if (request.Kind == BattleStatKind.Attack && request.Tactic == 0 && !completedNormalAttacks.Contains(leader) &&
            titleBattleTraits.TryGetValue(leader, out var firstNormal))
        {
            if (firstNormal.TigerAttack && request.Self.Terrain == 5)
                firstNormalBonus = 15;
            else if (firstNormal.TigerAttack || firstNormal.MomentumAttack ||
                firstNormal.BowFallback && withoutBowTactics.Contains(leader) ||
                firstNormal.PreemptiveAttack &&
                    (usedOpeningRange.GetValueOrDefault(leader) & OpeningRange.PreemptiveBow) == 0 ||
                firstNormal.CavalryOpeningAttack && request.Self.Troop is >= 5 and <= 8)
                firstNormalBonus = 10;
        }

        int firstAttackBonus = 0;
        if (request.Kind == BattleStatKind.Attack && request.Tactic is >= 0 and <= 25 &&
            !completedNormalAttacks.Contains(leader) &&
            !committedAttackTactics.Contains(leader) && titleBattleTraits.TryGetValue(leader, out var firstAttack))
        {
            const int SpearTactic = 5;
            bool matchingTroop = request.TacticKind switch
            {
                1 => request.Self.Troop is >= 1 and <= 4,
                2 => request.Self.Troop is >= 5 and <= 8,
                3 => request.Self.Troop is >= 9 and <= 12,
                4 => request.Self.Troop is >= 13 and <= 16,
                _ => false
            };

            if (firstAttack.SpearOpening && request.Tactic == SpearTactic ||
                firstAttack.FormedOpening && request.Tactic != 0 && matchingTroop ||
                firstAttack.OutnumberedOpening && request.Allies > 0 && request.Enemies > request.Allies)
                firstAttackBonus = 15;
            else if (firstAttack.SpearOpening || firstAttack.OutnumberedOpening || firstAttack.OpeningOffensive ||
                firstAttack.BowAmbushConfusion || firstAttack.SpearAmbushConfusion || firstAttack.FormedOpening)
                firstAttackBonus = 10;
        }

        int surpriseBonus = 0;
        if (request.Kind == BattleStatKind.Attack && !committedAttackTactics.Contains(leader) &&
            titleBattleTraits.TryGetValue(leader, out var surprise))
        {
            if (request.Tactic is >= 1 and <= 25 &&
                (surprise.SurpriseAttack || surprise.OpeningConfusion || surprise.OpeningStatusChance))
                surpriseBonus = 10;
            else if (request.Tactic == 0 && surprise.SurpriseAttack && !completedNormalAttacks.Contains(leader))
                surpriseBonus = 5;
        }

        if (request.Kind == BattleStatKind.Attack && request.Tactic is >= 1 and <= 25 &&
            titleBattleTraits.TryGetValue(leader, out var firstFamily) &&
            (request.TacticKind == BowTactics && firstFamily.OpeningBowAttack ||
             request.TacticKind == 1 && firstFamily.OpeningInfantryAttack) &&
            !committedTacticFamilies.Contains((leader, request.TacticKind)))
            surpriseBonus = Math.Max(surpriseBonus, 10);

        int woundedDefense = request.Kind == BattleStatKind.Defense ? WoundedDefenseBonus(request.Self) : 0;
        int waitingBonus = 0;
        if (titleBattleTraits.TryGetValue(leader, out var waiting))
        {
            if (request.Kind == BattleStatKind.Defense && waitingUnits.Contains(leader) &&
                (waiting.WaitingDefense || waiting.FirstWaitDefense && waitedFirstAction.Contains(leader)))
                waitingBonus = WaitingDefense;
            else if (request.Kind == BattleStatKind.Attack && request.Tactic is >= 1 and <= 25 &&
                waiting.WaitingTargetTactic && !committedAttackTactics.Contains(leader) &&
                request.Opponent is { } waitingTarget && waitingTarget.Defending != request.Self.Defending &&
                waitingUnits.Contains(waitingTarget.Officers[0]))
                waitingBonus = WaitingDefense;
        }

        int tailwindBonus = request.Kind == BattleStatKind.Attack && request.Tactic is 13 or 16 or 21 &&
            titleBattleTraits.GetValueOrDefault(leader)?.OpeningFireRange == true &&
            (usedOpeningRange.GetValueOrDefault(leader) & OpeningRange.Fire) == 0 &&
            HasTailwind(request) ? 10 : 0;
        int ambushFollowUp = request.Kind == BattleStatKind.Attack &&
            titleBattleTraits.GetValueOrDefault(leader)?.OpeningAttackRange == true &&
            request.Opponent is { } ambushTarget && ambushTarget.Defending != request.Self.Defending &&
            ambushPanickedTargets.TryGetValue(ambushTarget.Officers[0], out ushort ambusher) && ambusher != leader
            ? 10 : 0;
        int ambushAttack = request.Kind == BattleStatKind.Attack && request.Self.AmbushAttack &&
            titleBattleTraits.TryGetValue(leader, out var ambushTraits) &&
            (ambushTraits.BowAmbushAttack && request.Self.Troop is >= 9 and <= 12 ||
             ambushTraits.InfantryAmbushAttack && request.Self.Troop is >= 1 and <= 4) ? 10 : 0;
        request.Delta += strongest + trainingBonus + TitleBattleOrderBonus(request) + lastStandBonus + woundedDefense +
            ambushFollowUp + ambushAttack +
            openingBonus + longbowBonus + tailwindBonus + waitingBonus + Math.Max(surpriseBonus,
                Math.Max(firstNormalBonus, firstAttackBonus));
    }

    private static bool HasTailwind(BattleStatRequest request)
    {
        if (request.Wind <= 0 || request.WindDirection is < 0 or > 5 ||
            request.Self.Position is not { } from || request.Opponent?.Position is not { } to)
            return false;

        long column = (long)to.Column - from.Column;
        long row = 2L * ((long)to.Row - from.Row) + (to.Column & 1) - (from.Column & 1);

        // Compare the hex directions using dot products in half-row coordinates.
        ReadOnlySpan<long> alignment = [-2 * row, 3 * column - row, 3 * column + row,
                                          2 * row, -3 * column + row, -3 * column - row];
        long alongWind = alignment[request.WindDirection];
        foreach (long direction in alignment)
            if (direction > alongWind)
                return false;

        return alongWind > 0;
    }

    private int WoundedDefenseBonus(BattleStatSide unit)
    {
        ushort officer = unit.Officers[0];
        return unit.Soldiers > 0 && !usedWoundedDefense.Contains(officer) &&
            recoveryStartingSoldiers.TryGetValue(officer, out uint starting) && unit.Soldiers < starting &&
            titleBattleTraits.GetValueOrDefault(officer)?.WoundedDefense == true ? 10 : 0;
    }

    private void ClearWaitingState()
    {
        ambushPanickedTargets.Clear();
        attackedThisAction.Clear();
        endedActions.Clear();
        waitingUnits.Clear();
        waitedFirstAction.Clear();
        usedWaitingMoraleGuard.Clear();
        lastDefender = ushort.MaxValue;
    }

    private void ApplyActionMorale(BattleWorld battle)
    {
        lastDefender = ushort.MaxValue;
        if (battle.CurrentEvent is not { ActingUnitId: > 0 } action ||
            battle.FindUnit(action.ActingUnitId)?.GetComponent<BattleUnitComponent>() is not
                { Soldiers: > 0, Officers: { Count: > 0 } } unit)
            return;

        ushort officer = unit.Officers[0].Id;
        bool waited = !attackedThisAction.Remove(officer);
        if (waited)
            waitingUnits.Add(officer);
        else
            waitingUnits.Remove(officer);
        if (endedActions.Add(officer) && waited)
            waitedFirstAction.Add(officer);

        int morale = pendingTacticRally.Remove(officer) ? 5 : 0;
        if (titleBattleTraits.GetValueOrDefault(officer)?.RallyOnDefeat == true &&
            battle.Destroyed.Any(target => target.Defending != unit.Defending))
            morale += 5;
        if (morale > 0)
            unit.AddMorale(morale);
    }

    private void ApplyTitleTacticArea(BattleStatRequest request)
    {
        const int DisruptionTactic = 3;
        if (request.Tactic == DisruptionTactic && !request.SecondaryEffect &&
            titleBattleTraits.GetValueOrDefault(request.Self.Officers[0])?.ExpandDisruption == true)
            request.Area ??= TacticAreaPattern.AroundTarget;
    }

    private int TitleBattleOrderBonus(BattleStatRequest request)
    {
        var orders = request.Kind switch
        {
            BattleStatKind.Defense => defenseOrders,
            BattleStatKind.Attack when request.Tactic == 0 => normalAttackOrders,
            _ => null
        };

        var opening = request.BattleDay == 1 ? firstDayOrders.GetValueOrDefault(request.Kind) : null;
        ushort officer = request.Self.Officers[0];
        var firstAttack = firstNormalAttackLords;
        bool first = request.Kind == BattleStatKind.Attack && request.Tactic == 0 &&
            firstAttack.Count != 0 && !completedNormalAttacks.Contains(officer);
        if ((orders is { Count: > 0 } || opening is { Count: > 0 } || first) && request.SessionId == World.SessionId &&
            World.TryGetOfficer(officer)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                { ForceId: not null, LordId: { } lord })
            return (orders?.GetValueOrDefault(lord) ?? 0) + (opening?.GetValueOrDefault(lord) ?? 0) +
                (first && firstAttack.Contains(lord) ? 10 : 0);

        return 0;
    }
}
