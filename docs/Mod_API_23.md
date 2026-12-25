# [삼국지8 리메이크] 모드 매니저 API 전체 사양 (호출 규약 23)

> 모드매니저 v1.0.0 · 한국어 PK v1.1.3 · 배포 SDK 23.0.0.0 기준 · 작성: 여름의 미사곡

대상은 호출 규약 23입니다. 규약 22에 연의전 사건 등록·각본(`ChronicleScript`)·장면 재생, 전투단 명판, 도시 시설 자리, 공방 「연구」 명령 호출을 더했습니다. 매니저는 `apiVersion`이 자기 규약과 같은 모드만 올리므로, 규약 22용 모드는 `apiVersion`을 23으로 고치고 새 `S8.Scripting.dll`(어셈블리 판 23.0.0.0)로 다시 빌드해야 합니다. 규약 21의 계절 배경 0.4.1, 출진 편성 미리보기 0.1.0, 기재 3슬롯 0.1.0 설치본만 예외로 계속 올립니다. 설치와 빌드는 [모드 제작 안내](Mod_Authoring.md), 사건 등록부터 결과창까지는 [연의전 작성 안내](Chronicle_Authoring.md)를 참고하세요. Lua 기재 효과에는 [작성 예제](Lua_Trait_Effects.md)와 [Lua API 사전](Lua_API.md)이 있습니다. 이 문서는 편집 가능한 값, 판정에 개입할 수 있는 시점, 호출에 필요한 인자와 반환값을 찾기 위한 참고서입니다.

## 편집 가능 범위

| 영역 | 읽을 수 있는 것 | 바꿀 수 있는 것 |
| --- | --- | --- |
| 무장 | 능력치, 소지금, 행동력, 명성, 훈련, 기재, 소속 | 능력치·금·행동력·명성, 전법·특기 숙련, 기재 배정. 소속 자료는 별도 조회 |
| 도시 | 이름, 금·군량·병사, 내정, 방어, 기술, 치안, 반란, 풍작, 상한과 소속 | 자원·내정·방어·기술·치안·반란·풍작, 개간·상업·방어·병력 상한, 시설별 민심. 기술·치안 상한은 조회 |
| 기재·보주 | 기재 이름·설명·음성·효과 칸, 보주 개방과 효과 상태 | 기재 정의와 효과 배정, 보주 개방 및 강제 효과 |
| 전투 | 행동 시점, 부대·무장·상대 정보, 병력·전의, 지형·날씨·바람, 전법과 전투 예상 문맥 | 전투 사건 안에서 병력·전의 변경. 공격·방어·이동·염상·전법·상태이상·복병·함정 등의 지정된 판정에 응답 |
| 내정·계략 | 내정과 대화 완료, 달 변경, 수입·지출, 파괴·선동 감소량, 견문 비용 | 수입·지출과 계략·견문 비용 보정. 지원되는 내정·출진 명령 요청 |
| 화면·연출 | 창 선택, 화면 상태, 자원과 그림, 모드 목록 | 게임 메뉴·대화창·입력·탭·행·배지·그림, 배경 선택, 대사·기재 연출, 모드 켜기·끄기 |
| 모드 상태 | 게임 세계·장면·주인공, 모드별 저장 자료 | 모드 자료 저장, 세계 사건 등록, 객체와 구성 요소 수명 관리 |
| 낮은 수준의 접근 | 현재 세션의 메모리와 지원되는 게임 코드 | 허용된 메모리 쓰기와 확인 바이트를 갖춘 코드 패치 |

일반 편집 호출은 게임 연결과 현재 세션을 전제로 합니다. 사건에서 받은 부대 참조는 해당 호출 안에서 사용합니다. 전투 예상은 실제 실행보다 자주 호출될 수 있으므로 예상 판정에서 병력 변경이나 연출을 실행하지 마세요. 임의 주소의 게임 함수 호출은 제작용 인터페이스에 포함되지 않습니다. 아래의 평정·도시 인공지능 항목은 규약에 공개된 호출이며, 별도 평정·인공지능 모드는 0.0.2 배포에서 제외됐습니다.

## 도시 시설과 전투단 표시 (C#)

아래 메서드는 현재 세션의 `GameWorld`에서 호출합니다.

| 게임에서 보이는 것 | 호출과 동작 |
|---|---|
| 출진 부대 상세의 전투단 명판 | `SetBattleGroupPlaque(officer, picture, name)`으로 부대장에게 G1T 명판과 이름을 지정합니다. 공통 명판은 `GameWorld.BattleGroupDefaultPlaque`에 지정합니다. 명판을 누르면 `BattleGroupPlaqueClicked`의 `owner`로 부대장 번호가 옵니다. |
| 전투맵 부대 번호표와 정보판 | `SetBattleGroupMark(officer, numberFrame, panelOrnament)`에 번호표 테두리(128×128 G1T)와 정보판 장식(512×512 G1T)을 전달합니다. 부대장 한 명의 표시를 지울 때는 `ClearBattleGroupMark(officer)`를 씁니다. |
| 도시 화면 시설 아이콘과 메뉴 | `SetCityFacilityIcon`으로 G1T 8조각을 이름에 등록하고, `SetCityFacilitySite(city, facility, site)`에서 그 이름과 `CityFacilityMenu`를 지정합니다. 1은 새 시설 자리, 2~10은 기존 시설입니다. `site`에 `null`을 주면 해당 자리 설정을 지웁니다. |
| 시설 메뉴를 열 때 | `ScriptEvent.FacilityMenuOpening`의 `value`로 이번에 여는 `MenuSurface`가 전달됩니다. 예를 들어 `MenuSurface.Tavern`이면 현재 행동력을 읽어 주점 명령의 활성 상태를 갱신할 수 있습니다. |
| 공방 「연구」 | `SetWorkResearchCommand(command, button: true)`로 버튼에 연구명·현재 진척·목표·1회 진척을 연결합니다. 주인공의 연구가 없으면 `command`에 `null`을 주어 버튼을 흐리게 표시합니다. |
| 도시별 비용·보수 | `SetCityMilitaryBonus(city, kind, percent)`로 0~100%를 지정하고 0으로 해제합니다. `Recruit`는 징병 인원, `TavernReward`는 해당 도시 주점 의뢰의 금 보수를 늘립니다. `CavalryCost`, `ShipCost`, `SiegeCost`는 각각 기병·함선·공성 병기의 편제금을 줄입니다. `DiplomacyGift`는 해당 도시를 수도로 둔 세력이 지불하는 외교 예물 금액에 적용됩니다. |

## 루아 공개 호출

| 호출 | 인자와 반환 | 범위와 조건 |
| --- | --- | --- |
| `game.player` | 현재 주인공 무장 | 주인공이 있는 게임 세계에서 사용 |
| `game.officer(id)`, `game.city(id)` | 정수 번호 → 무장 또는 도시 참조 | 현재 게임 세계에서 조회 |
| `game.inspection_cost(officer_id, action_id)` | 무장 번호와 견문 번호 → 견문 비용 | 조회 전용. 실제 비용 보정은 `inspection_cost` 처리기 사용 |
| `game.district_sentiment(city_id, district_id[, value])` | 도시 번호와 시설 번호 → 현재 민심 | 값 생략 시 조회. 값을 주면 0–100으로 맞춰 설정하며 반환값 없음 |
| `menu.add(surface, label, callback)` | 메뉴 위치, 이름, 선택 시 부를 함수 | `title_edit`, `in_game_edit`, `function`, `palace` |
| `events.on(name, callback)` | 사건 이름과 처리 함수 | `month_changed`, `council_entered`, `background` |
| `effect(name)(spec)` | 이름과 효과 정의 표 | 기재 편집기에서 배정할 효과를 등록. `id`, `description`과 아래 처리기 사용 |
| `battle.units()` | 현재 전투 부대 목록 | 전투 효과 안에서 사용. 각 항목은 `id`, `soldiers`, `capacity`, `morale`, `x`, `y`, `defending`, `ally`, `self`, `distance`와 `add_morale` 제공 |
| `unit:restore_soldiers(amount)`, `unit:heal(amount[, cap])` | 회복량 → 실제 회복량 | 최대 병력까지 회복. `heal`은 소수점을 내리고 선택 상한을 적용. 전멸 부대를 되살리지 않음 |
| `unit:add_morale(amount)` | 부호 있는 정수 → 변경 후 전의 | 전투 사건 안에서 적용. 게임의 전의 하한과 상한을 사용 |
| `trait:show(text)` | 대사 문자열 | 전투 효과 문맥에서 사용. 발동 연출은 고유 기재 조건 적용 |
| `log(value)` | 기록할 값 | 모드 폴더의 `lua.log`에 기록 |

무장 `id`는 조회 전용입니다. `leadership`, `strength`, `intelligence`, `politics`, `charm`, `gold`, `action_points`, `civil_fame`, `martial_fame`, `infamy`는 읽고 쓸 수 있습니다. 도시에서는 `id`, `name`, `technology_limit`, `public_order_limit`를 조회하고, `gold`, `grain`, `troops`, `development`, `commerce`, `defense`, `technology`, `revolt`, `public_order`, `harvest`, `development_limit`, `commerce_limit`, `defense_limit`, `troop_limit`를 읽고 쓸 수 있습니다. 수치 대입은 정수를 받으며 필드 범위에 맞춥니다. `harvest`는 0과 1로 풍작 여부를 나타냅니다.

`background` 사건의 인자는 `scene`(`talk`, `scene`, `picture`), `original`, `alternate`, `month`, `background_count`와 조회 가능한 경우 `player_city`, `officer`, `role`, `rank`, `title`을 담습니다. 첫 반환값으로 배경 번호, 둘째로 그림 번호를 제안합니다. `nil`이면 그 항목의 기존 선택을 유지합니다.

### 기재 효과 처리기

`events.on("month_changed", callback)`은 `year`, `month`, `previous_year`, `previous_month`를 전달합니다. `events.on("council_entered", callback)`은 평정 진입 날짜의 `year`, `month`를 전달합니다. 두 사건은 처리기의 반환값을 사용하지 않습니다.

전투 턴 처리기의 `trait`에는 `id`, `value`, `unit`, `show`가 있습니다. `unit`에서 `soldiers`, `capacity`, `morale`, `x`, `y`, `defending`, `id`, `wounded`, `destroyed`를 읽을 수 있습니다. `wounded`는 최대 병력과 현재 병력의 차이이며 전멸한 부대에서는 0입니다. `destroyed`는 직전 전투 사건 뒤 병력이 0이 된 적 부대 수입니다.

| 처리기 | 인자와 반환 | 적용 범위 |
| --- | --- | --- |
| `turn_start`, `unit_action_end`, `turn_end` | `(unit, value, trait)` → 선택 대사 | 전투 턴 시작, 부대 행동 끝, 턴 끝. `unit`은 병력·전의·좌표·진영과 회복 호출을 제공 |
| `month_changed` | `(officer, value, e)` → 선택 대사 | 보유 무장별 월 변경. `e.city`는 소속 도시, `e.month`는 바뀐 달 |
| `city_income` | `(officer, value, e)` → 새 수입·지출 | `gold`, `grain`, `troops`, `salary`, `grain_upkeep`. 같은 효과는 도시에서 가장 크게 바꾼 하나가 적용되고 다른 효과의 보정은 합산 |
| `scheme` | `(officer, value, e)` → 감소량에 더할 정수 | `sabotage`는 방어, `incite`는 치안. `e.amount`는 원래 감소량, `e.city`는 대상 |
| `inspection_cost` | `(officer, value, e)` → 비용에 더할 정수 | 견문 비용의 표시와 차감에 적용 |
| `battle_stat` | `(officer, value, e)` → 판정별 반환 | 아래 전투 판정 표 참고 |
| `tactic_receive` | `(officer, value, e)` → `false`로 차단 | 병력 회복·상태이상 해제·전의 변경은 각각 판정. `e.caster`는 시전자 |
| `tactic_uses` | `(officer, value, e)` → 상한 또는 `횟수, true` | 시작 횟수 지정은 가장 낮은 제안을 고른 뒤 가장 낮은 상한을 적용 |
| `tactic_environment` | `(officer, value, e)` → `true`로 해당 조건 해제 | 주 효과의 지형·날씨만. `e.condition`은 조건 번호 |
| `tactic_area` | `(officer, value, e)` → 범위 이름 | `through_target`은 목표부터 직선 세 칸, `around_target`은 목표와 인접 칸. `e.secondary`일 때는 `around_secondary`로 해제 효과만 확대 |

전투 판정의 공통 입력은 `kind`, `amount`, `id`, `value`, 선택 `param`, `morale`, `soldiers`, `capacity`, `terrain`, `troop`, `defending`, `tactic`, `tactic_kind`, `allies`, `enemies`, `weather`, `wind`, `wind_direction`, `step_cost`입니다. 상대가 있으면 `opponent` 또는 `caster`에 상대의 병력·전의·지형·병종·진영·무장 목록이 들어옵니다. 실제 실행에서 적용된 고유 기재는 지원 판정에서 둘째 반환값에 대사, 셋째에 표시 문구를 줄 수 있습니다. `nil`은 판정에 관여하지 않는다는 뜻입니다.

| `e.kind` | `e.amount` 또는 추가 입력 | 응답 |
| --- | --- | --- |
| `attack`, `defense` | 게임 계산 공격·방어 | 더할 정수. 기재 효과 칸별 보정을 합산 |
| `move`, `move_cost` | 이동 예산 또는 칸 비용. 칸 비용에는 `destination_terrain` 제공 | 더할 정수 |
| `burn_damage`, `burn_morale` | 잃을 병력 또는 전의 | 더할 정수. `false`는 해당 손실 차단 |
| `tactic_receive`, `tactic_uses`, `tactic_environment`, `tactic_area` | 각 전용 처리기 문맥 | 위 전용 처리기 표 참고 |
| `tactic_hit` | 불이 붙을 수 있는 칸에 주 효과 명중 | `ignite`로 불을 붙임 |
| `tactic_range`, `tactic_siege_unit_power` | 최대 사거리 또는 병기 전법의 부대 대상 위력 | 더할 정수 |
| `tactic_immunity`, `tactic_equipment`, `tactic_deployment` | 전법 면역, 미편성 병기, 배치 제한. 배치 제한에는 `condition` 제공 | `true`로 해당 제한을 넘김 |
| `tactic_grant` | 전법 목록에 없는 전법 번호와 계통 | 양수 횟수로 전법 추가 |
| `initiative`, `daily_recovery` | 선공치 또는 일일 회복량 | 더할 정수 |
| `nearby_attack`, `nearby_defense` | 거리 조건 판정과 적용받는 부대 | 효과를 가진 인접 부대에 따른 공격·방어 보정 |
| `ambush_detection` | 간파에 막힌 복병 | `true`로 간파를 넘김 |
| `trap_preview`, `trap_detection`, `trap_morale` | 함정 예상·간파·전의 저하 문맥 | 예상·간파에는 `true`, 전의 저하에는 부호 있는 정수 보정 |
| `repeat_attack` | 실제 행동 종료 후 이동 예산, 일반 공격이면 `tactic = 0` | `true`로 같은 차례의 추가 행동 명령을 한 번 엶 |
| `status_chance` | 상태이상 확률과 `status`, `ambush`, `executing` | 확률에 더할 정수. 결과 0–100 |
| `status_receive` | 상태 번호와 `source` | `true`로 부여·연장 차단 |
| `tactic_self_target`, `tactic_extinguish`, `normal_attack_range` | 자가 대상, 치료 범위 내 아군의 화재, 행동 중 근접 공격 사거리 | `true`로 자가 대상 허용, 진화, 또는 원거리 일반 공격 판정 사용 |

## 관리 코드 공개 호출의 사용 조건

