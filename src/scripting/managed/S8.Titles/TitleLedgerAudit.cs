using S8.Scripting;

namespace S8.Titles;

// 장부 사건 하나. Choice 0 은 아직 안 고름, 1 은 사실대로 기록, 2 는 위조. Settled 는 다음 낮에 장부나 감정 결과로 정산을 마친 뒤.
// AppraisedOn 은 공방에서 감정한 달(연*12+월, 0 은 아직 안 함, TitleLedgerAppraisal.cs). MediatedOn 은 주점에서 중재 면담한 달(TitleLedgerMediation.cs).
public sealed record LedgerCase(ushort Year, byte Month, ushort City, byte Choice, bool Settled = false,
    int AppraisedOn = 0, int MediatedOn = 0);

// 시장 「장부 대조」(docs/design/Wind_Travel_Night_Facilities.md): 밤 시장 메뉴로 바로 연다(의뢰 아님, 12-06 사용자 결정).
// 짐꾼의 인도 기록(아홉 필)과 상인의 외상 장부(열 필)가 어긋난다. 사실대로 적거나 장부를 위조한다. 주인공당 달마다 한 번.
// 사실대로 적었으면 다음 낮(다음 달 이후) 시장에 「장부 정산」이 열린다. 위조했으면 열리지 않는다.
public sealed partial class TitleMod
{
    private const string LedgerSaveKey = "s8.pungun.ledger.v1";
    private const int LedgerCost = 5;
    // 원본 주점 청부(청부 표 +0x78 종류, +0x7A 값)에 맞춘다: 「상승」 20, 「크게 상승」 50.
    // 문명은 489 「상인들의 논쟁 해결」(문명 크게 상승), 위조는 558 「장부 위조」(금 300, 악명 크게 상승)와 같다.
    private const int LedgerTitleFame = 2, LedgerGold = 100, LedgerForgeGold = 200, LedgerCivilFame = 50,
        LedgerInfamy = 50;
    private const ushort LedgerMerchant = 5021; // 상인
    private int ledgerMenu, ledgerSettleMenu;
    private bool ledgerPending, ledgerSettlePending;
    private byte? ledgerChoice; // 고르기 창에서 고른 것(0 은 그만둠)
    private UiScene? ledgerScene;

