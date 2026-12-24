# [삼국지8 리메이크] Lua로 나만의 기재 효과 만들기

> 모드 매니저 · 기재 편집기 · Lua 효과 모드 사용 안내 (작성: 여름의 미사곡)

이 글 하나에 기재 효과를 만드는 데 필요한 것을 모두 담았습니다. 모든 이름의 전체 목록은 함께 올린 **「Lua API 사전」** 에 있습니다.
코드를 잘 몰라도 괜찮습니다. **이 글 전체를 복사해서 ChatGPT, Claude 같은 AI에게 붙여 넣고 "이런 기재 효과를 만들어 줘" 라고 부탁하면** 바로 쓸 수 있는 코드가 나오도록 썼습니다(맨 아래 10절 참고).

---

## 1. 기재 효과란?

게임의 기재(특기)에는 효과를 넣는 **칸이 6개** 있습니다. 원래 게임은 정해진 효과만 넣을 수 있지만, 이 모드를 쓰면 **Lua 라는 간단한 스크립트로 새 효과를 직접 만들어** 칸에 넣을 수 있습니다.

흐름은 세 단계입니다.

1. `s8.lua-effect\main.lua` 맨 끝에 효과를 **한 번 정의**합니다. ("턴이 끝나면 부상병을 X% 회복한다")
2. 게임 안 **기재 편집기**에서 어느 기재의 몇 번째 칸에, 값을 얼마로 넣을지 고릅니다. ("기재 77번 1칸에 30")
3. 게임을 하면 그 기재를 가진 무장에게 효과가 걸립니다.

한 효과를 여러 기재에 서로 다른 값으로 넣을 수도 있습니다.

---

## 2. 설치하기

### 2-1. .NET 10 Desktop Runtime (Windows x64) 설치

**.NET 10 Desktop Runtime (Windows x64)**을 한 번 설치하면 모드매니저와 풍운 에디터에서 함께 사용합니다. 이미 설치했다면 이 단계는 건너뜁니다.

**방법 A. 내려받아 설치 (쉬움)**

1. 공식 내려받기 주소로 갑니다: <https://dotnet.microsoft.com/download/dotnet/10.0>
2. **.NET Desktop Runtime 10.0.x**에서 Windows 행의 **x64** 설치 관리자를 선택합니다.
3. 받은 `windowsdesktop-runtime-10.0.x-win-x64.exe`를 실행해 설치합니다.

**방법 B. 명령어 한 줄 (윈도 10·11)**

시작 메뉴에서 "터미널" 또는 "PowerShell" 을 열고 붙여 넣습니다.

```bash
winget install --id Microsoft.DotNet.DesktopRuntime.10 --exact --architecture x64
```

**설치 확인**

같은 창에서 아래를 실행해 `Microsoft.WindowsDesktop.App 10.0.`으로 시작하는 줄이 보이면 됩니다.

```bash
dotnet --list-runtimes
```

### 2-2. 모드 매니저와 모드 넣기

배포 글의 압축 파일을 **게임 폴더**에 풉니다. 스팀 기본 설치라면 게임 폴더는 보통 여기입니다.

```text
C:\Program Files (x86)\Steam\steamapps\common\SAN8R
```

(스팀 → 라이브러리에서 게임 우클릭 → 관리 → 로컬 파일 보기 로도 열 수 있습니다.)

다 풀고 나면 이렇게 됩니다.

```text
SAN8R\
  SAN8RPK.exe
  (모드 매니저 파일들)
  scripts\mods\
    s8.manager\       ← 모드 관리 (매니저 압축에 포함)
    s8.editors\       ← 기재·보주 편집기
    s8.lua-effect\    ← 직접 작성한 기재 효과와 노드 저장 위치
```

게임을 켜고 설정의 **"모드" 탭**에서 세 모드가 켜져 있는지 확인하세요.

> 시험용 효과는 [예제 모음](Lua_Trait_Examples.md)으로 옮겼습니다. 새로 설치하면 효과 목록은 비어 있습니다. 기존에 만든 노드가 있으면 `main.lua`를 보존하세요.

---