- `ScriptMod`와 `GameApplication`은 등록·사건 전달·해제를 맡습니다. `GameWorld`에서 무장·도시를 찾고, `GameObject`와 `Component`를 이용해 세션·장면·부대의 수명에 맞춰 상태를 붙입니다.
- `Officer`, `City`는 값 편집을 위한 간편 참조입니다. `OfficerStatsComponent`, `OfficerTrainingComponent`, `OfficerTraitsComponent`, `OfficerFameComponent`, `CityAdministrationComponent`는 필드 종류나 번호를 명시하는 호출을 제공합니다. 직접 지정하는 번호는 게임에서 사용하는 번호 체계를 따릅니다.
- `TraitCatalog.Publish`는 기재 번호 1–254를 번호에서 1을 뺀 배열 위치로 받습니다. 효과는 최대 6칸이며 각 칸은 종류·값·조건입니다. 이름·설명 등 선택 값의 미지정 상태와 게임 원래 값의 유지 여부는 정의 형식에 따릅니다.
- `BattleWorld`는 전투 사건과 부대 상태를 조회합니다. `BattleStatRequest`의 `Delta`, `PreventLoss`, `Area`, `StartingUses`, `StartingUsesLimit`는 대응되는 판정에서만 적용됩니다. `QueueActivation`은 실제 실행 문맥에서 쓰며 같은 행동에서 같은 고유 기재 보유자의 중복 연출을 모읍니다.
- `GameUi`와 `UiScene`은 게임 창과 등록 자원의 소유권을 관리합니다. `SetOptionsTab`은 제목 화면의 모드 관리 탭에 쓰이며 등록 권한은 관리 모드에 있습니다. 등록한 선택·메뉴 식별자는 다른 모드와 섞이지 않도록 매니저가 발급합니다.
- `ChronicleEvents.Set(slot, definition, available)`으로 모드들이 공유하는 연의전 슬롯 0~16 중 한 곳에 사건을 올립니다. 정의에는 종류·묶음명·사건명·설명 메시지 키·대표무장(최대 3명)·마지막 실행 가능 연월을 지정합니다. 정의의 `Conditions`(최대 32개, 문구와 충족 여부)는 상세 화면의 조건 칸에 보이고, 하나라도 미충족이면 실행할 수 없습니다. `ResultPreview`(150자까지)는 실행 전 결과 칸에 보입니다. 조건이 변하면 `available`을 갱신합니다. 게임은 실행을 수락할 때 완료를 기록하고 해당 슬롯을 등록한 모드에 `ChronicleEventRun`을 보냅니다. 보상 확정 전에 취소한 경우 `Rearm`으로 다음 목록 생성 시 완료를 해제합니다.
- 연의전에서 두 인물이 대화하는 장면은 `WorldEventContext.PlayChronicleScene(slot, lines, place, music, completed)`로 엽니다. 등록한 연의전 칸(0~16), 좌우 인물과 각 줄의 화자·대사·표정, 장소와 배경음 번호를 전달합니다. 한 장면은 1~10줄이고 한 줄에 UTF-16 코드 단위 150개까지 입력할 수 있습니다. 마지막 줄까지 표시했으면 종료 콜백의 두 번째 인자가 참입니다. 후보 선택은 이 콜백에서 열 수 있습니다.
- 연결되는 대사와 선택은 현재 세션의 `WorldEventContext.ShowMessage`와 `ChooseConfirmed`로 작성합니다. 확인·취소 결과는 창이 제거된 뒤 새 컨텍스트로 전달됩니다. 후보를 강조한 상태에서 「결정」을 눌러야 선택한 동작 번호가 전달되며, 취소는 -1입니다. 보상은 이 콜백에서 현재 저장 상태를 다시 확인하고 적용합니다. `EventTalk.Play`는 화자 이름과 대사를 모드 메시지 창에 한 줄씩 표시하는 호환 호출입니다.
- 연의전 하나를 통째로 쓸 때는 `ChronicleScript`를 상속해 `world.Events.Attach`로 붙입니다. `Describe`가 목록 정보를, `IsComplete`가 저장 상태로 본 완료 여부를 돌려주고, `Run`은 `yield return`으로 장면(`ChronicleStage.Play`)과 확정 선택(`ChronicleChoice<T>`)을 차례로 내놓습니다. 앞 단계가 닫혀야 다음 줄이 이어집니다. 월·평정·주인공이 바뀌면 조건을 스스로 갱신하고, 그 밖의 변화에는 `Refresh()`를 부릅니다. 같은 칸을 두 각본이 잡으면 두 번째 등록이 예외로 실패합니다. 배경과 음악은 `ChronicleBackground`·`ChronicleMusic`의 이름으로, 인물은 `SceneActor`로 고릅니다. 선택 취소와 보상 저장 예제는 [연의전 작성 안내](Chronicle_Authoring.md)에 있습니다.
- 원작 연의전이 사건 끝에 띄우는 결과창은 각본에서 `yield return new ChronicleResult(줄, …)`로, 저수준에서는 `WorldEventContext.ShowChronicleResult(slot, lines, completed)`로 엽니다. 줄은 1~16개, 한 줄에 UTF-16 코드 단위 279개까지이고 제어 문자는 넣을 수 없습니다. `ChronicleText.Format`의 글자색 표기를 그대로 쓸 수 있습니다. 창 머리에는 등록한 묶음 이름과 사건 이름이 뜨고, 「다음」을 누르면 다음 줄이 이어집니다. 결과창은 보여 주기만 하므로 보상은 그 앞에서 저장합니다. `ChronicleScript`는 `Run`이 도는 동안 연의전 화면을 붙들어 두었다가 끝나면 목록과 도시 화면으로 돌려놓습니다. `Backdrop`을 재정의해 1920x1080 그림(g1t 바이트)을 주면 첫 선택 일람이나 결과창부터 각본이 끝날 때까지 그 뒤에 깔립니다. 직접 깔 때는 `GameCanvas.OpenBackdrop()`을 씁니다. 입력을 받지 않는 맨 아래 층 그림이고 `Close`로 닫습니다.
- `ChronicleDialogue.Read`·`Write`는 게임의 XL 대화 자원(머리 60바이트, 줄마다 78바이트)을 줄 단위로 읽고 씁니다. 대사 없는 제어 줄도 그대로 다룹니다.
- `MemoryAccess`의 주소는 세션과 함께 검사합니다. 한 호출은 64키비바이트까지이며 실행 코드 쓰기는 이 경로에서 거부합니다. `GameCode`와 `CodePatchSet`은 별도 호출이며 지원 게임 빌드와 확인 바이트를 사용해야 합니다.
- `MarchRequest`, `OfficerActions` 계열의 명령은 게임의 실행 가능 조건을 따릅니다. `WorldSaveData`는 모드 전용 자료를 저장하며 게임 저장 형식을 임의로 편집하는 기능과는 구분됩니다.


## 관리 코드 형식과 구성원 전체 목록

배포 압축에 들어간 `S8.Scripting.dll`에서 공개 형식을 읽었습니다. 각 항목에 해당 형식이 선언한 공개 구성원과 파생 모드가 사용할 수 있는 보호 구성원을 적었습니다. 상속한 구성원은 바탕 형식에서 찾을 수 있습니다. `null/default`는 생략 가능한 인자의 기본값이 비어 있거나 형식의 기본값이라는 뜻입니다. 참조 형식의 비어 있음 표시는 이 목록에서 생략합니다.

### `ActionAvailability`

```csharp
ActionAvailability(ActionAvailabilityStatus Status, ActionUnavailableReason Reason)
Boolean CanAct { get; }
ActionUnavailableReason Reason { get; set; }
ActionAvailabilityStatus Status { get; set; }
Void Deconstruct(out ActionAvailabilityStatus Status, out ActionUnavailableReason Reason)
Boolean Equals(Object obj)
Boolean Equals(ActionAvailability other)
Int32 GetHashCode()
static Boolean op_Equality(ActionAvailability left, ActionAvailability right)
static Boolean op_Inequality(ActionAvailability left, ActionAvailability right)
String ToString()
```

### `ActionAvailabilityStatus`

`Unavailable = 1`, `InsufficientResources = 2`, `Available = 3`

### `ActionUnavailableReason`

`Allowed = 1`, `RoleNotAllowed = 2`, `PlayerRestriction = 3`, `InsufficientGold = 4`, `InsufficientActionPoints = 5`

### `AiCityTarget`

```csharp
AiCityTarget(GameObject Target, UInt32 EstimatedDefense)
UInt32 EstimatedDefense { get; set; }
GameObject Target { get; set; }
AiCityTarget <Clone>$()
Void Deconstruct(out GameObject Target, out UInt32 EstimatedDefense)
Boolean Equals(Object obj)
Boolean Equals(AiCityTarget other)
Int32 GetHashCode()
static Boolean op_Equality(AiCityTarget left, AiCityTarget right)
static Boolean op_Inequality(AiCityTarget left, AiCityTarget right)
String ToString()
```

### `AotModHost<TModule>`

```csharp
static Int32 Dispatch(NativeApi* api, Int32 kind, Int32 owner, Int32 value)
static Int32 Load(Char* modDirectory, Char* gameDirectory)
static Int32 Unload(NativeApi* api)
```

### `BackgroundRequest`

```csharp
BackgroundRequest(UInt64 sessionId, BackgroundScene scene, UInt16 original, GameObject officer, Boolean alternate, Byte month = 0, Int32 backgroundCount = 65, Byte location = 0)
Boolean Alternate { get; }
Nullable<UInt16> Background { get; set; }
Int32 BackgroundCount { get; }
Byte Location { get; }
Byte Month { get; }
GameObject Officer { get; }
UInt16 Original { get; }
Nullable<Byte> Picture { get; set; }
BackgroundScene Scene { get; }
UInt64 SessionId { get; }
```

### `BackgroundScene`

`Talk = 0`, `Scene = 1`, `Picture = 2`

### `BattleEffects`

```csharp
BattleWorld Battle { get; }
ScriptEffectRegistry Registry { get; }
GameWorld World { get; }
event Action<BattleWorld> UnitActionEnded
Void Dispose()
```

### `BattleEventInfo`

```csharp
BattleEventInfo(UInt64 SessionId, UInt64 Sequence, ScriptEvent Kind, UInt64 ActingUnitId, UInt64 WorldSessionId)
UInt64 ActingUnitId { get; set; }
ScriptEvent Kind { get; set; }
UInt64 Sequence { get; set; }
UInt64 SessionId { get; set; }
UInt64 WorldSessionId { get; set; }
BattleEventInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out UInt64 Sequence, out ScriptEvent Kind, out UInt64 ActingUnitId, out UInt64 WorldSessionId)
Boolean Equals(Object obj)
Boolean Equals(BattleEventInfo other)
Int32 GetHashCode()
static Boolean op_Equality(BattleEventInfo left, BattleEventInfo right)
static Boolean op_Inequality(BattleEventInfo left, BattleEventInfo right)
String ToString()
```

### `BattleMembershipComponent`

바탕 형식과 구현 약속 `Component`

```csharp
BattleMembershipComponent()
BattleOfficer Officer { get; set; }
BattleUnitComponent Unit { get; set; }
```

### `BattleOfficer`

```csharp
BattleOfficer(UInt16 Id, IReadOnlyList<UInt16> PersonalityIds)
UInt16 Id { get; set; }
IReadOnlyList<UInt16> PersonalityIds { get; set; }
BattleOfficer <Clone>$()
Void Deconstruct(out UInt16 Id, out IReadOnlyList<UInt16> PersonalityIds)
Boolean Equals(Object obj)
Boolean Equals(BattleOfficer other)
Int32 GetHashCode()
static Boolean op_Equality(BattleOfficer left, BattleOfficer right)
static Boolean op_Inequality(BattleOfficer left, BattleOfficer right)
String ToString()
```

### `BattleReplayInfo`

```csharp
BattleReplayInfo(UInt64 SessionId, Int32 Index, Byte AttackerCity, Byte DefenderCity, Boolean AttackerWon)
Byte AttackerCity { get; set; }
Boolean AttackerWon { get; set; }
Byte DefenderCity { get; set; }
Int32 Index { get; set; }
UInt64 SessionId { get; set; }
BattleReplayInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out Int32 Index, out Byte AttackerCity, out Byte DefenderCity, out Boolean AttackerWon)
Boolean Equals(Object obj)
Boolean Equals(BattleReplayInfo other)
Int32 GetHashCode()
static Boolean op_Equality(BattleReplayInfo left, BattleReplayInfo right)
static Boolean op_Inequality(BattleReplayInfo left, BattleReplayInfo right)
String ToString()
```

### `BattleStatKind`

`Attack = 0`, `Defense = 1`, `Move = 2`, `BurnDamage = 3`, `TacticReceive = 4`, `TacticUses = 5`, `TacticEnvironment = 6`, `BurnMorale = 7`, `TacticArea = 8`, `TacticHit = 9`, `TacticRange = 10`, `TacticImmunity = 11`, `TacticEquipment = 12`, `TacticSiegeUnitPower = 13`, `TacticDeployment = 14`, `RepeatAttack = 15`, `StatusChance = 16`, `TacticSelfTarget = 17`, `TacticExtinguish = 18`, `NormalAttackRange = 19`, `StatusReceive = 20`, `TacticGrant = 21`, `Initiative = 22`, `AmbushDetection = 23`, `MoveCost = 24`, `DailyRecovery = 25`, `NearbyAttack = 26`, `NearbyDefense = 27`, `TrapPreview = 28`, `TrapDetection = 29`, `TrapMorale = 30`, `PrivateTroopDeployment = 31`, `PrivateTroopSettlement = 32`, `PrivateTroopSettled = 33`, `PrivateTroopCapacity = 34`, `TacticCommitted = 35`, `NormalAttackCommitted = 36`, `BowTacticAvailability = 37`, `TacticDefenseCommitted = 38`, `MoraleLoss = 39`, `AmbushPanicSucceeded = 40`, `TacticPower = 41`, `MapAttack = 42`, `MapDefense = 43`, `PrivateTroopReserve = 44`, `UnitPanelAttack = 45`, `UnitPanelDefense = 46`

### `BattleStatRequest`

```csharp
Nullable<ValueTuple<UInt16, UInt16, String>> Activation { get; set; }
Int32 Allies { get; }
Int64 Amount { get; }
Nullable<TacticAreaPattern> Area { get; set; }
Int32 BattleDay { get; }
Int64 Delta { get; set; }
Int32 DestinationTerrain { get; }
Int32 Enemies { get; }
Boolean IsExecuting { get; }
BattleStatKind Kind { get; }
UInt16 NearbyTrait { get; }
BattleStatSide Opponent { get; }
Boolean PreventLoss { get; set; }
Boolean SecondaryEffect { get; }
BattleStatSide Self { get; }
UInt64 SessionId { get; }
Nullable<Int32> StartingUses { get; set; }
Nullable<Int32> StartingUsesLimit { get; set; }
Int32 Status { get; }
BattleStatusSource StatusSource { get; }
Int32 StepCost { get; }
Int32 Tactic { get; }
Int32 TacticKind { get; }
Int32 Weather { get; }
Int32 Wind { get; }
Int32 WindDirection { get; }
Void QueueActivation(UInt16 officer, UInt16 personality, String speech)
Void QueueActivation(UInt16 officer, UInt16 personality, String speech, String caption)
```

### `BattleStatSide`

```csharp
Boolean AmbushAttack { get; }
UInt32 Capacity { get; }
Boolean Defending { get; }
Int32 Morale { get; }
IReadOnlyList<UInt16> Officers { get; }
Nullable<ValueTuple<Int32, Int32>> Position { get; }
UInt32 Soldiers { get; }
Byte Terrain { get; }
IReadOnlyList<IReadOnlyList<UInt16>> Traits { get; }
Byte Troop { get; }
```

### `BattleStatusSource`

`Direct = 0`, `Trap = 1`, `SelfTriggered = 2`, `BattleEvent = 3`

### `BattleUnitComponent`

바탕 형식과 구현 약속 `Component`

```csharp
BattleUnitComponent()
UInt32 Capacity { get; }
Boolean Defending { get; }
UInt64 Id { get; }
Boolean IsCurrent { get; }
Int32 Morale { get; }
IReadOnlyList<BattleOfficer> Officers { get; }
UInt32 Soldiers { get; }
Int32 X { get; }
Int32 Y { get; }
Int32 AddMorale(Int32 amount)
Int32 DistanceTo(BattleUnitComponent other)
UInt32 RestoreSoldiers(UInt32 amount)
Void ShowPersonality(UInt16 officerId, UInt16 personalityId, String speech)
```

### `BattleWorld`

```csharp
BattleWorld(GameWorld world)
BattleEventInfo CurrentEvent { get; }
IReadOnlyList<ValueTuple<UInt64, Boolean>> Destroyed { get; }
IReadOnlyList<GameObject> EventUnits { get; }
IReadOnlyCollection<GameObject> Officers { get; }
UInt64 SessionId { get; }
IReadOnlyCollection<GameObject> Units { get; }
GameWorld World { get; }
Void Dispose()
Void EndEvent()
GameObject? FindOfficer(UInt16 id)
GameObject? FindUnit(UInt64 id)
Void Refresh()
```

### `ButtonComponent`

바탕 형식과 구현 약속 `Component`

```csharp
ButtonComponent()
Action Clicked
Void Bind(DialogComponent dialog, Int32 actionId)
Void OnDisable()
```

### `ChronicleActor`

```csharp
ChronicleActor(UInt16 Id, UInt16 Flag)
UInt16 Flag { get; set; }
UInt16 Id { get; set; }
Void Deconstruct(out UInt16 Id, out UInt16 Flag)
Boolean Equals(Object obj)
Boolean Equals(ChronicleActor other)
Int32 GetHashCode()
static Boolean op_Equality(ChronicleActor left, ChronicleActor right)
static Boolean op_Inequality(ChronicleActor left, ChronicleActor right)
String ToString()
```

### `ChronicleBackground`

```csharp
static ChronicleBackground Alley { get; }
static ChronicleBackground AudienceHall { get; }
static ChronicleBackground Autumn { get; }
static ChronicleBackground BambooGate { get; }
static ChronicleBackground Banquet { get; }
static ChronicleBackground BattleStandards { get; }
static ChronicleBackground Bedchamber { get; }
static ChronicleBackground BedchamberNight { get; }
static ChronicleBackground BluePavilion { get; }
static ChronicleBackground BurningBattlefield { get; }
static ChronicleBackground Camp { get; }
static ChronicleBackground CampNight { get; }
static ChronicleBackground Caravan { get; }
static ChronicleBackground CityGate { get; }
static ChronicleBackground CommandRoom { get; }
static ChronicleBackground CommandTent { get; }
static ChronicleBackground Cottage { get; }
static ChronicleBackground CottageNight { get; }
static ChronicleBackground Courtyard { get; }
static ChronicleBackground CourtyardNight { get; }
static ChronicleBackground CurtainedHall { get; }
static ChronicleBackground Farmland { get; }
static ChronicleBackground Fleet { get; }
static ChronicleBackground ForestNight { get; }
static ChronicleBackground ForestPath { get; }
static ChronicleBackground GardenResidence { get; }
static ChronicleBackground GateNight { get; }
static ChronicleBackground Gathering { get; }
static ChronicleBackground HallNight { get; }
static ChronicleBackground ImperialPalace { get; }
static ChronicleBackground Inferno { get; }
static ChronicleBackground LakesidePavilion { get; }
static ChronicleBackground LanternStreet { get; }
static ChronicleBackground Mansion { get; }
static ChronicleBackground Market { get; }
static ChronicleBackground MarketDusk { get; }
static ChronicleBackground MoonWindow { get; }
static ChronicleBackground MoonlitRoom { get; }
static ChronicleBackground MountainHut { get; }
static ChronicleBackground MountainPass { get; }
static ChronicleBackground MountedTroops { get; }
String Name { get; }
static ChronicleBackground NightSky { get; }
static ChronicleBackground PeachAltar { get; }
static ChronicleBackground Plain { get; }
static ChronicleBackground PlainNight { get; }
static ChronicleBackground Prison { get; }
static ChronicleBackground RedCourtyard { get; }
static ChronicleBackground RedGate { get; }
static ChronicleBackground RedHall { get; }
static ChronicleBackground RoyalPalace { get; }
static ChronicleBackground Ruins { get; }
static ChronicleBackground Siege { get; }
static ChronicleBackground SpearRanks { get; }
static ChronicleBackground Spring { get; }
static ChronicleBackground Stockade { get; }
static ChronicleBackground Study { get; }
static ChronicleBackground Summer { get; }
static ChronicleBackground Tavern { get; }
String Texture { get; }
static ChronicleBackground ThroneHall { get; }
static ChronicleBackground TiledHouse { get; }
static ChronicleBackground WalledResidence { get; }
static ChronicleBackground WarCouncil { get; }
static ChronicleBackground Warship { get; }
static ChronicleBackground Watchtower { get; }
static ChronicleBackground Winter { get; }
```

