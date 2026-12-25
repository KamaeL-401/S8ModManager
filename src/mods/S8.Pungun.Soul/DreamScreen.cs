using System.IO.MemoryMappedFiles;
using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Soul;

internal sealed partial class SoulSession
{
    internal bool FirstDream => state is { DreamHero: 0 };
    internal DreamReview PendingDream => LastPost is { } post && post.Hero == marchHero
        ? post.Review : DreamReview.None;
    public bool NeedsDream => FirstDream || PendingDream != DreamReview.None;

    internal byte? CurrentDream => PendingDream == DreamReview.None ? null : bridge.Get(marchHero)?.Dream;
    private static readonly string[] DreamTitles =
        ["왕좌","대의","재간","패권","정복","출세","할거","유지","안전","의협","은둔"];

    public void ChooseDream(ushort hero, byte dream)
    {
        if (!NeedsDream || hero is 0 or ushort.MaxValue || dream >= 11 || marchHero != 0 && hero != marchHero)
            throw new InvalidOperationException("꿈을 선택할 수 없습니다.");

        // 주인공에게는 보조 꿈이 없다. 숨은 칸은 고른 꿈과 같게 둬 초안의 보조 꿈이 남지 않게 한다.
        var profile = bridge.Get(hero) ?? new Profile(dream, 0, dream);
        var updates = new Dictionary<ushort, Profile>();
        List<Experience>? entries = null;
        Post? resolved = null;

        if (!FirstDream)
        {
            resolved = LastPost! with { Review = DreamReview.None };
            if (Today() is { } date)
            {
                string reason = PendingDream == DreamReview.Fall ? "세력이 멸망한 뒤" : "재야로 물러난 뒤";
                string choice = profile.Dream == dream ? $"「{DreamTitles[dream]}」의 꿈을 지켰다."
                    : $"꿈을 「{DreamTitles[profile.Dream]}」에서 「{DreamTitles[dream]}」로 바꾸었다.";
                entries = [new(date.Year, date.Month, hero, $"{reason} {choice}", MemoryKind.Choice,
                    $"Dream.{PendingDream}", Outcome: $"Dream.{profile.Dream}.{dream}")];
            }
        }

        if (FirstDream || profile.Dream != dream)
            updates[hero] = profile with { Dream = dream, Secondary = dream };
        Commit(updates, new Dictionary<ushort, History>(), hero, entries, resolved,
            dormantDream: profile.Secondary);
    }
}

internal static class DreamLayout
{
    // 좌표는 꿈 선택 설계(out/soul/ui-study/v3/Program.csx)와 같다. 한 쪽에 카드 넷, 마지막 쪽(8~10)은 셋을 가운데로.
    public const int CardWidth = 372, CardHeight = 608, CardTop = 237, RaisedTop = 214, HitTop = 224, HitHeight = 610;
    public static int Start(int i) => i / 4 * 4;
    public static int X(int i) => 146 + 418 * (i % 4) + (Start(i) == 8 ? 209 : 0);
    public static int NextPage(int i, int step) => ((i / 4 + step + 3) % 3) * 4;
}

public sealed partial class SoulMod
{
    private GameCanvas? dreamView;
    private ushort dreamHero;
    private byte? previousDream;
    private int focused, armed = -1, mark;
    private bool asking; // 게임 확인 창이 떠 있다
    private string[] dreamNames = [];
    private readonly int[] dim = new int[11], hot = new int[11];
    private readonly int[] slots = new int[4], cardHits = new int[4];
    // 0~10 아래 이름 줄, 20·21 좌우 화살표, 30~33 카드 자리. -1 은 취소(우클릭·ESC·B).
    private const int Previous = 20, Next = 21, KeepDream = 22, Card = 30;
    public override bool CanReload => dreamView is null && chart is null && !offeringLeadership;

    internal static bool CanShowDreams(PlayerReadyPlace place, ushort hero) =>
        hero is not (0 or ushort.MaxValue) &&
        place is PlayerReadyPlace.City or PlayerReadyPlace.CouncilOpening or PlayerReadyPlace.CouncilEntry or
            PlayerReadyPlace.CouncilMenu or PlayerReadyPlace.SaveOpening;

