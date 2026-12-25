# [삼국지8 리메이크] 모드 매니저 Lua API 사전

> 모드 매니저 API 23 기준 · 2026-11-28 판 번호 갱신(Lua 호출은 22와 같음) · 작성: 여름의 미사곡

Lua 모드에서 쓸 수 있는 **모든 이름**을 한곳에 모은 사전입니다. 여기 없는 이름은 존재하지 않습니다. 쓰면 `lua.log` 에 "없는 값" 오류가 납니다.

- 처음이라면 먼저 **「Lua로 나만의 기재 효과 만들기」** 글을 보세요. 설치와 흐름은 그 글에 있습니다.
- AI에게 코드를 부탁할 때는 **이 사전을 함께 붙여 넣고** "이 사전에 있는 이름만 써 줘" 라고 하세요.

---

## 목차

1. 전역 이름
2. 무장 값
3. 도시 값
4. 메뉴 `menu`
5. 사건 `events`
6. 기재 효과 `effect`
7. 전투 턴 효과 (`turn_start`, `unit_action_end`, `turn_end`)
8. 전투 판정 효과 (`battle_stat` 과 `tactic_*`)
9. 내정 효과 (`month_changed`, `city_income`, `scheme`, `inspection_cost`)
10. 번호표 (지형·병종·전법 계통·날씨·풍향)
11. 공통 규칙과 오류
12. 풍운 모드 값 `mod_p`
13. 세이브에 값 남기기 `save`

---

## 1. 전역 이름

| 이름 | 꼴 | 뜻 |
|---|---|---|
| `game.player` | 무장 | 플레이어가 지금 조작하는 무장 |
| `game.officer(번호)` | 함수 → 무장 | 번호로 무장 얻기. 없는 번호면 오류 |
| `game.city(번호)` | 함수 → 도시 | 번호로 도시 얻기. 없는 번호면 오류 |
| `game.date` | 표 또는 `nil` | 지금 날짜 `year`, `month`. 세이브를 불러오기 전에는 `nil` (1.2.62부터) |
| `game.officers()` | 함수 → 목록 | 지금 활동하는 무장 모두. 죽거나 아직 나오지 않은 무장, 도시가 없는 무장은 빠짐 (1.2.62부터) |
| `game.cities()` | 함수 → 목록 | 모든 도시. 풍운이 더한 도시도 들어감 (1.2.62부터) |
| `game.inspection_cost(무장번호, 견문번호)` | 함수 → 정수 | 그 무장의 견문 행동력(보정 반영) |
| `game.district_sentiment(도시번호, 시설번호)` | 함수 → 정수 | 시설 민심 읽기. 시설 1–10, 민심 0–100 |
| `game.district_sentiment(도시번호, 시설번호, 값)` | 함수 | 시설 민심 바꾸기 |
| `menu.add(위치, 이름, 함수)` | 함수 | 메뉴 항목 추가 (4절) |
| `events.on(사건, 함수)` | 함수 | 사건 받기 (5절) |
| `effect "이름" { ... }` | 정의 | 기재 효과 정의 (6절) |
| `battle.units()` | 함수 → 목록 | 전투의 모든 부대. **전투 효과가 도는 동안에만** (7절) |
| `mod_p.wind(항목, 번호1, 번호2)` | 함수 → 숫자 | 풍운 모드의 값 읽기 (12절) |
| `save.get(이름, 기본값)`, `save.set(이름, 값)` | 함수 | 세이브에 값 남기기 (13절) (1.2.62부터) |
| `log(글)` | 함수 | 모드 폴더 `lua.log` 에 시각과 함께 한 줄 |

쓸 수 있는 Lua 라이브러리: 기본 함수, `string`, `table`, `math`, `bit32`, `coroutine`.
막힌 것: `io`, `os`, `require`, `debug`, `load`, `loadfile`, `dofile`.

---

## 2. 무장 값

`game.player`, `game.officer(n)`, 효과 함수의 `officer` 등으로 얻은 무장에 씁니다.

