# 「바람이 가는 길」 자유도 확장 기획서 v0.5 — 구현 사전조사

조사일 2026-12-05. 가지 `pungun-next/city52`, 폴더 `S8ModManager-pungun-next`.
기획서 원문: 구글 드라이브 「풍운(風雲) 10PK 「바람이 가는 길」 — 도시·장수제 자유도 확장 기획서 v0.5」
(문서 번호 `1ws7OWxn37C_6wEirNZlAxUD9ysvvVm-cCj_5wYojbP0`).

이 문서는 기획서의 남은 항목마다 **이미 있는 것 / 부를 수 있는 함수·주소 / 빈칸 / 구현 순서**를 적는다.
다른 세션은 이 문서와 여기 적힌 파일만 읽고 바로 구현에 들어가면 된다. 주소는 모두 게임 실행 파일 기준 RVA.

> 주의: 조사 시점에 `city_night*.cpp/h`, `TitleDuelPromise.cs`, `S8.Scripting/Practice.cs`,
> `docs/design/Wind_Travel_Night_Facilities.md` 는 아직 커밋되지 않았고(`??`),
> `TitleMatchmaking.cs`, `TitleMod.cs`, `chronicle_scene_services.inl` 은 고친 채 미커밋(`M`)이다.
> 마지막 커밋은 `edd5850`(만남 주선). 작업 전에 `git status` 로 상태를 다시 볼 것.

---

## 0. 공용 도구 (모든 항목에서 씀)

