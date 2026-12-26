namespace S8.LuaHost;

// The Lua face of the SDK. Raw C# functions return (true, ...) or (false, message);
// error() is raised here, in Lua, so the error position is the script line.
internal static class Prelude
{
    public const string Source = """
        local raw = ...

        local function check(ok, ...)
          if not ok then error((...), 3) end
          return ...
        end

        local function wrap(f)
          return function(...) return check(f(...)) end
        end

        -- Valid only while a battle effect runs.
        local unit = setmetatable({}, {
          __index = function(_, k)
            if k == "add_morale" then
              return function(_, amount) return check(raw.unit_morale(amount)) end
            end
            if k == "restore_soldiers" then
              return function(_, amount) return check(raw.unit_restore(amount)) end
            end
            -- heal(amount[, cap]): drops the fraction, applies the cap, skips zero.
            if k == "heal" then
              return function(_, amount, cap)
                amount = math.floor(amount)
                if cap and amount > cap then amount = cap end
                if amount <= 0 then return 0 end
                return check(raw.unit_restore(amount))
              end
            end
            -- A destroyed unit has no wounded to bring back.
            if k == "wounded" then
              local soldiers = check(raw.unit_get("soldiers"))
              if soldiers == 0 then return 0 end
              return math.max(check(raw.unit_get("capacity")) - soldiers, 0)
            end
            return check(raw.unit_get(k))
          end,
          __newindex = function() error("부대 값은 읽기 전용입니다. heal 을 쓰십시오.", 2) end,
        })
        local trait = setmetatable({}, {
          __index = function(_, k)
            if k == "unit" then return unit end
            if k == "show" then return function(_, text) check(raw.trait_show(text)) end end
            return check(raw.trait_get(k))
          end,
        })

        -- battle.units(): every unit of the battle seen from the running effect's unit,
        -- each with add_morale(n). Valid only while a battle effect runs.
        battle = {
          units = function()
            local list = check(raw.battle_units())
            for _, u in ipairs(list) do
              local id = u.id
              u.add_morale = function(_, amount) return check(raw.battle_morale(id, amount)) end
            end
            return list
          end,
        }
        menu = { add = wrap(raw.menu_add) }
        game = setmetatable({
          officer = wrap(raw.officer), city = wrap(raw.city),
          officers = wrap(raw.officers), cities = wrap(raw.cities),
          inspection_cost = wrap(raw.inspection_cost), district_sentiment = wrap(raw.district_sentiment),
        }, {
          __index = function(_, k)
            if k == "player" then return check(raw.player()) end
            if k == "date" then return check(raw.date()) end
          end,
        })
        events = { on = wrap(raw.events_on) }
        -- effect "이름" { description = ..., turn_end = function(unit, value, e) ... end }
        -- Defined once; the trait editor puts it into trait slots with a value.
        -- A handler that returns text shows it as the unit's line.
        -- month_changed = function(officer, value, e) runs each month for every officer
        -- holding the effect; e.city is the officer's own city, e.month the new month.
        local moments = { "turn_start", "unit_action_end", "turn_end" }
        effect = function(name)
          if type(name) ~= "string" then error("효과 이름이 필요합니다.", 2) end
          return function(spec)
            if type(spec) ~= "table" then error("효과 정의 표가 필요합니다.", 2) end
            local handlers = {}
            for i, moment in ipairs(moments) do
              local fn = spec[moment]
              if fn ~= nil and type(fn) ~= "function" then error(moment .. ": 함수가 필요합니다.", 2) end
              handlers[i] = fn and function()
                local line = fn(unit, trait.value, trait)
                if line ~= nil then check(raw.trait_show(tostring(line))) end
              end
            end
            local monthly = spec.month_changed
            if monthly ~= nil and type(monthly) ~= "function" then error("month_changed: 함수가 필요합니다.", 2) end
            local income = spec.city_income
            if income ~= nil and type(income) ~= "function" then error("city_income: 함수가 필요합니다.", 2) end
            local stat = spec.battle_stat
            if stat ~= nil and type(stat) ~= "function" then error("battle_stat: 함수가 필요합니다.", 2) end
            local scheme = spec.scheme
            if scheme ~= nil and type(scheme) ~= "function" then error("scheme: 함수가 필요합니다.", 2) end
            local inspection_cost = spec.inspection_cost
            if inspection_cost ~= nil and type(inspection_cost) ~= "function" then error("inspection_cost: 함수가 필요합니다.", 2) end
            local tactic_receive = spec.tactic_receive
            if tactic_receive ~= nil and type(tactic_receive) ~= "function" then error("tactic_receive: 함수가 필요합니다.", 2) end
            local tactic_uses = spec.tactic_uses
            if tactic_uses ~= nil and type(tactic_uses) ~= "function" then error("tactic_uses: 함수가 필요합니다.", 2) end
            local tactic_environment = spec.tactic_environment
            if tactic_environment ~= nil and type(tactic_environment) ~= "function" then error("tactic_environment: 함수가 필요합니다.", 2) end
            local tactic_area = spec.tactic_area
            if tactic_area ~= nil and type(tactic_area) ~= "function" then error("tactic_area: 함수가 필요합니다.", 2) end
            for _, phase in ipairs({ "mod_p_wind_night", "mod_p_wind_dawn" }) do
              local fn = spec[phase]
              if fn ~= nil and type(fn) ~= "function" then error(phase .. ": 함수가 필요합니다.", 2) end
            end
            check(raw.effect_define(spec.id, name, spec.description, handlers[1], handlers[2], handlers[3], monthly, income, stat, scheme, inspection_cost, tactic_receive, tactic_uses, tactic_environment, tactic_area, spec.mod_p_wind_night, spec.mod_p_wind_dawn))
          end
        end
        log = wrap(raw.log)
        -- 모드마다 따로, 세이브 파일에 함께 남는 값
        save = { get = wrap(raw.save_get), set = wrap(raw.save_set) }
        -- 풍운 값은 그 기능이 처음 들어간 판의 이름으로 묶는다(wind = 바람이 가는 길). 풍운이 없으면 0.
        mod_p = { wind = wrap(raw.wind) }
        """;
}