| 이름 | 뜻 | 쓰기 |
|---|---|---|
| `id` | 무장 번호 | 읽기만 |
| `city_id`, `force_id` | 소속 도시·세력 번호. 없으면 0 (1.2.62부터) | 읽기만 |
| `leadership` | 통솔 | ○ |
| `strength` | 무력 | ○ |
| `intelligence` | 지력 | ○ |
| `politics` | 정치 | ○ |
| `charm` | 매력 | ○ |
| `gold` | 소지금 | ○ |
| `action_points` | 행동력 | ○ |
| `civil_fame` | 문명(文名) | ○ |
| `martial_fame` | 무명(武名) | ○ |
| `infamy` | 악명 | ○ |
| `name` | 무장 이름 (1.2.62부터) | 읽기만 |
| `female` | 여성이면 `true`, 남성이면 `false` (1.2.62부터) | 읽기만 |
| `loyalty` | 충성 0–100. 군주와 재야는 0 (1.2.62부터) | 읽기만 |
| `strategy_points` | 전략P 0–15 (1.2.62부터) | ○ |

```lua
local me = game.player
me.gold = me.gold + 1000
```

다른 무장과의 관계는 함수로 읽습니다. 점이 아니라 **쌍점(`:`)** 으로 부릅니다. (1.2.62부터)

| 함수 | 뜻 |
|---|---|
| `me:intimacy(무장)` | 상대에 대한 친밀 −30–100 |
| `me:set_intimacy(무장, 값)` | 친밀 바꾸기. 범위를 넘으면 잘림 |
| `me:relation(무장)` | `"none"` 없음, `"sworn"` 의형제, `"spouse"` 배우자, `"enemy"` 원수. 읽기만 |

두 무장이 같은지는 `a.id == b.id` 로 비교하세요.

---

## 3. 도시 값

`game.city(n)`, 효과 함수의 `e.city` 로 얻은 도시에 씁니다.

| 이름 | 뜻 | 쓰기 |
|---|---|---|
| `id`, `name` | 도시 번호, 이름 | 읽기만 |
| `force_id` | 도시를 가진 세력 번호. 없으면 0 (1.2.62부터) | 읽기만 |
| `gold`, `grain`, `troops` | 금, 군량, 병사 | ○ |
| `development`, `commerce`, `defense` | 개발, 상업, 방어 | ○ |
| `technology` | 기술 | ○ |
| `revolt` | 반란 | ○ |
| `public_order` | 치안 (0–100) | ○ |
| `harvest` | 그해 풍작이면 1 (게임은 7월에 굴림) | ○ |
| `development_limit`, `commerce_limit`, `defense_limit`, `troop_limit` | 상한 | ○ |
| `technology_limit` | 기술 상한 | 읽기만 |
| `public_order_limit` | 치안 상한 (늘 100) | 읽기만 |
| `conscripts` | 병역인구 0–3,000,000 (1.2.62부터) | ○ |

1.2.62부터 쓸 수 있는 함수입니다. 무장과 같이 쌍점으로 부릅니다.

| 함수 | 뜻 |
|---|---|
| `city:adjacent()` | 길로 이어진 도시 목록 (여섯 곳까지) |
| `city:friendship(세력번호)` | 도시의 세력이 그 세력과 우호인 정도 0–100. 세력 번호는 1–51 |
| `city:allied(도시)` | 두 도시의 세력이 한편(같은 세력·동맹·연합)이면 `true` |

```lua
-- 우리 세력의 모든 도시에 금 100
menu.add("in_game_edit", "모든 도시에 금 100", function()
  local mine = game.player.force_id
  if mine == 0 then return end
  for _, city in ipairs(game.cities()) do
    if city.force_id == mine then city.gold = city.gold + 100 end
  end
end)
```

---

## 4. 메뉴 `menu.add(위치, 이름, 함수)`

| 위치 | 어디 |
|---|---|
| `"title_edit"` | 시작 화면의 편집 메뉴 |
| `"in_game_edit"` | 게임 안 편집 메뉴. 세이브를 불러온 뒤 오른쪽 위 톱니(기능) → 편집 |
| `"function"` | 기능 메뉴. 오른쪽 위 톱니를 누르면 나옴 |
| `"palace"` | 궁전 메뉴 |

```lua
menu.add("in_game_edit", "금 1000 받기", function()
  game.player.gold = game.player.gold + 1000
end)
```

---

## 5. 사건 `events.on(사건, 함수)`

| 사건 | 언제 | 함수가 받는 표 |
|---|---|---|
| `"month_changed"` | 달이 바뀐 뒤 | `year`, `month`, `previous_year`, `previous_month` |
| `"council_entered"` | 평정에 들어간 뒤 | `year`, `month` |
| `"background"` | 게임이 배경을 고를 때 | 아래 표 |

`"background"` 의 표:

