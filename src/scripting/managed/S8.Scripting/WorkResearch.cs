using System.Runtime.InteropServices;

namespace S8.Scripting;

// The work-support screen (임무지원) has a third tab, 「고급 연구」, with three cards the mod fills.
// Describe: the screen was built, every card is asked for. Apply: the player pressed 「지원」 on Card.
// Withdraw: the player chose one of the game's own works, so an application to a card is given up.
// Linked: a 연계 came off in the research the protagonist just ran; DomesticActivityCompleted follows.
// The rest come when the protagonist governs the city, so that the screen is the work-order one (임무명령) and
// a card's button reads 「선택」. Choose: Card's 「목표 선택」 button was pressed, which asks the mod to let the governor pick the card's target.
// Assign: through Card's 「선택」 the player ordered Officer to it. Unassign: Officer, a researcher, was ordered
// something else or nothing. An officer the answer to Assign leaves off the card gets no order.
// ListOpened: Card's 「선택」 opened the list of officers, which is the game's own for 기술 (SetHeaderCaption
// gives it a title). ListClosed: the window is back.
// Govern: a computer governor has just dealt the quarter's works in a city (Officer holds the city's number);
// SetWorkOrder deals them again. The mod may also deal them at Describe, under a governing player.
public enum WorkResearchAction { Describe, Apply, Withdraw, Linked, Choose, Assign, Unassign, ListOpened, ListClosed, Govern }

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
public readonly record struct WorkResearchCard(
    string Target, string Forecast, int Points, int Goal, bool Applied, IReadOnlyList<ushort>? Officers = null);

// The research the protagonist runs at the workshop in place of 기술. Label replaces every 기술 text, Picture
// (a g1t) the execution window's title; that window shows Points of Goal and the Gain of one run. Record is
// what one run adds to the officer's 임무실적 (the game turns that into 공적 when the quarter is evaluated).
// Link is what a 연계 adds to Gain when it comes off (shown on the 연계후보 rows).
public sealed record WorkResearchCommand(
    string Label, byte[]? Picture, int Points, int Goal, int Gain, int Record, int Link);

public sealed unsafe partial class GameWorld
{
    public const int WorkResearchCards = 5;

    [StructLayout(LayoutKind.Sequential)]
    private struct NativeWorkResearchCard
    {
        public char* Target, Forecast;
        public int Points, Goal;
        public fixed ushort Officers[4];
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

    // False when the screen is not open.
    public bool SetWorkResearchCard(int card, WorkResearchCard value)
    {
        fixed (char* target = value.Target)
        fixed (char* forecast = value.Forecast)
        {
            var native = new NativeWorkResearchCard
            {
                Target = target, Forecast = forecast, Points = value.Points, Goal = value.Goal,
            };
            for (int index = 0; index < 4 && index < (value.Officers?.Count ?? 0); ++index)
                native.Officers[index] = value.Officers![index];
            return Native.Call(Operation.SetWorkResearchCard, (ulong)card, value.Applied ? 1 : 0, &native,
                (uint)sizeof(NativeWorkResearchCard)) == 1;
        }
    }

    // Research rides on the game's 기술 work. While the protagonist's work this quarter is 기술 and a command
    // is set, the workshop's 기술 command carries its label and can be run even though the city's 기술 is at
    // its cap; the run still ends with DomesticActivityCompleted(Technology). Null puts the game's command back.
    public void SetWorkResearchCommand(WorkResearchCommand? command)
    {
        if (command is null)
        {
            Native.Call(Operation.SetWorkResearchCommand, 0, 0, null, 0);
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
            Native.Call(Operation.SetWorkResearchCommand, 0, 0, &native, (uint)sizeof(NativeWorkResearchCommand));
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
            (work == CityWork.Farming ? 1 : work == CityWork.Commerce ? 2 : 0) | ((long)Math.Max(gain, 0) << 8), null, 0);
        return answer == 0 ? 0 : (int)(answer - (1L << 32)); // the balance comes up by 2^32: it may be below zero
    }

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