### `ChronicleChoice<T>`

바탕 형식과 구현 약속 `ChronicleStep`

```csharp
ChronicleChoice(String title, IEnumerable<ChronicleOption<T>> options, String caption)
Boolean TryGetSelection(out T value)
```

### `ChronicleCommand`

```csharp
ChronicleCommand(UInt16 Kind, UInt16 Argument)
UInt16 Argument { get; set; }
UInt16 Kind { get; set; }
Void Deconstruct(out UInt16 Kind, out UInt16 Argument)
Boolean Equals(Object obj)
Boolean Equals(ChronicleCommand other)
Int32 GetHashCode()
static Boolean op_Equality(ChronicleCommand left, ChronicleCommand right)
static Boolean op_Inequality(ChronicleCommand left, ChronicleCommand right)
String ToString()
```

### `ChronicleCondition`

```csharp
ChronicleCondition(String Text, Boolean Met)
Boolean Met { get; set; }
String Text { get; set; }
ChronicleCondition <Clone>$()
Void Deconstruct(out String Text, out Boolean Met)
Boolean Equals(Object obj)
Boolean Equals(ChronicleCondition other)
Int32 GetHashCode()
static Boolean op_Equality(ChronicleCondition left, ChronicleCondition right)
static Boolean op_Inequality(ChronicleCondition left, ChronicleCondition right)
String ToString()
```

### `ChronicleDefinition`

```csharp
ChronicleDefinition(ChronicleKind Kind, String GroupTitle, String Title, UInt32 Description = 0, IReadOnlyList<UInt16> Representatives = null/default, Nullable<GameDate> Deadline = null/default, String ResultPreview = null/default)
IReadOnlyList<ChronicleCondition> Conditions { get; set; }
Nullable<GameDate> Deadline { get; set; }
UInt32 Description { get; set; }
String GroupTitle { get; set; }
ChronicleKind Kind { get; set; }
IReadOnlyList<UInt16> Representatives { get; set; }
String ResultPreview { get; set; }
String Title { get; set; }
ChronicleDefinition <Clone>$()
Void Deconstruct(out ChronicleKind Kind, out String GroupTitle, out String Title, out UInt32 Description, out IReadOnlyList<UInt16> Representatives, out Nullable<GameDate> Deadline, out String ResultPreview)
Boolean Equals(Object obj)
Boolean Equals(ChronicleDefinition other)
Int32 GetHashCode()
static Boolean op_Equality(ChronicleDefinition left, ChronicleDefinition right)
static Boolean op_Inequality(ChronicleDefinition left, ChronicleDefinition right)
String ToString()
```

### `ChronicleDialogue`

```csharp
static ChronicleDialogueRow[] Read(ReadOnlySpan<Byte> resource)
static Byte[] Write(IReadOnlyList<ChronicleDialogueRow> rows)
```

### `ChronicleDialogueRow`

```csharp
ChronicleDialogueRow(UInt16 Place, ChronicleActor Left, ChronicleActor Center, ChronicleActor Right, UInt16 SpeakingSide, UInt16 Speaker, UInt16 Message, UInt16 Face, ChronicleCommand[] Commands, UInt16[] Inserts, ChronicleCommand[] ExtraCommands, UInt32 Tail)
ChronicleActor Center { get; set; }
ChronicleCommand[] Commands { get; set; }
ChronicleCommand[] ExtraCommands { get; set; }
UInt16 Face { get; set; }
UInt16[] Inserts { get; set; }
ChronicleActor Left { get; set; }
UInt16 Message { get; set; }
UInt16 Place { get; set; }
ChronicleActor Right { get; set; }
UInt16 Speaker { get; set; }
UInt16 SpeakingSide { get; set; }
UInt32 Tail { get; set; }
ChronicleDialogueRow <Clone>$()
Void Deconstruct(out UInt16 Place, out ChronicleActor Left, out ChronicleActor Center, out ChronicleActor Right, out UInt16 SpeakingSide, out UInt16 Speaker, out UInt16 Message, out UInt16 Face, out ChronicleCommand[] Commands, out UInt16[] Inserts, out ChronicleCommand[] ExtraCommands, out UInt32 Tail)
Boolean Equals(Object obj)
Boolean Equals(ChronicleDialogueRow other)
Int32 GetHashCode()
static Boolean op_Equality(ChronicleDialogueRow left, ChronicleDialogueRow right)
static Boolean op_Inequality(ChronicleDialogueRow left, ChronicleDialogueRow right)
String ToString()
```

### `ChronicleEvents`

```csharp
const Int32 Slots = 5
static Void Clear(Int32 slot)
static Boolean IsDone(Int32 slot)
static Void Rearm(Int32 slot)
static Boolean Set(Int32 slot, ChronicleKind kind, String groupTitle, String title, Boolean available, UInt32 description = 0)
static Boolean Set(Int32 slot, ChronicleDefinition definition, Boolean available)
```

### `ChronicleKind`

`History = 1`, `Exchange = 2`, `Request = 3`, `Goal = 4`, `Unique = 5`, `Guidance = 6`, `Ending = 7`

### `ChronicleMusic`

```csharp
static ChronicleMusic BanditHunt { get; }
static ChronicleMusic BeautyScheme { get; }
static ChronicleMusic BorderBandits { get; }
static ChronicleMusic JingConquest { get; }
static ChronicleMusic MartialTraining { get; }
static ChronicleMusic Revenge { get; }
String Source { get; }
UInt32 StreamKey { get; }
static ChronicleMusic WarriorFinale { get; }
static ChronicleMusic WaterMirror { get; }
```

### `ChronicleOption<T>`

```csharp
ChronicleOption(T Value, String Label, String Description)
String Description { get; set; }
String Label { get; set; }
T Value { get; set; }
ChronicleOption<T> <Clone>$()
Void Deconstruct(out T Value, out String Label, out String Description)
Boolean Equals(Object obj)
Boolean Equals(ChronicleOption<T> other)
Int32 GetHashCode()
static Boolean op_Equality(ChronicleOption<T> left, ChronicleOption<T> right)
static Boolean op_Inequality(ChronicleOption<T> left, ChronicleOption<T> right)
String ToString()
```

### `ChronicleResult`

바탕 형식과 구현 약속 `ChronicleStep`

```csharp
ChronicleResult(String[] lines)
```

### `ChronicleScene`

바탕 형식과 구현 약속 `ChronicleStep`

```csharp
Boolean AllLinesShown { get; }
```

### `ChronicleScript`

바탕 형식과 구현 약속 `WorldEvent`

```csharp
ChronicleScript(String id, Int32 slot)
protected ReadOnlyMemory<Byte> Backdrop { get; }
Int32 Slot { get; }
protected ChronicleDefinition Describe(GameWorld world)
Void Execute(WorldEventContext context)
protected Boolean IsComplete(GameWorld world)
Void OnAttached()
Void OnDetached()
Void Refresh()
protected IEnumerable<ChronicleStep> Run(GameWorld world)
```

### `ChronicleSpeech`

```csharp
Boolean Equals(Object obj)
Boolean Equals(ChronicleSpeech other)
Int32 GetHashCode()
static Boolean op_Equality(ChronicleSpeech left, ChronicleSpeech right)
static Boolean op_Inequality(ChronicleSpeech left, ChronicleSpeech right)
String ToString()
```

### `ChronicleStage`

```csharp
ChronicleStage(ChronicleBackground background, ChronicleMusic music, SceneActor left, SceneActor right)
ChronicleSpeech Left(String text)
ChronicleScene Play(ChronicleSpeech[] lines)
ChronicleSpeech Right(String text)
```

### `ChronicleStep`

공개 구성원 없음

### `ChronicleText`

```csharp
static String Format(String text)
```

### `City`

```csharp
IReadOnlyList<UInt16> AdjacentCityIds { get; }
Int64 Commerce { get; set; }
Int64 CommerceLimit { get; set; }
Int64 Conscripts { get; set; }
Int64 Defense { get; set; }
Int64 DefenseLimit { get; set; }
Int64 Development { get; set; }
Int64 DevelopmentLimit { get; set; }
Int64 Gold { get; set; }
Int64 Grain { get; set; }
Int64 Harvest { get; set; }
UInt16 Id { get; }
String Name { get; }
Int64 PublicOrder { get; set; }
Int64 Revolt { get; set; }
UInt64 Session { get; }
Int64 Technology { get; set; }
Int64 TechnologyLimit { get; }
Int64 TroopLimit { get; set; }
Int64 Troops { get; set; }
Boolean AlliedWith(UInt16 otherCityId)
Int32 DistrictSentiment(Byte districtId)
Boolean Equals(City other)
Boolean Equals(Object obj)
Int32 ForceFriendship(Byte forceId)
Int32 GetHashCode()
static Boolean op_Equality(City left, City right)
static Boolean op_Inequality(City left, City right)
Void SetDistrictSentiment(Byte districtId, Int32 value)
String ToString()
```

### `CityAdministrationComponent`

바탕 형식과 구현 약속 `Component`

```csharp
CityAdministrationComponent()
UInt32 Add(CityValue field, Int32 delta)
UInt32 Get(CityValue field)
Void OnEnable()
UInt32 Set(CityValue field, UInt32 value)
```

### `CityAffiliation`

```csharp
CityAffiliation(Nullable<Byte> ForceId, Nullable<UInt16> LordId, Nullable<UInt16> GovernorId, Nullable<UInt64> DistrictNumber, Nullable<UInt16> DistrictLeaderId = null/default)
CityAffiliation(Nullable<Byte> ForceId, Nullable<UInt16> LordId, Nullable<UInt16> GovernorId, Nullable<UInt64> DistrictNumber)
Nullable<UInt16> DistrictLeaderId { get; set; }
Nullable<UInt64> DistrictNumber { get; set; }
Nullable<Byte> ForceId { get; set; }
Nullable<UInt16> GovernorId { get; set; }
Nullable<UInt16> LordId { get; set; }
Void Deconstruct(out Nullable<Byte> ForceId, out Nullable<UInt16> LordId, out Nullable<UInt16> GovernorId, out Nullable<UInt64> DistrictNumber)
Void Deconstruct(out Nullable<Byte> ForceId, out Nullable<UInt16> LordId, out Nullable<UInt16> GovernorId, out Nullable<UInt64> DistrictNumber, out Nullable<UInt16> DistrictLeaderId)
Boolean Equals(Object obj)
Boolean Equals(CityAffiliation other)
Int32 GetHashCode()
static Boolean op_Equality(CityAffiliation left, CityAffiliation right)
static Boolean op_Inequality(CityAffiliation left, CityAffiliation right)
String ToString()
```

### `CityAffiliationComponent`

바탕 형식과 구현 약속 `Component`

```csharp
CityAffiliationComponent()
Void OnEnable()
CityAffiliation Read()
```

### `CityAiComponent`

바탕 형식과 구현 약속 `Component`

```csharp
CityAiComponent()
AiCityTarget[] GetAttackCandidates()
Void OnEnable()
MarchRequest RequestMarch(GameObject destination)
MarchRequest RequestPrivilegedMarch(GameObject destination, UInt16 approvingOfficerId)
AiCityTarget? SelectAttackTarget()
```

### `CityComponent`

바탕 형식과 구현 약속 `Component`

```csharp
CityComponent()
UInt16 Id { get; }
Boolean IsBound { get; }
MemoryReference Memory { get; }
String Name { get; }
Void OnDisable()
```

### `CityFacilityIcon`

```csharp
CityFacilityIcon(String Key, IReadOnlyList<Byte[]> Pieces)
String Key { get; set; }
IReadOnlyList<Byte[]> Pieces { get; set; }
CityFacilityIcon <Clone>$()
Void Deconstruct(out String Key, out IReadOnlyList<Byte[]> Pieces)
Boolean Equals(Object obj)
Boolean Equals(CityFacilityIcon other)
Int32 GetHashCode()
static Boolean op_Equality(CityFacilityIcon left, CityFacilityIcon right)
static Boolean op_Inequality(CityFacilityIcon left, CityFacilityIcon right)
String ToString()
```

### `CityFacilityMenu`

`Original = 0`, `Construction = 1`, `ConstructionDisabled = 2`, `None = 3`, `Operate = 4`, `OperateDisabled = 5`

### `CityFacilitySite`

```csharp
CityFacilitySite(String Icon, CityFacilityMenu Menu, String Reason = null/default)
String Icon { get; set; }
CityFacilityMenu Menu { get; set; }
String Reason { get; set; }
Void Deconstruct(out String Icon, out CityFacilityMenu Menu, out String Reason)
Boolean Equals(Object obj)
Boolean Equals(CityFacilitySite other)
Int32 GetHashCode()
static Boolean op_Equality(CityFacilitySite left, CityFacilitySite right)
static Boolean op_Inequality(CityFacilitySite left, CityFacilitySite right)
String ToString()
```

### `CityIncomeRequest`

```csharp
CityIncomeRequest(UInt64 sessionId, IncomeKind kind, Byte cityId, Int64 amount)
Int64 Amount { get; }
Byte CityId { get; }
Int64 Delta { get; set; }
IncomeKind Kind { get; }
UInt64 SessionId { get; }
Boolean Settling { get; set; }
```

### `CityMilitary`

`Recruit = 0`, `CavalryCost = 1`, `ShipCost = 2`, `SiegeCost = 3`, `DiplomacyGift = 4`, `TavernReward = 5`

### `CityStrategyGoal`

`Rebuild = 0`, `Defend = 1`, `LimitedOffensive = 2`

### `CityStrategyOrder`

```csharp
CityStrategyOrder(CityStrategyGoal Goal, Boolean DelegateMarch, Nullable<UInt16> TargetCityId = null/default)
Boolean DelegateMarch { get; set; }
CityStrategyGoal Goal { get; set; }
Nullable<UInt16> TargetCityId { get; set; }
CityStrategyOrder <Clone>$()
Void Deconstruct(out CityStrategyGoal Goal, out Boolean DelegateMarch, out Nullable<UInt16> TargetCityId)
Boolean Equals(Object obj)
Boolean Equals(CityStrategyOrder other)
Int32 GetHashCode()
static Boolean op_Equality(CityStrategyOrder left, CityStrategyOrder right)
static Boolean op_Inequality(CityStrategyOrder left, CityStrategyOrder right)
String ToString()
```

### `CityValue`

`Gold = 0`, `Grain = 1`, `Troops = 2`, `Development = 3`, `Commerce = 4`, `Defense = 5`, `Technology = 6`, `DevelopmentLimit = 7`, `CommerceLimit = 8`, `DefenseLimit = 9`, `TechnologyLimit = 10`, `TroopLimit = 11`, `Revolt = 12`, `PublicOrder = 13`, `Harvest = 14`, `Conscripts = 15`

### `CityWork`

`None = 0`, `Farming = 1`, `Commerce = 2`, `Technology = 3`, `Repair = 4`, `PublicOrder = 5`

### `CodeBase`

`Module = 0`, `Cave = 1`

### `CodeBytes`

```csharp
CodeBytes(UInt64 Offset, Byte[] Bytes)
Byte[] Bytes { get; set; }
UInt64 Offset { get; set; }
Void Deconstruct(out UInt64 Offset, out Byte[] Bytes)
Boolean Equals(Object obj)
Boolean Equals(CodeBytes other)
Int32 GetHashCode()
static Boolean op_Equality(CodeBytes left, CodeBytes right)
static Boolean op_Inequality(CodeBytes left, CodeBytes right)
String ToString()
```

### `CodeCopy`

```csharp
CodeCopy(UInt64 Offset, UInt64 Source, Int32 Size)
UInt64 Offset { get; set; }
Int32 Size { get; set; }
UInt64 Source { get; set; }
Void Deconstruct(out UInt64 Offset, out UInt64 Source, out Int32 Size)
Boolean Equals(Object obj)
Boolean Equals(CodeCopy other)
Int32 GetHashCode()
static Boolean op_Equality(CodeCopy left, CodeCopy right)
static Boolean op_Inequality(CodeCopy left, CodeCopy right)
String ToString()
```

### `CodePatch`

```csharp
CodePatch(UInt64 Offset, CodePatchKind Kind, Byte[] Original, Byte[] Replacement, UInt64 Target, CodeBase Base)
CodeBase Base { get; set; }
CodePatchKind Kind { get; set; }
UInt64 Offset { get; set; }
Byte[] Original { get; set; }
Byte[] Replacement { get; set; }
UInt64 Target { get; set; }
Void Deconstruct(out UInt64 Offset, out CodePatchKind Kind, out Byte[] Original, out Byte[] Replacement, out UInt64 Target, out CodeBase Base)
Boolean Equals(Object obj)
Boolean Equals(CodePatch other)
Int32 GetHashCode()
static Boolean op_Equality(CodePatch left, CodePatch right)
static Boolean op_Inequality(CodePatch left, CodePatch right)
String ToString()
```

### `CodePatchGroup`

```csharp
CodePatchGroup(String Name, UInt64 Anchor, Int32 AllocationSize, Boolean HasLiveObjects, CodeBytes[] Pieces, CodeBytes[] Guards, CodeCopy[] Copies, CodePointerGuard[] PointerGuards, CodeRelocation[] Relocations, CodePatch[] Patches)
Int32 AllocationSize { get; set; }
UInt64 Anchor { get; set; }
CodeCopy[] Copies { get; set; }
CodeBytes[] Guards { get; set; }
Boolean HasLiveObjects { get; set; }
String Name { get; set; }
CodePatch[] Patches { get; set; }
CodeBytes[] Pieces { get; set; }
CodePointerGuard[] PointerGuards { get; set; }
CodeRelocation[] Relocations { get; set; }
CodePatchGroup <Clone>$()
Void Deconstruct(out String Name, out UInt64 Anchor, out Int32 AllocationSize, out Boolean HasLiveObjects, out CodeBytes[] Pieces, out CodeBytes[] Guards, out CodeCopy[] Copies, out CodePointerGuard[] PointerGuards, out CodeRelocation[] Relocations, out CodePatch[] Patches)
Boolean Equals(Object obj)
Boolean Equals(CodePatchGroup other)
Int32 GetHashCode()
static Boolean op_Equality(CodePatchGroup left, CodePatchGroup right)
static Boolean op_Inequality(CodePatchGroup left, CodePatchGroup right)
String ToString()
```

### `CodePatchKind`