| 값 | 뜻 |
|---|---|
| `scene` | `"talk"` 교류, `"scene"` 연의전·이벤트 장면, `"picture"` 그림 장면 |
| `original` | 게임이 고른 배경 번호 |
| `alternate` | 교류의 두 번째 배경 묶음(33·34·36)인가 |
| `month` | 달 |
| `background_count` | 쓸 수 있는 배경 수 |
| `player_city` | 주인공 소속 도시 (없으면 빠짐) |
| `officer` | 교류 상대 무장, 장면이면 주인공 |
| `role`, `rank`, `title` | 그 무장의 직책, 관직, 군주 관작(1 황제 2 왕). `rank`·`title` 은 없으면 빠짐 |

돌려주는 값: 배경 번호(1 이상 정수)를 돌려주면 그 배경을, `nil` 이면 원래 배경을 씁니다. `return 배경, 그림` 처럼 두 번째 값(1–255)으로 그림 번호도 줄 수 있습니다.

---

## 6. 기재 효과 `effect "이름" { ... }`

```lua
effect "효과 이름" {
  id = "s8.lua-effect.user.영문이름",   -- 고유 이름. 정하면 바꾸지 말 것
  description = "설명 {value} {param}",  -- 편집기에 보이는 설명
  -- 아래 함수 중 하나 이상
}
```

| 칸 | 꼴 | 뜻 |
|---|---|---|
| `id` | 글 | 생략하면 "모드 폴더 이름/효과 이름". 이름을 바꾸면 기재 연결이 끊기므로 **꼭 고정** |
| `description` | 글 | `{value}` 는 칸의 값, `{param}` 은 보조값으로 바뀜 |
| `turn_start` | 함수 | 7절 |
| `unit_action_end` | 함수 | 7절 |
| `turn_end` | 함수 | 7절 |
| `battle_stat` | 함수 | 8절 |
| `tactic_receive` | 함수 | 8절 |
| `tactic_uses` | 함수 | 8절 |
| `tactic_environment` | 함수 | 8절 |
| `tactic_area` | 함수 | 8절 |
| `month_changed` | 함수 | 9절 |
| `city_income` | 함수 | 9절 |
| `scheme` | 함수 | 9절 |
| `inspection_cost` | 함수 | 9절 |

함수가 아닌 값을 넣으면 `main.lua` 를 읽을 때 오류가 나고 모드가 켜지지 않습니다.

**함수마다 받는 값이 다릅니다.** 특히 **보조값 `e.param` 은 8절(전투 판정) 함수에만** 들어옵니다.

| 함수 | 받는 것 | `e.param` |
|---|---|---|
| 7절 전투 턴 | `(unit, value, e)` | 없음 |
| 8절 전투 판정 | `(officer, value, e)` | 있음 (칸에 넣었을 때) |
| 9절 내정 | `(officer, value, e)` | 없음 |

---

## 7. 전투 턴 효과

`turn_start`, `unit_action_end`, `turn_end` = `function(unit, value, e)`

| 함수 | 언제 |
|---|---|
| `turn_start` | 전투 턴이 시작될 때, 효과를 가진 무장의 부대마다 |
| `unit_action_end` | 부대 행동이 끝났을 때 |
| `turn_end` | 전체 행동이 끝났을 때 |

**돌려주는 값:** 글을 돌려주면 고유 기재일 때 그 부대의 대사로 뜹니다. 아무것도 안 돌려줘도 됩니다.

### `unit` (효과를 가진 부대, 읽기 전용)

| 이름 | 뜻 |
|---|---|
| `unit.id` | 부대 번호 |
| `unit.soldiers`, `unit.capacity` | 지금 병력, 최대 병력 |
| `unit.wounded` | 최대 병력 − 지금 병력. 전멸했으면 0 |
| `unit.morale` | 전의 |
| `unit.defending` | 수비측이면 `true` |
| `unit.x`, `unit.y` | 전장 칸의 열, 행 |
| `unit.destroyed` | 지난 전투 사건 뒤로 병력이 0이 된 적 부대 수. `unit_action_end` 에서는 이번 행동으로 격파한 수 |
| `unit:heal(양[, 상한])` | 병력 회복. 소수점 버림, 상한 적용, 실제 회복량을 돌려줌 |
| `unit:restore_soldiers(양)` | 병력 회복(정수, 상한 없음). 실제 회복량을 돌려줌 |
| `unit:add_morale(n)` | 전의를 n 만큼 바꿈(음수면 깎음). 게임 연출이 뜨고 실제 바뀐 양을 돌려줌 |

