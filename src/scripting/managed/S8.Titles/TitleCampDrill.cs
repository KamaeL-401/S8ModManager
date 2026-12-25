using S8.Scripting;

namespace S8.Titles;

// 둔영 「야간 교련」(docs/design/Wind_Travel_Night_Facilities.md 「둔영에서 대련 상대가 나타났을 때」): 밤 둔영에서 개인 교련을 한다.
// 행동력 10, 주인공당 월 1회, 사전 약속 없음. 시작할 때 30% 로 같은 도시 소속 장수 한 명이 대련을 청한다.
// 응하면 연습 단기접전(조용한 대련: 원본 승패 기록·보상·행동력 차감 없음)을 치르고, 승패는 실제 승부를 따른다. 추가 행동력은 없다.
// 개인 교련은 원본 자택 「단련」과 같은 양을 준다: 무력 × 115%(12-06 실측: 무력 100 → +115, 지력 66 → +75, 원본은 행동력 60).
// 경험치는 원본 621 경로로 더하므로 25 단위로 내린다(무력 100 이면 +100).
public sealed record CampDrillVisit(ushort Year, byte Month);

public sealed partial class TitleMod
{
    private const string CampDrillSaveKey = "s8.pungun.camp-drill.v1";
    private const int CampDrillCost = 10, CampDrillEncounterPercent = 30, StrengthAbility = 2, TrainingPercent = 115;
    private int campDrillMenu;
    private bool campDrillPending;
    private int campDrillGain;

