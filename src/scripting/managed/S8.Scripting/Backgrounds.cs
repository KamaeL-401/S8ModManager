namespace S8.Scripting;

public enum BackgroundScene
{
    Talk,
    Scene,
    // Every background in turn, on month change and session start: only Picture
    // counts, shown under Original's own number (a talk menu picks its background
    // without asking).
    Picture
}

// Asked while the game picks a background. Officer is the talk partner, or the
// player's officer for a scripted scene. Alternate is the game's second talk set
// (33, 34, 36). Set Background to replace Original; the first mod to set it wins.
public sealed class BackgroundRequest(ulong sessionId, BackgroundScene scene, ushort original, GameObject officer,
    bool alternate, byte month = 0, int backgroundCount = 65, byte location = 0)
{
    public ulong SessionId { get; } = sessionId;
    public BackgroundScene Scene { get; } = scene;
    public ushort Original { get; } = original;
    public GameObject Officer { get; } = officer;
    public bool Alternate { get; } = alternate;
    // The game month (1..12), for season rules; 0 if the date could not be read.
    public byte Month { get; } = month;
    // Backgrounds the game accepts now (65 unless a mod's pictures raised it).
    // A larger Background is ignored.
    public int BackgroundCount { get; } = backgroundCount;
    // The city the player is in now (1..51), 0 when away from a city or unread.
    public byte Location { get; } = location;
    public ushort? Background { get; set; }
    // Shows this picture under the background (Background, else Original) without
    // changing its number, as the season mod's pictures above BackgroundCount do.
    // The picture must be in the game's EventBG list; 0 gives back its own picture.
    public byte? Picture { get; set; }
}

public sealed unsafe partial class GameWorld
{
    // Runs on the game thread while the scene waits; keep handlers short.
    public event Action<BackgroundRequest>? BackgroundRequested;

    // While the city is at night (S8.Pungun.Cities), the background showing picture
    // shows night instead: its own picture, or one another mod chose (a season
    // picture). nightKey is the root.rdb key of a picture in a mod's package, not a
    // picture number; 0 removes it.
    public void SetNightPicture(byte picture, uint nightKey) =>
        Native.Call(Operation.SetNightPicture, picture | (ulong)nightKey << 8);

    private bool DispatchBackground(int owner, int value)
    {
        var request = new BackgroundRequest(SessionId, (BackgroundScene)(owner & 0xF),
            (ushort)(value & 0xFFFF), GetOfficer(checked((ushort)((uint)value >> 16))), (owner & 0x10) != 0,
            (byte)((owner >> 8) & 0xFF), (owner >> 16) & 0xFF,
            (byte)((uint)owner >> 24));
        BackgroundRequested?.Invoke(request);
        var background = request.Background is { } chosen && chosen != request.Original
            && chosen <= request.BackgroundCount ? chosen : 0;
        if (background != 0 || request.Picture is > 0)
            Native.Call(Operation.SetBackground, (ulong)(uint)background | (ulong)(request.Picture ?? 0) << 16);

        return true;
    }
}