`unit.soldiers = 100` 처럼 직접 쓰면 오류입니다. `heal`, `add_morale` 을 쓰세요.

### `e` (효과 정보)

| 이름 | 뜻 |
|---|---|
| `e.id` | 효과를 발동한 기재 번호 |
| `e.value` | 칸의 값 (`value` 와 같음) |
| `e.unit` | `unit` 과 같음 |
| `e:show(글)` | 대사를 바로 띄움 (돌려주기 대신 쓸 수 있음) |

### `battle.units()` (전투 효과 안에서만)

전투의 모든 부대 목록. 각 부대:

| 이름 | 뜻 |
|---|---|
| `id`, `soldiers`, `capacity`, `morale`, `x`, `y`, `defending` | 위와 같음 |
| `ally` | 효과 부대와 같은 편이면 `true` |
| `self` | 효과 부대 자신이면 `true` |
| `distance` | 효과 부대로부터 육각 칸 거리 |
| `u:add_morale(n)` | 그 부대 전의 바꾸기. **쌍점(`:`)으로 부를 것** |

```lua
effect "격려" {
  id = "s8.lua-effect.user.cheer",
  description = "턴 시작 시 2칸 안 아군 전의 {value} 증가",
  turn_start = function(unit, value)
    for _, u in ipairs(battle.units()) do
      if u.ally and not u.self and u.distance <= 2 and u.soldiers > 0 then
        u:add_morale(value)
      end
    end
  end,
}
```

---

## 8. 전투 판정 효과

`battle_stat`, `tactic_receive`, `tactic_uses`, `tactic_environment`, `tactic_area` = `function(officer, value, e)`

전투 수치를 계산할 때마다 불립니다. 공격 전 예상 화면과 AI 판단에서도 **아주 자주** 불리므로 계산만 가볍게 하세요.

### 8-1. `e` 공통 값

| 이름 | 뜻 |
|---|---|
| `e.kind` | 무엇을 계산하는지 (8-2) |
| `e.amount` | 게임이 계산한 원래 값 |
| `e.id`, `e.value` | 기재 번호, 칸의 값 |
| `e.param` | 칸의 보조값. **넣지 않았으면 `nil`** → `(e.param or 기본값)` 꼴로 쓰세요 |
| `e.morale`, `e.soldiers`, `e.capacity` | 내 부대 전의, 병력, 최대 병력 |
| `e.terrain`, `e.troop` | 내 칸 지형, 내 병종 (10절) |
| `e.defending` | 내가 수비측인가 |
| `e.tactic`, `e.tactic_kind` | 전법 번호, 계통. 일반 공격이면 0 |
| `e.allies`, `e.enemies` | 살아 있는 아군(나 포함)·적군 부대 수 |
| `e.weather`, `e.wind`, `e.wind_direction` | 날씨, 바람 세기 0–3, 풍향 (10절) |
| `e.step_cost` | 평지 한 칸 이동 비용 |
| `e.executing` | 실제 실행 중이면 `true` (예상 화면이면 `false` 또는 없음) |
| `e.opponent` | 상대 부대. `tactic_receive` 에서는 이름이 **`e.caster`** (전법을 쓴 부대). 상대가 없는 계산이면 `nil` |

상대 부대(`e.opponent` / `e.caster`): `morale`, `soldiers`, `capacity`, `terrain`, `troop`, `defending`, `officers` (무장 목록, `officers[1]` 이 대장. `officers[1].strength` 처럼 능력치를 읽을 수 있음).

### 8-2. `e.kind` 전체 목록

