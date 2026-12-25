using S8.Scripting;

namespace S8.Titles;

// 공방 「비단 감정」(docs/design/Wind_Travel_Night_Facilities.md): 시장의 장부 사건(TitleLedgerAudit.cs)이 아직
// 정산되지 않았으면 밤 공방에서 비단의 각인과 장부의 표식을 장인에게 대조시킨다. 행동력 5, 사건당 한 번.
// 감정만으로는 사건이 끝나지 않는다. 다음 낮(감정한 다음 달 이후) 시장의 「감정 제시」로 분쟁을 마무리한다.
// 감정은 장부를 위조했을 때의 길이다(기획서: 다른 증거나 설득으로 분쟁을 마무리할 수 있다).
// 기획서가 감정·제시의 보상을 정하지 않았으므로 행동력만 쓰고 보상은 주지 않는다.
public sealed partial class TitleMod
{
    private const int AppraisalCost = 5;
    private const ushort AppraisalArtisan = 5036; // 노동자(공방 의뢰의 의뢰인)
    private int appraisalMenu, appraisalPresentMenu;
    private bool appraisalPending, appraisalPresentPending;

    private void RegisterLedgerAppraisal()
    {
        appraisalMenu = AddMenu(MenuSurface.Workshop, "비단 감정", () => {
            appraisalPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
        appraisalPresentMenu = AddMenu(MenuSurface.Market, "감정 제시", () => {
            appraisalPresentPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
    }

    private static int MonthKey(ushort year, byte month) => year * 12 + month;

    private int CurrentMonthKey() => World.Date is { } date ? MonthKey(date.Year, date.Month) : 0;

    // 위조한 장부(Choice 2)에서만 연다. 사실대로 적었으면 「장부 정산」으로 끝나 감정까지 하면 같은 분쟁을 두 번
    // 정산하게 된다(12-09 사용자 결정). 중재 면담을 이미 했으면 막는다(같은 분쟁을 닫는 다른 갈래).
    private bool CanAppraise(LedgerCase? ledger) =>
        ledger is { Settled: false, AppraisedOn: 0, MediatedOn: 0, Choice: 2 } && IsCityNight() &&
        ProtagonistCity() == ledger.City;

    private bool CanPresentAppraisal(LedgerCase? ledger) =>
        ledger is { Settled: false, AppraisedOn: > 0 } && ledger.AppraisedOn < CurrentMonthKey() && !IsCityNight() &&
        ProtagonistCity() == ledger.City;

    private void RefreshAppraisalMenus()
    {
        if (appraisalMenu == 0)
            return;

        var ledger = LoadLedger();
        SetMenuHidden(appraisalMenu, !CanAppraise(ledger));
        SetMenuHidden(appraisalPresentMenu, !CanPresentAppraisal(ledger));
    }

    private void RunLedgerAppraisal()
    {
        if (appraisalPresentPending)
        {
            appraisalPresentPending = false;
            Guard("감정 제시", PresentAppraisal);
            return;
        }

        if (!appraisalPending)
            return;

        appraisalPending = false;
        Guard("비단 감정", Appraise);
    }

    private void Appraise()
    {
        var ledger = LoadLedger();
        if (!CanAppraise(ledger) || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        var me = World.Officer(self.Id);
        if (me.ActionPoints < AppraisalCost)
        {
            World.Notify("행동력이 모자라 감정을 맡길 수 없습니다.");
            return;
        }

        if (World.AskConfirm(
            $"비단의 각인과 장부의 표식을 장인에게 대조시키겠습니까?\n(행동력 {AppraisalCost})") != true)
            return;

        me.ActionPoints -= AppraisalCost;
        World.SaveData.Set(LedgerSaveKey, ledger! with { AppraisedOn = CurrentMonthKey() });
        RefreshAppraisalMenus();
        TalkLines.Show((self.Id, "이 비단의 각인과 장부의 표식을 견주어 봐 주게."),
            (AppraisalArtisan,
                "등잔을 가까이 대 보지요……. 아홉 필 모두 각인이 장부 표식과 맞습니다. 열 번째 필은 이 장부에 없는 물건이오."));
        World.Notify("감정 결과를 증거로 남겼습니다.\n다음 낮 시장에서 「감정 제시」를 할 수 있습니다.");
    }

    private void PresentAppraisal()
    {
        var ledger = LoadLedger();
        if (!CanPresentAppraisal(ledger) || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        TalkLines.Show((self.Id, "장인이 등잔 아래서 감정한 결과요. 인도된 것은 아홉 필뿐이오."),
            (LedgerMerchant, "각인까지 맞춰 보셨다니 더 할 말이 없소. 한 필 값은 돌려주겠소."));
        World.SaveData.Set(LedgerSaveKey, ledger! with { Settled = true });
        RefreshLedgerMenus();
        RefreshAppraisalMenus();
        AddDeed("감정 결과를 근거로 장부 분쟁을 마무리했다");
        World.Notify("감정 결과를 근거로 분쟁을 마무리했습니다.");
    }
}
