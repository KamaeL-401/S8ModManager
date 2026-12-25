using System.Runtime.InteropServices;

namespace S8.Scripting;

public sealed unsafe class GameCanvas
{
    private enum Command { Open, LoadImage, AddNode, SetPage, SetText, Close, PlayTitleEffect, SetImage, AnimateImage,
        IsAnimating, LoadAnimationFrame, SetVisible, RevealWithFade, LoopImage, SetIndependentImage, SyncAnimation,
        Blink, SetImageWidth, PlayWheelRim, SetPosition, LoadWheelProjection, SetWheelMotion, LoadRaisedWheel,
        SetWheelHighlights, SetGlobalBarHidden, LoadUniqueRaisedWheel, AddSlider, SetSlider, ReadSlider, StartCeremony,
        FadeCeremony, InputSlider, AddNativeImage, MoveNode, NodeRect, AddHitArea, AddParallaxImage, AddParallaxHitArea,
        RevealInk, CloseWithFade, StartMapView, MapViewFrameTime, AnswerMapDestination, TravelCommand, TrackTravelPlace,
        PrepareMapView, SetOutingBlocked, LoadImageRegion, ShowSocialList, ShowSocialCommands }

    public int Owner { get; } = Native.NewUiId();

    public void Open() => Call(Command.Open);

    public bool OpenCouncil()
    {
        int mode = 4;
        return Call(Command.Open, &mode, sizeof(int)) == 0;
    }

    /// Opens over the council as a page of its own, hidden like OpenHidden: build it, then RevealWithFade
    /// covers the council in black, shows this page and lifts the black (the way the council opens its
    /// relationship chart). Close it with CloseWithFade.
    public bool OpenCouncilPage()
    {
        int mode = 5;
        return Call(Command.Open, &mode, sizeof(int)) == 0;
    }

    public void OpenHidden()
    {
        int hidden = 1;
        Call(Command.Open, &hidden, sizeof(int));
    }

    public void OpenHiddenUnderGameDialogs()
    {
        int hidden = 7;
        Call(Command.Open, &hidden, sizeof(int));
    }

    /// Opens over the title menu without taking focus or input; only valid while
    /// handling ScriptEvent.TitleScreenShown. It closes when the title menu hides.
    public void OpenPassive()
    {
        int passive = 2;
        Call(Command.Open, &passive, sizeof(int));
    }

    /// Opens over the List dialog this mod is showing, without taking focus or input: for pictures and
    /// text beside it. Only valid while that dialog is open; false when it cannot open (another canvas is
    /// still up). Close it when the dialog closes.
    public bool OpenOverDialog()
    {
        int over = 3;
        return Call(Command.Open, &over, sizeof(int)) == 0;
    }

    /// Opens as a picture layer behind the dialogs and windows that follow, without taking focus or input:
    /// the backdrop ChronicleScript puts behind its list and result window. Only while no dialog of this mod
    /// is open; false when it cannot open. It stays until Close.
    public bool OpenBackdrop()
    {
        int backdrop = 6;
        return Call(Command.Open, &backdrop, sizeof(int)) == 0;
    }

    public void RevealWithFade() => Call(Command.RevealWithFade);

    // A compute shader that redraws one picture each frame it is drawn: t0 the picture, t1 `flow`, u0 the
    // replacement. Constant buffer b0: float4 (sine, cosine, elapsed / milliseconds, elapsed seconds), then
    // `constants` (a multiple of 16 bytes). Restarting the same picture with the same shader keeps its GPU
    // objects. hold: keep running after the time (ink that keeps flowing); otherwise the picture comes back.
    public bool RevealInk(int image, int flow, int milliseconds, ReadOnlySpan<byte> shader,
        ReadOnlySpan<byte> constants = default, bool hold = false)
    {
        if (constants.Length % 16 != 0)
            throw new ArgumentException("Shader constants must be a multiple of 16 bytes.", nameof(constants));

        byte[] request = new byte[checked(20 + constants.Length + shader.Length)];
        var header = MemoryMarshal.Cast<byte, int>(request.AsSpan(0, 20));
        header[0] = image;
        header[1] = flow;
        header[2] = milliseconds;
        header[3] = hold ? 1 : 0;
        header[4] = constants.Length;
        constants.CopyTo(request.AsSpan(20));
        shader.CopyTo(request.AsSpan(20 + constants.Length));
        fixed (byte* data = request)
            return Call(Command.RevealInk, data, request.Length) == 1;
    }

