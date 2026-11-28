# 모드 제작 안내 (호출 규약 23)

편집 가능 범위와 전체 공개 호출의 인자·반환값은 [호출 규약 23 편집 범위와 사양](Mod_API_23.md)을 참고하세요.

모드는 게임 폴더의 `scripts\mods\<폴더>\` 에 `mod.json` 과 코드를 넣어 만듭니다. 코드는 **Lua 파일 하나**로 쓰거나 **C# 클래스**로 씁니다. 어느 쪽이든 게임은 네이티브 DLL이 정해 둔 연산으로만 만지고, 무엇을 언제 바꿀지는 모드가 정합니다.

대상은 한국어 삼국지 8 리메이크 PK v1.1.3과 모드매니저 v1.0.0입니다. 연의전 장면·선택지·결과창을 만들려면 C# JIT 예제에서 시작하세요. [연의전 작성 안내](Chronicle_Authoring.md)

## 0. 무엇으로 만들까

| | Lua | C# |
|---|---|---|
| 시작 | `main.lua` 한 파일 | 프로젝트, 빌드 |
| 할 수 있는 일 | 메뉴, 무장·도시 값, 월 변경·평정 사건, 전투 효과, 기록 | 전부(대화창, 환경설정 탭, 기재·보주, 메모리, 세이브 자료 …) |
| 오류를 아는 때 | 실행할 때(`lua.log`) | 대부분 컴파일할 때 |
| 배포 | JIT만 | JIT, AOT |

값 몇 개를 바꾸거나 기재에 효과를 붙이는 정도면 Lua로 충분합니다. 창을 띄우거나 게임 자료를 크게 다루면 C#으로 씁니다. Lua 모드도 안에서는 C# 모드(`S8.LuaHost`)가 돌리므로, 수명·세션 규칙은 같습니다.

### 규약 22 모드를 23으로 옮기기

1. 작업 중인 모드의 `mod.json`에서 `apiVersion`을 `23`으로 바꿉니다. `version`은 제작자가 정하는 모드 자체의 버전입니다.
2. C# JIT 모드는 v1.0.0 매니저의 `scripts/S8.Scripting.dll`을 참조해 Release로 다시 빌드합니다. AOT 모드는 규약 23 SDK를 참조해 기존 프로젝트의 NativeAOT 게시 절차를 다시 실행합니다. Lua 모드는 규약 23으로 빌드한 `S8.LuaHost.dll`과 그 의존 파일을 사용합니다.
3. 게임을 종료하고, 새 매니저와 빌드한 모드를 함께 설치합니다. 모드 폴더의 `entry`가 실제 DLL 이름과 일치하는지, JIT의 `type`이 공개 진입 클래스의 전체 이름인지 확인합니다.
4. 게임을 실행해 환경설정의 모드 탭에서 모드가 켜졌는지 확인하고 세이브를 불러옵니다. 모드를 건너뛴 경우 탭의 설명에서 요구 API를 확인하고, SDK 참조와 설치한 DLL을 함께 점검합니다.

## 1. Lua 모드

### 폴더

```text
<게임 폴더>\scripts\mods\my.gold\
  mod.json
  main.lua
  S8.LuaHost.dll, S8.LuaHost.deps.json  ← src\scripting\managed\S8.LuaHost\bin\<구성>\net10.0\ 에서 복사
  MoonSharp.Interpreter.dll             ← 같은 곳에서 복사(C#으로 짠 Lua 5.2 해석기)
```

### mod.json

```json
{
  "id": "my.gold",
  "name": "금 지급",
  "version": "0.1.0",
  "apiVersion": 23,
  "runtime": "jit",
  "entry": "S8.LuaHost.dll",
  "type": "S8.LuaHost.LuaMod"
}
```

`entry` 와 `type` 은 Lua 모드라면 늘 이 값입니다. 다른 항목은 [3절](#3-modjson)을 보십시오.

### main.lua

```lua
menu.add("in_game_edit", "금 1000 받기", function()
  local me = game.player
  me.gold = me.gold + 1000
  log("지금 금: " .. me.gold)
end)

events.on("month_changed", function(date)
  log(date.year .. "년 " .. date.month .. "월")
end)

-- 기재 효과. 어느 기재의 어느 칸에 얼마의 값으로 넣을지는 게임 안 기재 편집기에서 고른다.
effect "부상병 회복" {
  description = "턴이 끝날 때 부상병의 {value}%를 회복한다, 단 최대 3000",

  turn_end = function(unit, value)
    if unit:heal(unit.wounded * value / 100, 3000) > 0 then
      return "부상병을 치료하라!"
    end
  end,
}
```

`main.lua` 는 모드가 불릴 때 한 번 돌고, 그 안에서 등록한 함수가 사건마다 불립니다. 저장소의 `samples\lua-effect\` 가 그대로 도는 예제입니다. 빌드는 이 예제를 게임 폴더에 넣지 않으므로, 써 보려면 위 폴더 구성대로 직접 복사하십시오.

### 쓸 수 있는 것

| 이름 | 뜻 |
|---|---|
| `menu.add(위치, 이름, 함수)` | 메뉴 항목 추가. 위치: `"title_edit"`(시작 화면 편집), `"in_game_edit"`(게임 안 편집), `"function"`, `"palace"` |
| `game.player` | 플레이어가 지금 조작하는 무장 |
| `game.officer(번호)`, `game.city(번호)` | 번호로 무장·도시 얻기. 없으면 오류 |
| `events.on("month_changed", 함수)` | 달이 바뀐 뒤. 인자: `year`, `month`, `previous_year`, `previous_month` |
| `events.on("council_entered", 함수)` | 평정에 들어간 뒤. 인자: `year`, `month` |
| `events.on("background", 함수)` | 게임이 배경을 고를 때. 배경 번호를 돌려주면 그 배경을, `nil` 이면 원래 배경을 씁니다. 인자: `scene`(`"talk"` 교류, `"scene"` 연의전·이벤트 장면), `original`, `alternate`(교류의 두 번째 배경 묶음 33·34·36), `month`, `officer`(교류 상대, 장면이면 주인공)와 그 `role`·`rank`·`title`(군주 관작: 1 황제, 2 왕), `player_city`(주인공 소속 도시). 장면 배경은 달 바뀜·평정 진입·교류 끝에 한꺼번에 다시 고릅니다. 예: `samples\season-bg` |
| `effect "이름" { ... }` | 기재 효과 정의. 아래 "기재 효과" 참고 |
| `log(글)` | 모드 폴더의 `lua.log` 에 한 줄 |

**무장 값**(읽고 쓰기): `leadership`, `strength`, `intelligence`, `politics`, `charm`, `gold`, `action_points`, `civil_fame`, `martial_fame`, `infamy`. 읽기만: `id`.

**도시 값**(읽고 쓰기): `gold`, `grain`, `troops`, `development`, `commerce`, `defense`, `technology`, `revolt`, `public_order`(치안 0~100), `harvest`(그해 풍작이면 1, 게임은 7월에 굴림), `development_limit`, `commerce_limit`, `defense_limit`, `troop_limit`. 읽기만: `id`, `name`, `technology_limit`, `public_order_limit`(늘 100).

### 기재 효과

효과는 기재가 아니라 **기재 칸에 넣는 부품**입니다. 모드는 효과를 한 번 정의하고, 플레이어가 게임 안 기재 편집기에서 어느 기재의 어느 칸에 얼마의 값으로 넣을지 고릅니다. 한 효과를 여러 기재에 다른 값으로 넣을 수 있습니다.

| 칸 | 뜻 |
|---|---|
| `description` | 기재 편집기의 효과 목록과 효과 칸에 보이는 설명. `{value}` 는 칸의 값으로 바뀝니다. 기재 설명에는 붙지 않습니다 |
| `turn_start` | 전투 턴이 시작될 때, 그 효과를 가진 무장의 부대마다 |
| `unit_action_end` | 부대 행동이 끝났을 때 |
| `turn_end` | 전체 행동이 끝났을 때 |
| `month_changed` | 달이 바뀔 때, 그 효과를 가진 무장마다 한 번(전투 밖 내정 효과) |
| `city_income` | 게임이 도시의 수입(금·군량·병사)과 지출(봉록·병사 군량)을 계산할 때, 그 도시에 소속된 보유 무장마다 |
| `battle_stat` | 전투 부대의 공격력·방어력·이동 범위·염상 병력 피해를 계산할 때, 부대가 가진 기재의 효과 칸마다 |
| `tactic_receive` | 전법이 병력을 회복하거나 상태이상을 해제하거나 전의를 바꾸기 직전, 받는 부대에서 효과를 가진 첫 무장으로 |
| `tactic_uses` | 부대의 전법 목록을 만들 때, 전법과 기재의 효과 칸마다 |
| `tactic_environment` | 전법의 주 공격에 지형·날씨 제약이 있을 때, 쓰는 부대가 가진 기재의 효과 칸마다 |
| `tactic_area` | 전법의 주 효과 범위를 정할 때, 쓰는 부대가 가진 기재의 효과 칸마다 |
| `scheme` | 계략(파괴·선동)이 도시 값을 깎기 직전, 실행한 무장이 효과를 가졌을 때 |
| `inspection_cost` | 견문 행동력을 표시하거나 차감할 때, 실행 무장이 효과를 가졌을 때 |
| `id` | 생략 가능. 아래 주의 참고 |

시점 함수는 셋 중 하나 이상 있어야 합니다. 함수는 `(unit, value, e)`를 받습니다. 고유 기재의 시점 함수가 글을 돌려주면 그 부대의 대사로 뜹니다. 범용·제약 기재의 효과도 적용됩니다.

- `unit.soldiers`, `unit.capacity`: 지금 병력과 최대 병력
- `unit.wounded`: 최대 병력에서 지금 병력을 뺀 수. 전멸한 부대는 0
- `unit:heal(양[, 상한])`: 소수점을 버리고 상한을 적용해 회복하고, 실제로 회복한 양을 돌려줌
- `unit.morale`: 전의. `unit:add_morale(n)`: 전의를 n 만큼 바꾸고(음수면 깎음) 실제로 바뀐 양을 돌려줌. 게임의 전의 효과와 같은 길로 바꾸므로 부대의 전의 하한·게임 최대치 안으로 잘리고, 부대 위에 전의 증감 연출이 뜹니다
- `unit.defending`: 수비측이면 참. `unit.x`, `unit.y`: 전장 칸의 열과 행
- `unit.destroyed`: 지난 전투 사건 뒤로 병력이 0이 된 적 부대 수. `unit_action_end` 에서는 이 부대의 행동이 격파한 적 부대 수
- `battle.units()`: 전투의 모든 부대 목록. 저마다 `id`, `soldiers`, `capacity`, `morale`, `x`, `y`, `defending`, `ally`(효과 부대와 같은 편), `self`, `distance`(효과 부대에서 육각 칸 거리)와 `add_morale(n)` 이 있음. 거리는 위아래로 놓인 육각 칸에서 홀수 열이 반 칸 내려간다고 보고 셉니다(아직 화면과 맞춰 보지 않음)
- `value`: 이 기재 칸에 넣은 값
- `e.id`: 효과를 발동한 기재 번호

이 값들은 그 함수가 도는 동안에만 쓸 수 있습니다.

`month_changed` 는 `(officer, value, e)` 를 받습니다. `officer` 는 그 기재를 가진 무장이고, `e` 에는 `id`(기재 번호), `value`, `year`, `month`, `role`, `city` 가 들어 있습니다.

- `e.city` 는 무장의 **소속 도시**입니다. 다른 도시를 방문 중이어도 바뀌지 않습니다(게임에서 확인). 소속 도시가 없는 무장은 불리지 않습니다.
- 한 무장이 두 기재로 같은 효과를 가져도 한 번만 불립니다.
- 고유 기재가 글을 돌려주면 기재 발동 화면(얼굴, 기재 음성, 대사)이 뜹니다. 주인공과 같은 세력의 무장에게만 달 넘김 연출이 끝나고 결산이 시작되기 직전에 뜹니다. 효과 자체는 모든 무장에게 걸립니다.
- 계절은 1·4·7·10월에 바뀝니다. `samples\lua-effect\main.lua` 의 계절 내정 효과를 참고하십시오.

`city_income` 은 `(officer, value, e)` 를 받고, **도시의 새 수입을 숫자로 돌려줍니다**(`nil` 이면 그대로).

- 게임이 자기 공식과 기재 보정으로 수입을 계산한 **직후**에 불립니다. 분기 정산, 평정의 예상 수입, AI 판단이 모두 같은 계산을 쓰므로 화면 숫자도 함께 바뀝니다. 분기 정산(1·4·7·10월)은 달이 바뀐 **뒤**에 돌고 지난 석 달 몫을 치릅니다. 지금 요청이 실제 정산인지는 `e.settling`(관리 코드는 `Settling`)으로 압니다.
- `e.kind` 는 `"gold"`, `"grain"`, `"troops"`(수입), `"salary"`(그 도시 무장 한 명의 봉록, 금 지출은 이 합입니다), `"grain_upkeep"`(7월 정산 때 병사가 먹는 군량) 중 하나이고, `e.amount` 는 게임이 계산한 값입니다. `e.governor` 는 이 무장이 그 도시 태수인지, `e.role` 은 직책 번호(4~6 이 군사)입니다. `e.id`, `e.value`, `e.city` 도 들어 있습니다.
- 같은 효과를 가진 무장이 한 도시에 여럿이면, 게임 기재처럼 **가장 크게 바꾼 하나만** 적용됩니다. 서로 다른 효과는 더해집니다. 결과는 0 아래로 내려가지 않습니다.
- 자주, 여러 스레드에서 불립니다(AI도 계산합니다). 다른 모드 처리와 겹친 순간의 계산은 게임 값 그대로 둡니다. 가볍게 쓰고, 기재 발동 화면은 띄우지 않습니다.
- 봉록(`"salary"`)은 도시 화면의 계절지출, 분기 정산 때 도시 금에서 빠지는 액수, 무장이 받는 액수에 모두 걸립니다(게임에서 확인). 게임이 봉록을 여러 곳에서 직접 읽기 때문에 모드 매니저가 그 자리들을 바꿉니다. 다른 모드가 이미 바꾼 자리는 건너뛰고 `scripts\mod_manager.log` 에 남깁니다.
- 결산이 있는 달(금·봉록·병사는 1·4·7·10월, 군량·병사 군량은 7월)로 넘어갈 때, 효과가 적용되는 아군 고유 기재의 발동 화면에 효과 설명이 대사로 뜹니다.
- 보유 무장 목록은 2초가 지나면 다시 만듭니다. 편집기로 기재를 바꾸면 곧바로 반영됩니다.

`scheme` 은 `(officer, value, e)` 를 받고, **깎는 양에 더할 수를 돌려줍니다**(양수면 더 깎음). `e.kind` 는 `"sabotage"`(파괴, 방어) 또는 `"incite"`(선동, 치안), `e.amount` 는 게임이 깎으려는 양(양수), `e.city` 는 대상 도시입니다.

`inspection_cost`는 `(officer, value, e)`를 받습니다. `e.action`은 견문 명령 번호(2, 12, 22, 32, 42)이고, `e.amount`는 게임이 계산한 행동력입니다. 돌려준 정수를 비용에 더하며 최종 비용의 하한은 0입니다. `game.inspection_cost(officer_id, action_id)`로 비용을 조회할 수 있습니다. 비용 보정 안에서는 `e.amount`를 사용합니다.

`game.district_sentiment(city_id, district_id[, value])`로 시설 민심을 읽거나 바꿀 수 있습니다. 시설 번호는 1~10이고 민심 범위는 0~100입니다. 새 시나리오의 시작 민심은 게임 기재 효과 87번으로 지정합니다.

`battle_stat` 은 `(officer, value, e)` 를 받고, **공격력이나 방어력에 더할 수를 돌려줍니다**(`nil` 이나 0 이면 그대로, 음수는 깎기). `e.kind` 가 `"move"` 이면 이동 범위를 찾기 직전이고, `e.amount` 는 이동 예산(전투에서 모든 병종이 60), `e.step_cost` 는 그 병종이 평지 한 칸에 쓰는 비용이며, 돌려준 수를 예산에 더합니다. 이 바뀜은 그 한 번의 길 찾기에만 쓰입니다.

- 게임이 자기 공식과 기재 보정(게임 본래 효과 124·136·159·179·180·182·183·184·191번)으로 값을 계산한 **직후**에 불립니다. 결과는 0 아래로 내려가지 않습니다. 장비 공격으로 피해가 느는 것을 게임에서 확인했습니다(2026-11-09).
- `e.kind` 는 `"attack"` 이나 `"defense"`, `e.amount` 는 게임이 계산한 값입니다. `e.morale`(전의), `e.soldiers`, `e.capacity`(병력, 최대 병력), `e.id`, `e.value` 도 들어 있습니다.
- 각 효과 칸의 반환값을 합산합니다. 서로 다른 기재가 같은 효과를 써도 합산합니다. 여러 무장이 같은 기재를 공유하면 그 기재의 칸은 한 번씩만 계산하고 첫 보유 무장을 `officer`로 넘깁니다.
- 염상으로 병력을 잃을 때 `e.kind`는 `"burn_damage"`, 전의를 잃을 때는 `"burn_morale"`입니다. `e.amount`는 각각 잃을 병력과 전의이며, 돌려준 수를 감소량에 더합니다. `false`를 돌려주면 다른 보정과 관계없이 해당 감소를 막습니다. `e.opponent`는 비어 있고 전법 번호는 0입니다.
- 전법의 주 효과가 불이 붙을 수 있는 칸에 명중하면 `e.kind`는 `"tactic_hit"`입니다. `e.tactic`은 전법 번호, `e.opponent`는 맞은 부대입니다. `"ignite"`를 돌려주면 맞힌 칸에 불을 붙입니다.
- 전법의 최대 사거리를 계산할 때 `e.kind`는 `"tactic_range"`입니다. `e.amount`는 기본 최대 사거리이고, 돌려준 정수를 칸 단위로 더합니다. 최소 사거리는 그대로입니다.
- 대상 기재가 특정 전법을 무효화할 때 시전자 기재에 `e.kind = "tactic_immunity"`가 전달됩니다. `e.opponent`는 대상 부대입니다. `true`를 돌려주면 해당 전법의 무효 판정을 넘깁니다. 전의 저하 무효 등 다른 판정은 별도로 적용됩니다.
- 부대의 전법 목록을 만들 때, 편성되지 않은 병기 전법에는 `e.kind = "tactic_equipment"`가 전달됩니다. `true`를 돌려주면 시작 사용 횟수 1회로 추가한 뒤 `tactic_uses`를 적용합니다.
- 목록에 없는 일반 전법에는 `e.kind = "tactic_grant"`가 전달됩니다. `e.tactic`과 `e.tactic_kind`로 전법을 고르고, 양수를 돌려주면 그 횟수로 전법을 추가합니다. 그 뒤 `tactic_uses`가 적용됩니다.
- 행동 순서를 정렬하기 전에는 `e.kind = "initiative"`가 전달됩니다. `e.amount`는 게임이 계산한 선공치이며, 돌려준 수를 여기에 더합니다.
- 복병이 간파에 막혔을 때는 `e.kind = "ambush_detection"`이 전달됩니다. `true`를 돌려주면 복병이 실행됩니다.
- 자기 차례에 이동 가능한 지형의 칸 비용을 계산하면 `e.kind = "move_cost"`가 전달됩니다. `e.amount`는 기본 비용, `e.step_cost`는 평지 비용, `e.destination_terrain`은 이동할 칸의 지형 번호입니다. 돌려준 수를 기본 비용에 더한 뒤 게임의 추가 보정을 적용합니다.
- 게임이 하루치 부대 효과를 적용할 때, 병력이 줄어든 생존 부대에는 `e.kind = "daily_recovery"`가 전달됩니다. 돌려준 양만큼 최대 병력을 넘지 않는 범위에서 회복합니다.
- 공격력과 방어력을 계산할 때 인접한 다른 부대의 기재에는 `e.kind = "nearby_attack"` 또는 `"nearby_defense"`가 전달됩니다. 이때 `e.opponent`는 보정을 받을 부대이며, `e.defending`과 `e.opponent.defending`으로 양쪽 진영을 비교할 수 있습니다. 같은 편의 여러 부대가 같은 기재를 보유하면 절댓값이 가장 큰 보정을 한 번 적용합니다. 다른 기재의 보정은 합산합니다. 효과 배정에 `param`이 있으면 전투 판정에서 `e.param`으로 받을 수 있습니다.
- 함정 판정에서는 수비측 총대장과 참군의 기재를 조회합니다. `trap_preview`와 `trap_detection`에 `true`를 돌려주면 각각 사전 예측과 간파를 무시합니다. `trap_morale`의 `e.amount`는 게임의 전의 감소량입니다. 돌려준 양 중 가장 큰 값을 감소량에 더합니다.
- 병기 전법의 부대 대상 위력을 바꾸려면 목록을 만들 때 전달되는 `e.kind = "tactic_siege_unit_power"`에서 `e.amount`에 더할 값을 돌려줍니다. 이 보정으로 위력이 양수가 되면 적 부대도 목표로 삼을 수 있습니다.
- 전법 사용이 병종·함선 종류·배치 제한에 막히면 `e.kind = "tactic_deployment"`가 전달됩니다. `e.condition`은 병종 불일치가 3, 함선 종류 불일치가 4, 육상·수상 배치 불일치가 6입니다. `true`를 돌려주면 해당 제한을 건너뛰고 다음 조건을 검사합니다. 첫 번째 ‘사용가능’ 탭도 이 판정을 따릅니다.
- 전법 실행을 위한 검사에서는 `e.executing`이 참입니다. 제한을 해제하면서 `return true, "대사"`로 대사를 지정할 수 있습니다. 실제로 전법과 목표가 모두 승인되면 고유 기재마다 한 번 표시합니다. 목록이나 전투 예상에서도 첫 번째 반환값으로 제한 해제 여부를 정합니다.
- 발동 대사를 지원하는 전투 효과는 `return true, "육지에서도 이 전법을 써 보이겠다!", "함선 전법 제한 해제"`처럼 세 번째 값으로 배지 위 효과 문구를 지정할 수 있습니다. 문구는 127자까지 받습니다.
- 실제 공격·방어 보정은 `return 보정값, "대사"`, 치료·고무 등 받는 전법 차단과 염상 피해 차단은 `return false, "대사"`를 쓸 수 있습니다. 지형·날씨 해제는 `return true, "대사"`를 쓰며, 원래 판정이 목표를 막았을 때 표시합니다. `e.executing`이 참일 때만 대사를 돌려줘도 됩니다. 한 공격이나 염상 처리에서 같은 무장의 같은 고유 기재는 한 번만 표시합니다.
- `e.kind = "repeat_attack"`은 일반 공격이나 전법의 실행이 끝난 뒤에만 전달됩니다. `e.tactic`은 방금 쓴 전법 번호이며 일반 공격이면 0입니다. `true`를 돌려주면 현재 부대 차례에 공격·전법 명령을 한 번 더 사용할 수 있습니다. 그 사이 이동은 게임의 행군 규칙을 따릅니다. 고유 기재는 두 번째 반환값으로 대사를 지정할 수 있습니다.
- `e.kind = "status_chance"`는 전투 예상과 실제 공격의 상태이상 확률 판정에 전달됩니다. `e.amount`는 명중을 전제로 한 기존 확률, `e.status`는 상태이상 번호, `e.opponent`는 대상 부대입니다. `e.tactic`은 전법 번호이며 복병 기습이면 0이고 `e.ambush`가 참입니다. 전투 예상에서 `e.executing`은 거짓입니다. 반환한 수를 확률에 더해 0~100%로 제한합니다. 확정으로 만들려면 `100 - e.amount`를 반환합니다. 게임의 면역 판정은 유지됩니다.
- `e.kind = "tactic_self_target"`에서 `true`를 반환하면 아군 대상 전법의 최소 사거리가 0이 됩니다. 대상 조건은 게임의 판정을 따릅니다.
- `tactic_area`에서 `e.secondary`가 참이면 상태이상 해제 효과의 범위를 조회하는 중입니다. `"around_secondary"`를 반환하면 대상과 인접 칸으로 해당 효과를 넓힙니다. 주 효과 범위는 그대로입니다.
- `e.kind = "tactic_extinguish"`에서 `true`를 반환하면 상태이상 해제 범위의 아군 `e.opponent`가 있는 칸의 불과 그 부대의 염상을 끌 수 있습니다. 상태이상이 없는 아군도 게임의 치료 성공 판정을 거칩니다.
- `e.kind = "normal_attack_range"`는 현재 행동 중인 부대의 근접 일반 공격 사거리를 조회할 때 전달됩니다. `e.amount`는 기존 사거리 1이며 `true`를 반환하면 게임의 사거리 2 원거리 공격 판정을 사용합니다. 고유 기재는 두 칸 거리에서 실제로 공격할 때 두 번째 반환값으로 대사를 지정할 수 있습니다.
- `e.kind = "status_receive"`에서 `true`를 반환하면 해당 부대의 공황·저지·혼란 부여 또는 연장을 막습니다. `e.status`는 상태이상 번호, `e.source`는 발생 경로입니다. `"direct"`만 막으면 침착과 같은 범위이며, `"trap"`, `"self_triggered"`, `"battle_event"`까지 막으면 절대침착과 같은 범위입니다.

`tactic_receive`는 `(officer, value, e)`를 받습니다. `e.tactic`은 받는 전법 번호, `e.caster`는 사용한 부대입니다. `false`를 돌려주면 대상 부대에 해당 효과가 적용되지 않습니다. 한 전법이 병력 회복과 상태이상 해제처럼 여러 효과를 걸면 각각 호출됩니다.

`tactic_uses`는 `(officer, value, e)`를 받습니다. `e.tactic`과 `e.tactic_kind`는 전법 번호와 계통이며, `e.amount`는 게임이 정한 시작 횟수입니다. 숫자만 돌려주면 횟수 상한을 적용합니다. `return 2, true`처럼 두 번째 값에 `true`를 주면 시작 횟수를 지정하며, 기존보다 늘릴 수도 있습니다. 지정값이 여럿이면 가장 낮은 값을 고르고 상한도 함께 적용합니다. `nil`은 횟수에 관여하지 않습니다.

`tactic_environment`는 `(officer, value, e)`를 받습니다. `e.tactic`과 `e.tactic_kind`는 전법 번호와 계통이며, `e.condition`은 주 공격의 지형·날씨 조건 번호(9, 25~29)입니다. `true`를 돌려주면 이번 판정에서 주 공격의 해당 제약을 풉니다. 대상 종류, 사거리, 남은 횟수와 염상 같은 부가 효과의 판정은 게임 규칙을 따릅니다.

`tactic_area`는 `(officer, value, e)`를 받습니다. `e.tactic`은 전법 번호, `e.amount`는 게임이 정한 주 효과 범위 번호입니다. `"through_target"`은 목표부터 직선 세 칸, `"around_target"`은 목표와 인접한 여섯 칸을 고릅니다. 자기 부대에 쓰는 전법의 범위를 `"around_target"`으로 넓히면 실제 발동 시 시전자와 인접 아군에 적용합니다. 첫 유효한 반환값을 적용하며, `nil`이면 다른 효과나 게임의 범위를 따릅니다.

- 한 번의 교전과 공격 전 예상 화면에서 여러 번 불립니다. 가볍게 쓰고, 기재 발동 화면은 띄우지 않습니다.
- `e.opponent` 는 교전 상대 부대입니다. 공격이면 맞는 쪽, 방어면 때리는 쪽입니다. `morale`, `soldiers`, `capacity` 와 무장 목록 `officers` 가 들어 있고, `officers[1]` 이 대장입니다(무장처럼 `strength` 같은 값을 읽을 수 있습니다). 공격 전 예상 화면처럼 상대가 없는 계산이면 `nil` 입니다. 상대 무력 73·81·90 세 경우를 게임에서 확인했습니다(2026-11-09).
- `e.terrain` 은 부대가 선 칸의 지형(1 가도 2 평지 3 황무지 4 초원 5 삼림 6 습지 7 산 8 강 9 호수 10 다리 11 도하구 12 암석), `e.troop` 은 병종(1~4 보병, 5~8 기병, 9~12 궁병, 13~16 함선)입니다. 게임 효과 185·159번이 쓰는 번호와 같습니다. `e.opponent` 에도 `terrain`, `troop` 이 있습니다.
- `e.tactic` 은 이번 교전의 전법 번호(게임 효과 157번의 1 강격 … 21 열화 … 40 상병), `e.tactic_kind` 는 그 계통(1 보병계 2 기병계 3 궁병계 4 함선계 5 군략계 6 보조계 7 둔갑계 8 병기계)입니다. 일반 공격이면 둘 다 0입니다. 열화(21번, 군략계)를 맞은 방어 계산을 게임에서 확인했습니다(2026-11-09).
- AI가 쓸 전법을 고를 때도 같은 계산이 불리므로, 돌려준 보정은 AI 판단에도 반영됩니다.
- `e.allies`, `e.enemies` 는 병력이 남은 아군(자신 포함)·적군 부대 수, `e.defending` 은 수비측인지입니다. 게임 효과 182(공격측)·183(수비측)번이 쓰는 편 구분과 같습니다. 저장 파일을 전투 중에 불러온 직후에도 셉니다. 아군 3 대 적군 6 전투를 게임에서 확인했습니다(2026-11-09).
- `e.weather` 는 날씨(0 맑음, 1 흐림, 2 비, 3 호우, 4 눈), `e.wind` 는 바람 세기(0 없음 ~ 3), `e.wind_direction` 은 풍향(0 북, 1 북동, 2 남동, 3 남, 4 남서, 5 북서, 바람이 없으면 255)입니다.

**주의: 효과는 기본으로 "모드 폴더 이름/효과 이름" 으로 저장됩니다.** 효과 이름을 바꾸면 이미 기재 칸에 넣어 둔 연결이 끊깁니다. 이름을 바꿀 수 있게 하려면 처음부터 `id = "내모드.부상병회복"` 처럼 고정하십시오.

### 규칙

- **범위 밖 값은 잘라 맞춥니다.** `me.strength = 300` 은 255로, `me.gold = -1` 은 0으로 들어갑니다. 넘쳐서 0부터 다시 돌지 않습니다. C# 의 `officer.Strength += 10` 도 같습니다.
- **없는 값이나 정수가 아닌 값은 오류입니다.** `me.nope` 은 `nil` 이 아니라 오류이고, `me.gold = 1.5` 도 오류입니다. 오류 문구에는 `main.lua:(줄,칸)` 이 붙습니다.
- **콜백 안의 오류는 `lua.log` 에 남고 게임은 계속 돕니다.** `main.lua` 를 처음 돌릴 때 난 오류는 모드 적재를 실패시킵니다.
- **세이브를 불러오면 전에 받아 둔 무장·도시는 쓸 수 없습니다.** 전역 변수에 담아 두었다면 다시 얻으십시오.
- **파일·모듈에는 닿지 않습니다.** 열려 있는 것은 기본 함수, `string`, `table`, `math`, `bit32`, `coroutine` 뿐입니다. `io`, `os`, `require`, `debug`, `load`, `loadfile`, `dofile` 은 없습니다.
- 매 프레임 불리는 함수는 없습니다. 사건이 올 때만 돌므로 평소 CPU를 쓰지 않습니다.
- `main.lua` 를 고치면 게임을 다시 켜야 합니다. 단, 설정의 "모드" 탭에서 **개발 모드**를 켜 두면 `.lua` 파일을 저장했을 때 다음 사건(월 변경, 전투 턴, 메뉴 등)에 그 모드를 다시 불러옵니다(게임에서 확인). 다시 불러오기에 실패하면 이유가 `lua.log` 에 남고, 다음 저장 때까지 다시 시도하지 않습니다. 개발 모드 설정은 `scripts\developer_mode` 파일로 남아 다음 실행에도 유지됩니다.

### 확인 상태

메뉴, 무장 값, 게임 적재는 게임에서 확인했습니다. 도시 값, 사건, 오류 처리, 막힌 라이브러리는 MoonSharp 위의 모의 시험(`tests\scripting\LuaChecks.cs`)으로 확인했습니다. 전투 효과와, MoonSharp로 옮긴(2026-11-08) 뒤의 게임 적재는 게임 안에서 아직 확인하지 않았습니다.

## 2. C# 모드

### 폴더

```text
<게임 폴더>\scripts\mods\my.hello\
  mod.json
  My.Hello.dll        ← 빌드 결과
  assets\             ← 선택. 모드가 읽는 자료
```

`mod.json` 은 Lua와 같고 `entry` 를 내 DLL, `type` 을 내 클래스의 전체 이름(예 `"My.Hello.HelloMod"`)으로 씁니다.

### 프로젝트 파일

```xml
<Project Sdk="Microsoft.NET.Sdk">
  <PropertyGroup>
    <TargetFramework>net10.0</TargetFramework>
    <Nullable>enable</Nullable>
    <ImplicitUsings>enable</ImplicitUsings>
    <AllowUnsafeBlocks>true</AllowUnsafeBlocks>
  </PropertyGroup>
  <ItemGroup>
    <!-- 게임 폴더의 scripts\S8.Scripting.dll. 매니저가 자기 것을 넘겨주므로 복사하지 않아도 됩니다 -->
    <Reference Include="S8.Scripting">
      <HintPath>$(GameDir)\scripts\S8.Scripting.dll</HintPath>
      <Private>false</Private>
    </Reference>
  </ItemGroup>
</Project>
```

저장소 안에서는 `ProjectReference` 로 `S8.Scripting.csproj` 를 겁니다(`S8.ManagerMod.csproj` 참고). VS Code 확장(`tools\vscode-s8-mod`)이 이 뼈대를 만들어 줍니다.

### 첫 연의전을 설치하기

저장소 루트에서 .NET 10 SDK로 다음 명령을 실행합니다.

```powershell
dotnet build samples/chronicle-script/ChronicleSample.csproj -c Release
```

빌드 결과인 `samples/chronicle-script/bin/Release/net10.0/`에서 `ChronicleSample.dll`과 `mod.json`을 게임의 `scripts/mods/sample.courtyard/`로 복사합니다. 매니저의 `scripts/chronicle-backdrop.g1t`는 선택지·결과창의 기본 배경입니다.

게임에서 예제 모드를 켠 뒤 세이브를 불러와 **연의전 → 교류 → 서재 방문 → 문관의 보고**를 엽니다. 별도 모드로 배포할 때는 매니페스트의 모드 ID, 각본 ID, 함께 사용하는 다른 연의전과 겹치지 않는 슬롯을 정합니다. 예제 파일과 결과창을 덧붙이는 방법은 [연의전 작성 안내](Chronicle_Authoring.md)에 있습니다.

### 게임 값 바꾸기

```csharp
using S8.Scripting;

namespace My.Gold;

public sealed class GoldMod : ScriptMod
{
    protected override void OnLoad()
    {
        AddMenu(MenuSurface.InGameEdit, "금 지급", () => World.PlayerOfficer.Gold += 1000);

        World.MonthChanged += month => { /* month.Current.Year, month.Current.Month */ };
    }
}
```

- `World.PlayerOfficer`, `World.Officer(번호)`, `World.City(번호)` 는 번호와 세션만 든 값입니다. `Gold`, `Intelligence`, `Grain` 같은 속성으로 읽고 씁니다. 세이브를 불러온 뒤 옛 값을 쓰면 `EngineCallException`(`StaleSession`)이 납니다. 읽기 전용 값(`TechnologyLimit`)은 설정자가 없습니다.
- 속성 설정은 게임이 실제로 적용한 값을 돌려주지 않습니다. 상한에 걸렸는지 알아야 하면 다시 읽거나 컴포넌트의 `Set`·`Add`(적용값 반환)를 쓰십시오. 훈련·기재 칸도 컴포넌트로 다룹니다(`docs\design\Script_Entity_Data_API.md`).
- **기재 효과는 C#으로 만들 수 없습니다.** 효과는 Lua 모드의 `effect "이름" { ... }` 로만 정의합니다(1장 "기재 효과").

### 창 띄우기

```csharp
public sealed class HelloMod : ScriptMod
{
    private UiScene? scene;

    protected override void OnLoad() =>
        AddMenu(MenuSurface.TitleEdit, "인사", Open);

    private void Open()
    {
        scene = new UiScene();
        scene.Create("Hello").Show(DialogKind.Message, "인사 모드", [new UiRow(0, "확인", "안녕하세요.")]);
    }

    protected override void OnUiClosed()   // 게임 창이 모두 닫힘
    {
        scene?.Dispose();
        scene = null;
    }
}
```

창은 `UiScene` 이 만들고, 게임 창이 모두 닫힐 때(`OnUiClosed`) 모드가 정리합니다.

## 3. mod.json

| 항목 | 뜻 |
|---|---|
| `id` | 모드 식별자. 켜기·끄기, 의존·충돌 선언이 이 값을 씁니다 |
| `name` | 환경설정 → 모드 탭에 보이는 이름 |
| `author` | 선택. 작성자. 환경설정 → 모드 탭의 설명에 보입니다 |
| `version` | `x.y.z`. 같은 `id` 가 여럿이면 높은 판, 같으면 JIT 판이 적용됩니다 |
| `apiVersion` | 새 모드의 요구 규약은 **23**입니다. 규약 22용 모드는 23으로 고쳐 새 SDK로 다시 빌드합니다. 규약 21에서는 계절 배경 0.4.1, 출진 편성 미리보기 0.1.0, 기재 3슬롯 0.1.0의 기존 설치본을 지원합니다. |
| `runtime` | `jit`, `aot` 또는 `native`(7절) |
| `entry` | 모드 DLL 파일 이름 |
| `type` | `ScriptMod` 를 상속한 클래스의 전체 이름(JIT만) |
| `gameBuild` | 선택. 게임 실행 파일 빌드 값, 16진수 문자열(예 `"69A67ED1"`). 다르면 건너뜁니다 |
| `dependencies` | 선택. `{"다른 모드 id": "최소 판"}`. 필요한 모드가 먼저 불립니다 |
| `conflicts` | 선택. 같이 켤 수 없는 모드 `id` 배열. `mods.json` 순서가 앞선 쪽만 적용됩니다 |
| `gameFiles` | 선택. 모드가 켜져 있는 동안 바꿀 게임 자료 파일. 아래 참고 |
| `backgroundCount` | 선택. `gameFiles` 가 들어가 있을 때 게임이 받아들일 장면 배경 수(게임 기본 65, 65~255) |

**`gameFiles`** — 그림 꾸러미처럼 게임 자료 파일을 바꾸는 모드용입니다. 게임이 켜질 때, 게임이 자료를 열기 전에 매니저가 맞춥니다. 모드를 켜거나 끈 것은 **다음 게임 시작**부터 적용됩니다.

```json
"gameFiles": [
  { "target": "0002/0x98561b5c.fdata", "append": "files/seasons.bin", "size": 74431859 },
  { "target": "0002/root.rdb", "replace": "files/root.rdb", "md5": "d44821c5fa436ac5a0910cec0b7fed66" }
]
```

- `append`: 대상 파일 크기가 `size`(게임 원본 크기)일 때 모드 파일을 끝에 붙입니다. 끄면 `size` 로 잘라 되돌립니다.
- `records`: 게임 색인(`root.rdb`)이나 목록 파일(`PDRK` 로 시작하는 `.fdata`)에 모드 파일의 항목을 **키 순서 자리에 끼워 넣습니다.** 지금 게임 파일이 어떤 상태든(다른 모드가 먼저 얹었어도) 같은 키가 없으면 들어갑니다. 같은 키가 다른 내용으로 있으면 그 모드는 건너뜁니다. 목록 파일에는 `"index": "0002/root.rdb"` 를 함께 적습니다. 목록이 다시 쓰이면(압축을 풀어 씁니다) 색인 안의 그 목록 항목도 맞춰 고칩니다. 끄면 그 항목만 뺍니다. 항목 파일은 `IDRK0000`·`IDOK0000` 항목을 그대로 이어 붙인 것입니다.
- `messages`: 글 파일(`0001_PK_KR/GameMsg.bin` 같은 zp1 글 묶음)의 **지정한 칸만** 씁니다. 모드 파일은 `{"그룹 번호": {"칸 번호": "글"}}` JSON 이고, 글은 색 없는 칸으로 들어갑니다. 칸 번호가 그룹의 칸 수와 같으면 끝에 붙입니다(더 크면 그 모드는 건너뜀). 끄면 **아직 이 모드의 글이 남아 있는 칸만** 원래 글로 되돌리고, 그 사이 다른 도구가 바꾼 칸은 그대로 둡니다. 여러 모드가 한 글 파일을 함께 쓸 수 있습니다. 다시 쓴 파일은 매니저의 압축기(고정 허프만)로 묶여 원본보다 조금 큽니다(`GameMsg.bin` 1.7MB → 약 2.2MB). 게임은 압축하지 않은 zlib 블록을 읽지 못하고 튕깁니다.
- `replace`: 대상 파일 MD5 가 `md5`(게임 원본)일 때 원본을 `scripts\game_files_backup\` 에 두고 모드 파일로 바꿉니다. 끄면 원본을 되돌립니다. 색인은 `records` 를 쓰십시오.
- 대상이 게임 원본도 아니고 이 모드가 넣은 상태도 아니면(게임 갱신, 다른 도구) 그 모드의 파일은 **하나도** 바꾸지 않고 `scripts\mod_manager.log` 에 남깁니다. 한 파일을 두 모드가 바꿀 수는 없습니다.
- 지금 상태는 `scripts\game_files.json` 에 적힙니다. 모드 폴더를 지워도 다음 시작 때 되돌립니다. 스팀 무결성 검사로 원본이 돌아오면 다음 시작 때 다시 넣습니다.

새 모드는 게임이 다음에 모드를 훑을 때 `scripts\mods.json` 끝에 켜진 상태로 덧붙습니다.

## 4. 모드의 수명 (C#)

| 시점 | 불리는 곳 | 할 일 |
|---|---|---|
| 처음 불릴 때 | `OnLoad()` | 메뉴·창 행·환경설정 탭·사건·효과 등록, 자산 읽기. 등록은 불러오기 사건(`Open`·`Configure`) 안에서만 되고 `OnLoad` 가 그 안에서 돕니다. 탭을 새로 그리려면 `OnEvent` 의 `Configure` 에서 다시 등록합니다 |
| 메뉴·행을 누름 | 등록한 콜백 | 대화창 열기, 값 바꾸기 |
| 대화창 사건 | `DialogComponent` 의 콜백 | 선택·클릭·닫힘·입력 완료 |
| 게임 창이 모두 닫힘 | `OnUiClosed()` | 열 때 만든 `UiScene` 정리 |
| 전투 사건 | 묶인 전투 효과, 그다음 `OnEvent` | |
| 그 밖의 사건 | `OnEvent(kind, owner, value)` | 앞 단계가 가져가지 않은 사건만 옵니다 |
| 모드 관리에서 꺼짐 | `OnDisabled()` 다음 `OnUnload()` | 게임에 바꿔 둔 것을 되돌리기 |
| 교체·종료 | `OnUnload()` | 자원 정리 |

사건은 아래 차례로 배분되고, **앞 단계가 가져가면 `OnEvent` 까지 오지 않습니다.**

| 차례 | 받는 곳 | 가져가는 사건 |
|---|---|---|
| 0 | `World` 세션 갱신(모든 사건 직전) | 없음. 바뀐 것이 있으면 `SessionStarted`·`SessionEnded`·`SceneEntered`·`SceneExited`·`ProtagonistChanged` 를 올립니다 |
| 1 | 무장·도시 처리기와 `World` 이벤트 | `MonthChanged`, `CouncilEntered`, `DomesticActivityCompleted`, `TalkCompleted`. 세계 사건 실행기로도 갑니다 |
| 2 | `GameSetup.Handle` | 설정 클래스가 `true` 를 돌린 사건 |
| 3 | `World.Events` | `CouncilRoomReady`, 대기 중인 후속 화면이 있을 때의 `Resume` |
| 4 | `ScriptMod` 자체 | `OptionChanged`, `MenuClick`·`WindowClick`·`WindowClosing`, `Closed`. 전투 턴 사건은 효과를 돌린 뒤 `OnEvent` 로, `BattleSessionEnded` 는 전투를 정리한 뒤 `OnEvent` 와 세계 사건으로 |
| 5 | 대화창을 만든 `UiScene` | 그 대화창의 `Select`·`Click`·`Closing`·`Resume`·`TextInput`·`NumberInput`·`TreeClick`·`TabChanged` |
| 6 | `OnEvent` | 남은 모든 사건 |

그 밖의 수명 지점:

- `Component.OnEnable` / `OnDisable`: 컴포넌트를 붙일 때, 떼거나 객체를 버릴 때.
- `GameSetup.Configure`: 모드 어셈블리의 이 형식을 반사로 찾아 `OnLoad` 다음에 한 번(`Order` 순). `Dispose` 는 모드가 내려갈 때.
- `WorldSetup.Configure`: 같은 방식으로 찾되 **게임 세션이 시작될 때마다** 새로 만들어 부릅니다. `Dispose` 는 세션이 끝날 때.

알아 둘 규칙:

- **모든 콜백은 게임 스레드에서 동기로 돕니다.** 오래 걸리면 화면이 멈춥니다. 매 프레임 갱신, 세이브 저장·불러오기 직전 알림, 게임 종료 알림은 없습니다.
- 세션 시작·끝은 게임이 바로 알려 주지 않습니다. **다음 사건이 왔을 때** 세션 값을 다시 읽고 바뀐 것을 알아챕니다.
- 입력 완료·닫힘 콜백 안에서는 새 창을 열거나 닫을 수 없습니다. 후속 화면은 `Resumed` 콜백에서 엽니다.
- **켜고 끄기는 재시작 없이 바로 적용됩니다.** 꺼지면 `OnDisabled` 에서 게임을 되돌려야 합니다(예: `S8.GameScripts\ModApplication.cs` 는 기재 목록과 보주 강제 적용을 비웁니다). 다시 켜지면 새 인스턴스로 `OnLoad` 부터 시작합니다.
- 저장하지 않은 편집이 있으면 `CanReload` 를 `false` 로 돌려 실행 중 교체를 미룹니다.

## 5. 개발 중 바로 고쳐 보기 (C# JIT)

**1 → 소스 폴더 방식(권장).** 모드 폴더에 `source\` 를 두고 `.cs` 파일을 넣으면 매니저가 직접 컴파일합니다. 메서드 본문만 고치면 **다음 사건 때 실행 중인 코드에 반영**됩니다. 멤버 추가·삭제나 서명 변경은 다음에 메뉴를 열 때 모듈 전체를 바꿉니다. 컴파일이 안 되면 기존 코드를 그대로 둡니다. 이 방식은 .NET 기본 어셈블리와 `S8.Scripting` 만 참조하므로 NuGet 꾸러미를 쓸 수 없습니다.

**2 → DLL 교체 방식.** `source\` 가 없으면 DLL이나 `mod.json` 의 수정 시각을 보고, 다음에 메뉴를 열 때 모듈을 바꿉니다. 빌드 결과의 `deps.json` 과 의존 DLL을 같이 두면 NuGet 꾸러미도 불립니다.

두 방식 모두 `S8.Scripting.dll` 이나 매니저 자체가 바뀌면 게임을 다시 켜야 합니다. 진단 출력(`[S8 live] ...`)은 디버그 출력 창(DebugView 등)에 남습니다.

## 6. 배포판 (C# AOT)

AOT 판은 .NET 런타임 없이 네이티브 DLL로 불립니다. JIT 판과 함께 둘 수 있고, 판이 같으면 JIT 쪽이 이깁니다.

- `mod.json`: `"runtime": "aot"`, `type` 없음.
- 내보낼 함수 셋. `S8.GameScripts\AotExports.cs` 를 본뜨면 됩니다.
  ```csharp
  [UnmanagedCallersOnly(EntryPoint = "S8ModLoad")]     → AotModHost<내모드>.Load
  [UnmanagedCallersOnly(EntryPoint = "S8ModDispatch")] → AotModHost<내모드>.Dispatch
  [UnmanagedCallersOnly(EntryPoint = "S8ModUnload")]   → AotModHost<내모드>.Unload
  ```
- **`S8ModUnload` 가 없으면 실행 중에 끌 수 없습니다.** 모드 관리에서 꺼도 "다음 실행부터 빠집니다"로 표시됩니다.
- 빌드: `dotnet publish <프로젝트> -c Release -r win-x64 -p:PublishAot=true -o <게임>\scripts\mods\<폴더>`
- 반사로 찾는 형식은 잘라 내기에서 지워질 수 있습니다. `GameSetup`·`WorldSetup` 을 쓰면 `TrimmerRootAssembly` 로 붙잡아 두십시오(`S8.GameScripts.csproj` 참고).

## 7. 네이티브 DLL 모드

모드 매니저 규약을 쓰지 않는 일반 DLL(C·C++ 등)을, 게임 폴더의 DLL 이름을 빌리지 않고 넣는 방식입니다. .NET 이 없어도 불립니다.

```json
{ "id": "s8r.usertab", "name": "8리 유저 시나리오", "version": "3.5.0", "runtime": "native", "entry": "s8r_usertab.dll" }
```

- 게임(`SAN8RPK.exe`)이 켜질 때 매니저의 네이티브 로더(`xinput1_4.dll`)가 자기 스레드에서 `LoadLibraryExW` 로 부릅니다. 게임 코드가 풀리기 전일 수 있으므로 **DLL 이 스스로 고칠 자리의 원래 바이트가 보일 때까지 기다려야 합니다.** 매니저가 게임 판을 거부해도 네이티브 모드는 불립니다.
- `DllMain` 에서 오래 걸리는 일을 하지 말고 스레드를 띄우십시오. 내보낼 함수는 필요 없습니다.
- 켜짐·꺼짐(`mods.json`), `dependencies`, `conflicts` 를 따릅니다. `apiVersion`·`gameBuild` 는 보지 않습니다.
- 실행 중에는 내릴 수 없습니다. **켜고 끄면 다음 게임 시작부터** 적용됩니다. 사건은 받지 않습니다.
- 결과는 `scripts\mod_manager.log` 의 `[네이티브]` 줄에 남습니다.
- Lua 모드는 AOT 판이 없습니다.

## 7. C#으로 할 수 있는 것

"확인"은 게임에서 동작을 본 것, "시험판"은 도구에 있지만 0.0.1 배포판에서 빼 둔 기능입니다.

### 게임 화면

| 기능 | 도구 | 상태 |
|---|---|---|
| 메뉴 항목 | `AddMenu(MenuSurface.TitleEdit / InGameEdit / Function / Palace, 이름, 콜백)` | 시작 화면·게임 안 편집 메뉴 확인 |
| 게임 창에 행 추가 | `AddWindowRow(칸, 이름, 단추, 클릭, 닫힘)`. 닫힘은 결정/취소 여부를 받음. 칸은 4~9를 모든 모드가 함께 쓰고 같은 칸이면 나중 등록이 덮음(기재·보주 편집 4, 풍운 5) | 주인공 편집의 보주 행 확인 |
| 게임 창 숫자 패드 | 클릭 처리 안에서 `EditWindowNumber(창, 처음 값, 완료)`. 우호의 증표처럼 편집 창 위에 숫자 패드를 띄우고 (결정 여부, 값)을 돌려줌. 0~65535 | 풍운 명성 조정 확인 |
| 대화창 | `UiScene.Create(...).Show(DialogKind, 제목, 행들, ...)`. 목록·양식·글·알림·다중 선택·보주 나무·도시 지도 | 목록·양식·다중 선택·보주 나무 확인 |
| 양식 탭, 행 끄기, 행 그림 | `Show(..., tabs:)`, `UiRow.Enabled`, `ApplyRowSprite`, `SetRowBadge` | 기재 편집에서 사용 |
| 글자·숫자 입력 | `EditText(초기값, 최대 글자, 여러 줄)`, `EditNumber(초기, 최소, 최대)` | 확인. 자동 한글 입력은 화면에 반영되지 않음 |
| 환경설정 탭 | `SetOptionsTab(이름, OptionRow 목록, 바뀜 콜백)`. 모드당 하나, 줄 1~64개, 줄마다 선택지 1~16개 | 확인(모드 관리 탭) |
| 모드 목록 읽기·켜고 끄기 | `ModCatalog.Read()`, `ModCatalog.SetEnabled(id, 켬)` | 확인 |

### 게임 자료

| 기능 | 도구 | 상태 |
|---|---|---|
| 기재 이름·설명·효과·음성·등급 | `TraitCatalog.Publish(TraitDefinition?[])`. 빈 칸은 게임 원래 값 | 확인 |
| 기재 레코드 읽기 | `PersonalityComponent` | 확인 |
| 보주 개방·강제 적용 | `JewelComponent`, `PlayerJewelsComponent`, `JewelComponent.RestoreForced` | 확인 |
| 무장 능력치·금·행동력·명성, 도시 값 | `Officer`·`City` 값(`World.PlayerOfficer`, `World.Officer`, `World.City`) | 금·능력치는 Lua 예제로 게임 확인, 나머지는 모의 시험 |
| 훈련·기재 칸 | `OfficerTrainingComponent`, `OfficerTraitsComponent` | 도구에 있음. 동작 보증 안 함 |
| 소속(무장·도시) | `OfficerAffiliationComponent`, `CityAffiliationComponent` | 위와 같음 |
| 세계·장면·주인공 | `World`(`GameWorld`) | 위와 같음 |
| 세이브에 모드 자료 붙이기 | `World.SaveData` | 위와 같음 |

### 사건

| 사건 | 상태 |
|---|---|
| 전투 턴 시작 / 부대 행동 끝 / 전체 행동 끝 / 전투 끝 | 시험판. 전체 행동 끝에서 병력 회복과 기재 발동 연출 확인 |
| 내정 완료(개간·상업·성문 보수·치안·기술, 플레이어 무장만), 대화 완료, 월 변경, 평정 진입 | 시험판. 내정 완료 다섯 종류는 2026-11-07 실측 |
| 스크립트 세계 사건(`WorldEvent`, `EventConditions`, `EventEffects`) | 시험판 |
| 출진 요청, 평정 전략(`MarchRequest`, `CouncilStrategyComponent`) | 시험판 |

사건은 `World.MonthChanged += ...` 처럼 람다로 받는 것이 기본입니다. 처리기 인터페이스(`IMonthChangedHandler`, `IBattleTurnEndEffect` 등)는 무장·도시마다 상태를 오래 붙여 둘 때 씁니다. 시험판 예시는 `S8.GameScripts` 의 `S8_EXPERIMENTAL` 구역과 `docs\design\` 에 있습니다.

### 그 밖에

- **메모리 읽기·쓰기**: `MemoryAccess.Read/Write`, `MemoryComponent`. 세션이 맞는 주소만, 한 번에 64KiB까지, 실행 코드 쪽 쓰기는 거부합니다.
- **게임 코드 패치**: `CodePatchSet(CodePatchGroup[])` 의 `Apply()` / `Remove()`, 낮은 단계는 `GameCode.Read/Write/AllocateNear`. 묶음마다 확인 바이트(`Guards`, `PointerGuards`)와 패치(`Bytes`·`Jump`·`Call`·`Pointer`), 필요하면 게임 모듈 근처 코드 공간(`Pieces`·`Copies`·`Relocations`)을 적습니다. 확인 바이트와 원본 바이트가 모두 맞을 때만 한꺼번에 쓰고, `Remove()` 는 아직 자기 바이트인 자리만 원본으로 되돌립니다. 위의 메모리 쓰기 제한을 거치지 않고 모드 프로세스 안에서 바로 쓰므로, 주소가 틀리면 게임이 멈춥니다. 예: `S8.TraitSlots`(기재 3칸, SAM8RPKER님 CT 99000), 게임에서 확인했습니다.
- **모드 파일**: `Context.ModDirectory` 에 쓰고 `Context.AssetDirectory`(`assets\`)에서 읽습니다. `Context.GameDirectory` 는 읽기만 합니다.

## 8. 할 수 없는 것

- **게임 함수를 직접 부를 수 없습니다.** 주소나 가상 함수 호출은 모두 네이티브 DLL 안에 있습니다. 새 기능이 필요하면 네이티브 쪽에 연산을 추가하고 `apiVersion` 을 올려야 합니다.
- **임의 스레드나 콜백 밖에서 게임을 만질 수 없습니다.** 콜백 밖이면 `InvalidOperationException`, 지난 세션의 값을 쓰면 `EngineCallException`(`StaleSession` 등)이 납니다.
- **환경설정 탭은 시작 화면에서만 보입니다.**
- **다른 모드의 사건을 가로챌 수 없습니다.** 탭·메뉴 사건은 등록한 모드에게만 갑니다.
- **게임 빌드가 다르면 아무것도 붙지 않습니다.** 매니저가 실행 파일과 코드 바이트를 검사해 맞지 않으면 기능을 모두 끕니다.

## 9. 알려진 제약

- 옵션 탭 글꼴에는 가운뎃점이 없습니다. `·` 는 점 두 개로, `・` 와 `U+E060` 은 빈칸으로 나옵니다.
- 같은 `id` 의 JIT 판과 AOT 판은 모드 탭에 두 줄로 보이지만 켜기·끄기를 함께 씁니다. 한 줄을 바꾸면 다른 줄은 탭을 다시 열어야 새 값이 보입니다.
- 모드를 건너뛴 이유는 모드 탭 설명 칸과 디버그 출력에 나옵니다. 게임의 자료 파일 적용 오류와 후킹 실패는 `scripts\mod_manager.log`에서도 확인할 수 있습니다.
- 두 모드가 같은 기재에 전투 효과를 묶으면 둘 다 발동합니다.

## 10. 참고할 코드

| 보고 싶은 것 | 파일 |
|---|---|
| Lua 예제 모드 | `samples\lua-effect\main.lua` |
| Lua 연결 층 | `src\scripting\managed\S8.LuaHost\LuaMod.cs`, `Prelude.cs` |
| 가장 작은 C# 모드(환경설정 탭, 모드 목록) | `src\scripting\managed\S8.ManagerMod\ManagerMod.cs` |
| 메뉴·창 행·끄기 처리, 전투 효과 등록 | `src\scripting\managed\S8.GameScripts\ModApplication.cs` |
| 목록·양식·입력 대화창 | `src\scripting\managed\S8.GameScripts\TraitEditor.cs` |
| 보주 나무·다중 선택 | `src\scripting\managed\S8.GameScripts\JewelEditor.cs` |
| 기반 클래스와 사건 배분 | `src\scripting\managed\S8.Scripting\ScriptMod.cs` |
| 무장·도시 값, 전투 효과 실행 | `src\scripting\managed\S8.Scripting\Handles.cs`, `BattleEffects.cs` |
| 사건 번호 전체 | `src\scripting\managed\S8.Scripting\Native.cs` 의 `ScriptEvent` |
| 시험 묶음(가짜 엔진으로 모드 돌리기) | `tests\scripting\Program.cs`, `LuaChecks.cs`, `OptionsChecks.cs` |