`Bytes = 0`, `Jump = 1`, `Call = 2`, `Pointer = 3`

### `CodePatchSet`

```csharp
CodePatchSet(IReadOnlyList<CodePatchGroup> groups)
Boolean Applied { get; }
String Failed { get; }
CodePatchStatus Status { get; }
CodePatchStatus Apply()
CodePatchStatus Remove()
```

### `CodePatchStatus`

`Disabled = 0`, `Applied = 1`, `UnsupportedVersion = 2`, `AllocationFailed = 3`, `LiveObjects = 4`, `Changed = 5`

### `CodePointerGuard`

```csharp
CodePointerGuard(UInt64 Offset, UInt64 Target)
UInt64 Offset { get; set; }
UInt64 Target { get; set; }
Void Deconstruct(out UInt64 Offset, out UInt64 Target)
Boolean Equals(Object obj)
Boolean Equals(CodePointerGuard other)
Int32 GetHashCode()
static Boolean op_Equality(CodePointerGuard left, CodePointerGuard right)
static Boolean op_Inequality(CodePointerGuard left, CodePointerGuard right)
String ToString()
```

### `CodeRelocation`

```csharp
CodeRelocation(UInt64 Offset, UInt64 Target, CodeBase Base, Boolean Pointer)
CodeBase Base { get; set; }
UInt64 Offset { get; set; }
Boolean Pointer { get; set; }
UInt64 Target { get; set; }
Void Deconstruct(out UInt64 Offset, out UInt64 Target, out CodeBase Base, out Boolean Pointer)
Boolean Equals(Object obj)
Boolean Equals(CodeRelocation other)
Int32 GetHashCode()
static Boolean op_Equality(CodeRelocation left, CodeRelocation right)
static Boolean op_Inequality(CodeRelocation left, CodeRelocation right)
String ToString()
```

### `Component`

```csharp
Component()
GameObject GameObject { get; }
Void OnDisable()
Void OnEnable()
```

### `ConnectionStatus`

`Ready = 0`, `StaleSession = -10`, `MemoryAccessDenied = -9`, `InvalidBinding = -8`, `ScriptFailure = -7`, `RuntimeUnavailable = -6`, `MissingCapability = -5`, `CodeMismatch = -4`, `UnsupportedGameBuild = -3`, `ApiVersionMismatch = -2`, `InvalidApi = -1`

### `CouncilEnteredInfo`

```csharp
CouncilEnteredInfo(UInt64 SessionId, GameDate Date)
GameDate Date { get; set; }
UInt64 SessionId { get; set; }
CouncilEnteredInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out GameDate Date)
Boolean Equals(Object obj)
Boolean Equals(CouncilEnteredInfo other)
Int32 GetHashCode()
static Boolean op_Equality(CouncilEnteredInfo left, CouncilEnteredInfo right)
static Boolean op_Inequality(CouncilEnteredInfo left, CouncilEnteredInfo right)
String ToString()
```

### `CouncilStrategyComponent`

바탕 형식과 구현 약속 `Component`, `IMonthChangedHandler`, `ICouncilEnteredHandler`

```csharp
CouncilStrategyComponent()
Nullable<GameDate> CurrentDate { get; }
IReadOnlyList<MarchProposal> Proposals { get; }
event Action<MarchProposal> ProposalChanged
event Action<GameDate> QuarterlyCouncil
Void Decide(MarchProposal proposal, UInt16 decidingOfficerId, Boolean approve, Boolean defer = false)
CityStrategyOrder? GetCityOrder(UInt16 cityId)
Boolean HasMarchAttemptThisMonth(UInt16 cityId)
Boolean HasSubmittedThisMonth(UInt16 officerId)
Void OnCouncilEntered(CouncilEnteredInfo council)
Void OnDisable()
Void OnEnable()
Void OnMonthChanged(MonthChangedInfo month)
Void ReevaluateCity(UInt16 cityId)
Void RefreshResults()
Void SetCityOrder(UInt16 cityId, CityStrategyOrder order)
MarchProposal SubmitMarch(UInt16 officerId, UInt16 targetCityId)
MarchProposal SubmitPrivilegedMarch(UInt16 officerId, UInt16 targetCityId, UInt16 approvingOfficerId)
```

### `DeveloperMode`

```csharp
static Boolean IsOn(String gameDirectory)
static Void Set(String gameDirectory, Boolean on)
```

### `DialogComponent`

바탕 형식과 구현 약속 `Component`

```csharp
DialogComponent()
Int32 Owner { get; }
Action<Int32> Clicked
Action<Boolean, Int32> Closing
Action<Int32> Hovered
Action<Boolean, Int32> NumberCompleted
Action Resumed
Action<Int32> Selected
Action<Int32> TabChanged
Action<InputResult, String> TextCompleted
Action<Int32> TreeClicked
Void ApplyRowSprite(Int32 rowAction, Int32 imageSlot, String resourceName)
Void Close(Boolean accepted = true)
Void EditNumber(Int32 initial, Int32 minimum = 0, Int32 maximum = 65535)
Void EditText(String initial, Int32 maximumCharacters, Boolean multiline = false)
Void HideFormDecoration()
Void OnDisable()
Int32[] ReadListOrder()
Int32[] ReadSelection()
Void SetButtonBounds(Int32 action, Int32 x, Int32 y, Int32 width, Int32 height)
Void SetButtonIcon(Int32 action, Int32 resource, Int32 x, Int32 y, Int32 size)
Void SetButtonLabel(Int32 action, Int32 x, Int32 y, Int32 fontSize)
Void SetRow(UiRow row)
Void SetRowBadge(Int32 action, Int32 resource, Int32 width, Int32 height, Int32 palette)
Void Show(DialogKind kind, String title, IReadOnlyList<UiRow> rows, Boolean confirmCloses, String caption, IReadOnlyList<Int32> initialSelection, UInt16 sourceCityId, IReadOnlyList<String> tabs)
Void Show(DialogKind kind, String title, IReadOnlyList<UiRow> rows, Boolean confirmCloses, String caption, IReadOnlyList<Int32> initialSelection, UInt16 sourceCityId, IReadOnlyList<String> tabs, Boolean cardColumns)
Void Show(DialogKind kind, String title, IReadOnlyList<UiRow> rows, Boolean confirmCloses = true, String caption = "항목을 선택해 주십시오", IReadOnlyList<Int32> initialSelection = null/default, UInt16 sourceCityId = 0, IReadOnlyList<String> tabs = null/default, Boolean cardColumns = false, Boolean stockColumn = true)
```

### `DialogKind`

`List = 0`, `Form = 1`, `CompactForm = 2`, `Text = 3`, `MultilineText = 4`, `Message = 5`, `GemTree = 6`, `MultiSelect = 7`, `CityMap = 8`

### `DomesticActivityInfo`

```csharp
DomesticActivityInfo(UInt64 SessionId, GameObject Officer, DomesticActivityKind Kind)
DomesticActivityKind Kind { get; set; }
GameObject Officer { get; set; }
UInt64 SessionId { get; set; }
DomesticActivityInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out GameObject Officer, out DomesticActivityKind Kind)
Boolean Equals(Object obj)
Boolean Equals(DomesticActivityInfo other)
Int32 GetHashCode()
static Boolean op_Equality(DomesticActivityInfo left, DomesticActivityInfo right)
static Boolean op_Inequality(DomesticActivityInfo left, DomesticActivityInfo right)
String ToString()
```

### `DomesticActivityKind`

`Cultivation = 1`, `Commerce = 11`, `GateRepair = 21`, `PublicOrder = 31`, `Technology = 41`

### `DomesticActivityRequestResult`

```csharp
DomesticActivityRequestResult(GameActionRequestStatus Status, ActionAvailability Availability, Int32 TargetCondition, Int32 TargetReason)
ActionAvailability Availability { get; set; }
GameActionRequestStatus Status { get; set; }
Int32 TargetCondition { get; set; }
Int32 TargetReason { get; set; }
Boolean WasInvoked { get; }
Void Deconstruct(out GameActionRequestStatus Status, out ActionAvailability Availability, out Int32 TargetCondition, out Int32 TargetReason)
Boolean Equals(Object obj)
Boolean Equals(DomesticActivityRequestResult other)
Int32 GetHashCode()
static Boolean op_Equality(DomesticActivityRequestResult left, DomesticActivityRequestResult right)
static Boolean op_Inequality(DomesticActivityRequestResult left, DomesticActivityRequestResult right)
String ToString()
```

### `EffectCatalog`

```csharp
static IReadOnlyList<ScriptEffectDefinition> Definitions { get; }
static event Action Changed
static ScriptEffectDefinition? Find(String id)
static Void PublishBindings(Object owner)
static String Render(EffectSlot slot)
static Void UseBindings(Object owner, Func<UInt16, IReadOnlyList<Nullable<EffectSlot>>> source)
static Void Withdraw(Object owner)
```

### `EffectSlot`

```csharp
EffectSlot(String Id, Int32 Value, Nullable<Int32> Parameter = null/default)
String Id { get; set; }
Nullable<Int32> Parameter { get; set; }
Int32 Value { get; set; }
Void Deconstruct(out String Id, out Int32 Value, out Nullable<Int32> Parameter)
Boolean Equals(Object obj)
Boolean Equals(EffectSlot other)
Int32 GetHashCode()
static Boolean op_Equality(EffectSlot left, EffectSlot right)
static Boolean op_Inequality(EffectSlot left, EffectSlot right)
String ToString()
```

### `EngineCallException`

```csharp
EngineCallException(ConnectionStatus status, String operation)
ConnectionStatus Status { get; }
```

### `EngineConnection`

```csharp
NativeCapability Capabilities
UInt32 GameBuild
ConnectionStatus Status
```

### `EventConditions`

```csharp
static Func<WorldEventContext, Boolean> All(Func<WorldEventContext, Boolean>[] conditions)
static Func<WorldEventContext, Boolean> Any(Func<WorldEventContext, Boolean>[] conditions)
static Func<WorldEventContext, Boolean> Not(Func<WorldEventContext, Boolean> condition)
```

### `EventEffects`

```csharp
static Boolean OpenPrivateRecruitment(UInt32 money, UInt32 cost, UInt16 soldiers, UInt16 recruits, UInt16 capacity)
static Boolean OpenPrivateTraining(UInt16 soldiers, Byte before, Byte after)
static UInt32 RestoreSoldiers(WorldEventContext context, UInt16 officerId, UInt32 amount = 0)
static Void Say(WorldEventContext context, UInt16 officerId, String text)
static Void Say(GameWorld world, UInt16 officerId, String text)
static Void SetChronicleResultFame(Int32 points)
static Void ShowPersonality(WorldEventContext context, UInt16 officerId, UInt16 personalityId, String speech)
static Boolean ShowRecruitmentResult(GameWorld world, UInt16 count)
static Void ShowTavernFameReward(Int32 points)
```

### `EventTalk`

```csharp
const Int32 MaxLines = 64
const Int32 MaxText = 150
const UInt16 Protagonist = 9051
static UInt16[] Encode(IReadOnlyList<EventTalkLine> lines)
static Void Play(IReadOnlyList<EventTalkLine> lines, UInt16 place, UInt16 music = 24)
```

### `EventTalkLine`

```csharp
EventTalkLine(UInt16 Left, UInt16 Right, Boolean LeftSpeaks, String Text, UInt16 Face = 65535)
UInt16 Face { get; set; }
UInt16 Left { get; set; }
Boolean LeftSpeaks { get; set; }
UInt16 Right { get; set; }
String Text { get; set; }
Void Deconstruct(out UInt16 Left, out UInt16 Right, out Boolean LeftSpeaks, out String Text, out UInt16 Face)
Boolean Equals(Object obj)
Boolean Equals(EventTalkLine other)
Int32 GetHashCode()
static Boolean op_Equality(EventTalkLine left, EventTalkLine right)
static Boolean op_Inequality(EventTalkLine left, EventTalkLine right)
String ToString()
```

### `GameActionRequestStatus`

`Invoked = 1`, `ActionUnavailable = 2`, `TargetUnavailable = 3`

### `GameApplication`

```csharp
GameApplication(ModContext context, Assembly scriptAssembly = null/default)
ModContext Context { get; }
GameObject Root { get; }
GameWorld World { get; }
GameObject CreateObject(String name)
Boolean Dispatch(ScriptEvent kind, Int32 owner, Int32 value)
Void Dispose()
Void Initialize()
```

### `GameCanvas`

```csharp
GameCanvas()
Boolean IsAnimating { get; }
Int32 Owner { get; }
Void AnimateImage(Int32 node, Int32 frameMilliseconds, ReadOnlySpan<Int32> frames)
Void AnimateImage(Int32 node, Int32 frameMilliseconds, ReadOnlySpan<Int32> frames, Boolean loop)
Void Blink(Int32 node, Int32 milliseconds)
Void Close()
Void CloseWithFade()
Void EditSliderNumber(Int32 slider)
Void FadeCeremony()
Void HitArea(Int32 x, Int32 y, Int32 width, Int32 height, Int32 action)
Int32 Image(Int32 image, Int32 x, Int32 y, Int32 width, Int32 height, Int32 page = -1, Int32 action = -1)
Int32 LoadAnimationFrame(ReadOnlySpan<Byte> bytes)
Int32 LoadImage(ReadOnlySpan<Byte> bytes)
Boolean LoadMeshProjection(Int32 marker, ReadOnlySpan<Int32> materials, ReadOnlySpan<Byte> mesh, Byte[] vertexShader, Byte[] pixelShader, Byte[] cellShader, Byte[] spreadShader, Byte[] glowShader)
Void MoveNode(Int32 node, Int32 x, Int32 y, Int32 milliseconds)
Void MoveNode(Int32 node, Int32 x, Int32 y, Int32 milliseconds, ValueTuple<Int32, Int32, Int32, Int32> from, Int32 endImage = -1)
Int32 NativeImage(Int32 sprite, Int32 x, Int32 y, Int32 width, Int32 height, Int32 action = -1)
ValueTuple<Int32, Int32, Int32, Int32> NodeRect(Int32 node)
Void Open()
Boolean OpenBackdrop()
Boolean OpenCouncil()
Boolean OpenCouncilPage()
Void OpenHidden()
Boolean OpenOverDialog()
Void OpenPassive()
Void ParallaxHitArea(Int32 x, Int32 y, Int32 width, Int32 height, Int32 action)
Int32 ParallaxImage(Int32 image, Int32 x, Int32 y, Int32 width, Int32 height, Int32 page = -1)
Int32 ParallaxImage(Int32 image, Int32 x, Int32 y, Int32 width, Int32 height, Int32 page, Int32 action)
Boolean PlayParticleEffect(Int32 markerImage, Int32 sparkImage, Int32 glowImage)
Boolean PlayRotatingProjection(Int32 image, Int32 milliseconds, ReadOnlySpan<Byte> shader)
Boolean RevealInk(Int32 image, Int32 flow, Int32 milliseconds, ReadOnlySpan<Byte> shader, ReadOnlySpan<Byte> constants = null/default, Boolean hold = false)
Void RevealWithFade()
Void SetGlobalBarHidden(Boolean hidden)
Void SetImage(Int32 node, Int32 image)
Void SetImage(Int32 node, Int32 image, Boolean independent)
Void SetImageWidth(Int32 node, Int32 width)
Void SetOverlayPage(Int32 page, Int32 overlay)
Void SetPage(Int32 page)
Void SetPosition(Int32 node, Int32 x, Int32 y)
Int32 SetSlider(Int32 slider, Int32 minimum, Int32 maximum, Int32 value)
Void SetText(Int32 node, String text)
Void SetVisible(Int32 node, Boolean visible)
Void SetWheelHighlights(UInt64 acquired, Int32 equipped)
Void SetWheelMotion(Int32 start, Int32 delta = 0, Int32 milliseconds = 0)
Int32 Slider(Int32 x, Int32 y, Int32 barWidth, Int32 minimum, Int32 maximum, Int32 value, Int32 page = -1)
Int32 SliderValue(Int32 slider)
Boolean StartCeremony(Int32 marker, Int32 rim, Int32 center, Int32 board, Byte[] mesh, Byte[] vertexShader, Byte[] pixelShader)
Void SyncAnimation(Int32 node, ReadOnlySpan<Int32> frames)
Int32 Text(String text, Int32 x, Int32 y, Int32 width, Int32 height, Int32 font, Int32 page = -1, Int32 palette = 0)
```

### `GameCode`

```csharp
static IntPtr ModuleBase { get; }
static IntPtr AllocateNear(IntPtr target, Int32 size)
static Byte[] Read(IntPtr address, Int32 length)
static Void Write(IntPtr address, Byte[] bytes)
```

### `GameDate`

```csharp
GameDate(UInt16 Year, Byte Month)
Byte Month { get; set; }
UInt16 Year { get; set; }
Void Deconstruct(out UInt16 Year, out Byte Month)
Boolean Equals(Object obj)
Boolean Equals(GameDate other)
Int32 GetHashCode()
static Boolean op_Equality(GameDate left, GameDate right)
static Boolean op_Inequality(GameDate left, GameDate right)
String ToString()
```

### `GameFiles`

```csharp
static Boolean IsReplaced(String target)
```

### `GameObject`

```csharp
GameApplication Application { get; }
String Name { get; }
GameScene Scene { get; }
GameWorld World { get; }
T AddComponent<T>(Action<T> initialize = null/default)
Void Dispose()
T? GetComponent<T>()
T[] GetComponents<T>()
Boolean RemoveComponent(Component component)
```

### `GameScene`

```csharp
IReadOnlyCollection<GameObject> Entities { get; }
UInt64 Id { get; }
GameSceneKind Kind { get; }
IReadOnlyCollection<GameObject> OwnedObjects { get; }
GameWorld World { get; }
GameObject CreateObject(String name)
Void Dispose()
Void Track(GameObject gameObject)
Void Untrack(GameObject gameObject)
```

### `GameSceneKind`

`City = 0`, `Council = 1`, `Battle = 2`

### `GameSetup`

```csharp
GameSetup()
Int32 Order { get; }
Void Configure(GameApplication application)
Void Dispose()
Boolean Handle(ScriptEvent kind, Int32 owner, Int32 value)
```

### `GameWorld`

