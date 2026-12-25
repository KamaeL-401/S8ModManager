namespace S8.Scripting;

// The game's domestic action IDs, the same values RequestDomesticActivity accepts.
public enum DomesticActivityKind
{
    Cultivation = 1,  // 농촌: 개간 (농업)
    Commerce = 11,    // 시장: 상업
    GateRepair = 21,  // 성문: 보수 (방어)
    PublicOrder = 31, // 둔영: 치안
    Technology = 41   // 공방: 기술
}

public sealed record DomesticActivityInfo(
    ulong SessionId, GameObject Officer, DomesticActivityKind Kind);

public sealed record TalkInfo(
    ulong SessionId, GameObject Officer, GameObject Partner);

public readonly record struct GameDate(ushort Year, byte Month);

public sealed record MonthChangedInfo(ulong SessionId, GameDate Previous, GameDate Current);

public sealed record CouncilEnteredInfo(ulong SessionId, GameDate Date);

// CouncilEntry: after the council's entrance reports, before its command menu. CouncilMenu: the menu is up.
// Exchange: 낮 교류 화면(모드 「약속」 단추를 눌렀거나 그 화면에서 다시 청했을 때).
// CouncilOpening: the month's war is over, before the council's opening line; only RequestScreenReady is answered there.
// SaveOpening: 저장을 읽은 뒤 도시·평정·전투 화면을 시작하기 전.
public enum PlayerReadyPlace { City, CouncilEntry, War, CouncilMenu, Exchange, CouncilOpening, SaveOpening }

// A march about to be carried out. TargetCity and Commander are 0 where the game gave none (the player's own
// march comes without a commander; MarchEnded never carries one).
// AwaitsPlayer: the player is still to settle its formation and may call it off there; MarchConfirmed follows if not.
public sealed record MarchInfo(ulong SessionId, byte OriginCity, byte TargetCity, ushort Commander = 0,
    bool AwaitsPlayer = false)
{
    // Four-field shape from before AwaitsPlayer, kept so mods built against it still bind at run time.
    public MarchInfo(ulong SessionId, byte OriginCity, byte TargetCity, ushort Commander)
        : this(SessionId, OriginCity, TargetCity, Commander, false) { }

    public void Deconstruct(out ulong SessionId, out byte OriginCity, out byte TargetCity, out ushort Commander) =>
        (SessionId, OriginCity, TargetCity, Commander) =
        (this.SessionId, this.OriginCity, this.TargetCity, this.Commander);
}

// A unit's soldiers going back to a city as its battle is settled: Deployed went out, Survivors are left.
public sealed record UnitReturnInfo(ulong SessionId, byte City, int Deployed, int Survivors);

// One of the month's battles, about to be shown on the map. Index is its place among the month's battles;
// a city is 0 where the game gave none (a force without a city).
public sealed record BattleReplayInfo(ulong SessionId, int Index, byte AttackerCity, byte DefenderCity,
    bool AttackerWon);

// 교류 「기증」이 받아들여졌다. Item 은 명품 번호(종류 0x1A 는 금으로 사는 선물 칸 251~254).
public sealed record PresentInfo(ulong SessionId, Officer Officer, Officer Partner, ushort Item, bool PartnerLikesWine);

public interface IDomesticActivityCompletedHandler
{
    void OnDomesticActivityCompleted(DomesticActivityInfo activity);
}

public interface ITalkCompletedHandler
{
    void OnTalkCompleted(TalkInfo talk);
}

public interface IMonthChangedHandler
{
    // After the native monthly advance returns, before the next phase is ready.
    void OnMonthChanged(MonthChangedInfo month);
}

public interface ICouncilEnteredHandler
{
    // After entrance events and the transition to the council command state.
    void OnCouncilEntered(CouncilEnteredInfo council);
}

public sealed partial class GameWorld
{
    public event Action<DomesticActivityInfo>? DomesticActivityCompleted;

    public event Action<TalkInfo>? TalkCompleted;