## 3. 새 효과 만들기: `s8.lua-effect\main.lua` 끝에 이어 쓰기

풍운 에디터의 **루아 효과 제작**에서 노드를 연결해 저장하거나 `s8.lua-effect\main.lua`에 효과를 직접 작성하세요.

### 3-1. 파일 열기

```text
SAN8R\scripts\mods\s8.lua-effect\main.lua
```

메모장이나 VS Code 로 엽니다. **저장할 때 인코딩은 UTF-8** 로 하세요(메모장: "다른 이름으로 저장" → 인코딩 UTF-8). 한글이 깨지지 않습니다.

> **먼저 백업:** 손대기 전에 `main.lua` 를 `main.lua.원본` 으로 복사해 두세요.

### 3-2. 맨 끝에 내 구역 표시하고 효과 붙여 넣기

파일 **맨 아래**로 가서, 아래처럼 구분선을 하나 두고 그 밑에 내 효과를 씁니다. 위쪽 기존 코드는 고치지 마세요.

```lua
-- ===== 내가 추가한 효과 (여기부터) =====

effect "부상병 회복2" {
  id = "s8.lua-effect.user.wounded-recovery",
  description = "턴이 끝날 때 부상병의 {value}%를 회복한다, 단 최대 3000",

  turn_end = function(unit, value)
    if unit:heal(unit.wounded * value / 100, 3000) > 0 then
      return "부상병을 치료하라!"
    end
  end,
}
```

| 줄 | 뜻 |
|---|---|
| `effect "부상병 회복2"` | 편집기에 보일 효과 이름. 다른 효과와 **이름이 겹치지 않게** |
| `id` | 효과의 고유 이름. **`s8.lua-effect.user.영문이름`** 꼴로 짓고, 정한 뒤에는 바꾸지 마세요 |
| `description` | 편집기에 보일 설명. `{value}` 는 칸에 넣은 값, `{param}` 은 보조값으로 바뀝니다 |
| `turn_end = function(unit, value) ... end` | 언제, 무엇을 할지. 여기서는 "전투 턴이 끝날 때" |
| `return "부상병을 치료하라!"` | 고유 기재라면 이 글이 부대 대사로 뜹니다 |

- 직접 만든 효과에는 고유한 식별자를 지정하세요. 이름을 바꿔도 식별자가 같으면 기존 배정이 유지됩니다.
- **`id` 를 생략하거나 바꾸면** 기재에 넣어 둔 효과가 끊깁니다.
- 효과는 몇 개든 `effect "..." { ... }` 를 이어서 쓰면 됩니다.
- [예제 모음](Lua_Trait_Examples.md)에서 비슷한 효과를 찾아 필요한 부분만 참고하세요.

### 3-3. 저장하고 확인

저장 → 게임을 다시 켜거나(개발 모드면 그대로) → 기재 편집기 효과 목록에 새 효과가 보이면 성공입니다. 안 보이면 같은 폴더의 `lua.log` 를 보세요(8절).

### 3-4. 업데이트할 때 내 효과 지키기

`s8.lua-effect` 새 버전을 받으면 `main.lua` 가 덮어써집니다. 그래서:

1. 업데이트 **전에** 내 구역(`-- ===== 내가 추가한 효과 =====` 아래)을 따로 복사해 둡니다.
2. 새 버전을 깐 뒤, 새 `main.lua` 맨 끝에 다시 붙여 넣습니다.

`id` 를 그대로 두었다면 기재에 넣어 둔 연결은 그대로 이어집니다.



### (선택) 따로 모드로 만들기

내 효과를 **다른 사람에게 따로 배포**하고 싶을 때만 별도 모드로 만듭니다.