| `e.kind` | 무엇 | 더 들어오는 값 | 돌려줄 것 |
|---|---|---|---|
| `"attack"` | 공격력 | | 더할 수 (음수면 깎음, 결과 최소 0) |
| `"defense"` | 방어력 | | 더할 수 |
| `"move"` | 이동 범위 (예산, 보통 60) | | 예산에 더할 수 |
| `"move_cost"` | 칸 이동 비용 | `e.destination_terrain` | 비용에 더할 수 |
| `"initiative"` | 선공치 (행동 순서) | | 더할 수 |
| `"nearby_attack"`, `"nearby_defense"` | 인접한 **다른** 부대의 공격·방어. `e.opponent` 가 보정받을 부대 | | 더할 수. 같은 편이 같은 기재를 여럿 가지면 절댓값이 가장 큰 하나만 |
| `"daily_recovery"` | 하루치 자연 회복 | | 회복할 병력 |
| `"burn_damage"` | 염상으로 잃을 병력 | | 더할 수, `false` 면 막음 |
| `"burn_morale"` | 염상으로 잃을 전의 | | 더할 수, `false` 면 막음 |
| `"tactic_hit"` | 전법이 불붙을 수 있는 칸에 명중 | | `"ignite"` 면 불 붙임 |
| `"tactic_range"` | 전법 최대 사거리 | | 더할 칸 수 |
| `"tactic_immunity"` | 상대 기재가 내 전법을 무효화 | | `true` 면 무효 판정 넘김 |
| `"tactic_equipment"` | 편성 안 된 병기 전법 | | `true` 면 1회로 목록에 추가 |
| `"tactic_grant"` | 목록에 없는 일반 전법 | | 양수면 그 횟수로 추가 |
| `"tactic_siege_unit_power"` | 병기 전법의 부대 대상 위력 | | 더할 수 |
| `"tactic_deployment"` | 병종·함선·배치 제한에 막힘 | `e.condition` (3 병종, 4 함선 종류, 6 육상·수상) | `true` 면 제한 건너뜀 |
| `"tactic_self_target"` | 아군 대상 전법 최소 사거리 | | `true` 면 0 (자신에게 사용) |
| `"tactic_extinguish"` | 상태이상 해제 범위의 아군 칸 | | `true` 면 불과 염상을 끔 |
| `"tactic_receive"` | 받는 전법 (`tactic_receive` 함수로 옴) | `e.caster` | `false` 면 받지 않음 |
| `"tactic_uses"` | 전법 시작 횟수 (`tactic_uses` 함수로 옴) | | 숫자 = 상한, `return n, true` = 시작 횟수를 n으로 지정 |
| `"tactic_environment"` | 지형·날씨 제약 (`tactic_environment` 함수로 옴) | `e.condition` (9, 25–29) | `true` 면 제약 해제 |
| `"tactic_area"` | 효과 범위 (`tactic_area` 함수로 옴) | `e.secondary` (상태이상 해제 범위 조회면 `true`) | `"through_target"`, `"around_target"`, `e.secondary` 일 때 `"around_secondary"` |
| `"status_chance"` | 상태이상 확률 | `e.status`, `e.ambush` (복병이면 `true`) | 확률에 더할 수 (0–100으로 잘림) |
| `"status_receive"` | 내가 공황·저지·혼란을 받음 | `e.status`, `e.source` (`"direct"`, `"trap"`, `"self_triggered"`, `"battle_event"`) | `true` 면 막음 |
| `"normal_attack_range"` | 근접 일반 공격 사거리 | | `true` 면 두 칸 공격 |
| `"repeat_attack"` | 공격·전법 실행 직후 | | `true` 면 한 번 더 공격 |
| `"ambush_detection"` | 내 복병이 간파당함 | | `true` 면 그래도 실행 |
| `"trap_preview"`, `"trap_detection"` | 함정 예측·간파 (수비측 총대장·참군만) | | `true` 면 무시 |
| `"trap_morale"` | 함정 전의 감소량 | | 더할 수 (여럿이면 가장 큰 값) |

**대사와 문구 붙이기 (고유 기재):**

- `return 30, "가라!"` — 보정값과 대사
- `return false, "불길 따위!"` — 차단과 대사
- `return true, "대사", "효과 문구"` — 세 번째 값은 배지 위 문구(127자까지)
- 대사는 `e.executing` 이 `true` 일 때만 실제로 뜹니다.

```lua
effect "산악전" {
  id = "s8.lua-effect.user.mountain-attack",
  description = "산지, 삼림, 암석에서 공격력 {value} 증가",
  battle_stat = function(officer, value, e)
    if e.kind == "attack" and (e.terrain == 5 or e.terrain == 7 or e.terrain == 12) then
      return value
    end
  end,
}

effect "전법 시작 횟수" {
  id = "s8.lua-effect.user.tactic-uses",
  description = "전법 번호 {param}의 시작 사용 횟수 {value}회",
  tactic_uses = function(officer, value, e)
    if e.tactic == e.param then return value, true end
  end,
}
```

---

## 9. 내정 효과

### `month_changed = function(officer, value, e)`

달이 바뀔 때, 효과를 가진 무장마다 한 번.

| `e` | 뜻 |
|---|---|
| `e.id`, `e.value` | 기재 번호, 칸의 값 |
| `e.year`, `e.month` | 새 연월 |
| `e.role` | 직책 번호 |
| `e.city` | 소속 도시 (방문 중이어도 소속 도시). 소속이 없으면 불리지 않음 |
| `e.governor` | 그 도시 태수인가 |