    // 교류 화면으로 돌아온 뒤 한 번. 대사 창은 여기서 RequestPlayerReady 로 미뤄 연다.
    public event Action<PresentInfo>? PresentCompleted;

    public event Action<MonthChangedInfo>? MonthChanged;

    public event Action<CouncilEnteredInfo>? CouncilEntered;

    // Raised once after RequestPlayerReady, when the city command screen is idle in the
    // player's phase. A dialog shown inside MonthChanged is closed by the month's own
    // later screens; ask here instead.
    public event Action? PlayerReady;
    // 도시 휴양 확정 직후. 참은 야간 진입, 거짓은 다음 달로 넘어가기 직전.
    public event Action<bool>? CityRestConfirmed;

    // Where the last PlayerReady was answered: the city screen, the council room (entering or at its menu),
    // or the end of the month's war map.
    public PlayerReadyPlace PlayerReadyPlace { get; private set; }

    public unsafe void RequestPlayerReady() => Native.Call(Operation.RequestPlayerReady);

    // RequestPlayerReady 와 같으나 플레이어 화면(도시, 평정 입장, 평정 메뉴)에서만 답한다. 전쟁 끝·교류에서는 소비되지 않는다.
    public unsafe void RequestScreenReady() => Native.Call(Operation.RequestPlayerReady, target: 1);

    // 게임 영상 상태로 .webm 하나를 재생한다. PlayerReady(도시·평정 입장·평정 메뉴) 처리기 안에서만 된다.
    // path 는 게임 폴더 기준, 확장자 없이(영문·숫자·_-.\ 만). 영상이 끝나면 다음 일은 RequestPlayerReady 로 받는다.
    public unsafe bool PlayMovie(string path)
    {
        var bytes = System.Text.Encoding.ASCII.GetBytes(path);
        try
        {
            fixed (byte* data = bytes)
                return Native.Call(Operation.PlayMovie, data: data, bytes: (uint)bytes.Length) == 0;
        }
        catch (EngineCallException)
        {
            return false;
        }
    }

    // 모드 창을 이어 띄우는 동안 원작 도시 사건이 끼어들지 못하게 한다. 켜기는 PlayerReady 처리기 안에서 부른다.
    // 끝나면(실패해도) 반드시 false 로 푼다.
    public unsafe void HoldCityEvents(bool hold) => Native.Call(Operation.HoldCityEvents, hold ? 1UL : 0UL);

    // 대기 상태에서 지정한 시간이 지나면 CityHoldElapsed를 한 번 보낸다.
    public unsafe void HoldCityEventsFor(int milliseconds) =>
        Native.Call(Operation.HoldCityEvents, 1, data: &milliseconds, bytes: sizeof(int));

    // Only inside MarchStarting: for this march a reinforcing unit brings at most soldiersPerUnit and at most
    // units of them come in all, on the defender's side, the attacker's or both.
    // How many more soldiers (percent, 0..100) the units of a force's officers may hold, up to 30000; null
    // is every force. The formation screens and the game's own formation follow it. Held until set again.
    public unsafe void SetForceUnitCapacity(byte? force, int percent) =>
        Native.Call(Operation.SetForceUnitCapacity, (ulong)(force ?? 255) | (ulong)Math.Clamp(percent, 0, 100) << 8);

    public unsafe void LimitMarchRelief(ushort soldiersPerUnit, byte units, bool defender, bool attacker) =>
        Native.Call(Operation.LimitMarchRelief,
            soldiersPerUnit | (ulong)units << 16 | (ulong)((defender ? 1 : 0) | (attacker ? 2 : 0)) << 24);

    // Raised before every march (the player's, a city's own decision, a mod's request), ahead of its armies
    // being made: a battle the player does not command is decided before the march returns. Nothing may be
    // shown from here.
    public event Action<MarchInfo>? MarchStarting;

