using S8.Scripting;

namespace S8.Titles;

// 「함께 독서」 약속(docs/design/Wind_Travel_Night_Facilities.md): 낮 교류 「약속 → 책 읽기」에서 주인공이나 상대가 지닌
// 서적(명품 종류 12~19 병서·정서·사서·경서·논문·의서·기서·지도) 가운데 능력을 올리는 것 하나를 일람표에서 고른다.
// 그달 밤 그 도시 사당 「함께 독서」에서 이행하면 두 사람 모두 그 서적이 올리는 능력의 경험치를 얻는다.
// 양은 서적 수치에 비례해 100 + 수치×25(12-06 사용자 지시: 단련보다 좋게. 원본 단련은 능력치×1.15 안팎).
// 서적은 소모하지 않는다. 행동력 10, 친밀 +10(약속 대결과 같음). 상대의 서적 흥미는 보지 않는다(12-06 사용자 확인).
public sealed partial class TitleMod
{
    private const int ReadingCost = 10, ReadingIntimacyGain = 10, ReadingBaseExperience = 100,
        ReadingExperiencePerPoint = 25;
    private static readonly string[] AbilityNames = ["", "통솔", "무력", "지력", "정치", "매력"];
    private int shrineReadingMenu;
    private bool shrineReadingPending;
    private ushort? readingBookPending;
    private UiScene? readingBookScene;

