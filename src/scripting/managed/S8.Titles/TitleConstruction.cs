using S8.Scripting;

namespace S8.Titles;

// 평정 「방침 → 건설」 화면. 주인공 도시의 건설 카드 다섯 장(0 번 특수, 1~4 번 기존 시설 증축)을 보이고,
// 카드를 누르면 지을 수 있는 시설을 게임 일람표로 띄워 「결정」으로 공사를 시작한다. 바탕·카드·「+」 그림은
// construction-ui.zip 그림을 압축 없이 담은 것이고, 단추(뒤로·설명)와 일람표는 게임 것이다. 공사 진척(임무 부여)은 아직 없다.
public sealed partial class TitleMod
{
    private int constructionCouncilMenu;

    private const string ConstructionSaveKey = "s8.pungun.construction.v1";

    // 동작 번호: 뒤로 1, 설명 2, 카드 10+.
    private const int ConstructionBack = 1, ConstructionHelp = 2, ConstructionCardAction = 10;
    // construction-ui 미리보기(1440×810)를 1920×1080 으로 늘린 자리. 카드는 가운데 줄만 9% 늘린 그림(410×741)이라
    // 높이 534 → 582, 카드 안 가운데 것은 24, 아래 진척 줄은 48 내렸다(build_construction_ui.py taller_card).
    private static readonly int[] ConstructionCardX = [137, 473, 809, 1147, 1483];
    // 카드는 화면 세로 가운데((1080 - 582) / 2). 카드 안의 글자·그림은 모두 카드 위끝에서 잰 자리다.
    private const int ConstructionCardWidth = 304, ConstructionCardHeight = 582,
        ConstructionCardTop = (1080 - ConstructionCardHeight) / 2;

    private sealed class ConstructionCardNodes
    {
        public int Card, Add, Icon, Status, Blocked;
        public int[] Effect = [];
    }

    private GameCanvas? constructionCanvas;
    private ConstructionCardNodes[] constructionCards = [];
    private (int Plain, int Lit) constructionBack, constructionHelp;
    private int[] constructionInfo = [];
    private bool constructionHelpOpen;
    private UiScene? constructionScene;
    // 카드 그림: 기존 증축·특수 건설·비활성(다른 카드가 공사 중), 「+」 보통·비활성.
    private (int Card, int Special, int Disabled, int Add, int AddDisabled) constructionArt;
    private TitleMusic? constructionMusic;

    private void RegisterConstruction()
    {
        if (!File.Exists(Asset("technique-facilities.json")))
            return;
        constructionCouncilMenu = AddMenu(MenuSurface.CouncilPolicy, "건설", OpenCouncilConstruction, templateId: 0, insertAfter: 0);
        RegisterConstructionSites();
        RegisterBattleGroups();
    }

    private Dictionary<ushort, ConstructionSlot[]> LoadConstruction() =>
        World.SaveData.Get<Dictionary<ushort, ConstructionSlot[]>>(ConstructionSaveKey) ?? [];

