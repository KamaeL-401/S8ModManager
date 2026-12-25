namespace S8.Scripting;

// Salary is one officer's (asked once per officer of the city); GrainUpkeep is the
// grain the city's troops eat at the yearly settlement.
public enum IncomeKind { Gold, Grain, Troops, Salary, GrainUpkeep }

public readonly record struct CityIncomeContext(ulong SessionId, IncomeKind Kind, byte CityId, long Amount,
    bool Settling)
{
    public CityAffiliation ReadAffiliation() => CityAffiliationComponent.Read(CityId, SessionId);
}

public delegate void CityIncomeHandler(in CityIncomeContext request, ref long adjustment);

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

    // 소속 조회 자체가 요청의 세션과 도시를 확인한다. 도시를 다시 연결할 필요가 없다.
    public CityAffiliation ReadAffiliation() => CityAffiliationComponent.Read(CityId, SessionId);
}

public sealed unsafe partial class GameWorld
{
    private Action<CityIncomeRequest>? cityIncomeRequested;
    private CityIncomeHandler? cityIncomeAdjusting;

    // 새 세션이 시작되면서 수입 처리기가 등록될 수 있다.
    internal bool CanSkipIncome =>
        cityIncomeAdjusting is null && cityIncomeRequested is null && IsCurrentSession(out _);

    // 계산마다 독립된 보정액을 등록 순서대로 누적한다. 기존 객체 방식의 처리기는 이 합계부터 이어서 계산한다.
    public event CityIncomeHandler CityIncomeAdjusting
    {
        add
        {
            cityIncomeAdjusting += value;
            Native.Call(Operation.WatchCityIncome, 1);
        }
        remove => cityIncomeAdjusting -= value;
    }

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
        if (SessionId == 0)
            return true;

        // One subscription enables income events for all mods.
        var adjust = cityIncomeAdjusting;
        var handlers = cityIncomeRequested;
        if (adjust is null && handlers is null)
            return true;

        var context = new CityIncomeContext(SessionId, (IncomeKind)(owner & 0xFF),
            (byte)((owner >> 8) & 0xFF), value, (owner & 0x10000) != 0);
        long delta = 0;
        adjust?.Invoke(in context, ref delta);
        if (handlers is not null)
        {
            var request = new CityIncomeRequest(context.SessionId, context.Kind, context.CityId, context.Amount)
            {
                Settling = context.Settling,
                Delta = delta,
            };

            handlers(request);
            delta = request.Delta;
        }

        if (delta != 0)
            Native.Call(Operation.AddCityIncome, unchecked((ulong)delta));
        return true;
    }
}
