using System.IO.Compression;
using S8.Scripting;

namespace S8.Titles;

// 시작 화면 오른쪽 아래의 풍운 로고. 시작 화면이 보일 때마다 입력을 받지 않는 덧그림으로 연다.
// 로고 텍스처는 tools/pungun-logo/build_logo.py 가 docs/design/pungun-logo.png 로 만든다.
public sealed partial class TitleMod
{
    // 512x256 텍스처를 1920x1080 화면에서 이 크기로 그린다.
    private const int StartLogoWidth = 372, StartLogoHeight = 186;
    private const int StartLogoRightMargin = 36, StartLogoBottomMargin = 28;

    private GameCanvas? startLogoCanvas;
    private GameCanvas? reformCanvas;
    private int reformBloom = -1;
    private int reformEntry = -1;
    private int reformDetail;
    private int reformStatus;
    // 설명판의 효과 줄(technique-balance.json 에서 그 기법의 효과를 한 줄씩).
    private readonly int[] reformEffectLines = new int[ReformEffectLineCount];
    private const int ReformEffectLineCount = 22, ReformEffectLineHeight = 19;
    private int reformUnlockButton;
    private int[] reformUnlockImages = [];
    private int reformGlow;
    private int reformShowingDetail = -1;
    // 먹 셰이더(reform-ink)와 꽃 셰이더(reform-bloom), 나무 흐름 그림, 설명창 먹 그림과 그 칸.
    private byte[] reformInkShader = [], reformBloomShader = [];
    private int reformTreeFlow, reformTopFlow, reformPanelFlow;
    private int reformPanelInk, reformPanelBody;
    private TitleMusic? reformMusic;
    private readonly Dictionary<int, (int Pane, int Image)> reformBranches = [];
    private readonly Dictionary<int, int> reformMarkers = [];
    private ZipArchive? reformIcons;
    private int[]? reformGlowFrames;
    private TechniqueStock reformStock = new();
    private string? reformAction;
    private readonly Dictionary<int, int> reformDetails = [];
    private readonly Dictionary<int, (int Pane, int Normal, int Focus)> reformAvailable = [];
    private readonly Dictionary<(int Index, bool Active), int> reformLabels = [];
    private readonly HashSet<(int Index, bool Active)> reformPath = [];
    // 선행 연결선(기법, 몇째 선행) → 칸. 이름표 경로와 함께 보인다.
    private readonly Dictionary<(int Index, int Require), int> reformLinks = [];
    private readonly HashSet<(int Index, int Require)> reformLinkPath = [];
    private int reformFocused = -1;
    private int reformPinned = -1;
    private int reformHovered = -1;
    // tools/scheme-title/build_reform_preview.py 가 쓰는 nodes.json 한 줄.
    // Parts: 송이마다 [칸 안 x, y, 너비, 높이, 모음 x, y, 시작 크기, 시작 시각, 중심 x, y, 나타나기, 사인 상한].
    // Order: 나무 먹이 이 기법에 닿는 순서(0~1). Branch·BranchOrder: 이 기법으로 오는 가지 조각의 화면 칸과 순서 구간.
    private sealed record ReformNode(string Key, int[] Position, string Name, string[] Requires, int[] Bloom,
        float[][] Parts, int[] Kit, float Order, int[]? Branch = null, float[]? BranchOrder = null,
        int LabelShift = 0, int DetailExtra = 0, int PanelHeight = 0, int[][]? Links = null)
    {
        // 세력 고유 기법으로 바뀐 노드면 그 그림 폴더(reform-bloom/unique/<Art>). 아니면 null(노드 번호 그림).
        public string? Art { get; init; }
    }

    // 고유 기법 설명판 그림의 자리 값(build_unique_nodes.py 가 그림 옆에 둔다).
    private sealed record UniqueNodeLayout(int DetailExtra, int PanelHeight, int LabelShift);

    // 삼국지 토탈워 먹 재질 값. Rate 는 화면 애니메이션이 재질 시각을 1초에 올리는 양이다.
    private sealed record InkLook(float Rate, float Duration, float Falloff, float NoiseScale, float NoiseSpeed,
        float NoiseIntensity, float FlowPower, float DriftX, float DriftY, float FlowStart, float FlowEnd,
        float Specular, float[] Thick, float[] Thin,
        float ThinFalloff = 0, float ThinSpeed = 1, float ThinOpacity = 0, float ThinFade = 0);

    // 나무(tree): 0→100 을 20초에.  설명창·메뉴 먹판: 0→100 을 5초에.
    private static readonly InkLook TreeInk = new(5, 35, 40, 2, 0.01f, 0.05f, 0.7f, -0.6f, 0.6f, 10, 0.01f,
        0.16f, [0.02f, 0, 0.04f], [0.02f, 0.005f, 0.01f]);
    private static readonly InkLook PanelInk = new(20, 15, 70, 1.2f, 0.03f, 0.06f, 0.2f, 0, 1, 30, 0.1f,
        0.7f, [0.02f, 0, 0.02f], [0.05f, 0.025f, 0.01f]);
    private static readonly InkLook MenuInk = new(20, 25, 50, 1, 0.1f, 0.06f, 0.1f, -0.5f, 0.5f, 10, 0.01f,
        0.16f, [0.02f, 0, 0.04f], [0.02f, 0.005f, 0.01f]);
    // 원작 영상: 시행을 누르면 가지가 약 1초에 자식까지 번지고, 자식 표식은 약 2초 뒤 열린 색이 된다.
    private const float BranchUnlockRate = 35, ChildReadyDelay = 1.6f, MarkerFade = 0.3f;
    // 설명창 먹 칸(화면): 원화 1024x1200 비율 그대로 280 폭.
    // 판 아래쪽(판 안 x 약 97~177, y 약 478~557)은 11PK 특수 시설 건물 아이콘 자리로 비워 둔다(2026-11-26 결정).
    // 설명 글은 그 위에서 끝나야 하고, 먹 그림(panel-ink.g1t)도 이 배치를 기준으로 그렸다.
    private const int ReformPanelHeight = 600;
    private static readonly int[] ReformPanel = [1600, 56, 320, ReformPanelHeight];
    // 개방서 권수 도장 (x, y, 한 변).
    private static readonly int[] BookSeal = [1018, 22, 54];
    private const int BookSealGap = 18;
    // 설명 글자 그림(364x450 을 0.813 배)의 화면 높이.
    private const int ReformDetailHeight = 366;
    // 설명창을 내릴 때의 거리: 아래 끝이 화면 아래에서 40 위에 오게.
    private const int ReformPanelDrop = 1080 - 40 - ReformPanelHeight - 56;
    // 나무 그림(1920 폭)을 1952 폭으로 펴서 시점이 좌우로 움직여도(최대 15) 그림 가장자리가 보이지 않게 한다.
    // 움직이는 칸의 가로 좌표는 모두 이것으로 옮긴다.
    private static int Wx(int x) => (int)MathF.Round((x - 960) * (1952f / 1920f) + 960);
    // 원작 값 그대로면 이 화면 크기에서 먹 가장자리 일렁임과 결의 흐름이 지나치게 크다. 둘 다 이 몫만 쓴다.
    private const float InkWobble = 0.4f;