    private void RegisterReadingPromise()
    {
        shrineReadingMenu = AddMenu(MenuSurface.Shrine, "함께 독서", () => {
            shrineReadingPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
    }

    private void RefreshShrineReadingMenu()
    {
        if (shrineReadingMenu == 0)
            return;
        bool shown = PromiseHereTonight() is { Kind: DuelKind.Reading };
        SetMenuHidden(shrineReadingMenu, !shown);
    }

    private static bool IsBook(OwnedItem item) =>
        item.Kind is >= 12 and <= 19 && item.Ability is >= 1 and <= 5 && item.Amount > 0;
    private static int ReadingExperience(OwnedItem book) =>
        ReadingBaseExperience + book.Amount * ReadingExperiencePerPoint;
    private static string BookEffect(OwnedItem book) => $"{AbilityNames[book.Ability]} +{book.Amount}";

    // 두 사람이 지닌 서적(주인공 것 먼저). 같은 번호는 한 번만.
    private static List<(OwnedItem Book, ushort Owner)> SharedBooks(ushort me, ushort rival) =>
        [.. OfficerItems.List(me).Where(IsBook).Select(book => (book, me))
            .Concat(OfficerItems.List(rival).Where(IsBook).Select(book => (book, rival)))
            .DistinctBy(entry => entry.Item1.Id)];

    // 낮 교류(PlayerReady 안): 서적 일람표를 띄운다. 고르면 다시 청한 PlayerReady 에서 약속을 잡는다.
    private void OpenReadingBookPicker(ushort rival)
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        var books = SharedBooks(self.Id, rival);
        if (books.Count == 0)
        {
            World.Notify($"{OfficerName(World.Officer(self.Id))}도 {OfficerName(World.Officer(rival))}도 능력을 올리는 서적이 없습니다.\n병서·사서 같은 서적을 지니면 함께 읽을 수 있습니다.");
            return;
        }

        readingBookScene?.Dispose();
        readingBookScene = new UiScene();
        var menu = readingBookScene.Create("ReadingBook");

        void Pick(int index)
        {
            if (readingBookPending is not null || index < 0 || index >= books.Count)
                return;

            readingBookPending = books[index].Book.Id;
            exchangeRival = rival;
            World.RequestPlayerReady();
        }

        menu.Selected = index =>
        {
            Pick(index);
            if (readingBookPending is not null)
                menu.Close();
        };

        menu.Closing = (accepted, index) =>
        {
            if (accepted)
                Pick(index);
        };

        menu.Show(DialogKind.List, "함께 읽을 서적",
            [.. books.Select((entry, row) => new UiRow(row, entry.Book.Name,
                $"{BookEffect(entry.Book)} · {OfficerName(World.Officer(entry.Owner))} 소유 · 두 사람 모두 {AbilityNames[entry.Book.Ability]} 경험 +{ReadingExperience(entry.Book)}"))],
            caption: "어느 서적을 함께 읽겠습니까?");
    }

    // PlayerReady(교류 화면): 고른 서적으로 약속을 잡는다.
    private bool TryBookReadingPromise()
    {
        if (readingBookPending is not { } bookId)
            return false;

        readingBookPending = null;
        readingBookScene?.Dispose();
        readingBookScene = null;
        Guard("책 읽기 약속", () =>
        {
            ushort rival = exchangeRival;
            if (World.Date is not { } date || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self ||
                AffiliationOf(rival)?.CityId is not { } city || LoadDuelPromise() is not null)
                return;
            if (SharedBooks(self.Id, rival)
                .FirstOrDefault(entry => entry.Book.Id == bookId) is not { Book.Id: > 0 } entry)
                return;
            if (World.AskConfirm(
                $"이번 달 밤 · {CityName(city)} · 사당\n{OfficerName(World.Officer(rival))}와(과) 「{entry.Book.Name}」({BookEffect(entry.Book)})을(를) 함께 읽기로 약속하겠습니까?") != true)
                return;

            TalkLines.Show(
                (self.Id, Line(self.Id, rival,
                    ($"오늘 밤 사당에서 『{entry.Book.Name}』을(를) 함께 읽어 보겠나?",
                        $"오늘 밤 사당에서 『{entry.Book.Name}』을(를) 함께 읽지 않겠소?",
                        $"오늘 밤 사당에서 『{entry.Book.Name}』을(를) 함께 읽어도 되겠습니까?"))),
                (rival, Line(rival, self.Id,
                    ("좋네. 밤에 보세.", "좋소. 밤에 봅시다.", "좋습니다. 밤에 뵙겠습니다."))));
            SaveDuelPromise(new DuelPromise(date.Year, date.Month, city, rival, DuelKind.Reading, Item: bookId));
            RefreshExchangePromiseButton();
        });

        return true;
    }

    // 밤 · 약속한 도시 사당 「함께 독서」(12-06 사용자 지시: 자택·여관이 아니라 사당 야간 명령).
    private void RunShrineReading()
    {
        if (!shrineReadingPending)
            return;
        shrineReadingPending = false;
        Guard("함께 독서", () =>
        {
            if (PromiseHereTonight() is not { Kind: DuelKind.Reading } promise ||
                World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            ushort rival = promise.Officer;
            string name = OfficerName(World.Officer(rival));
            if (AffiliationOf(rival)?.CityId != promise.City)
            {
                World.Notify($"{name}이(가) 오지 않았습니다.\n약속은 그대로 두었습니다.");
                return;
            }

            if (SharedBooks(self.Id, rival)
                .FirstOrDefault(entry => entry.Book.Id == promise.Item) is not { Book.Id: > 0 } entry)
            {
                World.Notify("약속한 서적을 두 사람 모두 지니고 있지 않습니다.\n약속은 그대로 두었습니다.");
                return;
            }

            var me = World.Officer(self.Id);
            if (me.ActionPoints < ReadingCost)
            {
                World.Notify("행동력이 모자라 책을 읽을 수 없습니다.");
                return;
            }

            var book = entry.Book;
            int experience = ReadingExperience(book);
            var opponent = World.Officer(rival);
            me.ActionPoints -= ReadingCost;
            me.SetIntimacy(opponent, me.Intimacy(opponent) + ReadingIntimacyGain);
            SageGrowth.AddExperience(self.Id, book.Ability, experience);
            SageGrowth.AddExperience(rival, book.Ability, experience);
            SaveDuelPromise(promise with { Done = true });
            RefreshShrineReadingMenu();
            TalkLines.Show(
                (rival, Line(rival, self.Id,
                    ("왔는가. 등불을 밝혀 두었네.", "오셨구려. 등불을 밝혀 두었소.",
                        "오셨습니까. 등불을 밝혀 두었습니다."))),
                (self.Id, Line(self.Id, rival,
                    ($"그럼 『{book.Name}』을(를) 펼쳐 보세.", $"그럼 『{book.Name}』을(를) 펼쳐 봅시다.",
                        $"그럼 『{book.Name}』을(를) 펼쳐 보시지요."))),
                (rival, Line(rival, self.Id,
                    ("이 대목은 자네라면 어찌 읽겠나?", "이 대목은 어찌 읽으시오?", "이 대목은 어찌 읽으셨습니까?"))),
                (self.Id, Line(self.Id, rival,
                    ("나는 이리 보았네. 자네 생각을 들으니 뜻이 더 깊어지는군.",
                        "나는 이리 보았소. 그대 생각을 들으니 뜻이 더 깊어지는구려.",
                        "저는 이리 보았습니다. 말씀을 들으니 뜻이 더 깊어집니다."))));
            AddDeed($"{name}와(과) 『{book.Name}』을(를) 함께 읽었다", rival);
            World.Notify($"{name}와(과) 『{book.Name}』을(를) 함께 읽었습니다.\n두 사람 {AbilityNames[book.Ability]} 경험 +{experience} · 친밀 +{ReadingIntimacyGain}");
        });
    }
}
