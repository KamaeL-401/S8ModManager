using S8.Scripting;

namespace S8.Titles;

// Feast 는 대결이 아니라 약속 주연(TitleFeastPromise.cs), Reading 은 함께 독서(TitleReadingPromise.cs)다. 같은 약속 한 건을 쓴다.
public enum DuelKind : byte { Debate, Duel, Feast, Reading }

// 주인공의 대결 약속 한 건. 낮 교류 「약속」으로 잡고 그달 밤 그 도시 주점 「약속 대결」에서 이행한다.
// 저장 칸: 년월·도시·상대·목적·이행 여부(Done). 이행한 약속은 다시 실행할 수 없다.
public sealed record DuelPromise(ushort Year, byte Month, ushort City, ushort Officer, DuelKind Kind, bool Done = false,
    ushort Item = 0, ushort Hero = 0, Guid Completion = default, bool CityFromRival = false); // Item: 책 읽기 서적 번호

// 낮 교류 「약속」 → 대련·설전 고르기 → 원본 판정으로 수락·거절 → 밤 주점 「약속 대결」.
// 각본은 docs/design/Wind_Promise_Duel_Script.md. 원본 낮 대련·토론과 달리 이기면 금, 명성 덤, 위명 명성을 얻는다.
public sealed partial class TitleMod
{
    private const string DuelPromiseSaveKey = "s8.pungun.duel-promise.v3";
    // 이기면 금 300, 무명(대련)·문명(설전) 20, 위명 명성 10. 원본 대련·토론 보상은 주지 않는다(12-06 사용자 결정).
    private const int PromiseWinGold = 300, PromiseWinFameBonus = 20, PromiseWinTitleFame = 10;
    // 장수 소지금 화면 상한. 넘기면 다섯 자리만 보여 99999+100 이 00099 로 보였다(12-06 시험).
    private const int OfficerGoldCap = 99999;
    // 약속 대결을 마치면 승패와 상관없이 친밀을 원본 기증만큼 올린다(12-06 시험: 무구 기증 한 번에 31 → 41).
    // 친밀은 두 장수가 한 칸을 같이 쓴다.
    private const int PromiseIntimacyGain = 10;
    private int tavernDuelMenu;
    private bool tavernDuelPending;
    private ushort exchangeRival;
    private DuelKind? exchangeKindPending;
    private UiScene? exchangeKindScene;

    private void RegisterDuelPromise()
    {
        tavernDuelMenu = AddMenu(MenuSurface.Tavern, "약속 대결", OpenTavernDuel, templateId: 0, insertAfter: 0);
        ExchangeCommand.SetPictures([.. Enumerable.Range(0, 6)
            .Select(state => textures.Read(Asset($"exchange-promise-{state}.g1t")))]);
        ExchangeCommand.SetEnabled(true);
    }

    // 약속은 달에 한 번, 한 명에게만 잡는다. 이번 달 약속이 있으면(이행했든 아니든) 「약속」 단추를 끈다.
    // 약속은 낮 교류에서만 맺는다. 밤에는 끈다(12-12).
    private void RefreshExchangePromiseButton() =>
        ExchangeCommand.SetBlocked(LoadDuelPromise() is not null || IsCityNight());
    private void RefreshExchangePromiseOnSession(ulong _) => RefreshExchangePromiseButton();
    private void RefreshExchangePromiseOnMonth(MonthChangedInfo _) => RefreshExchangePromiseButton();

