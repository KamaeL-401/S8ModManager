using System.Runtime.InteropServices;

namespace S8.Scripting;

// The work-support screen (임무지원) has two more tabs the mod fills: 「연구」 (cards 0..4) and 「건설」 (cards 5..9,
// 구주의 번영의 도시 건설 카드 0..4). Both ride on the game's 기술 work.
// Describe: the screen was built, every card is asked for. Apply: the player pressed 「지원」 on Card.
// Withdraw: the player chose one of the game's own works, so an application to a card is given up.
// Linked: a 연계 came off in the research the protagonist just ran; Ran and DomesticActivityCompleted follow.
// The rest come when the protagonist governs the city, so that the screen is the work-order one (임무명령) and
// a card's button reads 「선택」. Choose: Card's 「목표 선택」 button was pressed, which asks the mod to let the governor pick the card's target.
// Assign: through Card's 「선택」 the player ordered Officer to it. Unassign: Officer, a researcher, was ordered
// something else or nothing. An officer the answer to Assign leaves off the card gets no order.
// ListOpened: Card's 「선택」 opened the list of officers, which is the game's own for 기술 (SetHeaderCaption
// gives it a title). ListClosed: the window is back.
// Govern: a computer governor has just dealt the quarter's works in a city (Officer holds the city's number);
// SetWorkOrder deals them again. The mod may also deal them at Describe, under a governing player.
// Committed: the city's (Officer holds its number) works for the quarter were just made each officer's +F8;
// researchers still hold 기술 there. Evaluating / Evaluated: the quarter's evaluation of that city is about to
// start / has ended; it gives 공적 only to officers whose +F8 is a work. Run: the workshop's 「연구」 was pressed
// and the game's 기술 run is about to open as that research; RunEnded: its window has closed (or never opened).
// Ran: the run that just ended was the research (after Linked, before DomesticActivityCompleted(Technology)).
// ConstructionRun: 공사 중인 시설의 「건설」이 눌렸다(Card = 시설 번호, Officer = 도시 번호). SetConstructionRun 으로 답하면
// 게임의 기술 실행 화면이 그 공사로 열린다. ConstructionRan / ConstructionLinked / ConstructionRunEnded 는 그 실행의
// Ran / Linked / RunEnded 다(실행 완료 알림 DomesticActivityCompleted(Technology)가 Ran 뒤에 온다).
public enum WorkResearchAction { Describe, Apply, Withdraw, Linked, Choose, Assign, Unassign, ListOpened,
    ListClosed, Govern,
    Committed, Evaluating, Evaluated, Run, RunEnded, Ran, ConstructionRun, ConstructionRan, ConstructionRunEnded,
    ConstructionLinked }

// The game's works (officer +351) and 단련 (+352), as the work cards number them.
public enum CityWork : byte { None, Farming, Commerce, Technology, Repair, PublicOrder }
public enum WorkTraining : byte { None, Leadership, War, Intelligence, Politics, Charisma }

public sealed class WorkResearchRequest(WorkResearchAction action, int card, ushort officer = 0)
{
    public WorkResearchAction Action { get; } = action;
    public int Card { get; } = card;
    public ushort Officer { get; } = officer;
}

// Target is shown under the forecast line, Forecast on it; Points of Goal fill the card's gauge.
// Officers are the 후보무장 faces (the card shows the first three; the game leaves the protagonist out).
// Title replaces the card's head (null keeps the one it was built with).
public readonly record struct WorkResearchCard(
    string Target, string Forecast, int Points, int Goal, bool Applied, IReadOnlyList<ushort>? Officers = null,
    string? Title = null)
{
    // Six-field shape from 풍운 1.1.0, kept so mods built against it still bind at run time.
    public WorkResearchCard(string Target, string Forecast, int Points, int Goal, bool Applied,
        IReadOnlyList<ushort>? Officers)
        : this(Target, Forecast, Points, Goal, Applied, Officers, null) { }
}

// The research the protagonist runs at the workshop in place of 기술. Label replaces every 기술 text, Picture
// (a g1t) the execution window's title; that window shows Points of Goal and the Gain of one run. Record is
// what one run adds to the officer's 임무실적 (the game turns that into 공적 when the quarter is evaluated).
// Link is what a 연계 adds to Gain when it comes off (shown on the 연계후보 rows).
public sealed record WorkResearchCommand(
    string Label, byte[]? Picture, int Points, int Goal, int Gain, int Record, int Link);

public sealed unsafe partial class GameWorld
{
    public const int WorkResearchCards = 5;
    public const int WorkConstructionCards = 5; // cards WorkResearchCards .. WorkResearchCards + 4

    [StructLayout(LayoutKind.Sequential)]
    private struct NativeWorkResearchCard
    {
        public char* Target, Forecast;
        public int Points, Goal;
        public fixed ushort Officers[4];
        public char* Title;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct NativeWorkResearchCommand
    {
        public char* Label;
        public byte* Picture;
        public uint PictureBytes;
        public int Points, Goal, Gain, Record, Link;
    }

    // Raised on the game's UI thread while the screen is open. Answer with SetWorkResearchCard.
    public event Action<WorkResearchRequest>? WorkResearchRequested;

    // 임무결정·임무표창 표에서 기술 임무를 맡은 장수의 이름표를 「건설」(construction) 또는 「연구」로 정한다.
    // 임무 창 카드가 정한 이름표보다 앞선다. ClearWorkDutyLabels 로 모두 지운다.
    public bool SetWorkDutyLabel(ushort officer, bool construction) =>
        Native.Call(Operation.SetWorkDutyLabel, officer, construction ? 2 : 1) == 1;

