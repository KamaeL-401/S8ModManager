namespace S8.Scripting;

// Salary is one officer's (asked once per officer of the city); GrainUpkeep is the
// grain the city's troops eat at the yearly settlement.
public enum IncomeKind { Gold, Grain, Troops, Salary, GrainUpkeep }

// The game computed this city's income with its own formula and trait bonus. Handlers
// add to Delta; the deltas of every mod are summed and the result kept at 0 or more.
// The same request comes for the quarterly settlement, the council forecast and the AI.
public sealed class CityIncomeRequest(ulong sessionId, IncomeKind kind, byte cityId, long amount)
{
    public ulong SessionId { get; } = sessionId;
    public IncomeKind Kind { get; } = kind;
    public byte CityId { get; } = cityId;
    public long Amount { get; } = amount;
    public long Delta { get; set; }
    // True when this is the quarterly settlement paying the income out, false for a forecast
    // (the city screen, the council, the AI).
    public bool Settling { get; init; }
}

public sealed unsafe partial class GameWorld
{
    private Action<CityIncomeRequest>? cityIncomeRequested;

    // Runs inside the game's income computation, often and on worker threads (the AI and
    // the council forecast ask too); keep handlers short. Subscribing turns the native
    // event on.
    public event Action<CityIncomeRequest>? CityIncomeRequested
    {
        add
        {
            cityIncomeRequested += value;
            Native.Call(Operation.WatchCityIncome, 1);
        }
        remove => cityIncomeRequested -= value;
    }

    private bool DispatchIncome(int owner, int value)
    {
        var request = new CityIncomeRequest(SessionId, (IncomeKind)(owner & 0xFF), (byte)((owner >> 8) & 0xFF), value)
        {
            Settling = (owner & 0x10000) != 0,
        };
        cityIncomeRequested?.Invoke(request);
        if (request.Delta != 0)
            Native.Call(Operation.AddCityIncome, unchecked((ulong)request.Delta));
        return true;
    }
}
