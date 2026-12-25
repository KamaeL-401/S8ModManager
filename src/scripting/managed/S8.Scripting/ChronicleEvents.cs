namespace S8.Scripting;

// 연의전 화면의 묶음 종류(연의전 기록 +0xC). 화면의 「종류」 거름과 묶음 아이콘이 이것을 따른다.
public enum ChronicleKind : byte
{
    History = 1,  // 역사
    Exchange = 2, // 교류
    Request = 3,  // 의뢰
    Goal = 4,     // 목표
    Unique = 5,   // 고유
    Guidance = 6, // 지도
    Ending = 7,   // 종극
}

// Hidden: 화면에 안 나오는 선행 조건. 못 채우면 사건이 미발생으로 남는다(원작 혼인 연의전의 숨은 조건).
public sealed record ChronicleCondition(string Text, bool Met, bool Hidden = false);

/// <summary>One illustrated-tale group and its event. Description is a GameMsg key.
/// Representatives are up to three officer IDs in display order. The deadline month is inclusive.
/// ResultPreview is the plain text shown before committing a choice. Applying the reward belongs to the event.</summary>
public sealed record ChronicleDefinition(ChronicleKind Kind, string GroupTitle, string Title,
    uint Description = 0, IReadOnlyList<ushort>? Representatives = null, GameDate? Deadline = null,
    string? ResultPreview = null)
{
    /// <summary>사건 제목 아래 설명 줄(150자까지). 있으면 Description 키 대신 쓴다.</summary>
    public string? Summary { get; init; }
    public IReadOnlyList<ChronicleCondition>? Conditions { get; init; }
}

// 모드 연의전 사건. 게임 자료의 빈 묶음과 하위 사건 칸을 빌려 연의전 화면에 올린다.
// 플레이어가 「실행」을 누르면 사건이 완료로 적히고 ScriptEvent.ChronicleEventRun(owner = 칸)이 온다.
// 그 안에서 창을 띄워 연출을 이어 간다. 판을 불러오면 다시 등록해야 한다(칸 내용은 판에 남지 않는다).
public static unsafe class ChronicleEvents
{
    // 방금 닫힌 연의전 장면 안 질문의 답(0 첫째, 1 둘째, -1 질문 없음). ChronicleScene.Answer 가 읽는다.
    internal static int LastSceneAnswer = -1;
    // 기존 17개와 사용자 40개, 칸마다 단계(사건) 넷까지. 아래 메서드의 slot 은 「단위」 = 칸 × Stages + 단계다(사건 번호는 EventId로 변환).
    public const int LegacySlots = 17;
    private const int FirstExtra = LegacySlots + 40;
#if PUNGUN_NEXT_CHRONICLES
    public const int Slots = FirstExtra + 8;
#else
    public const int Slots = FirstExtra;
#endif
    public static ushort EventId(int unit)
    {
        if (unit is < 0 or >= Units) throw new ArgumentOutOfRangeException(nameof(unit));
        if (unit < LegacySlots * Stages) return (ushort)(1100 + unit);
        if (unit >= FirstExtra * Stages) return (ushort)(1168 + unit - FirstExtra * Stages);

        return (ushort)(1096 - (unit / Stages - LegacySlots) * Stages + unit % Stages);
    }

    public const int Stages = 4;
    public const int Units = Slots * Stages;
    public static int Unit(int slot, int stage = 0) => slot is >= 0 and < Slots && stage is >= 0 and < Stages
        ? slot * Stages + stage : throw new ArgumentOutOfRangeException(nameof(slot));

    // 단위마다 이번 실행이 확인창의 「결과」(연출 건너뛰기)였는가. 실행 알림이 적고 ChronicleScript 가 실행을 시작할 때 꺼내 간다.
    private static readonly bool[] resultOnly = new bool[Units];
    internal static void MarkResultOnly(int slot, bool value) => resultOnly[slot] = value;

    internal static bool TakeResultOnly(int slot)
    {
        bool value = resultOnly[slot];
        resultOnly[slot] = false;
        return value;
    }

    // 칸을 등록하거나 고친다. available 이 거짓이면 목록에 보이되 「실행」이 흐리다. description 은 오른쪽 설명 칸에 보일
    // 글의 GameMsg 키(그룹*20000+칸, 모드 gameFiles "messages" 로 넣은 칸)이고 0 이면 설명이 비어 보인다.
    public static bool Set(int slot, ChronicleKind kind, string groupTitle, string title, bool available,
        uint description = 0)
    {
        if (!ValidTitles(slot, groupTitle, title))
            return false;

        string text = groupTitle + '\0' + title + '\0';
        long argument = (available ? 1L : 0L) | (long)kind << 8 | (long)description << 32;
        fixed (char* data = text)
            return Native.Call(Operation.SetChronicleEvent, (ulong)slot, argument, data,
                (uint)(text.Length * sizeof(char))) == 0;
    }