    // Raised when the same march has returned. A battle the player commands is still to be fought then;
    // every other battle is over.
    public event Action<MarchInfo>? MarchEnded;

    // Raised for each unit whose soldiers go back to a city when a battle is settled: the attacker's units,
    // both sides' reliefs and a beaten garrison (a garrison that held its city is not reported). Who holds the
    // city may not have changed yet. Nothing may be shown from here.
    public event Action<UnitReturnInfo>? UnitReturned;

    // Raised when the player has settled the formation of a march that came with AwaitsPlayer: it is going
    // ahead, and the other side's army is still to be made.
    public event Action<MarchInfo>? MarchConfirmed;

    // Raised once before each of the month's battles is shown on the map, in the order they were fought.
    // The map waits until everything shown from here has closed.
    public event Action<BattleReplayInfo>? BattleReplayStarting;

    // The game's own yes/no dialog. answered gets true for 예, false for 아니요. Every mod
    // hears every answer, so each SDK copy starts its tokens at a random point.
    private readonly Dictionary<int, Action<bool>> confirmations = [];
    private int nextConfirmation = Random.Shared.Next();

    // The game's middle map with these cities highlighted. Queued like the game's own screens,
    // so it shows after a line said before it and before a dialog asked after it. A caller that was
    // opened from the council's command menu passes overCouncilMenu, or that menu is drawn over the map.
    public unsafe bool ShowCityMap(IReadOnlyCollection<ushort> cityIds, bool overCouncilMenu = false)
    {
        byte[] ids = cityIds.Where(id => id >= 1 && id <= MaxCityId).Distinct().Select(id => (byte)id).ToArray();
        if (ids.Length == 0)
            return false;
        fixed (byte* data = ids)
            return Native.Call(Operation.ShowCityMap, overCouncilMenu ? 1UL : 0, 0, data, (uint)ids.Length) == 1;
    }

    // The game's turning-point (전기) activation sequence with this description and, as its title,
    // up to four G1T pictures (one per character, as the game draws its own titles). Queued like the
    // game's own screens; false when it cannot be shown. closed runs once the sequence has closed: what
    // is shown after it belongs there, since outside the game's events this returns before it has played.
    // A caller that was opened from the council's command menu passes overCouncilMenu. soldiers adds the
    // spear soldiers the game raises from the bottom of the screen on a chained attack.
    public unsafe bool ShowActivation(IReadOnlyList<byte[]> titlePictures, string name, string description,
        bool lingers = false, Action? closed = null, bool overCouncilMenu = false, bool soldiers = false)
    {
        if (titlePictures.Count > 4)
            throw new ArgumentException("At most four title pictures.", nameof(titlePictures));

        string text = name + '\0' + description + '\0';
        byte[] request = new byte[titlePictures.Count * sizeof(uint) + titlePictures.Sum(picture => picture.Length) +
                                  text.Length * sizeof(char)];
        int offset = titlePictures.Count * sizeof(uint);

        for (int i = 0; i < titlePictures.Count; i++)
        {
            BitConverter.TryWriteBytes(request.AsSpan(i * sizeof(uint)), (uint)titlePictures[i].Length);
            titlePictures[i].CopyTo(request, offset);
            offset += titlePictures[i].Length;
        }

        System.Runtime.InteropServices.MemoryMarshal.AsBytes(text.AsSpan()).CopyTo(request.AsSpan(offset));
        int token = nextConfirmation++;
        if (closed is not null)
            confirmations[token] = _ => closed();
        long shown;
        fixed (byte* data = request)
            shown = Native.Call(Operation.ShowTurningPoint, (ulong)(uint)titlePictures.Count | (lingers ? 0x100UL : 0) |
                (overCouncilMenu ? 0x200UL : 0) | (soldiers ? 0x400UL : 0) | ((ulong)(uint)token << 32), 0, data,
                (uint)request.Length);

        // 1: shown and already closed. 2: queued, the closing comes as ConfirmAnswered.
        if (shown != 2 && confirmations.Remove(token) && shown == 1)
            closed!();
        return shown is 1 or 2;
    }