    // 셰이더 상수(reform-ink.hlsl 의 Timing~Rect). 방식 2 는 Rect.x 가 드러나는 초다.
    private static byte[] InkConstants(InkLook look, float delay = 0, float mapMin = 0, float mapMax = 1,
        float height = 1, int mode = 0, float[]? rect = null)
    {
        rect ??= [0, 0, 1, 1];
        float[] values =
        [
            look.Rate, look.Duration, 1, delay,
            look.Falloff, look.ThinFalloff, look.ThinSpeed, look.ThinOpacity,
            look.NoiseScale, look.NoiseSpeed, look.NoiseIntensity * InkWobble, look.FlowPower * InkWobble,
            look.DriftX, look.DriftY, look.FlowStart, look.FlowEnd,
            look.Thick[0], look.Thick[1], look.Thick[2], look.Specular,
            look.Thin[0], look.Thin[1], look.Thin[2], look.ThinFade,
            mapMin, mapMax, height, mode,
            rect[0], rect[1], rect[2], rect[3],
        ];
        return System.Runtime.InteropServices.MemoryMarshal.AsBytes(values.AsSpan()).ToArray();
    }

    // 셰이더의 Front 와 같은 식. 앞선은 255 - 경계 폭/2 까지만 오른다.
    private static float InkFront(InkLook look, float time)
    {
        float x = MathF.Min(time / look.Duration, 1);
        float eased = 1 - (1 - x) * (1 - x);
        float settled = eased * eased;
        return (settled + (1 - settled) * MathF.Sin(MathF.Min(x, 1.571f))) * 255 - look.Falloff * 0.5f;
    }

    // 먹 앞선이 순서 order(0~1)에 닿는 초. 끝까지 닿지 않는 순서는 앞선이 거의 다 찬 때로 본다.
    private static float InkArrival(InkLook look, float order)
    {
        float target = MathF.Min(order * 255, InkFront(look, look.Duration) - 10);
        float low = 0, high = look.Duration;
        for (int step = 0; step < 24; step++)
        {
            float middle = (low + high) / 2;
            if (InkFront(look, middle) >= target) high = middle; else low = middle;
        }
        return high / look.Rate;
    }

    // 꽃 셰이더 상수(reform-bloom.hlsl 의 Info, Kit, Rect[40], Cell[40], Shape[40]).
    private static byte[] BloomConstants(ReformNode node, float delay, bool separateStamp)
    {
        const int MaxParts = 40;
        var values = new float[8 + MaxParts * 12];
        values[0] = node.Parts.Length - (separateStamp ? 1 : 0);
        values[1] = node.Bloom[2];
        values[2] = node.Bloom[3];
        values[3] = delay;
        values[4] = node.Kit[0];
        values[5] = node.Kit[1];
        values[6] = 0.5f;
        values[7] = 4;
        for (int i = 0; i < node.Parts.Length; i++)
            for (int k = 0; k < 4; k++)
            {
                values[8 + i * 4 + k] = node.Parts[i][k];
                values[8 + MaxParts * 4 + i * 4 + k] = node.Parts[i][4 + k];
                values[8 + MaxParts * 8 + i * 4 + k] = node.Parts[i][8 + k];
            }
        return System.Runtime.InteropServices.MemoryMarshal.AsBytes(values.AsSpan()).ToArray();
    }
    private ReformNode[] reformNodes = [];
    private int reformBalance;
    // 오른쪽 위 단추는 게임 것(평정 화면 오른쪽 위와 같은 그림)이다: 보통·밝음 두 장을 겹쳐 두고 보이기만 바꾼다.
    private (int Plain, int Lit) reformHelpButton, reformAcademyButton, reformBackButton;
    private int reformGuide;
    private bool reformHelpOpen;
    // ≡ 는 기법 정보(세력의 개방 현황), ? 는 도움말(쓰는 법)을 연다. 둘은 같은 자리에 번갈아 뜬다.
    private int reformInfo;
    private int[] reformInfoLines = [];
    private bool reformAcademyOpen;

    private ReformNode[] commonReformNodes = [];

    // 공통 기법 노드(모든 세력이 같다).
    private ReformNode[] CouncilReformNodes()
    {
        if (commonReformNodes.Length == 0)
            commonReformNodes = System.Text.Json.JsonSerializer.Deserialize<ReformNode[]>(
                File.ReadAllText(Path.Combine(Context.ModDirectory, "reform-bloom", "nodes.json")))!;
        return commonReformNodes;
    }

    // 세력이 보는 노드: 고유 기법이 대표 기법 노드를 차지하고, 그 노드를 선행으로 둔 기법은 고유 기법을 선행으로 본다.
    // 창업 세력은 고른 고유 기법 하나만 그 자리를 차지한다(고르기 전에는 공통 기법 그대로).
    private ReformNode[] ReformNodesFor(TechniqueStock? stock)
    {
        var nodes = CouncilReformNodes();
        foreach (var unique in techniqueBalance.UniquesFor(stock))
        {
            string replaced = unique.Value.Replaces!;
            string art = unique.Value.Art!;
            string layoutPath = Path.Combine(Context.ModDirectory, "reform-bloom", "unique", art, "layout.json");
            if (!File.Exists(layoutPath))
                continue; // 그림이 아직 없는 고유 기법은 화면에 내지 않는다.
            var layout = System.Text.Json.JsonSerializer.Deserialize<UniqueNodeLayout>(File.ReadAllText(layoutPath));
            nodes = [.. nodes.Select(node => node.Key == replaced
                ? node with
                {
                    Key = unique.Key, Name = unique.Value.Name ?? node.Name, Art = art,
                    DetailExtra = layout?.DetailExtra ?? node.DetailExtra, PanelHeight = layout?.PanelHeight ?? node.PanelHeight,
                    LabelShift = layout?.LabelShift ?? node.LabelShift,
                }
                : node.Requires.Contains(replaced)
                    ? node with { Requires = [.. node.Requires.Select(key => key == replaced ? unique.Key : key)] }
                    : node)];
        }
        return nodes;
    }

    // 기법 표식(대기·개방 가능·꽃)을 원래보다 조금 크게 그린다. 자리는 가운데를 그대로 두고 키운다.
    private const float ReformMarkerScale = 1.15f;
    private const int UniqueGlowSize = 112;

    private static (int X, int Y, int W, int H) Grown(int x, int y, int width, int height)
    {
        int w = (int)MathF.Round(width * ReformMarkerScale), h = (int)MathF.Round(height * ReformMarkerScale);
        return (x - (w - width) / 2, y - (h - height) / 2, w, h);
    }