    // PlayerReady(교류 화면). 「약속」을 누르면 종목 창을 띄우고, 고른 뒤 다시 청한 PlayerReady 에서 약속을 잡는다.
    private void RunExchangePromise()
    {
        if (World.PlayerReadyPlace != PlayerReadyPlace.Exchange)
            return;

        if (exchangeReadyClaimed) // 즉석 주연(TitlePresentFeast.cs)이 받은 신호다
        {
            exchangeReadyClaimed = false;
            return;
        }

        if (!IsCityNight() && TryBookReadingPromise())
            return;

        // 단추가 꺼져 있어 오지 않아야 하지만, 밤이거나 이번 달 약속이 있으면 어떤 경로로도 다시 잡지 않는다.
        if (LoadDuelPromise() is not null || IsCityNight())
        {
            exchangeKindPending = null;
            RefreshExchangePromiseButton();
            return;
        }

        if (exchangeKindPending is { } kind)
        {
            exchangeKindPending = null;
            exchangeKindScene?.Dispose();
            exchangeKindScene = null;
            Guard("교류 약속", () => BookDuelPromise(exchangeRival, kind));

            return;
        }

        exchangeRival = ExchangeCommand.Rival;
        if (exchangeRival == 0)
            return;

        exchangeKindScene?.Dispose();
        exchangeKindScene = new UiScene();
        var menu = exchangeKindScene.Create("PromiseKind");
        DuelKind[] kinds = [DuelKind.Duel, DuelKind.Debate, DuelKind.Feast, DuelKind.Reading];

        void Pick(int index)
        {
            if (exchangeKindPending is not null || index is not (0 or 1 or 2 or 3))
                return;
            exchangeKindPending = kinds[index];
            World.RequestPlayerReady();
        }

        menu.Selected = index =>
        {
            Pick(index);
            if (exchangeKindPending is not null)
                menu.Close();
        };

        menu.Closing = (accepted, index) =>
        {
            if (accepted)
                Pick(index);
        };

        menu.Show(DialogKind.List, "약속",
            [new UiRow(0, "대련 약속을 한다", "오늘 밤 주점에서 무예로 겨룹니다"),
             new UiRow(1, "설전 약속을 한다", "오늘 밤 주점에서 말로 겨룹니다"),
             new UiRow(2, "주연 약속을 한다", "오늘 밤 주점에서 지참한 명품 술을 함께 마십니다"),
             new UiRow(3, "독서 약속을 한다", "오늘 밤 사당에서 지닌 서적을 함께 읽고 경험을 쌓습니다")],
            caption: "무엇을 약속하시겠습니까?");
    }

    private static string DuelName(DuelKind kind) =>
        kind switch { DuelKind.Debate => "설전", DuelKind.Feast => "주연", DuelKind.Reading => "책 읽기", _ => "대련" };

    // 이번 달 약속만 돌려준다. 달이 바뀌면 불이익 없이 만료된다.
    private DuelPromise? LoadDuelPromise()
    {
        var promise = World.SaveData.Get<DuelPromise>(DuelPromiseSaveKey);
        return promise is not null && World.Date is { } date && promise.Year == date.Year && promise.Month == date.Month
            ? promise
            : null;
    }

    private void SaveDuelPromise(DuelPromise promise)
    {
        if (promise.Done && World.Protagonist?.GetComponent<OfficerComponent>() is { } hero)
            promise = promise with { Hero = hero.Id, Completion = Guid.NewGuid() };
        World.SaveData.Set(DuelPromiseSaveKey, promise with { CityFromRival = true });
    }

    // 외출 중에는 소속 도시 대신 실제로 밤을 맞은 도시를 쓴다(외출 모듈의 location).
    private DuelPromise? PromiseHereTonight()
    {
        if (!IsCityNight() || LoadDuelPromise() is not { Done: false } promise)
            return null;

        // 이전 판은 주인공의 소속 도시를 저장했다. 새 약속은 확인창에 표시한 도시로 고정한다.
        if (!promise.CityFromRival && AffiliationOf(promise.Officer)?.CityId is { } rivalCity)
            promise = promise with { City = rivalCity };
        nint root = ReadPointer(GameCode.ModuleBase + GameRootPointer);
        nint away = root == 0 ? 0 : ReadPointer(root + 0xF0);
        ushort? here = away == 0 ? ProtagonistCity() : GameCode.Read(away + 8, 1)[0];

        return here == promise.City ? promise : null;
    }