    // Pictures the activation sequence draws in place of the game's own, by the pane's resource name
    // (for instance "045_prt_thunder_l"). Each G1T is drawn whole on its pane. Replaces the earlier set.
    public unsafe void SetActivationPictures(IReadOnlyDictionary<string, byte[]> pictures)
    {
        using var request = new MemoryStream();
        using (var writer = new BinaryWriter(request, System.Text.Encoding.ASCII, leaveOpen: true))
            foreach (var (name, picture) in pictures)
            {
                byte[] label = System.Text.Encoding.ASCII.GetBytes(name);
                writer.Write((uint)label.Length);
                writer.Write(label);
                writer.Write((uint)picture.Length);
                writer.Write(picture);
            }

        byte[] bytes = request.ToArray();
        fixed (byte* data = bytes)
            if (Native.Call(Operation.SetTurningPointPictures, (ulong)pictures.Count, 0, data, (uint)bytes.Length) != 1)
                throw new ArgumentException("The pictures are not G1T textures.", nameof(pictures));
    }

    // The game's middle map where the player picks one of these forces, as the council's alliance menu
    // shows it. chosen gets the force, or null when the player backs out. A caller that was opened from
    // the council's command menu passes overCouncilMenu.
    private readonly Dictionary<int, Action<byte?>> forceChoices = [];

    public unsafe bool ChooseForce(IReadOnlyCollection<byte> forceIds, string caption, Action<byte?> chosen,
        bool overCouncilMenu = false)
    {
        byte[] ids = forceIds.Distinct().ToArray();
        if (ids.Length is 0 or > 255)
            return false;

        byte[] request = new byte[ids.Length + (caption.Length + 1) * sizeof(char)];
        ids.CopyTo(request, 0);
        System.Runtime.InteropServices.MemoryMarshal.AsBytes(caption.AsSpan()).CopyTo(request.AsSpan(ids.Length));
        int token = nextConfirmation++;
        forceChoices[token] = chosen;

        long shown;
        fixed (byte* data = request)
            shown = Native.Call(Operation.ChooseForceOnMap, (overCouncilMenu ? 1UL : 0) | ((ulong)ids.Length << 8) |
                ((ulong)(uint)token << 32), 0, data, (uint)request.Length);

        // 1: queued, the answer comes as ConfirmAnswered. 2 and up: shown and closed, answer = shown - 2.
        if (shown == 1)
            return true;

        forceChoices.Remove(token);
        if (shown < 2)
            return false;

        chosen(shown - 2 is >= 1 and <= 256 ? (byte)(shown - 3) : null);
        return true;
    }

    // Our own picture (a G1T, drawn whole on the 400 x 88 caption) for the caption at the top left of a
    // screen, in place of the game's own, which screens opened meanwhile would put there. null takes it away.
    // raise brings the caption up on a screen that has none (the council), until the picture is taken away.
    public bool SetHeaderCaption(byte[]? picture, bool raise = false) =>
        SetHeaderCaption(picture.AsSpan(), picture is not null && raise);

    public unsafe bool SetHeaderCaption(ReadOnlySpan<byte> picture, bool raise)
    {
        fixed (byte* data = picture)
            return Native.Call(Operation.SetHeaderCaption, raise ? 1UL : 0, 0, data, (uint)picture.Length) == 1;
    }

    // The game's own yes/no dialog, waited for. Only inside the game's logic thread (MarchStarting, a menu
    // action, OnUiClosed); null anywhere else, where Confirm is the way to ask.
    public unsafe bool? AskConfirm(string text)
    {
        fixed (char* line = text)
            return Native.Call(Operation.AskConfirm, 0, 0, line,
                checked((uint)((text.Length + 1) * sizeof(char)))) switch
            {
                2 => true,
                1 => false,
                _ => null,
            };
    }

    public bool Confirm(string text, Action<bool> answered) => ShowConfirm(text, false, answered);