    public bool PlayRotatingProjection(int image, int milliseconds, ReadOnlySpan<byte> shader)
    {
        byte[] request = new byte[checked(2 * sizeof(int) + shader.Length)];
        var header = MemoryMarshal.Cast<byte, int>(request.AsSpan(0, 2 * sizeof(int)));
        header[0] = image;
        header[1] = milliseconds;
        shader.CopyTo(request.AsSpan(2 * sizeof(int)));
        fixed (byte* data = request)
            return Call(Command.PlayWheelRim, data, request.Length) == 1;
    }

    public void Close() => Call(Command.Close);

    /// Covers the screen in black, closes, and lifts the black over what is beneath.
    public void CloseWithFade() => Call(Command.CloseWithFade);

    public bool PlayParticleEffect(int markerImage, int sparkImage, int glowImage)
    {
        int* images = stackalloc int[] { markerImage, sparkImage, glowImage };
        return Call(Command.PlayTitleEffect, images, 3 * sizeof(int)) != 0;
    }

    public int LoadImage(ReadOnlySpan<byte> bytes)
    {
        fixed (byte* data = bytes)
            return checked((int)Call(Command.LoadImage, data, bytes.Length));
    }

    // 불러온 묶음 그림(LoadImage)의 한 영역(픽셀)을 새 그림으로. 묶음 그림의 크기를 함께 준다.
    public int LoadImageRegion(int atlas, int atlasWidth, int atlasHeight, int x, int y, int width, int height)
    {
        float* region = stackalloc float[5];
        *(int*)region = atlas;
        region[1] = (float)x / atlasWidth;
        region[2] = (float)y / atlasHeight;
        region[3] = (float)(x + width) / atlasWidth;
        region[4] = (float)(y + height) / atlasHeight;

        return checked((int)Call(Command.LoadImageRegion, region, 5 * sizeof(float)));
    }

    // 상관도의 일람(관련·관계·상황·개인·전법·특기 탭)을 이 장수들만으로 띄운다. 닫힐 때까지 화면은 남고, 닫히면 초점이 돌아온다.
    public bool ShowSocialList(IReadOnlyList<ushort> officers)
    {
        if (officers.Count is 0 or > 1000) return false;
        ushort[] ids = [.. officers];
        fixed (ushort* data = ids)
            return Call(Command.ShowSocialList, data, ids.Length * sizeof(ushort)) == 0;
    }

    public bool ShowSocialCommands(int x, int y, bool canReplace, int dismiss, int replace, int cancel, int duty)
    {
        int* args = stackalloc int[] { x, y, canReplace ? 1 : 0, dismiss, replace, cancel, duty };
        return Call(Command.ShowSocialCommands, args, 7 * sizeof(int)) == 0;
    }

    public bool ShowSocialCommands(int x, int y, bool canReplace, int dismiss, int replace, int cancel)
    {
        int* args = stackalloc int[] { x, y, canReplace ? 1 : 0, dismiss, replace, cancel };
        return Call(Command.ShowSocialCommands, args, 6 * sizeof(int)) == 0;
    }

    public int LoadAnimationFrame(ReadOnlySpan<byte> bytes)
    {
        fixed (byte* data = bytes)
            return checked((int)Call(Command.LoadAnimationFrame, data, bytes.Length));
    }

    public int Image(int image, int x, int y, int width, int height, int page = -1, int action = -1)
    {
        var spec = new NodeSpec(x, y, width, height, page, action, image, 0, 0);
        return checked((int)Call(Command.AddNode, &spec, sizeof(NodeSpec)));
    }

    public int Text(string text, int x, int y, int width, int height, int font, int page = -1, int palette = 0)
    {
        var spec = new NodeSpec(x, y, width, height, page, -1, -1, font, palette);
        byte[] request = new byte[checked(sizeof(NodeSpec) + (text.Length + 1) * sizeof(char))];

        fixed (byte* data = request)
        {
            *(NodeSpec*)data = spec;
            text.AsSpan().CopyTo(new Span<char>(data + sizeof(NodeSpec), text.Length));
            return checked((int)Call(Command.AddNode, data, request.Length));
        }
    }

