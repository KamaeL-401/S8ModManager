using System.Runtime.InteropServices;

namespace S8.Scripting;

// SDK names for the two integers returned by the game's generic action check.
public enum ActionAvailabilityStatus : int
{
    Unavailable = 1,
    InsufficientResources = 2,
    Available = 3
}

public enum ActionUnavailableReason : int
{
    Allowed = 1,
    RoleNotAllowed = 2,
    PlayerRestriction = 3,
    InsufficientGold = 4,
    InsufficientActionPoints = 5
}

public readonly record struct ActionAvailability(
    ActionAvailabilityStatus Status,
    ActionUnavailableReason Reason)
{
    public bool CanAct => Status == ActionAvailabilityStatus.Available;
}

public sealed class InspectionCostRequest(ushort officerId, byte actionId, int amount)
{
    public ushort OfficerId { get; } = officerId;
    public byte ActionId { get; } = actionId;
    public int Amount { get; } = amount;
    public long Delta { get; set; }
}

public sealed unsafe partial class GameWorld
{
    private Action<InspectionCostRequest>? inspectionCostRequested;

    public event Action<InspectionCostRequest> InspectionCostRequested
    {
        add
        {
            if (inspectionCostRequested == null)
                Native.Call(Operation.WatchInspectionCost, 1);
            inspectionCostRequested += value;
        }
        remove
        {
            if (inspectionCostRequested == null)
                return;
            inspectionCostRequested -= value;
            if (inspectionCostRequested == null)
                Native.Call(Operation.WatchInspectionCost);
        }
    }
}

// 징병 확정: OfficerId 가 징병해 Amount 명이 들어왔다(군주 징병은 도시 병사, 장수에게 맡긴 징병은 세력 병사).
// Taken 에 적은 만큼(합이 Amount 이하) 그 칸에서 덜어 간다. 덜어 간 병사를 어디에 둘지는 모드가 정한다(총량 보존은 모드의 몫).
public sealed class RecruitmentRequest(ushort officerId, int amount)
{
    public ushort OfficerId { get; } = officerId;
    public int Amount { get; } = amount;
    public int Taken { get; set; }
}

public sealed unsafe partial class GameWorld
{
    private Action<RecruitmentRequest>? recruitmentConfirmed;

    public event Action<RecruitmentRequest> RecruitmentConfirmed
    {
        add
        {
            if (recruitmentConfirmed == null)
                Native.Call(Operation.WatchRecruitment, 1);
            recruitmentConfirmed += value;
        }
        remove
        {
            if (recruitmentConfirmed == null)
                return;
            recruitmentConfirmed -= value;
            if (recruitmentConfirmed == null)
                Native.Call(Operation.WatchRecruitment);
        }
    }

    internal void RaiseRecruitmentConfirmed(ushort officerId, int amount)
    {
        var request = new RecruitmentRequest(officerId, amount);
        recruitmentConfirmed?.Invoke(request);
        if (request.Taken > 0)
            Native.Call(Operation.TakeRecruits, argument: Math.Min(request.Taken, amount));
    }

    // 장수 하나의 부대 병사 상한(부장 가산 없이). 게임 콜백 안에서만 부른다.
    public int OfficerTroopCapacity(ushort officerId) =>
        (int)Native.Call(Operation.ReadOfficerTroopCapacity, officerId, (long)SessionId);

    // 장수의 사병 수를 알린다. deployable 은 AI 전력 판단·징병 상한에, held 는 도시정보 화면의 사병 줄에 쓴다.
    // officerId 0 이면 모두 지운다.
    public void SetOfficerPrivates(ushort officerId, int deployable, int held) =>
        Native.Call(Operation.SetOfficerPrivates, officerId,
            Math.Clamp(deployable, 0, ushort.MaxValue) | (long)Math.Clamp(held, 0, ushort.MaxValue) << 16);
}

public enum GameActionRequestStatus : int
{
    Invoked = 1,
    ActionUnavailable = 2,
    TargetUnavailable = 3
}

public readonly record struct DomesticActivityRequestResult(
    GameActionRequestStatus Status,
    ActionAvailability Availability,
    int TargetCondition,
    int TargetReason)
{
    // Invoked means the game routine returned, not that a particular stat changed.
    public bool WasInvoked => Status == GameActionRequestStatus.Invoked;
}

public sealed class OfficerActionsComponent : OfficerDataComponent
{
    [StructLayout(LayoutKind.Sequential)]
    private struct Request
    {
        public ulong Session;
        public ActionAvailabilityStatus Status;
        public ActionUnavailableReason Reason;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct ExecutionRequest
    {
        public ulong Session;
        public ActionAvailabilityStatus Availability;
        public ActionUnavailableReason Reason;
        public GameActionRequestStatus Status;
        public int TargetCondition;
        public int TargetReason;
        public uint Reserved;
    }

    /// <summary>
    /// Checks the game's generic role, gold and action-point requirements.
    /// The ID is the game's action ID (1..100), not a menu row index.
    /// Destination and partner conditions require their own action-specific checks.
    /// Call during a game callback; no action is executed or explanation UI opened.
    /// </summary>
    public unsafe ActionAvailability CheckAvailability(byte actionId)
    {
        Request request = new() { Session = Officer.Memory.Session };

        Native.Call(Operation.QueryOfficerActionAvailability, Officer.Id, actionId,
            &request, (uint)sizeof(Request));

        return new(request.Status, request.Reason);
    }

    /// <summary>
    /// Synchronously requests a native domestic action (IDs 1, 11, 21, 31 or 41).
    /// Checks the officer and current city before entering the game's execution routine.
    /// The game handles costs, results and applicable presentation; no extra participants
    /// or custom native callbacks are supplied. Requires a game callback.
    /// </summary>
    public unsafe DomesticActivityRequestResult RequestDomesticActivity(byte actionId)
    {
        ExecutionRequest request = new() { Session = Officer.Memory.Session };

        Native.Call(Operation.RequestDomesticActivity, Officer.Id, actionId,
            &request, (uint)sizeof(ExecutionRequest));

        return new(request.Status, new(request.Availability, request.Reason), request.TargetCondition,
            request.TargetReason);
    }
}
