using S8.Scripting;

namespace S8.Titles;

// 창업 세력의 고유 기법 고르기. 주인공이 군주인 창업 세력이 기법 화면에 처음 들어갈 때 카드 셋 가운데 하나를 고른다.
// 고른 뒤에는 바꿀 수 없고, 고른 기법은 기법 화면에서 개방서 한 권으로 연다. 카드는 reform-bloom/founding/cards.json.
public sealed partial class TitleMod
{
    private sealed record FoundingCardStates(string Normal, string Focus, string Selected);
    private sealed record FoundingCard(string Id, string Name, string Effect, FoundingCardStates States);
    private sealed record FoundingCards(string Title, string Instruction, string Note, FoundingCard[] Cards);

    private GameCanvas? foundingCanvas;
    // 카드마다: 표시 칸, 보통·마우스 올림·선택 그림, 고를 기법 키(효과가 아직 없는 카드는 null).
    private (int Pane, int Normal, int Focus, int Selected, string? Key)[] foundingCards = [];
    private int foundingFocused = -1;
    private (int Plain, int Lit) foundingBack;

    private const int FoundingCardAction = 10;
    // 카드 그림은 512×1024 칸의 위쪽 512×768 이다. 화면에는 너비 FoundingCardWidth 로 그린다.
    private const int FoundingCardWidth = 380, FoundingCardGap = 60, FoundingCardTop = 230;
    // 그림(먹 테두리 안 풍경)의 세로 가운데. 카드 위끝에서 잰 화면 좌표다.
    private const int FoundingArtCenter = 190, PendingSize = 28, FoundingDarkText = 1;
    private const string PendingLabel = "효과 준비 중";

    // 주인공이 군주인 창업 세력이 아직 고르지 않았으면 선택 화면을 열고 true.
    private bool OpenFoundingChoice(byte force, TechniqueStock? stock)
    {
        string folder = Path.Combine(Context.ModDirectory, "reform-bloom", "founding");
        string table = Path.Combine(folder, "cards.json");
        ProbeSchemeBattle($"창업 선택 검사: 세력 {force} 주인공 군주 세력 {ProtagonistLordForce()?.ToString() ?? "없음"} " +
                          $"계통 {TechniqueBalance.LineageOf(stock)} 고른 것 {stock?.Founding ?? "없음"} " +
                          $"후보 {techniqueBalance.FounderCandidates.Count} 카드 {File.Exists(table)}");
        if (ProtagonistLordForce() != force || !techniqueBalance.NeedsFounding(stock) || !File.Exists(table))
            return false;
        var cards = System.Text.Json.JsonSerializer.Deserialize<FoundingCards>(File.ReadAllText(table),
            new System.Text.Json.JsonSerializerOptions(System.Text.Json.JsonSerializerDefaults.Web))!;
        var view = new GameCanvas();
        if (!view.OpenCouncilPage())
            return false;
        foundingCanvas = view;
        view.SetGlobalBarHidden(true);
        view.Image(view.LoadImage(textures.Screen(Path.Combine(Context.ModDirectory, "reform-bloom", "paper.g1t"))),
            0, 0, 1920, 1080);
        string caption = Path.Combine(Context.ModDirectory, "assets", "textures", "technique-caption.g1t");
        if (textures.Exists(caption))
            World.SetHeaderCaption(textures.Read(caption), raise: true);
        // 글자 칸은 왼쪽 맞춤이라 글자 수로 가운데를 맞춘다(한 자 폭은 글자 크기의 약 0.95배).
        // 밝은 종이 위라 기본 흰 글자는 묻힌다. 어두운 글자(팔레트 1)로 쓴다.
        void Centered(string text, int y, int size) =>
            view.Text(text, 960 - (int)(text.Length * size * 0.95f / 2), y, (int)(text.Length * size * 1.1f) + 20, size + 14, size,
                palette: FoundingDarkText);
        Centered(cards.Title, 110, 34);
        Centered(cards.Instruction, 168, 22);
        Centered(cards.Note, FoundingCardTop + FoundingCardWidth * 3 / 2 + 36, 19);

        var candidates = techniqueBalance.FounderCandidates;
        int left = 960 - (cards.Cards.Length * FoundingCardWidth + (cards.Cards.Length - 1) * FoundingCardGap) / 2;
        foundingCards = new (int, int, int, int, string?)[cards.Cards.Length];
        for (int index = 0; index < cards.Cards.Length; index++)
        {
            var card = cards.Cards[index];
            int Load(string name) => view.LoadImage(textures.Screen(Path.Combine(folder, name)));
            int normal = Load(card.States.Normal), focus = Load(card.States.Focus), selected = Load(card.States.Selected);
            string? key = candidates.FirstOrDefault(entry => entry.Value.Art == card.Id).Key;
            int x = left + index * (FoundingCardWidth + FoundingCardGap);
            // 그림 칸 전체(512×1024)를 같은 비율로 그리고, 누르는 자리는 카드 부분(위쪽 3/4)만 잡는다.
            int pane = view.Image(normal, x, FoundingCardTop, FoundingCardWidth, FoundingCardWidth * 2);
            view.HitArea(x, FoundingCardTop, FoundingCardWidth, FoundingCardWidth * 3 / 2, FoundingCardAction + index);
            if (key is null)
                view.Text(PendingLabel, x + FoundingCardWidth / 2 - (int)(PendingLabel.Length * PendingSize * 0.95f / 2),
                    FoundingCardTop + FoundingArtCenter - PendingSize / 2, 200, PendingSize + 14, PendingSize, palette: 0);
            foundingCards[index] = (pane, normal, focus, selected, key);
        }
        foundingFocused = -1;
        foundingBack = GameButton(view, ReformBackBase, 915, 958, 90, 90, 1);
        view.NativeImage(0x482, 922, 974, 76, 60);
        view.RevealWithFade();
        ProbeSchemeBattle($"창업 고유 기법 선택 화면: 세력 {force}");
        return true;
    }