    // 도시·평정·전투의 조명이 켜진 뒤에는 영상이 장면을 다시 어둡게 하므로 진입 전에만 재생한다.
    internal static bool BeforeScene(PlayerReadyPlace place) =>
        place is PlayerReadyPlace.CouncilOpening or PlayerReadyPlace.SaveOpening;

    private bool introPending;

    private bool PlayIntro()
    {
        if (!introPending) return false;

        introPending = false;
        if (!BeforeScene(World.PlayerReadyPlace)) return false;

        var game = Path.GetDirectoryName(Environment.ProcessPath) ?? "";
        var movie = Path.GetRelativePath(game, Path.Combine(Context.ModDirectory, "movie", "SOUL_INTRO"));
        if (movie.StartsWith("..") || !File.Exists(Path.Combine(game, movie + ".webm")))
            return false;

        // 새 게임(CouncilOpening)은 영상이 끝날 때까지 PlayMovie 가 돌아오지 않는다: 시나리오 곡을 먼저 멈춘다.
        SilenceGameMusic();
        if (!World.PlayMovie(movie))
        {
            StopDreamMusic();
            return false;
        }

        World.RequestScreenReady();
        return true;
    }

    // 영상 동안은 게임 배경음을 멈추고, 꿈 선택 동안은 꿈 곡을 튼다. 꿈을 정하거나 화면이 걷히면 게임 곡을 되돌린다.
    // 멈춤은 게임의 배경음 정지(0x15684E0)로 한다: 붙잡기 직전에 걸린 곡 요청(+0x14, 평정 곡)까지 지워야 영상 중에
    // 새 곡이 시작되지 않는다(12-16, 음성만 멈췄더니 영상 중 평정 곡이 새로 나옴). 되돌릴 때는 그 곡을 다시 요청한다.
    private const int MusicManager = 0x2E99738, StopMusic = 0x15684E0, RequestMusic = 0x15678C0, SongCount = 35;
    private int silencedSong = -1;
    private byte silencedVariant;
    private S8.Titles.TitleEngineSound? screenTrack;

    private delegate void StopMusicFn(nint channel, float fadeMilliseconds);
    private delegate int RequestMusicFn(nint channel, int song, int useSavedPosition, float fadeInMilliseconds,
        float fadeOutMilliseconds, int keepCurrent, byte variant);

    private static (nint Image, nint Channel) MusicChannel()
    {
        using var process = System.Diagnostics.Process.GetCurrentProcess();
        nint image = process.MainModule!.BaseAddress;
        nint manager = Marshal.ReadIntPtr(image + MusicManager);

        return (image, manager == 0 ? 0 : manager + 0x50);
    }

    private void SilenceGameMusic()
    {
        var (image, channel) = MusicChannel();
        if (channel == 0 || silencedSong >= 0)
        {
            TraceMusic($"멈춤 건너뜀 {silencedSong}", false);
            return;
        }

        int queued = Marshal.ReadInt32(channel + 0x14), song = queued >= 0 ? queued : Marshal.ReadInt32(channel + 0xC);
        if (song is < 0 or >= SongCount) return;

        silencedSong = song;
        silencedVariant = Marshal.ReadByte(channel + 0x18);
        Marshal.GetDelegateForFunctionPointer<StopMusicFn>(image + StopMusic)(channel, 300);
        TraceMusic($"게임 곡 {song} 멈춤", true);
    }

    private void StartScreenMusic(int track)
    {
        SilenceGameMusic();
        var (image, channel) = MusicChannel();
        nint audio = channel == 0 ? 0 : Marshal.ReadIntPtr(channel);
        nint sound = audio == 0 ? 0 : Marshal.ReadIntPtr(audio + 0x38);
        screenTrack?.Dispose();
        screenTrack = sound == 0 ? null : S8.Titles.TitleEngineSound.Play(image, channel, sound, track);

        string screen = track == S8.Titles.TitleEngineSound.Faction ? "파벌도" : "꿈";
        TraceMusic($"{screen} 곡 시작 " + (sound == 0 ? "음향 장치 없음" : S8.Titles.TitleEngineSound.LastFailure),
            screenTrack != null);
        if (screenTrack == null && track == S8.Titles.TitleEngineSound.Faction) StopScreenMusic(true);
    }