- 한 무장이 같은 효과를 두 기재로 가져도 한 번만 불립니다.
- 글을 돌려주면 기재 발동 화면(얼굴, 음성, 대사)이 뜹니다. 플레이어 세력 무장만 화면이 뜨고, 효과는 모두에게 걸립니다.
- 계절은 1·4·7·10월에 바뀝니다.

### `city_income = function(officer, value, e)`

게임이 도시 수입·지출을 계산한 **직후**. **새 값을 돌려줍니다** (`nil` 이면 그대로, 0 아래로는 안 내려감).

| `e` | 뜻 |
|---|---|
| `e.kind` | `"gold"`, `"grain"`, `"troops"` (수입), `"salary"` (무장 한 명 봉록), `"grain_upkeep"` (7월 병사 군량) |
| `e.amount` | 게임이 계산한 값 |
| `e.id`, `e.value`, `e.role`, `e.governor`, `e.city` | 위와 같음. 직책 4–6 이 군사 |

- 같은 효과를 가진 무장이 한 도시에 여럿이면 **가장 크게 바꾼 하나만** 적용. 다른 효과끼리는 더해짐.
- 여러 스레드에서 자주 불립니다. 도시 값을 바꾸거나 대사를 돌려주지 마세요.

### `scheme = function(officer, value, e)`

계략이 도시 값을 깎기 직전. **더 깎을 양을 돌려줍니다.**

| `e` | 뜻 |
|---|---|
| `e.kind` | `"sabotage"` 파괴(방어), `"incite"` 선동(치안) |
| `e.amount` | 게임이 깎으려는 양 (양수) |
| `e.city` | 대상 도시 |
| `e.id`, `e.value` | 기재 번호, 칸의 값 |

### `inspection_cost = function(officer, value, e)`

견문 행동력을 표시·차감할 때. **비용에 더할 정수를 돌려줍니다** (최종 최소 0).

| `e` | 뜻 |
|---|---|
| `e.action` | 견문 명령 번호 (2, 12, 22, 32, 42) |
| `e.amount` | 게임이 계산한 행동력 |

```lua
effect "재정가" {
  id = "s8.lua-effect.user.treasurer",
  description = "태수일 경우 소속 도시 금 수입 {value}% 증가",
  city_income = function(officer, value, e)
    if e.kind == "gold" and e.governor then
      return math.floor(e.amount * (100 + value) / 100)
    end
  end,
}
```

---

## 10. 번호표

| 표 | 번호 |
|---|---|
| 지형 `terrain` | 칸 값 그대로. 확인된 것: 11 강, 12 호수, 16 도하구. 게임 효과 185번의 번호(8 강 … 11 도하구 12 암석)와 다르다. 나머지는 아직 확인 안 됨 |
| 병종 `troop` | 1–4 보병, 5–8 기병, 9–12 궁병, 13–16 함선 |
| 전법 계통 `tactic_kind` | 1 보병계, 2 기병계, 3 궁병계, 4 함선계, 5 군략계, 6 보조계, 7 둔갑계, 8 병기계 |
| 전법 번호 `tactic` | 게임 효과 157번과 같은 번호 (1 강격 … 21 열화 … 40 상병). 일반 공격 0 |
| 날씨 `weather` | 0 맑음, 1 흐림, 2 비, 3 호우, 4 눈 |
| 풍향 `wind_direction` | 0 북, 1 북동, 2 남동, 3 남, 4 남서, 5 북서, 바람 없으면 255 |
| 직책 `role` | 4–6 군사 |

---

## 11. 공통 규칙과 오류

- **정수만.** 무장·도시 값에 `1.5` 를 넣으면 오류입니다. 나눗셈은 `math.floor(...)` 로 감싸세요.
- **범위 밖은 잘림.** 무력 300 → 255, 금 −1 → 0. 넘쳐서 0부터 다시 돌지 않습니다.
- **없는 이름은 오류.** `me.nope` 은 `nil` 이 아니라 오류입니다. 오류 문구에 `main.lua:(줄,칸)` 과 쓸 수 있는 이름 목록이 붙습니다.
- **함수 안 오류**는 `lua.log` 에 남고 게임은 계속 돕니다. **`main.lua` 를 처음 읽다 난 오류**는 모드 전체가 꺼집니다.
- **불러오기 뒤**에는 전에 받아 둔 무장·도시를 쓸 수 없습니다("이전 세션에서 얻은 값"). 전역 변수에 담아 두었다면 다시 얻으세요.
- **전투 전용**(`unit`, `battle.units()`, `e:show`)은 전투 효과 함수 안에서만 쓸 수 있습니다.
- **개발 모드**(설정 → "모드" 탭)를 켜면 `.lua` 를 저장한 뒤 다음 사건에 다시 불러옵니다.
- 매 프레임 불리는 함수는 없습니다. 사건이 올 때만 돕니다.