1. `scripts\mods\` 에 새 폴더(예: `my.effects`)를 만들고, `s8.lua-effect` 폴더의 `S8.LuaHost.dll`, `S8.Scripting.dll`, `MoonSharp.Interpreter.dll` 과 각 `.deps.json` 을 복사합니다.
2. `mod.json` 을 만듭니다. `id`·`name` 만 바꾸고, `version` 은 **반드시 숫자 세 개**(`0.1.0`)로 씁니다.

```json
{
  "id": "my.effects",
  "name": "내 기재 효과",
  "version": "0.1.0",
  "apiVersion": 23,
  "runtime": "jit",
  "entry": "S8.LuaHost.dll",
  "type": "S8.LuaHost.LuaMod"
}
```

3. 같은 폴더에 `main.lua` 를 만들고 효과를 씁니다. `id` 는 `my.effects.영문이름` 꼴로 짓습니다.

---

## 4. 효과가 걸리는 시점과 쓸 수 있는 값

효과 하나에 아래 **시점 함수** 중 필요한 것을 하나 이상 넣습니다. 함수는 모두 `function(대상, value, e)` 꼴로 값을 받습니다.

- `value` : 기재 칸에 넣은 값
- `e.param` : 기재 칸에 넣은 보조값. **전투 판정 함수(`battle_stat`, `tactic_*`)에만** 들어오고, 안 넣었으면 `nil`
- `e.id` : 효과를 발동한 기재 번호

### 4-1. 시점 함수 한눈에 보기

| 함수 | 언제 불리나 | 무엇을 돌려주나 |
|---|---|---|
| `turn_start` | 전투 턴 시작, 효과를 가진 부대마다 | 글 → 부대 대사 |
| `unit_action_end` | 부대 행동이 끝났을 때 | 글 → 부대 대사 |
| `turn_end` | 전체 행동이 끝났을 때 | 글 → 부대 대사 |
| `battle_stat` | 공격력·방어력·이동·선공 등 **전투 수치를 계산할 때** | 더할 수, 또는 `true`/`false` (4-3) |
| `tactic_receive` | 회복·상태이상 해제·전의 전법을 받기 직전 | `false` 면 받지 않음 |
| `tactic_uses` | 부대의 전법 목록을 만들 때 | 사용 횟수 (4-4) |
| `tactic_environment` | 전법의 지형·날씨 제약 판정 | `true` 면 제약 해제 |
| `tactic_area` | 전법의 효과 범위를 정할 때 | `"through_target"` 또는 `"around_target"` |
| `month_changed` | 달이 바뀔 때, 효과를 가진 무장마다 | 글 → 기재 발동 화면 대사 |
| `city_income` | 도시 수입·지출 계산 직후 | 새 수입 값 (4-5) |
| `scheme` | 계략(파괴·선동)이 도시 값을 깎기 직전 | 더 깎을 양 |
| `inspection_cost` | 견문 행동력 계산 | 비용에 더할 수 |

### 4-2. 전투 턴 함수 (`turn_start`, `unit_action_end`, `turn_end`)

`function(unit, value, e)` 를 받습니다.

| 값 | 뜻 |
|---|---|
| `unit.soldiers`, `unit.capacity` | 지금 병력, 최대 병력 |
| `unit.wounded` | 최대 병력 − 지금 병력 (전멸했으면 0) |
| `unit:heal(양[, 상한])` | 병력 회복. 실제로 회복한 양을 돌려줌 |
| `unit:restore_soldiers(양)` | 병력 회복(정수, 상한 없음) |
| `unit.morale` | 전의 |
| `unit:add_morale(n)` | 전의를 n 만큼 바꿈(음수면 깎음). 게임 연출도 같이 뜸 |
| `unit.defending` | 수비측이면 참 |
| `unit.x`, `unit.y` | 전장 칸의 열, 행 |
| `unit.destroyed` | `unit_action_end` 에서는 이번 행동으로 격파한 적 부대 수 |
| `battle.units()` | 전투의 모든 부대 목록. 각각 `soldiers`, `capacity`, `morale`, `defending`, `ally`(같은 편), `self`, `distance`(이 부대로부터 칸 거리), `u:add_morale(n)` |

예: 턴 시작마다 주변 2칸 안 아군 전의 +value

```lua
effect "격려" {
  id = "s8.lua-effect.user.cheer",
  description = "턴 시작 시 2칸 안 아군 전의 {value} 증가",
  turn_start = function(unit, value)
    for _, u in ipairs(battle.units()) do
      if u.ally and not u.self and u.distance <= 2 then u:add_morale(value) end
    end
  end,
}
```

### 4-3. 전투 수치 `battle_stat`

`function(officer, value, e)` 를 받습니다. **`e.kind` 로 지금 무엇을 계산하는지 구분**하고, 맞는 경우에만 값을 돌려줍니다. 아무것도 안 돌려주면(`nil`) 그대로입니다.

공통으로 들어 있는 값:

| 값 | 뜻 |
|---|---|
| `e.amount` | 게임이 계산한 원래 값 |
| `e.morale`, `e.soldiers`, `e.capacity` | 내 부대 전의, 병력, 최대 병력 |
| `e.defending` | 내가 수비측인가 |
| `e.opponent` | 상대 부대 (`morale`, `soldiers`, `capacity`, `defending`, `terrain`, `troop`, `officers`). `e.opponent.officers[1]` 이 대장이며 `strength` 같은 능력치를 읽을 수 있음. 상대가 없는 계산이면 `nil` |
| `e.terrain` | 내 칸 지형(칸 값 그대로): 11 강 12 호수 16 도하구 확인, 나머지 미확인. 게임 효과 185번 번호와 다름 |
| `e.troop` | 병종: 1–4 보병, 5–8 기병, 9–12 궁병, 13–16 함선 |
| `e.tactic`, `e.tactic_kind` | 이번 공격의 전법 번호와 계통(1 보병 2 기병 3 궁병 4 함선 5 군략 6 보조 7 둔갑 8 병기). 일반 공격이면 0 |
| `e.allies`, `e.enemies` | 살아 있는 아군(나 포함)·적군 부대 수 |
| `e.weather` | 0 맑음 1 흐림 2 비 3 호우 4 눈 |
| `e.wind`, `e.wind_direction` | 바람 세기 0–3, 풍향 0 북 1 북동 2 남동 3 남 4 남서 5 북서 |

`e.kind` 종류:

| `e.kind` | 무엇 | 돌려줄 것 |
|---|---|---|
| `"attack"`, `"defense"` | 공격력, 방어력 | 더할 수 (음수면 깎음) |
| `"move"` | 이동 범위 (`e.amount` 이동 예산 60, `e.step_cost` 평지 한 칸 비용) | 예산에 더할 수 |
| `"move_cost"` | 칸 이동 비용 (`e.destination_terrain` 가려는 칸 지형) | 비용에 더할 수 |
| `"initiative"` | 선공치(행동 순서) | 더할 수 |
| `"nearby_attack"`, `"nearby_defense"` | 인접한 다른 부대의 공격·방어 (`e.opponent` 가 보정을 받을 부대) | 더할 수 |
| `"daily_recovery"` | 하루치 자연 회복 | 회복할 병력 |
| `"burn_damage"`, `"burn_morale"` | 염상(불)으로 잃는 병력·전의 | 더할 수, `false` 면 막음 |
| `"tactic_hit"` | 전법이 불붙을 수 있는 칸에 명중 | `"ignite"` 면 불 붙임 |
| `"tactic_range"` | 전법 최대 사거리 | 더할 칸 수 |
| `"tactic_immunity"` | 상대 기재가 내 전법을 무효화할 때 | `true` 면 무효 판정 넘김 |
| `"tactic_equipment"` | 편성 안 된 병기 전법 | `true` 면 1회로 추가 |
| `"tactic_grant"` | 목록에 없는 일반 전법 | 양수면 그 횟수로 추가 |
| `"tactic_deployment"` | 병종·함선·육상/수상 제한에 막힘 (`e.condition` 3 병종, 4 함선 종류, 6 배치) | `true` 면 제한 건너뜀 |
| `"tactic_self_target"` | 아군 대상 전법의 최소 사거리 | `true` 면 0 (자기 자신에게 사용) |
| `"tactic_siege_unit_power"` | 병기 전법의 부대 대상 위력 | 더할 수 |
| `"tactic_extinguish"` | 상태이상 해제 범위의 아군 칸 | `true` 면 불과 염상을 끔 |
| `"status_chance"` | 상태이상 확률 (`e.status` 번호, `e.ambush` 복병이면 참) | 확률에 더할 수 (0–100으로 잘림) |
| `"status_receive"` | 내가 공황·저지·혼란을 받을 때 (`e.source` 는 `"direct"`, `"trap"`, `"self_triggered"`, `"battle_event"`) | `true` 면 막음 |
| `"normal_attack_range"` | 근접 일반 공격 사거리 | `true` 면 두 칸 공격 |
| `"repeat_attack"` | 공격·전법 실행 직후 | `true` 면 한 번 더 공격 |
| `"ambush_detection"` | 내 복병이 간파당함 | `true` 면 그래도 실행 |
| `"trap_preview"`, `"trap_detection"`, `"trap_morale"` | 함정 판정 (수비측 총대장·참군만) | `true` 면 무시 / 전의 감소에 더할 수 |

대사 붙이기: 고유 기재는 `return 30, "가라!"` 처럼 두 번째 값에 대사를, `return true, "대사", "배지 문구"` 처럼 세 번째 값에 효과 문구를 줄 수 있습니다.

예: 산·삼림·암석에서 공격력 +value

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
```