    public void HitArea(int x, int y, int width, int height, int action)
    {
        int* request = stackalloc int[] { x, y, width, height, action };
        Call(Command.AddHitArea, request, 5 * sizeof(int));
    }

    public int ParallaxImage(int image, int x, int y, int width, int height, int page = -1)
        => ParallaxImage(image, x, y, width, height, page, -1);

    public int ParallaxImage(int image, int x, int y, int width, int height, int page, int action)
    {
        var spec = new NodeSpec(x, y, width, height, page, action, image, 0, 0);
        return checked((int)Call(Command.AddParallaxImage, &spec, sizeof(NodeSpec)));
    }

    public void ParallaxHitArea(int x, int y, int width, int height, int action)
    {
        int* request = stackalloc int[] { x, y, width, height, action };
        Call(Command.AddParallaxHitArea, request, 5 * sizeof(int));
    }

    public int NativeImage(int sprite, int x, int y, int width, int height, int action = -1)
    {
        int* request = stackalloc int[] { sprite, x, y, width, height, action };
        return checked((int)Call(Command.AddNativeImage, request, 6 * sizeof(int)));
    }

    public void SetPage(int page) => Call(Command.SetPage, &page, sizeof(int));

    /// <summary>
    /// Adds the game's arrow + slider control (the sortie screen's soldier row look) and returns its
    /// index. (x, y) is the left arrow's top-left corner; the control is barWidth + 77 wide and 32 high.
    /// The player drags the handle or clicks an arrow for one step; an arrow at its limit, and the
    /// whole control when minimum equals maximum, turn grey. Moves raise ScriptEvent.SliderChanged
    /// with the slider index; read the value with SliderValue.
    /// </summary>
    public int Slider(int x, int y, int barWidth, int minimum, int maximum, int value, int page = -1)
    {
        int* request = stackalloc int[] { x, y, barWidth, page, minimum, maximum, value };
        return checked((int)Call(Command.AddSlider, request, 7 * sizeof(int)));
    }

    /// <summary>Changes a slider's range and value (kept within the range) without raising an event; returns the value.</summary>
    public int SetSlider(int slider, int minimum, int maximum, int value)
    {
        int* request = stackalloc int[] { slider, minimum, maximum, value };
        return checked((int)Call(Command.SetSlider, request, 4 * sizeof(int)));
    }

    public int SliderValue(int slider) => checked((int)Call(Command.ReadSlider, &slider, sizeof(int)));

    public void EditSliderNumber(int slider) => Call(Command.InputSlider, &slider, sizeof(int));

    public void SetGlobalBarHidden(bool hidden)
    {
        int value = hidden ? 1 : 0;
        Call(Command.SetGlobalBarHidden, &value, sizeof(int));
    }

    public void SetOverlayPage(int page, int overlay)
    {
        int* request = stackalloc int[] { page, overlay };
        Call(Command.SetPage, request, 2 * sizeof(int));
    }

    public void SetVisible(int node, bool visible)
    {
        int* request = stackalloc int[] { node, visible ? 1 : 0 };
        Call(Command.SetVisible, request, 2 * sizeof(int));
    }

    public void SetImageWidth(int node, int width)
    {
        int* request = stackalloc int[] { node, width };
        Call(Command.SetImageWidth, request, 2 * sizeof(int));
    }

    public void SetPosition(int node, int x, int y)
    {
        int* request = stackalloc int[] { node, x, y };
        Call(Command.SetPosition, request, 3 * sizeof(int));
    }

    /// Slides a node to (x, y) over the given time, slow at both ends. A later move of the same
    /// node replaces this one.
    public void MoveNode(int node, int x, int y, int milliseconds)
    {
        int* request = stackalloc int[] { node, x, y, milliseconds };
        Call(Command.MoveNode, request, 4 * sizeof(int));
    }

    /// Slides an image to (x, y) and its own size from the given place and size. endImage (-1 for none)
    /// is the picture it takes once it is there.
    public void MoveNode(int node, int x, int y, int milliseconds, (int X, int Y, int Width, int Height) from,
        int endImage = -1)
    {
        int* request = stackalloc int[] { node, x, y, milliseconds, from.X, from.Y, from.Width, from.Height, endImage };
        Call(Command.MoveNode, request, 9 * sizeof(int));
    }

