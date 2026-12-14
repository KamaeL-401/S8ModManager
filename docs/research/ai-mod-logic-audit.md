# 인공지능 모드 로직 점검 보고서 (2026-12-11)

범위: `ai_services.inl`, `battle_ai_services.inl`, `battle_ai_geometry.h`, `ai_transport_services.inl`, `managed/S8.AiMod/*`, `StrategicAi.cs`, `CityAi.cs`.
방법: 코드 읽기와 호출처 검색만 했다. 게임을 띄워 확인한 항목은 없다. "추측" 표시는 실행 확인이 필요하다.

## 요약

- 관리 코드(C#)에는 죽은 코드가 거의 없다. 문제는 네이티브 훅끼리, 그리고 통합치트와의 겹침에 몰려 있다.
- 결함으로 볼 것: 전투 간 상태가 안 지워짐(가-1), 포위된 전선 부대가 안 풀림(가-2), 치트 중복 방지가 기능을 통째로 끔(가-3).
- 설정 무력화: 주공 집중·장수 배치가 사용자 설정값(매개변수 1·10·11·12·13~15)을 무시한다(나-1, 나-2).
- 정리 후보: 늘 같은 값인 분기·인자, 기록 전용 계산, 중복 탐색(다 항목).

## 가. 고쳐야 할 것 (결함·방해, 확신 높음~중간)

| # | 내용 | 위치 | 확신 | 수정 위험 |
|---|---|---|---|---|
| 1 | `ai_read_battle_map` 이 세션·뿌리를 먼저 갱신해 `ai_battle_think` 의 초기화 블록이 늘 거짓. `ai_battle_lines`·`pack_target`·`pack_turn`·`stranded` 가 다음 전투로 샘. 건물 포인터가 재사용되면 첫날부터 내곽으로 물러날 수 있음(추측) | `battle_ai_services.inl:393-396, 687-695, 363-369` | 높음 | 낮음: 지울 것을 `reset_ai_battle_runtime` 으로 옮김 |
| 2 | 전선 목줄 블록이 먼저 `return 0` 해서 "맞닿으면 거점 이탈 허용"(이슈 28) 규칙이 전선 부대에 닿지 않음 | `battle_ai_services.inl:1854-1933` 뒤 `1934-1960` | 중간 | 중간: 대열 흐트러짐과 득실 |
| 3 | 치트 "중복 방지"가 19개 공유 기능을 우리 대응 항목 켬/끔과 무관하게 끔. 기본 단계에서는 양쪽 다 안 도는 기능이 생김(수송 대체·방랑 예비·수입 관할) | `HidAi.cs:20-30, 68-100` | 높음 | 중간: 선택 파일 형식 변경 |
| 4 | 전역 `ai_battle_breached` 가 다른 부대 판단의 남은 값을 읽고 전투가 끝나도 안 지워짐 | `battle_ai_services.inl:834-865, 1854` | 중간 | 낮음 |
| 5 | `HidAi.Set` 만 파일 잠김 예외를 안 잡음(`AiProfile.Apply` 는 잡음) | `AiMod.cs:40-46`, `HidAi.cs:136` | 높음 | 낮음 |
| 6 | 견제·탈환 기계가 도시 병사(`+0xC4`)를 직접 덜어냄. 공격자를 안 가려 플레이어가 칠 때도 수비가 빠짐. 징병·수송은 같은 도시를 다시 채움 | `ai_services.inl:1040-1066, 1572-1584` | 중간 | 중간: 역사적 AI 연출과 연결 |
| 7 | 평정 출진 요청이 호출처 목록에 없어 인공지능 출진 훅(`ai_march`, 사병 비우기)을 탐(추측) | `march_services.inl:218`, `battle_stat_services.inl:642-651` | 낮음~중간 | 중간 |

## 나. 설정을 무력화하는 설계 (의도로 보이나 설명과 어긋남)

1. 주공 집중(정책 15)이 켜지면 망치·부공이 아닌 도시는 원작 공격 판단을 못 거치고, 망치는 확률 100%·문턱 -90 이상. 매개변수 1·10 무효. 빈 도시도 우리 쪽이 먼저 잡아 11·12 무효. `ai_services.inl:1942-2086`
2. 장수 배치가 원작 세 번 배치를 상수 11/15/4/5/1 로 대체. `front_officers` 가 올리는 매개변수 13~15 가 안 읽힘. `ai_services.inl:1357-1531`
3. 세력권 판정 `ai_region_open(force) ? 0 : ai_region_outside` 의 양쪽이 모두 0. 설명("세력권 안이 남은 동안만 막음")과 달리 늘 막힘, 한 달 한 번 도는 훑기도 낭비. `ai_services.inl:221, 258-284`
4. 항목 10(`governor_carries`, 바이트 패치)과 항목 23(수송 훅)과 치트 기능이 "태수를 수송 후보로" 를 세 겹으로 함. 행동 여부 판정 기준도 다름. `game/ai_war_policy.cpp:232`, `ai_transport_services.inl:126-170`
5. 인공지능끼리 항복 합병 전면 차단(역사적 AI 켜졌을 때). 항목 1·2 바이트 패치와 겹침. `ai_services.inl:2979-2991`
6. 요청 수요 부풀리기(최대 120000)를 수송 쪽도 같은 진입점으로 읽음(추론). 군량은 요청 가산·다른 도시에서 직접 빼오기·금으로 사기 세 겹. `ai_services.inl:2361-2393, 2682-2710`
7. 전투 설명문(돌파 "6칸")이 구현(이동력 두 배)과 다르고, 전선 배치·내곽·우회 차단 등은 설명에 없음. `AiProfile.cs:129-135`

## 다. 없어도 되는 것 (정리 후보, 위험 낮음)

- 전술 꺼짐·시야만 켜짐일 때 `ai_battle_role` 이 강둑 탐색·경로 추적·전력 합산을 다 하고 진단 줄에만 씀. `if (!tactics) return` 로 끊을 수 있음. `battle_ai_services.inl:1283-1311`
- 전투 기록(`battle_records\*.jsonl`)이 개발 모드와 무관하게 매일 쌓이고 상한 없음. 일반 사용자 폴더에도 생김. `battle_ai_services.inl:540-650, 711`
- 강둑 평면 탐색을 한 판단에서 두 번. `battle_ai_services.inl:1325-1394, 1399-1421`
- 늘 같은 값: `ai_battle_inner_line == ai_battle_commit_reserve`, `keep_post(..., true)` 세 곳, `ai_margin_for` 늘 90, `ai_take_vacants(safe_only)` 늘 거짓, `ai_ensure_march_hook` 늘 참, `retry_move && !tactics` 도달 불가.
- 안 읽히는 것: `AiBattleChoke::crossing`, `ai_decision_items`, `ai_home_reserve` 셋째·넷째 인자, 기록 전용 `ai_city_guard`·`ai_relief`(매 출진마다 이웃 장수 열거).
- `role.hold = false` 다섯 번 반복, 같은 선언 두 번(`ai_services.inl:1096, 1363`).
- 출진 뒤 1할 남기기가 세 곳(`ai_sortie_power`, `ai_march`, `ai_formation`). 편성 밖 원군이 있으면 살아 있을 수 있어 기록 대조 먼저.
- 공격 가능 이웃 판정(`1704940` + `1461CD0`)이 7곳 이상 복사되고, 동맹 확인은 일부만 있음.
- 진등·여포·유비 번호가 코드에 박힌 사건 보정. 표(JSON)로 옮길 자료.
- 지역·사건 표 읽기 뼈대 중복, `StrategicAi.cs:16` 낡은 주석(실제 1..40).

## 라. 상충·진동 가능성 (확신 낮음, 시험 필요)

- 내곽/외곽 전선이 약 4일 주기로 왕복할 수 있음(`battle_ai_geometry.h:64-78`).
- 우회 차단이 수비 거점을 날마다 성↔길목으로 바꿔 배치를 비움, 지연 없음(`battle_ai_services.inl:1476-1502`).
- 한 부대 목적지를 `ai_battle_march`·`1496EB0`·이동 훅·자동화 훅 네 곳이 덮어씀. 순서 의존 구조.
- 대열 보병 직접 공격(`strike`)·공격 순위 가산은 우리 전선 목줄이 만든 문제를 메우는 규칙이고, 원작 반격과 겹칠 수 있음. 원작과 켬/끔 비교 기록 없이는 지우지 말 것.
- 세력 순서 돌리기 훅 네 개가 중첩 호출되면 두 번 돌 수 있음(`ai_services.inl:2467-2484`).
- 설정 객체 값(`0x3A4C`, `0x3A38`, `0x3ABC`, `0x3B80`)을 훅이 잠깐 바꿨다 되돌림. 그 사이 `set_ai_parameter` 가 원래 값을 잘못 기억할 수 있음.
- 전장 훅 여섯 개가 하나라도 실패하면 모두 되돌려져, 시험용 자동화 훅 하나가 전술 전체를 막을 수 있음.

## 지우면 안 되는 것

- 크래시 방어 조각(`install_resume_frame_guard`, `install_transport_pool_guard`, `install_officer_city_guard`): 원작 결함 방어.
- 공개 API(`StrategicAi.SetParameter` 반환값, `CityAi.SelectAttackTarget`, `RequestMarch(GameObject)`): 외부 모드 호환.
- 자산의 주석 키(`why`, `note`, `names` 등).

## 권장 순서

1. 가-1, 가-4, 가-5: 위험 낮은 결함 수정.
2. 다 항목 중 확신 높은 정리(전술 꺼짐 조기 반환, 기록을 개발 모드로 감쌈, 늘 같은 값 제거).
3. 나 항목은 설계 결정: 설정 화면에 "주공 집중 중 무시됨" 표시 또는 연동 복구 중 고르기.
4. 가-2, 가-3, 라 항목은 기록 줄 횟수와 켬/끔 비교 시험을 먼저.

## 덧붙임

- `ai_services.inl` 3347줄, 함수 다수가 100~235줄로 규칙(800줄·50줄)을 크게 넘음.
- 조회처럼 보이는 함수가 부수 효과를 냄(`ai_event_guard_now`, `ai_focus_of`).
- 지역 표가 도시 51곳 고정이라 66·67번 도시 계획 때 함께 넓혀야 함.