예: 보조값(`param`)을 조건으로 쓰기

```lua
effect "고양 공격" {
  id = "s8.lua-effect.user.high-morale-attack",
  description = "전의 {param} 이상이면 공격력 {value} 상승",
  battle_stat = function(officer, value, e)
    if e.kind == "attack" and e.morale >= (e.param or 90) then return value end
  end,
}
```

> `battle_stat` 은 공격 전 예상 화면과 AI 판단에서도 **아주 자주** 불립니다. 계산만 가볍게 하고, 여기서 값을 바꾸거나 로그를 많이 남기지 마세요.

### 4-4. 전법 함수

- `tactic_uses(officer, value, e)` : `e.tactic` 전법 번호, `e.tactic_kind` 계통, `e.amount` 원래 시작 횟수. 숫자를 돌려주면 그 값이 **상한**, `return 2, true` 면 시작 횟수를 **2로 지정**(늘리기도 가능).
- `tactic_environment(officer, value, e)` : `e.condition` 지형·날씨 조건 번호(9, 25–29). `true` 면 그 제약을 풂.
- `tactic_area(officer, value, e)` : `e.amount` 원래 범위 번호. `"through_target"` 목표부터 직선 세 칸, `"around_target"` 목표와 인접 여섯 칸.
- `tactic_receive(officer, value, e)` : `e.tactic` 받는 전법, `e.caster` 쓴 부대. `false` 면 효과를 받지 않음.