    /// Where an image is and how large it is drawn right now, mid-move included.
    public (int X, int Y, int Width, int Height) NodeRect(int node)
    {
        long packed = Call(Command.NodeRect, &node, sizeof(int));
        return ((int)(packed & 0xFFFF), (int)(packed >> 16 & 0xFFFF), (int)(packed >> 32 & 0xFFFF),
            (int)(packed >> 48 & 0xFFFF));
    }

    public void SetImage(int node, int image) => SetImage(node, image, independent: false);

    public void SetImage(int node, int image, bool independent)
    {
        int* request = stackalloc int[] { node, image };
        Call(independent ? Command.SetIndependentImage : Command.SetImage, request, 2 * sizeof(int));
    }

    public void AnimateImage(int node, int frameMilliseconds, ReadOnlySpan<int> frames) =>
        AnimateImage(node, frameMilliseconds, frames, loop: false);

    public void AnimateImage(int node, int frameMilliseconds, ReadOnlySpan<int> frames, bool loop)
    {
        Span<int> request = new int[2 + frames.Length];
        request[0] = node;
        request[1] = frameMilliseconds;
        frames.CopyTo(request[2..]);
        fixed (int* data = request)
            Call(loop ? Command.LoopImage : Command.AnimateImage, data, request.Length * sizeof(int));
    }

    public bool IsAnimating => Call(Command.IsAnimating) != 0;

    public bool LoadMeshProjection(int marker, ReadOnlySpan<int> materials, ReadOnlySpan<byte> mesh,
        byte[] vertexShader, byte[] pixelShader, byte[] cellShader, byte[] spreadShader, byte[] glowShader)
    {
        Command command = materials.Length switch
        {
            13 => Command.LoadWheelProjection,
            37 => Command.LoadRaisedWheel,
            39 => Command.LoadUniqueRaisedWheel,
            _ => throw new ArgumentException("Expected 13, 37 or 39 wheel materials.", nameof(materials))
        };

        int textureCount = materials.Length + 1;
        int headerSize = (textureCount + 6) * sizeof(int);
        byte[][] parts = [mesh.ToArray(), vertexShader, pixelShader, cellShader, spreadShader, glowShader];
        byte[] request = new byte[checked(headerSize + parts.Sum(part => part.Length))];

        var header = MemoryMarshal.Cast<byte, int>(request.AsSpan(0, headerSize));
        header[0] = marker;
        materials.CopyTo(header[1..textureCount]);
        int offset = headerSize;

        for (int i = 0; i < parts.Length; i++)
        {
            header[textureCount + i] = parts[i].Length;
            parts[i].CopyTo(request, offset);
            offset += parts[i].Length;
        }

        fixed (byte* data = request)
            return Call(command, data, request.Length) == 1;
    }

    public bool StartCeremony(int marker, int rim, int center, int board, byte[] mesh,
        byte[] vertexShader, byte[] pixelShader)
    {
        byte[][] parts = [mesh, vertexShader, pixelShader];
        byte[] request = new byte[checked(7 * sizeof(int) + parts.Sum(part => part.Length))];
        var header = MemoryMarshal.Cast<byte, int>(request.AsSpan(0, 7 * sizeof(int)));
        header[0] = marker;
        header[1] = rim;
        header[2] = center;
        header[3] = board;

        int offset = 7 * sizeof(int);
        for (int i = 0; i < parts.Length; i++)
        {
            header[4 + i] = parts[i].Length;
            parts[i].CopyTo(request, offset);
            offset += parts[i].Length;
        }

        fixed (byte* data = request)
            return Call(Command.StartCeremony, data, request.Length) == 1;
    }

    public void FadeCeremony() => Call(Command.FadeCeremony);