```csharp
GameWorld(JewelCatalog jewelDefinitions = null/default, Assembly scriptAssembly = null/default)
GameApplication Application { get; }
IReadOnlyCollection<GameObject> Cities { get; }
GameScene CurrentScene { get; }
Nullable<GameDate> Date { get; }
WorldEventRuntime Events { get; }
IReadOnlyCollection<GameObject> Officers { get; }
Officer PlayerOfficer { get; }
PlayerReadyPlace PlayerReadyPlace { get; }
GameObject Protagonist { get; }
WorldSaveData SaveData { get; }
UInt64 SessionId { get; }
const UInt16 BattleGroupDefaultPlaque = 65535
const Int32 CityFacilityIconPieces = 8
const Int32 WorkConstructionCards = 5
const Int32 WorkResearchCards = 5
event Action<BackgroundRequest> BackgroundRequested
event Action<BattleReplayInfo> BattleReplayStarting
event Action<BattleStatRequest> BattleStatRequested
event Action<CityIncomeRequest> CityIncomeRequested
event Action<CouncilEnteredInfo> CouncilEntered
event Action<DomesticActivityInfo> DomesticActivityCompleted
event Action<InspectionCostRequest> InspectionCostRequested
event Action<MarchInfo> MarchConfirmed
event Action<MarchInfo> MarchEnded
event Action<MarchInfo> MarchStarting
event Action<MonthChangedInfo> MonthChanged
event Action PlayerReady
event Action<GameObject> ProtagonistChanged
event Action<RecruitmentRequest> RecruitmentConfirmed
event Action<GameScene> SceneEntered
event Action<GameScene> SceneExited
event Action<SchemeRequest> SchemeRequested
event Action<UInt64> SessionEnded
event Action<UInt64> SessionStarted
event Action<BattleStatRequest> TacticAreaRequested
event Action<BattleStatRequest> TacticEnvironmentRequested
event Action<BattleStatRequest> TacticReceiveRequested
event Action<BattleStatRequest> TacticUsesRequested
event Action<TalkInfo> TalkCompleted
event Action<UnitReturnInfo> UnitReturned
event Action<WorkResearchRequest> WorkResearchRequested
Nullable<Boolean> AskConfirm(String text)
Void BeginSession(UInt64 id, Nullable<UInt16> protagonistId = null/default)
Boolean ChooseForce(IReadOnlyCollection<Byte> forceIds, String caption, Action<Nullable<Byte>> chosen, Boolean overCouncilMenu = false)
City City(UInt16 id)
Void ClearBattleGroupMark(UInt16 officer)
Void ClearBattleGroupPlaque(UInt16 officer)
Void ClearBattleGroupPlaques()
Void ClearCityDomesticBonuses()
Void ClearCityFacilitySites()
Void ClearCityMilitaryBonuses()
Void ClearForceBuildingGuard()
Void ClearForcePublicOrderBonus()
Void ClearForceSoldierTypes()
Void ClearWorkDutyLabels()
Boolean Confirm(String text, Action<Boolean> answered)
Boolean DispatchActivity(ScriptEvent kind, Int32 officerId, Int32 value)
Void Dispose()
Void EndSession()
GameScene EnterScene(GameSceneKind kind, UInt64 id)
GameObject? FindCity(UInt16 id)
GameObject? FindOfficer(UInt16 id)
GameObject GetCity(UInt16 id)
GameObject GetOfficer(UInt16 id)
Player GetPlayer()
Void LeaveScene()
Void LimitMarchRelief(UInt16 soldiersPerUnit, Byte units, Boolean defender, Boolean attacker)
Void ObserveProtagonist(UInt16 id)
Officer Officer(UInt16 id)
Int32 OfficerTroopCapacity(UInt16 officerId)
Int32 ReadCityWorkBalance(UInt16 city, CityWork work, Int32 gain)
Int32 ReadOfficerSalary(UInt16 officer)
Int32 ReadWorkGain(UInt16 officer, CityWork work)
Void RefreshSession()
Void RequestPlayerReady()
Void SetActivationPictures(IReadOnlyDictionary<String, Byte[]> pictures)
Boolean SetBattleGroupMark(UInt16 officer, Byte[] numberFrame, Byte[] panelOrnament)
Boolean SetBattleGroupPlaque(UInt16 officer, Byte[] picture, String name)
Boolean SetCityDomesticBonus(UInt16 city, CityValue value, Int32 percent, Int64 ceiling)
Boolean SetCityFacilityIcon(CityFacilityIcon icon)
Boolean SetCityFacilitySite(UInt16 city, Byte facility, Nullable<CityFacilitySite> site)
Boolean SetCityMilitaryBonus(UInt16 city, CityMilitary kind, Int32 percent)
Void SetConstructionRun(WorkResearchCommand command)
Void SetDuelCardFloor(UInt16 officerId, Int32 floor)
Void SetForceBuildingGuard(Byte forceId, Int32 percent)
Void SetForcePublicOrderBonus(Byte forceId, Int32 percent, Int32 ceiling)
Void SetForceSoldierTypes(Byte forceId, IEnumerable<Int32> soldierTypes)
Void SetForceUnitCapacity(Nullable<Byte> force, Int32 percent)
Boolean SetHeaderCaption(Byte[] picture, Boolean raise = false)
Void SetOfficerPrivates(UInt16 officerId, Int32 deployable, Int32 held)
Void SetRaidLethalBonus(Int32 percent)
Boolean SetWorkDutyLabel(UInt16 officer, Boolean construction)
Boolean SetWorkOrder(UInt16 officer, CityWork work, WorkTraining training = None)
Boolean SetWorkResearchCard(Int32 card, WorkResearchCard value)
Void SetWorkResearchCommand(WorkResearchCommand command)
Void SetWorkResearchCommand(WorkResearchCommand command, Boolean button = false)
Boolean ShowActivation(IReadOnlyList<Byte[]> titlePictures, String name, String description, Boolean lingers = false, Action closed = null/default, Boolean overCouncilMenu = false)
Boolean ShowCityMap(IReadOnlyCollection<UInt16> cityIds, Boolean overCouncilMenu = false)
Void ShowPersonality(UInt16 officerId, UInt16 personalityId, String speech)
GameObject? TryGetCity(UInt16 id)
GameObject? TryGetOfficer(UInt16 id)
```

### `GemTreeComponent`

바탕 형식과 구현 약속 `Component`

```csharp
GemTreeComponent()
Int32 Category { get; }
DialogComponent Dialog { get; set; }
Action BackRequested
Action<UInt16> NodeClicked
Action PrimaryClicked
Action SecondaryClicked
Void OnDisable()
Void SetFooter(Int32 action, String label = null/default, Boolean enabled = true)
Void SetNodes(ReadOnlySpan<TreeNode> nodes)
```

### `IBattleEffect`

공개 구성원 없음

### `IBattleTurnEndEffect`

바탕 형식과 구현 약속 `IBattleEffect`

```csharp
Void OnBattleTurnEnded()
```

### `IBattleTurnStartEffect`

바탕 형식과 구현 약속 `IBattleEffect`

```csharp
Void OnBattleTurnStarted()
```

### `IBattleUnitActionEndEffect`

바탕 형식과 구현 약속 `IBattleEffect`

```csharp
Void OnBattleUnitActionEnded()
```

### `ICouncilEnteredHandler`

```csharp
Void OnCouncilEntered(CouncilEnteredInfo council)
```

### `IDomesticActivityCompletedHandler`

```csharp
Void OnDomesticActivityCompleted(DomesticActivityInfo activity)
```

### `IMonthChangedHandler`

```csharp
Void OnMonthChanged(MonthChangedInfo month)
```

### `IScriptModule`

```csharp
Boolean CanReload { get; }
Void Disable()
Void Dispatch(ScriptEvent kind, Int32 owner, Int32 value)
Void Initialize(ModContext context)
```

### `ITalkCompletedHandler`

```csharp
Void OnTalkCompleted(TalkInfo talk)
```

### `IncomeKind`

`Gold = 0`, `Grain = 1`, `Troops = 2`, `Salary = 3`, `GrainUpkeep = 4`

### `InputResult`

`Cancelled = 0`, `Accepted = 1`, `Unrepresentable = -2`, `InvalidEncoding = -1`

### `InspectionCostRequest`

```csharp
InspectionCostRequest(UInt16 officerId, Byte actionId, Int32 amount)
Byte ActionId { get; }
Int32 Amount { get; }
Int64 Delta { get; set; }
UInt16 OfficerId { get; }
```

### `JewelCatalog`

```csharp
IReadOnlyCollection<JewelDefinition> Definitions { get; }
JewelDefinition Get(UInt16 id)
static JewelCatalog Load(String path)
```

### `JewelChange`

```csharp
JewelChange(UInt16 Id, Nullable<Boolean> Opened = null/default, Nullable<Boolean> Forced = null/default)
Nullable<Boolean> Forced { get; set; }
UInt16 Id { get; set; }
Nullable<Boolean> Opened { get; set; }
Void Deconstruct(out UInt16 Id, out Nullable<Boolean> Opened, out Nullable<Boolean> Forced)
Boolean Equals(Object obj)
Boolean Equals(JewelChange other)
Int32 GetHashCode()
static Boolean op_Equality(JewelChange left, JewelChange right)
static Boolean op_Inequality(JewelChange left, JewelChange right)
String ToString()
```

### `JewelComponent`

바탕 형식과 구현 약속 `Component`

```csharp
JewelComponent()
Void Apply(IReadOnlyList<JewelChange> changes)
Byte Category(UInt16 id)
Void Disable(UInt16 id)
Void Enable(UInt16 id)
Void ForceApply(UInt16 id)
Boolean IsForced(UInt16 id)
Boolean IsOpened(UInt16 id)
Void OnDisable()
Void OnEnable()
JewelState Read()
static Void RestoreForced(IReadOnlyList<UInt64> forced)
Void Submit(JewelState state, IReadOnlyList<ValueTuple<UInt16, Boolean>> changes)
```

### `JewelDefinition`

```csharp
UInt16 Id { get; }
String Name { get; }
UInt16 RawId { get; }
```

### `JewelState`

```csharp
JewelState(UInt64 Session, UInt64[] Forced, Byte[] Opened)
UInt64[] Forced { get; set; }
Byte[] Opened { get; set; }
UInt64 Session { get; set; }
JewelState <Clone>$()
Void Deconstruct(out UInt64 Session, out UInt64[] Forced, out Byte[] Opened)
Boolean Equals(Object obj)
Boolean Equals(JewelState other)
Int32 GetHashCode()
static Boolean op_Equality(JewelState left, JewelState right)
static Boolean op_Inequality(JewelState left, JewelState right)
String ToString()
```

### `MarchInfo`

```csharp
MarchInfo(UInt64 SessionId, Byte OriginCity, Byte TargetCity, UInt16 Commander = 0, Boolean AwaitsPlayer = false)
MarchInfo(UInt64 SessionId, Byte OriginCity, Byte TargetCity, UInt16 Commander)
Boolean AwaitsPlayer { get; set; }
UInt16 Commander { get; set; }
Byte OriginCity { get; set; }
UInt64 SessionId { get; set; }
Byte TargetCity { get; set; }
MarchInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out Byte OriginCity, out Byte TargetCity, out UInt16 Commander)
Void Deconstruct(out UInt64 SessionId, out Byte OriginCity, out Byte TargetCity, out UInt16 Commander, out Boolean AwaitsPlayer)
Boolean Equals(Object obj)
Boolean Equals(MarchInfo other)
Int32 GetHashCode()
static Boolean op_Equality(MarchInfo left, MarchInfo right)
static Boolean op_Inequality(MarchInfo left, MarchInfo right)
String ToString()
```

### `MarchProposal`

```csharp
MarchProposal()
GameDate Date { get; }
Byte ForceId { get; }
UInt16 OfficerId { get; }
MarchRequest Request { get; }
Nullable<MarchRequestResult> Result { get; }
UInt16 SourceCityId { get; }
ProposalStatus Status { get; }
UInt16 TargetCityId { get; }
```

### `MarchRequest`

```csharp
UInt16 DestinationCityId { get; }
UInt64 SessionId { get; }
UInt16 SourceCityId { get; }
MarchRequestResult GetResult()
```

### `MarchRequestResult`

```csharp
MarchRequestResult(MarchRequestStatus Status, Byte GameReturn, UInt16 SourceCityId, UInt16 DestinationCityId)
UInt16 DestinationCityId { get; set; }
Byte GameReturn { get; set; }
Boolean IsCompleted { get; }
UInt16 SourceCityId { get; set; }
MarchRequestStatus Status { get; set; }
Boolean WasInvoked { get; }
Void Deconstruct(out MarchRequestStatus Status, out Byte GameReturn, out UInt16 SourceCityId, out UInt16 DestinationCityId)
Boolean Equals(Object obj)
Boolean Equals(MarchRequestResult other)
Int32 GetHashCode()
static Boolean op_Equality(MarchRequestResult left, MarchRequestResult right)
static Boolean op_Inequality(MarchRequestResult left, MarchRequestResult right)
String ToString()
```

### `MarchRequestStatus`

`Queued = 1`, `Executing = 2`, `Invoked = 3`, `RejectedByGame = 4`, `DestinationNotAdjacent = 5`, `NoFaction = 6`, `InvalidEntity = 7`, `OwnershipChanged = 8`, `TargetNoLongerEligible = 9`, `NoPrivilege = 10`, `ApprovalAuthorityChanged = 11`

### `MemoryAccess`

```csharp
static MemoryRegion Inspect(MemoryReference memory, Int32 bytes)
static T Read<T>(MemoryReference memory)
static Void Read(MemoryReference memory, Span<Byte> buffer)
static Void Write<T>(MemoryReference memory, in T value)
static Void Write(MemoryReference memory, ReadOnlySpan<Byte> buffer)
```

### `MemoryComponent`

바탕 형식과 구현 약속 `Component`

```csharp
MemoryComponent()
MemoryReference Reference { get; }
Void Bind(MemoryReference reference)
T Read<T>(UInt32 offset = 0)
Void Write<T>(UInt32 offset, in T value)
```

### `MemoryReference`

```csharp
MemoryReference(UInt64 address, UInt64 session)
readonly UInt64 Address
readonly UInt64 Session
MemoryReference Offset(UInt32 bytes)
```

### `MemoryRegion`

```csharp
UInt64 Base
UInt32 Protection
UInt64 Size
UInt32 Writable
```

### `MenuExtensionComponent`

바탕 형식과 구현 약속 `Component`

```csharp
MenuExtensionComponent()
Void Add(MenuSurface surface, Int32 action, String label, Int32 templateId, Int32 insertAfter)
Int32 AddPalace(String label)
Void AddWindowRow(Int32 slot, Int32 action, String label, String button)
Void OnDisable()
static Void RequestOverlay()
static Void SetWindowDirty(Int32 window, Boolean dirty)
```

### `MenuSurface`

`TitleEdit = 0`, `InGameEdit = 1`, `Function = 2`, `Palace = 3`, `Shrine = 4`, `Tavern = 5`, `Workshop = 6`, `CouncilPlot = 7`, `CouncilMilitary = 8`, `CouncilPolicy = 9`

### `ModCatalog`

```csharp
ModCatalog(Int32 HostApiVersion, UInt32 GameBuild, IReadOnlyList<ModInfo> Mods)
UInt32 GameBuild { get; set; }
Int32 HostApiVersion { get; set; }
IReadOnlyList<ModInfo> Mods { get; set; }
ModCatalog <Clone>$()
Void Deconstruct(out Int32 HostApiVersion, out UInt32 GameBuild, out IReadOnlyList<ModInfo> Mods)
Boolean Equals(Object obj)
Boolean Equals(ModCatalog other)
Int32 GetHashCode()
static Boolean op_Equality(ModCatalog left, ModCatalog right)
static Boolean op_Inequality(ModCatalog left, ModCatalog right)
static ModCatalog Parse(String text)
static ModCatalog Read()
static Void SetEnabled(String id, Boolean enabled)
String ToString()
```

### `ModContext`

```csharp
ModContext(String GameDirectory, String ModDirectory)
String AssetDirectory { get; }
String GameDirectory { get; set; }
String ModDirectory { get; set; }
ModContext <Clone>$()
Void Deconstruct(out String GameDirectory, out String ModDirectory)
Boolean Equals(Object obj)
Boolean Equals(ModContext other)
Int32 GetHashCode()
static Boolean op_Equality(ModContext left, ModContext right)
static Boolean op_Inequality(ModContext left, ModContext right)
String ToString()
```

### `ModDispatch`

```csharp
static Boolean IsLoadEvent(Int32 kind)
static Int32 Run(NativeApi* api, Func<IScriptModule> resolve, Int32 kind, Int32 owner, Int32 value)
static Int32 Run(NativeApi* api, Action action)
```

### `ModInfo`

```csharp
ModInfo(String Id, String Name, String Version, String Runtime, Boolean Enabled, ModLoadState State, String Reason, Int32 ApiVersion, UInt32 GameBuild, IReadOnlyList<String> Dependencies, IReadOnlyList<String> Conflicts, String Author = "")
Int32 ApiVersion { get; set; }
String Author { get; set; }
IReadOnlyList<String> Conflicts { get; set; }
IReadOnlyList<String> Dependencies { get; set; }
Boolean Enabled { get; set; }
UInt32 GameBuild { get; set; }
String Id { get; set; }
String Name { get; set; }
String Reason { get; set; }
String Runtime { get; set; }
ModLoadState State { get; set; }
String Version { get; set; }
ModInfo <Clone>$()
Void Deconstruct(out String Id, out String Name, out String Version, out String Runtime, out Boolean Enabled, out ModLoadState State, out String Reason, out Int32 ApiVersion, out UInt32 GameBuild, out IReadOnlyList<String> Dependencies, out IReadOnlyList<String> Conflicts, out String Author)
Boolean Equals(Object obj)
Boolean Equals(ModInfo other)
Int32 GetHashCode()
static Boolean op_Equality(ModInfo left, ModInfo right)
static Boolean op_Inequality(ModInfo left, ModInfo right)
String ToString()
```

### `ModLoadState`

`Loaded = 0`, `Skipped = 1`, `Failed = 2`

### `MonthChangedInfo`

