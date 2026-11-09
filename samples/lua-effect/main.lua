-- Lua 기재 효과 모드.
-- 효과는 한 번 정의하고, 어느 기재의 몇 번째 칸에 얼마의 값으로 넣을지는 기재 편집기에서 고른다.
-- description 의 {value} 는 칸의 값으로 바뀌어 게임의 기재 설명에 붙는다.
-- 돌려준 문자열은 부대 대사로 뜬다.
effect "부상병 회복" {
  description = "턴이 끝날 때 부상병의 {value}%를 회복한다, 단 최대 3000",

  turn_end = function(unit, value)
    if unit:heal(unit.wounded * value / 100, 3000) > 0 then
      return "부상병을 치료하라!"
    end
  end,
}

-- 내정 효과. 달이 바뀔 때마다 이 효과를 가진 무장마다 불린다.
-- e.city 는 무장의 소속 도시다(다른 도시를 방문 중이어도 바뀌지 않는다).
-- 계절은 1·4·7·10월에 바뀐다.
local function season_start(e)
  return e.month == 1 or e.month == 4 or e.month == 7 or e.month == 10
end

-- 도시 값을 상한과 0 사이에서 더하고, 바꾼 양을 lua.log 에 남긴다.
local function add_city(officer, e, field, delta)
  local city = e.city
  local before = city[field]
  local next = before + delta
  if next < 0 then next = 0 end
  if next > city[field .. "_limit"] then next = city[field .. "_limit"] end
  city[field] = next
  if next == before then return nil end
  log(string.format("%d.%d 기재 %d (무장 %d): %s %s %d -> %d",
    e.year, e.month, e.id, officer.id, city.name, field, before, next))
  return true
end

-- 돌려준 대사는 기재 발동 화면(얼굴, 기재 음성)으로 뜬다.
local city_lines = {
  development = { "올해 농사도 잘 되겠군!", "땅이 황폐해지고 있습니다..." },
  commerce = { "장사가 번창하는구나!", "상인들이 떠나고 있습니다..." },
  defense = { "성벽 보수를 마쳤다!", "성벽이 무너지고 있습니다..." },
  public_order = { "거리가 평온하구나!", "병사들의 행패가 심합니다..." },
}

local seasonal = {
  { "개발", "development" },
  { "상업", "commerce" },
  { "방어", "defense" },
  { "치안", "public_order" },
}
for _, f in ipairs(seasonal) do
  local label, field = f[1], f[2]
  effect ("계절 " .. label .. " 상승") {
    id = "s8.lua-effect.season-" .. field .. "-up",
    description = "계절마다 소속 도시의 " .. label .. " {value} 상승",
    month_changed = function(officer, value, e)
      if season_start(e) and add_city(officer, e, field, value) then
        return city_lines[field][1]
      end
    end,
  }
  effect ("계절 " .. label .. " 하락") {
    id = "s8.lua-effect.season-" .. field .. "-down",
    description = "계절마다 소속 도시의 " .. label .. " {value} 하락",
    month_changed = function(officer, value, e)
      if season_start(e) and add_city(officer, e, field, -value) then
        return city_lines[field][2]
      end
    end,
  }
end

-- 풍작기원. 게임은 7월에 도시마다 한 번 풍작을 굴리고(게임 설정의 확률), 뽑힌 도시는
-- city.harvest 가 1이 되어 그해 군량 수입이 늘어난다. 여기서는 게임이 뽑지 않은 도시에
-- {value}% 확률로 한 번 더 굴린다(게임의 판정 뒤에 돈다, 2026-11-09 확인).
effect "풍작기원" {
  id = "s8.lua-effect.harvest-prayer",
  description = "소속 도시 7월 풍작 확률 {value}% 증가",
  month_changed = function(officer, value, e)
    if e.month ~= 7 then return nil end
    local city = e.city
    if city.harvest == 1 or math.random(100) > value then return nil end
    city.harvest = 1
    log(string.format("%d.%d 풍작기원 (무장 %d): %s 풍작으로 바꿈", e.year, e.month, officer.id, city.name))
    return "올해는 풍년이 들겠구나!"
  end,
}

-- 수입 효과. 게임이 도시 수입(금·군량·병사)을 자기 공식과 기재 보정으로 계산한 직후
-- city_income 이 불리고, 돌려준 값이 그 도시의 수입이 된다(nil 이면 그대로).
-- 분기 정산, 평정의 예상 수입, AI 판단이 모두 같은 계산을 쓰므로 화면 숫자도 함께 바뀐다.
-- e.kind = "gold" | "grain" | "troops", e.amount = 게임이 계산한 수입,
-- e.governor = 그 도시 태수인가, e.role = 직책 번호(4~6 이 군사).
-- 같은 효과를 가진 무장이 여럿이면 게임처럼 가장 크게 바꾼 하나만 적용된다.
local function governor_or_strategist(e)
  return e.governor or (e.role >= 4 and e.role <= 6)
