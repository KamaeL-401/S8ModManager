using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Titles;

// 궁성 「야간 평정」(docs/design/Wind_Travel_Night_Facilities.md 「야간 궁성의 선행 판정」, 첫 시연: 현지 태수 직접 입장 +
// 임무 재배정). 밤 궁성에서 평정실 장면을 열고 그 안에 원본 「임무명령」 창을 띄운다(night_work_decide.inl).
// 창은 지금 맡은 임무로 열리고, 「결정」하면 바뀐 임무만 분기 임무 칸에 옮긴다. 임무실적·공적·금은 건드리지 않는다.
// 정규 평정 회차·보고·표창은 일어나지 않는다. 참모·일반 장수 호출은 다음 단계다.
// 밤에는 먼저 임무 정산창을 보이고, 닫으면 평정실로 들어간다.

// 밤 정산 장부: 장수별로 이번 분기에 이미 공적으로 바꾼 실적 합과 그때 준 공적. 분기 평가가 끝나면 지운다.
public sealed record NightDutyEntry(int Settled, int Merit);

// 야간 평정실에 들어가 있는 동안의 표시. 그 사이의 저장을 불러오면 같은 밤의 평정실로 다시 들어간다.
public sealed record NightCouncilVisit(int Year, byte Month, ushort City);

public sealed partial class TitleMod
{
    private const string NightCouncilSaveKey = "s8.pungun.night-council.v1";
    private const string NightDutySaveKey = "s8.pungun.night-duty.v1";
    private UiScene? nightSettleScene;
    private readonly Dictionary<ushort, int> nightEvaluating = [];
    private int nightCouncilMenu;
    private bool nightCouncilOpening, nightCouncilOpen, nightCouncilEnterPending, nightCouncilResuming,
        nightCouncilLeaving;
    private uint nightCouncilGeneration; // 방을 연 때의 저장 세대

    private void RegisterNightCouncil()
    {
        nightCouncilMenu = AddMenu(MenuSurface.Palace, "야간 평정", OpenNightCouncil, templateId: 0, insertAfter: 0);
        World.WorkResearchRequested += TakeBackNightMerit;
        World.PlayerReady += EnterNightCouncilRoom;
        World.PlayerReady += LeaveClosedNightCouncil;
    }

    private void MarkNightCouncil(bool inside)
    {
        if (World.SessionId == 0)
            return;
        nightCouncilGeneration = World.SaveGeneration;
        World.SaveData.Set(NightCouncilSaveKey, inside && World.Date is { } date && ProtagonistCity() is { } city
            ? new NightCouncilVisit(date.Year, (byte)date.Month, city) : null);
    }

    // 평정실에 있다가 다른 저장을 불러왔다. 앞 판의 방은 끝난 것으로 보고 새 판에 새벽을 적지 않는다.
    private void ForgetLoadedNightCouncil(ulong session)
    {
        if (!nightCouncilOpen || World.SaveGeneration == nightCouncilGeneration)
            return;
        nightCouncilOpen = nightCouncilOpening = nightCouncilEnterPending = nightCouncilResuming =
            nightCouncilLeaving = false;
        LockNightCouncilMenus(false);
    }

    // 야간 평정 중의 저장을 불러왔다: 정산 없이 평정실로 다시 들어간다. 주인공이 이미 출진했으면 네이티브가 바로 임무명령을 연다.
    private void ResumeNightCouncil()
    {
        if (World.SessionId == 0 || nightCouncilOpen ||
            World.SaveData.Get<NightCouncilVisit>(NightCouncilSaveKey) is not { } visit)
            return;
        if (!IsCityNight() || World.Date is not { } date ||
            (date.Year, (byte)date.Month) != (visit.Year, visit.Month) ||
            ProtagonistCity() != visit.City || CurrentDawn() is not null || StayingAway() || CheatMonthlyCouncil())
            return; // 달이 지나면 표시가 있어도 맞지 않으므로 지우지 않는다(불러오는 도중에도 불린다)

        ProbeSchemeBattle("야간 평정: 저장을 불러와 평정실로 다시 들어감");
        nightCouncilOpening = nightCouncilOpen = nightCouncilResuming = true;
        nightCouncilGeneration = World.SaveGeneration;
        RequestNightCouncilRoom();
    }