    // 주점 메뉴는 밤에, 이 도시에 이번 달 미이행 약속이 있을 때만 보인다.
    private void RefreshTavernDuelMenu()
    {
        if (tavernDuelMenu == 0)
            return;
        bool shown = PromiseHereTonight() is { Kind: DuelKind.Duel or DuelKind.Debate };
        SetMenuHidden(tavernDuelMenu, !shown);
    }

    // 게임 작업 안(교류 「약속」 눌림)에서 부른다. 종목은 이미 골랐다. 제안 → 원본 판정 → 수락·거절 대사 → 저장.
    // 이번 달 약속이 이미 있으면 부르지 않는다(RunExchangePromise 가 막는다).
    private void BookDuelPromise(ushort rival, DuelKind kind)
    {
        if (World.Date is not { } date || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        string name = OfficerName(World.Officer(rival));
        if (LoadDuelPromise() is not null)
            return; // 달에 한 번. 교체도 없다.

        if (kind == DuelKind.Reading)
        {
            OpenReadingBookPicker(rival); // 서적을 고른 뒤 확인을 묻는다
            return;
        }

        if (AffiliationOf(rival)?.CityId is not { } city ||
            World.AskConfirm(
                $"이번 달 밤 · {CityName(city)} · 주점\n{name}와(과) {DuelName(kind)}을 약속하겠습니까?") != true)
            return;

        if (kind == DuelKind.Feast)
        {
            BookFeastPromise(self.Id, rival, date, city);
            return;
        }

        bool debate = kind == DuelKind.Debate;
        string proposal = Line(self.Id, rival, debate
            ? ("오늘 밤 주점에서 나와 논쟁을 한번 해 보겠나?", "오늘 밤 주점에서 논쟁을 한번 해 보지 않겠소?",
                "오늘 밤 주점에서 논쟁을 한번 청해도 되겠습니까?")
            : ("오늘 밤 주점에서 나와 한번 겨뤄 보겠나?", "오늘 밤 주점에서 한번 겨뤄 보지 않겠소?",
                "오늘 밤 주점에서 한 수 청해도 되겠습니까?"));
        // 원본 대련·토론 판정으로 지금 거절할 상대면 약속도 잡히지 않는다. 제안과 답은 한 대화로 띄운다.
        if (!Practice.WouldAccept(rival, debate))
        {
            TalkLines.Show((self.Id, proposal),
                (rival, Line(rival, self.Id,
                    ("미안하지만 이번에는 사양하겠네.", "미안하지만 이번에는 사양하겠소.",
                        "송구하지만 이번에는 사양하겠습니다."))));
            return;
        }

        TalkLines.Show((self.Id, proposal),
            (rival, Line(rival, self.Id,
                ("좋네. 밤에 주점으로 오게.", "좋소. 밤에 주점에서 봅시다.", "좋습니다. 밤에 주점에서 뵙겠습니다."))));
        SaveDuelPromise(new DuelPromise(date.Year, date.Month, city, rival, kind));
        RefreshExchangePromiseButton();
    }

    private void OpenTavernDuel()
    {
        tavernDuelPending = true;
        World.RequestPlayerReady();
    }

    // PlayerReady(게임 작업 안). 실행 직전에 시간대·상대의 소재·필요한 행동력을 다시 확인하고 약속한 종목을 시작한다.
    private void RunTavernDuel()
    {
        if (!tavernDuelPending)
            return;
        tavernDuelPending = false;
        Guard("약속 대결", () =>
        {
            if (PromiseHereTonight() is not { Kind: DuelKind.Duel or DuelKind.Debate } promise ||
                World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            string name = OfficerName(World.Officer(promise.Officer));
            if (AffiliationOf(promise.Officer)?.CityId != promise.City)
            {
                World.Notify($"{name}이(가) 주점에 나오지 않았습니다.\n약속은 그대로 두었습니다.");
                return;
            }

            StartPromisedDuel(promise, World.Officer(self.Id), name);
        });
    }

    // 원본 교류 대련·토론(0x1856A00)으로 약속한 종목을 시작하고 원래 승부 결과를 따른다. 보상과 비용은 실제 이행 때만.
    // 원본이 승부 전에 거절하며 깎은 행동력은 되돌린다. 이행한 약속은 같은 밤에 다시 실행할 수 없다.
    private void StartPromisedDuel(DuelPromise promise, Officer me, string name)
    {
        bool debate = promise.Kind == DuelKind.Debate;
        int cost = Practice.Cost(promise.Officer, debate), before = me.ActionPoints;
        if (cost > before)
        {
            World.Notify("행동력이 모자라 대결할 수 없습니다.");
            return;
        }

        ushort rival = promise.Officer;
        TalkLines.Show(
            (rival, Line(rival, me.Id,
                ("왔는가. 기다리고 있었네.", "왔구려. 기다리고 있었소.", "오셨습니까. 기다리고 있었습니다."))),
            (me.Id, Line(me.Id, rival, ("그럼 시작해 보세.", "그럼 시작합시다.", "그럼 시작하시지요."))));

        // 원본 대사·보상·행동력 차감 없이 승부 장면만(조용한 대결). 원본이 주는 명성도 되돌린다.
        var opponent = World.Officer(rival);
        var fame = (me.MartialFame, me.CivilFame, opponent.MartialFame, opponent.CivilFame);
        var result = Practice.Start(rival, debate, quiet: true);
        (me.MartialFame, me.CivilFame, opponent.MartialFame, opponent.CivilFame) = fame;

        if (result == PracticeResult.Failed)
        {
            World.Notify($"{DuelName(promise.Kind)}을 시작하지 못했습니다.");
            return;
        }

        if (result == PracticeResult.Refused)
        {
            me.ActionPoints = before;
            return;
        }

        me.ActionPoints = Math.Max(0, before - cost);
        SaveDuelPromise(promise with { Done = true });
        RefreshTavernDuelMenu();
        me.SetIntimacy(opponent, me.Intimacy(opponent) + PromiseIntimacyGain);

        if (result != PracticeResult.Won)
        {
            TalkLines.Show((rival,
                Line(rival, me.Id,
                    ("아직은 내가 한 수 위로군.", "이번에는 내가 이겼소.", "송구하지만 이번에는 제가 이겼습니다."))));
            return;
        }

        me.Gold = Math.Min(OfficerGoldCap, me.Gold + PromiseWinGold);
        if (debate)
            me.CivilFame += PromiseWinFameBonus;
        else
            me.MartialFame += PromiseWinFameBonus;
        AddTitleFame(me.Id, PromiseWinTitleFame);
        TalkLines.Show((rival,
            Line(rival, me.Id,
                ("내가 졌네. 제법이군.", "내가 졌소. 대단하구려.", "제가 졌습니다. 과연 대단하십니다."))));
        AddDeed($"약속한 {DuelName(promise.Kind)}에서 {name}을(를) 이겼다", rival);
        World.Notify($"약속 대결 승리\n금 +{PromiseWinGold} · {(debate ? "문명" : "무명")} +{PromiseWinFameBonus} · 위명 명성 +{PromiseWinTitleFame}");
    }

    // 원본 대사 분기와 같은 기준(0x1799DD0)으로 하대·대등·공대 문장을 고른다.
    private static string Line(ushort speaker, ushort listener, (string Down, string Level, string Up) lines) =>
        ExchangeCommand.Speech(speaker, listener) switch
        {
            SpeechLevel.Down => lines.Down,
            SpeechLevel.Up => lines.Up,
            _ => lines.Level
        };

    // 반복해서 받는 위명 명성. 이야기 명성(AwardStoryFame)과 달리 한 번만 주지 않는다.
    private void AddTitleFame(ushort officer, int points)
    {
        var save = World.SaveData;
        var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
        var current = titles.GetValueOrDefault(officer) ?? new OfficerTitle(balance.StartingPoints, null);
        titles[officer] = current with { Points = checked(current.Points + points) };
        save.Set(SaveKey, titles);
    }
}