    // 노드 그림 파일: 고유 기법 노드는 제 폴더의 그림, 나머지는 노드 번호 그림(예: ready-07.g1t).
    private string ReformArt(string prefix, int index) => reformNodes[index].Art is { } art
        ? Path.Combine(Context.ModDirectory, "reform-bloom", "unique", art, prefix + ".g1t")
        : Path.Combine(Context.ModDirectory, "reform-bloom", $"{prefix}-{index:00}.g1t");

    private byte[] ReadReformIcon(string state, int index)
    {
        string entry = reformNodes[index].Art is { } art
            ? $"unique/{art}/{state}.g1t" : $"{state}-{index:00}.g1t";
        return reformIcons?.GetEntry(entry) is { } icon
            ? ReadPackedTexture(icon) : textures.Read(ReformArt(state, index));
    }

    private static byte[] ReadPackedTexture(ZipArchiveEntry entry)
    {
        var bytes = new byte[checked((int)entry.Length)];
        using var stream = entry.Open();
        stream.ReadExactly(bytes);
        return bytes;
    }

    private void OpenCouncilReforms()
    {
        string folder = Path.Combine(Context.ModDirectory, "reform-bloom");
        ProbeSchemeBattle("평정 기법 화면 요청");
        CouncilReformNodes();
        // 창업 세력: 주인공이 군주이면 고유 기법부터 고르고, 아니면 AI 가 정해 둔다.
        if (PlayerForce() is byte founder)
        {
            var research = LoadResearch();
            if (OpenFoundingChoice(founder, research.Techniques.GetValueOrDefault(founder)))
                return;
            if (!ReferenceEquals(FillAiFoundings(research), research))
                RefreshTechniqueBonuses(LoadResearch());
        }
        var view = new GameCanvas();
        // 평정실 위에 겹쳐 그리지 않고 상관도처럼 검게 덮고 넘어가는 별도 화면으로 연다.
        if (!view.OpenCouncilPage())
            return;
        ProbeSchemeBattle("평정 기법 화면 열림");
        reformCanvas = view;
        reformHovered = -1;
        reformIcons?.Dispose();
        string iconPack = Path.Combine(folder, "node-icons.zip");
        reformIcons = File.Exists(iconPack) ? ZipFile.OpenRead(iconPack) : null;
        // 기법 화면 동안만 삼국지 12 시작 화면 곡으로 바꾸고, 닫으면 게임 곡으로 돌린다.
        reformMusic?.Dispose();
        reformMusic = TitleMusic.Start(null, TitleEngineSound.Technique);
        ProbeSchemeBattle($"기법 화면 곡 {(reformMusic is null ? "못 틈" : "틈")}");
        view.SetGlobalBarHidden(true);
        var force = PlayerForce();
        reformStock = force is byte id ? LoadResearch().Techniques.GetValueOrDefault(id) ?? new() : new();
        reformNodes = ReformNodesFor(reformStock);
        var opened = (reformStock.Opened ?? []).ToHashSet();
        reformAction = null;
        if (SchemeContext() is { } context)
        {
            var city = CityAffiliationOf(context.City);
            if (city.LordId == context.Officer)
                reformAction = "개방 가능";
            else if (city.GovernorId == context.Officer || city.DistrictLeaderId == context.Officer)
                reformAction = "주군에게 건의 가능";
        }
        byte[] Read(string name) => textures.Read(Path.Combine(folder, name));
        string shaders = Path.Combine(Context.ModDirectory, "assets", "shaders");
        reformInkShader = File.ReadAllBytes(Path.Combine(shaders, "reform-ink.cs.cso"));
        reformBloomShader = File.ReadAllBytes(Path.Combine(shaders, "reform-bloom.cs.cso"));
        reformTreeFlow = view.LoadAnimationFrame(Read("tree-flow.g1t"));
        reformTopFlow = view.LoadAnimationFrame(Read("top-flow.g1t"));
        reformPanelFlow = view.LoadAnimationFrame(Read("panel-flow.g1t"));

        // 나무 먹 그림은 셰이더가 매 장면 먹으로 바꿔 그린다(끝나지 않는 흐름).
        // 종이는 고정 칸으로 둔다: 시차 칸은 일반 칸 위에 그려져 제목·메뉴·설명창을 덮는다.
        int paper = view.LoadImage(Read("paper.g1t"));
        view.Image(paper, 0, 0, 1920, 1080);
        int tree = view.LoadImage(Read("tree-ink.g1t"));
        reformEntry = view.ParallaxImage(tree, Wx(0), 0, Wx(1920) - Wx(0), 1080);
        ProbeSchemeBattle("나무 먹 칸 배치");
        if (!view.RevealInk(tree, reformTreeFlow, 60_000, reformInkShader, InkConstants(TreeInk), hold: true))
            ProbeSchemeBattle("나무 먹 재질 시작 실패");
        ProbeSchemeBattle("나무 먹 재질 시작");

        // 선행이 다 열린 기법의 가지는 진한 먹 조각을 덧그린다. 나무와 같은 시각에 같이 번진다.
        reformBranches.Clear();
        reformMarkers.Clear();
        for (int index = 0; index < reformNodes.Length; index++)
        {
            var node = reformNodes[index];
            if (node.Branch is not { } spot)
                continue;
            int image = view.LoadImage(Read($"branch-{index:00}.g1t"));
            reformBranches[index] = (view.ParallaxImage(image, Wx(spot[0]), spot[1], Wx(spot[0] + spot[2]) - Wx(spot[0]), spot[3]), image);
            bool reachable = node.Requires.All(opened.Contains);
            view.SetVisible(reformBranches[index].Pane, reachable);
            if (reachable)
                RevealBranch(view, index, unlocking: false);
        }
        ProbeSchemeBattle($"가지 조각 {reformBranches.Count}개 배치");
        reformLinks.Clear();
        // 세력 고유 기법은 표식 뒤에 금빛 글로우를 깐다(표식·꽃보다 먼저 만들어 아래에 그린다).
        // 반복 애니메이션은 화면마다 한 칸뿐이고 선택 테두리가 쓰므로, 글로우는 멈춘 그림 한 장으로 둔다.
        string glowPath = Path.Combine(folder, "unique", "glow.g1t");
        for (int index = 0; index < reformNodes.Length; index++)
        {
            var node = reformNodes[index];
            if (node.Art is null || !textures.Exists(glowPath))
                continue;
            view.ParallaxImage(view.LoadImage(textures.Screen(glowPath)), Wx(node.Position[0]) + 17 - UniqueGlowSize / 2,
                node.Position[1] + 17 - UniqueGlowSize / 2, UniqueGlowSize, UniqueGlowSize);
        }
        // 표식은 먹 앞선이 닿을 때 나타난다. 열린 기법은 그 뒤에 꽃이 핀다.
        for (int index = 0; index < reformNodes.Length; index++)
        {
            var node = reformNodes[index];
            float arrival = InkArrival(TreeInk, node.Order);
            if (opened.Contains(node.Key))
            {
                ShowReformFlowers(view, index, arrival + 0.4f);
                continue;
            }
            var (x, y, w, h) = Grown(Wx(node.Position[0]) - 15, node.Position[1] - 7, 64, 64);
            bool reachable = node.Requires.All(opened.Contains);
            int markerImage = view.LoadImage(ReadReformIcon(reachable ? "ready" : "muted", index));
            reformMarkers[index] = view.ParallaxImage(markerImage, x, y, w, h);
            RevealMarker(view, markerImage, arrival);
            if (reachable && reformStock.Books > 0 && reformAction is not null)
                AddAvailableReform(view, index, arrival);
        }
        ProbeSchemeBattle("기법 나무 그림 배치");
        int hit = view.LoadImage(textures.Screen(Path.Combine(folder, "hit.g1t")));
        var glowSize = Grown(0, 0, 48, 48);
        reformGlow = view.ParallaxImage(hit, 0, 0, glowSize.W, glowSize.H, page: 0);
        view.SetVisible(reformGlow, false);
        string role = reformAction == "개방 가능" ? "ruler" : "governor";
        reformUnlockImages = new[] { "active", "hover", "down" }.Select(face =>
            view.LoadImage(textures.Screen(Path.Combine(folder, $"unlock-{role}-{face}.g1t")))).ToArray();
        reformUnlockButton = view.ParallaxImage(reformUnlockImages[0], 0, 0, 130, 40, 0, reformNodes.Length + 5);
        view.SetVisible(reformUnlockButton, false);
        reformShowingDetail = -1;
        // 설명창: 붓 한 획 먹(설명창 원화를 제 비율로), 그 위에 먹이 닿은 곳만 보이는 글자.
        reformPanelInk = view.LoadImage(Read("panel-ink.g1t"));
        reformPanelBody = view.Image(reformPanelInk, ReformPanel[0], ReformPanel[1], ReformPanel[2], ReformPanel[3]);
        view.SetVisible(reformPanelBody, false);
        reformDetail = view.Image(hit, 1624, 64, 296, ReformDetailHeight);
        view.SetVisible(reformDetail, false);
        reformStatus = view.Text(" ", 1697, 400, 210, 28, 17);
        view.SetVisible(reformStatus, false);
        for (int line = 0; line < ReformEffectLineCount; line++)
        {
            reformEffectLines[line] = view.Text(" ", 1697, 400, 210, 24, 15);
            view.SetVisible(reformEffectLines[line], false);
        }
        int headingInk = view.LoadImage(textures.Screen(Path.Combine(folder, "heading-ink.g1t")));
        // 왼쪽 위 제목은 게임의 제목 칸에 「기법」 붓글씨를 얹는다(평정 화면에는 제목이 없어 올려 달라고 한다).
        string caption = Path.Combine(Context.ModDirectory, "assets", "textures", "technique-caption.g1t");
        if (textures.Exists(caption))
            World.SetHeaderCaption(textures.Read(caption), raise: true);
        if (force.HasValue)
        {
            int seal = view.LoadImage(textures.Screen(Path.Combine(folder, "book-seal.g1t")));
            // 개방서 판: 공방 연구가 네 자리/네 자리가 되어도 먹 안에 들도록 넉넉히 둔다.
            // 글자 묶음(가장 긴 줄 「공방 연구  1000/1000」 폭)과 도장을 한 덩어리로 판 가운데(972)에 놓는다.
            // 글자 폭은 화면에서 잰 값: 「기법 개방서」(21) 102, 「공방 연구  」(14) 79 + 숫자·빗금 한 자 6.7.
            string research = $"공방 연구  {reformStock.Points}/{SchemeResearch.BookPoints}";
            int ResearchWidth(string line) => 79 + (int)MathF.Round((line.Length - 7) * 6.7f);
            int column = ResearchWidth($"공방 연구  {SchemeResearch.BookPoints}/{SchemeResearch.BookPoints}");
            int left = 972 - (column + BookSealGap + BookSeal[2]) / 2;
            view.Image(headingInk, 822, 0, 300, 104);
            view.Text("기법 개방서", left + (column - 102) / 2, 20, 130, 34, 21);
            view.Text(research, left + (column - ResearchWidth(research)) / 2, 58, 160, 24, 14);
            BookSeal[0] = left + column + BookSealGap;
            view.Image(seal, BookSeal[0], BookSeal[1], BookSeal[2], BookSeal[2]);
            reformBalance = view.Text(" ", 0, 0, 48, 30, 21, palette: 0);
            PlaceBookCount(view, reformStock.Books);
        }
        reformHelpOpen = false;
        reformGuide = view.Image(view.LoadImage(textures.Screen(Path.Combine(folder, "reform-guide.g1t"))), 1660, 124, 260, 342);
        view.SetVisible(reformGuide, false);
        reformAcademyOpen = false;
        reformInfo = view.Image(view.LoadImage(textures.Screen(Path.Combine(folder, "reform-info.g1t"))), 1660, 124, 260, 342);
        view.SetVisible(reformInfo, false);
        // 창 그림(512 정사각을 260×342 로 보인다)의 제목 칸 붉은 막대 오른쪽, 구분선(화면 198) 아래.
        reformInfoLines = new[] { view.Text("기법 정보", 1700, 148, 200, 34, 24) }
            .Concat(Enumerable.Range(0, 5).Select(line => view.Text(" ", 1676, 212 + line * 32, 228, 28, 19))).ToArray();
        ShowReformInfo(view, false);
        CreateReformFacility(view, hit, folder);
        // 000_cmn 조각: 000_btn_sys_info_0·1(0x176·0x177), 000_btn_sys_help_0·1(0x170·0x171).
        reformAcademyButton = GameButton(view, 0x176, 1786, 14, 56, 56, reformNodes.Length + 3);
        reformHelpButton = GameButton(view, 0x170, 1850, 14, 56, 56, reformNodes.Length + 2);
        // 아래 가운데 「뒤로」: 상관도·기술 화면과 같은 팔각 바탕에 「뒤로」 글자(000_btn_dlg_txt_back_0, 0x482)를
        // 제 비율로 얹는다. 글자 그림을 바탕 크기로 늘리면 네모 바탕이 드러난다.
        reformBackButton = GameButton(view, ReformBackBase, 915, 958, 90, 90, 1);
        view.NativeImage(0x482, 922, 974, 76, 60);
        // 먹판 그림은 먹 재료(순서·결·모양)라 셰이더가 계속 그려야 한다(hold).
        if (force.HasValue)
            view.RevealInk(headingInk, reformTopFlow, 60_000, reformInkShader, InkConstants(MenuInk), hold: true);
        // 표식 입력은 나무가 대부분 드러난 뒤에 받는다.
        view.AnimateImage(reformEntry, 1500, [tree, tree]);
        view.RevealWithFade();
        ProbeSchemeBattle("기법 화면 구성 완료");
    }