---

## 12. 풍운 모드 값 `mod_p`

> **모드매니저 1.2.62와 풍운 1.1.52부터** 쓸 수 있습니다.

`mod_p.wind("항목", 번호1, 번호2)` 로 풍운 「바람이 가는 길」의 값을 읽습니다. 메뉴, 사건, 기재 효과 어디서나 쓸 수 있습니다.

- **읽기만** 됩니다. 풍운 값을 바꿀 수는 없습니다.
- **늘 숫자**를 돌려줍니다. 참은 1, 거짓은 0입니다. Lua 에서는 0도 참이므로 `if mod_p.wind("state.night") ~= 0 then` 처럼 비교하세요.
- 풍운이 없거나 꺼져 있으면 모두 0입니다. 없는 도시·무장·세력과 빈 칸도 0입니다.
- 풍운이 켜져 있고 세이브를 불러온 뒤 없는 항목 이름을 쓰면 오류가 납니다.
- `city_income` 함수 안에서는 세이브를 불러왔을 때나 달이 바뀔 때 미리 읽어 둔 값을 줍니다. 야간 여부만 그때그때 읽습니다.
- 이름은 그 기능이 처음 들어간 판을 따릅니다. 풍운의 판이 올라가도 여기 있는 값은 계속 `mod_p.wind` 로 읽습니다.

```lua
events.on("month_changed", function(date)
  if mod_p.wind("state.active") == 0 then return end

  local me = game.player
  log("위명 " .. mod_p.wind("title.id", me.id)
    .. ", 도시에 걸린 비책 " .. mod_p.wind("city.schemes", me.city_id))
end)
```

### 상태와 도시

| 항목 | 번호1 | 뜻 |
|---|---|---|
| `state.active` | | 풍운을 쓰는 중이면 1 |
| `state.night` | | 도시 화면이 야간이면 1 |
| `city.building` | 도시 | 공사 중인 칸이 있으면 1 |
| `city.unique` | 도시 | 고유 시설이 있으면 1 |
| `city.schemes` | 도시 | 적용 중인 비책 수 |
| `city.campaign` | 도시 | 그 도시의 지방에서 전역이 진행 중이면 1 |
| `city.fighting` | 도시 | 그 전역에 도시의 세력도 참여 중이면 1 |

### 건설

`slot` 은 건설 칸 번호로, `facility` 는 시설 종류로 찾습니다. 번호1은 도시입니다. 번호2는 `slot` 이면 칸(1 특수 시설, 2–5 기존 시설 증축), `facility` 면 아래 시설 번호입니다.

| 항목 | 뜻 |
|---|---|
| `slot.line` | 칸에 있는 시설 번호 |
| `facility.slot` | 그 시설이 있는 칸 번호. 증축하지 않은 기존 시설은 0 |
| `slot.tier`, `facility.tier` | 완공 단계. 증축하지 않은 기존 시설은 `facility.tier` 가 1 |
| `slot.building`, `facility.building` | 공사 중이면 1 |
| `slot.target`, `facility.target` | 공사 중인 단계 |
| `slot.progress`, `facility.progress` | 공사 진척 0–100 |

### 위명

번호1은 무장입니다.

| 항목 | 뜻 |
|---|---|
| `title.id` | 장착한 위명 번호. 없으면 0 |
| `title.lineage` | 장착한 위명의 계통 번호 |
| `title.rank` | 장착한 위명의 단계 1–4 |
| `title.points` | 보유 명성 |
| `title.count` | 개방한 위명 수 |
| `title.has` | 번호2의 위명을 개방했으면 1 |

### 비책

`force` 는 번호1이 세력, `cityscheme` 은 번호1이 도시입니다. 번호2는 비책 번호이고, 0이거나 빼면 종류를 가리지 않습니다.

