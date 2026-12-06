using S8.Scripting;

namespace S8.Titles;

// 「약속 주연」(docs/design/Wind_Travel_Night_Facilities.md): 낮 교류 「약속 → 주연」으로 잡고 그달 밤 그 도시 주점에서
// 주인공이 지닌 명품 술 한 점을 골라 함께 마신다. 약속은 약속 대결과 같은 한 건(DuelPromise, Kind = Feast)을 쓴다.
// 술은 명품 종류 23(번호 199~218, 의적주·두강주·침제 등)이다. 마신 술은 주인 없음으로 돌린다(12-06 사용자 결정).
// 술이 없으면 필요한 물품을 알리고 약속은 그대로 둔다(같은 밤 다시 올 수 있다). 부재·취소도 약속과 소지품을 지킨다.
public sealed partial class TitleMod
{
    private const int FeastCost = 10, FeastIntimacyGain = 2;
    private static readonly HashSet<ushort> WineKinds = [23];
    private int tavernFeastMenu;
    private bool tavernFeastPending;
    private ushort? feastWinePick; // 고르기 창에서 고른 술 번호(0 은 그만둠)
    private List<OwnedItem> feastWines = [];
    private UiScene? feastScene;

    private void RegisterFeastPromise()
    {
        tavernFeastMenu = AddMenu(MenuSurface.Tavern, "약속 주연", () => { tavernFeastPending = true; World.RequestPlayerReady(); },
            templateId: 0, insertAfter: 0);
    }

    // 술 흥미와 관계없이 받아들인다(기획서: 술에 흥미가 없는 장수도 수락할 수 있다).
    private void BookFeastPromise(ushort me, ushort rival, GameDate date, ushort city)
    {
        TalkLines.Show((me, Line(me, rival, ("오늘 밤 주점에서 나와 한잔하겠나?", "오늘 밤 주점에서 한잔하지 않겠소?", "오늘 밤 주점에서 한잔 올려도 되겠습니까?"))),
            (rival, Line(rival, me, ("좋네. 밤에 주점으로 오게.", "좋소. 밤에 주점에서 봅시다.", "좋습니다. 밤에 주점에서 뵙겠습니다."))));
        SaveDuelPromise(new DuelPromise(date.Year, date.Month, city, rival, DuelKind.Feast));
        RefreshExchangePromiseButton();
    }

    private void RefreshTavernFeastMenu()
    {
        if (tavernFeastMenu == 0)
            return;
        bool shown = IsCityNight() && LoadDuelPromise() is { Done: false, Kind: DuelKind.Feast } promise && ProtagonistCity() == promise.City;
        SetMenuHidden(tavernFeastMenu, !shown);
    }

    private void RunTavernFeast()
    {
        if (feastWinePick is { } picked)
        {
            feastWinePick = null;
            feastScene?.Dispose();
            feastScene = null;
            Guard("약속 주연", () => FinishFeast(picked));
            return;
        }
        if (!tavernFeastPending)
            return;
        tavernFeastPending = false;
        Guard("약속 주연", () =>
        {
            if (!FeastReady(out var promise, out var me))
                return;
            feastWines = [.. OfficerItems.List(me.Id).Where(item => WineKinds.Contains(item.Kind))];
            if (feastWines.Count == 0)
            {
                World.Notify("주연에 쓸 명품 술이 없습니다.\n의적주·두강주 같은 명품 술을 지니고 다시 오십시오.\n약속은 그대로 두었습니다.");
                return;
            }
            OpenFeastWinePicker(OfficerName(World.Officer(promise.Officer)));
        });
    }

    // 밤 · 약속한 도시 · 상대가 그 도시에 있음 · 행동력. 상대가 없으면 알리고 약속은 그대로 둔다.
    private bool FeastReady(out DuelPromise promise, out Officer me)
    {
        promise = null!;
        me = default;
        if (!IsCityNight() || LoadDuelPromise() is not { Done: false, Kind: DuelKind.Feast } found || ProtagonistCity() != found.City ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return false;
        promise = found;
        me = World.Officer(self.Id);
        string name = OfficerName(World.Officer(found.Officer));
        if (World.TryGetOfficer(found.Officer)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId != found.City)
        {
            World.Notify($"{name}이(가) 주점에 나오지 않았습니다.\n약속은 그대로 두었습니다.");
            return false;
        }
        if (me.ActionPoints < FeastCost)
        {
            World.Notify("행동력이 모자라 주연을 열 수 없습니다.");
            return false;
        }
        return true;
    }

    private void OpenFeastWinePicker(string name)
    {
        feastScene?.Dispose();
        feastScene = new UiScene();
        var menu = feastScene.Create("FeastWine");
        var wines = feastWines;
        void Pick(ushort id)
        {
            if (feastWinePick is not null)
                return;
            feastWinePick = id;
            World.RequestPlayerReady();
        }
        menu.Selected = index =>
        {
            if (index < 0 || index >= wines.Count)
                return;
            Pick(wines[index].Id);
            menu.Close();
        };
        menu.Closing = (accepted, index) => Pick(accepted && index >= 0 && index < wines.Count ? wines[index].Id : (ushort)0);
        menu.Show(DialogKind.List, $"{name}와(과) 마실 술",
            [.. wines.Select((wine, index) => new UiRow(index, wine.Name, $"함께 마시면 술은 없어집니다 · {name}와(과) 친밀 +{FeastIntimacyGain}"))],
            caption: $"행동력 {FeastCost}");
    }

    private void FinishFeast(ushort wineId)
    {
        if (wineId == 0 || !FeastReady(out var promise, out var me))
            return;
        var wine = feastWines.FirstOrDefault(item => item.Id == wineId);
        if (wine.Id == 0 || !OfficerItems.Release(wineId, me.Id))
        {
            World.Notify("그 술은 이미 지니고 있지 않습니다.");
            return;
        }
        ushort rival = promise.Officer;
        var opponent = World.Officer(rival);
        me.ActionPoints -= FeastCost;
        me.SetIntimacy(opponent, me.Intimacy(opponent) + FeastIntimacyGain);
        SaveDuelPromise(promise with { Done = true });
        RefreshTavernFeastMenu();
        TalkLines.Show(
            (rival, Line(rival, me.Id, ("왔는가. 기다리고 있었네.", "왔구려. 기다리고 있었소.", "오셨습니까. 기다리고 있었습니다."))),
            (me.Id, Line(me.Id, rival, ($"오늘은 {wine.Name}을(를) 가져왔네. 한잔 받게.", $"오늘은 {wine.Name}을(를) 가져왔소. 한잔 받으시오.", $"오늘은 {wine.Name}을(를) 가져왔습니다. 한잔 받으십시오."))),
            (rival, Line(rival, me.Id, ("좋은 술이로군. 덕분에 즐거운 밤이네.", "좋은 술이구려. 덕분에 즐거운 밤이오.", "좋은 술입니다. 덕분에 즐거운 밤입니다."))));
        World.Notify($"{OfficerName(opponent)}와(과) {wine.Name}을(를) 나눴습니다.\n친밀 +{FeastIntimacyGain}");
    }
}