| 용도 | 위치 |
|---|---|
| 슬롯별 저장(C#) | `World.SaveData.Get<T>/Set<T>(key)` — `GameWorld.cs:85`, `WorldSaveData.cs:9`. `SessionId==0`(불러오는 중)이면 쓰지 말 것(`TitleMod.cs:1045`, 이슈 6) |
| 슬롯별 저장(네이티브 곁 파일) | `src/mods/S8.Pungun.Cities/city_save.cpp` — `<세이브>.cities.bin`, MAGIC `S8CITY01`. 훅 `STAGE_SAVE 0x16D0270`, `COMPLETE_SAVE 0x16D04C0`, `LOAD_SAVE 0x16CCC70`, 슬롯 경로 `0x1791110`(28–31행). 블록 태그 방식(`NGT1` 등) — 새 블록은 끝에 덧붙이고 `read_sidecar`(108행)에서 태그로 판별 |
| 게임 작업 안 실행 | `World.RequestPlayerReady()` + `PlayerReady` 사건 |
| 시설 메뉴 | `AddMenu(MenuSurface.*, ...)`, `SetMenuHidden`, `FacilityMenuOpening` 사건(`TitleMod.cs:1040–1051`). `MenuSurface` 는 `GameUi.cs:82`. 네이티브 훅은 `native_menus.inl:1290–1300`(주점 `0x16066D0` 모드 명령 0xFF10~, 자택 `0x1606070` 0xFF28~, 공방 `0x1607BA0` 0xFF18~, 궁성 `0x16094B0`, 사당 `0x1605E20`) |
| 창 | `World.AskConfirm`, `World.Notify`, `DialogComponent.ChooseOfficer`(`Ui.cs:271`), `UiScene.Create(...).Show(DialogKind.List, ...)` |
| 대사 | `EventTalk.PlayEventTalk / PlayWaiting`(원본 `0x1B42700`, 최대 10줄), `EventEffects.Say` |
| 연의전 | `ChronicleEvents`(칸 0~4, `ChronicleKind.Request=3`, `Guidance=6`, 불러온 뒤 재등록 필요), `ChronicleScript`(`ChronicleScript.cs:104`, `Describe/IsComplete/Run`, `ChronicleChoice<T>` 77행). 예: `TitleBattleGroupStory.cs:56` |
| 행동력 | `Officer.ActionPoints { get; set; }`(byte, `Handles.cs:31`), `EntityValueKind.ActionPoints`(`EntityData.cs:98`) |
| 밤 판정 | 네이티브 `S8IsCityNight()`(`city_night.cpp:97`). C# 은 `TitleMatchmaking.cs:21–26` 처럼 `GetModuleHandleW("S8.Pungun.Cities.dll")` 로 찾아 부름 |
| 월 변경 | `World.MonthChanged`(달 넘기기 `1BDC950` 직후, 월 행동력 회복·정산 `1C7AEB0`/`1C76E50` **앞**에 옴 — 9-0 참조). 구독 예 `TitleMod.cs:256–271` |
| 장수 소재·관계 | `OfficerAffiliationComponent.Read().CityId / RoleId`(11~14 제외), `Officer.Intimacy(other)/SetIntimacy/Stage()`(`Handles.cs:80`, 0 미지·1~14 지기·15~44 호의·45~99 신뢰·100 경애). 면식 플래그는 따로 없고 친밀 ≠ 0 으로 판정. 이웃 도시 `EntityValueKind.AdjacentCity` |
| 현지 장수 훑기 | `TitleMatchmaking.cs:83–96` `LocalOfficers`(1~5200, 신분 0·11~14 제외) |

---

## 1. 밤의 도시 커맨드

### 1-1. 휴양 → 같은 달 밤 → 다음 달 (완성, 게임 안 확인만 남음)

- `src/mods/S8.Pungun.Cities/city_night.cpp`
  - `confirm_rest`(46–81행): `0x182E8F9` 의 예/아니오 창 `0x16710` 호출을 미드훅. 이번 달이 밤이 아니면 세 단추 창 `0x12CF40`("야간에 활동하시겠습니까?", 「결과」 단추 글 `0x4C4`).
    - 예 → `saved_month=date`, 환경 갱신 `0x1BD1C60`, 반환 0 → 같은 달 유지.
    - 결과 → 반환 1 → 원본 월말 처리.
    - 이미 밤이면 원본 확인창 → 두 번째 휴양이 원본 휴양·월 변경.
  - 날짜 `player_month()`(29–36행): world `0x2E98BC8` +0x72D0 연, +0x72D2 월.
  - 환경: `0x184EA80` 호출 네 곳 `0x1BD1CC5, 0x1BDA8DD, 0x1B97205, 0x1BDF9A8` 을 덮어 환경 12(밤).
  - 내보내기: `S8IsCityNight`(97), `night_month`(92), `restore_night_month`(99).
  - 저장: 곁 파일 태그 `NGT1`(`city_save.cpp:91–92` 쓰기, 110·131–133 읽기).
- 상태 근거: `docs/design/scripting-city-lifecycle-analysis-20261104.md:21` — `CityStateRest` vtable `0x2698838`, 처리 `0x182E690`, 반환 0 → 상태 3, 0 아님 → 상태 45.
- **남은 일**: 연타·취소·저장 후 같은 달 밤 복원과 약속 키가 함께 살아나는지 게임 안 확인. 밤에 원본 주점 메뉴를 어떻게 둘지는 코드에 정해진 것이 없음(기획 결정 필요).

### 1-2. 주점 「소문 듣기」 — **없음, 새로 만듦**

사양: 행동력 5, 금 0, 주인공 월 2회·같은 도시 월 1회. 주제 셋(겨룰 상대 / 배울 사람 / 도움이 필요한 사람) 중 후보가 있는 것만 표시. 새 단서를 수첩에 적을 때만 비용·횟수 차감. 이미 받은 의뢰의 상대 소재 재확인은 무료. 등록 도시만 행선지로, 미발견 장수 정보는 공개 안 함. 뒤이어 「이 도시에서 만나기 / 성문 목적지에 표시 / 기록만」. 사양 원문은 `docs/design/Wind_Travel_Night_Facilities.md:43`.

구현 재료:
- 메뉴: `AddMenu(MenuSurface.Tavern, "소문 듣기", ...)` + `FacilityMenuOpening` 에서 `IsCityNight()` 로 숨김(만남 주선과 같은 방식, `TitleMatchmaking.cs:34–38`).
- 횟수 저장: 새 키(예: `s8.pungun.rumor.v1`) — `{Year, Month, Used, Cities[]}`. 월이 다르면 읽을 때 비움(`TitleDuelPromise.cs:34–42` 의 지연 만료 방식 그대로).
- 행동력: `Officer.ActionPoints` 검사 후 직접 뺌.
- 주제별 후보:
  - 겨룰 상대 → 진행 중 의뢰(2장)의 상대 + 공개 도전자.
  - 배울 사람 → 특기 보유자 훑기(3장 `OfficerTrainingComponent.GetSkill`).
  - 도움이 필요한 사람 → 중재 사건(2-4).
- 성문 목적지 표시: 외출 즐겨찾기 `TravelPlacesKey="travel-places"`(`TitleTravel.cs:29,154,405–411`) 옆에 "표시 목적지" 하나를 더 두는 것이 가장 쉬움. 이동은 시작하지 않음.

### 1-3. 수첩 — **없음, 새로 만듦**

소문 단서·약속·의뢰 진행을 한곳에 보여 줄 저장 구조와 목록 창이 없다. 제안 키 `s8.pungun.notebook.v1`: 항목 `{Kind(대결/스승/분쟁), Officer, City, Source(소문/의뢰), Year, Month}`. 화면은 `UiScene ... DialogKind.List` 로 충분.

### 1-4. 주점 「만남 주선」 (있음, 범위 좁음)

- `TitleMatchmaking.cs` — 메뉴 16–17행, 밤 판정 21–26, 숨김 34–38, 선택 40–81(혼인 중매 / 의형제 / **대결 약속** → `OpenDuelKindChoice`), 151–154 `BookDuelPromise` 로 넘김. 8행 주석 "「대결 약속」은 아직 없다" 는 낡음 — 고칠 것.
- **빈칸**: 소개받은 장수(소문 단서)·의뢰 상대를 후보에 넣지 않음(지금은 면식 있는 현지 장수만). 「의뢰 도전」과 「친선 연습」 구분 없음.

### 1-5. 자택·여관 「약속 대결」 (있음, 의뢰 연결 없음)

- `TitleDuelPromise.cs`
  - `DuelPromise(Year, Month, City, Officer, DuelKind)`(8행), `DuelPromiseState(Promise?, Year, Month, Fought[])`(11행), 키 `s8.pungun.duel-promise.v1`(21행).
  - 메뉴 `MenuSurface.Residence` "약속 대결"(28행) — 자택·여관 공용, `PlaceName`(45행).
  - 예약 `BookDuelPromise`(92–122), 실행 `OpenResidenceDuel → RunResidenceDuel`(124–150), 승부 `StartPromisedDuel`(153–173).
- 승부 엔진: `S8.Scripting/Practice.cs` `Practice.Cost(rival, debate)`, `Practice.Start(rival, debate)` → `PracticeResult { Failed=0, Won=1, Lost=2, Refused=3 }`. 네이티브 `chronicle_scene_services.inl:393–418` `start_practice`: 비용 `0x1796470(me, 0x50 토론 / 0x55 대련)`, 실행 `0x1856A00(me, you, debate)`(원본이 거절·장면·행동력·보상 처리), 승패는 뿌리 `+0x5C88/+0x5C8A`(대련 횟수/승), `+0x5C8C/+0x5C8E`(토론 횟수/승) 전후 비교. 장수 포인터 `0x21BDF0 + id*8`, 주인공 뿌리 +0xE0.
- **빈칸**
  1. 결과를 버림 — `PracticeResult` 를 받아 의뢰 전적(2장)에 넣을 것.
  2. `Fought` 를 시작 **전**에 기록(166행) → 원본이 거절해도 그달 재시도 불가. 사양은 "실제 대결 시작 전에는 횟수를 쓰지 않는다" 이므로 `Refused/Failed` 면 되돌려야 함.
  3. `DuelPromise` 에 목적(의뢰 도전/친선 연습, 후속 사사 문답) 칸 없음. 저장 형식 판을 v2 로 올릴 것.
  4. 낮에 같은 상대를 이기면 남은 밤 약속 해제 — 처리 없음.
  5. 패배 시 "해당 상대와의 밤 재도전은 다음 달" — 지금 `Fought` 로 대체되고 있으니 그대로 쓰면 됨.
- 주의: 진짜 전투용 단기접전을 특정 장수와 여는 API 는 없다. 교류 대련(`Practice`, `debate=false`)만 쓸 수 있다.

### 1-6. 부재·월말·저장

- 월말 만료는 읽을 때 지연 처리(동작은 맞음). 소문 횟수도 같은 방식.
- 실행 직전 상대 소재 재확인은 `RunResidenceDuel` 에 있음. 출진·포로·사망·여행 중 검사는 **여행 중**(4장 부재 표시)이 생기면 같이 넣을 것.

---

## 2. 첫 시연 의뢰 「중원의 논객」 (제북 52번)

### 2-1. 원본 청부 틀 (있음)

- C# API `S8.Scripting/TavernRequests.cs`: `TavernRequest(ushort Id, byte Command, ushort Client, string Title, bool MayEvict)`(8행), `Register(requests, offers, dialogBase, host, cost)`(36행, 실행당 1회), `SetOffers(ids)`(71행, 달마다 다시), `Unregister`(32행). 네이티브 사양 `script_api.h:556–583`, 처리 `native_ui_services.inl:29–80`.
- 목록 상태 `0x18326C0` → `tavern_list_hook` → `populate_title_tavern_list`(`native_ui.cpp:1875`), 도시 청부 칸 `city+0x178` ×5(칸당 0x28).
- 완료 `0x175F0F0` → `complete_tavern_mission`(1998행) → 모드 의뢰는 `accept_title_request`(1753행): 414번을 본떠 종류 4, 수락 `0x1762D70`, 행동력 차감 `0x16F6290`. 후보 `0x17600E0`, 대사 `0x171CEC0`(`title_tavern_dialog` 1893행). 시설 단추 → `native_menus.inl:917` `complete_title_request_command`(완료 호출 동안만 종류 9).
- 자료: 청부 표 `data+0x5759C0[1..600]`, 진행 칸 `data+0x5960+i*0x30`(10칸), 완료 비트 `data+0x1EBD86`.
- 사건 `ScriptEvent.TavernMissionCompleted` 는 **처음 완료 때 한 번만**(`native_ui.cpp:2015–2021`).
- 명령 대역·단추 표: `docs/design/Scripted_World_Events.md` §627–700(시장 11~20, 주점 61~70, 원본 489 「상인들의 논쟁 해결」은 종류 9 주점 청부로 수락 즉시 완료됨 — 시장에서 수행하는 것은 종류 4(401~423)).

### 2-2. 막는 문제

1. **의뢰 번호가 없다.** 모드용 574~600(`native_ui.cpp:1623`) 27칸을 위명 의뢰(`TitleRequests.cs:13–24`, 대사 기준 `0x103071`, 의뢰인 5075, 행동력 50, 월 4개)가 다 씀. 선택지: (가) 범위를 늘린다(청부 표 크기·완료 비트 길이 확인 필요), (나) 위명 의뢰 칸 하나를 나눠 쓴다, (다) **원본 청부 틀을 쓰지 않고 주점 모드 메뉴(0xFF10~) + SaveData 로 단계 진행**. 여러 단계·재방문 보고가 필요하므로 (다)를 권함 — 원본 틀은 수락→단추→완료 한 번짜리라 맞지 않는다.
2. **시장에 `MenuSurface` 가 없다.** 중재(5단계)를 시장에서 열려면 `0x16085C0`(시설 4) 메뉴 훅을 `native_menus.inl` 에 추가하고 `MenuSurface.Market` 을 만든다. 또는 의뢰 `Command` 를 14~16 으로 두는 원본 경로.
3. 상대별 설전 기록이 게임에 없다(합계 `+0x5C8E` 뿐). 모드가 연 `Practice.Start` 결과만 세면 자유 토론은 자연히 빠진다.

### 2-3. 제안 저장 구조

키 `s8.pungun.request.debater.v1`, 주인공별:
```
{ Stage: 0 미수락 | 1 두 상대 진행 | 2 최종 상대 소개됨 | 3 최종 승리 | 4 보고 완료,
  HostCity: 52, Rivals: [id, id], Beaten: [id...], Final: id, Rewarded: bool,
  MediationCity, MediationState }
```
- 상대 고르기: 제북 이웃 도시(복양·제남, `AdjacentCity`)에 실제로 있는 문관(지력 높은 순) 중 둘. 고정 배역 금지(기획서).
- 승리 기록: `PracticeResult.Won` 이고 상대가 `Rivals` 에 있고 `Beaten` 에 없을 때만.
- 상대 전속·사망: 주점 재방문 때 소재 재조회, 사라졌으면 동급 상대 재소개(시험 항목).
- 기존 저장: 키 없음 = 미수락.

### 2-4. 칭호 「중원의 논객」과 중재

- 위명 저장은 `TitleMod.cs:12` `OfficerTitle(...)`, 키 `s8.titles.officers.v1`(31행). **행적 칭호와 섞지 말 것** — 새 키 `s8.pungun.deeds.v1`(장수별 칭호 목록 + 받은 연월).
- 한 번 지급 선례: `TitleStoryRewards.cs` `AwardStoryFame` + `CompletedStories`.
- 중재 대사·설득 선택지: `ChronicleScript` + `ChronicleChoice<T>` 또는 `EventTalk` + `AskConfirm`. 칭호가 있을 때만 「양쪽 말을 듣고 설득」 선택지를 보임.
- 표시 화면 없음 — 수첩(1-3)이나 장수 정보에 붙일 자리 결정 필요.

---

## 3. 사사 (스승 찾기·과제·소양)

- 특기 숙련(1..24, 단계 0..3): `OfficerTrainingComponent.GetSkill/SetSkill`(`EntityData.cs:123–127`), 네이티브 `entity_data_services.inl:208–215`(읽기 `0x1713150`, 쓰기 `0x17131E0`). 전법(1..35) `0x1713280/0x17133C0`. 문서 `docs/design/Script_Entity_Data_API.md:51,140`.
- 보유자·소재 찾기: 1..5200 훑기 + `CityId`.
- 친분 쌓기: 친밀 API(0장).
- **소양 포인트 읽기·쓰기 API 없음.** 단서만 있음:
  - 연의전 명령 640(종류 1~11, 수량)이 `0x179E360` 으로 지급. 근거 `docs/research/engi_20261128/data/result_indirect_examples.csv:3`(사건 769가 11종 5씩), `result_indirect.csv:2–3`(`0x1B94470` 종류 6 누적).
  - 11계통: 보병·기병·궁병·함선·군략·보조·둔갑 전법, 임무·지모·병과·군사 특기. 글 DataMsg 10293~10303.
  - 보주 트리 구조 `docs/design/Titles_Remaining_Work.md` §1(노드 `*(뿌리+8*(id+0xB11DE))`, `+0x0C` 트리 번호 1~11).
  - **먼저 할 일**: `0x179E360` 을 역분석해 보유 칸 오프셋을 찾고 `EntityValueKind` 에 소양 11종을 추가. 그 전에는 소양 보상을 줄 수 없다. 대안은 `0x179E360` 을 직접 부르는 서비스 하나.
- 과제 판정
  - 실전 과제: `Practice.Start(target, true)` 결과 `Won`.
  - 견문 과제: **견문 완료 사건이 없다.** `InspectionCostRequested`(`OfficerActions.cs:29–55`, 비용 보정)만 있음. 견문 실행 함수를 훅하거나, 지정 시설에서 비용 사건이 온 것을 완료로 간주(근사)해야 함. 첫 시연은 실전 과제만으로 시작 권장.
- 저장 제안 `s8.pungun.mentor.v1`: `{Mentor, Skill, Task(kind, target, facility), Accepted(연월), Done}`.
- 연관 기록: `docs/research/romance-events/conditions.md` 사건 891(사마휘의 소양).

---

## 4. 자율 여행 일정과 월말 정산

### 4-1. 있는 것

- `src/mods/S8.Pungun.Travel/travellers.h`: `TravelOfficer{id, home, woman, force, spyTarget, issued, progress}`(6행, progress 0..1000 가는 길, 1000..2000 오는 길), `Traveller`(17행, `pace=.45f`), `destination()`(34행, 집 가까운 세 도시), `depart()`(50행, `fresh` 면 경로 0~90% 임의 위치 — 일반 NPC 위치는 저장 안 되는 가짜).
- `journey.h`: A* `Field::route`(95), `Journey::tick`(160).
- `entry.cpp`: `maxTravelOfficers=64`(226), `travel_officer()`(228) 제외 조건(신분 7·10 외, 태수·도독·군주, 확정 내정 `+0x351`, 단련 `+0x352`, `ai_movable +0x370`, 원본 예약 8자리 `world+0x1ECF60`/`0x17A81EC`), `travel_roster()`(250, 첩보 먼저, 시드는 달), 출발 훅 `0x1827416`(472) → `prepare(... month*64+loads())`(538).
- `view.cpp`: `prepare()`(637–656, 같은 달·같은 불러오기 횟수일 때만 메모리에서 이어 붙임), 진행 루프(547–559, **지도를 그리는 동안만**), `traveller_at`(234, 첩보만 걸러 냄), `farewell()`(621).
- 선례 — 첩보 여정 `src/mods/S8.Pungun.Cities/spy_missions.cpp`: `S8SpyTrip`(295, 경과 달로 진척 계산), `S8SpyTravelled`(308), `skip_assignment` 검사 묶음(365–380)이 이동·태수·임무·출진·평정 후보에서 뺌. 대상: `17A8010`, `1453040`, `1E8E744`, `1EA20E4`, `1E9F9E0`, `1E89DC2`, `14630DB`, `143D593`, `189CC8F`, `189CA63`, `17AABB0/17AAC2B/17AACCB`, `1902175`, 그리고 `1933340`·`17AAB20` 호출 자리 수십 곳. **여행 중 부재에 그대로 재사용할 틀.**

### 4-2. 월말 순서와 끼울 자리

- 순서: `1BDC950`(달 넘기기, `month_advance` 훅 `native_ui.cpp:2320`, `personal_activity_services.inl:110–129`) → `MonthChanged` → `1C7AEB0`(달 처리) → `1C76E50`(정산, `settlement_step` 1722행). 근거 `docs/design/Scheme_Battle_Timing.md:286`.
- 개인 임무 실행 `1443FF0(?, 장수)`(호출 자리 `144402B`) → `17A8B10` → `1798550`. `+F8` 0 이면 아무것도 안 함(1~5만 유효). 근거 `docs/research/work-suggest-window.md:341`, `docs/design/City_Facility_Extension.md:537`.
- **권하는 자리**: 이미 걸린 `ai_services.inl:2153–2199` `ai_city_work`(`ai_ensure_hook(..., 0x1443FF0, ...)`) 에 "여행 중이면 원본을 부르지 않음" 한 줄. 월 임무는 달 넘기기 **전** 개인 단계에서 장수마다 돌므로(9-0) 이 자리가 맞다.
- 대안: `+F8=0` 으로 떼었다가 되돌리기 — 연구자 선례 `TitleResearchDuty.cs:81 DetachResearchers`, `:128 RedetachResearchers`, `work_research_tab.inl:641–662`(10/11/12: 확정 `1726190`, 분기 평가 `1C80A90`/`1BD3A3C`). 분기 초기화 `1758AB0` 이 `+F8`,`+FA~FF` 를 지움. 실적 칸 `+FA + ((month-1)%3)*2`(`work_research_tab.inl:492–495`).
- 건설: `TitleConstructionDuty.cs:153` `AdvanceConstructionDuty` 조건 `CityOf(officer)==city` 에 여행 중 제외 추가.
- **해결(정적)**: `1443FF0` 은 둘 중 어느 안도 아니다. 개인 단계 갱신 `1BD6190` 이 장수 순서대로 부른다. 자세한 순서는 9-0.

### 4-3. 빈칸과 순서

1. 일정 진행기: 지도 밖에서도 진척을 올림. 첩보처럼 "출발 연월 + 경과"로 계산하는 방식을 일반 NPC에도 적용하면 도시 화면 체류 문제도 같이 풀림.
2. 저장: 곁 파일에 새 블록 `TRV1`(장수·집·목적지·출발 연월·진척) — `NGT1` 뒤. `fresh` 무작위 배치는 저장된 여정이 없을 때만.
3. 중복 등장: 장수 소재 `+0x20` 은 바꾸지 않으므로 도시 장수 목록·교류 목록 쪽에 "여행 중" 거르기 필요(`traveller_at` 를 일반 NPC로 넓히고, 도시 목록은 `skip_assignment` 묶음 재사용).
4. 월말 개인 기여 제외(4-2).
5. 귀환 복귀: 소속·도시·직위·분기·임무 담당이 같을 때만 `+351/+352/+F8` 복원. 여행 번호·장수·정산 연월을 저장해 중복 처리 방지.
6. 시험(기획서 그대로): 같은 달 귀환, 월말 부재, 분기 변경, 대체 담당, 저장 후 재개, 주인공이 이동하지 않은 달. 하나라도 실패하면 소속 장수 장기 여행을 끄고 성문 앞 약속·마중으로 제한.

---

## 5. 혼인 외전 (4034~4039)

- **저장소에 아무것도 없다**: 장수 4034~4039 자료, 각본 6편, "외전" 낱말 모두 검색 0건. 각본·초상 시안은 저장소 밖(드라이브 등)에 있을 것 — 먼저 위치를 사용자에게 받을 것.
- 쓸 수 있는 것
  - 관계 맺기: `relation_services.inl` — 특수 관계 표 `0x57AE38`(3000칸, `+8` 종류 1 의형제·2 배우자·3 원수, `+0x10/+0x18` 두 장수), `kind_between=17B6AA0`, `bond()`(85–113, 배우자 한도 남 3·여 1, 성별 `+0x30`, `17926B0(a,b,kind,nullptr,leader,callback[0x40],shown,0,shown,0)`; 주인공 쪽 깃발 (1,0,1,0)).
  - C#: `Officer.Bond(other, kind, presented)`(`Handles.cs:114`). entity 종류 20 에 `+0x100` 을 더하면 연출 포함.
  - 연출: `play_relation_scene`(51행, `1B12DC0/1B0F4A0/1B0F620`) → 상관도 `1B0EBB0`.
  - 혼인 화면 선례: `TitleMatchmaking.cs:160–180` — 원작 「결혼」 사건 46 화면, `EventTalk.PlayWaiting(lines, 46, 배경 15, 음악 22)`.
  - 원작 혼인 사건: 522, 647, 705, 709, 831, 832, 906(`docs/research/romance-events/conditions.md:1026–2329`).
- 빈칸: 장수 등록(신규 장수 번호 칸 확보 방법 조사 필요), 연의전 목록 노출 조건, 야간 실행 판정, 진행 저장 키(예: `s8.pungun.marriage-gaiden.v1`), 관계 변경 경고.

---

## 6. 후속 항목

| 항목 | 있는 것 | 빈칸 |
|---|---|---|
| 재야 이주·배우자 동행·자택 이전 | 원본 이동 조건 `docs/research/san10pk-npc-travel.md`(10PK 주소). 배우자 찾기는 `relation_detail::count(root, officer, 2)` 순회 재사용 | 거점 `+0x20` 쓰기 함수, 동반 이주 |
| 최근 방문 도시 | 즐겨찾기 5칸 `TravelPlaceCount=5`(`TitleTravel.cs:16`) | 기록 없음. 입성 시점 `entry.cpp:499–505`(`ok && to!=a.from`) 또는 C# `-2` 사건(`TitleTravel.cs:309`) 에서 SaveData 에 쌓기 |
| 이동 연출 생략 | 거리 요금 `advance_distance_fare`(`entry.cpp:480`) | 새 `TravelCommand`: `rider->actor`·`at` 를 목적지로, 남은 거리 요금 정산, 길 위 사건 `roadStop` 처리 |
| 야간 지도 조명 | `city_night_lighting.cpp:272`(`0x16AE106`), `city_night_*.inl` | 외출 지도(`native_map_view.inl` `S8StartControlledMapV3` 53행)는 `BattleMapEnvironment` 만 씀. `S8IsCityNight` 를 셰이더 상수로. 단, `Wind_Travel_Night_Facilities.md:13` 에 "밤에는 성문 외출이 닫힌다" 는 기획이 있어 기획서와 충돌 — 결정 필요 |
| 입성 후 시간대 복원 | `refresh_city_environment 0x1BD1C60` | 입성 뒤 재호출 |
| 3D 실패 시 2D 행선지 | `entry.cpp:516–549` 는 `state=2` 를 먼저 쓰고 `start()` → 실패하면 있던 도시로 돌아감. C# `StartMapView` 실패 시 예외(`TitleTravel.cs:57`). 원본 패치 `0x1576F98`(14→13), `0x1607891`(귀환 단추 생략) | 실패면 `state=5` 유지, `task+0x56` 되돌려 원본 행선지로, 재진입 막는 깃발 |
| 태수·군주 의뢰인 역할, 무인형 의뢰 | — | 첫 문인형 시연 뒤 기획 |

---

## 7. 권하는 구현 순서

1. **약속 대결 정리**(1-5 빈칸 1·2·3): 결과 받기, 거절 시 횟수 되돌리기, 목적 칸(v2). 작고 다른 모든 것의 바탕.
2. **「중원의 논객」 단계 진행**(2-3): 주점 모드 메뉴 + SaveData. 낮 직접 도전은 교류 대련 대신 같은 `Practice.Start` 를 부르는 주점/자택 메뉴로.
3. **행적 칭호 저장 + 시장 메뉴 표면 + 중재**(2-2 의 2, 2-4).
4. **소문 듣기 + 수첩**(1-2, 1-3).
5. **소양 역분석**(3장) → 사사.
6. **자율 여행 부재·저장**(4장) — 원본 월말 순서 확인부터.
7. 혼인 외전(각본 받은 뒤), 후속 항목.

## 8. 결정이 필요한 것 (구현 전에 사용자에게 물을 것)

- 의뢰 번호 문제를 원본 청부 틀 없이(주점 모드 메뉴 + SaveData) 풀어도 되는가.
- 밤에 원본 주점 메뉴를 숨길지 그대로 둘지.
- 밤에 성문 외출을 닫는지(기획 문서끼리 다름).
- 사사 보상: 소양만인지, 특기 직접 전수도 하는지(기획서는 "균형 확인 뒤 결정").
- 혼인 외전 각본·초상 시안의 위치.

---

## 9. 야간 시설 기획(`Wind_Travel_Night_Facilities.md`) 게임 내부 분석 — 약속 기능 제외

조사일 2026-12-05 추가. 원문은 사용자가 준 `Wind_Travel_Night_Facilities.md`(이 가지의 `docs/design/` 에 미커밋 사본 있음).
**교류 「약속」·약속 대결·약속 주연은 다른 세션이 구현 중이라 뺐다.** 정적 분석만 했다(게임 실행·cdb·Frida 없음).
REA 의 Ghidra 는 시작 제한(330초)에 걸려 못 썼다. 대신:
- 언팩 사본 `C:\Users\lance\Documents\SAN8RPK-analysis-20261104\SAN8RPK.exe.unpacked.exe`
- 디컴파일: `analyzeHeadless ... -scriptPath docs/research/battle-ai/tools -postScript DecompRanges.java <list.tsv> <c>` (`dec.py` 는 `-scriptPath` 문제로 실패). 결과는 `docs/research/battle-ai/tools/c/*.c` (`1857F70.c`, `18598B0.c`, `16FB280.c`, `1875A70.c`, `1861EB0.c`, `1C80A90.c`, `1BD6190.c`, `1BDB9B0.c`).
- 호출자 찾기: `docs/research/battle-ai/tools/r8.py`(capstone).

표기: **확인** = 코드·역어셈블 근거, **추정** = 정황, **공백** = 못 찾음.

### 9-0. 월 흐름 (앞 장의 오류 정정, 확인)

월드 상태 `+0xD0` 처리 `1BDB9B0`:
1. 상태 7 개인 단계 — `PersonalPhaseGameState`(vtable `26CF528`, 입장 `1BD67C0`, 갱신 `1BD6190`). 월드 `+0x7390..+0x7398` 장수 순서 벡터(`1C802D0` 이 만듦, 정렬 `69CC20`)를 `+0x478` 번째부터 돌며 **주인공이 아닌 장수마다 `1443FF0`(월 임무)** → `1443BB0` → `14437E0` → `1443300` → `1443120`. 주인공 차례면 플레이어 조작. 끝나면 `+0xD0=8`.
2. 상태 8 → `1BDC950`(달 넘기기) → 훅 반환 뒤 `MonthChanged`(`native_ui.cpp:2321`).
3. 상태 3 → `1C7AEB0` 달 처리: 단계 1(`1C7AEF9` → `1C7A980` 근처) 에서 **월 행동력 회복 `1C79C90`**, 단계 2(`1C7AF1F`) 에서 정산 `1C76E50`. 이후 `(달-1)%3==0` 이면 4(평정), 아니면 6.
4. 분기 첫 달이면 전략 단계(`1BD47F0`/`1BD1660` → `1BD3830` → `1BD3A3C`)에서 분기 평가 `1C80A90`.

함의: **주인공이 밤에 있을 때, 순서 벡터에서 주인공보다 앞 장수는 이번 달 임무를 이미 했고 뒤 장수는 아직이다.** 주인공 위치(정렬 키)는 공백. `14442F0` 의 `1443FF0` 호출은 참조 없는 죽은 사본(추정).

### 9-1. 야간 도시 출입 — **이미 구현됨(미커밋)**, 실게임 확인만 남음

| 항목 | 위치 |
|---|---|
| 시설 판 번호 | 시설−1. 2 궁성, 3 농촌, 4 시장, 5 둔영, 6 공방, 7 성문, 8 주점, 9 자택·여관, 10 사당 (`City_Facility_Extension.md:20–31`, `city_facility_sites.inl:65`) |
| 시설 명령 함수 | 농촌 `0x1608F90`, 성문 `0x1607280`, 시장 `0x16085C0`, 둔영 `0x16080B0`, 공방 `0x1607BA0`, 주점 `0x16066D0`, 자택 `0x1606070`, 궁성 `0x16094B0`, 사당 `0x1605E20` |
| 밤 판정 (네이티브) | `city_facility_sites.inl:109–120` `city_facilities_at_night()` |
| 농촌 아이콘 흐림 | `dress_city_icon`(70–92), 훅 `0x1603870` |
| 농촌 입력 끄기 | `refresh_night_facility`(357–390), 아이콘 `+0x40` 비트 4, 가상 `+0x110`. 호출 `native_menus.inl:1196`(훅 `0x1600E60`) |
| 농촌 진입 막기 | 판 결정 훅 `0x15FF210` 이 0 반환(274–277) |
| 성문 외출 | 명령 `0x5A`(`native_menus.inl:560`). 비활성 `0x160B260` 훅(`city_facility_sites.inl:126–130`, 글자색 `0x35`), 설명 「야간에는 외출할수 없습니다.」 `0x16E830` 훅(`native_menus.inl:996–1002`, 띠 `+0x1E0`, 가상 `+0x240`/`+0x108`), 눌림 막기 `0x16E7A0`(`:1040`) |
| 견문·소재무장 | 손대지 않음(기획대로) |

- **공백**: "농촌 장면을 빌리는 별도 증축 시설은 자기 출입 조건" — 지금은 판 3 만 막는다. 빈 판(`city_spare_scene`)이 농촌 장면을 빌릴 때의 처리는 없다(추정).
- 앞 장 8번 "밤 성문 외출" 결정은 이 기획서가 **닫는 쪽**으로 정리함.

### 9-2. 교류 「기증」 뒤 즉석 주연

상태 기계 `san8r::communicate::CommunicateStateMachine`:
- `CommunicatePresentState` vtable `0x2699C40` — 진입 `0x1861EB0`, 갱신 `0x1861E60`, 반복 `0x1861DD0`, 나가기 `0x1866530`, 정리 `0x1866720`. 갱신은 선택 창 `0x1875A70(ctx+0x70)` 을 돌리고 `+0x78==2` 면 `0xECA90(machine,5)` 로 주 명령(5, `CommunicateMainCommandState` vtable `0x2699AF0`)에 돌아감.
- 선택 창 `0x1875A70`: 단계 1에서 고른 명품(`+0x48`)으로 **`0x1857F70(주인공 +0x10, 상대 +0x18, 명품)`** 실행 후 단계 2. 명품 종류 `+0xE==0x19` 는 확인창 `0x16710` 특수 분기.

기증 실행 `0x1857F70`(확인):
1. 반응 등급 `0x18598B0(주인공, 상대, 명품, int out[2])` → `out[0]` 1~5, `out[1]` 친밀 변화(설정 `+0x21D8..0x21C8`). 점수 = 같은 세력, 성격 `+0x82`, 상생·상극(`+0x57AE38`), 품질 `item+0x26`, **흥미 일치 가산**(`+0x2190` 일반 / `+0x2164` 신분 8). 구간 `+0x21B0..21BC`, `+0x21C0..21C4`.
2. **등급 4·5 = 거절**(글 `0x668B7`, `0x668B6`), 소유권 그대로. 0~3 만 이전.
3. 이전: 일반 명품 `0x17B8FA0(상대, 명품, 0)` → `0x17B6C60` → **`0x17114E0(item, 새 소유자)`**(`item+0x30`, 이전 소유자 목록 `장수+0x358` 에서 빼고 `0x1707360` 으로 넣음). `0x1A` 는 금 선물(`0x16FB430` 금액, `0x17103A0` 차감).
4. 행동력 `0x175BAC0(주인공, 0x52, 0, 0)` — 명령 `0x52` 가 기증(수치 미확인).
5. 친밀 `0x17B28C0(상대, 6, 변화량)` 계열(추정).
6. 알림 GameMsg 그룹 21 의 15~45 칸(키 `0x668AF~`).

흥미 판정 `0x16FB280(명품, 장수)` — 장수 `+0x83` 비트:

| 명품 종류 `+0xE` | 비트 |
|---|---|
| 2~11 | 1 |
| 12~19 | 2 |
| 20, 21, 24 | 3 |
| 23 | 0 |
| `0x1A` | 명품 `+8`(0xFA~0x10D) → `root+0x575918+(id-0xFA)*8` 정의의 `+0xE`(1~5) 가 비트 0~4 |
| `0x19`·기타 | 거짓 |

- **공백(먼저 풀 것)**: 비트 0~4 와 무구·서적·보물·술 대응, 종류 2~24 이름. 즉 **「술」 종류 번호와 「흥미 → 술」 비트가 미확정**. 단서: GameMsg 그룹 13 칸 392~397 근처 흥미 글, `ItemData`(vtable `0x26886E8`) 종류 이름 칸. 근거 메모 `Pungun_Soul_Factions_v0.2.md:16`.
- **권하는 훅**: `0x1857F70` 를 감싸서, 호출 전에 `0x16FB280(명품, 상대)`·종류를 기억하고, 호출 뒤 `item+0x30 == 상대` 이면 성립. 술+흥미면 짧은 장면(`EventTalk`) 후 반환 → 원본이 주 명령으로 복귀. 담화 선례 `communicate_talk_hook`(`personal_activity_services.inl:82–104`, `TalkCompleted`) 처럼 `PresentCompleted` 사건을 만들어 C# 에서 장면을 고르는 방식 권장. 장면이 상태 복귀 전에 끝나야 함(추정). 훅 함수에 중단점 금지.

명품 자료(확인): `ItemData` `+8` id(u16), `+0xE` 종류, `+0x26` 품질, `+0x30` 소유자 포인터, 직렬화 `0x16FB850`. 장수 포인터 `root+0x21BDF0+id*8`, 주인공 판별 `0x17B0580`. **공백**: 명품 전체 배열(후보 `root+0x572200`, 1001칸×0x50), 소지품 순회 함수, 명품 소모 함수, C# 연산 전무 — 약속 주연에도 필요하니 시장 매매 상태 `CityStateTradeItem`(vtable `0x2698958`) 에서 소지품 목록 만드는 코드를 다음에 볼 것.

### 9-3. 시설 메뉴 표면 넓히기 (시장·둔영) — 공용 선행 작업

- `MenuSurface` 에 시장·둔영 없음(`GameUi.cs:82–96`, `script_api.h:626–627`). **맨 끝 `Residence` 뒤에** 덧붙일 것(번호 밀림 방지).
- 고칠 곳: 훅 표 `native_menus.inl:1295–1299` 에 `0x16085C0`(시장), `0x16080B0`(둔영) 추가, 시설 함수는 `:876–886` 본뜨기, 눌림 분기 `:1066–1100`, 패드 마스크 `:1138`, 배치 검사·상한 `native_ui_services.inl:326–334`, 칸 갱신 `:382`. 두 함수 모두 주점과 같은 서명(rcx 메뉴 판, rdx 도시).
- 모드 단추 번호: 사용 중 `0xFF00-07` 궁성, `08-0F` 사당, `10-17` 주점, `18-1F` 공방, `20` 연구, `21` 건설, `28-2F` 자택. **빈 번호 `0xFF22-27`, `0xFF30~`**. 시설당 단추 8칸, 원본 뒤 빈칸만(`native_menus.inl:810–818`).
- 원본 단추(번호 확인, 뜻은 추정): 시장 `0x50,0x55,0x67,0x64,0x6B,0x72,0x73` / 공방 `0x53,0x58,0x6A` / 둔영 `0x52,0x57,0x69` / 농촌 `0x4F,0x54,0x66` / 성문 `0x51,0x56,0x68,0x59,0x5C,0x5A,0x5B`. 0x4F~0x53 내정, 0x54~0x58 견문(추정), 0x66~0x6A 시설 고유(이름 미확인).
- 흐림·사유: `SetMenuDisabled(id, bool, 사유)`(`ScriptMod.cs:60–75`), `FacilityMenuOpening` 값이 표면 번호.
- **공방 칸 주의**: 원본 3 + 전투단(`TitleBattleGroupWorkshop.cs:12`) + 연구 + 건설 = 6. 감정까지 7, 한도 8.
- 밤에 원본 시장·공방·둔영·주점 명령을 닫는 코드는 없음(기획 결정 필요, 앞 장 8번).

### 9-4. 시장 「거래 장부 대조」와 낮의 「분할 지급 제안」 등

- 원본 489 는 주점 청부(종류 9, 의뢰인 5021, 블록 54, 수락 `0x1762D70` → 즉시 완료 `0x175F0F0`). 모드 574~600 은 489 복제(`native_ui.cpp:1724–1735`). 청부 표 0..600 고정이라 새 번호 없음 → **분쟁 사건은 SaveData 단계 진행**(2-2 의 (다)와 같은 결론).
- 보상 수단(확인):
  - 위명 명성: `OfficerTitle.Points`(`TitleMod.cs:12`, 키 `s8.titles.officers.v1`) 를 `current with { Points = ... }` 로 직접(`TitleMod.cs:1556`). 임의 가산 함수 없음. 「위명 명성 +N」 알림 `ShowTavernFameReward`(`native_ui_services.inl:19`)는 `TavernMissionCompleted` 안에서만 → 밤에는 `World.Notify`.
  - 금: `World.GetPlayer().Resources.AddMoney(int)`(`Player.cs:67`, 예 `TitleRequests.cs:93`). 게임 함수 읽기 `0x17117B0`, 쓰기 `0x1712620`, 가산 `0x17103A0`.
  - 문명·악명: `OfficerFame { Civil, Martial, Infamy }`(`EntityData.cs:15`), `Officer.CivilFame`/`Infamy`(`Handles.cs:124–126`). 읽기/쓰기 문명 `0x1711BA0/0x1711C00`, 무명 `0x1711B90/0x1711BC0`, 악명 `0x1711BB0/0x1711C40`. 상한 설정 `0x685840` `+0x26C0`. 가산 함수·알림 없음 → 읽고 더해 씀. **악명은 PK 에 있음**(보주 「악명향진·악명권위」 `secondary_jewel_definitions.h:36–38`).
- 사건당 1회·선택·증거 기록: 새 키(예 `s8.pungun.dispute.v1`: 사건 번호, 단계, 선택(사실/위조), 증거 목록, 야간 보상 지급 여부). 월 넘어도 보존(기획서).

### 9-5. 시장 「축제」 (다음 달 행동력 +20)

- 배우자 목록: 관계 표 `root+0x57AE38`(3000칸, `+8` 종류 2 배우자, `+0x10/+0x18` 두 장수). C# 목록 함수 없음 → `Officer.Relation(other)`(`Handles.cs:92`) 로 1..5200 훑기, 개수는 `RelationCount(Spouse)`.
- 분기: 도우미 없음. `World.Date`(`GameWorld.cs:147`) 의 `(월-1)/3` 으로 계산, 새 키(예 `s8.pungun.festival.v1`: 참가 연·분기, 배우자, 적용 연월, 남은 몫).
- 행동력 상한 `0x16F6330(장수)`: 기본 200 + 뿌리 `+0x7227` + 주인공이면 보주 가산×설정 `+0x2E98` + (`0x17AAD60(장수,0x45)` 참이면 `+0x2E9C`). 값은 장수 `+0xEE`.
- **월 기본 회복**: `1C79C90`(호출자 `0x1C7ABA8` 하나) 가 장수마다 `0x16F6290(장수, 0x175C760(장수))` 를 `0x1C79EC0` 에서 부름. `0x175C760` 월 회복량, `0x16F6290` 가산+상한 자르기. 뒤이어 `[장수+0x320]` 비트 0·1(단련 표식) 지움. 순서는 9-0 대로 `MonthChanged` **뒤**, 정산 앞.
- **+20 얹을 자리**: `settlement_step` 첫 진입(회복 뒤), 또는 `0x16F6290` 훅에서 반환 주소 `0x1C79EC5` 로 월 회복을 알아봄.
- **「빈 만큼 채운다」**: 일반 소비 확정 `0x175BAC0(장수, 행동, 대안, 대체비용)` → 비용 `0x1796470` → `0x16F6290(장수, -비용)`(`0x175BB12`) → 주인공 누적 소비 `뿌리+0x5BC4`. 호출자 12곳(예 `0x18505EA`). `0x16F6290` 을 훅해 "주인공·음수·남은 몫>0" 이면 원본 뒤 `min(남은 몫, 실제 소비)` 돌려줌. **주의**: C# `Officer.ActionPoints =` 는 `0x1711840` 직접 쓰기라 이 훅에 안 잡힘 — 모드가 직접 깎는 자리는 따로 처리.
- 그 밖의 `0x16F6290` 호출: `0x180C6DC`(함수 `0x180C380`, 용도 미확인), 모드 `native_ui.cpp:1769`.

### 9-6. 공방 「등잔 아래 감정」

- 훅·표면 있음(`MenuSurface.Workshop`, `0xFF18~`). `AddMenu` 한 줄 + `FacilityMenuOpening` 에서 밤·사건 조건으로 숨김.
- **공백**: 감정 물품·각인·장부 표식 자료 모델 전무 → 9-4 분쟁 사건 저장 구조에 "감정 증거" 칸으로 넣을 것. 행동력 5, 사건당 1회.

### 9-7. 둔영 「야간 교련」

- 훅·표면 없음 → 9-3 선행.
- 원본 단추 `0x52` 치안(내정), `0x57`, `0x69` 뜻 미확인. 「단련」은 둔영 단추가 아니라 분기 임무 `+0x352`. 야간 교련은 모드 신설이라 행동력 10 을 모드가 직접 뺌(→ 9-5 주의 참조).
- 상대 고르기: `LocalOfficers`(`TitleMatchmaking.cs:83–96`) + 소속 도시 = 현재 도시. **파견·외출·첩보 부재 제외 없음**(첩보 판정 `spy_missions.cpp:295,308` 은 C# 미노출 → 내보내기 필요).
- 표시 무력: `Officer.Strength` 는 기본값(`0x17118D0` 이 `[기록+0xA9+번호]`). 보주·장비·부상 반영 표시값 함수 없음 — 기본값으로 갈지 결정 필요. 후보 탐색 자리 `0x1CC3200`(`native_menus.inl:1311` 근처).
- 대련: `Practice.Start(rival, false)` → `0x1856A00` 안 `0x1856970` → `0x175BAC0` 이 주인공에게 비용(행동 `0x55`, 기본 20, `wind-travel-outing.md:68`) 청구. 상대 `[+0x320]` 에 `(토론<<8)+0x100` 표식(뜻 추정). 거절이면 `Refused`.
- "대련 수락에 추가 행동력 없음": 선례 `TitleDuelPromise.cs:147–163`(거절 시 `me.ActionPoints = before`). 교련은 **승패 뒤에도** 되돌릴 것. 행동력 20 미만일 때 원본 거절 여부 미확인.
- 전적 분리: `뿌리+0x5C88/+0x5C8A` 는 모든 대련 합산, 위명 조건 「단기접전 승리」가 읽음(`TitleMod.cs:1902–1909`). 의뢰 전적은 모드가 반환값으로 따로 세면 안 섞임. **교련 승리가 위명 승수에 올라가는 것은 막을 수단 없음**(쓰기 함수 없음, 읽기만 `GameCode.Read`) — 기획 결정 필요.
- 둔영 복귀: `PlayerReady` 안에서 끝까지 기다리는 방식(만남 주선·약속 대결 선례). 화면이 둔영으로 돌아오는지는 실게임 확인.

### 9-8. 야간 궁성 평정

평정실 열기·복귀(확인):
- C# `WorldEventContext.OpenCouncilRoom(bool hidePalaceControls, Action<WorldEventContext> ready)`(`WorldEvents.cs:248`, 작업 51), `CloseCouncil()`(작업 50, `:255`). 예 `CouncilStrategyMenu.cs:48` — `ShowMain`(`:70–106`) 이 출진·결재·기록·목표·퇴장 목록을 `ChooseMenu` 로 띄움, 퇴장 `LeaveCouncil` → `CloseCouncil`(`:119`). **야간 목록은 `ShowMain` 복제에서 출진·결재·목표·위임 빼기.**
- 열기 조건 `native_ui_api.inl:172–190`(대화창 없음, 중복 아님, `council_room_in_game()`, 월드 `+0xD0==7`, 도시 복귀 중 아님) — 밤도 개인 단계라 만족(추정).
- 장면 `council_room_ui.inl:205` `open_council_room`(ConferenceGameState, 명령 상태 id 3 교체 `:175–188`), 준비 `council_command_update`(144) → `CouncilRoomReady`(`:162`). 복귀 `:247–296` → `begin_city_return`(82, `1BE3D20`), 정규 종료·결과 처리 건너뜀(`:195–196`). 날짜 안 건드리므로 밤 환경 다시 골라짐(화면 확인 전).
- **공백**: 이 경로로 들어갈 때 `CouncilEntered`·입장 보고가 안 나가는지. `council_entry_step`(훅 `197A1F0`, `personal_activity_services.inl:209–251`)이 원본 명령 상태 vtable `0x26A7B18` 과 비교 → 모드 사본이면 안 나갈 가능성 큼(추정). 시험에서 기록 줄로 볼 것.
- 궁성 메뉴의 「평정실 진입」(`CouncilStrategyMenu.cs:15`)·「월간 상신」(`:18–28`, `SessionId!=0` 이면 열림)을 밤에 어떻게 둘지 결정 필요 — 지금은 숨기는 장치 없음.

참모 판별(**공백**):
- 공개 소속 `OfficerAffiliation`(RoleId·RankId·ForceId·CityId·LordId), `CityAffiliation.GovernorId`(`Script_Affiliation_API.md:9–37`). 임명 관계 칸 없음.
- 후보: `ConferenceAssignState`(RTTI `2E23768`, vtable `26A83E8`) 의 `19ADC90`, `19AC3E0`, `19ADB40`, `RankData` 설정 `1711B70`(같은 문서 76–94). **이걸 디컴파일해 임명 기록 칸을 찾는 것이 선행 과제.** 군주가 임명하는 구조일 가능성도 있음(추정).

실적·공적(확인):
- 장수 칸: `+0xF8` 임무(1 개간 2 상업 3 기술 4 치안 5 성문 수비), 실적 `+0xFA+((월-1)%3)*2` 16비트 셋, 합계 `16F5A40`, 지원 `+0x350`, 태수 배정 `+0x351`, 단련 `+0x352`, 공적 `+0x100`(16비트, 상한 60000).
- 확정 `1726190(도시)` 은 분기 임무 단계(`WorkUpdateDataState` `1E8AD50`)에서만, `+0x351` → `+0xF8`.
- 분기 평가 `1C80A90`: `+0xF8≠0` 이고 실적 합>0 이면 `1759CA0(장수, 이유, 0, 1, ...)`. 이유 `0x37+(F8==5)`(목록 있음) / `0x39+(F8==5)`(없음). 이후 이력 `17B2F20(장수,2,...)`, 주인공이면 `179E360`, `+0xFA/+0xFC` 와 `+0x348` 비움(`c/1C80A90.c:830–944`).
- 공적 식 `1759CA0`(점프표 `175AA6C`): 0x37 합×`cfg+0x29C8`+`cfg+0x290C`, 0x38 합×`+0x29CC`+`+0x290C`, 0x39 합×`+0x29C8`, 0x3A 합×`+0x29CC`(cfg = `0x685840()`). ×인자4, 8번째 인자≠0 이면 ×(`+0x282C`+100)/100 버림, 양수면 ×관계율(`+0x2830/2834/2838`)/100 버림 최소 1, 플레이어 세력이면 `+0x29D8` 보정(`175A7FB–175A824`). 적용 `16F6210(장수, 가산)`. **마지막 단계(이력·알림·`175A4AA–175A82C`)는 끝까지 못 읽음** — 직접 부르면 팝업·기록이 나갈 수 있음.
- **한 장수 선정산**: `1759CA0` 직접 호출 + 그 장수 실적 비우기(정규와 같은 순서, 추정). 단 비우면 분기 평가의 표창 순위·달성률(`1C80A90.c:732–770`, 목표 `179D030`) 이 달라짐. 비우지 않으면 이중 지급. 도시 단위 `1C80A90` 재호출은 피할 것. 기획서의 "같은 세이브 대조 시험"이 필수.

재배정(확인):
- 월 실행은 `+0xF8` 를 읽으므로 C# `MemoryAccess.Write(officer.Memory.Offset(0xF8), duty)`(`TitleResearchDuty.cs:15–31`) 로 직접. 네이티브 `SetWorkOrder`(`work_research_tab.inl:755–766`)는 `+0x351/+0x352` 만.
- 첫 실행: 그 장수 차례가 이번 달 아직이면 이번 달, 지났으면 다음 달(9-0 에서 도출, 추정). 실적 칸은 임무가 바뀌어도 그대로라 분기 평가 때 **새 임무 이유로 합산** → 옛 실적은 재배정 전에 선정산해야 함. 분기 초기화 `1758AB0` 이 `+0xF8,+0xFA~FF` 비움.
- `1443FF0` 실행 조건: `+0xF8` 1~5, 횟수 `+0x303+(+0xF8)` 바이트와 `cfg+0x3B80/0x3B84`, 상태 검사 `17A8660`(=3)·`17A8930`(=5) 통과 시 `17A8B10` 반복.

출진 막기:
- 목록: `ShowMain` 복제에서 뺌. 「월간 상신」은 `IsCityNight()` 로 숨김.
- 실행: `CouncilStrategyComponent.ReevaluateCity`(`CouncilStrategy.cs:218–262`)가 `OnMonthChanged`(`:195`)·`OnActivityCompleted`(`:213`) 에서 불림 — 후자가 밤 내정 완료로 위임 출진 요청을 만들 수 있으니 `IsCityNight()` 검사 추가. 제출 `Submit` → `CityAiComponent.RequestMarch`(`CityAi.cs:67–100`), 큐는 개인/달력 경계에서 처리(`:57–61`) → **요청 취소 작업 없음(공백)**, 밤 중 생성 금지가 우선.
- 원본 도시 출진 화면(`143F690` → `194A050`), 출진 예약(`world+0x1ECF60`, `0x17A81EC`) 밤 차단은 미조사(공백).

무작위 호출 도구(확인): `WorldEventContext.Message/ChooseMenu/Choose/ChooseConfirmed`(`docs/Mod_API_23.md:105,2577–2582`), `EventTalk.Play`·`EventTalkLine`(`:1173–1186`), `PlayChronicleScene`(작업 144), 전령 대사 선례 `TitleSchemeEffects.cs:340`, `TitleSchemeOperations.cs:318–359`, 인물 대사 `ShowPersonality(AF530)`(`personal_activity_services.inl:1722–1733`). 저장은 새 키(밤 연월·추첨 결과·응답). "낮 「결과」로 건너뛴 밤" 구분은 `city_night.cpp:46–81` `RestChoice::result` 에 있으나 C# 사건으로 안 나감(공백 — 내보내기 필요).

### 9-9. 구현 순서 (야간 시설, 약속 제외)

1. 9-3 시장·둔영 표면 추가(공용).
2. 기증 뒤 즉석 주연: 먼저 술 종류·흥미 비트 확정 → `0x1857F70` 감싸기 → `PresentCompleted`.
3. 시장 장부 대조 + 분쟁 사건 저장 + 공방 감정(같은 사건 구조).
4. 축제: `0x16F6290` 훅(월 회복 뒤 +20, 남은 몫 소비 보전).
5. 둔영 야간 교련(표면 뒤, 부재 제외 내보내기 포함).
6. 야간 궁성: 참모 임명 칸 역분석 → 출진 차단 → 한 장수 선정산 대조 시험 → 재배정.

### 9-10. 결정이 필요한 것 (추가) — 12-09 정리

- 밤의 원본 시설 명령: **정함.** 상업·보수·치안·기술·외출은 흐리게 막고 개간은 농촌째 막는다(`city_facility_sites.inl` `night_blocked_command_reason`).
- 야간 교련 승리: **승수에 넣는다.** 조용한 대련이라 원본 기록이 없으므로 이기면 `뿌리+0x5C8A` 를 직접 하나 올린다(`TitleCampDrill.cs`, `TitleMod.AddDuelWin`).
- 야간 선정산: **실적을 남긴다.** 장부를 넘는 몫만 먼저 주고 분기 평가 뒤 되빼므로 순위·표창이 그대로이고 이중 지급도 없다(`night-work-decide.md` 1장, 12-07 실측).
- 궁성 「월간 상신」·「평정실 진입」: **결정 대상 아님.** 시제품 모드 `S8.CouncilStrategy` 의 메뉴이고 바람 판에는 깔리지 않는다. 기획서의 야간 궁성 일반 장수 몫은 아래 미구현 항목이다.
- **미구현: 일반 장수 무작위 호출.** 기획서(`Wind_Travel_Night_Facilities.md` 68·118·122행): 야간 활동을 고른 현지 일반 장수 주인공에게 태수의 호출을 한 번 추첨하고, 수락하면 평정실에서 「건의」(도시 내정 안건) 또는 「임무 지원」(맡고 싶은 일)을 낸다. 결정은 태수가 한다. 같은 밤 추첨·응답은 저장해 다시 뽑지 않고, 「결과」로 건너뛴 밤에는 호출하지 않는다. 호출 확률은 미정.