    // The game's own notice without buttons (the narration box); closed is called when the player clicks it away.
    public bool Notify(string text, Action? closed = null) => ShowConfirm(text, true, _ => closed?.Invoke());

    private unsafe bool ShowConfirm(string text, bool narration, Action<bool> answered)
    {
        int token = nextConfirmation++;
        fixed (char* line = text)
        {
            if (Native.Call(Operation.ShowConfirm, unchecked((ulong)(uint)token) | (narration ? 1UL << 32 : 0), 0, line,
                    checked((uint)((text.Length + 1) * sizeof(char)))) != 1)
                return false;
        }

        confirmations[token] = answered;
        return true;
    }

    // Called by the mod entry point after the native operation and its
    // presentation have returned. Components remain owned by this session.
    public bool DispatchActivity(ScriptEvent kind, int officerId, int value) =>
        DispatchRequest(kind, officerId, value) || DispatchNotification(kind, officerId, value);

    // 구독자가 없는 요청도 여기서 처리를 끝내 일반 사건으로 전달되지 않게 한다.
    internal unsafe bool DispatchRequest(ScriptEvent kind, int officerId, int value)
    {
        switch (kind)
        {
            case ScriptEvent.BackgroundRequested:
                return BackgroundRequested is null || DispatchBackground(officerId, value);

            case ScriptEvent.WorkResearchRequested:
                return WorkResearchRequested is null || DispatchWorkResearch(officerId);

            case ScriptEvent.CityIncomeRequested:
                return DispatchIncome(officerId, value);

            case ScriptEvent.BattleStatRequested:
            case ScriptEvent.TacticReceiveRequested:
            case ScriptEvent.TacticUsesRequested:
            case ScriptEvent.TacticEnvironmentRequested:
            case ScriptEvent.TacticAreaRequested:
                return DispatchBattleStat(officerId, value);

            case ScriptEvent.SchemeRequested:
                return schemeRequested is null || DispatchScheme(officerId, value);

            case ScriptEvent.InspectionCostRequested:
            {
                var handlers = inspectionCostRequested;
                if (handlers is null)
                    return true;

                var request = new InspectionCostRequest((ushort)(officerId & 0xFFFF), (byte)(officerId >> 16), value);
                handlers(request);
                if (request.Delta != 0)
                    Native.Call(Operation.AddInspectionCost, argument: request.Delta);

                return true;
            }

            default:
                return false;
        }
    }