```csharp
MonthChangedInfo(UInt64 SessionId, GameDate Previous, GameDate Current)
GameDate Current { get; set; }
GameDate Previous { get; set; }
UInt64 SessionId { get; set; }
MonthChangedInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out GameDate Previous, out GameDate Current)
Boolean Equals(Object obj)
Boolean Equals(MonthChangedInfo other)
Int32 GetHashCode()
static Boolean op_Equality(MonthChangedInfo left, MonthChangedInfo right)
static Boolean op_Inequality(MonthChangedInfo left, MonthChangedInfo right)
String ToString()
```

### `Native`

```csharp
static IntPtr Enter(NativeApi* value)
static Void Leave(IntPtr previous)
```

### `NativeApi`

```csharp
EngineConnection Connection
delegate* Invoke
UInt32 Size
UInt32 Version
```

### `NativeCapability`

`None = 0`, `Ui = 1`, `GameData = 2`, `Memory = 4`

### `NativeContract`

```csharp
static readonly UInt32 Version
```

### `NumberInputComponent`

바탕 형식과 구현 약속 `Component`

```csharp
NumberInputComponent()
Action<Boolean, Int32> Completed
Void Bind(DialogComponent dialog)
Void OnDisable()
Void Show(Int32 initial, Int32 minimum = 0, Int32 maximum = 65535)
```

### `Officer`

```csharp
Int32 ActionPoints { get; set; }
Int32 Charm { get; set; }
Int32 CivilFame { get; set; }
Int64 Gold { get; set; }
UInt16 Id { get; }
Int32 Infamy { get; set; }
Int32 Intelligence { get; set; }
Boolean IsPetitioning { get; }
Int32 Leadership { get; set; }
Int32 Loyalty { get; }
Int32 LoyaltyPenalty { get; set; }
Int32 MartialFame { get; set; }
Int32 Petitions { get; set; }
Int32 Politics { get; set; }
Int32 Privileges { get; }
UInt64 Session { get; }
Int32 StrategyPoints { get; set; }
Int32 Strength { get; set; }
Boolean Equals(Officer other)
Boolean Equals(Object obj)
Int32 GetHashCode()
Int32 InspectionCost(Byte actionId)
static Boolean op_Equality(Officer left, Officer right)
static Boolean op_Inequality(Officer left, Officer right)
Void SpendPrivilege()
String ToString()
```

### `OfficerActionsComponent`

바탕 형식과 구현 약속 `OfficerDataComponent`

```csharp
OfficerActionsComponent()
ActionAvailability CheckAvailability(Byte actionId)
DomesticActivityRequestResult RequestDomesticActivity(Byte actionId)
```

### `OfficerAffiliation`

```csharp
OfficerAffiliation(Byte RoleId, Nullable<Byte> RankId, Nullable<Byte> ForceId, Nullable<UInt16> LordId, Nullable<Byte> CityId, Nullable<Byte> TitleGrade = null/default)
Nullable<Byte> CityId { get; set; }
Nullable<Byte> ForceId { get; set; }
Nullable<UInt16> LordId { get; set; }
Nullable<Byte> RankId { get; set; }
Byte RoleId { get; set; }
Nullable<Byte> TitleGrade { get; set; }
Void Deconstruct(out Byte RoleId, out Nullable<Byte> RankId, out Nullable<Byte> ForceId, out Nullable<UInt16> LordId, out Nullable<Byte> CityId, out Nullable<Byte> TitleGrade)
Boolean Equals(Object obj)
Boolean Equals(OfficerAffiliation other)
Int32 GetHashCode()
static Boolean op_Equality(OfficerAffiliation left, OfficerAffiliation right)
static Boolean op_Inequality(OfficerAffiliation left, OfficerAffiliation right)
String ToString()
```

### `OfficerAffiliationComponent`

바탕 형식과 구현 약속 `OfficerDataComponent`

```csharp
OfficerAffiliationComponent()
OfficerAffiliation Read()
```

### `OfficerComponent`

바탕 형식과 구현 약속 `Component`

```csharp
OfficerComponent()
UInt16 Id { get; }
Boolean IsBound { get; }
MemoryReference Memory { get; }
String Name { get; }
IReadOnlyList<UInt16> PersonalityIds { get; }
Void OnDisable()
```

### `OfficerDataComponent`

바탕 형식과 구현 약속 `Component`

```csharp
OfficerDataComponent()
protected OfficerComponent Officer { get; }
Void OnEnable()
```

### `OfficerDetailsTab`

모드마다 탭 하나씩, 모두 합쳐 네 개까지 등록할 수 있습니다. `OfficerDetailsRequested`와 `OfficerDetailsClicked`는 그 탭을 등록한 모드에만 옵니다. 탭 여러 개는 매니저 1.2.64부터, `ShowButton`과 `SetSpousePages`는 1.2.65부터 됩니다.

```csharp
const Int32 ButtonHeight = 48
const Int32 ButtonSlots = 4
const Int32 MinimumButtonWidth = 60
static Void Register(String label)
static Void RegisterBasicRow(String label)
static Void SetBasicRow(String value)
static Void SetSpousePages(Boolean enabled, Int32 palette = 0)
static Void Show(String first, String second, String third, String fourth)
static Void Show(String first, String second, String third, String fourth, String fifth)
static Int32 ShowBadge(Int32 slot, String description, ReadOnlySpan<Byte> image)
static Void ShowButton(Int32 slot, String label, Boolean enabled = true)
static Void ShowButton(Int32 slot, String label, Int32 x, Int32 y, Int32 width = 180, Boolean enabled = true)
static Void Unregister()
static Void UnregisterBasicRow()
```

- `Show`: 칸마다 첫 줄이 제목이고 둘째 줄부터 내용입니다(`"배우자\n손상향"`). 빈 글을 주면 그 칸은 보이지 않습니다.
- `ShowButton`: 글 칸 아래에 단추를 놓습니다. 자리는 0부터 3까지, 이름은 32자까지입니다. `OfficerDetailsRequested`를 처리하는 동안에만 부릅니다. 누르면 `OfficerDetailsClicked`(주인 = 단추 자리, 값 = 무장 번호)가 오고, 처리가 끝나면 탭 내용을 다시 묻습니다.
- `ShowButton`의 `x`, `y`, `width`: 단추 왼쪽 위의 자리와 너비를 1920×1080 화면 기준으로 정합니다. 정하지 않으면 글 칸 아래에 한 줄로 놓입니다. 높이는 48이고 너비는 60부터입니다. 너비가 152보다 좁으면 단추와 글자가 함께 작아집니다. 자리는 부를 때마다 바꿀 수 있지만, 너비는 무장정보 창을 연 뒤 그 자리에 단추를 처음 놓을 때 정해집니다. 원작 글이나 단추와 겹치는지는 확인하지 않습니다.
- `SetSpousePages`: 원작 관계 탭의 배우자 쪽 넘김을 켜거나 끕니다. 기본은 꺼짐이고, 켠 모드가 하나라도 있으면 켜져 있습니다. 배우자가 칸 수(남성 3명, 여성 1명)를 넘는 무장에게만 `◀ 1/2 ▶`가 나옵니다. 맺을 수 있는 배우자 수는 그대로입니다. `palette`는 글자에 쓸 원작 색 번호(0부터 255까지)이고 정하지 않으면 흰색입니다. 흰색 0, 회색 2, 노랑 4, 하늘색 6, 빨강 8, 초록 10, 주황 12, 금색 14가 있습니다. 여러 모드가 켰으면 마지막에 켠 모드의 색을 씁니다.

### `OfficerFame`

`Civil = 0`, `Martial = 1`, `Infamy = 2`

### `OfficerFameComponent`

바탕 형식과 구현 약속 `OfficerDataComponent`

```csharp
OfficerFameComponent()
UInt16 Get(OfficerFame kind)
UInt16 Set(OfficerFame kind, UInt16 value)
```

### `OfficerStat`

`Leadership = 1`, `Strength = 2`, `Intelligence = 3`, `Politics = 4`, `Charm = 5`

### `OfficerStatsComponent`

바탕 형식과 구현 약속 `OfficerDataComponent`

```csharp
OfficerStatsComponent()
Byte ActionPoints { get; }
UInt32 Gold { get; }
UInt32 AddGold(Int32 delta)
Byte Get(OfficerStat stat)
Byte Set(OfficerStat stat, Byte value)
Byte SetActionPoints(Byte value)
UInt32 SetGold(UInt32 value)
```

### `OfficerTrainingComponent`

바탕 형식과 구현 약속 `OfficerDataComponent`

```csharp
OfficerTrainingComponent()
TrainingLevel GetSkill(Byte id)
TrainingLevel GetTactic(Byte id)
TrainingLevel SetSkill(Byte id, TrainingLevel level)
TrainingLevel SetTactic(Byte id, TrainingLevel level)
```

### `OfficerTraitsComponent`

바탕 형식과 구현 약속 `OfficerDataComponent`

```csharp
OfficerTraitsComponent()
UInt16 GetSlot(Byte slot)
UInt16 SetSlot(Byte slot, UInt16 personalityId)
```

### `OptionRow`

```csharp
OptionRow(Int32 Action, String Label, String Description, IReadOnlyList<String> Choices, Int32 Current = 0)
Int32 Action { get; set; }
IReadOnlyList<String> Choices { get; set; }
Int32 Current { get; set; }
String Description { get; set; }
String Label { get; set; }
Void Deconstruct(out Int32 Action, out String Label, out String Description, out IReadOnlyList<String> Choices, out Int32 Current)
Boolean Equals(Object obj)
Boolean Equals(OptionRow other)
Int32 GetHashCode()
static Boolean op_Equality(OptionRow left, OptionRow right)
static Boolean op_Inequality(OptionRow left, OptionRow right)
String ToString()
```

### `PersonalityComponent`

바탕 형식과 구현 약속 `Component`

```csharp
PersonalityComponent()
String Description { get; }
PersonalityEffect[] Effects { get; }
UInt16 Id { get; }
MemoryReference Memory { get; }
String Name { get; }
UInt16 Voice { get; }
Boolean Bind(UInt16 id)
Void WriteValues(ReadOnlySpan<PersonalityEffect> effects, UInt16 voice)
```

### `PersonalityEffect`

```csharp
PersonalityEffect(UInt16 Id, UInt16 Value, UInt16 Parameter)
UInt16 Id { get; set; }
UInt16 Parameter { get; set; }
UInt16 Value { get; set; }
Void Deconstruct(out UInt16 Id, out UInt16 Value, out UInt16 Parameter)
Boolean Equals(Object obj)
Boolean Equals(PersonalityEffect other)
Int32 GetHashCode()
static Boolean op_Equality(PersonalityEffect left, PersonalityEffect right)
static Boolean op_Inequality(PersonalityEffect left, PersonalityEffect right)
String ToString()
```

### `Player`

```csharp
GameObject Character { get; }
PlayerJewelsComponent Jewels { get; }
PlayerResources Resources { get; }
```

### `PlayerJewelsComponent`

바탕 형식과 구현 약속 `JewelComponent`

```csharp
PlayerJewelsComponent()
Void OnEnable()
```

### `PlayerReadyPlace`

`City = 0`, `CouncilEntry = 1`, `War = 2`, `CouncilMenu = 3`

### `PlayerResources`

```csharp
UInt32 Money { get; }
Byte Privileges { get; }
Void AddFriendshipTokens(Int32 delta, Boolean showMessage = false)
UInt32 AddMoney(Int32 delta)
UInt32 SetMoney(UInt32 value)
```

### `ProposalStatus`

`Pending = 0`, `Deferred = 1`, `Rejected = 2`, `Submitted = 3`, `Completed = 4`, `Interrupted = 5`

### `ProtagonistComponent`

바탕 형식과 구현 약속 `Component`

```csharp
ProtagonistComponent()
OfficerComponent Officer { get; }
```

### `RecruitmentRequest`

```csharp
RecruitmentRequest(UInt16 officerId, Int32 amount)
Int32 Amount { get; }
UInt16 OfficerId { get; }
Int32 Taken { get; set; }
```

### `ScenarioSelectionTab`

```csharp
ScenarioTabState State { get; }
Void Dispose()
static ScenarioSelectionTab Register(ScenarioTabOptions options)
Void Update(ScenarioTabOptions options)
```

### `ScenarioTabOptions`

```csharp
ScenarioTabOptions(String Label, UInt16 FirstFile = 300, UInt16 LastFile = 470, Int32 X = 28, Int32 Y = 124, Int32 Width = 248, Int32 Height = 76, Int32 Spacing = 80, Int32 TitleHeight = 46)
UInt16 FirstFile { get; set; }
Int32 Height { get; set; }
String Label { get; set; }
UInt16 LastFile { get; set; }
Int32 Spacing { get; set; }
Int32 TitleHeight { get; set; }
Int32 Width { get; set; }
Int32 X { get; set; }
Int32 Y { get; set; }
ScenarioTabOptions <Clone>$()
Void Deconstruct(out String Label, out UInt16 FirstFile, out UInt16 LastFile, out Int32 X, out Int32 Y, out Int32 Width, out Int32 Height, out Int32 Spacing, out Int32 TitleHeight)
Boolean Equals(Object obj)
Boolean Equals(ScenarioTabOptions other)
Int32 GetHashCode()
static Boolean op_Equality(ScenarioTabOptions left, ScenarioTabOptions right)
static Boolean op_Inequality(ScenarioTabOptions left, ScenarioTabOptions right)
String ToString()
```

### `ScenarioTabState`

`Pending = 0`, `Applied = 1`, `UnsupportedVersion = 2`, `CodeMismatch = 3`, `Conflict = 4`, `Disabled = 5`

### `SceneActor`

```csharp
static SceneActor CivilOfficer { get; }
static SceneActor Protagonist { get; }
static SceneActor SimaHui { get; }
static SceneActor Soldier { get; }
static SceneActor FromOfficer(OfficerComponent officer)
```

### `SchemeKind`

`Sabotage = 0`, `Incite = 1`

### `SchemeRequest`

```csharp
SchemeRequest(UInt64 sessionId, SchemeKind kind, Byte cityId, UInt16 officerId, Int64 amount)
Int64 Amount { get; }
Byte CityId { get; }
Int64 Delta { get; set; }
SchemeKind Kind { get; }
UInt16 OfficerId { get; }
UInt64 SessionId { get; }
```

### `ScriptEffectDefinition`

```csharp
ScriptEffectDefinition(String Id, String Name, String Description)
String Description { get; set; }
String Id { get; set; }
String Name { get; set; }
ScriptEffectDefinition <Clone>$()
Void Deconstruct(out String Id, out String Name, out String Description)
Boolean Equals(Object obj)
Boolean Equals(ScriptEffectDefinition other)
Int32 GetHashCode()
static Boolean op_Equality(ScriptEffectDefinition left, ScriptEffectDefinition right)
static Boolean op_Inequality(ScriptEffectDefinition left, ScriptEffectDefinition right)
String ToString()
```

### `ScriptEffectRegistry`

```csharp
ScriptEffectRegistry()
IEnumerable<ScriptEffectDefinition> Definitions { get; }
ScriptedTraitComponent Attach(String id, GameObject owner, UInt16 personality, Int32 value = 0)
Boolean Contains(String id)
Boolean Handles(String id, ScriptEvent kind)
Void Register<T>(ScriptEffectDefinition definition)
Void Register(ScriptEffectDefinition definition, Action<ScriptedTraitComponent> onTurnStart = null/default, Action<ScriptedTraitComponent> onUnitActionEnd = null/default, Action<ScriptedTraitComponent> onTurnEnd = null/default)
```

### `ScriptEvent`

`Open = 0`, `Select = 1`, `Click = 2`, `Closing = 3`, `Closed = 4`, `Resume = 5`, `TextInput = 6`, `NumberInput = 7`, `Configure = 8`, `MenuClick = 9`, `WindowClick = 10`, `WindowClosing = 11`, `TreeClick = 12`, `BattleTurnStarted = 13`, `BattleUnitActionEnded = 14`, `BattleTurnEnded = 15`, `BattleSessionEnded = 16`, `DomesticActivityCompleted = 17`, `TalkCompleted = 18`, `MonthChanged = 19`, `CouncilEntered = 20`, `CouncilRoomReady = 21`, `TabChanged = 22`, `OptionChanged = 23`, `BackgroundRequested = 24`, `CityIncomeRequested = 25`, `BattleStatRequested = 26`, `SchemeRequested = 27`, `InspectionCostRequested = 28`, `TacticReceiveRequested = 29`, `TacticUsesRequested = 30`, `TacticEnvironmentRequested = 31`, `TacticAreaRequested = 32`, `CanvasAnimationEnded = 33`, `OfficerDetailsRequested = 34`, `TavernMissionCompleted = 35`, `ChronicleEventCompleted = 36`, `ChronicleResultRequested = 37`, `PrivateRecruitmentConfirmed = 38`, `SliderChanged = 39`, `TitleScreenShown = 40`, `OfficerBasicRowRequested = 41`, `PlayerReady = 42`, `ConfirmAnswered = 43`, `RowHovered = 44`, `MarchStarting = 45`, `MarchEnded = 46`, `BattleReplayStarting = 47`, `MarchConfirmed = 48`, `UnitReturned = 49`, `WorkResearchRequested = 50`, `RecruitmentConfirmed = 51`, `CouncilRecruitmentReported = 52`, `BattleGroupPlaqueClicked = 53`, `ChronicleEventRun = 54`, `ChronicleSceneClosed = 55`, `FacilityMenuOpening = 56`, `OfficerDetailsClicked = 65`

### `ScriptMod`

바탕 형식과 구현 약속 `IScriptModule`

```csharp
ScriptMod()
GameApplication Application { get; }
Boolean CanReload { get; }
ModContext Context { get; }
BattleEffects Effects { get; }
GameWorld World { get; }
protected Int32 AddMenu(MenuSurface surface, String label, Action clicked, Int32 templateId = 5, Int32 insertAfter = 5)
protected Void AddWindowRow(Int32 slot, String label, String button, Action<Int32> clicked, Action<Int32, Boolean> closing = null/default)
Void Dispose()
protected Boolean EditWindowNumber(Int32 window, Int32 initial, Action<Boolean, Int32> completed, Int32 minimum = 0, Int32 maximum = 65535)
protected Void OnDisabled()
protected Void OnEvent(ScriptEvent kind, Int32 owner, Int32 value)
protected Void OnLoad()
protected Void OnUiClosed()
protected Void OnUnload()
protected static Void SetMenuDisabled(Int32 action, Boolean disabled, String reason = null/default)
protected static Void SetMenuHidden(Int32 action, Boolean hidden)
protected Void SetOptionsTab(String label, IReadOnlyList<OptionRow> rows, Action<Int32, Int32> changed)
```