    private bool traceDreamCouncil;

    private void StopDreamMusic()
    {
        if (screenTrack is { } track)
        {
            screenTrack = null;
            int result = track.StopImmediately();
            traceDreamCouncil = World.PlayerReadyPlace == PlayerReadyPlace.CouncilOpening;
            TraceMusic($"꿈 곡 즉시 정지 반환값 {result}", result == 0);
        }

        StopScreenMusic(silencedSong >= 0 && !BeforeScene(World.PlayerReadyPlace));
    }

    private void StopScreenMusic(bool restore)
    {
        screenTrack?.Dispose();
        screenTrack = null;
        if (silencedSong < 0) return;

        // 진입할 장면에서 원작이 곡을 고른다. 이전 화면의 곡을 다시 걸지 않는다.
        if (!restore)
        {
            silencedSong = -1;
            return;
        }

        var (image, channel) = MusicChannel();
        if (channel != 0)
            Marshal.GetDelegateForFunctionPointer<RequestMusicFn>(image + RequestMusic)(
                channel, silencedSong, 0, 1000, 0, 0, silencedVariant);
        TraceMusic($"게임 곡 {silencedSong} 되돌림", channel != 0);
        silencedSong = -1;
    }

    // 임시 확인용: 배경음 채널의 곡 번호(+0xC)·요청(+0x10)·대기(+0x14)·정지(+0xB0)·음성(+0xC0).
    private void TraceMusic(string what, bool ok)
    {
        var (_, channel) = MusicChannel();
        string state = channel == 0 ? "채널 없음" : string.Join(" ", new[] { 0xC, 0x10, 0x14, 0xB0, 0xC0 }.Select(o =>
            $"+{o:X}={Marshal.ReadInt32(channel + o)}"));
        File.AppendAllText(Path.Combine(Context.ModDirectory, "music-trace.log"),
            $"{DateTime.Now:HH:mm:ss.fff} {what} {(ok ? "됨" : "실패")} {state}\n");
    }

    private void ShowDreams()
    {
        if (dreamView != null || chart != null || session?.NeedsDream != true) return;

        var id = World.Protagonist?.GetComponent<OfficerComponent>()?.Id ?? 0;
        // 화면 전용 요청(RequestScreenReady)이라 전쟁 끝·교류에서는 소비되지 않고 다음 플레이어 화면까지 남는다.
        if (!CanShowDreams(World.PlayerReadyPlace, id) || PlayIntro()) return;

        var view = new GameCanvas();
        if (BeforeScene(World.PlayerReadyPlace) ||
            World.PlayerReadyPlace is PlayerReadyPlace.CouncilEntry or PlayerReadyPlace.CouncilMenu)
        {
            bool opened;
            try { opened = view.OpenCouncilPage(); }
            catch (EngineCallException) { opened = false; }
            if (!opened)
            {
                if (World.PlayerReadyPlace == PlayerReadyPlace.SaveOpening) World.RequestScreenReady();
                else StopDreamMusic();
                return;
            }
        }
        else
            view.OpenHidden();

        dreamView = view;
        dreamHero = id;
        previousDream = session.CurrentDream;

        try
        {
            BuildDreams(view);
            StartScreenMusic(S8.Titles.TitleEngineSound.Dream);
            view.RevealWithFade();
        }
        catch
        {
            CloseDreams();
            throw;
        }
    }

    private string DreamFile(string name) => Path.Combine(Context.ModDirectory, "dream", name);