    private void OpenCouncilConstruction()
    {
        ProbeSchemeBattle("평정 건설 메뉴 누름");
        if (SchemeContext() is not { } context)
            return;
        var view = new GameCanvas();
        if (!view.OpenCouncilPage())
            return;
        constructionCanvas = view;
        // 시설 아이콘 그림 번호는 기법 화면과 같은 보관함에 둔다. 앞 화면의 번호는 이 화면에서 쓸 수 없다.
        facilityImages.Clear();
        // 건설 화면 동안만 건설 곡(Eternity)으로 바꾸고, 닫으면 게임 곡으로 돌린다.
        constructionMusic?.Dispose();
        constructionMusic = TitleMusic.Start(null, TitleEngineSound.Construction);
        view.SetGlobalBarHidden(true);
        int Load(string name) => view.LoadImage(textures.Screen(Asset(name)));
        view.Image(Load("construction-landscape.g1t"), 0, 0, 1920, 1080);
        if (textures.Exists(Asset("construction-caption.g1t")))
            World.SetHeaderCaption(textures.Read(Asset("construction-caption.g1t")), raise: true);

        constructionArt = (Load("construction-card.g1t"), Load("construction-card-special.g1t"),
            Load("construction-card-disabled.g1t"), Load("construction-add.g1t"), Load("construction-add-disabled.g1t"));
        constructionCards = new ConstructionCardNodes[Construction.SlotCount];
        for (int index = 0; index < Construction.SlotCount; index++)
        {
            int x = ConstructionCardX[index], middle = x + ConstructionCardWidth / 2;
            int card = view.Image(constructionArt.Card, x, ConstructionCardTop, ConstructionCardWidth,
                ConstructionCardHeight, action: ConstructionCardAction + index);
            CenteredText(view, index == Construction.SpecialSlot ? "특수 건설" : "기존 증축", middle, ConstructionCardTop + 97, 22);
            constructionCards[index] = new ConstructionCardNodes
            {
                Card = card,
                Add = view.Image(constructionArt.Add, middle - 48, ConstructionCardTop + 243, 96, 96),
                Icon = view.Image(constructionArt.Add, middle - 64, ConstructionCardTop + 161, 128, 128),
                Blocked = view.Text(" ", x, ConstructionCardTop + 355, ConstructionCardWidth, 28, 19),
                Effect = [.. Enumerable.Range(0, 3).Select(line => view.Text(" ", x, ConstructionCardTop + 331 + line * 28, ConstructionCardWidth, 28, 19))],
                Status = view.Text(" ", x, ConstructionCardTop + 485, ConstructionCardWidth, 30, 19),
            };
        }

        // 기법 화면과 같은 설명 단추(000_btn_sys_help, 0x170)와 설명 창.
        string folder = Path.Combine(Context.ModDirectory, "reform-bloom");
        constructionInfo =
        [
            view.Image(view.LoadImage(textures.Screen(Path.Combine(folder, "reform-info.g1t"))), 1660, 124, 260, 342),
            view.Text("건설 정보", 1700, 148, 200, 34, 24),
            .. Enumerable.Range(0, 5).Select(line => view.Text(" ", 1676, 212 + line * 32, 228, 28, 19)),
        ];
        constructionHelpOpen = false;
        constructionHelp = GameButton(view, 0x170, 1850, 14, 56, 56, ConstructionHelp);
        constructionBack = GameButton(view, ReformBackBase, 915, 958, 90, 90, ConstructionBack);
        view.NativeImage(0x482, 922, 974, 76, 60);

        RefreshConstruction(view, context);
        view.RevealWithFade();
        ProbeSchemeBattle($"건설 화면: 도시 {context.City} 권한 {context.HasAuthority}");
    }

    // 글자 칸은 왼쪽 맞춤이라 글자 폭을 어림해 가운데를 맞춘다. 한글은 글자 크기의 약 0.95배, 숫자·기호·띄어쓰기는
    // 약 0.5배(모두 한글 폭으로 세면 「+8%」가 든 줄이 왼쪽으로 쏠린다).
    private static int TextWidth(string text, int size) => (int)text.Sum(c => c > 127 ? size * 0.95f : size * 0.5f);

    private static int CenteredText(GameCanvas view, string text, int middle, int y, int size, int palette = 0) =>
        view.Text(text, middle - TextWidth(text, size) / 2, y, (int)(text.Length * size * 1.1f) + 20, size + 14, size,
            palette: palette);

    private static void Recenter(GameCanvas view, int node, string text, int middle, int y, int size)
    {
        view.SetText(node, text);
        view.SetPosition(node, middle - TextWidth(text, size) / 2, y);
    }

    // 시험 표식(SchemeBattleProbe)의 낱말. buildfast: 착공하자마자 목표치를 채우고 동시 공사 한도를 풀어, 다음 달에 여럿을
    // 한꺼번에 완공한다(시설 효과 시험용).
    private bool ConstructionProbe(string word) =>
        File.Exists(SchemeBattleProbe) && File.ReadAllText(SchemeBattleProbe).Split().Contains(word);

    // 시험 표식에 buildother 가 있으면 평정 건설을 같은 세력의 다른 도시(태수가 주인공이 아닌 곳)에 놓는다.
    // 컴퓨터 태수 도시의 건설 배정(PlanGovernedWork)을 시험하려는 것이다. 게임 안에는 그 도시에 공사를 놓을 길이 없다.
    private ushort? ProbeOtherCity(ushort city)
    {
        if (!ConstructionProbe("buildother") || CityAffiliationOf(city).ForceId is not { } force)
            return null;
        ushort? self = ProtagonistId();
        foreach (ushort other in CitiesOf(force))
            if (other != city && CityAffiliationOf(other).GovernorId is { } governor && governor != self)
                return other;
        return null;
    }

