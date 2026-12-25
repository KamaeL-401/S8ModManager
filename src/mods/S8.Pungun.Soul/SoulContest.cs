namespace S8.Soul;

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<ushort, ushort, uint, uint, uint, char*> contestLine;

    internal string? ContestLine(ushort from, ushort to, bool debate, uint part, bool enemy)
    {
        char* text = contestLine(from, to, debate ? 1u : 0u, part, enemy ? 1u : 0u);
        return text == null ? null : new string(text);
    }
}

internal sealed partial class SoulSession
{
    // 결과 창을 닫은 뒤 한 번만 사용한다. 대회처럼 여러 판이 이어지면 마지막 판만 남긴다.
    private SoulEvent? pendingContest;
    internal bool HasContest => pendingContest.HasValue;

    internal SoulEvent? TakeContest(ushort hero)
    {
        var match = pendingContest;
        pendingContest = null;
        return match?.Officer == hero ? match : null;
    }

    internal (ushort Speaker, string Text)[]? ContestLines(SoulEvent match, bool enemy)
    {
        bool debate = match.Kind >= EventKind.DebateWon;
        bool draw = match.Kind is EventKind.DuelDraw or EventKind.DebateDraw;
        bool won = match.Kind is EventKind.DuelWon or EventKind.DebateWon;
        ushort first = won ? match.Number : match.Officer;
        ushort second = won ? match.Officer : match.Number;
        var opening = bridge.ContestLine(first, second, debate, draw ? 2u : 1u, enemy);
        var answer = bridge.ContestLine(second, first, debate, draw ? 3u : 0u, enemy);
        if (opening == null || answer == null) return null;

        return [(first, opening), (second, answer)];
    }
}