    private bool HandleFoundingEvent(ScriptEvent kind, int owner, int value)
    {
        if (foundingCanvas is not { } view || view.Owner != owner)
            return false;
        int card = value - FoundingCardAction;
        bool onCard = card >= 0 && card < foundingCards.Length;
        if (kind == ScriptEvent.Select)
        {
            LightButton(view, foundingBack, value == 1);
            if (foundingFocused >= 0 && foundingFocused != card)
                view.SetImage(foundingCards[foundingFocused].Pane, foundingCards[foundingFocused].Normal);
            foundingFocused = onCard && foundingCards[card].Key is not null ? card : -1;
            if (foundingFocused >= 0)
                view.SetImage(foundingCards[card].Pane, foundingCards[card].Focus);
        }
        if (kind == ScriptEvent.Click && onCard)
        {
            var chosen = foundingCards[card];
            if (chosen.Key is not { } key)
            {
                EventEffects.Say(World, 5014, "그 기법은 아직 효과를 갖추지 못해 고를 수 없습니다.");
                return true;
            }
            string name = techniqueBalance.Techniques[key].Name ?? key;
            view.SetImage(chosen.Pane, chosen.Selected);
            if (PlayerForce() is byte force &&
                World.AskConfirm($"「{name}」을(를) 세력의 고유 기법으로 정하시겠습니까?\n정한 뒤에는 바꿀 수 없습니다.") == true)
            {
                var before = LoadResearch();
                var after = techniqueBalance.WithFounding(before, force, key);
                if (!ReferenceEquals(after, before))
                {
                    SaveResearch(after);
                    CouncilOrders.Report(CouncilOrder.Technique);
                    ProbeSchemeBattle($"창업 고유 기법(주인공): 세력 {force} {name}");
                }
                CloseFoundingChoice(view);
                view.Close();
                OpenCouncilReforms();
                return true;
            }
            view.SetImage(chosen.Pane, foundingFocused == card ? chosen.Focus : chosen.Normal);
        }
        if ((kind == ScriptEvent.Click && value is -1 or 1) || kind == ScriptEvent.Closing)
        {
            CloseFoundingChoice(view);
            if (kind == ScriptEvent.Click)
                view.CloseWithFade();
        }
        return true;
    }

    private void CloseFoundingChoice(GameCanvas view)
    {
        if (!ReferenceEquals(foundingCanvas, view))
            return;
        foundingCanvas = null;
        foundingCards = [];
        foundingFocused = -1;
        World.SetHeaderCaption(null);
    }
}
