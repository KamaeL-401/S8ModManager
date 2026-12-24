-- 계절·신분 배경 모드. 원작: 핀리도리 님의 SAN8R_SeasonBg (이식·재배포 허락 받음).
-- 1) 교류 상대나 연의전·이벤트 장면의 배경을 신분과 관작에 따라 바꾼다.
-- 2) 가을·겨울에는 배경을 계절 그림(66~99번)으로 바꾼다. 그림은 files\ 에 있고,
--    모드를 켜면 매니저가 다음 게임 시작 때 게임 그림 꾸러미에 붙인다(끄면 되돌린다).

-- 규칙 하나: { 신분, 바꿀 배경 } 또는 { 신분, 바꿀 배경, 계급 최소, 계급 최대 }.
-- 위에서부터 계급 범위가 맞는 규칙을 먼저 찾고, 없으면 범위 없는 규칙을 쓴다.

-- 도시를 방문해 만나는 상대의 신분별 배경 (원본 visitmap)
local visit = {
  { 1, 37 }, { 2, 36 }, { 3, 36 }, { 4, 35 }, { 5, 35 }, { 6, 35 },
  { 7, 35, 1, 7 }, { 7, 34 }, { 10, 33 },
}

-- 장면표의 34번 배경을 주인공 신분에 따라 (원본 rankmap 34)
local scene34 = {
  { 1, 37 }, { 2, 36 }, { 3, 36 }, { 4, 35 }, { 5, 35 }, { 6, 35 },
  { 7, 35, 1, 7 }, { 10, 33 },
}

-- 군주의 관작: 1 황제 → 39번(황궁), 2 왕 → 38번 (원본 kanmap)
local titles = { [1] = 39, [2] = 38 }

-- 계절 그림: [원래 배경] = { 가을, 겨울 } (원본 seasonbg)
local seasons = {
  [33] = { 66, 71 }, [34] = { 67, 72 }, [35] = { 68, 73 }, [36] = { 69, 74 }, [37] = { 70, 75 },
  [5] = { 76, 77 }, [17] = { 78, 79 }, [18] = { 80, 81 }, [13] = { 82, 83 }, [20] = { 84, 85 },
  [19] = { 86, 87 }, [43] = { 88, 89 }, [44] = { 90, 91 }, [45] = { 92, 93 }, [40] = { 94, 95 },
  [41] = { 96, 97 }, [42] = { 98, 99 },
}
local fall = { from = 7, to = 9 }     -- 원본 seasonmonths fall 7 9
local winter = { from = 10, to = 12 } -- 원본 seasonmonths winter 10 12

-- 이 도시에 있을 때는 계절 그림을 쓰지 않는다: 31 영창, 49 건녕, 50 운남, 51 교지.
-- 원본과 같이 주인공이 지금 머무는 도시를 본다.
local no_season_cities = { [31] = true, [49] = true, [50] = true, [51] = true }

local function pick(rules, e)
  if e.role == 1 and e.title and titles[e.title] then
    return titles[e.title]
  end
  for _, r in ipairs(rules) do
    if r[1] == e.role and r[3] and e.rank and e.rank >= r[3] and e.rank <= r[4] then
      return r[2]
    end
  end
  for _, r in ipairs(rules) do
    if r[1] == e.role and not r[3] then
      return r[2]
    end
  end
end

-- 계절 그림은 배경 번호를 바꾸지 않고, 그 배경 자리에 그림만 바꿔 보인다(원본 resswap).
local function season(background, e)
  local pair = seasons[background]
  if not pair or (e.player_city and no_season_cities[e.player_city]) then return nil end
  if e.month >= fall.from and e.month <= fall.to then return pair[1] end
  if e.month >= winter.from and e.month <= winter.to then return pair[2] end
end

events.on("background", function(e)
  -- 달이 바뀔 때 배경마다 한 번씩 묻는다: 그 배경 자리에 보일 계절 그림만 답한다.
  if e.scene == "picture" then return nil, season(e.original, e) end
  local chosen
  if e.scene == "talk" then
    -- 원본과 같이 두 번째 교류 배경 묶음(33·34·36)일 때만 신분으로 바꾼다.
    if e.alternate then chosen = pick(visit, e) end
  elseif e.original == 34 then
    chosen = pick(scene34, e)
  end
  local background = chosen or e.original
  local picture = season(background, e)
  if background ~= e.original or picture then return background, picture end
end, { picture_ids = seasons })