    private void RefreshConstruction(GameCanvas view, WorkContext context)
    {
        var slots = Construction.SlotsOf(LoadConstruction(), context.City);
        var facilities = FacilityTable();
        for (int index = 0; index < Construction.SlotCount; index++)
        {
            var nodes = constructionCards[index];
            // 고유 시설 도시의 특수 카드는 고유 시설을 보이고 막는다(빈 판을 고유 시설이 쓴다).
            var unique = index == Construction.SpecialSlot ? UniqueFacilityOf(context.City) : null;
            var shown = unique is not null ? Construction.AsFacility(unique)
                : Construction.Shown(slots[index], index != Construction.SpecialSlot, facilities);
            int middle = ConstructionCardX[index] + ConstructionCardWidth / 2;
            // 도시당 공사 한 건: 다른 카드가 공사 중이면 이 카드는 잿빛 그림으로 막고 누름을 받지 않는다.
            bool blocked = unique is not null || !ConstructionProbe("buildfast") && Construction.Blocked(slots, index);
            view.SetImage(nodes.Card, blocked ? constructionArt.Disabled
                : index == Construction.SpecialSlot ? constructionArt.Special : constructionArt.Card);
            view.SetImage(nodes.Add, blocked ? constructionArt.AddDisabled : constructionArt.Add);
            view.SetVisible(nodes.Blocked, blocked && shown is null);
            if (blocked && shown is null)
                Recenter(view, nodes.Blocked, "건설 대기열 사용 중", middle, ConstructionCardTop + 355, 19);
            view.SetVisible(nodes.Add, shown is null);
            view.SetVisible(nodes.Icon, shown is not null);
            view.SetVisible(nodes.Status, shown is not null);
            var effect = shown is null ? [] : WrapFacilityTip(shown.Effect).Take(nodes.Effect.Length).ToArray();
            for (int line = 0; line < nodes.Effect.Length; line++)
            {
                view.SetVisible(nodes.Effect[line], line < effect.Length);
                if (line < effect.Length)
                    Recenter(view, nodes.Effect[line], effect[line], middle, ConstructionCardTop + 331 + line * 28, 19);
            }
            if (shown is null)
                continue;
            view.SetImage(nodes.Icon, FacilityImages(view, shown).Normal);
            var slot = slots[index];
            Recenter(view, nodes.Status, unique is not null ? "고유 시설"
                : slot.Target > 0
                ? $"공사 중  {slot.Points}/{Construction.Goal(shown)}"
                : $"완공  Lv.{slot.Built}", middle, ConstructionCardTop + 485, 19);
        }
        string cityName = World.TryGetCity(context.City)?.GetComponent<CityComponent>()?.Name ?? $"도시 {context.City}";
        string[] info =
        [
            $"도시  {cityName}",
            $"도시 금  {World.City(context.City).Gold:N0}",
            context.HasAuthority ? "건설 권한  있음" : "건설 권한  없음(태수·군주)",
            "＋ 눌러 시설 고르기",
            "놓인 시설은 다음 단계",
        ];
        for (int line = 0; line < info.Length; line++)
            view.SetText(constructionInfo[line + 2], info[line]);
        foreach (int node in constructionInfo)
            view.SetVisible(node, constructionHelpOpen);
    }

    // 카드 index 의 시설 일람표(게임 기본 일람표). 줄을 고르고 「결정」을 누르면 공사를 시작한다.
    private void OpenConstructionList(WorkContext context, int index)
    {
        var slots = Construction.SlotsOf(LoadConstruction(), context.City);
        var slot = slots[index];
        if (slot.Target > 0)
        {
            EventEffects.Say(World, 5014, "공사 중인 시설입니다. 완공한 뒤에 다음 단계를 고를 수 있습니다.");
            return;
        }
        var opened = (LoadResearch().Techniques.GetValueOrDefault(context.Force)?.Opened ?? []).ToHashSet();
        // 시험 표식에 buildall 이 있으면 건설 일람에서만 모든 기법을 연 것으로 친다(증축 시험용, 저장하지 않는다).
        if (ConstructionProbe("buildall"))
            opened.UnionWith(FacilityTable().SelectMany(facility => facility.Nodes));
        var options = Construction.Options(slots, index, FacilityTable(), opened, TechniqueName, ConstructionProbe("buildfast"));
        if (options.Count == 0)
        {
            EventEffects.Say(World, 5014, "더 올릴 단계가 없습니다.");
            return;
        }
        string title = slot.Line is not null ? "다음 증축 단계"
            : index == Construction.SpecialSlot ? "건설할 특수 건물" : "증축할 기존 건물";
        constructionScene?.Dispose();
        constructionScene = new UiScene();
        var list = constructionScene.Create("ConstructionList");
        int chosen = -1;
        list.Selected = row =>
        {
            chosen = row;
            ProbeSchemeBattle($"건설 일람 고름: {row}");
        };
        list.Closing = (accepted, value) =>
        {
            ProbeSchemeBattle($"건설 일람 닫힘: 결정 {accepted} 값 {value} 고른 줄 {chosen}");
            constructionScene?.Dispose();
            constructionScene = null;
            if (accepted && chosen >= 0 && chosen < options.Count)
                DecideConstruction(index, options[chosen]);
        };
        list.Show(DialogKind.List, title, options.Select((option, row) => new UiRow(row, option.Facility.Name,
                option.Locked ?? $"Lv.{option.Facility.Tier}  금 {option.Facility.Gold:N0}  목표치 " +
                $"{Construction.Goal(option.Facility)}  {option.Facility.Effect}")).ToArray(),
            caption: "지을 시설을 고르고 결정을 눌러 주십시오");
    }