    internal unsafe bool DispatchNotification(ScriptEvent kind, int officerId, int value)
    {
        switch (kind)
        {
            case ScriptEvent.RecruitmentConfirmed:
                RaiseRecruitmentConfirmed((ushort)officerId, value);
                return true;

            case ScriptEvent.MonthChanged:
            {
                var month = new MonthChangedInfo(SessionId,
                    new GameDate((ushort)(officerId & 0xFFFF), (byte)(officerId >> 16)),
                    new GameDate((ushort)(value & 0xFFFF), (byte)(value >> 16)));
                var handlers = officers.Values.Concat(cities.Values)
                    .SelectMany(entity => entity.GetComponents<IMonthChangedHandler>()).ToArray();

                foreach (var handler in handlers)
                    handler.OnMonthChanged(month);

                ModDispatch.Raise(MonthChanged, month, nameof(MonthChanged));
                Events.Publish(WorldEventTriggers.MonthChanged, month);
                return true;
            }

            case ScriptEvent.PresentCompleted:
                ModDispatch.Raise(PresentCompleted, new PresentInfo(SessionId, Officer((ushort)(officerId & 0xFFFF)),
                    Officer((ushort)(value & 0xFFFF)), (ushort)((uint)value >> 16), (officerId & 1 << 16) != 0),
                    nameof(PresentCompleted));
                return true;

            case ScriptEvent.PlayerReady:
                if (value is 7 or 8)
                {
                    ModDispatch.Raise(CityRestConfirmed, value == 7, nameof(CityRestConfirmed));
                    return true;
                }

                PlayerReadyPlace =
                    Enum.IsDefined((PlayerReadyPlace)value) ? (PlayerReadyPlace)value : PlayerReadyPlace.City;
                ModDispatch.Raise(PlayerReady, nameof(PlayerReady));
                return true;

            case ScriptEvent.MarchStarting:
                ModDispatch.Raise(MarchStarting,
                    new MarchInfo(SessionId, (byte)officerId, (byte)value, (ushort)(value >> 8),
                    (value & 1 << 24) != 0), nameof(MarchStarting));
                return true;

            case ScriptEvent.UnitReturned:
                ModDispatch.Raise(UnitReturned, new UnitReturnInfo(SessionId, (byte)officerId, (int)((uint)value >> 16),
                    value & 0xFFFF), nameof(UnitReturned));
                return true;

            case ScriptEvent.MarchConfirmed:
                ModDispatch.Raise(MarchConfirmed, new MarchInfo(SessionId, (byte)officerId, (byte)value),
                    nameof(MarchConfirmed));
                return true;

            case ScriptEvent.MarchEnded:
                ModDispatch.Raise(MarchEnded, new MarchInfo(SessionId, (byte)officerId, (byte)value),
                    nameof(MarchEnded));
                return true;

            case ScriptEvent.BattleReplayStarting:
                ModDispatch.Raise(BattleReplayStarting, new BattleReplayInfo(SessionId, value, (byte)officerId,
                    (byte)(officerId >> 8), (officerId >> 16 & 1) != 0), nameof(BattleReplayStarting));
                return true;

            case ScriptEvent.ConfirmAnswered:
                if (forceChoices.Remove(officerId, out var chosen))
                    chosen(value is >= 1 and <= 256 ? (byte)(value - 1) : null);
                else if (confirmations.Remove(officerId, out var answered))
                    answered(value == 1);
                return true;

            case ScriptEvent.CouncilEntered:
            {
                var council = new CouncilEnteredInfo(SessionId,
                    new GameDate((ushort)(value & 0xFFFF), (byte)(value >> 16)));
                var handlers = officers.Values.Concat(cities.Values)
                    .SelectMany(entity => entity.GetComponents<ICouncilEnteredHandler>()).ToArray();

                foreach (var handler in handlers)
                    handler.OnCouncilEntered(council);

                ModDispatch.Raise(CouncilEntered, council, nameof(CouncilEntered));
                Events.Publish(WorldEventTriggers.CouncilEntered, council);
                return true;
            }

            case ScriptEvent.DomesticActivityCompleted:
            {
                var officer = GetOfficer(checked((ushort)officerId));
                var activity = new DomesticActivityInfo(SessionId, officer, (DomesticActivityKind)value);

                foreach (var handler in officer.GetComponents<IDomesticActivityCompletedHandler>())
                    handler.OnDomesticActivityCompleted(activity);

                ModDispatch.Raise(DomesticActivityCompleted, activity, nameof(DomesticActivityCompleted));
                Events.Publish(WorldEventTriggers.DomesticActivityCompleted, activity);
                return true;
            }

            case ScriptEvent.TalkCompleted:
            {
                var officer = GetOfficer(checked((ushort)officerId));
                var partner = GetOfficer(checked((ushort)value));
                var talk = new TalkInfo(SessionId, officer, partner);

                foreach (var handler in officer.GetComponents<ITalkCompletedHandler>())
                    handler.OnTalkCompleted(talk);

                if (!ReferenceEquals(officer, partner))
                    foreach (var handler in partner.GetComponents<ITalkCompletedHandler>())
                        handler.OnTalkCompleted(talk);

                ModDispatch.Raise(TalkCompleted, talk, nameof(TalkCompleted));
                Events.Publish(WorldEventTriggers.TalkCompleted, talk);
                return true;
            }

            default:
                return false;
        }
    }
}
