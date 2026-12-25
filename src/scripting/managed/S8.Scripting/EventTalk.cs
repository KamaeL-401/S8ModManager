namespace S8.Scripting;

// LeftSpeaks가 화자를 고른다. 9051은 현재 주인공이다. Face는 이전 SDK의 XL 표정 필드다.
public readonly record struct EventTalkLine(ushort Left, ushort Right, bool LeftSpeaks, string Text,
    ushort Face = 0xFFFF,
    EventTalkControl Control = EventTalkControl.None)
{
    public static EventTalkLine Center(ushort speaker, string text) =>
        new(speaker, 0, true, text, 0xFFFF, EventTalkControl.SoloCenter);

    // 원작 XL의 화자 없는 설명 행. 좌우 인물과 발화 위치가 모두 0이다.
    public static EventTalkLine Narration(string text) => new(0, 0, false, text, 0xFFFF, EventTalkControl.Narration);

    // 장면 안 질문(원본 기본 두 단추). 다음 줄들은 FirstAnswer → … → SecondAnswer → … → Join 으로 갈래를 짠다.
    public static EventTalkLine Question(ushort left, ushort right, string text) =>
        new(left, right, false, text, 0xFFFF, EventTalkControl.Question);

    // 글 지정 두 단추 질문: 질문 행 뒤에 단추 글 두 행이 붙는다.
    public static EventTalkLine[] Question(ushort left, ushort right, string text, string first, string second) =>
        [Question(left, right, text), new(left, right, false, first, 0xFFFF, EventTalkControl.ButtonText),
            new(left, right, false, second, 0xFFFF, EventTalkControl.ButtonText)];
    public static EventTalkLine Branch(ushort left, ushort right, EventTalkControl control) =>
        new(left, right, false, "", 0xFFFF, control);

    // 장면 바꿈(원작 XL 727): 어두워짐 → 바꿈 → 새 장소로 밝아짐.
    public static EventTalkLine[] Transition(ushort left, ushort right, ushort place) =>
        [Branch(left, right, EventTalkControl.Darken), Branch(left, right, EventTalkControl.Change),
            new(left, right, false, "", place, EventTalkControl.Brighten)];
}

// 원본 장면 제어(XL 2·727): 25 글 지정 질문, 1 단추 글, 19·20 갈래, 24 합류, 9·8·10 장면 바꿈.
public enum EventTalkControl : ushort { None = 0, ButtonText = 1, Change = 8, Darken = 9, Brighten = 10,
    FirstAnswer = 19, SecondAnswer = 20, Join = 24, Question = 25, SoloCenter = 0xFFFE, Narration = 0xFFFF }

// 화자 이름과 대사를 모드 메시지 창에 한 줄씩 표시한다. 확인하면 다음 줄, 취소하면 대화가 끝난다.
// ChronicleEventRun·Resume은 표시를 예약하고, Closing은 현재 창이 닫힌 뒤 표시를 예약한다.
// 모두 예약 직후 반환한다. 선택이나 보상이 이어지는 각본은 WorldEventContext.Message의 완료 콜백을 사용한다.
public static unsafe class EventTalk
{
    public const ushort Protagonist = 9051;
    public const int MaxLines = 64;
    public const int MaxText = 150;

    // place, music, Face는 기존 호출의 호환 인자다. 메시지 창은 현재 장면과 배경음을 유지한다.
    public static void Play(IReadOnlyList<EventTalkLine> lines, ushort place, ushort music = 24)
    {
        ArgumentNullException.ThrowIfNull(lines);
        ushort[] data = Encode(lines);
        fixed (ushort* words = data)
            Native.Call(Operation.PlayEventTalk, 0, place | (long)music << 16, words,
                checked((uint)(data.Length * sizeof(ushort))));
    }

    // 원작 사건 화면(제목 띠·배경·음악)에 이 대사를 띄우고 끝날 때까지 기다린다. 게임 작업 안(World.PlayerReady)에서만
    // 된다. eventNumber 가 제목 띠를 정한다(41 의형제의 연, 46 결혼 등). 띄웠으면 true.
    // keep: 끝나고 사건 화면을 내리지 않는다(뒤에 단기접전·대사가 이어질 때). continued: 앞 호출이 이어 둔 화면에서 시작한다.
    // title: 제목 띠 글을 이 글로 바꾼다(장면 동안만, 40자까지). null 이면 eventNumber 의 원래 제목.
    public static bool PlayWaiting(IReadOnlyList<EventTalkLine> lines, ushort eventNumber, ushort place, ushort music,
        bool keep = false, bool continued = false, string? title = null)
    {
        ushort[] data = WithTitle(Encode(lines), title);
        long flags = (keep ? 1L << 32 : 0) | (continued ? 1L << 33 : 0);
        fixed (ushort* words = data)
            return Native.Call(Operation.PlayEventTalkWaiting, eventNumber, place | (long)music << 16 | flags, words,
                checked((uint)(data.Length * sizeof(ushort)))) >= 0;
    }