예: 전법 번호 `param` 의 시작 횟수를 `value` 회로

```lua
effect "전법 시작 횟수" {
  id = "s8.lua-effect.user.tactic-uses",
  description = "전법 번호 {param}의 시작 사용 횟수 {value}회",
  tactic_uses = function(officer, value, e)
    if e.tactic == e.param then return value, true end
  end,
}
```

### 4-5. 내정 함수

**`month_changed(officer, value, e)`** — 달이 바뀔 때.

- `e.year`, `e.month`, `e.role`(직책), `e.city`(소속 도시)
- 계절은 1·4·7·10월에 바뀝니다.
- 한 무장이 같은 효과를 두 기재로 가져도 한 번만 불립니다.

**`city_income(officer, value, e)`** — 도시 수입·지출 계산 직후. **새 값을 돌려줍니다.**

- `e.kind` : `"gold"`, `"grain"`, `"troops"` (수입), `"salary"` (무장 한 명 봉록), `"grain_upkeep"` (7월 병사 군량)
- `e.amount` : 게임이 계산한 값, `e.governor` : 태수인가, `e.role` : 직책 번호(4–6 이 군사)
- 같은 효과를 가진 무장이 한 도시에 여럿이면 가장 크게 바꾼 하나만 적용됩니다.

**`scheme(officer, value, e)`** — `e.kind` 는 `"sabotage"`(파괴) 또는 `"incite"`(선동), `e.amount` 깎으려는 양. 더 깎을 양을 돌려줍니다.

**`inspection_cost(officer, value, e)`** — `e.amount` 견문 행동력. 더할 수를 돌려줍니다(음수면 줄임, 최소 0).