### `ScriptedTraitComponent`

바탕 형식과 구현 약속 `Component`, `IBattleEffect`

```csharp
ScriptedTraitComponent()
UInt16 PersonalityId { get; }
BattleUnitComponent Unit { get; }
Int32 Value { get; }
Void Show(String speech)
```

### `ScriptedWorldEvent`

바탕 형식과 구현 약속 `WorldEvent`

```csharp
ScriptedWorldEvent(String id, String trigger, Func<WorldEventContext, Boolean> condition, Action<WorldEventContext> effect)
Boolean CanExecute(WorldEventContext context)
Void Execute(WorldEventContext context)
```

### `ShaderBytecode`

```csharp
static Byte[] Load(String sourcePath, String entryPoint, String profile, String cacheDirectory)
```

### `StrategicAi`

```csharp
static Void ClearEventRules()
static Void ClearRegionWeights()
static Boolean SetEnthroner(Int32 rulerOfficerId)
static Boolean SetEventCampaign(Int32 afterEventId, Int32 rulerOfficerId, Int32 againstOfficerId, Int32 sinceYear, Int32 sinceMonth)
static Boolean SetEventFloor(Int32 eventId, Int32 year, Int32 month)
static Boolean SetEventHold(Int32 eventId, Int32 rulerOfficerId, Int32 cityId)
static Boolean SetEventOrder(Int32 eventId, Int32 afterId, Boolean afterRomance, Int32 sinceYear, Int32 sinceMonth)
static Boolean SetEventRuler(Int32 eventId, Int32 rulerOfficerId)
static Boolean SetEventTruce(Int32 eventId, Int32 rulerOfficerId, Int32 otherOfficerId, Int32 untilYear, Int32 untilMonth)
static Nullable<Int32> SetParameter(Int32 parameter, Nullable<Int32> value)
static Boolean SetPolicy(Int32 item, Boolean enabled)
static Boolean SetRegionWeight(Int32 rulerOfficerId, Int32 cityId, Int32 percent, Int32 sinceYear = 0)
```

### `TacticAreaPattern`

`ThroughTarget = 3`, `AroundTarget = 9`

### `TalkInfo`

```csharp
TalkInfo(UInt64 SessionId, GameObject Officer, GameObject Partner)
GameObject Officer { get; set; }
GameObject Partner { get; set; }
UInt64 SessionId { get; set; }
TalkInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out GameObject Officer, out GameObject Partner)
Boolean Equals(Object obj)
Boolean Equals(TalkInfo other)
Int32 GetHashCode()
static Boolean op_Equality(TalkInfo left, TalkInfo right)
static Boolean op_Inequality(TalkInfo left, TalkInfo right)
String ToString()
```

### `TavernRequest`

```csharp
TavernRequest(UInt16 Id, Byte Command, UInt16 Client, String Title, Boolean MayEvict = false)
UInt16 Client { get; set; }
Byte Command { get; set; }
UInt16 Id { get; set; }
Boolean MayEvict { get; set; }
String Title { get; set; }
TavernRequest <Clone>$()
Void Deconstruct(out UInt16 Id, out Byte Command, out UInt16 Client, out String Title, out Boolean MayEvict)
Boolean Equals(Object obj)
Boolean Equals(TavernRequest other)
Int32 GetHashCode()
static Boolean op_Equality(TavernRequest left, TavernRequest right)
static Boolean op_Inequality(TavernRequest left, TavernRequest right)
String ToString()
```

### `TavernRequests`

```csharp
static Boolean Register(IReadOnlyList<TavernRequest> requests, Int32 offers, UInt32 dialogBase, UInt16 host, UInt16 cost)
static Boolean SetOffers(IReadOnlyList<UInt16> ids)
static Void Unregister()
```

### `TextInputComponent`

바탕 형식과 구현 약속 `Component`

```csharp
TextInputComponent()
Action<InputResult, String> Completed
Void Bind(DialogComponent dialog)
Void OnDisable()
Void Show(String initial, Int32 maximumCharacters, Boolean multiline = false)
```

### `TextLabelComponent`

바탕 형식과 구현 약속 `Component`

```csharp
TextLabelComponent()
String Text { get; set; }
Void Bind(DialogComponent dialog, Int32 actionId, String caption)
```

### `TrainingLevel`

`Unlearned = 0`, `One = 1`, `Two = 2`, `Three = 3`

### `TraitCatalog`

```csharp
const Int32 Count = 254
static Void Publish(IReadOnlyList<TraitDefinition> definitions)
```

### `TraitDefinition`

```csharp
TraitDefinition()
Int32 BackgroundTrait { get; set; }
Int32 CloneSource { get; set; }
String Description { get; set; }
IReadOnlyList<TraitEffectValue> Effects { get; set; }
Int32 Grade { get; set; }
Boolean HasMetadata { get; set; }
String Name { get; set; }
Int32 Voice { get; set; }
TraitDefinition <Clone>$()
Boolean Equals(Object obj)
Boolean Equals(TraitDefinition other)
Int32 GetHashCode()
static Boolean op_Equality(TraitDefinition left, TraitDefinition right)
static Boolean op_Inequality(TraitDefinition left, TraitDefinition right)
String ToString()
```

### `TraitEffectValue`

```csharp
TraitEffectValue(UInt16 Type, UInt16 Value, UInt16 Parameter)
UInt16 Parameter { get; set; }
UInt16 Type { get; set; }
UInt16 Value { get; set; }
Void Deconstruct(out UInt16 Type, out UInt16 Value, out UInt16 Parameter)
Boolean Equals(Object obj)
Boolean Equals(TraitEffectValue other)
Int32 GetHashCode()
static Boolean op_Equality(TraitEffectValue left, TraitEffectValue right)
static Boolean op_Inequality(TraitEffectValue left, TraitEffectValue right)
String ToString()
```

### `TreeNode`

```csharp
TreeNode(UInt16 id, Byte opened, Byte enabled)
readonly Byte Enabled
readonly UInt16 Id
readonly Byte Opened
```

### `UiArchive`

```csharp
static Byte[] ReadResource(UInt32 archiveHash, Int64 recordOffset)
static Byte[] ReadTexture(String gameDirectory, UInt32 textureKey)
```

### `UiRow`

```csharp
UiRow(Int32 Action, String Label, String Text, Int32 Height = 64, Boolean Enabled = true, Int32 Tab = 0)
Int32 Action { get; set; }
Boolean Enabled { get; set; }
Int32 Height { get; set; }
String Label { get; set; }
Int32 Tab { get; set; }
String Text { get; set; }
Void Deconstruct(out Int32 Action, out String Label, out String Text, out Int32 Height, out Boolean Enabled, out Int32 Tab)
Boolean Equals(Object obj)
Boolean Equals(UiRow other)
Int32 GetHashCode()
static Boolean op_Equality(UiRow left, UiRow right)
static Boolean op_Inequality(UiRow left, UiRow right)
String ToString()
```

### `UiScene`

```csharp
UiScene()
DialogComponent Create(String name)
GameObject CreateObject(String name)
Void Dispatch(ScriptEvent kind, Int32 owner, Int32 value)
Void Dispose()
```

### `UiSprites`

```csharp
static Nullable<Int32> Find(String name)
static Void Register(String name, UInt16 resourceId)
```

### `UnitReturnInfo`

```csharp
UnitReturnInfo(UInt64 SessionId, Byte City, Int32 Deployed, Int32 Survivors)
Byte City { get; set; }
Int32 Deployed { get; set; }
UInt64 SessionId { get; set; }
Int32 Survivors { get; set; }
UnitReturnInfo <Clone>$()
Void Deconstruct(out UInt64 SessionId, out Byte City, out Int32 Deployed, out Int32 Survivors)
Boolean Equals(Object obj)
Boolean Equals(UnitReturnInfo other)
Int32 GetHashCode()
static Boolean op_Equality(UnitReturnInfo left, UnitReturnInfo right)
static Boolean op_Inequality(UnitReturnInfo left, UnitReturnInfo right)
String ToString()
```

### `WorkResearchAction`

`Describe = 0`, `Apply = 1`, `Withdraw = 2`, `Linked = 3`, `Choose = 4`, `Assign = 5`, `Unassign = 6`, `ListOpened = 7`, `ListClosed = 8`, `Govern = 9`, `Committed = 10`, `Evaluating = 11`, `Evaluated = 12`, `Run = 13`, `RunEnded = 14`, `Ran = 15`, `ConstructionRun = 16`, `ConstructionRan = 17`, `ConstructionRunEnded = 18`, `ConstructionLinked = 19`

### `WorkResearchCard`

```csharp
WorkResearchCard(String Target, String Forecast, Int32 Points, Int32 Goal, Boolean Applied, IReadOnlyList<UInt16> Officers = null/default, String Title = null/default)
WorkResearchCard(String Target, String Forecast, Int32 Points, Int32 Goal, Boolean Applied, IReadOnlyList<UInt16> Officers)
Boolean Applied { get; set; }
String Forecast { get; set; }
Int32 Goal { get; set; }
IReadOnlyList<UInt16> Officers { get; set; }
Int32 Points { get; set; }
String Target { get; set; }
String Title { get; set; }
Void Deconstruct(out String Target, out String Forecast, out Int32 Points, out Int32 Goal, out Boolean Applied, out IReadOnlyList<UInt16> Officers, out String Title)
Boolean Equals(Object obj)
Boolean Equals(WorkResearchCard other)
Int32 GetHashCode()
static Boolean op_Equality(WorkResearchCard left, WorkResearchCard right)
static Boolean op_Inequality(WorkResearchCard left, WorkResearchCard right)
String ToString()
```

### `WorkResearchCommand`

```csharp
WorkResearchCommand(String Label, Byte[] Picture, Int32 Points, Int32 Goal, Int32 Gain, Int32 Record, Int32 Link)
Int32 Gain { get; set; }
Int32 Goal { get; set; }
String Label { get; set; }
Int32 Link { get; set; }
Byte[] Picture { get; set; }
Int32 Points { get; set; }
Int32 Record { get; set; }
WorkResearchCommand <Clone>$()
Void Deconstruct(out String Label, out Byte[] Picture, out Int32 Points, out Int32 Goal, out Int32 Gain, out Int32 Record, out Int32 Link)
Boolean Equals(Object obj)
Boolean Equals(WorkResearchCommand other)
Int32 GetHashCode()
static Boolean op_Equality(WorkResearchCommand left, WorkResearchCommand right)
static Boolean op_Inequality(WorkResearchCommand left, WorkResearchCommand right)
String ToString()
```

### `WorkResearchRequest`

```csharp
WorkResearchRequest(WorkResearchAction action, Int32 card, UInt16 officer = 0)
WorkResearchAction Action { get; }
Int32 Card { get; }
UInt16 Officer { get; }
```

### `WorkTraining`

`None = 0`, `Leadership = 1`, `War = 2`, `Intelligence = 3`, `Politics = 4`, `Charisma = 5`

### `WorldEvent`

```csharp
WorldEvent(String id, String[] triggers)
Boolean AwaitingChoice { get; }
Boolean Enabled { get; set; }
Int32 ExecutionCount { get; }
String Id { get; }
Boolean Once { get; set; }
GameObject Owner { get; }
IReadOnlyList<String> Triggers { get; }
GameWorld World { get; }
Boolean CanExecute(WorldEventContext context)
Void Execute(WorldEventContext context)
Void OnAttached()
Void OnDetached()
```

### `WorldEventContext`

```csharp
BattleWorld Battle { get; }
GameObject Owner { get; }
Object Payload { get; }
String Trigger { get; }
GameWorld World { get; }
Void Choose(String title, IReadOnlyList<UiRow> choices, Action<WorldEventContext, Int32> completed)
Void ChooseCity(String title, UInt16 sourceCityId, IReadOnlyList<UInt16> cityIds, Action<WorldEventContext, Int32> completed)
Void ChooseConfirmed(String title, IReadOnlyList<UiRow> rows, Action<WorldEventContext, Int32> completed, String caption = "항목을 선택해 주십시오")
Void ChooseMenu(String title, String caption, IReadOnlyList<UiRow> choices, Action<WorldEventContext, Int32> completed)
Void ChooseMenu(String title, String caption, IReadOnlyList<UiRow> choices, Action<WorldEventContext, Int32> completed, Action<DialogComponent> configure)
Void CloseCouncil()
Void Message(String title, String text, Action<WorldEventContext, Int32> completed = null/default)
Void OpenCouncilRoom(Boolean hidePalaceControls, Action<WorldEventContext> ready = null/default)
Void PlayChronicleScene(Int32 slot, IReadOnlyList<EventTalkLine> lines, UInt16 place, UInt16 music, Action<WorldEventContext, Boolean> completed)
Void ShowChronicleResult(Int32 slot, IReadOnlyList<String> lines, Action<WorldEventContext> completed)
Void ShowMessage(String title, String body, Action<WorldEventContext, Boolean> completed)
Void Signal(String name, Object payload = null/default)
```

### `WorldEventRuntime`

```csharp
IReadOnlyCollection<WorldEvent> Events { get; }
GameWorld World { get; }
T Attach<T>(T instance, GameObject owner = null/default)
Boolean Detach(String id)
Void DispatchBattle(BattleWorld battle)
Boolean DispatchUi(ScriptEvent kind, Int32 owner, Int32 value)
Void Signal(String trigger, Object payload = null/default)
```

### `WorldEventTriggers`

```csharp
const String BattleEnded = battle.ended
const String BattleTurnEnded = battle.turn.ended
const String BattleTurnStarted = battle.turn.started
const String BattleUnitActionEnded = battle.unit.action.ended
const String CouncilEntered = council.entered
const String DomesticActivityCompleted = domestic.activity.completed
const String MonthChanged = world.month.changed
const String SceneEntered = world.scene.entered
const String SceneExited = world.scene.exited
const String SessionStarted = world.session.started
const String TalkCompleted = communicate.talk.completed
static String ChronicleRun(Int32 slot)
```

### `WorldSaveData`

```csharp
T? Get<T>(String key)
Void Set<T>(String key, T value)
```

### `WorldSetup`

```csharp
WorldSetup()
Int32 Order { get; }
Void Configure(GameWorld world)
Void Dispose()
```

## 매니저와 게임 사이의 연산 전체 목록

아래 번호는 `Operation`의 선언 순서입니다. 일반 모드는 위의 공개 관리 코드나 루아 호출을 사용합니다. 이 표의 연산 번호는 매니저와 관리 코드 사이에서 쓰며, 루아에 직접 노출되지 않습니다.

`EngineApi`는 64비트 환경에서 32바이트이며 버전·구조체 크기·연결 정보·호출 함수로 구성됩니다. 호출 함수는 연산 번호, 부호 없는 64비트 대상, 부호 있는 64비트 인자, 자료 포인터, 바이트 수를 받고 부호 있는 64비트 값을 돌려줍니다. 실패 상태 번호와 발생 사건 번호는 위의 `ConnectionStatus`, `ScriptEvent` 목록을 참고하세요. 모든 양수 반환값이 같은 뜻을 갖는 것은 아니므로 호출별 반환 형식을 확인해야 합니다. 연결 권한은 화면 1, 게임 자료 2, 메모리 4의 비트로 전달됩니다. 원시 구조체의 필드 순서, 문자열 끝 표시와 사건 인자 배치는 [호출 규약 원문](../src/scripting/script_api.h)을 따릅니다.