    // 000_btn_dlg_base_0·1: 상관도·기술 화면 아래 가운데의 붉은 팔각 바탕(보통·밝음).
    private const int ReformBackBase = 0x70;

    // 글자 칸은 왼쪽 맞춤이다. 자릿수만큼 당겨 숫자를 도장 가운데에 놓는다(21 크기 숫자 한 자 폭 약 11, 높이 약 22).
    private void PlaceBookCount(GameCanvas view, int books)
    {
        string text = books.ToString();
        view.SetText(reformBalance, text);
        view.SetPosition(reformBalance, BookSeal[0] + BookSeal[2] / 2 - text.Length * 11 / 2,
            BookSeal[1] + BookSeal[2] / 2 - BookCountRise);
    }
    private const int BookCountRise = 14;

    // 기법 정보 창: 세력의 개방 현황을 지금 값으로 채운다.
    private void ShowReformInfo(GameCanvas view, bool shown)
    {
        view.SetVisible(reformInfo, shown);
        foreach (int line in reformInfoLines)
            view.SetVisible(line, shown);
        if (!shown)
            return;
        var opened = (reformStock.Opened ?? []).ToHashSet();
        int ready = reformNodes.Count(node => !opened.Contains(node.Key) && node.Requires.All(opened.Contains));
        string[] text =
        [
            $"개방한 기법  {opened.Count}/{reformNodes.Length}",
            $"열 수 있는 기법  {ready}개",
            $"기법 개방서  {reformStock.Books}권",
            $"공방 연구  {reformStock.Points}/{SchemeResearch.BookPoints}",
            reformAction ?? "개방 권한 없음",
        ];
        for (int line = 0; line < text.Length; line++)
            view.SetText(reformInfoLines[line + 1], text[line]);
    }