**무장 값** (읽고 쓰기): `leadership` 통솔, `strength` 무력, `intelligence` 지력, `politics` 정치, `charm` 매력, `gold`, `action_points` 행동력, `civil_fame`, `martial_fame`, `infamy`. 읽기만: `id`.

**도시 값** (읽고 쓰기): `gold`, `grain`, `troops`, `development` 개발, `commerce` 상업, `defense` 방어, `technology` 기술, `revolt`, `public_order` 치안(0–100), `harvest`(풍작이면 1), `development_limit`, `commerce_limit`, `defense_limit`, `troop_limit`. 읽기만: `id`, `name`, `technology_limit`, `public_order_limit`.

예: 태수일 때 금 수입 +value%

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

예: 계절마다 소속 도시 상업 +value

```lua
effect "상업 장려" {
  id = "s8.lua-effect.user.season-commerce",
  description = "계절마다 소속 도시의 상업 {value} 상승",
  month_changed = function(officer, value, e)
    if e.month % 3 ~= 1 then return nil end
    local city = e.city
    city.commerce = math.min(city.commerce + value, city.commerce_limit)
    return "장사가 번창하는구나!"
  end,
}
```

### 4-6. 그 밖에 쓸 수 있는 것

| 이름 | 뜻 |
|---|---|
| `log("글")` | 모드 폴더의 `lua.log` 에 한 줄 남김 (확인용) |
| `game.player` | 플레이어 무장 |
| `game.officer(번호)`, `game.city(번호)` | 번호로 무장·도시 얻기 |
| `math.random(n)` | 1~n 무작위 수 |

쓸 수 있는 라이브러리는 기본 함수, `string`, `table`, `math`, `bit32`, `coroutine` 입니다. 파일·모듈(`io`, `os`, `require`, `load`)은 막혀 있습니다.

---

## 5. 기재 편집기로 효과 넣기

1. 게임을 켜고 기재 편집기를 엽니다.
2. 기재를 고르고, 효과 칸에 원하는 효과를 고른 뒤 값(필요하면 보조값)을 넣습니다.
3. **반드시 "결정" 을 누르세요.** 줄을 누르기만 하면 고르기만 되고 저장되지 않습니다.

