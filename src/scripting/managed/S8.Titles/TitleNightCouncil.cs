using S8.Scripting;

namespace S8.Titles;

// 궁성 「야간 평정」(docs/design/Wind_Travel_Night_Facilities.md 「야간 궁성의 선행 판정」, 첫 시연: 현지 태수 직접 입장 +
// 임무 재배정). 밤 궁성에서 평정실 장면을 열고 그 안에 원본 「임무명령」 창을 띄운다(night_work_decide.inl).
// 창은 지금 맡은 임무로 열리고, 「결정」하면 바뀐 임무만 분기 임무 칸에 옮긴다. 임무실적·공적·금은 건드리지 않는다.
// 정규 평정 회차·보고·표창은 일어나지 않는다. 참모·일반 장수 호출은 다음 단계다.
public sealed partial class TitleMod
{
    private int nightCouncilMenu;
    private bool nightCouncilOpening, nightCouncilOpen;

    private void RegisterNightCouncil()
    {
        nightCouncilMenu = AddMenu(MenuSurface.Palace, "야간 평정", OpenNightCouncil, templateId: 0, insertAfter: 0);
    }

    private bool IsLocalGovernor()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self || ProtagonistCity() is not { } city)
            return false;
        return World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().GovernorId == self.Id;
    }

    private void RefreshNightCouncilMenu()
    {
        if (nightCouncilMenu == 0)
            return;
        SetMenuHidden(nightCouncilMenu, !IsCityNight());
        // 까닭은 흐릴 때만 단다. 고를 수 있을 때 달면 마우스를 올린 설명 띠가 임무명령 창 위에 남는다.
        if (IsCityNight())
            SetMenuDisabled(nightCouncilMenu, !IsLocalGovernor(),
                IsLocalGovernor() ? null : "이 도시의 태수만 밤에 평정실에 들어갈 수 있습니다.");
    }

    private void OpenNightCouncil()
    {
        if (!IsCityNight() || !IsLocalGovernor() || nightCouncilOpen)
            return;
        Guard("야간 평정", () =>
        {
            nightCouncilOpening = true;
            nightCouncilOpen = true;
            CouncilRoomScene.Open();
        });
    }

    // OnEvent 에서 먼저 묻는다. 처리했으면 참.
    private bool HandleNightCouncilEvent(ScriptEvent kind)
    {
        if (kind == ScriptEvent.CouncilRoomReady && nightCouncilOpening)
        {
            nightCouncilOpening = false;
            long result = CouncilRoomScene.OpenWorkDecide();
            if (result != 0)
            {
                ProbeSchemeBattle($"야간 평정: 임무명령 창을 열지 못함({result})");
                CouncilRoomScene.Close();
                nightCouncilOpen = false;
            }
            return true;
        }
        if (kind == ScriptEvent.NightWorkClosed && nightCouncilOpen)
        {
            CouncilRoomScene.Close();
            nightCouncilOpen = false;
            return true;
        }
        return false;
    }
}