    private static (int Plain, int Lit) GameButton(GameCanvas view, int sprite, int x, int y, int width, int height, int action)
    {
        int lit = view.NativeImage(sprite + 1, x, y, width, height, action);
        int plain = view.NativeImage(sprite, x, y, width, height, action);
        view.SetVisible(lit, false);
        return (plain, lit);
    }

    private static void LightButton(GameCanvas view, (int Plain, int Lit) button, bool lit)
    {
        view.SetVisible(button.Plain, !lit);
        view.SetVisible(button.Lit, lit);
    }

    private void RefreshAvailableReforms(GameCanvas view, HashSet<string> opened)
    {
        for (int index = 0; index < reformNodes.Length; index++)
        {
            var node = reformNodes[index];
            bool available = reformStock.Books > 0 && reformAction is not null &&
                !opened.Contains(node.Key) && node.Requires.All(opened.Contains);
            if (reformAvailable.TryGetValue(index, out var existing))
                view.SetVisible(existing.Pane, available);
            else if (available)
                AddAvailableReform(view, index, 0);
        }
    }

    // 개방 가능 표식(강조 테두리)을 delay 초 뒤에 드러낸다. 화면에 들어올 때는 먹 앞선이 닿는 때다.
    private void AddAvailableReform(GameCanvas view, int index, float delay)
    {
        var node = reformNodes[index];
        int image = view.LoadImage(ReadReformIcon("available", index));
        int focus = view.LoadAnimationFrame(ReadReformIcon("focus", index));
        // 다른 표식(64 칸에 40 화소)과 같은 40 화소로: 그림이 128 칸 중 106 이라 48 칸에 그린다.
        var spot = Grown(Wx(node.Position[0]) - 7, node.Position[1] - 7, 48, 48);
        reformAvailable[index] = (view.ParallaxImage(image, spot.X, spot.Y, spot.W, spot.H), image, focus);
        if (delay > 0)
            RevealMarker(view, image, delay);
    }

    // 기법의 꽃을 delay 초 뒤에 0.5초 동안 피운다. 끝나면 open 그림(마지막 장면)이 그대로 남는다.
    private (int Pane, int Image) ShowReformFlowers(GameCanvas view, int index, float delay)
    {
        var node = reformNodes[index];
        var bounds = node.Bloom;
        var petals = reformIcons?.GetEntry($"flowers-{index:00}.g1t");
        int image = view.LoadImage(petals is null
            ? textures.Read(ReformArt("open", index)) : ReadPackedTexture(petals));
        int sprites = view.LoadAnimationFrame(textures.Read(ReformArt("bloom", index)));
        var spot = Grown(Wx(bounds[0] + bounds[2] / 2) - bounds[2] / 2, bounds[1], bounds[2], bounds[3]);
        int pane = view.ParallaxImage(image, spot.X, spot.Y, spot.W, spot.H);
        if (!view.RevealInk(image, sprites, (int)((delay + 0.5f) * 1000) + 50, reformBloomShader,
                BloomConstants(node, delay, petals is not null)))
            ProbeSchemeBattle("기법 꽃 재질 시작 실패");
        if (petals is not null)
        {
            // The ready face has the neutral paper (or unique gold) seal and the same
            // transparent margins as the tree marker. Petals identify it as complete.
            var stamp = Grown(Wx(node.Position[0]) - 15, node.Position[1] - 7, 64, 64);
            int icon = view.LoadImage(ReadReformIcon("ready", index));
            view.ParallaxImage(icon, stamp.X, stamp.Y, stamp.W, stamp.H);
            RevealMarker(view, icon, delay);
        }
        return (pane, image);
    }

    // 가지 조각을 나무 먹과 같은 재질로 번지게 한다. 개방할 때는 가지 순서만 펴서 빨리(약 1초) 번진다.
    private void RevealBranch(GameCanvas view, int index, bool unlocking)
    {
        var node = reformNodes[index];
        if (node.Branch is not { } spot || !reformBranches.TryGetValue(index, out var branch))
            return;
        view.SetVisible(branch.Pane, true);
        float[] rect = [spot[0] / 1920f, spot[1] / 1080f, spot[2] / 1920f, spot[3] / 1080f];
        byte[] constants = InkConstants(TreeInk, rect: rect);
        if (unlocking && node.BranchOrder is [float first, float last])
        {
            // 앞선이 끝까지 차도 255 - 경계 폭 까지만 다 짙어진다. 가지 끝 순서가 그 안에 오게 구간을 넓힌다.
            float reach = 255 - TreeInk.Falloff;
            constants = InkConstants(TreeInk with { Rate = BranchUnlockRate }, 0.1f, first,
                first + (last - first) * 255 / reach, rect: rect);
        }
        view.RevealInk(branch.Image, reformTreeFlow, 60_000, reformInkShader, constants, hold: true);
    }