    // 「결정」: 잠금·권한·도시 금을 확인하고 건설비를 치른 뒤 공사를 시작한다.
    private void DecideConstruction(int index, ConstructionOption option)
    {
        if (SchemeContext() is not { } context)
            return;
        var facility = option.Facility;
        string? refusal = option.Locked is { } locked ? $"{locked}이라 지을 수 없습니다."
            : !context.HasAuthority ? "건설은 태수나 군주가 정합니다."
            : World.City(context.City).Gold < facility.Gold ? $"도시 금이 모자랍니다. 건설비는 금 {facility.Gold:N0}입니다."
            : null;
        if (refusal is not null)
        {
            // 목록이 닫히는 중에 띄운 대사는 사라진다: 창이 다 닫힌 뒤(RefuseFromMenu 와 같은 줄)로 미룬다.
            pendingCounters.Enqueue(() =>
            {
                EventEffects.Say(World, 5014, refusal);
                AskPendingCounter();
            });
            World.RequestPlayerReady();
            return;
        }
        ushort target = ProbeOtherCity(context.City) ?? context.City;
        var city = World.City(target);
        long gold = city.Gold;
        city.Gold = gold - facility.Gold;
        if (city.Gold != gold - facility.Gold)
        {
            city.Gold = gold;
            return;
        }
        var all = LoadConstruction();
        var started = Construction.Start(Construction.SlotsOf(all, target), index, facility);
        if (ConstructionProbe("buildfast"))
            started = Construction.Advance(started, index, Construction.Goal(facility));
        SaveConstruction(new Dictionary<ushort, ConstructionSlot[]>(all) { [target] = started });
        ProbeSchemeBattle($"건설 시작: 도시 {target} 카드 {index} {facility.Key} 금 {facility.Gold}");
        if (constructionCanvas is { } view)
            RefreshConstruction(view, context);
    }

    private bool HandleConstructionEvent(ScriptEvent kind, int owner, int value)
    {
        if (constructionCanvas is not { } view || view.Owner != owner)
            return false;
        // 일람표가 떠 있는 동안에는 뒤 화면을 누르지 않는다.
        bool listing = constructionScene is not null;
        if (kind == ScriptEvent.Select)
        {
            LightButton(view, constructionBack, !listing && value == ConstructionBack);
            LightButton(view, constructionHelp, !listing && value == ConstructionHelp);
        }
        if (kind == ScriptEvent.Click && !listing)
        {
            int card = value - ConstructionCardAction;
            if (card >= 0 && card < Construction.SlotCount && SchemeContext() is { } context)
            {
                if (card == Construction.SpecialSlot && UniqueFacilityOf(context.City) is { } unique)
                    EventEffects.Say(World, 5014, $"{unique.Name}: {Construction.UniqueReserved}");
                else if (!ConstructionProbe("buildfast") &&
                    Construction.Blocked(Construction.SlotsOf(LoadConstruction(), context.City), card))
                    ProbeSchemeBattle($"건설 카드 {card} 막힘: 다른 공사 진행 중");
                else
                    OpenConstructionList(context, card);
            }
            else if (value == ConstructionHelp)
            {
                constructionHelpOpen = !constructionHelpOpen;
                foreach (int node in constructionInfo)
                    view.SetVisible(node, constructionHelpOpen);
            }
        }
        if ((kind == ScriptEvent.Click && !listing && (value == -1 || value == ConstructionBack)) ||
            kind == ScriptEvent.Closing)
        {
            ProbeSchemeBattle($"건설 화면 닫힘: {kind} 값 {value} 일람 {listing}");
            CloseConstruction(view);
            if (kind == ScriptEvent.Click)
                view.CloseWithFade();
        }
        return true;
    }

    private void CloseConstruction(GameCanvas view)
    {
        if (!ReferenceEquals(constructionCanvas, view))
            return;
        constructionScene?.Dispose();
        constructionScene = null;
        constructionCanvas = null;
        constructionMusic?.Dispose();
        constructionMusic = null;
        constructionCards = [];
        World.SetHeaderCaption(null);
    }
}