| 항목 | 뜻 |
|---|---|
| `force.on`, `cityscheme.on` | 비책의 효과를 받는 중이면 1 |
| `force.hurt`, `cityscheme.hurt` | 다른 세력이 건 비책을 받는 중이면 1 |
| `force.cast`, `cityscheme.cast` | 이 세력이 건 비책, 이 도시에서 건 비책이 남아 있으면 1 |
| `force.attack`, `cityscheme.attack` | 그중 다른 세력에 건 것이 있으면 1 |
| `force.months`, `cityscheme.months` | 받는 비책의 남은 개월 |
| `force.caster`, `cityscheme.caster` | 받는 비책을 건 세력 번호 |

남은 개월과 건 세력은 가장 오래 남는 비책 기준입니다.

### 전역

번호1은 세력입니다.

| 항목 | 뜻 |
|---|---|
| `campaign.on` | 전역에 참여 중이면 1 |
| `campaign.attacking`, `campaign.defending` | 공격 측, 방어 측이면 1 (원군 포함) |
| `campaign.helping` | 원군으로 참여 중이면 1 |
| `campaign.enemy` | 상대편 주력 세력 번호 |
| `campaign.months` | 남은 개월 |

### 풍운 번호표

**시설**

- 기존 시설: 2 궁성, 3 농촌, 4 시장, 5 둔영, 6 공방, 7 성문, 8 주점
- 특수 시설: 101 연병장, 102 수비대영, 103 농정소, 104 교역소, 105 군량고, 106 병영, 107 연구 공방, 108 계략부, 109 외교부, 110 공성공방, 200 고유 시설

**비책**: 1 봉인지책, 2 수탈지책, 3 오합지책, 4 구재지책, 5 점량지책, 6 절도지책, 7 용중지책, 8 고무지책, 9 독천지책, 10 연환지책, 11 무책지책. 기간이 없는 비책은 조회되지 않습니다.

**위명**

| 계통 | 위명 번호 |
|---|---|
| 1 장군 | 101 장관, 102 양장, 103 지장, 104 효장, 105 의장, 106 명장, 107 병법가, 108 축성가, 109 비장군, 110 충의명장, 111 천하명장, 112 지용겸비, 113 금강불괴 |
| 2 무관 | 201 무인, 202 호걸, 203 용사, 204 달인, 205 맹장, 206 용장, 207 선봉무장, 208 만부부당, 209 무술사범, 210 돌격대장, 211 귀신, 212 천하무쌍 |
| 3 군사 | 301 모사, 302 책사, 303 인재천거, 304 참모, 305 모장, 306 명사, 307 신기묘산, 308 이간책사, 309 병략명수, 310 국사, 311 천하명사 |
| 4 관리 | 401 말단관리, 402 관리, 403 설객, 404 능리, 405 관료, 406 논객, 407 선동가, 408 재상, 409 집정, 410 국고실세, 411 외교명수, 412 혹세무민 |
| 5 협객 | 501 유협, 502 협객, 503 도적, 504 대협객, 505 도적장, 506 자객, 507 의협열사, 508 풍운협객, 509 도적왕, 510 암살자 |
| 6 상인 | 601 상인, 602 호상, 603 대상인, 604 백룡, 605 흑룡 |

---

## 13. 세이브에 값 남기기 `save`

> **모드매니저 1.2.62부터** 쓸 수 있습니다.

```lua
events.on("month_changed", function()
  local bonus = save.get("bonus", 0)   -- 저장한 적이 없으면 0
  game.player.action_points = game.player.action_points + bonus
end)

menu.add("in_game_edit", "월간 추가 행동력 +10", function() save.set("bonus", 10) end)
menu.add("in_game_edit", "월간 추가 행동력 끄기", function() save.set("bonus", nil) end)
```

- **게임을 저장해야 파일에 남습니다.** `save.set` 만 하고 저장하지 않은 채 끄면 사라집니다.
- 값은 **세이브마다, 모드마다 따로**입니다. 모드는 `mod.json` 의 `id` 로 구별하므로 배포한 뒤에는 `id` 를 바꾸지 마세요.
- 숫자, 문자열, 참·거짓만 넣을 수 있습니다. 표는 넣을 수 없습니다. 무장마다 남기려면 `save.set("bonus." .. me.id, 10)` 처럼 이름에 번호를 붙이세요.
- `nil` 을 넣으면 지워집니다.
- 한 모드가 세이브 하나에 64KB까지 쓸 수 있습니다.
- 메뉴나 사건 함수 안에서 쓰세요. `main.lua` 바깥쪽에 바로 쓰면 세이브를 불러오기 전이라 오류가 나고 모드가 꺼집니다. `city_income` 함수 안에서도 쓸 수 없습니다.