    // 표식 그림을 delay 초 뒤에 서서히 드러낸다.
    private void RevealMarker(GameCanvas view, int image, float delay) =>
        view.RevealInk(image, reformTreeFlow, (int)((delay + MarkerFade) * 1000) + 50, reformInkShader,
            InkConstants(TreeInk, delay, mode: 2, rect: [MarkerFade, 0, 0, 0]));

    // 설명창 먹을 처음부터 다시 번지게 한다(다른 기법으로 바뀔 때마다).
    private readonly HashSet<int> printedDetails = [];
    private bool LiveDescription(ReformNode node) => techniqueBalance.SoldierTypes != null &&
        !string.IsNullOrWhiteSpace(techniqueBalance.Techniques.GetValueOrDefault(node.Key)?.Description);

    internal static bool IsDetailSheet(byte[] data) => data.Length == 56 + 512 * 512 * 4 &&
        data.AsSpan(0, 4).SequenceEqual("GT1G"u8) && data[37] == 1 && data[38] == 0x99;

    private IEnumerable<string> ReformBody(ReformNode node, TechniqueEffect[] effects, bool live)
    {
        if (live)
        {
            var definition = techniqueBalance.Techniques[node.Key];
            string Name(string key) => techniqueBalance.Techniques.GetValueOrDefault(key)?.Name ?? key;
            if (definition.Replaces != null) yield return $"세력 고유 기법, '{Name(definition.Replaces)}' 자리";
            yield return "선행 기법  " + (node.Requires.Length > 0 ? string.Join(", ", node.Requires.Select(Name)) : "없음");
        }
        foreach (var effect in effects.Where(e => e.Kind != TechniqueEffectKind.SoldierType))
            yield return TechniqueText.Describe(effect);
        var names = effects.Where(e => e.Kind == TechniqueEffectKind.SoldierType)
            .Select(e => techniqueBalance.SoldierTypes?.FirstOrDefault(t => t.Id == e.Amount)?.Name
                ?? TechniqueText.SoldierTypeNames.GetValueOrDefault(e.Amount)).Distinct().ToArray();
        if (names.Length > 0)
            yield return $"출진 병종 「{string.Join(", ", names)}」 편제";
    }

    private static IEnumerable<string> WrapReformEffect(string text)
    {
        // 210px pane, 15px font. Reserve a little room for punctuation and glyph bearings.
        string line = "";
        int width = 0;
        foreach (char c in text)
        {
            int advance = c > 127 ? 16 : 9;
            if (width + advance > 200)
            {
                int space = line.LastIndexOf(' ');
                if (space > 0)
                {
                    yield return line[..space];
                    line = line[(space + 1)..];
                    width = line.Sum(ch => ch > 127 ? 16 : 9);
                }
                else
                {
                    yield return line;
                    line = "";
                    width = 0;
                }
            }
            if (line.Length == 0 && c == ' ') continue;
            line += c;
            width += advance;
        }
        if (line.Length > 0) yield return line;
    }

    private void RevealReformPanel(GameCanvas view, int index, int text)
    {
        view.RevealInk(reformPanelInk, reformPanelFlow, 60_000, reformInkShader, InkConstants(PanelInk), hold: true);
        // 글자 그림은 (1624,64) 296x366. 그 안에서 먹 칸의 자리.
        view.RevealInk(text, reformPanelInk, 1500, reformInkShader, InkConstants(PanelInk, mode: 1,
            rect: [(ReformPanel[0] - 1624) / 296f, (ReformPanel[1] - 64) / (float)ReformDetailHeight,
                ReformPanel[2] / 296f, ReformPanel[3] / (float)ReformDetailHeight]));
    }

    private void ShowStartLogo()
    {
        if (startLogoCanvas is not null)
            return;
        var view = new GameCanvas();
        try
        {
            view.OpenPassive();
            int logo = view.LoadImage(textures.Screen(Asset("title-start-logo.g1t")));
            view.Image(logo, 1920 - StartLogoRightMargin - StartLogoWidth, 1080 - StartLogoBottomMargin - StartLogoHeight,
                StartLogoWidth, StartLogoHeight);
            startLogoCanvas = view;
        }
        catch (Exception error) when (error is IOException or EngineCallException)
        {
            // 로고는 꾸밈일 뿐이라 실패해도 시작 화면은 그대로 쓸 수 있어야 한다.
            File.WriteAllText(Path.Combine(Context.ModDirectory, "start-logo-error.log"), error.ToString());
            view.Close();
        }
    }