    // 정산창이 닫히는 동안에는 평정실을 열 수 없다(창이 남아 있으면 거절). 다음 플레이어 차례에 연다.
    private void RequestNightCouncilRoom()
    {
        nightCouncilEnterPending = true;
        World.RequestPlayerReady();
    }

    private void EnterNightCouncilRoom()
    {
        if (!nightCouncilEnterPending)
            return;

        nightCouncilEnterPending = false;
        bool resuming = nightCouncilResuming;
        nightCouncilResuming = false;
        if ((ProtagonistActionDone() && !resuming) || CheatMonthlyCouncil())
        {
            // 정산 중 행동이 끝났거나 매월 평정을 켰으면 새벽으로 넘기지 않고 돌아간다.
            nightCouncilOpen = false;
            RefreshNightCouncilMenu();
            return;
        }

        Guard("야간 평정", () =>
        {
            LockNightCouncilMenus(true);
            try
            {
                CouncilRoomScene.OpenWithCommands(ProtagonistCampaignCity());
                MarkNightCouncil(true);
            }
            catch
            {
                // 행군 같은 원본 장면이 같은 경계에서 돌면 거절된다. 다시 누를 수 있게 되돌린다.
                LockNightCouncilMenus(false);
                nightCouncilOpen = false;
                if (resuming)
                    MarkNightCouncil(false); // 다시 시도하느라 되풀이하지 않는다
                throw;
            }
        });
    }

    // 야간 평정실에서는 모드가 붙인 비책·기법·건설을 흐리게 한다(출진·외교는 네이티브가 막는다). 닫으면 되돌린다.
    private void LockNightCouncilMenus(bool locked)
    {
        const string reason = "야간 평정에서는 쓸 수 없습니다.";
        if (locked)
        {
            foreach (int menu in new[] { schemeListMenu, reformCouncilMenu, constructionCouncilMenu })
                if (menu != 0)
                    SetMenuDisabled(menu, true, reason);
            if (campaignMenu != 0)
                SetMenuDisabled(campaignMenu, false); // 전역 선포는 야간 평정에서만 연다
            return;
        }

        RefreshSchemeListMenu();
        RefreshReformCouncilMenu();
        if (constructionCouncilMenu != 0)
            SetMenuDisabled(constructionCouncilMenu, false);
        if (campaignMenu != 0)
            SetMenuDisabled(campaignMenu, true, CampaignDayReason);
    }

    private Dictionary<ushort, NightDutyEntry> LoadNightDuty() =>
        World.SaveData.Get<Dictionary<ushort, NightDutyEntry>>(NightDutySaveKey) ?? [];

    // 주인공 도시에 머무는 같은 세력 장수(주인공 포함).
    private List<ushort> NightCityOfficers()
    {
        var found = new List<ushort>();
        if (World.Protagonist?.GetComponent<OfficerAffiliationComponent>()
            ?.Read() is not { CityId: { } city, ForceId: { } force })
            return found;

        for (ushort id = 1; id < 0x1450; ++id)
            if (World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is { } other &&
                other.CityId == city && other.ForceId == force)
                found.Add(id);
        return found;
    }

    // 정산창: 이번 분기 임무실적 가운데 아직 정산하지 않은 몫을 원본 공적 계산으로 바꾸고 일람표로 보인다.
    // 닫으면 평정실로 들어간다.
    private void ShowNightSettlement()
    {
        var ledger = LoadNightDuty();
        var rows = new List<UiRow>();

        foreach (ushort id in NightCityOfficers())
        {
            var (duty, total) = DutyMerit.Read(id);
            if (duty is < 1 or > 5)
                continue;

            var entry = ledger.GetValueOrDefault(id) ?? new NightDutyEntry(0, 0);
            int gained = DutyMerit.Settle(id, entry.Settled);
            if (total > entry.Settled)
                ledger[id] = entry = new NightDutyEntry(total, entry.Merit + gained);
            rows.Add(new UiRow(rows.Count, OfficerName(World.Officer(id)),
                $"{DutyName(duty)}  실적 {total}  ·  오늘 공적 +{gained}  (이번 분기 밤 정산 {entry.Merit})"));
        }

        World.SaveData.Set(NightDutySaveKey, ledger);
        ProbeSchemeBattle($"야간 평정: 정산 {rows.Count}명");
        if (rows.Count == 0)
        {
            World.Notify("이번 분기에 정산할 임무실적이 없습니다.");
            RequestNightCouncilRoom();
            return;
        }

        nightSettleScene?.Dispose();
        nightSettleScene = new UiScene();
        var list = nightSettleScene.Create("NightSettlement");
        list.ViewOnly = true; // 고를 것 없는 일람표: 확인 단추만

        list.Closing = (_, _) =>
        {
            nightSettleScene?.Dispose();
            nightSettleScene = null;
            RequestNightCouncilRoom();
        };

        list.Show(DialogKind.List, "임무 정산", rows,
            caption: "밤에 정산한 공적은 분기 말 정규 평가에서 그만큼 빠집니다");
    }

