using System.Buffers.Binary;
using System.Text;
using S8.Scripting;

namespace S8.Titles;

// 주점 「소문 듣기」(docs/design/Wind_Travel_Night_Facilities.md): 밤 주점 주인에게 겨룰 상대·배울 사람·도움이 필요한 사람 중
// 하나를 묻는다. 단서는 사당 「기록서」에 남는다(12-06 사용자 지시: 수첩 화면 대신 사당 명령).
// - 겨룰 상대: 실제 장수(무력이나 지력이 높은 사람)의 이름과 도시(12-06 사용자 결정).
// - 배울 사람: 이번 달 머무는 「중원의 논객」 현자와 그 도시.
// - 도움이 필요한 사람: 지금 있는 의뢰로 잇는다(장부 분쟁 정산·시장 대금 분쟁·주점 청부).
// 새 단서를 기록할 때 행동력 5. 주인공당 월 2회, 같은 도시 월 1회. 이번 달 이미 들은 종류를 다시 물으면 무료로 다시 알려 준다.
public enum RumorKind : byte { Rival, Teacher, Help, Deed }
// 행적 가운데 다른 기능이 조건으로 찾는 것. 나머지 행적은 None.
public enum DeedTag : byte { None, SageDebateWon }

public sealed record RumorClue(ushort Year, byte Month, RumorKind Kind, ushort Officer, ushort City, string Text,
    ushort HeardIn = 0, DeedTag Tag = DeedTag.None); // HeardIn: 소문을 들은 도시
public sealed record RumorBook(ushort Year, byte Month, List<ushort> Cities, List<RumorClue> Clues);

public sealed partial class TitleMod
{
    private const string RumorSaveKey = "s8.pungun.rumors.v1";
    private const int RumorCost = 5, RumorMonthlyLimit = 2, RumorKeep = 30, DeedKeep = 200, RivalMinimum = 80;
    private static readonly string[] RumorKindNames = ["겨룰 상대", "배울 사람", "도움이 필요한 사람", "행적"];
    private int rumorMenu, recordBookMenu;
    private RumorKind? rumorPending;
    private UiScene? rumorScene;

    private void RegisterRumors()
    {
        rumorMenu = AddMenu(MenuSurface.Tavern, "소문 듣기", OpenRumorKinds, templateId: 0, insertAfter: 0);
        recordBookMenu = AddMenu(MenuSurface.Shrine, "기록서", OpenRecordBook, templateId: 0, insertAfter: 0);
    }

    private RumorBook LoadRumors()
    {
        var book = World.SaveData.Get<RumorBook>(RumorSaveKey) ?? new RumorBook(0, 0, [], []);
        return World.Date is { } date && (book.Year != date.Year || book.Month != date.Month)
            ? book with { Year = date.Year, Month = date.Month, Cities = [] } // 달이 바뀌면 횟수만 새로, 단서는 남긴다
            : book;
    }

    private void RefreshRumorMenu()
    {
        if (rumorMenu != 0)
            SetMenuHidden(rumorMenu, !IsCityNight());
    }

    private void OpenRumorKinds()
    {
        rumorScene?.Dispose();
        rumorScene = new UiScene();
        var menu = rumorScene.Create("RumorKind");

        void Pick(int index)
        {
            if (rumorPending is not null || index is < 0 or > 2)
                return;
            rumorPending = (RumorKind)index;
            World.RequestPlayerReady();
        }

        menu.Selected = index =>
        {
            Pick(index);
            if (rumorPending is not null)
                menu.Close();
        };

        menu.Closing = (accepted, index) =>
        {
            if (accepted)
                Pick(index);
        };

        menu.Show(DialogKind.List, "소문 듣기",
            [new UiRow(0, "겨룰 상대", "무예나 말솜씨로 이름난 사람을 묻습니다"),
             new UiRow(1, "배울 사람", "가르침을 줄 만한 현자를 묻습니다"),
             new UiRow(2, "도움이 필요한 사람", "곤란을 겪는 사람을 묻습니다")],
            caption: $"주인에게 무엇을 묻겠습니까? (새 단서는 행동력 {RumorCost} · 한 달 {RumorMonthlyLimit}번 · 같은 도시 한 번)");
    }

    // PlayerReady(밤 주점).
    private void RunRumor()
    {
        if (rumorPending is not { } kind)
            return;

        rumorPending = null;
        rumorScene?.Dispose();
        rumorScene = null;
        Guard("소문 듣기", () => HearRumor(kind));
    }

