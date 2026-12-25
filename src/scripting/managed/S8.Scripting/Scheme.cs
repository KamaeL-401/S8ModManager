namespace S8.Scripting;

// Sabotage lowers a city's defense, Incite its public order.
public enum SchemeKind { Sabotage, Incite }

// A scheme is about to lower a city's value by Amount (> 0). Handlers add to Delta (a
// positive delta lowers it more); the deltas of every mod are summed and the result kept
// at 0 or more. OfficerId is the officer who carried the scheme out.
public sealed class SchemeRequest(ulong sessionId, SchemeKind kind, byte cityId, ushort officerId, long amount)
{
    public ulong SessionId { get; } = sessionId;
    public SchemeKind Kind { get; } = kind;
    public byte CityId { get; } = cityId;
    public ushort OfficerId { get; } = officerId;
    public long Amount { get; } = amount;
    public long Delta { get; set; }
}

public sealed unsafe partial class GameWorld
{
    private Action<SchemeRequest>? schemeRequested;

    // Subscribing turns the native event on.
    public event Action<SchemeRequest>? SchemeRequested
    {
        add
        {
            schemeRequested += value;
            Native.Call(Operation.WatchScheme, 1);
        }
        remove => schemeRequested -= value;
    }

    private bool DispatchScheme(int owner, int value)
    {
        var request = new SchemeRequest(SessionId, (SchemeKind)(owner & 0xFF), (byte)((owner >> 8) & 0xFF),
            (ushort)((owner >> 16) & 0xFFFF), value);
        schemeRequested?.Invoke(request);
        if (request.Delta != 0)
            Native.Call(Operation.AddSchemeEffect, unchecked((ulong)request.Delta));

        return true;
    }
}