    private static string DutyName(int duty) => duty switch
    {
        1 => "개간", 2 => "상업", 3 => "기술", 4 => "보수", _ => "치안",
    };

    // 분기 평가(1C80A90) 앞뒤. 평가가 실적을 지운 장수는 정규 공적을 다 받았으므로 밤에 준 만큼 뺀다.
    private void TakeBackNightMerit(WorkResearchRequest request)
    {
        if (request.Action == WorkResearchAction.Evaluating)
        {
            nightEvaluating.Clear();
            foreach (var (id, _) in LoadNightDuty())
                if (DutyMerit.Read(id).Total > 0)
                    nightEvaluating[id] = request.Officer;
            return;
        }

        if (request.Action != WorkResearchAction.Evaluated || nightEvaluating.Count == 0)
            return;

        var ledger = LoadNightDuty();
        foreach (var (id, city) in nightEvaluating)
        {
            if (city != request.Officer || DutyMerit.Read(id).Total != 0 || !ledger.Remove(id, out var entry))
                continue;
            DutyMerit.Take(id, entry.Merit);
            ProbeSchemeBattle($"야간 평정: 분기 평가 뒤 장수 {id} 공적 -{entry.Merit}");
        }

        nightEvaluating.Clear();
        World.SaveData.Set(NightDutySaveKey, ledger);
    }

    private static bool IsStrategistRole(byte? role) => role is 4 or 5 or 6;