    /// <summary>Register or refresh a definition and its current eligibility. An event past its
    /// deadline stays unavailable even if the mod's eligibility predicate passes.</summary>
    public static bool Set(int slot, ChronicleDefinition definition, bool available)
    {
        ArgumentNullException.ThrowIfNull(definition);
        if (!ValidTitles(slot, definition.GroupTitle, definition.Title) || !Enum.IsDefined(definition.Kind))
            return false;

        ushort[] officers = definition.Representatives?.ToArray() ?? [];
        string preview = definition.ResultPreview ?? "";
        string summary = definition.Summary ?? "";
        if (summary.Length > 150 || summary.Any(char.IsControl))
            return false;
        if (officers.Length > 3 || officers.Any(id => id is 0 or > 5200) ||
            officers.Distinct().Count() != officers.Length ||
            preview.Length > 150 || preview.Any(c => char.IsControl(c) && c != '\n') ||
            definition.Deadline is { } deadline && (deadline.Year == 0 || deadline.Month is < 1 or > 12))
            return false;

        // v1 extends the old UTF-16 payload by six words. Empty officer slots trail the supplied IDs.
        var conditions = definition.Conditions?.ToArray() ?? [];
        if (conditions.Length > 32 || conditions.Any(c => c is null || string.IsNullOrWhiteSpace(c.Text) ||
            c.Text.Length > 279 || c.Text.Any(char.IsControl)))
            return false;

        available &= conditions.All(c => c.Met);
        const int header = 6;
        int titleEnd = header + definition.GroupTitle.Length + definition.Title.Length + 2;
        var data = new char[titleEnd + (preview.Length == 0 ? 0 : preview.Length + 1) + (summary.Length == 0 ? 0
            : summary.Length + 1) +
                            conditions.Sum(c => c.Text.Length + 2)];
        data[0] = (char)1;
        for (int i = 0; i < officers.Length; ++i)
            data[1 + i] = (char)officers[i];
        data[4] = (char)(definition.Deadline?.Year ?? 0);
        data[5] = (char)(definition.Deadline?.Month ?? 0);
        definition.GroupTitle.CopyTo(0, data, header, definition.GroupTitle.Length);
        definition.Title.CopyTo(0, data, header + definition.GroupTitle.Length + 1, definition.Title.Length);

        long argument = 2L | (available ? 1L : 0L) | (long)definition.Kind << 8 | (long)definition.Description << 32;
        if (preview.Length != 0)
        {
            preview.CopyTo(0, data, titleEnd, preview.Length);
            argument |= 4L;
        }

        int cursor = titleEnd + (preview.Length == 0 ? 0 : preview.Length + 1);
        if (summary.Length != 0)
        {
            summary.CopyTo(0, data, cursor, summary.Length);
            cursor += summary.Length + 1;
            argument |= 0x10L;
        }

        if (conditions.Length != 0)
            argument |= 8L;
        foreach (var condition in conditions)
        {
            data[cursor++] = (char)((condition.Met ? 1 : 0) | (condition.Hidden ? 2 : 0));
            condition.Text.CopyTo(0, data, cursor, condition.Text.Length);
            cursor += condition.Text.Length + 1;
        }

        fixed (char* words = data)
            return Native.Call(Operation.SetChronicleEvent, (ulong)slot, argument, words,
                (uint)(data.Length * sizeof(char))) == 0;
    }

    private static bool ValidTitles(int slot, string group, string title) =>
        slot is >= 0 and < Units && group is { Length: > 0 and <= 64 } && title is { Length: > 0 and <= 64 } &&
        !group.Contains('\0') && !title.Contains('\0');

    // 칸을 비운다. 연의전 목록에서 다음에 만들 때 빠진다.
    public static void Clear(int slot) => Native.Call(Operation.SetChronicleEvent, (ulong)slot, 0, null, 0);

    // 실행한 사건의 완료를 지워 다시 「실행」할 수 있게 한다(고르지 않고 닫았을 때 등). 다음에 연의전 목록을 만들 때 적용된다.
    public static void Rearm(int slot) => Native.Call(Operation.RearmChronicleEvent, (ulong)slot);

    // 각본이 도는 동안 연의전 화면이 목록으로 돌아가지 않게 붙들거나 놓는다(ChronicleScript 가 쓴다). 판 밖이면 무시한다.
    internal static void Hold(int slot, bool held)
    {
        try { Native.Call(Operation.HoldChronicleScreen, (ulong)slot, held ? 1 : 0); }
        catch (EngineCallException) when (!held) { }
    }

    // 이 판에서 그 칸의 사건이 실행(완료)됐는가.
    public static bool IsDone(int slot) => Native.Call(Operation.ReadChronicleEventDone, (ulong)slot) == 1;
}