    private void HearRumor(RumorKind kind)
    {
        if (!IsCityNight() || World.Date is not { } date || ProtagonistCity() is not { } city ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        var book = LoadRumors();
        // 이번 달 이 도시에서 이미 들은 같은 종류면 무료로 다시 알려 준다.
        if (book.Clues.LastOrDefault(clue => clue.Year == date.Year && clue.Month == date.Month && clue.Kind == kind &&
            clue.HeardIn == city) is { } known)
        {
            World.Notify($"주인: \"{known.Text}\"\n(이미 들은 소문입니다. 사당 「기록서」에 적혀 있습니다.)");
            return;
        }

        if (book.Cities.Contains(city))
        {
            World.Notify("주인: \"이 도시 소문은 이번 달에 다 말씀드렸습니다.\"\n같은 도시에서는 한 달에 한 번만 소문을 들을 수 있습니다.");
            return;
        }

        if (book.Cities.Count >= RumorMonthlyLimit)
        {
            World.Notify($"이번 달에는 소문을 이미 {RumorMonthlyLimit}번 들었습니다.\n다음 달에 다시 들을 수 있습니다.");
            return;
        }

        var me = World.Officer(self.Id);
        if (me.ActionPoints < RumorCost)
        {
            World.Notify("행동력이 모자라 소문을 들을 수 없습니다.");
            return;
        }

        var clue = kind switch
        {
            RumorKind.Rival => RivalRumor(self.Id, date),
            RumorKind.Teacher => TeacherRumor(date),
            _ => HelpRumor(city, date),
        };

        if (clue is null)
        {
            World.Notify("주인: \"요즘은 그런 소문이 들리지 않습니다.\"\n(행동력은 들지 않았습니다.)");
            return;
        }

        me.ActionPoints -= RumorCost;
        var clues = TrimRecords(book.Clues.Append(clue with { HeardIn = city }));
        World.SaveData.Set(RumorSaveKey, book with { Cities = [.. book.Cities, city], Clues = clues });
        World.Notify($"주인: \"{clue.Text}\"\n사당 「기록서」에 적었습니다. (행동력 -{RumorCost})");
    }

    // 무력이나 지력이 높은 실제 장수 하나(주인공·이미 적은 사람 제외, 도시에 있는 사람).
    private RumorClue? RivalRumor(ushort me, GameDate date)
    {
        var known = LoadRumors().Clues.Where(clue => clue.Kind == RumorKind.Rival).Select(clue => clue.Officer)
            .ToHashSet();
        var candidates = new List<(Officer Officer, ushort City)>();

        for (ushort id = 1; id < 0x1450; ++id)
        {
            if (id == me || known.Contains(id) ||
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not { } at)
                continue;
            var officer = World.Officer(id);
            if (officer.Strength >= RivalMinimum || officer.Intelligence >= RivalMinimum)
                candidates.Add((officer, at));
        }

        if (candidates.Count == 0)
            return null;

        var (pick, city) = candidates[Random.Shared.Next(candidates.Count)];
        bool martial = pick.Strength >= pick.Intelligence;
        string text = martial
            ? $"{CityName(city)}의 {OfficerName(pick)}이(가) 무예가 대단하다더군요. 겨뤄 볼 만할 겁니다."
            : $"{CityName(city)}의 {OfficerName(pick)}이(가) 말솜씨로 당할 사람이 없다더군요. 겨뤄 볼 만할 겁니다.";

        return new RumorClue(date.Year, date.Month, RumorKind.Rival, pick.Id, city, text);
    }

    private RumorClue? TeacherRumor(GameDate date)
    {
        if (LoadSageVisit() is not { } visit)
            return null;

        string name = OfficerName(World.Officer(visit.Sage));
        string text = visit.Done
            ? $"{CityName(visit.City)}에 머물던 현자 {name}께서는 이미 누군가와 말을 나누셨다더군요."
            : $"{CityName(visit.City)} 주점에 현자 {name}께서 머무신답니다. 가르침을 청해 보시지요.";
        return new RumorClue(date.Year, date.Month, RumorKind.Teacher, visit.Sage, visit.City, text);
    }

    // 지금 있는 의뢰로 잇는다: 정산할 장부 → 이 도시 시장 대금 분쟁 → 주점 청부.
    private RumorClue? HelpRumor(ushort city, GameDate date)
    {
        var ledger = LoadLedger();
        string text = ledger is { Choice: 1, Settled: false }
            ? $"{CityName(ledger.City)} 시장 상인이 아직 대금을 돌려받지 못했답니다. 낮에 장부 정산해 주시지요."
            : ledger is null || !IsThisMonth(ledger)
                ? $"이 도시 시장 상인이 대금 분쟁으로 골치를 앓는답니다. 밤에 시장 「장부 대조」를 살펴 주시지요."
                : "주점 「청부」에 도움을 청하는 사람들이 와 있답니다.";
        ushort at = ledger is { Choice: 1, Settled: false } ? ledger.City : city;

        return new RumorClue(date.Year, date.Month, RumorKind.Help, 0, at, text);
    }

    // 소문은 RumorKeep 개, 행적은 DeedKeep 개까지 남긴다. 순서는 그대로 둔다.
    private static List<RumorClue> TrimRecords(IEnumerable<RumorClue> records)
    {
        var all = records.ToList();
        int deeds = all.Count(record => record.Kind == RumorKind.Deed), rumors = all.Count - deeds;
        int dropDeeds = Math.Max(0, deeds - DeedKeep), dropRumors = Math.Max(0, rumors - RumorKeep);

        return [.. all.Where(record => record.Kind == RumorKind.Deed ? dropDeeds-- <= 0 : dropRumors-- <= 0)];
    }

    // 주요 행적을 기록서에 남긴다(12-06 사용자 지시: 기록서가 모든 주요 행적을 남기도록). 날짜·도시는 지금 것.
    private void AddDeed(string text, ushort officer = 0, DeedTag tag = DeedTag.None)
    {
        if (World.Date is not { } date)
            return;

        var book = LoadRumors();
        var deed = new RumorClue(date.Year, date.Month, RumorKind.Deed, officer, ProtagonistCity() ?? 0,
            text, Tag: tag);
        World.SaveData.Set(RumorSaveKey, book with { Clues = TrimRecords(book.Clues.Append(deed)) });
    }

    private bool HasDeed(DeedTag tag) =>
        LoadRumors().Clues.Any(record => record.Kind == RumorKind.Deed && record.Tag == tag);

    private sealed record MemoryRow(ushort Year, byte Month, ushort Officer, string Text);
    private sealed record MemoryBook(MemoryRow[]? Memories);

    private Dictionary<int, string>? requestNames;

    // 한국어 의뢰 제목은 54번 묶음의 같은 번호에 있다. 앞뒤의 글자 제어 부호는 제외한다.
    internal static Dictionary<int, string> RequestNames(byte[] messages)
    {
        ReadOnlySpan<byte> data = messages;
        var names = TitleRequestTable.ToDictionary(r => (int)r.Id, r => r.Title);
        const int header = 4 + 54 * 8;
        if (data.Length < header + 8 || BinaryPrimitives.ReadInt32LittleEndian(data) <= 54) return names;

        int start = BinaryPrimitives.ReadInt32LittleEndian(data[header..]);
        int size = BinaryPrimitives.ReadInt32LittleEndian(data[(header + 4)..]);
        if (start < 0 || size < 4 || start > data.Length - size) return names;

        var block = data.Slice(start, size);
        int count = BinaryPrimitives.ReadInt32LittleEndian(block);
        if (count > (size - 4) / 4) return names;

        for (int id = 1; id < count && id <= 600; id++)
        {
            int pos = 4 + 4 * id;
            int first = BinaryPrimitives.ReadInt32LittleEndian(block[pos..]);
            int end = id + 1 == count ? size : BinaryPrimitives.ReadInt32LittleEndian(block[(pos + 4)..]);
            if (first < 0 || end > size || end <= first || end - first <= 9 || (end - first) % 2 == 0) continue;

            var cell = block[first..end];
            if (cell.StartsWith("\x07\x07\x01"u8) && cell.EndsWith("\x07\x07\x02\x05\x05\x05"u8))
                names.TryAdd(id, Encoding.Unicode.GetString(cell[3..^6]));
        }

        return names;
    }

    internal static string RecordText(string text, Func<int, string?> request, Func<int, string?> chronicle)
    {
        const string completed = "번 완료";
        if (!text.EndsWith(completed, StringComparison.Ordinal)) return text;

        bool tavern = text.StartsWith("주점 의뢰 ", StringComparison.Ordinal);
        string prefix = tavern ? "주점 의뢰 " : "연의전 ";
        if (!text.StartsWith(prefix, StringComparison.Ordinal) || text.Length <= prefix.Length + completed.Length ||
            !int.TryParse(text.AsSpan(prefix.Length, text.Length - prefix.Length - completed.Length), out int id))
            return text;

        string? title = tavern ? request(id) : chronicle(id);
        return string.IsNullOrWhiteSpace(title) ? text : $"{prefix}「{title}」 완료";
    }

    private string? RecordRequest(int id)
    {
        if (requestNames == null)
        {
            string path = Path.Combine(Context.GameDirectory, StoryMessagesFile);
            requestNames = RequestNames(File.Exists(path) ? PackedGameData.Unpack(File.ReadAllBytes(path)) : []);
        }

        return requestNames.GetValueOrDefault(id);
    }

    private string? RecordChronicle(int id)
    {
        if (id == ChronicleEvents.EventId(ChronicleEvents.Unit(BattleGroupChronicleSlot))) return GroupStory()?.Title;
        if (id == ChronicleEvents.EventId(ChronicleEvents.Unit(DawnTavernSlot))) return "퇴청 후의 주점";
        if (spouseEvents.Find(e => ChronicleEvents.EventId(e.Slot) == id) is { } spouse)
            return spouse.RecordTitle(World);

        return World.SaveData.Get<string>($"s8.pungun.record.{id}") ??
            userEvents.Find(e => ChronicleEvents.EventId(e.Slot) == id)?.Caption;
    }

    // 파벌 연대기와 개인 기억은 소문 횟수나 행적 보관 한도에 넣지 않는다.
    private void OpenRecordBook()
    {
        var clues = LoadRumors().Clues;
        var memories = World.SaveData.Get<MemoryBook>("s8.pungun-soul.world")?.Memories ?? [];
        var hero = World.Protagonist?.GetComponent<OfficerComponent>()?.Id ?? (ushort)0;
        var factions = S8.Soul.FactionRecordBook.Entries(World.SaveData.Get<byte[]>("s8.pungun-soul.marches.v1"));
        var names = memories.Select(m => m.Officer).Distinct().ToDictionary(id => id, id => OfficerName(id));
        var entries =
            clues.Select(c =>
                (Date: c.Month == 0 ? 0 : c.Year * 12 + c.Month, Label: RumorKindNames[(int)c.Kind], c.Text))
            .Concat(memories.Select(m =>
                (Date: m.Month == 0 ? 0 : m.Year * 12 + m.Month, Label: $"기억 · {names[m.Officer]}",
                Text: RecordText(m.Text, RecordRequest, RecordChronicle))))
            .Concat(factions.Where(e => e.VisibleTo(hero))
                .Select(e => (e.Date, Label: e.Kind, Text: $"{e.Name} · {e.Text}")))
            .Reverse().OrderByDescending(e => e.Date);
        var rows = new List<UiRow>();

        foreach (var entry in entries)
        {
            string date = entry.Date == 0 ? "시기 미상" : $"{(entry.Date-1)/12}년 {(entry.Date-1)%12+1}월";
            // 일반 가운데점은 원작 글꼴에서 두 점으로 보이므로 혼인 사건과 같은 글리프를 쓴다.
            string line = $"【{entry.Label}】 {entry.Text}".Replace('·', '\uE060');

            // 목록의 설명 칸에서 긴 사건이 잘리지 않도록 다음 줄에 이어 쓴다.
            while (line.Length > 42)
            {
                int cut = line.LastIndexOf(' ', 42);
                if (cut < 20) cut = 42;
                rows.Add(new(rows.Count, date, line[..cut]));
                line = line[cut..].TrimStart();
                date = "";
            }

            rows.Add(new(rows.Count, date, line));
        }

        if (rows.Count == 0)
        {
            World.Notify("기록서가 비어 있습니다.\n주요 행적과 기억, 소문, 파벌의 역사가 여기에 적힙니다.");
            return;
        }

        rumorScene?.Dispose();
        rumorScene = new UiScene();
        var list = rumorScene.Create("RecordBook");
        list.ViewOnly = true;
        list.DateColumns = true;

        list.Closing = (_, _) => {
            rumorScene?.Dispose();
            rumorScene = null;
        };

        list.Show(DialogKind.List, "기록서", rows, caption: "장수의 행적과 기억, 소문, 주요 파벌 사건");
    }
}