end

local income = {
  { "금 수입 증가", "gold-income-up", "gold", "금 수입", 1, true },
  { "군량 수입 증가", "grain-income-up", "grain", "군량 수입", 1, true },
  { "금 수입 감소", "gold-income-down", "gold", "금 수입", -1, false },
  { "군량 수입 감소", "grain-income-down", "grain", "군량 수입", -1, false },
  { "병사 수입 감소", "troop-income-down", "troops", "병사 수입", -1, false },
}
for _, f in ipairs(income) do
  local name, id, kind, label, sign, governor_only = table.unpack(f)
  effect (name) {
    id = "s8.lua-effect." .. id,
    description = (governor_only and "태수, 군사일 경우 " or "") .. "소속 도시 " .. label .. " {value}% " ..
      (sign > 0 and "증가" or "감소"),
    city_income = function(officer, value, e)
      if e.kind ~= kind or (governor_only and not governor_or_strategist(e)) then return nil end
      return math.floor(e.amount * (100 + sign * value) / 100)
    end,
  }
end

-- 지출 효과. e.kind 가 "salary" 이면 그 도시 무장 한 명의 봉록(금 지출은 이것을 더한 것),
-- "grain_upkeep" 이면 7월 정산 때 병사가 먹는 군량이다.
local upkeep = {
  { "금 지출 감소", "gold-upkeep-down", "salary", "금 지출", -1, true },
  { "금 지출 증가", "gold-upkeep-up", "salary", "금 지출", 1, false },
  { "군량 지출 감소", "grain-upkeep-down", "grain_upkeep", "군량 지출", -1, true },
  { "군량 지출 증가", "grain-upkeep-up", "grain_upkeep", "군량 지출", 1, false },
}
for _, f in ipairs(upkeep) do
  local name, id, kind, label, sign, governor_only = table.unpack(f)
  effect (name) {
    id = "s8.lua-effect." .. id,
    description = (governor_only and "태수, 군사일 경우 " or "") .. "소속 도시 " .. label .. " {value}% " ..
      (sign > 0 and "증가" or "감소"),
    city_income = function(officer, value, e)
      if e.kind ~= kind or (governor_only and not governor_or_strategist(e)) then return nil end
      return math.floor(e.amount * (100 + sign * value) / 100)
    end,
  }
end

-- 전투 능력치 효과. 게임이 부대의 최종 공격력(e.kind = "attack")이나 방어력("defense")을
-- 자기 공식과 기재 보정으로 계산한 직후 battle_stat 이 불리고, 돌려준 수만큼 더해진다
-- (nil 이나 0 이면 그대로). 부대 하나에서 같은 효과는 한 번만 적용된다.
-- e.amount = 게임이 계산한 값, e.morale = 전의, e.soldiers / e.capacity = 병력 / 최대 병력.
effect "공격력 증가" {
  id = "s8.lua-effect.attack-up",
  description = "출진시 공격력 {value} 상승",
  battle_stat = function(officer, value, e)
    if e.kind == "attack" then return value end
  end,
}

effect "수비측 공격력 증가" {
  id = "s8.lua-effect.defending-attack-up",
  description = "수비측으로 출진 시 공격력 {value} 상승",
  battle_stat = function(officer, value, e)
    if e.kind == "attack" and e.defending then return value end
  end,
}

effect "방어력 증가" {
  id = "s8.lua-effect.defense-up",
  description = "출진시 방어력 {value} 상승",
  battle_stat = function(officer, value, e)
    if e.kind == "defense" then return value end
  end,
}

effect "방어력 감소" {
  id = "s8.lua-effect.defense-down",
  description = "출진시 방어력 {value} 하락",
  battle_stat = function(officer, value, e)
    if e.kind == "defense" then return -value end
  end,
}

effect "결사 방어" {
  id = "s8.lua-effect.last-stand-defense",
  description = "병력이 절반 이하일 경우 방어력 {value} 상승",
  battle_stat = function(officer, value, e)
    if e.kind == "defense" and e.soldiers * 2 <= e.capacity then return value end
  end,
}

effect "고양 공격" {
  id = "s8.lua-effect.high-morale-attack",
  description = "전의 90 이상이면 공격력 {value} 상승",
  battle_stat = function(officer, value, e)
    if e.kind == "attack" and e.morale >= 90 then return value end
  end,
}