    // 이 도시의 태수 또는 같은 도시의 군사. 도독은 늘 태수를 겸하므로 같은 도시 군사는 그 태수의 군사다.
    private bool IsLocalGovernor()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self || ProtagonistCity() is not { } city)
            return false;
        if (World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().GovernorId is not { } governor)
            return false;
        return governor == self.Id ||
               IsStrategistRole(World.Protagonist.GetComponent<OfficerAffiliationComponent>()?.Read().RoleId);
    }

    private void RefreshNightCouncilMenu()
    {
        if (nightCouncilMenu == 0)
            return;

        // 밤에 보일 때는 SetMenuDisabled 가 함께 보이게 한다. 숨김을 먼저 풀면 흐림도 풀렸다가 다시 걸려
        // 시설 명령 목록이 매번 다시 지어지고 마우스 올림 설명 띠가 지워진다.
        if (!IsCityNight())
        {
            SetMenuHidden(nightCouncilMenu, true);
            return;
        }

        // 까닭은 흐릴 때만 단다. 고를 수 있을 때 달면 마우스를 올린 설명 띠가 임무명령 창 위에 남는다.
        string? reason = NightCouncilBlocked();
        SetMenuDisabled(nightCouncilMenu, reason is not null, reason);
    }

    // 정규 평정(1·4·7·10월)의 바로 앞 달(3·6·9·12월)에는 열지 않는다(12-07 사용자 지시).
    private static bool BeforeCouncilMonth(GameDate date) => date.Month % 3 == 0;

    // 통합치트의 「매월 평정 실시」가 표시하는 현재 값을 읽는다. 판별할 수 없는 판만 저장값을 쓴다.
    private static bool CheatMonthlyCouncil()
    {
        nint cheat = LoadedModule("hid.dll");
        if (cheat == 0)
            return false;

        // palette_cheat.inl의 council_begin 직후(+8)에 있는 movzx eax, byte ptr [rip+disp32].
        nint header = cheat + Marshal.ReadInt32(cheat, 0x3C);
        int size = Marshal.ReadInt32(header, 0x50);

        int load = (Marshal.ReadInt32(header, 8), size) switch
        {
            (0x6B0973B4, 0x600000) => 0x146F8C, // 1.13
            (0x6B0BFFAA, 0x604000) => 0x14752C, // 1.14
            (0x6B12985F, 0x636000) => 0x16006C, // 1.15
            (0x6B154D5D, 0x63A000) => 0x1618AC, // 1.152
            (0x6B157715, 0x64A000) => 0x16265C, // 1.153
            (0x6B1A4378, 0x661000) => 0x16688C, // 1.16
            (0x6B237EB0, 0x6A7000) => 0x17F96C, // 1.17
            _ => 0
        };

        if (load != 0 && (Marshal.ReadInt32(cheat, load) & 0xFFFFFF) == 0x05B60F)
        {
            int flag = load + 7 + Marshal.ReadInt32(cheat, load + 3);
            if ((uint)flag < size)
                return Marshal.ReadByte(cheat, flag) != 0;
        }

        var path = new System.Text.StringBuilder(520);
        int length = ModulePath(cheat, path, path.Capacity);
        if (length <= 0 || length >= path.Capacity)
            return false;

        string ini = Path.Combine(Path.GetDirectoryName(path.ToString()) ?? "", "monthly_council.ini");
        return ProfileInt("Council", "Monthly", 0, ini) != 0;
    }

    [System.Runtime.InteropServices.DllImport("kernel32.dll", EntryPoint = "GetModuleFileNameW",
        CharSet = System.Runtime.InteropServices.CharSet.Unicode, ExactSpelling = true)]
    private static extern int ModulePath(nint module, System.Text.StringBuilder path, int size);

    [System.Runtime.InteropServices.DllImport("kernel32.dll", EntryPoint = "GetPrivateProfileIntW",
        CharSet = System.Runtime.InteropServices.CharSet.Unicode, ExactSpelling = true)]
    private static extern int ProfileInt(string section, string key, int fallback, string file);

    // 거주 도시가 아닌 곳에서 밤을 맞아 묵는 중. 야간 평정과 밤 부름은 열지 않는다(12-12).
    // [게임 뿌리 +0xF0] 은 외출해 가 있는 도시(본거지면 0), [+0xE0] 주인공 기록의 +0x20 은 본거지.
    // 둘 다 +8 이 도시 번호다(S8.Pungun.Travel 의 location 과 같다).
    private static bool StayingAway()
    {
        nint root = ReadPointer(GameCode.ModuleBase + GameRootPointer);
        nint away = root == 0 ? 0 : ReadPointer(root + 0xF0);
        nint hero = root == 0 ? 0 : ReadPointer(root + 0xE0);
        nint home = hero == 0 ? 0 : ReadPointer(hero + 0x20);
        ushort City(nint place) => BitConverter.ToUInt16(GameCode.Read(place + 8, sizeof(ushort)));

        return away != 0 && home != 0 && City(away) != City(home);
    }

    // 주인공 기록 +0x320 비트 1: 이번 달 행동이 끝났다(도시를 옮겨지거나 신분이 바뀌면 켜지고 월초에 꺼진다).
    // 원본 평정 갱신(19798F0 의 1979B77)은 이 비트가 있으면 「진행」을 보기 전에 평정을 끝낸다(이슈 38).
    private static bool ProtagonistActionDone()
    {
        nint root = ReadPointer(GameCode.ModuleBase + GameRootPointer);
        nint hero = root == 0 ? 0 : ReadPointer(root + 0xE0);
        return hero != 0 && (GameCode.Read(hero + 0x320, 1)[0] & 2) != 0;
    }

    private string? NightCouncilBlocked()
    {
        if (ProtagonistActionDone())
            return "이번 달에는 더 행동할 수 없어 야간 평정을 열 수 없습니다.";
        if (StayingAway())
            return "다른 도시에 묵는 중에는 야간 평정을 열 수 없습니다.";
        if (CurrentDawn() is not null) // 이 밤에 이미 평정을 마쳐 새벽이 됐다(12-12)
            return "오늘 밤 평정은 이미 마쳤습니다.";
        if (CheatMonthlyCouncil())
            return "통합치트의 매월 평정을 사용하는 중에는 야간 평정을 쓸 수 없습니다.";
        if (!IsLocalGovernor())
            return "이 도시의 태수나 군사만 밤에 평정실에 들어갈 수 있습니다.";
        if (World.Date is { } date && BeforeCouncilMonth(date) && !ProtagonistCampaignCity()) // 전역 중엔 연다(12-09)
            return "다음 달 정규 평정을 앞두고 있어 야간 평정을 열 수 없습니다.";

        return null;
    }

    private void OpenNightCouncil()
    {
        if (!IsCityNight() || NightCouncilBlocked() is not null || nightCouncilOpen)
            return;
        Guard("야간 평정", () =>
        {
            nightCouncilOpening = true;
            nightCouncilOpen = true;
            ShowNightSettlement();
        });
    }

    // OnEvent 에서 먼저 묻는다. 처리했으면 참.
    private bool HandleNightCouncilEvent(ScriptEvent kind, int value)
    {
        if (kind == ScriptEvent.CouncilRoomReady && nightCouncilOpening && value == 1)
        {
            nightCouncilOpening = false; // 원본 명령 메뉴가 떴다. 「진행」을 누르면 네이티브가 임무명령 창을 연다
            return true;
        }

        if (kind == ScriptEvent.CouncilRoomReady && nightCouncilOpening)
        {
            nightCouncilOpening = false;
            long result = CouncilRoomScene.OpenWorkDecide();
            if (result != 0)
            {
                ProbeSchemeBattle($"야간 평정: 임무명령 창을 열지 못함({result})");
                CouncilRoomScene.Close();
                nightCouncilOpen = false;
            }

            return true;
        }

        if (kind == ScriptEvent.NightWorkClosed && nightCouncilOpen)
        {
            try
            {
                CouncilRoomScene.Close();
            }
            catch (EngineCallException error) when (error.Status == ConnectionStatus.StaleSession)
            {
                // 창이 떠 있는 동안 세션이 바뀌어 네이티브가 방을 직접 닫았다.
                ProbeSchemeBattle("야간 평정: 세션이 바뀌어 평정실을 네이티브가 닫음");
            }
            finally
            {
                EndNightCouncil(); // 닫기가 거절돼도 메뉴 잠금 해제와 새벽 전환은 해야 한다
            }

            // 야간에는 분기 임무 확정 절차를 거치지 않는다. 이번에 바뀐 연구와 건설도 기술 임무에서 분리한다.
            if (value == 1 && World.SaveGeneration == nightCouncilGeneration && ProtagonistCity() is { } city)
            {
                DetachResearchers(officer => CityOf(officer) == city, night: true);
                UpdateResearchCommand(LoadResearch());
            }

            return true;
        }

        return false;
    }

    // 평정실이 임무명령 창을 거치지 않고 닫혔을 때(퇴임처럼 신분이 바뀌면 게임이 방을 닫는다). OnUiClosed 에서 부른다.
    // 정산창이 닫힌 직후의 닫힘(방 열기 전)은 건너뛴다.
    private void EndNightCouncilIfRoomClosed()
    {
        if (!nightCouncilOpen || nightCouncilOpening || nightCouncilEnterPending)
            return;
        nightCouncilLeaving = true;
        World.RequestPlayerReady();
    }

    // 평정실 안에서 불러오기나 타이틀로 나가기를 해도 방이 같은 모양으로 닫힌다. 그때 새벽으로 넘기면 불러오는 화면 위에
    // 동이 튼다는 안내가 뜬다(12-20). 밤 도시로 정말 돌아온 플레이어 차례까지 미루고, 그 사이 다른 판이 열리면 버린다.
    private void LeaveClosedNightCouncil()
    {
        if (!nightCouncilLeaving)
            return;
        nightCouncilLeaving = false;
        if (nightCouncilOpen)
            EndNightCouncil();
    }

    private void EndNightCouncil()
    {
        if (World.SaveGeneration != nightCouncilGeneration)
        {
            ForgetLoadedNightCouncil(World.SessionId);
            return;
        }

        LockNightCouncilMenus(false);
        nightCouncilOpen = false;
        MarkNightCouncil(false);
        BeginDawn(); // TitleDawnTavern.cs. 새벽을 먼저 적어야 아래 갱신이 단추를 흐린다.
        RefreshNightCouncilMenu();
    }
}