    // 게임이 호출 중에 그림을 복사한다. 화면이 열린 동안 원본 배열이나 파일을 보관하지 않는다.
    internal static unsafe T LoadDreamImage<T>(string path, Func<ReadOnlySpan<byte>, T> load)
    {
        using var source = File.OpenRead(path);
        int length = checked((int)source.Length);
        using var file = MemoryMappedFile.CreateFromFile(source, null, 0, MemoryMappedFileAccess.Read,
            HandleInheritability.None, leaveOpen: true);
        using var view = file.CreateViewAccessor(0, length, MemoryMappedFileAccess.Read);

        byte* data = null;
        view.SafeMemoryMappedViewHandle.AcquirePointer(ref data);

        try
        {
            return load(new ReadOnlySpan<byte>(data + view.PointerOffset, length));
        }
        finally
        {
            view.SafeMemoryMappedViewHandle.ReleasePointer();
        }
    }

    // 카드 묶음(dream/cards.g1t)과 그 안 자리(dream/atlas.json, tools/soul-eval/dream-picker).
    private sealed record DreamAtlas(int Width, int Height, string[] Names, Dictionary<string, int[]> Regions);

    // 그리는 순서가 곧 겹치는 순서이고, 누름은 먼저 만든 칸이 이긴다. 카드 누름 칸(투명)은 확인 창보다 먼저 만들고
    // 확인 창이 열려 있는 동안 숨겨, 예·아니오가 카드 뒤에서 눌리지 않게 한다.
    private void BuildDreams(GameCanvas view)
    {
        var atlas = System.Text.Json.JsonSerializer.Deserialize<DreamAtlas>(File.ReadAllText(DreamFile("atlas.json")),
            new System.Text.Json.JsonSerializerOptions { PropertyNameCaseInsensitive = true })!;
        dreamNames = atlas.Names;
        view.Image(LoadDreamImage(DreamFile("back.g1t"), view.LoadImage), 0, 0, 1920, 1080);
        int cards = LoadDreamImage(DreamFile("cards.g1t"), view.LoadImage);

        int Region(string name)
        {
            var r = atlas.Regions[name];
            return view.LoadImageRegion(cards, atlas.Width, atlas.Height, r[0], r[1], r[2], r[3]);
        }

        for (int i = 0; i < 11; i++)
        {
            dim[i] = Region("dim" + i);
            hot[i] = Region("hot" + i);
            view.HitArea(355 + i * 110, 901, 110, 60, i);
        }

        view.HitArea(28, 465, 100, 134, Previous);
        view.HitArea(1792, 465, 100, 134, Next);
        for (int j = 0; j < 4; j++)
            slots[j] = view.Image(dim[j], DreamLayout.X(j), DreamLayout.CardTop, DreamLayout.CardWidth,
                DreamLayout.CardHeight);
        int clear = Region("clear");
        for (int j = 0; j < 4; j++)
            cardHits[j] =
            view.Image(clear, DreamLayout.X(j), DreamLayout.HitTop, DreamLayout.CardWidth, DreamLayout.HitHeight,
                action: Card + j);
        mark = view.Image(Region("mark"), 358, 952, 104, 16);
        asking = false;
        armed = -1;

        if (previousDream is { } previous)
        {
            string reason =
                session!.PendingDream == DreamReview.Fall ? "몸담았던 세력이 멸망했습니다." : "재야로 물러났습니다.";
            view.Text($"{reason} 앞으로도 같은 꿈을 품으시겠습니까?", 350, 68, 1220, 56, 26 | 0x100, palette: 1);
            view.Text($"「{dreamNames[previous]}」의 꿈을 지킨다", 690, 127, 540, 58, 27 | 0x100, palette: 36);
            view.HitArea(690, 127, 540, 58, KeepDream);
        }

        FocusDream(previousDream ?? 0);
        // 좌상단 제목: 게임 제목 띠에 「꿈 선택」 글자 그림만 끼운다(build-soul.py, 다른 화면 제목과 같은 글꼴).
        LoadDreamImage(DreamFile("caption.g1t"), bytes => World.SetHeaderCaption(bytes, raise: true));
    }