    public void ClearWorkDutyLabels() => Native.Call(Operation.SetWorkDutyLabel, 0, 0);

    // False when the screen is not open.
    public bool SetWorkResearchCard(int card, WorkResearchCard value)
    {
        fixed (char* target = value.Target)
        fixed (char* forecast = value.Forecast)
        fixed (char* title = value.Title)
        {
            var native = new NativeWorkResearchCard
            {
                Target = target, Forecast = forecast, Points = value.Points, Goal = value.Goal, Title = title,
            };

            for (int index = 0; index < 4 && index < (value.Officers?.Count ?? 0); ++index)
                native.Officers[index] = value.Officers![index];
            return Native.Call(Operation.SetWorkResearchCard, (ulong)card, value.Applied ? 1 : 0, &native,
                (uint)sizeof(NativeWorkResearchCard)) == 1;
        }
    }

    // With button, the workshop carries a 「연구」 command, greyed while command is null and chosen while the
    // protagonist holds the research it names. Pressing it opens the game's 기술 run as that research (Run, then
    // RunEnded): the window shows the command's Picture as its title, Points of Goal and the Gain of one run; the
    // city's 기술 does not rise. The workshop's own 기술 stays the game's.
    // One-argument shape from 풍운 1.1.0, kept so mods built against it still bind at run time.
    public void SetWorkResearchCommand(WorkResearchCommand? command) => SetWorkResearchCommand(command, false);

    public void SetWorkResearchCommand(WorkResearchCommand? command, bool button = false)
    {
        ulong target = button ? 1u : 0u;
        if (command is null)
        {
            Native.Call(Operation.SetWorkResearchCommand, target, 0, null, 0);
            return;
        }

        fixed (char* label = command.Label)
        fixed (byte* picture = command.Picture)
        {
            var native = new NativeWorkResearchCommand
            {
                Label = label, Picture = picture, PictureBytes = (uint)(command.Picture?.Length ?? 0),
                Points = command.Points, Goal = command.Goal, Gain = command.Gain, Record = command.Record,
                Link = command.Link,
            };

            Native.Call(Operation.SetWorkResearchCommand, target, 0, &native, (uint)sizeof(NativeWorkResearchCommand));
        }
    }

    // ConstructionRun 의 답. command 가 null 이면 실행하지 않는다. 그 실행 동안 실행 창은 Label·Picture·Points/Goal·Gain 을
    // 보이고 도시 기술은 오르지 않는다(공방 「연구」와 같은 길).
    public void SetConstructionRun(WorkResearchCommand? command)
    {
        if (command is null)
        {
            Native.Call(Operation.SetConstructionRun, 0, 0, null, 0);
            return;
        }

        fixed (char* label = command.Label)
        fixed (byte* picture = command.Picture)
        {
            var native = new NativeWorkResearchCommand
            {
                Label = label, Picture = picture, PictureBytes = (uint)(command.Picture?.Length ?? 0),
                Points = command.Points, Goal = command.Goal, Gain = command.Gain, Record = command.Record,
                Link = command.Link,
            };

            Native.Call(Operation.SetConstructionRun, 0, 0, &native, (uint)sizeof(NativeWorkResearchCommand));
        }
    }

    // One run's gain of a work by this officer (the card's 달성예측 counts three a quarter); -1 if there is none.
    public int ReadWorkGain(ushort officer, CityWork work) =>
        (int)Native.Call(Operation.ReadWorkGain, officer, (long)work, null, 0);

    // The city's forecast balance as the work cards show it, with gain more of 개발 (Farming: 군량, income less
    // upkeep) or 상업 (Commerce: 금 income; the salaries are not taken off, see ReadOfficerSalary).
    public int ReadCityWorkBalance(ushort city, CityWork work, int gain)
    {
        long answer = Native.Call(Operation.ReadCityWorkBalance, city,
            (work == CityWork.Farming ? 1 : work == CityWork.Commerce ? 2
                : 0) | ((long)Math.Max(gain, 0) << 8), null, 0);
        return answer == 0 ? 0 : (int)(answer - (1L << 32)); // the balance comes up by 2^32: it may be below zero
    }

    // 분기 임명 한도. 통합치트 최초 적용 대기 중에는 10명, 그 외에는 최소 12명.
    public int ReadWorkOrderLimit() => (int)Native.Call(Operation.ReadWorkOrderLimit, 0, 0, null, 0);

    // 단련을 여는 보주가 열렸는가. 닫혀 있으면 단련 명령은 아무 일도 하지 않는다.
    public bool IsTrainingOpen() => Native.Call(Operation.ReadWorkOrderLimit, 0, 1, null, 0) != 0;

    public int ReadOfficerSalary(ushort officer) => (int)Native.Call(Operation.ReadOfficerSalary, officer, 0, null, 0);

    // The officer's order for the quarter: a work or a 단련, not both.
    public bool SetWorkOrder(ushort officer, CityWork work, WorkTraining training = WorkTraining.None) =>
        Native.Call(Operation.SetWorkOrder, officer, (long)work | ((long)training << 8), null, 0) == 1;

    private bool DispatchWorkResearch(int owner)
    {
        WorkResearchRequested?.Invoke(new((WorkResearchAction)(owner & 0xFF), (owner >> 8) & 0xFF,
            (ushort)(owner >> 16)));
        return true;
    }
}