    private void RegisterLedgerAudit()
    {
        ledgerMenu = AddMenu(MenuSurface.Market, "장부 대조", () => {
            ledgerPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
        ledgerSettleMenu = AddMenu(MenuSurface.Market, "장부 정산", () => {
            ledgerSettlePending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
    }

    private LedgerCase? LoadLedger() => World.SaveData.Get<LedgerCase>(LedgerSaveKey);

    private bool IsThisMonth(LedgerCase ledger) =>
        World.Date is { } date && ledger.Year == date.Year && ledger.Month == date.Month;

    internal ushort? ProtagonistCity() =>
        World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId;

    private bool CanSettleLedger(LedgerCase? ledger) =>
        ledger is { Choice: 1, Settled: false } && !IsThisMonth(ledger) && !IsCityNight() &&
        ProtagonistCity() == ledger.City;

    private void RefreshLedgerMenus()
    {
        if (ledgerMenu == 0)
            return;

        var ledger = LoadLedger();
        SetMenuHidden(ledgerMenu, !IsCityNight() || (ledger is not null && IsThisMonth(ledger)));
        SetMenuHidden(ledgerSettleMenu, !CanSettleLedger(ledger));
    }

    private void RunLedgerAudit()
    {
        if (ledgerChoice is { } picked)
        {
            ledgerChoice = null;
            ledgerScene?.Dispose();
            ledgerScene = null;
            Guard("장부 대조", () => FinishLedger(picked));

            return;
        }

        if (ledgerSettlePending)
        {
            ledgerSettlePending = false;
            Guard("장부 정산", SettleLedger);
            return;
        }

        if (!ledgerPending)
            return;

        ledgerPending = false;
        Guard("장부 대조", () =>
        {
            if (!IsCityNight() || LoadLedger() is { } done && IsThisMonth(done) ||
                World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            if (World.Officer(self.Id).ActionPoints < LedgerCost)
            {
                World.Notify("행동력이 모자라 장부를 대조할 수 없습니다.");
                return;
            }

            // 해설을 알림으로 띄우면 뒤이은 고르기 창과 입력을 서로 막아 멈춘다(12-06). 주인공의 혼잣말로 보여 준다.
            TalkLines.Show((self.Id, "짐꾼의 인도 기록에는 비단 아홉 필인데, 상인의 외상 장부에는 열 필이라……."),
                (LedgerMerchant, "한 필 값은 이미 받았소. 장부를 이대로 맞춰 주면 그 몫은 그대 것이오."));
            OpenLedgerPicker();
        });
    }

    private void OpenLedgerPicker()
    {
        ledgerScene?.Dispose();
        ledgerScene = new UiScene();
        var menu = ledgerScene.Create("LedgerAudit");

        void Pick(byte choice)
        {
            if (ledgerChoice is not null)
                return;
            ledgerChoice = choice;
            World.RequestPlayerReady();
        }

        menu.Selected = index =>
        {
            if (index is not (0 or 1))
                return;
            Pick((byte)(index + 1));
            menu.Close();
        };

        menu.Closing = (accepted, index) => Pick(accepted && index is 0 or 1 ? (byte)(index + 1) : (byte)0);
        menu.Show(DialogKind.List, "장부를 어떻게 하겠습니까",
            [
                new UiRow(0, "사실대로 기록한다",
                    $"위명 명성 +{LedgerTitleFame} · 금 +{LedgerGold} · 문명 +{LedgerCivilFame}. 다음 낮 시장에서 장부로 정산할 수 있다."),
                new UiRow(1, "장부를 위조한다",
                    $"위명 명성 +{LedgerTitleFame} · 금 +{LedgerGold + LedgerForgeGold} · 문명 +{LedgerCivilFame} · 악명 +{LedgerInfamy}. 이 장부로는 차액을 돌려받을 수 없다.")
            ],
            caption: $"행동력 {LedgerCost}");
    }

    private void FinishLedger(byte choice)
    {
        if (choice == 0 || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self ||
            ProtagonistCity() is not { } city ||
            World.Date is not { } date || LoadLedger() is { } done && IsThisMonth(done))
            return;

        var me = World.Officer(self.Id);
        if (me.ActionPoints < LedgerCost)
        {
            World.Notify("행동력이 모자라 장부를 대조할 수 없습니다.");
            return;
        }

        bool forged = choice == 2;
        int gold = LedgerGold + (forged ? LedgerForgeGold : 0);
        me.ActionPoints -= LedgerCost;
        me.Gold = Math.Min(OfficerGoldCap, me.Gold + gold);
        me.CivilFame += LedgerCivilFame;
        if (forged)
            me.Infamy += LedgerInfamy;
        AddTitleFame(me.Id, LedgerTitleFame);
        World.SaveData.Set(LedgerSaveKey, new LedgerCase(date.Year, date.Month, city, choice));
        RefreshLedgerMenus();
        AddDeed(forged ? "거래 장부를 열 필로 위조했다" : "거래 장부를 인도 기록대로 아홉 필로 적었다");

        if (forged)
        {
            TalkLines.Show((LedgerMerchant, "말이 통하는 분이로군. 약속한 몫이오."));
            World.Notify($"장부를 열 필로 맞췄습니다.\n위명 명성 +{LedgerTitleFame} · 금 +{gold} · 문명 +{LedgerCivilFame} · 악명 +{LedgerInfamy}");
        }
        else
        {
            TalkLines.Show((LedgerMerchant, "……고지식한 분이시구려."));
            World.Notify($"인도 기록대로 아홉 필을 적어 증거로 남겼습니다.\n위명 명성 +{LedgerTitleFame} · 금 +{gold} · 문명 +{LedgerCivilFame}");
        }
    }

    // 기획서는 정산의 보상을 정하지 않았다. 한 필 값을 돌려주게 하고 사건을 닫는다.
    private void SettleLedger()
    {
        var ledger = LoadLedger();
        if (!CanSettleLedger(ledger))
            return;

        TalkLines.Show((LedgerMerchant, "아홉 필이라 적힌 장부를 내미시니 할 말이 없소. 한 필 값은 돌려주겠소."));
        World.SaveData.Set(LedgerSaveKey, ledger! with { Settled = true });
        RefreshLedgerMenus();
        AddDeed("장부를 근거로 상인에게 한 필 값을 돌려주게 했다");
        World.Notify("장부를 근거로 한 필 값을 돌려받게 했습니다.");
    }
}