-- e.opponent: 교전 상대 부대(공격이면 맞는 쪽, 방어면 때리는 쪽). 상대가 없는 계산이면 nil.
-- e.opponent.officers[1] 이 상대 대장이고, 무장처럼 strength 같은 값을 읽을 수 있다.
-- 부대의 무력은 그 부대 무장 가운데 가장 높은 무력으로 본다.
effect "약자 공격" {
  id = "s8.lua-effect.prey-on-weak",
  description = "상대 부대 최고 무력이 85 미만이면 병종 전법 공격력 {value} 증가",
  battle_stat = function(officer, value, e)
    if e.kind ~= "attack" or e.tactic_kind < 1 or e.tactic_kind > 4 or not e.opponent then return nil end
    local strongest
    for _, member in ipairs(e.opponent.officers) do
      strongest = math.max(strongest or 0, member.strength)
    end
    if strongest and strongest < 85 then return value end
  end,
}

-- 지형·병종·전법. e.terrain = 부대가 선 칸의 지형(1 가도 2 평지 3 황무지 4 초원 5 삼림 6 습지
-- 7 산 8 강 9 호수 10 다리 11 도하구 12 암석), e.troop = 병종(1~4 보병 5~8 기병 9~12 궁병
-- 13~16 함선), e.tactic = 이번 교전의 전법 번호(일반 공격이면 0), e.tactic_kind = 그 계통
-- (1 보병계 2 기병계 3 궁병계 4 함선계 5 군략계 6 보조계 7 둔갑계 8 병기계).
-- e.opponent 에도 terrain, troop 이 있다.
local rough = { [5] = true, [7] = true, [12] = true }
effect "험지 공격" {
  id = "s8.lua-effect.rough-terrain-attack",
  description = "산지, 삼림, 암석에서 공격력 {value} 증가",
  battle_stat = function(officer, value, e)
    if e.kind == "attack" and rough[e.terrain] then return value end
  end,
}

effect "뱃멀미" {
  id = "s8.lua-effect.seasick",
  description = "함선 탑승시 방어력 {value} 감소",
  battle_stat = function(officer, value, e)
    if e.kind == "defense" and e.troop >= 13 and e.troop <= 16 then return -value end
  end,
}

local function weak_to(kind)
  return function(officer, value, e)
    if e.kind == "defense" and e.tactic_kind == kind then return -value end
  end
end

effect "궁병계 약점" {
  id = "s8.lua-effect.weak-to-archers",
  description = "궁병계 전법에 당할 때 방어력 {value} 하락",
  battle_stat = weak_to(3),
}

effect "군략계 약점" {
  id = "s8.lua-effect.weak-to-strategy",
  description = "군략계 전법에 당할 시 방어력 {value} 하락",
  battle_stat = weak_to(5),
}

-- 화시, 화전, 폭선, 열화.
local fire = { [13] = true, [16] = true, [20] = true, [21] = true }
effect "불 약점" {
  id = "s8.lua-effect.weak-to-fire",
  description = "불계열 전법에 당할 때 방어력 {value} 하락",
  battle_stat = function(officer, value, e)
    if e.kind == "defense" and fire[e.tactic] then return -value end
  end,
}

-- e.allies / e.enemies = 병력이 남은 아군(자신 포함) / 적군 부대 수, e.defending = 수비측인가.
effect "수적 우세 공격" {
  id = "s8.lua-effect.outnumber-attack",
  description = "아군부대가 적부대 수 이상일 경우 공격력 {value} 증가",
  battle_stat = function(officer, value, e)
    if e.kind == "attack" and e.enemies > 0 and e.allies >= e.enemies then return value end
  end,
}

-- e.weather = 날씨(0 맑음, 1 흐림, 2 비, 3 호우, 4 눈), e.wind = 바람 세기(0 없음 ~ 3),
-- e.wind_direction = 풍향(0 북, 1 북동, 2 남동, 3 남, 4 남서, 5 북서, 바람이 없으면 255).
effect "강풍 공격" {
  id = "s8.lua-effect.wind-attack",
  description = "바람 2단계에서 공격 {value}, 3단계에서 더 크게 증가",
  battle_stat = function(officer, value, e)
    if e.kind ~= "attack" then return nil end
    if e.wind == 2 then return value end
    if e.wind >= 3 then return math.floor(value * 5 / 3) end
  end,
}

effect "우천 방어" {
  id = "s8.lua-effect.rain-defense",
  description = "비가 올때 방어력 {value}, 호우시 더 크게 증가",
  battle_stat = function(officer, value, e)
    if e.kind ~= "defense" then return nil end
    if e.weather == 2 then return value end
    if e.weather == 3 then return math.floor(value * 5 / 3) end
  end,
}

