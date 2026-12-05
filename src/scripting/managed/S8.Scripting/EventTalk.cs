namespace S8.Scripting;

// LeftSpeaks가 화자를 고른다. 9051은 현재 주인공이다. Face는 이전 SDK의 XL 표정 필드다.
public readonly record struct EventTalkLine(ushort Left, ushort Right, bool LeftSpeaks, string Text, ushort Face = 0xFFFF);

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
            Native.Call(Operation.PlayEventTalk, 0, place | (long)music << 16, words, checked((uint)(data.Length * sizeof(ushort))));
    }

    // 원작 사건 화면(제목 띠·배경·음악)에 이 대사를 띄우고 끝날 때까지 기다린다. 게임 작업 안(World.PlayerReady)에서만
    // 된다. eventNumber 가 제목 띠를 정한다(41 의형제의 연, 46 결혼 등). 띄웠으면 true.
    public static bool PlayWaiting(IReadOnlyList<EventTalkLine> lines, ushort eventNumber, ushort place, ushort music)
    {
        ushort[] data = Encode(lines);
        fixed (ushort* words = data)
            return Native.Call(Operation.PlayEventTalkWaiting, eventNumber, place | (long)music << 16, words,
                checked((uint)(data.Length * sizeof(ushort)))) == 0;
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