    /// Map render test: draws the .s8map file (tools/map-view/export_map.py) each frame in place of the marker
    /// picture. 0 on success, otherwise the step that failed.
    public int StartMapView(int marker, byte[] vertexShader, byte[] pixelShader, string path)
    {
        int pathBytes = (path.Length + 1) * sizeof(char);
        byte[] request = new byte[checked(4 * sizeof(int) + vertexShader.Length + pixelShader.Length + pathBytes)];
        var header = MemoryMarshal.Cast<byte, int>(request.AsSpan(0, 4 * sizeof(int)));
        header[0] = marker;
        header[1] = vertexShader.Length;
        header[2] = pixelShader.Length;
        header[3] = pathBytes;

        int offset = 4 * sizeof(int);
        vertexShader.CopyTo(request, offset);
        pixelShader.CopyTo(request, offset + vertexShader.Length);
        MemoryMarshal.AsBytes(path.AsSpan()).CopyTo(request.AsSpan(offset + vertexShader.Length + pixelShader.Length));
        fixed (byte* data = request)
            return checked((int)Call(Command.StartMapView, data, request.Length));
    }

    /// Asks the native side to build the map file's textures and buffers on a worker thread ahead of time, so
    /// StartMapView does not stall the game. Needs no open canvas; StartMapView builds them itself if not ready.
    public static void PrepareMapView(string path) => PrepareMapView(path, 1);

    public static void PrepareMapView(string path, int grade)
    {
        string text = path + '\0';
        fixed (char* data = text)
            Native.Call(Operation.Canvas, checked((ulong)(grade + 2)), (long)Command.PrepareMapView, data,
                checked((uint)(text.Length * sizeof(char))));
    }

    /// Answers OutingBlockQuery: greys out the gate's 「외출」 and shows the campaign reason on hover. Needs no open canvas.
    public static void SetOutingBlocked(bool blocked)
    {
        int value = blocked ? 1 : 0;
        Native.Call(Operation.Canvas, 1, (long)Command.SetOutingBlocked, &value, sizeof(int));
    }

    /// Average time between map frames, in microseconds (-1 when no map is drawn).
    public bool AnswerMapDestination(bool yes)
    {
        int answer = yes ? 1 : 0;
        return Call(Command.AnswerMapDestination, &answer, sizeof(int)) == 1;
    }

    /// Asks or tells the outing map (TravelCommand in map_controller.h).
    public int TravelCall(int command, int value = 0)
    {
        int* request = stackalloc int[] { command, value };
        return checked((int)Call(Command.TravelCommand, request, 2 * sizeof(int)));
    }

    /// Keeps a node at a place on the outing map: 0 the rider, 1 the destination, 100 + city a city.
    public void TrackTravelPlace(int node, int place, int dx, int dy)
    {
        int* request = stackalloc int[] { node, place, dx, dy };
        Call(Command.TrackTravelPlace, request, 4 * sizeof(int));
    }

    public int MapViewFrameMicroseconds => checked((int)Call(Command.MapViewFrameTime));

    public void SetWheelHighlights(ulong acquired, int equipped)
    {
        uint* request = stackalloc uint[] { (uint)acquired, (uint)(acquired >> 32), (uint)equipped };
        Call(Command.SetWheelHighlights, request, 3 * sizeof(uint));
    }

    public void SetWheelMotion(int start, int delta = 0, int milliseconds = 0)
    {
        int* request = stackalloc int[] { start, delta, milliseconds };
        Call(Command.SetWheelMotion, request, 3 * sizeof(int));
    }

    public void SyncAnimation(int node, ReadOnlySpan<int> frames)
    {
        Span<int> request = stackalloc int[1 + frames.Length];
        request[0] = node;
        frames.CopyTo(request[1..]);
        fixed (int* data = request)
            Call(Command.SyncAnimation, data, request.Length * sizeof(int));
    }

    public void Blink(int node, int milliseconds)
    {
        int* request = stackalloc int[] { node, milliseconds };
        Call(Command.Blink, request, 2 * sizeof(int));
    }

    public void SetText(int node, string text)
    {
        byte[] request = new byte[checked(sizeof(int) + (text.Length + 1) * sizeof(char))];
        fixed (byte* data = request)
        {
            *(int*)data = node;
            text.AsSpan().CopyTo(new Span<char>(data + sizeof(int), text.Length));
            Call(Command.SetText, data, request.Length);
        }
    }

    private long Call(Command command, void* data = null, int bytes = 0) =>
        Native.Call(Operation.Canvas, (ulong)Owner, (long)command, data, checked((uint)bytes));

    [StructLayout(LayoutKind.Sequential)]
    private readonly record struct NodeSpec(int X, int Y, int Width, int Height, int Page, int Action,
        int Image, int Font, int Palette);
}