-- 전의 효과. unit.morale = 전의, unit:add_morale(n) = 전의를 바꾼다(게임처럼 증감 연출이 뜬다).
-- unit.destroyed = 지난 전투 사건 뒤로 병력이 0이 된 적 부대 수. 행동 끝(unit_action_end)
-- 에서는 이 부대의 행동이 격파한 적 부대 수다.
-- battle.units() = 전투의 모든 부대(ally 같은 편, self 자기 자신, distance 육각 칸 거리),
-- 저마다 add_morale 이 있다.
effect "자신감" {
  id = "s8.lua-effect.confidence",
  description = "적 부대 격파 시 자신의 전의 {value} 증가",
  unit_action_end = function(unit, value)
    if unit.destroyed > 0 and unit:add_morale(value * unit.destroyed) > 0 then
      return "이 기세로 밀어붙인다!"
    end
  end,
}

effect "사기발호" {
  id = "s8.lua-effect.rally",
  description = "적 부대 격파 시 아군 전체 전의 {value} 증가",
  unit_action_end = function(unit, value)
    if unit.destroyed == 0 then return nil end
    local raised = 0
    for _, u in ipairs(battle.units()) do
      if u.ally and u.soldiers > 0 then raised = raised + u:add_morale(value * unit.destroyed) end
    end
    if raised > 0 then return "모두 힘을 내라! 적이 무너진다!" end
  end,
}

effect "난폭" {
  id = "s8.lua-effect.brutal",
  description = "전의가 70 미만이면 매 턴 주변 아군 전의 {value} 감소",
  turn_start = function(unit, value)
    if unit.soldiers == 0 or unit.morale >= 70 then return nil end
    local lowered = 0
    for _, u in ipairs(battle.units()) do
      if u.ally and not u.self and u.soldiers > 0 and u.distance <= 1 then
        lowered = lowered - u:add_morale(-value)
      end
    end
    if lowered > 0 then return "꾸물대지 마라!" end
  end,
}

-- 이동 효과. battle_stat 은 게임이 부대가 갈 수 있는 곳을 찾기 직전에도 불린다(e.kind = "move").
-- e.amount = 이동 예산(전투에서는 모든 병종이 60), e.step_cost = 그 병종이 평지 한 칸에 쓰는 비용
-- (기병 6, 보병 8 쯤). 돌려준 수를 예산에 더한다. 낙마는 평지 칸 수 × step_cost 를 빼므로
-- 칸 비용이 큰 산·숲에서는 덜 줄거나 그대로다(게임의 이동 규칙과 같은 포인트 단위).
effect "낙마" {
  id = "s8.lua-effect.fall-from-horse",
  description = "기병 지휘 시 이동력 감소(평지 기준 {value}칸)",
  battle_stat = function(officer, value, e)
    if e.kind ~= "move" or e.troop < 5 or e.troop > 8 then return nil end
    return -value * e.step_cost
  end,
}

effect "염상 피해 증가" {
  id = "s8.lua-effect.burn-damage-up",
  description = "염상으로 입는 병력 피해 {value}% 증가",
  battle_stat = function(officer, value, e)
    if e.kind == "burn_damage" then return math.floor(e.amount * value / 100) end
  end,
}

effect "받는 전법 차단" {
  id = "s8.lua-effect.block-tactic",
  description = "전법 번호 {value}의 효과를 받지 않음",
  tactic_receive = function(officer, value, e)
    if e.tactic == value then return false end
  end,
}

effect "전법 사용 횟수 제한" {
  id = "s8.lua-effect.disable-tactic",
  description = "전법 번호 {value}의 시작 사용 횟수 0회",
  tactic_uses = function(officer, value, e)
    if e.tactic == value then return 0 end
  end,
}

effect "대군사" {
  id = "s8.lua-effect.grand-strategist",
  description = "군략·둔갑 전법의 지형·날씨 제약 해제(낙뢰 제외, 염상 지형 제약 유지)",
  tactic_environment = function(officer, value, e)
    return e.tactic ~= 35 and (e.tactic_kind == 5 or e.tactic_kind == 7)
  end,
}

effect "파괴공작" {
  id = "s8.lua-effect.saboteur",
  description = "파괴·선동 효과 {value}% 증가",
  scheme = function(officer, value, e)
    return math.floor(e.amount * value / 100)
  end,
}

effect "견문 행동력 감소" {
  id = "s8.lua-effect.inspection-cost-down",
  description = "견문에 필요한 행동력 {value} 감소",
  inspection_cost = function(officer, value, e)
    return -value
  end,
}