    private bool HandleStartLogoEvent(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.TitleScreenShown)
        {
            ShowStartLogo();
            return true;
        }
        if (HandleFoundingEvent(kind, owner, value))
            return true;
        if (HandleConstructionEvent(kind, owner, value))
            return true;
        if (reformCanvas is { } view && view.Owner == owner)
        {
            if (kind == ScriptEvent.Select)
                reformHovered = value;
            if (kind == ScriptEvent.CanvasAnimationEnded && value == reformEntry && reformEntry >= 0)
            {
                reformEntry = -1;
                RefreshAvailableReforms(view, (reformStock.Opened ?? []).ToHashSet());
                for (int index = 0; index < reformNodes.Length; index++)
                {
                    var position = reformNodes[index].Position;
                    var spot = Grown(Wx(position[0]) - 7, position[1] - 7, 48, 48);
                    view.ParallaxHitArea(spot.X, spot.Y, spot.W, spot.H, action: index + 2);
                }
                ProbeSchemeBattle("기법 표식 입력 등록");
            }
            if (kind == ScriptEvent.CanvasAnimationEnded && reformBloom >= 0 && value == reformBloom)
            {
                // 꽃과 가지가 다 번지고 자식 표식이 열린 뒤에야 다음 개방과 강조 표시를 받는다.
                // 연 기법의 고정도 푼다: 고정된 채면 다른 기법 위에서 이름표가 뜨지 않았다.
                reformBloom = -1;
                reformPinned = -1;
                RefreshAvailableReforms(view, (reformStock.Opened ?? []).ToHashSet());
                // A stationary cursor sends no new Select after the pinned node is released.
                kind = ScriptEvent.Select;
                value = reformHovered;
            }
            bool unlock = value == reformNodes.Length + 5;
            bool back = value == 1;
            bool help = value == reformNodes.Length + 2;
            bool academy = value == reformNodes.Length + 3;
            if ((help || academy) && kind == ScriptEvent.Click)
            {
                reformPinned = -1;
                reformHelpOpen = help && !reformHelpOpen;
                reformAcademyOpen = academy && !reformAcademyOpen;
                view.SetVisible(reformGuide, reformHelpOpen);
                ShowReformInfo(view, reformAcademyOpen);
                kind = ScriptEvent.Select;
            }
            if (kind == ScriptEvent.Click && value >= 2 && value < reformNodes.Length + 2)
            {
                if (reformPinned != value)
                {
                    reformPinned = value;
                    reformHelpOpen = reformAcademyOpen = false;
                    view.SetVisible(reformGuide, false);
                    ShowReformInfo(view, false);
                    kind = ScriptEvent.Select;
                }
                else
                {
                    reformPinned = -1;
                    kind = ScriptEvent.Select;
                }
            }
            if (kind == ScriptEvent.Click && unlock && reformPinned >= 2 && reformBloom < 0 && SchemeContext() is { } context)
            {
                value = reformPinned;
                view.SetImage(reformUnlockButton, reformUnlockImages[2]);
                var city = CityAffiliationOf(context.City);
                bool ruler = city.LordId == context.Officer;
                if (ruler || city.GovernorId == context.Officer || city.DistrictLeaderId == context.Officer)
                {
                    var node = reformNodes[value - 2];
                    var before = LoadResearch();
                    var after = SchemeResearch.UnlockTechnique(before, context.Force, node.Key, node.Requires,
                        techniqueBalance.Techniques.GetValueOrDefault(node.Key)?.Lineage, techniqueBalance.RivalsOf(node.Key));
                    string action = ruler ? "개방하시겠습니까?" : "개방을 주군께 건의하시겠습니까?";
                    if (after != before && World.AskConfirm($"기법 개방서 한 권으로 「{node.Name}」 {action}") == true)
                    {
                        // 건의 대화를 먼저 띄운다. 대화는 닫힐 때까지 돌아오지 않으므로, 개방 애니메이션은 대화가 끝난 뒤에 핀다.
                        if (!ruler && city.LordId is ushort lord)
                        {
                            EventEffects.Say(World, context.Officer, $"「{node.Name}」 기법을 들이고 싶네. 주군께 허가를 청해 주게.");
                            EventEffects.Say(World, 5014, $"{OfficerName(lord)} 님께서 승낙하셨습니다. 이제 「{node.Name}」 기법을 쓸 수 있습니다.");
                        }
                        view.SetVisible(reformUnlockButton, false);
                        SaveResearch(after);
                        CouncilOrders.Report(CouncilOrder.Technique);
                        if (reformGlowFrames is { } glowFrames)
                            view.SetImage(reformGlow, glowFrames[0]);
                        view.SetVisible(reformGlow, false);
                        var stock = after.Techniques[context.Force];
                        reformStock = stock;
                        view.SetText(reformStatus, "개방 완료");
                        var unlocked = stock.Opened!.ToHashSet();
                        int opening = value - 2;
                        foreach (var available in reformAvailable.Values)
                            view.SetVisible(available.Pane, false);
                        if (reformMarkers.Remove(opening, out var marker))
                            view.SetVisible(marker, false);
                        // 원작처럼: 꽃이 0.5초 동안 피고, 같은 때 자식으로 가는 가지가 번지며, 자식 표식은 뒤에 열린다.
                        var flowers = ShowReformFlowers(view, opening, 0);
                        reformBloom = flowers.Pane;
                        for (int child = 0; child < reformNodes.Length; child++)
                        {
                            var next = reformNodes[child];
                            if (!next.Requires.Contains(node.Key) || !next.Requires.All(unlocked.Contains) ||
                                !reformMarkers.TryGetValue(child, out var childMarker))
                                continue;
                            RevealBranch(view, child, unlocking: true);
                            int ready = view.LoadImage(ReadReformIcon("ready", child));
                            view.SetImage(childMarker, ready);
                            RevealMarker(view, ready, ChildReadyDelay);
                        }
                        // 같은 그림 두 장: 그림은 그대로 두고 끝 알림만 받는다(꽃 셰이더가 이 그림에 걸려 있다).
                        view.AnimateImage(reformBloom, (int)((ChildReadyDelay + MarkerFade) * 1000),
                            [flowers.Image, flowers.Image]);
                        PlaceBookCount(view, stock.Books);
                        if (reformAcademyOpen)
                            ShowReformInfo(view, true);
                    }
                }
                view.SetImage(reformUnlockButton, reformUnlockImages[1]);
            }
            if (kind == ScriptEvent.Select)
            {
                LightButton(view, reformHelpButton, help || reformHelpOpen);
                LightButton(view, reformAcademyButton, academy || reformAcademyOpen);
                LightButton(view, reformBackButton, back);
                view.SetImage(reformUnlockButton, reformUnlockImages[unlock ? 1 : 0]);
                // 설명창의 시설 아이콘 위면 설명창을 그대로 두고 말풍선만 띄운다.
                if (HoverReformFacility(view, value))
                    return true;
                if (reformPinned >= 0 && value != reformPinned)
                    return true;
                bool showDetail = value >= 2 && value < reformNodes.Length + 2 && !reformHelpOpen && !reformAcademyOpen;
                if (reformFocused >= 0)
                {
                    var previous = reformAvailable[reformFocused];
                    view.SetImage(previous.Pane, previous.Normal);
                    reformFocused = -1;
                }
                foreach (var i in reformPath)
                    view.SetVisible(reformLabels[i], false);
                reformPath.Clear();
                foreach (var link in reformLinkPath)
                    view.SetVisible(reformLinks[link], false);
                reformLinkPath.Clear();
                bool glow = false;
                if (showDetail)
                {
                    int index = value - 2;
                    if (!reformDetails.TryGetValue(index, out int image))
                    {
                        var detail = textures.Read(ReformArt("detail", index));
                        // The shipped 512² RGBA sheet contains a title and rule through row 180.
                        // Keep both, replacing only the printed paragraph with editable text.
                        if (LiveDescription(reformNodes[index]) && IsDetailSheet(detail))
                            Array.Clear(detail, 56 + 182 * 512 * 4, (512 - 182) * 512 * 4);
                        else
                            printedDetails.Add(index);
                        image = view.LoadAnimationFrame(detail);
                        reformDetails[index] = image;
                    }
                    var node = reformNodes[index];
                    // 선을 먼저 다 만들고 이름표를 나중에 만든다: 나중에 만든 칸이 위에 그려지는지 시험.
                    ShowLinks(index);
                    ShowPath(index);
                    void ShowLinks(int i)
                    {
                        var item = reformNodes[i];
                        for (int require = 0; require < item.Requires.Length; require++)
                            if (ShowLink(i, require))
                                ShowLinks(Array.FindIndex(reformNodes, candidate => candidate.Key == item.Requires[require]));
                    }
                    void ShowPath(int i)
                    {
                        var item = reformNodes[i];
                        var known = reformStock.Opened ?? [];
                        bool active = known.Contains(item.Key) || (reformStock.Books > 0 && item.Requires.All(known.Contains));
                        var state = (i, active);
                        if (!reformPath.Add(state)) return;
                        if (reformLabels.TryGetValue(state, out int label))
                            view.SetVisible(label, true);
                        else
                        {
                            int art = view.LoadImage(textures.Screen(ReformArt(active ? "label" : "label-inactive", i)));
                            reformLabels[state] = view.ParallaxImage(art, Wx(item.Position[0])-75+item.LabelShift, item.Position[1]-7, 64, 48);
                        }
                        foreach (string key in item.Requires)
                            ShowPath(Array.FindIndex(reformNodes, candidate => candidate.Key == key));
                    }
                    // 처음 보이는 선이면 true(그 부모 쪽으로 더 따라간다).
                    bool ShowLink(int i, int require)
                    {
                        if (!reformLinkPath.Add((i, require)))
                            return false;
                        if (reformNodes[i].Links is not { } links || require >= links.Length || links[require][2] == 0)
                            return true;
                        if (reformLinks.TryGetValue((i, require), out int pane))
                            view.SetVisible(pane, true);
                        else
                        {
                            var spot = links[require];
                            int art = view.LoadImage(textures.Screen(Path.Combine(Context.ModDirectory, "reform-bloom", $"link-{i:00}-{require}.g1t")));
                            reformLinks[(i, require)] = view.ParallaxImage(art, Wx(spot[0]), spot[1], Wx(spot[0] + spot[2]) - Wx(spot[0]), spot[3]);
                        }
                        return true;
                    }
                    var position = node.Position;
                    var opened = reformStock.Opened ?? [];
                    int missing = node.Requires.Count(key => !opened.Contains(key));
                    glow = reformEntry < 0 && reformBloom < 0 && reformStock.Books > 0 && reformAction is not null &&
                        !opened.Contains(node.Key) && missing == 0;
                    if (glow)
                    {
                        var focused = reformAvailable[index];
                        view.SetImage(focused.Pane, focused.Focus);
                        reformFocused = index;
                        reformGlowFrames ??= Enumerable.Range(0, 40).Select(frame =>
                            view.LoadAnimationFrame(textures.Read(Path.Combine(Context.ModDirectory,
                                "reform-bloom", $"hover-{frame:00}.g1t")))).ToArray();
                        var glowSpot = Grown(Wx(position[0]) - 7, position[1] - 7, 48, 48);
                        view.SetPosition(reformGlow, glowSpot.X, glowSpot.Y);
                        view.AnimateImage(reformGlow, 50, reformGlowFrames, loop: true);
                    }
                    string status = opened.Contains(node.Key) ? "개방 완료"
                        : missing > 0 ? $"선행 기법 {node.Requires.Length - missing}/{node.Requires.Length} 개방"
                        : reformStock.Books == 0 ? "개방서 한 권 필요"
                        : reformAction ?? "군주의 결정 대기";
                    if (glow && reformPinned == value)
                        view.SetPosition(reformUnlockButton, Wx(position[0]) - 45, position[1] + 48);
                    // 설명창 자리(오른쪽 위)에 든 기법이면 설명창을 오른쪽 아래로 내려 기법을 가리지 않는다.
                    int drop = Wx(position[0]) + 34 > ReformPanel[0] - 10 && position[1] < ReformPanel[1] + ReformPanel[3] + 10
                        ? ReformPanelDrop : 0;
                    view.SetPosition(reformPanelBody, ReformPanel[0], ReformPanel[1] + drop);
                    view.SetPosition(reformDetail, 1624, 64 + drop);
                    ShowReformFacility(view, node.Key, drop);
                    // 편제에 쓸 수 있는 병종만 해금 효과에 표시한다.
                    var effects = (techniqueBalance.Techniques.GetValueOrDefault(node.Key)?.Effects ?? [])
                        .Where(effect => sharedSoldierTypes || effect.Kind != TechniqueEffectKind.SoldierType ||
                                         !TechniqueText.IsHidSoldierType(effect.Amount)).ToArray();
                    bool live = !printedDetails.Contains(index);
                    int effectTop = (live ? 200 : 400 + node.DetailExtra) + drop;
                    int available = ReformPanel[1] + ReformPanelHeight + drop - effectTop - 36;
                    int capacity = Math.Min(ReformEffectLineCount, available / 16);
                    var effectRows = ReformBody(node, effects, live).SelectMany(WrapReformEffect).ToArray();
                    // Reserve space for prerequisites, bonuses and every unlock before fitting the editable introduction.
                    if (live && effectRows.Length < capacity)
                    {
                        int room = capacity - effectRows.Length;
                        var intro = WrapReformEffect(techniqueBalance.Techniques[node.Key].Description!).ToArray();
                        if (intro.Length > room) intro[room - 1] = intro[room - 1][..^1] + "…";
                        effectRows = [.. intro.Take(room), .. effectRows];
                    }
                    int spacing = Math.Clamp(available / Math.Max(1, effectRows.Length), 16, ReformEffectLineHeight);
                    for (int line = 0; line < ReformEffectLineCount; line++)
                    {
                        bool used = line < effectRows.Length;
                        if (used)
                        {
                            view.SetPosition(reformEffectLines[line], 1697, effectTop + line * spacing);
                            view.SetText(reformEffectLines[line], effectRows[line]);
                        }
                        view.SetVisible(reformEffectLines[line], used);
                    }
                    int shown = Math.Min(effectRows.Length, ReformEffectLineCount);
                    view.SetPosition(reformStatus, 1697, effectTop + shown * spacing + (shown > 0 ? 6 : 0));
                    view.SetText(reformStatus, status);
                    if (reformShowingDetail != index)
                        RevealReformPanel(view, index, image);
                    reformShowingDetail = index;
                    view.SetImage(reformDetail, image);
                }
                view.SetVisible(reformUnlockButton, glow && reformPinned == value);
                if (!showDetail) reformShowingDetail = -1;
                view.SetVisible(reformDetail, showDetail);
                view.SetVisible(reformPanelBody, showDetail);
                view.SetVisible(reformGlow, glow);
                view.SetVisible(reformStatus, showDetail);
                if (!showDetail)
                {
                    foreach (int line in reformEffectLines)
                        view.SetVisible(line, false);
                    HideReformFacility(view);
                }
            }
            if ((kind == ScriptEvent.Click && value is -1 or 1) || kind == ScriptEvent.Closing)
            {
                reformCanvas = null;
                reformIcons?.Dispose();
                reformIcons = null;
                reformMusic?.Dispose();
                reformMusic = null;
                reformBloom = -1;
                reformPinned = -1;
                reformDetails.Clear();
                printedDetails.Clear();
                reformBranches.Clear();
                reformMarkers.Clear();
                reformFocused = -1;
                reformAvailable.Clear();
                reformLabels.Clear();
                reformPath.Clear();
                reformLinks.Clear();
                reformLinkPath.Clear();
                reformGlowFrames = null;
                facilityImages.Clear();
                facilityShown = [];
                World.SetHeaderCaption(null);
                if (kind == ScriptEvent.Click)
                    view.CloseWithFade();
            }
            return true;
        }
        if (startLogoCanvas?.Owner != owner)
            return false;
        if (kind == ScriptEvent.Closing)
            startLogoCanvas = null;
        return true;
    }
}