| 번호 | 연산 | 입력과 동작 |
| --- | --- | --- |
| 0 | `ShowDialog` | 창 정의와 행·선택 배열을 받아 창을 엶 |
| 1 | `CloseDialog` | 소유 번호의 창을 닫음 |
| 2 | `SetRow` | 창의 지정 행 이름이나 표시값을 갱신 |
| 3 | `InputText` | 초기 문자열·글자 제한·여러 줄 여부로 입력 창을 엶 |
| 4 | `InputNumber` | 초기값·최솟값·최댓값으로 입력 창을 엶 |
| 5 | `ReadInputText` | 확정된 입력 문자열을 출력 버퍼에 읽음 |
| 6 | `GetPersonality` | 기재 번호로 음성·효과 여섯 칸·메모리 참조를 읽음 |
| 7 | `ReadPersonalityName` | 기재 이름을 출력 버퍼에 읽음 |
| 8 | `ReadPersonalityDescription` | 기재 설명을 출력 버퍼에 읽음 |
| 9 | `InspectMemory` | 주소·세션·길이로 영역 크기와 쓰기 가능 여부를 읽음 |
| 10 | `ReadMemory` | 현재 세션의 주소에서 지정 바이트를 읽음 |
| 11 | `WriteMemory` | 쓰기 가능한 영역에 지정 바이트를 씀 |
| 12 | `GetSession` | 현재 게임 세션 번호를 읽음 |
| 13 | `RegisterMenu` | 화면 위치·행동 번호·이름으로 메뉴를 등록 |
| 14 | `RegisterWindowRow` | 창의 슬롯에 이름·단추·행동 번호를 등록 |
| 15 | `RequestOverlay` | 게임 상태에 맞는 화면 표시를 요청 |
| 16 | `ReadGameState` | 현재 화면과 게임 상태를 읽음 |
| 17 | `SubmitGameCommand` | 지원되는 화면 명령을 요청 |
| 18 | `SetWindowDirty` | 편집 창의 변경 표시를 지정 |
| 19 | `SetTreeNodes` | 보주 나무 노드의 번호·개방·활성 상태를 전달 |
| 20 | `SetTreeFooter` | 나무 하단 행동 번호·활성 여부·글자를 지정 |
| 21 | `GetTreeCategory` | 현재 나무 분류를 조회 |
| 22 | `GetGemCategory` | 보주 번호의 분류를 조회 |
| 23 | `ReadSelection` | 다중 선택 창의 선택 번호들을 읽음 |
| 24 | `ReleaseUiRegistration` | 등록 소유 번호에 속한 화면 등록을 해제 |
| 25 | `ReadBattleUnits` | 현재 전투 부대 목록과 상태를 출력 버퍼에 읽음 |
| 26 | `SetBattleSoldiers` | 현재 전투 참조의 병력을 지정 |
| 27 | `ShowBattlePersonality` | 전투에서 기재 발동 대사를 표시 |
| 28 | `GetBattleContext` | 전투 세션·사건 순서·행동 부대를 읽음 |
| 29 | `GetWorldContext` | 세계 세션과 장면 문맥을 읽음 |
| 30 | `ResolveOfficer` | 무장 번호를 현재 세션의 참조로 해석 |
| 31 | `ResolveCity` | 도시 번호를 현재 세션의 참조로 해석 |
| 32 | `ShowOfficerDialogue` | 무장 번호와 대사로 게임 대화를 요청 |
| 33 | `ReadEntityValue` | 무장·도시 참조와 필드 종류·번호로 값을 읽음 |
| 34 | `SetEntityValue` | 같은 필드 지정으로 지원되는 값에 대입 |
| 35 | `AddEntityValue` | 지원되는 수치 필드에 부호 있는 변화량을 더함 |
| 36 | `AddFriendshipTokens` | 주인공의 친밀 표식 보유량을 지정량 변경. 개별 무장과의 친밀도에는 적용되지 않음 |
| 37 | `ReadOfficerAffiliation` | 무장의 도시·세력·신분 등 소속 자료를 읽음 |
| 38 | `ReadCityAffiliation` | 도시의 세력·군단·담당 무장을 읽음 |
| 39 | `QueryOfficerActionAvailability` | 무장과 행동 종류로 명령 사용 가능 여부를 조회 |
| 40 | `ReadCityAttackCandidates` | 도시에서 공격 가능한 대상 후보를 읽음 |
| 41 | `RequestDomesticActivity` | 무장과 도시의 지원 내정 행동을 요청 |
| 42 | `RequestCityMarch` | 출진 계획을 게임에 전달 |
| 43 | `ReadCityMarchResult` | 출진 요청 결과를 읽음 |
| 44 | `ReadWorldSaveData` | 현재 세계의 모드별 저장 자료를 읽음 |
| 45 | `StageWorldSaveData` | 모드별 자료를 다음 게임 저장에 넘김 |
| 46 | `ReadPlayerPrivilege` | 플레이어의 특권 상태를 읽음 |
| 47 | `RequestPrivilegedCityMarch` | 특권을 사용하는 출진 요청 |
| 48 | `DisableDialogRow` | 지정한 행의 선택을 막음 |
| 49 | `ReadCityName` | 도시 이름을 출력 버퍼에 읽음 |
| 50 | `CloseCouncilRoom` | 평정실 닫기를 요청 |
| 51 | `OpenCouncilRoom` | 평정실 열기를 요청 |
| 52 | `RegisterUiSprite` | 게임 화면에 사용할 그림을 등록 |
| 53 | `FindUiSprite` | 그림 식별자로 등록된 자원을 찾음 |
| 54 | `ApplyUiSprite` | 등록한 그림을 화면 항목에 적용 |
| 55 | `ReadBattleSoldiers` | 현재 전투 부대 참조의 병력을 읽음 |
| 56 | `SetFormButtonBounds` | 양식 단추의 위치와 크기를 지정 |
| 57 | `HideFormDecoration` | 양식 장식을 숨김 |
| 58 | `SetFormButtonLabel` | 양식 단추의 글자를 지정 |
| 59 | `SetFormButtonIcon` | 양식 단추의 그림을 지정 |
| 60 | `ReadArchiveResource` | 게임 자료 묶음의 자원 바이트를 읽음 |
| 61 | `SetJewelForceMask` | 보주 강제 효과 비트 묶음을 전달 |
| 62 | `SetTraitCatalog` | 기재 1–254의 정의 배열을 전달. 항목당 효과 여섯 칸 |
| 63 | `SetDialogTabs` | 탭 이름들과 행별 탭 번호를 전달 |
| 64 | `SetRowBadge` | 그림 번호·폭·높이·색상으로 행 배지를 지정 |
| 65 | `SetOptionsTab` | 소유 번호와 선택 행을 등록. 관리 모드 전용 |
| 66 | `ReadModList` | 매니저 규약·게임 빌드와 모드 적재 상태를 읽음 |
| 67 | `SetModEnabled` | 모드 식별자와 0 또는 1로 켜기 상태를 저장하고 재선택 요청 |
| 68 | `NewUiId` | 프로세스 안에서 고유한 양수 번호를 발급 |
| 69 | `SetBackground` | 배경 요청 사건 안에서 배경 또는 표시 그림을 제안 |
| 70 | `SetEffectShare` | 소유 번호별 효과 정의 또는 기재 배정 자료를 게시. 빈 자료로 해제 |
| 71 | `ReadEffectShare` | 공유 자료의 변경 번호 또는 합친 자료를 읽음 |
| 72 | `ShowPersonality` | 전투 밖 기재 발동 대사를 예약 |
| 73 | `AddCityIncome` | 도시 수입 요청 안에서 부호 있는 보정을 합산 |
| 74 | `WatchCityIncome` | 0 또는 1로 수입 요청 구독을 해제하거나 등록 |
| 75 | `WatchBattleStat` | 0 또는 1로 전투 판정 구독을 해제하거나 등록 |
| 76 | `AddBattleStat` | 전투 판정 안에서 부호 있는 보정 또는 판정별 선택을 전달 |
| 77 | `ReadBattleStatUnit` | 전투 판정의 부대·상대·전법 문맥을 읽음. 실제 실행이면 1 |
| 78 | `AddBattleMorale` | 부대 참조와 부호 있는 전의 변화량을 받아 변경 후 전의를 반환 |
| 79 | `WatchScheme` | 0 또는 1로 계략 요청 구독을 해제하거나 등록 |
| 80 | `AddSchemeEffect` | 계략 감소량 요청에 부호 있는 보정을 전달 |
| 81 | `WatchInspectionCost` | 0 또는 1로 견문 비용 요청 구독을 해제하거나 등록 |
| 82 | `AddInspectionCost` | 견문 비용 요청에 부호 있는 보정을 전달 |
| 83 | `WatchTacticReceive` | 0 또는 1로 전법 수신 판정 구독을 해제하거나 등록 |
| 84 | `WatchTacticUses` | 0 또는 1로 전법 시작 횟수 판정 구독을 해제하거나 등록 |
| 85 | `WatchTacticEnvironment` | 0 또는 1로 전법 지형·날씨 판정 구독을 해제하거나 등록 |
| 86 | `WatchTacticArea` | 0 또는 1로 전법 범위 판정 구독을 해제하거나 등록 |
| 87 | `QueueTacticActivation` | 실제 행동에서 무장·기재 번호, 대사와 선택 문구를 발동 연출에 넣음 |
| 88 | `Canvas` | 모드 창의 열기·노드·애니메이션·막대·투영 명령. `GameCanvas`가 씀 |
| 89 | `ReadOfficerName` | 무장 번호로 이름을 읽음 |
| 90 | `RegisterOfficerDetailsTab` | 무장 정보 화면의 모드 탭 이름을 등록하거나 해제 |
| 91 | `SetOfficerDetails` | 모드 탭의 칸 문구 또는 그림 배지를 채움 |
| 92 | `ShowRecruitmentResult` | 징병 결과 창을 띄움 |
| 93 | `SetChronicleResultFame` | 연의전 결과 창의 명성 보상을 지정 |
| 94 | `OpenPrivateRecruitment` | 사병 모집(인자 0) 또는 훈련(인자 1) 미리보기 창을 엶 |
| 95 | `ShowTavernFameReward` | 주점 의뢰 완료의 명성 보상을 표시 |
| 96 | `RegisterTavernRequests` | 주점 모드 의뢰를 등록. 실행마다 한 번 |
| 97 | `IsGameFileReplaced` | 게임 파일이 모드로 통째 바뀌었으면 1 |
| 98 | `SetMenuHidden` | 대상 메뉴 번호, 인자 1이면 다음 메뉴부터 숨김·0이면 되돌림 |
| 99 | `ScenarioTab` | 시나리오 선택 탭 등록(자료)·해제(인자 1)·상태 조회(인자 2) |
| 100 | `RegisterOfficerBasicRow` | 무장 정보 기본 탭에 줄 이름 등록. 자료 없으면 해제 |
| 101 | `SetOfficerBasicRow` | `OfficerBasicRowRequested` 처리기 안에서 줄 값을 씀 |
| 102 | `SetRaidLethalBonus` | 대상은 부호 있는 백분율. 주인공 습격의 치명상 확률에 더함 |
| 103 | `SetDuelCardFloor` | 대상 무장 번호, 인자 일반 패 최저값(0이면 끔) |
| 104 | `SetTavernOffers` | 이번 달 주점 목록에 올릴 모드 의뢰 번호 배열. 자료 없으면 매니저 고르기 |
| 105 | `RequestPlayerReady` | 플레이어 차례에 도시 명령 화면이 한가해지면 `PlayerReady` 사건을 한 번 올림 |
| 106 | `ShowConfirm` | 게임의 예·아니요 창. 대상 구분 번호, 자료 문구. 닫히면 `ConfirmAnswered` |
| 107 | `ShowCityMap` | 도시 번호 배열을 강조한 세력 지도. 앞선 화면 뒤에 줄을 섬. 대상 1이면 그동안 평정 명령 메뉴를 숨김 |
| 108 | `ShowTurningPoint` | 전환점 발동 연출을 제목 그림과 글로 띄움. 1이면 보이고 닫힘, 2면 줄을 섬(닫히면 `ConfirmAnswered`) |
| 109 | `SetTurningPointPictures` | 발동 연출의 칸이 게임 그림 대신 쓸 그림을 자원 이름별로 줌. 대상 개수 |
| 110 | `ChooseForceOnMap` | 세력 지도에서 세력 하나를 고르게 함. 자료는 고를 세력 번호들과 안내 문구. 답은 세력 번호 + 1, 취소는 0 |
| 111 | `SetHeaderCaption` | 화면 왼쪽 위 제목 그림을 모드 그림(400 × 88)으로 바꿈. 자료 없으면 게임 그림. 대상 1이면 제목이 없는 화면에도 띄움 |
| 112 | `SetAiPolicy` | 전략 AI 정책 항목 하나를 켜고 끔. 대상 항목 번호, 인자 1·0. 그 자리를 다른 모드가 차지했으면 0 |
| 113 | `SetAiParameter` | 게임 AI 조정값 하나를 바꿈. 인자 -1000000이면 게임 값으로 되돌림 |
| 114 | `SetAiRegionWeight` | 군주가 도시를 원하는 정도(백분율, 100이 보통, 0이면 치지 않음, 1000까지). 대상 0이면 모두 지움 |
| 115 | `SetAiEventRule` | 앞으로 올 연의전 사건이 지도에 바라는 것(도시 지키기, 휴전, 전쟁, 사건 순서, 가장 이른 달). 대상 0이면 모두 지움 |
| 116 | `LimitMarchRelief` | `MarchStarting` 처리기 안에서만. 그 출진의 원군을 부대당 병사·부대 수·쪽(수비 1, 공격 2)으로 제한 |
| 117 | `SetForceUnitCapacity` | 세력(255면 모든 세력) 무장의 부대 병사 한도를 백분율만큼 늘림. 30000에서 멈춤. 다시 정할 때까지 유지 |
| 118 | `AskConfirm` | 게임의 예·아니요 창을 띄우고 답을 기다림. `MarchStarting` 처리기 안에서만. 2 예, 1 아니요, 0이면 여기서는 기다릴 수 없음 |
| 119 | `SetWorkResearchCard` | 임무지원 「고급 연구」 탭의 카드(대상 0~2)를 채움. 인자는 지원 여부, 자료는 `WorkResearchCard`(목표 줄, 달성예측 글, 점수, 목표치, 후보무장 장수 번호 넷). 1 성공, 0 창이 없음, -1 잘못된 인자 |
| 120 | `SetWorkResearchCommand` | 주인공이 이번 분기에 맡은 「기술」을 연구로 바꿈. 자료는 `WorkResearchCommand`(이름, 실행 창 제목 그림 g1t, 점수, 목표치, 한 번 실행의 점수, 한 번 실행이 임무실적에 더하는 값, 연계가 터지면 더 붙는 점수). 실행 뒤 「결과」와 연계후보 줄도 이 숫자를 보인다. 공방의 기술 명령·대사·실행 창이 그 이름과 진행률을 보이고, 실행하면 임무실적에 더해진다. 자료 없이 부르면 되돌림. 1 성공, -1 잘못된 인자 |
| 121 | `SetForceSoldierTypes` | 세력 번호와 병종 마스크로 추가 병종(17~29)을 지정합니다. |
| 122 | `SetForcePublicOrderBonus` | 세력의 치안 내정 증가분에 가산율과 적용 상한을 지정합니다. |
| 123 | `SetForceBuildingGuard` | 수비전에서 세력 방어시설이 받는 피해의 감소율(0~90%)을 지정합니다. |
| 124 | `WatchRecruitment` | 징병 확정 알림을 구독하거나 해제합니다. |
| 125 | `TakeRecruits` | 징병 확정 처리 중 방금 들어온 병사에서 모드가 인수한 인원을 덜어냅니다. |
| 126 | `ReadOfficerTroopCapacity` | 현재 세션에서 부장 가산을 제외한 장수의 부대 병사 상한을 읽습니다. |
| 127 | `SetOfficerPrivates` | 장수의 출진 가능 사병 수와 보유 사병 수를 전달합니다. |
| 128 | `ReadWorkGain` | 장수와 내정 종류로 임무 한 번의 성과를 읽습니다. 해당 성과가 없으면 -1입니다. |
| 129 | `ReadCityWorkBalance` | 도시와 개간·상업 예상 성과로 군량·금 수지를 읽습니다. 관리 SDK가 부호 있는 수지로 변환합니다. |
| 130 | `ReadOfficerSalary` | 장수의 봉록을 읽습니다. |
| 131 | `SetWorkOrder` | 장수에게 해당 분기의 내정 임무 또는 단련을 지정합니다. |
| 132 | `ReadListOrder` | 일람 창에 현재 표시된 순서대로 행의 동작 번호를 읽습니다. |
| 133 | `SetCityFacilityIcon` | 시설 아이콘 키에 글자·원판·강조 테두리 G1T 8조각을 등록합니다. |
| 134 | `SetCityFacilitySite` | 도시와 시설 번호에 아이콘·메뉴·비활성 사유를 지정합니다. 해당 자리의 자료를 비우면 설정을 지웁니다. |
| 135 | `SetConstructionRun` | 건설 실행 요청에 제목·진척·목표·성과를 전달합니다. 자료가 비면 실행하지 않습니다. |
| 136 | `SetCityDomesticBonus` | 도시의 개발·상업·치안·기술·방어 중 한 항목에 내정 가산율과 상한을 지정합니다. |
| 137 | `SetWorkDutyLabel` | 기술 임무를 맡은 장수의 임무결정·표창 이름표에 연구 또는 건설을 표시합니다. |
| 138 | `SetCityMilitaryBonus` | 도시 번호와 CityMilitary 종류에 징병·편제금·외교 예물·주점 보수 보정률을 지정합니다. |
| 139 | `SetBattleGroupPlaque` | 부대장 번호에 출진 명판(종류 0), 전투맵 번호표 테두리(1), 정보판 장식(2)을 지정합니다. |
| 140 | `SetChronicleEvent` | 대상은 슬롯 0~16. 실행 가능 비트 0, 종류는 비트 8~15, 설명 GameMsg 키는 상위 32비트. UTF-16 묶음명과 사건명은 각각 널 종료 및 64자 이하. 비트 1이 켜지면 앞에 u16 6개(버전 1, 대표무장 3칸, 기한 연도, 월)를 보냅니다. 0/0은 무기한. 비트 2가 켜지면 제목 뒤에 널 종료한 결과 미리보기 한 줄(최대 150자)을 추가합니다. 비트 3이 켜지면 그 뒤에 조건을 [충족 여부 u16(1·0), 널 종료 문구(279자까지)] 꼴로 32개까지 잇습니다. 빈 페이로드는 등록을 해제합니다. 실행 가능한 사건은 도시 화면 연의전 띠의 「실행가능」 개수에도 포함됩니다. |
| 141 | `ReadChronicleEventDone` | 그 칸 사건이 이 판에서 완료됐으면 1, 아니면 0 |
| 142 | `RearmChronicleEvent` | 그 칸 사건의 완료를 지워 다시 실행하게 함. 다음 연의전 목록을 만들 때 적용 |
| 143 | `PlayEventTalk` | 화자 이름과 대사를 모드 메시지 창에 표시하도록 예약하고 반환합니다. ChronicleEventRun·Resume 및 닫히는 창의 Closing에서 사용합니다. 기존 u16 줄 형식, 64줄·줄당 150자 한도를 유지합니다. 배경·음악·표정 인자는 메시지 창 렌더링에 적용하지 않습니다. 진행 불가 상태는 -8 |
| 144 | `PlayChronicleScene` | 원작 EventView에 두 인물 장면을 예약합니다. 대상은 SDK가 배정한 UI 번호이며 종료 시 `ChronicleSceneClosed`(owner = 그 번호, 값 1이면 모든 줄을 보임)로 돌아옵니다. 인자는 장소 \| 배경음 << 16 \| 칸 << 32, 자료는 `PlayEventTalk`과 같은 u16 줄 형식입니다. 1~10줄, 줄당 150자, 인물 번호는 1~5199 또는 9051(주인공). 잘못된 인자는 -1 |
| 145 | `ShowChronicleResult` | 원작 연의전 결과창(0x681510)을 예약합니다. 대상은 SDK가 배정한 UI 번호, 인자는 칸(0~16), 자료는 NUL로 끝나는 UTF-16 줄 1~16개(줄당 279자)입니다. 닫히면 `ChronicleSceneClosed`(owner = 그 번호, 값 1)로 돌아옵니다. 잘못된 인자는 -1 |
| 146 | `HoldChronicleScreen` | 대상 칸의 각본이 도는 동안 연의전 화면(걸음 함수 0x17D4030)의 단계 4를 붙듭니다. 인자 1이면 붙들고 도시 화면을 끄며, 0이면 놓고 도시 화면을 되살립니다. 판이 바뀌면 스스로 풀립니다. 판 밖이면 -2 |
| 176 | `SetOfficerDetailsButton` | 무장 정보 모드 탭의 단추 하나를 놓음 |
| 177 | `SetSpousePages` | 관계 탭의 배우자 쪽 넘김을 켜거나 끄고 글자 색을 정함 |

