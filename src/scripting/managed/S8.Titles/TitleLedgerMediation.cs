using S8.Scripting;

namespace S8.Titles;

// 주점 「중재 면담」(docs/design/Wind_Travel_Night_Facilities.md): 기획서의 「중원의 논객」 칭호 대신 기록서의 현자 설전 승리 행적을,
// 「중재 의뢰」 대신 아직 정산되지 않은 시장 장부 분쟁(TitleLedgerAudit.cs)을 조건으로 쓴다(12-06 사용자 확인).
// 당사자는 일반 인물(상인·짐꾼)이라 「둘이 도시에 있다」는 「분쟁이 이 도시에서 열려 있다」로 판정한다.
// 밤 주점에서 양쪽 진술을 들으면(행동력 10, 사건당 한 번) 다음 낮(다음 달 이후) 시장에 「분할 지급」이 열린다.
// 보상은 낮에 분쟁을 마무리할 때 준다. 기획서가 양을 정하지 않아 장부 사건의 원본 청부 489 「상인들의 논쟁 해결」 기준을 따른다.
public sealed partial class TitleMod
{
    private const int MediationCost = 10, MediationTitleFame = 2, MediationCivilFame = 50;
    private const ushort LedgerPorter = 5036; // 노동자(짐꾼 역)
    private int mediationMenu, mediationProposalMenu;
    private bool mediationPending, mediationProposalPending;

    private void RegisterLedgerMediation()
    {
        mediationMenu = AddMenu(MenuSurface.Tavern, "중재 면담", () => {
            mediationPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
        mediationProposalMenu = AddMenu(MenuSurface.Market, "분할 지급", () => {
            mediationProposalPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
    }

    // 비단 감정을 이미 했으면 막는다(같은 분쟁을 닫는 다른 갈래, 12-09 사용자 결정).
    private bool CanMediate(LedgerCase? ledger) =>
        ledger is { Settled: false, MediatedOn: 0, AppraisedOn: 0 } && IsCityNight() &&
        ProtagonistCity() == ledger.City && HasDeed(DeedTag.SageDebateWon);

    private bool CanProposeInstallments(LedgerCase? ledger) =>
        ledger is { Settled: false, MediatedOn: > 0 } && ledger.MediatedOn < CurrentMonthKey() && !IsCityNight() &&
        ProtagonistCity() == ledger.City;

    private void RefreshMediationMenus()
    {
        if (mediationMenu == 0)
            return;

        // 시험 표식에 sagewin 이 있으면 설전 승리 행적을 미리 넣는다(현자 방문은 달마다 5% 라 실게임 시험용).
        if (ConstructionProbe("sagewin") && !HasDeed(DeedTag.SageDebateWon))
            AddDeed("(시험) 현자와의 설전에서 이겼다", 0, DeedTag.SageDebateWon);
        var ledger = LoadLedger();
        SetMenuHidden(mediationMenu, !CanMediate(ledger));
        SetMenuHidden(mediationProposalMenu, !CanProposeInstallments(ledger));
    }

    private void RunLedgerMediation()
    {
        if (mediationProposalPending)
        {
            mediationProposalPending = false;
            Guard("분할 지급", ProposeInstallments);
            return;
        }

        if (!mediationPending)
            return;

        mediationPending = false;
        Guard("중재 면담", Mediate);
    }

    private void Mediate()
    {
        var ledger = LoadLedger();
        if (!CanMediate(ledger) || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        var me = World.Officer(self.Id);
        if (me.ActionPoints < MediationCost)
        {
            World.Notify("행동력이 모자라 면담을 열 수 없습니다.");
            return;
        }

        if (World.AskConfirm($"상인과 짐꾼을 불러 양쪽 사정을 듣겠습니까?\n(행동력 {MediationCost})") != true)
            return;

        me.ActionPoints -= MediationCost;
        World.SaveData.Set(LedgerSaveKey, ledger! with { MediatedOn = CurrentMonthKey() });
        RefreshMediationMenus();
        TalkLines.Show((self.Id, "오늘은 시비를 가리려는 것이 아니오. 각자 사정을 들려주시오."),
            (LedgerMerchant, "열 필 값을 미리 치렀는데 아홉 필만 왔소. 한 필 값을 그냥 버릴 수는 없지 않소."),
            (LedgerPorter, "길에서 한 필이 젖어 상했습니다요. 당장 그 값을 다 물어낼 돈이 없습니다."),
            (self.Id, "알겠소. 내일 낮에 시장에서 둘 다 받아들일 만한 방도를 내놓겠소."));
        AddDeed("장부 분쟁의 상인과 짐꾼에게서 사정을 들었다");
        World.Notify("양쪽 진술을 기록했습니다.\n다음 낮 시장에서 「분할 지급」을 할 수 있습니다.");
    }

    private void ProposeInstallments()
    {
        var ledger = LoadLedger();
        if (!CanProposeInstallments(ledger) || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        var me = World.Officer(self.Id);
        TalkLines.Show((self.Id,
            "한 필 값을 석 달에 나눠 갚으면 어떻겠소? 짐꾼은 일을 계속하고, 상인은 값을 다 받게 되오."),
            (LedgerPorter, "그만하면 갚을 수 있겠습니다요."),
            (LedgerMerchant, "……좋소. 그대의 얼굴을 보아 받아들이겠소."));
        World.SaveData.Set(LedgerSaveKey, ledger! with { Settled = true });
        me.CivilFame += MediationCivilFame;
        AddTitleFame(me.Id, MediationTitleFame);
        RefreshLedgerMenus();
        RefreshAppraisalMenus();
        RefreshMediationMenus();
        AddDeed("분할 지급을 제안해 장부 분쟁을 중재했다");
        World.Notify($"분할 지급으로 장부 분쟁을 마무리했습니다.\n위명 명성 +{MediationTitleFame} · 문명 +{MediationCivilFame}");
    }
}