    private void FocusDream(int i)
    {
        var view = dreamView!;
        int start = DreamLayout.Start(i);

        for (int j = 0; j < 4; j++)
        {
            int k = start + j;
            bool shown = k < 11;
            view.SetVisible(slots[j], shown);
            view.SetVisible(cardHits[j], shown && !asking);
            if (!shown) continue;

            view.SetImage(slots[j], k == i ? hot[k] : dim[k]);
            view.MoveNode(slots[j], DreamLayout.X(k), k == i ? DreamLayout.RaisedTop : DreamLayout.CardTop, 160);
            view.SetPosition(cardHits[j], DreamLayout.X(k), DreamLayout.HitTop);
        }

        view.SetPosition(mark, 358 + 110 * i, 952);
        if (i != focused) armed = -1;
        focused = i;
    }

    // 같은 카드를 두 번 누르면 게임 확인 창으로 묻는다. 떠 있는 동안은 카드 누름 칸을 감춘다.
    private void AskDream()
    {
        int k = focused;
        string name = k < dreamNames.Length ? dreamNames[k] : "";
        char last = name.Length > 0 ? name[^1] : '\0';

        // 받침이 있으면(ㄹ 받침 빼고) 「으로」.
        bool batchim = last is >= '가' and <= '힣' && (last - '가') % 28 is not (0 or 8);
        string question = previousDream == k ? $"「{name}」의 꿈을 그대로 지키시겠습니까?"
            : $"그대의 꿈을 「{name}」{(batchim ? "으로" : "로")} {(previousDream.HasValue ? "바꾸시겠습니까?" : "정하시겠습니까?")}";
        var owner = dreamView;
        asking = World.Confirm(question, yes =>
        {
            if (dreamView != owner) return;

            asking = false;
            FocusDream(focused);
            if (yes && focused == k) ConfirmDream();
        });
        if (asking)
            for (int j = 0; j < 4; j++) dreamView!.SetVisible(cardHits[j], false);
    }

    private void DreamInput(ScriptEvent kind, int value)
    {
        if (kind == ScriptEvent.Closing)
        {
            // 게임이 화면을 걷었을 때(초점을 빼앗김 등). 꿈은 아직 안 정했으니 다음 차례에 다시 띄운다.
            dreamView = null;
            asking = false;
            StopDreamMusic();
            World.SetHeaderCaption(null);
            if (session!.NeedsDream || session.PendingLeadership != null) World.RequestScreenReady();

            return;
        }

        if (kind == ScriptEvent.Select)
        {
            // 마우스나 패드 커서를 올린 카드에 초점.
            if (!asking && value is >= Card
                and < Card + 4 && DreamLayout.Start(focused) + value - Card is var k && k < 11 &&
                k != focused)
                FocusDream(k);
            return;
        }

        if (kind != ScriptEvent.Click || asking) return;

        // 첫 선택은 필수다. 재선택 중 취소하면 기존 꿈을 지킬지 확인한다.
        if ((value == KeepDream || value == -1) && previousDream is { } previous)
        {
            FocusDream(previous);
            armed = -1;
            AskDream();
        }
        else if ((uint)value < 11) FocusDream(value);
        else if (value is Previous or Next) FocusDream(DreamLayout.NextPage(focused, value == Previous ? -1 : 1));
        else if (value is >= Card and < Card + 4)
        {
            int k = DreamLayout.Start(focused) + value - Card;
            if (k >= 11) return;

            if (k != focused) FocusDream(k);
            // 같은 카드를 두 번 누르면 확인 창.
            if (armed == k)
            {
                armed = -1;
                AskDream();
            }
            else armed = k;
        }
    }

    private void ConfirmDream()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id != dreamHero)
        {
            CloseDreams();
            World.RequestScreenReady();
            return;
        }

        session!.ChooseDream(dreamHero, (byte)focused);
        StopDreamMusic();
        World.SetHeaderCaption(null);

        // 페이드 퇴장은 수동 취소와 달리 Closing을 보내지 않는다.
        try { dreamView!.CloseWithFade(); }
        catch (EngineCallException) { CloseDreams(); }
        dreamView = null;
    }

    private void CloseDreams()
    {
        var view = dreamView;
        dreamView = null;
        StopDreamMusic();
        if (view is null) return;

        World.SetHeaderCaption(null);
        view.Close();
    }
}