    // PlayWaiting 과 같고, 장면 안 질문의 답을 돌려준다(0 첫째, 1 둘째, 고르지 않음 -1). 띄우지 못했으면 null.
    public static int? PlayWaitingChoice(IReadOnlyList<EventTalkLine> lines, ushort eventNumber, ushort place,
        ushort music,
        string? title = null)
    {
        ushort[] data = WithTitle(Encode(lines), title);
        long result;
        fixed (ushort* words = data)
            result = Native.Call(Operation.PlayEventTalkWaiting, eventNumber, place | (long)music << 16, words,
                checked((uint)(data.Length * sizeof(ushort))));

        return result < 0 ? null : (int)result - 1;
    }

    // 제목 글은 자료 앞에 [0xFFFF, 글자 수, 글자…] 로 붙인다(대사 줄 첫 칸은 장수 번호라 0xFFFF 가 아니다).
    private static ushort[] WithTitle(ushort[] rows, string? title)
    {
        if (title is null)
            return rows;
        if (title.Length is 0 or > 40)
            throw new ArgumentException("제목은 1~40자입니다.", nameof(title));
        return [0xFFFF, (ushort)title.Length, .. title.Select(c => (ushort)c), .. rows];
    }

    // 줄마다 [왼쪽, 오른쪽, 말하는 쪽(1 왼쪽·3 오른쪽), 말하는 사람, 표정, 글자 수, 글자…].
    public static ushort[] Encode(IReadOnlyList<EventTalkLine> lines)
    {
        ArgumentNullException.ThrowIfNull(lines);
        if (lines.Count is 0 or > MaxLines)
            throw new ArgumentOutOfRangeException(nameof(lines), $"대화는 1~{MaxLines}줄입니다.");

        var data = new List<ushort>();
        foreach (EventTalkLine line in lines)
        {
            if (line.Control is EventTalkControl.Narration or EventTalkControl.SoloCenter)
            {
                if (string.IsNullOrEmpty(line.Text) || line.Text.Length > MaxText || line.Text.Contains('\0'))
                    throw new ArgumentException("대사는 1~150자입니다.", nameof(lines));

                bool center = line.Control == EventTalkControl.SoloCenter;
                if (center && (line.Left is not (>= 1 and <= 5199 or Protagonist) || line.Right != 0))
                    throw new ArgumentException("중앙에는 장수 한 명을 지정하세요.", nameof(lines));

                data.AddRange([0, 0, (ushort)(center ? 2 : 0), (ushort)(center ? line.Left : 0), 0xFFFF,
                    (ushort)line.Text.Length]);
                foreach (char c in line.Text) data.Add(c);
                continue;
            }

            if (line.Control != EventTalkControl.None)
            {
                string control =
                    line.Control is EventTalkControl.Question or EventTalkControl.ButtonText ? line.Text : "";
                if (line.Control is EventTalkControl.Question
                    or EventTalkControl.ButtonText && (control.Length is 0 or > MaxText))
                    throw new ArgumentException($"질문은 1~{MaxText}자입니다: {line.Text}", nameof(lines));

                data.Add(line.Left);
                data.Add(line.Right);
                data.Add(0);
                data.Add((ushort)line.Control);
                data.Add(line.Face); // 장면 바꿈(Brighten)이면 새 장소 번호
                data.Add((ushort)control.Length);
                foreach (char c in control)
                    data.Add(c);
                continue;
            }

            if (string.IsNullOrEmpty(line.Text) || line.Text.Length > MaxText || line.Text.Contains('\0'))
                throw new ArgumentException($"대사는 1~{MaxText}자입니다: {line.Text}", nameof(lines));

            data.Add(line.Left);
            data.Add(line.Right);
            data.Add(line.LeftSpeaks ? (ushort)1 : (ushort)3);
            data.Add(line.LeftSpeaks ? line.Left : line.Right);
            data.Add(line.Face);
            data.Add((ushort)line.Text.Length);
            foreach (char c in line.Text)
                data.Add(c);
        }

        return data.ToArray();
    }
}