- 기재 하나의 칸은 **6칸**이고, 게임 본래 효과와 Lua 효과가 같은 6칸을 나눠 씁니다.
- 통합치트와 공유할 때는 7절의 두 파일을 함께 백업하세요. 단독으로 사용할 때는 `scripts\mods\s8.editors\`의 `san8r_traits_config.json`과 `san8r_script_traits.json`에 저장합니다.

---

## 6. 설명서에 수록한 기재 효과 예제

[예제 모음](Lua_Trait_Examples.md)에서 코드를 볼 수 있습니다. 아래 효과는 자동으로 등록되지 않습니다.

| 갈래 | 효과 |
|---|---|
| 전투 수치 | 공격력·방어력 증가/감소, 수비측 공격력, 결사 방어, 고양 공격, 약자 공격, 수적 우세 공격, 험지·지형별 공격, 풍력별 공격, 날씨별 방어, 뱃멀미, 궁병계·군략계·불 약점, 선수필승, 오합지졸 |
| 주변 부대 | 전투고양, 전율, 인접 아군·적군 공격/방어, 난폭 |
| 전의·회복 | 부상병 회복, 자연치유, 자신감, 사기발호 |
| 염상·함정·복병 | 염상 피해 증가, 화공대처, 함정술사, 복병습격, 복병 간파 무시 |
| 전법 | 받는 전법 차단, 전법 사용 횟수 제한, 전법 시작 횟수 지정, 지원부대, 선택 전법의 지형·날씨 제약 해제, 지형 제약 해제와 전법 2회, 대군사, 무쌍보병, 불꽃기병, 원격궁병, 군악대, 독설가, 치료술 |
| 병종·병기 | 무신, 육상제독, 육상해병, 총사령관, 연속지휘, 병기 전법 횟수 증가, 파쇄차, 발석차, 투석 사거리 |
| 상태이상 | 침착, 절대침착 |
| 이동 | 험로돌파, 낙마 |
| 내정 | 계절 개발·상업·방어·치안 상승/하락, 풍작기원, 금·군량 수입 증가/감소, 병사 수입 감소, 금·군량 지출 증가/감소, 파괴공작, 견문 행동력 감소 |

`s8.lua-effect\main.lua` 를 열어 보면 위 효과들이 어떻게 만들어졌는지 그대로 볼 수 있습니다. 새 효과를 만들 때 가장 좋은 참고서입니다. 새 효과는 이 파일 **맨 끝에 이어 쓰면** 됩니다(3절). 위쪽 기존 효과는 고치지 마세요.

---

## 7. 통합치트와 기재 공유하기

통합치트 1.15, 1.17 일반판과 1.17 확장판에서 기재·보주 편집기와 루아 효과 모드를 함께 켜세요. 게임 시작 메뉴에 들어가면 통합치트 기재 편집의 효과 목록에 `(lua) 전투 선공치 [값] 증가`처럼 효과 설명이 표시됩니다. `{value}`는 `[값]`, `{param}`은 `[매개변수]`로 표시하며 설명이 비어 있으면 효과 제목을 사용합니다. 같은 버전이라도 확인된 파일과 해시가 다른 경우에는 목록을 변경하지 않습니다.

통합치트와 함께 사용할 때 자연치유(`daily_recovery`)는 2일차부터 통합치트의 일일 처리 후, `turn_start` 직전에 계산합니다. 병력이 남아 있고 최대 병력보다 적은 부대만 대상입니다. 전의가 기준 이상이면 최대 병력의 지정 비율만큼 회복하며 최대 병력을 넘지 않습니다. 통합치트 자체 회복 효과를 함께 배정하면 그 효과가 적용된 뒤 남은 빈자리에 루아 회복이 적용됩니다.

노드로 만든 효과도 직접 작성한 루아와 같은 시점에 호출됩니다. 통합치트와 함께 쓰면 게임이 간파나 면역을 적용하려는 때에 아래 효과를 평가합니다. 통합치트가 이미 무시한 판정은 그대로 유지합니다. 노드에서 0을 반환하면 기존 판정을 유지하고, 0이 아닌 값을 반환하면 해당 판정을 무시합니다.

| 효과 | 통합치트와 함께 사용할 때의 동작 |
| --- | --- |
| 복병 탐지 (`ambush_detection`) | 복병의 실행 판정과 미리보기, 성공률 예측에서 상대의 간파를 무시할 수 있습니다. |
| 전법 면역 (`tactic_immunity`) | 특정 전법에 대한 면역이 일치하면 해당 효과만 건너뛰고 나머지 면역을 계속 검사합니다. 전법 계통 전체에 대한 면역은 유지합니다. |
| 함정 탐지 (`trap_detection`) | 함정 면역을 직접 검사하는 두 경로에서 수비 측 총대장과 참군의 효과를 평가합니다. 함정 미리보기와 전의 감소는 각각 별도 시점입니다. |

조건부 노드를 통합치트의 고정 효과로 자동 변환하지 않습니다. 예를 들어 전의가 일정 수치 이상일 때만 면역을 무시하도록 만든 노드를 상시 면역 무시로 바꾸면 조건이 사라집니다.

- 두 편집기가 게임 폴더의 `S8RPK_traits_default.json`에 1~202번을 저장합니다. `S8RPK_lua_effect_ids.json`은 효과 번호와 루아 식별자를 연결합니다. 기재를 옮길 때 두 파일을 함께 복사하세요.
- 무장 배정 목록에 표시하려면 첫 번째 효과 칸을 채우고 색상을 지정하세요. 통합치트에서 전체 저장·적용을 누른 다음 우리 편집기를 다시 열면 변경한 기재를 읽습니다. 우리 편집기에서 저장한 뒤에는 통합치트에서 목록 다시 불러오기를 누르세요.
- 확장판에서는 **확장 기재 편집**에서 1001~1300번을 선택해 이름과 효과를 바꿀 수 있습니다. 빈 칸을 선택하면 새 기재를 만들 수 있습니다. 루아 효과도 같은 방식으로 배정합니다. 확장 기재를 옮길 때는 `S8RPK_traits_extra.json`도 함께 복사하세요.
- 이전 변환 자료는 공유 파일에 합치지 않습니다. 게임 폴더의 옛 기재 파일도 이동하지 않습니다.

---

## 8. 고치고 확인하기

- **개발 모드**: 설정 → "모드" 탭에서 개발 모드를 켜면, `main.lua` 를 저장한 뒤 다음 사건(달 변경, 전투 턴, 메뉴 등)에 모드를 다시 불러옵니다. 게임을 껐다 켤 필요가 없습니다.
- **오류 확인**: `s8.lua-effect` 폴더(따로 만든 모드라면 그 폴더)의 `lua.log` 를 보세요. 오류 문구에 `main.lua:(줄,칸)` 이 붙어 어디가 틀렸는지 알려 줍니다.
  - 함수 안의 오류는 기록만 되고 게임은 계속 돕니다.
  - `main.lua` 를 처음 읽다가 난 오류(괄호 빠짐 등)는 모드 전체가 안 켜집니다.
- 정수만 씁니다. `me.gold = 1.5` 처럼 소수를 넣으면 오류입니다. 나눗셈 결과는 `math.floor(...)` 로 감싸세요.
- 범위를 넘는 값은 잘립니다(무력 300 → 255, 금 −1 → 0).

---

## 9. 자주 묻는 문제

| 증상 | 확인할 것 |
|---|---|
| 모드가 하나도 안 켜짐 | .NET 10 Desktop Runtime (Windows x64) 설치 (2-1) |
| 따로 만든 모드가 목록에 없음 | `mod.json` 의 `version` 이 숫자 세 개인지, 쉼표·따옴표가 맞는지, 같은 `id` 의 다른 모드가 있는지 |
| 새 효과가 편집기에 없음 | `s8.lua-effect\lua.log` 의 오류, 기본 효과와 이름이 겹치는지, `main.lua` 가 UTF-8 인지 |
| 넣어 둔 효과가 사라짐 | `id` 를 바꾸거나 생략함, 또는 업데이트로 `main.lua` 가 덮어써짐 (3-4) |
| 칸에 넣었는데 저장이 안 됨 | "결정" 을 누르지 않고 창을 닫음 |
| 효과가 안 걸림 | `e.kind` 철자, 조건, 칸 값(`value`)이 0 인지 |
| 값이 0 아래로 안 내려감 | 공격력·방어력·수입은 0에서 잘립니다 |

---

## 10. AI에게 부탁하는 법

1. **이 글 전체**를 복사해 AI 대화창에 붙여 넣습니다.
2. 이어서 이렇게 씁니다.

```text
위 문서는 삼국지8 리메이크 모드 매니저의 Lua 기재 효과 설명서야.
이 규칙대로 s8.lua-effect 의 main.lua 맨 끝에 붙여 넣을 효과를 만들어 줘.

- 넣을 곳: s8.lua-effect\main.lua 맨 끝에 이어 붙임
- 만들 효과: (예) 비가 오면 궁병의 공격력이 value 만큼 줄고, 대신 방어력이 param 만큼 오른다
- 고유 기재 대사: (예) "활시위가 젖었다!"

조건:
- id 는 "s8.lua-effect.user.영문이름" 으로 고정해 줘
- 기본 효과와 이름이 겹치지 않게 해 줘
- description 에 {value}, {param} 을 넣어 줘
- 문서에 있는 함수와 e.kind 만 써 줘. 없는 값을 지어내지 마
```

3. 나온 코드를 `s8.lua-effect\main.lua` 의 "내가 추가한 효과" 구역 아래에 붙여 넣고 저장 → 게임에서 확인 → 안 되면 `lua.log` 내용을 AI에게 다시 보여 주세요.

> AI가 이 글에 없는 값(예: `unit.attack`, `e.season`)을 지어내는 경우가 있습니다. `lua.log` 에 "없는 값" 오류가 나면 "문서에 있는 값만 써서 다시 만들어 줘" 라고 하세요.

---

문의·제보는 이 글 댓글로 남겨 주세요.
