using S8.Scripting;

namespace S8.Titles;

// 비책 일람에서 마우스를 올린 비책의 카드를 일람 표 왼쪽에 보여 준다(12PK 의 비책 발동 화면처럼).
// 카드는 일람 표에 지금 보이는 차례대로(표 머리로 정렬하면 그 차례로) 위아래로 겹친 묶음이다. 고른 카드가 맨 앞에 크게 놓이고, 앞 차례의 두 장은
// 그 위로, 뒤 차례의 두 장은 그 아래로 작고 어둡게 내민다. 줄을 옮기면 묶음이 한 칸 밀린다.
// 이름·기간·설명은 그림에 박혀 있다(tools/scheme-title/build_cards.py).
public sealed partial class TitleMod
{
    // art = 카드 그림의 이름(scheme-card-<art>.g1t).
    private readonly record struct SchemeCard(string Art);

    // 묶음의 자리: 고른 카드에서 몇 번째인가(-2 ~ +2)마다 놓일 곳과 크기. 오른쪽 끝을 맞춘다.
    // Shade = 그 자리에 쓰는 그림(밝기별로 따로 있다, CardShades 의 차례): 0 밝음, 1 중간, 2 어두움.
    private readonly record struct CardSlot(int Offset, int X, int Y, int Width, int Height, int Shade);

    private static readonly string[] CardShades = ["", "-mid", "-dim"];

    // 그리는 차례(뒤 → 앞). 고른 카드가 맨 나중이다.
    private static readonly CardSlot[] CardSlots =
    [
        new(-2, 262, 200, 138, 207, 2),
        new(+2, 262, 722, 138, 207, 2),
        new(-1, 218, 247, 182, 273, 1),
        new(+1, 218, 598, 182, 273, 1),
        new(0, 140, 356, 260, 390, 0),
    ];

    private const int CardSlideMilliseconds = 150;

    private sealed class SchemeCardView(GameCanvas view)
    {
        public GameCanvas View { get; } = view;
        public Dictionary<string, int> Images { get; } = []; // 그림 이름 + 밝기 → 그림
        public int[] Pictures = [];
        public int[] Members = []; // 자리마다 지금 보여 주는 카드(묶음에서의 차례), 없으면 -1
    }

    private SchemeCardView? schemeCards;

    // 표에 지금 보이는 줄 차례(줄의 action = 묶음에서의 차례). 못 읽으면 묶음의 차례 그대로 둔다.
    private static IReadOnlyList<int> ShownOrder(DialogComponent list)
    {
        try
        {
            return list.ReadListOrder();
        }
        catch (EngineCallException)
        {
            return [];
        }
    }

    // order = 표에 보이는 차례(ShownOrder). 고른 카드의 이웃은 그 차례에서 앞뒤 줄이다.
    private void ShowSchemeCard(IReadOnlyList<SchemeCard> deck, int index, IReadOnlyList<int> order)
    {
        if (order.Count != deck.Count || !order.Contains(index))
            order = [.. Enumerable.Range(0, deck.Count)];
        int place = order.ToList().IndexOf(index);
        var cards = schemeCards ??= OpenSchemeCards(deck);
        if (cards is null)
            return;

        var view = cards.View;
        // 카드마다 지금 그려져 있는 곳과 크기(미끄러지는 중이면 그 도중)와 밝기를 적어 둔다.
        var before = new Dictionary<int, ((int X, int Y, int Width, int Height) Rect, int Shade)>();
        for (int at = 0; at < CardSlots.Length; at++)
            if (cards.Members[at] >= 0)
                before[cards.Members[at]] = (view.NodeRect(cards.Pictures[at]), CardSlots[at].Shade);

        for (int at = 0; at < CardSlots.Length; at++)
        {
            var slot = CardSlots[at];
            int row = place + slot.Offset;
            int member = row >= 0 && row < order.Count ? order[row] : -1;
            bool shown = member >= 0 && member < deck.Count &&
                cards.Images.ContainsKey(deck[member].Art + CardShades[slot.Shade]);
            cards.Members[at] = shown ? member : -1;
            view.SetVisible(cards.Pictures[at], shown);
            if (!shown)
                continue;

            // 이 카드가 지금 있는 곳과 크기에서 제자리의 것으로 바뀌며 옮겨 온다. 새로 나오는 카드는 제자리에 뜬다.
            // 옮기는 동안은 떠나는 자리와 닿는 자리 가운데 밝은 쪽 그림을 쓰고, 닿은 뒤에 제 밝기로 바꾼다.
            int image = cards.Images[deck[member].Art + CardShades[slot.Shade]];
            var home = (slot.X, slot.Y, slot.Width, slot.Height);
            var (from, shade) = before.TryGetValue(member, out var was) ? was : (home, slot.Shade);
            bool brighter = shade < slot.Shade && cards.Images.ContainsKey(deck[member].Art + CardShades[shade]);
            view.SetImage(cards.Pictures[at], brighter ? cards.Images[deck[member].Art + CardShades[shade]] : image);
            view.MoveNode(cards.Pictures[at], slot.X, slot.Y, from == home ? 1 : CardSlideMilliseconds, from,
                brighter ? image : -1);
        }
    }

    // 일람 창이 떠 있을 때만 열린다. 못 열면(다른 판이 아직 닫히는 중 등) 카드 없이 둔다.
    private SchemeCardView? OpenSchemeCards(IReadOnlyList<SchemeCard> deck)
    {
        var view = new GameCanvas();
        try
        {
            if (!view.OpenOverDialog())
                return null;
        }
        catch (EngineCallException)
        {
            return null; // 다음 마우스 올림에 다시 연다
        }

        var cards = new SchemeCardView(view);
        foreach (string name in deck.SelectMany(card => CardShades.Select(shade => card.Art + shade)).Distinct())
            if (textures.Exists(Asset($"scheme-card-{name}.g1t")))
                cards.Images[name] = view.LoadImage(textures.Screen(Asset($"scheme-card-{name}.g1t")));
        if (cards.Images.Count == 0)
        {
            view.Close();
            return null;
        }

        int any = cards.Images.Values.First();
        // 만든 순서대로 겹친다.
        cards.Pictures = CardSlots.Select(slot => view.Image(any, slot.X, slot.Y, slot.Width, slot.Height)).ToArray();
        cards.Members = CardSlots.Select(_ => -1).ToArray();

        return cards;
    }

    private void HideSchemeCards()
    {
        if (schemeCards is not { } cards)
            return;
        foreach (int node in cards.Pictures)
            cards.View.SetVisible(node, false);
        Array.Fill(cards.Members, -1);
    }

    private void CloseSchemeCards()
    {
        schemeCards?.View.Close();
        schemeCards = null;
    }
}