    private void RegisterCampDrill()
    {
        campDrillMenu = AddMenu(MenuSurface.Camp, "야간 교련", () => {
            campDrillPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
    }

    // 원본 단련과 같은 무력 × 115%. 621 경로가 25 단위라 내리되, 무력이 낮아도 0 이 되지 않게 최소 25.
    private static int TrainingGain(Officer officer) =>
        Math.Max(25, officer.Strength * TrainingPercent / 100 / 25 * 25);

    private bool CampDrillDoneThisMonth() =>
        World.SaveData.Get<CampDrillVisit>(CampDrillSaveKey) is { } visit && World.Date is { } date &&
        visit.Year == date.Year && visit.Month == date.Month;

    private void RefreshCampDrillMenu()
    {
        if (campDrillMenu == 0)
            return;

        // 밤에 보일 때는 SetMenuDisabled 가 함께 보이게 한다. 숨김을 먼저 풀면 흐림도 풀렸다가 다시 걸려
        // 시설 명령 목록이 매번 다시 지어지고 마우스 올림 설명 띠가 지워진다.
        if (!IsCityNight())
            SetMenuHidden(campDrillMenu, true);
        if (!IsCityNight() || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        if (CampDrillDoneThisMonth())
            SetMenuDisabled(campDrillMenu, true, "이번 달에는 이미 교련했습니다.");
        else if (World.Officer(self.Id).ActionPoints < CampDrillCost)
            SetMenuDisabled(campDrillMenu, true, $"행동력이 {CampDrillCost} 필요합니다.");
        else
            SetMenuDisabled(campDrillMenu, false);
    }

    private void RunCampDrill()
    {
        if (!campDrillPending)
            return;
        campDrillPending = false;
        Guard("야간 교련", () =>
        {
            if (!IsCityNight() || CampDrillDoneThisMonth() || World.Date is not { } date ||
                World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            var me = World.Officer(self.Id);
            if (me.ActionPoints < CampDrillCost)
            {
                World.Notify("행동력이 모자라 교련할 수 없습니다.");
                return;
            }

            me.ActionPoints -= CampDrillCost;
            World.SaveData.Set(CampDrillSaveKey, new CampDrillVisit(date.Year, date.Month));
            RefreshCampDrillMenu();
            campDrillGain = TrainingGain(me);
            SageGrowth.AddExperience(me.Id, StrengthAbility, campDrillGain);

            // 시험 표식에 campspar 가 있으면 늘 조우한다(실게임 시험용).
            if ((ConstructionProbe("campspar") || Random.Shared.Next(100) < CampDrillEncounterPercent) &&
                PickCampSparrer(me) is { } rival)
                OfferCampSpar(me, rival);
            else
                World.Notify($"홀로 교련을 마쳤습니다.\n무력 경험 +{campDrillGain}");
        });
    }

    // 주인공이 자기 소속 도시에 있을 때, 같은 세력·같은 도시에 있고 원본이 대련을 받는 장수 중 한 명.
    // 파견·외출로 자리를 비운 장수는 머무는 도시가 달라 빠진다.
    private Officer? PickCampSparrer(Officer me)
    {
        var mine = World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read();
        if (mine is not { CityId: { } city, ForceId: { } force } ||
            World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().ForceId != force)
            return null;

        var candidates = new List<Officer>();
        for (ushort id = 1; id < 0x1450; ++id)
        {
            if (id == me.Id ||
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not { } other ||
                other.CityId != city || other.ForceId != force || !Practice.WouldAccept(id, debate: false))
                continue;
            candidates.Add(World.Officer(id));
        }

        return candidates.Count == 0 ? null : candidates[Random.Shared.Next(candidates.Count)];
    }

    private void OfferCampSpar(Officer me, Officer rival)
    {
        int gap = rival.Strength - me.Strength;
        (string ask, string reply) = gap > 0
            ? ("방금 그 수, 내 앞에서도 통할까? 이리 오게.\n오늘은 내가 한 수 봐주도록 하지.",
                "바라던 바요.\n어느 대목에서 틈을 보였는지 짚어 주시오.")
            : gap < 0
                ? ("아까 세 번째 합에서 발을 어떻게 옮기셨소?\n눈으로는 따라가질 못했소. 한 수 배우고 싶소.",
                    "좋소. 내 앞에 서 보시오.\n이번에는 천천히 해 봅시다.")
                : ("솜씨가 엇비슷해 보이는군. 우리 둘이 마주 서면\n누가 먼저 한 점을 얻겠소?",
                    "마침 몸도 풀렸소. 한 판 겨뤄 봅시다.");
        TalkLines.ShowKeep((rival.Id, ask));
        if (TalkChoice.Ask($"{OfficerName(rival)}와(과) 대련하겠습니까?", "대련한다", "오늘은 혼자 익힌다") != 0)
        {
            TalkLines.Show((me.Id, "오늘은 혼자 익히겠소. 다음에 겨뤄 봅시다."));
            World.Notify($"홀로 교련을 마쳤습니다.\n무력 경험 +{campDrillGain}");
            return;
        }

        TalkLines.Show((me.Id, reply));
        // 승부 장면만 연다. 원본이 주는 명성은 되돌린다(승수는 아래에서 따로 올린다).
        var fame = (me.MartialFame, me.CivilFame, rival.MartialFame, rival.CivilFame);
        var result = Practice.Start(rival.Id, debate: false, quiet: true);
        (me.MartialFame, me.CivilFame, rival.MartialFame, rival.CivilFame) = fame;

        if (result is PracticeResult.Failed or PracticeResult.Refused)
        {
            World.Notify($"대련을 열지 못해 홀로 교련을 마쳤습니다.\n무력 경험 +{campDrillGain}");
            return;
        }

        // 야간 교련 승리는 단기접전 승수(보주·위명 조건)에 넣는다.
        if (result == PracticeResult.Won)
            AddDuelWin();
        // 함께 교련한 상대도 자기 무력 기준으로 같은 양을 얻는다.
        int rivalGain = TrainingGain(rival);
        SageGrowth.AddExperience(rival.Id, StrengthAbility, rivalGain);
        TalkLines.Show(
            (rival.Id, result == PracticeResult.Won ? "졌소. 좋은 공부가 되었소." : "오늘은 내가 한 점 얻었소."),
            (me.Id, "고맙소. 오늘은 이만 물러가겠소."));
        World.Notify($"{OfficerName(rival)}와(과) 대련했습니다({(result == PracticeResult.Won ? "승리" : "패배")}).\n무력 경험 +{campDrillGain} · {OfficerName(rival)} 무력 경험 +{rivalGain}");
    }
}
