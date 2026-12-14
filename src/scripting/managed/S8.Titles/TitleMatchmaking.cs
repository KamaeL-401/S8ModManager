using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Titles;

// 야간 주점 「만남 주선」(Wind_Travel_Night_Facilities.md): 주인공이 중매인이나 증인이 되어 현지 장수 두 명을
// 배우자나 의형제로 맺어 준다. 무료다. 두 사람의 친밀이 경애여야 하고, 성별과 배우자·의형제 자리는
// Officer.Bond 가 게임과 같은 한도(남 3·여 1, 자신 외 3)로 다시 본다.
public sealed partial class TitleMod
{
    private int matchmakingMenu;
    private UiScene? matchmakingScene;
    private (OfficerRelation Kind, List<Officer> Locals)? matchmakingPending;

    private void RegisterMatchmaking()
    {
        matchmakingMenu = AddMenu(MenuSurface.Tavern, "만남 주선", OpenMatchmaking, templateId: 0, insertAfter: 0);
    }

    // 밤 도시는 풍운 도시 모드가 정한다. 그 모드가 없으면 밤이 오지 않으므로 메뉴를 숨긴다.
    private static bool IsCityNight()
    {
        nint module = LoadedModule("S8.Pungun.Cities.dll");
        return module != 0 && NativeLibrary.TryGetExport(module, "S8IsCityNight", out nint export) &&
               Marshal.GetDelegateForFunctionPointer<NightQuery>(export)();
    }

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.U1)]
    private delegate bool NightQuery();

    [DllImport("kernel32.dll", EntryPoint = "GetModuleHandleW", CharSet = CharSet.Unicode, ExactSpelling = true)]
    private static extern nint LoadedModule(string name);

    private void RefreshMatchmakingMenu()
    {
        if (matchmakingMenu != 0)
            SetMenuHidden(matchmakingMenu, !IsCityNight());
    }

    private void OpenMatchmaking()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self ||
            World.Protagonist.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not { } city)
            return;
        var locals = LocalOfficers(city, self.Id);
        ProbeSchemeBattle($"만남 주선: 도시 {city} 장수 {locals.Count}명");
        matchmakingScene?.Dispose();
        matchmakingScene = new UiScene();
        var menu = matchmakingScene.Create("MatchmakingKind");
        // None 은 「친목 주선」: 관계를 맺지 않고 두 장수의 친밀만 한 단계 올린다.
        OfficerRelation[] kinds = [OfficerRelation.Spouse, OfficerRelation.SwornSibling, OfficerRelation.None];
        // 종류만 우리 창에서 고른다. 뒤의 장수 일람·대사·확인·연출은 모두 기다리는 게임 함수라 게임 작업(로직 스레드)
        // 안에서만 돈다. 창을 닫고 PlayerReady 를 청하면 주점 시설 단계가 그 작업 안에서 RunMatchmaking 을 부른다.
        menu.Selected = index =>
        {
            if (index is not (0 or 1 or 2))
                return;
            matchmakingPending = (kinds[index], locals);
            menu.Close();
            World.RequestPlayerReady();
        };
        menu.Closing = (accepted, index) =>
        {
            if (matchmakingPending is null && accepted && index is 0 or 1 or 2)
            {
                matchmakingPending = (kinds[index], locals);
                World.RequestPlayerReady();
            }
        };
        menu.Show(DialogKind.List, "만남 주선",
            [new UiRow(0, "혼인 중매", "경애하는 두 남녀를 배우자로 맺어 줍니다"),
             new UiRow(1, "의형제 결연", "경애하는 두 장수를 의형제로 맺어 줍니다"),
             new UiRow(2, "친목 주선", $"두 장수의 친밀을 한 단계 올립니다(금 {FriendshipGold:N0})")],
            caption: "오늘은 누구와 누구를 한자리에 모실까요?");
    }

    private List<Officer> LocalOfficers(byte city, ushort self)
    {
        var found = new List<Officer>();
        // World.Officers 는 이미 불러 둔 장수만 담는다. 번호를 다 훑는다. 신분 11~14(미등장 등)는 교류 후보(185AD00)처럼 뺀다.
        for (ushort id = 1; id <= 5200; ++id)
        {
            if (id == self || World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                    { RoleId: not (0 or (>= 11 and <= 14)), CityId: { } at } || at != city)
                continue;
            found.Add(World.Officer(id));
        }
        return found;
    }

    private string OfficerName(Officer officer) => World.GetOfficer(officer.Id).GetComponent<OfficerComponent>()!.Name;

    private static string RelationName(OfficerRelation kind) => kind switch
    {
        OfficerRelation.Spouse => "배우자",
        OfficerRelation.SwornSibling => "의형제",
        OfficerRelation.Enemy => "원수",
        _ => "없음"
    };

    private static string StageName(IntimacyStage stage) => stage switch
    {
        IntimacyStage.Hatred => "혐오",
        IntimacyStage.Disregard => "무시",
        IntimacyStage.Unknown => "미지",
        IntimacyStage.Acquainted => "지기",
        IntimacyStage.Favor => "호의",
        IntimacyStage.Trust => "신뢰",
        _ => "경애"
    };

    private const uint FriendshipGold = 500;

    // 첫 장수가 맺을 자리가 없으면 고를 수 없다. 친목 주선은 자리를 쓰지 않는다.
    private static string? FirstRefusal(Officer officer, OfficerRelation kind) =>
        kind == OfficerRelation.None || officer.FreeRelationSlots(kind) > 0 ? null
        : kind == OfficerRelation.Spouse ? "배우자 자리가 없습니다" : "의형제 자리가 없습니다";

    private static string? PairRefusal(Officer first, Officer second, OfficerRelation kind)
    {
        if (kind == OfficerRelation.None)
            return first.Stage(second) == IntimacyStage.Devotion ? "두 사람은 이미 경애하는 사이입니다" : null;
        if (first.Relation(second) is not OfficerRelation.None and var current)
            return $"이미 {RelationName(current)} 관계입니다";
        if (kind == OfficerRelation.Spouse && first.IsFemale == second.IsFemale)
            return "이성이어야 합니다";
        if (FirstRefusal(second, kind) is { } full)
            return full;
        // 같은 무리면 이미 의형제 관계다. 둘 다 의형제가 있으면 서로 다른 무리라 게임이 합쳐 주지 않는다.
        if (kind == OfficerRelation.SwornSibling && first.RelationCount(kind) > 0 && second.RelationCount(kind) > 0)
            return "이미 다른 의형제 무리에 있습니다";
        return first.Stage(second) == IntimacyStage.Devotion ? null : "두 사람의 친밀이 경애가 아닙니다";
    }

    // PlayerReady(게임 작업 안)에서 부른다. 고른 종류가 있으면 첫 장수 → 둘째 장수 → 대사 →
    // 확인 → 게임의 맺기 알림과 연출을 차례로 기다리며 띄운다.
    private void RunMatchmaking()
    {
        if (matchmakingPending is not var (kind, locals))
            return;
        matchmakingPending = null;
        matchmakingScene?.Dispose();
        matchmakingScene = null;
        Guard($"진행 {kind}", () =>
        {
            if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;
            if (kind == OfficerRelation.None)
            {
                RunFriendship(locals, self.Id);
                return;
            }
            if (ChooseMatchmakingOfficer(kind, locals, self.Id, null) is not { } first ||
                ChooseMatchmakingOfficer(kind, locals, self.Id, first) is not { } second)
                return;
            string a = OfficerName(first), b = OfficerName(second), relation = RelationName(kind);
            ushort me = self.Id, x = first.Id, y = second.Id;
            // 원작 「결혼」(사건 46)·「의형제의 연」(41) 화면을 쓰고 각본만 우리 것이다. 배경 15, 음악 결혼 22·의형제 23.
            EventTalkLine[] lines = kind == OfficerRelation.Spouse
                ? [new(me, x, true, $"{a}, {b}. 오늘 이 자리를 마련한 것은 두 분의 인연을 잇기 위함이오."),
                   new(x, y, true, $"{b}, 평생을 함께하고 싶소."),
                   new(x, y, false, $"{a}, 기꺼이 그 뜻을 받들겠습니다.")]
                : [new(x, y, true, $"{b}, 이 잔을 받아 주시오. 오늘부터 생사를 함께합시다."),
                   new(x, y, false, $"{a}, 나 또한 잔을 올리겠소. 증인께서 지켜봐 주시오."),
                   new(me, y, true, "두 분의 맹세, 제가 증인이 되겠습니다.")];
            // 확인을 받은 뒤에 사건 화면을 띄운다.
            if (World.AskConfirm($"{a}와(과) {b}의 관계를 「{relation}」(으)로 바꾸시겠습니까?") != true)
                return;
            bool spouse = kind == OfficerRelation.Spouse;
            if (!EventTalk.PlayWaiting(lines, spouse ? (ushort)46 : (ushort)41, 15, spouse ? (ushort)22 : (ushort)23))
                foreach (var line in lines)
                    EventEffects.Say(World, line.LeftSpeaks ? line.Left : line.Right, line.Text);
            // 묻는 동안 바뀌었을 수 있어 다시 본다. 맺기는 게임의 알림·연출과 함께 한다.
            string? refusal = PairRefusal(first, second, kind);
            if (refusal is not null || !first.Bond(second, kind, presented: true))
                EventEffects.Say(World, self.Id, (refusal ?? "두 사람을 맺어 줄 수 없었습니다") + ".");
            else
                AddDeed($"{a}와(과) {b}를 {relation}(으)로 맺어 주었다", x);
        });
    }

    // 친목 주선: 금 500 을 내고, 두 장수의 친밀을 서로 다음 단계의 맨 아래 값으로 올린다(이미 더 높으면 그대로).
    private static int NextStageIntimacy(IntimacyStage stage) => stage switch
    {
        IntimacyStage.Hatred => -29,
        IntimacyStage.Disregard => 0,
        IntimacyStage.Unknown => 1,
        IntimacyStage.Acquainted => 15,
        IntimacyStage.Favor => 45,
        _ => 100
    };

    private void RunFriendship(List<Officer> locals, ushort self)
    {
        var funds = World.GetPlayer().Resources;
        if (funds.Money < FriendshipGold)
        {
            World.Notify($"소지금이 부족합니다. 친목 주선에는 금 {FriendshipGold:N0} 이 듭니다.");
            return;
        }
        if (ChooseMatchmakingOfficer(OfficerRelation.None, locals, self, null) is not { } first ||
            ChooseMatchmakingOfficer(OfficerRelation.None, locals, self, first) is not { } second)
            return;
        string a = OfficerName(first), b = OfficerName(second);
        if (World.AskConfirm($"금 {FriendshipGold:N0} 을 들여 {a}와(과) {b}의 자리를 마련하시겠습니까?") != true)
            return;
        // 묻는 동안 바뀌었을 수 있어 다시 본다.
        uint before = funds.Money;
        string? refusal = before < FriendshipGold ? "소지금이 부족합니다" : PairRefusal(first, second, OfficerRelation.None);
        if (refusal is not null)
        {
            EventEffects.Say(World, self, refusal + ".");
            return;
        }
        var from = first.Stage(second);
        int target = NextStageIntimacy(from);
        funds.SetMoney(before - FriendshipGold);
        first.SetIntimacy(second, Math.Max(first.Intimacy(second), target));
        second.SetIntimacy(first, Math.Max(second.Intimacy(first), target));
        if (first.Stage(second) == from)
        {
            funds.SetMoney(before);
            EventEffects.Say(World, self, "두 사람의 사이를 바꾸지 못했습니다.");
            return;
        }
        EventEffects.Say(World, self, $"{a}와(과) {b}의 사이가 「{StageName(from)}」에서 「{StageName(first.Stage(second))}」(으)로 가까워졌습니다.");
        AddDeed($"{a}와(과) {b}의 친목을 주선했다", first.Id);
    }

    // 게임 장수 일람(교류의 무장 선택 창)을 기다리며 띄운다. 둘째는 첫 장수를 기준으로 친밀·관계 칸을 보이고 맺을 수
    // 있는 장수만 싣는다. 후보가 없으면 알리고, 고르지 않으면 null.
    private Officer? ChooseMatchmakingOfficer(OfficerRelation kind, List<Officer> locals, ushort self, Officer? first)
    {
        // 주인공의 의형제는 결연 후보에서 뺀다. 주인공이 교류로 의형제를 맺을 때와 같고, 주인공 쪽에서 보기에도 맞다.
        var me = World.Officer(self);
        var pool = kind == OfficerRelation.SwornSibling
            ? locals.Where(officer => officer.Relation(me) != OfficerRelation.SwornSibling).ToList()
            : locals;
        var candidates = first is { } a
            ? pool.Where(officer => officer != a && PairRefusal(a, officer, kind) is null).ToList()
            : kind == OfficerRelation.None
                ? pool.Where(officer => pool.Any(other => other != officer && PairRefusal(officer, other, kind) is null)).ToList()
                : pool.Where(officer => FirstRefusal(officer, kind) is null).ToList();
        if (candidates.Count == 0)
        {
            World.Notify(first is { } b
                ? kind == OfficerRelation.None
                    ? $"{OfficerName(b)}와(과) 친목을 주선할 장수가 없습니다.\n친밀이 아직 경애가 아닌 장수여야 합니다."
                    : $"{OfficerName(b)}와(과) 맺을 수 있는 장수가 없습니다.\n친밀이 경애이고 자리가 남은 장수여야 합니다."
                : "이 도시에는 맺어 줄 수 있는 장수가 없습니다.");
            return null;
        }
        int? id = DialogComponent.ChooseOfficer(candidates.Select(officer => officer.Id).ToArray(), first?.Id ?? self,
            first is { } c ? $"{OfficerName(c)}와(과) 맺어 줄 무장을 선택해주십시오" : "중매할 첫 번째 무장을 선택해주십시오");
        ProbeSchemeBattle($"만남 주선: 일람 고름 {id}");
        return candidates.FirstOrDefault(officer => officer.Id == id);
    }

    private void Guard(string step, System.Action action)
    {
        ProbeSchemeBattle($"만남 주선: {step}");
        try { action(); }
        catch (Exception error) { ProbeSchemeBattle($"만남 주선 실패: {step} {error}"); }
    }

}
