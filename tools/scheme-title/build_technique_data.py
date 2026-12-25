"""풍운 기법 자료 두 벌을 만든다(처음 한 번 만든 뒤에는 JSON 을 직접 고쳐도 된다).

- technique-balance.json: 기법마다 효과. 원작(삼국지 토탈워) 개혁의 효과를 8 리메이크에서 걸 수 있는 효과로 옮긴다.
- technique-start.json: 시나리오마다 세력(군주 장수 번호)이 이미 개방한 기법.

입력:
- out/reform-original/reform-nodes.ko.json: 원작 효과.
- out/reform-distribution/reform-bloom/nodes.json: 화면에 쓰는 기법과 선행(풍운이 고친 선행 포함).
- 시나리오 목록(scenarios.jsonl): 제목 화면에서 시나리오마다 시작 날짜와 군주·도시를 적은 것.
  python build_technique_data.py <scenarios.jsonl>
"""
import json
import math
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[2]
original = json.loads((root / "out/reform-original/reform-nodes.ko.json").read_text(encoding="utf8"))
records = json.loads((root / "out/reform-distribution/reform-bloom/nodes.json").read_text(encoding="utf8"))
assets = root / "src/scripting/managed/S8.Titles/assets"
requires = {r["Key"]: r["Requires"] for r in records}
names = {r["Key"]: r["Name"].strip() for r in records}


def element(key):
    return key.split("_tech_")[1].split("_")[0]


def tier(key):
    return int(key.split("_tier")[1][0])


# 원작 효과 하나 -> 풍운 효과 목록. 값은 원작 수치를 8 리메이크 규모로 줄인 시험값이다.
def convert(effect, value, key):
    e = effect.replace("3k_main_effect_", "").replace("3k_dlc04_", "")
    if e.startswith("economy_gdp_mod") and "peasantry" in e:
        return [("grain", round(value / 5))]
    if e.startswith("economy_gdp_mod_silk") or e.startswith("economy_gdp_mod_spice"):
        return [("gold", round(value / 20))]
    if e.startswith("economy_gdp_mod"):
        return [("gold", round(value / 5))]
    if e == "economy_trade_power":
        return [("gold", round(value / 10))]
    if e.startswith("province_food_mod"):
        return [("grain", round(value / 10) if value >= 30 else round(value / 8))]
    if e == "force_military_supplies_from_reforms":
        return [("grainUpkeep", -round(value / 2))]
    if e == "province_building_upkeep":
        return [("salary", -round(-value / 8))]
    if e == "character_salary":
        return [("salary", -round(-value / 2))]
    if e == "province_corruption":
        return [("gold", round(-value / 2))] if value < 0 else []
    if e == "province_public_order_technologies":
        return [("publicOrder", 1)]

    if e in ("force_all_campaign_recruitment_cost_all", "province_mustering_speed", "replenishment_technologies",
             "unit_rank_new_recruits_peasants", "progression_limit_army", "province_population_attraction_technologies",
             "retinue_deployment_limit_per_turn"):
        return [("troops", 3)]

    if e == "force_retinue_upkeep":
        return [("grainUpkeep", -4)]
    if e.startswith("deployables"):
        return [("defense", 1, "all", "defending")]
    if e == "unit_stats_unit_xp_mod_fire_units":
        return [("attack", 4, "cavalry")]
    if e == "unit_stats_unit_xp_mod_metal_units":
        return [("attack", 4, "archer")]
    if e == "unit_stats_unit_xp_mod_earth_units":
        return [("attack", 4, "infantry")]
    if e == "force_army_campaign_recruitment_cost_cavalry":
        return [("defense", 3, "cavalry")]
    if e == "force_army_campaign_recruitment_cost_armour":
        return [("defense", 3, "infantry")]
    if e == "force_army_campaign_recruitment_cost_weapon":
        return [("defense", 3, "archer")]
    if e in ("force_all_campaign_movement_range", "force_redeployment_cost"):
        return [("move", 5 if abs(value) < 15 else 10)]
    if e.startswith("undercover_character"):
        return [("research", 3, "scheme")]
    if e.startswith("diplomacy") or e == "3k_main_faction_diplomacy_mod":
        return [("gold", 2)]
    if e in ("politics_assignment_limit", "progression_limit_governor"):
        return [("salary", -4)]
    if e.startswith("province_building_construction"):
        return [("gold", 2)]
    if e == "characters_experience_bonus":
        return [("research", 5)]
    if e == "characters_satisfaction_vanguard_technologies":
        return [("attack", 2)]
    if e == "characters_satisfaction_sentinel_technologies":
        return [("defense", 2)]
    if e == "characters_satisfaction_strategist_technologies":
        return [("research", 4)]
    if e == "characters_satisfaction_champion_technologies":
        return [("attack", 2, "infantry")]
    if e == "characters_satisfaction_commander_technologies":
        return [("defense", 2)]
    if e == "characters_satisfaction_technologies":
        return [("publicOrder", 1)] if value > 0 else []
    if e.startswith("dummy_technologies"):
        return []
    raise SystemExit(f"옮기지 못한 원작 효과: {effect} ({key})")


# 원작이 이름뿐인 표식 효과만 둔 기법: 이름에 맞는 효과를 직접 정한다.
named = {
    "3k_main_tech_earth_tier0_eunuch_secretaries": [("salary", -4)],
    "3k_main_tech_earth_tier1_regular_palace_attendants": [("salary", -4)],
    "3k_main_tech_fire_tier0_regional_commissioners": [("troops", 3)],
    "3k_main_tech_wood_tier0_provincial_iron_tool_forges": [("grain", 3)],
    "3k_main_tech_wood_tier1_agricultural_tax_relief": [("grain", 3), ("publicOrder", 1)],
    # 조조 계통의 대표 기법: 둔전으로 군량을 크게 늘리고 보병이 단단해진다.
    "3k_main_tech_wood_tier3_agricultural_garrisons": [("grain", 6), ("defense", 3, "infantry")],
}

# hid.dll 신병종(17 근위병·18 친위대·19 금위궁·20 호표기). 연 세력은 출진 편제에서 그 병종을 고를 수 있다.
soldier_types = {
    "3k_main_tech_fire_tier3_hereditary_buqu": 17,
    "3k_main_tech_fire_tier2_shock_warfare": 18,
    "3k_main_tech_fire_tier3_extension_of_conscription_period": 19,
    "3k_main_tech_fire_tier3_barded_mounts": 20,
}
assert set(soldier_types) <= set(requires), set(soldier_types) - set(requires)

limits = {"gold": 40, "grain": 40, "troops": 30, "salary": -30, "grainUpkeep": -25, "attack": 15, "defense": 15,
          "move": 20, "research": 40, "publicOrder": 3}

techniques = {}
assert set(named) <= set(requires), set(named) - set(requires)
for record in records:
    key = record["Key"]
    raw = named.get(key)
    if raw is None:
        raw = []
        for item in original[key].get("originalEffects", []):
            raw += convert(item["effect"], item["value"], key)

    merged = {}
    for item in raw:
        kind, value = item[0], item[1]
        troop = item[2] if len(item) > 2 else "all"
        side = item[3] if len(item) > 3 else "any"
        if kind == "publicOrder":
            value = 1
        merged[(kind, troop, side)] = merged.get((kind, troop, side), 0) + value

    effects = []
    for (kind, troop, side), value in merged.items():
        if value == 0:
            continue
        if kind == "publicOrder":
            effects.append({"kind": kind, "amount": min(value, 2)})
            continue

        effect = {"kind": kind, "percent": value}
        if troop != "all":
            effect["troop"] = troop if kind != "research" else None
        if kind == "research" and troop != "all":
            effect = {"kind": kind, "percent": value, "track": troop}
        if side != "any":
            effect["side"] = side
        effects.append({k: v for k, v in effect.items() if v is not None})

    if key in soldier_types:
        effects.append({"kind": "soldierType", "amount": soldier_types[key]})
    if not effects:
        raise SystemExit(f"효과가 없는 기법: {key} {names[key]}")
    techniques[key] = {"name": names[key], "effects": effects}

# 세력 고유 기법(기획서 6.4). 계통 세력만 개방서 한 권으로 연다. 기법 화면 가지에는 없다.
# 사병운용(sun): 징병 확정(1826000)에서 확정된 수의 10%를 그 도시의 사병 위명 장수에게 나눈다(기획서 7.2).
# 장수마다 사병 상한은 그 장수 부대 병사 상한(189DFC0)의 70%. 그림(art)이 생기기 전에는 기법 화면에 나오지 않는다.
# 계통 세력에서는 replaces(계통의 대표 기법) 노드가 이 기법으로 바뀐다. 원소 계통은 대표 기법이 없어 「지역 징병」 자리를 쓴다.
# art 는 기법 화면 그림 폴더(build_unique_nodes.py 가 reform-bloom/unique/<art> 에 만든다).
unique = {
    "s8_unique_tuntian": {"name": "둔전제", "lineage": "cao",
        "replaces": "3k_main_tech_wood_tier3_agricultural_garrisons",
                          "art": "tuntian", "effects": [{"kind": "grain", "percent": 5},
                              {"kind": "soldierType", "amount": 22}],
                          "description": "병사가 둔전을 일구어 스스로 먹을 것을 마련한다. 도시의 군량 수입이 늘어난다. "
                                         "청주 황건의 항복병으로 '청주병'을 편제할 수 있다."},
    "s8_unique_mobilization": {"name": "동원술", "lineage": "yuan", "replaces": "3k_main_tech_fire_tier2_regional_levy",
                               "art": "mobilization",
                               "effects": [{"kind": "troops", "percent": 5}, {"kind": "soldierType", "amount": 23},
                                           {"kind": "soldierType", "amount": 25}],
                               "description": "호족과 명문의 연줄로 장정을 모은다. 도시의 정기 병력 수입이 늘어난다. "
                                              "큰 극을 든 '대극사'와 북방의 '오환돌기'를 편제할 수 있다."},
    "s8_unique_fierce_charge": {"name": "맹습돌격", "lineage": "liang",
        "replaces": "3k_main_tech_fire_tier3_barded_mounts",
                                "art": "shock-charge",
                                "effects": [{"kind": "attack", "percent": 5, "troop": "cavalry", "tactics": [4, 7]},
                                            # 모드가 넓힌 병종 표의 21번(hid.dll 없이 쓴다).
                                            {"kind": "soldierType", "amount": 21}],
                                "description": "서량 기병의 거친 돌격을 다듬는다. 기병이 맹돌과 돌격 전법을 쓸 때 공격치가 오른다. "
                                               "서량의 '서량철기'를 편제할 수 있다."},
    # 한실부흥: 명분은 분기마다 쌓이고, 명분 20마다 비책 준비 점수가 1%씩(최대 5%) 준다(TechniqueBonus 상수).
    "s8_unique_han_restoration": {"name": "한실부흥", "lineage": "liu",
        "replaces": "3k_main_tech_earth_tier3_mandate_of_heaven",
                                  "art": "han-restoration",
                                  "effects": [{"kind": "mandate", "percent": -5},
                                      {"kind": "soldierType", "amount": 26}],
                                  "description": "한 황실을 다시 일으킨다는 대의로 사람을 모은다. 분기마다 세력 명분이 쌓이고, "
                                                 "명분이 높을수록 비책 준비가 빨라진다. 연발 쇠뇌를 든 '원융노병'을 편제할 수 있다."},
    "s8_unique_private_army": {"name": "사병운용", "lineage": "sun",
        "replaces": "3k_main_tech_fire_tier3_hereditary_buqu",
                               "art": "private-army",
                               "effects": [{"kind": "privateShare", "percent": 10, "amount": 70},
                                           {"kind": "soldierType", "amount": 24}],
                               "description": "강동의 호족들이 거느린 부곡을 군의 일부로 삼는다. 징병한 병사의 일부가 "
                                              "사병을 거느린 장수들에게 돌아간다. 단양 출신 정예 '단양병'을 편제할 수 있다."},
    # 창업 세력(시나리오 계통이 없는 세력)은 founder 후보 가운데 하나를 기법 화면에서 열어 고른다.
    # 건물 피해 계산(1E26A10)을 건물 공격 자리(1E19852)에서 부를 때만 줄인다. 수비측 건물, 목적 도시 주인 세력.
    "s8_unique_fortified_hq": {"name": "본진강화", "lineage": "founder",
                               "replaces": "3k_main_tech_fire_tier3_strategic_fortresses",
                               "art": "fortified-hq", "effects": [{"kind": "buildingGuard", "percent": 5}],
                               "description": "새로 일어선 세력은 근거지를 먼저 굳힌다. 성을 지킬 때 아군 방어시설이 "
                                              "받는 피해가 줄어든다."},
    "s8_unique_stratagem_stockpile": {"name": "비책비축", "lineage": "founder",
                                      "replaces": "3k_main_tech_water_tier3_divine_manipultation_of_threads",
                                      "art": "stratagem-stockpile", "effects": [{"kind": "schemeStock", "amount": 1}],
                                      "description": "새로 일어선 세력이 쓸 꾀를 미리 쌓아 둔다. 익힌 비책마다 준비해 둘 수 있는 "
                                                     "재고가 하나씩 늘어난다."},
    # 치안 명령 결과 계산(1798550)에 세력 가산을 건다. 군주의 둔영과 AI 의 치안 명령이 같은 계산을 지난다.
    "s8_unique_benevolent_rule": {"name": "안민정치", "lineage": "founder",
                                  "replaces": "3k_main_tech_wood_tier1_agricultural_tax_relief",
                                  "art": "benevolent-rule",
                                  "effects": [{"kind": "orderRecovery", "percent": 20, "amount": 60}],
                                  "description": "새로 일어선 세력은 먼저 백성을 안심시킨다. 치안이 낮은 도시에서 치안을 "
                                                 "다스리면 더 빨리 회복된다."},
}
assert not set(unique) & set(techniques)
assert all(u["replaces"] in techniques for u in unique.values())
techniques.update(unique)

# Keep the stable troop IDs when regenerating technique data. The runtime draws unlocks from effects.
soldiers = json.loads((assets / "technique-balance.json").read_text(encoding="utf8"))["soldierTypes"]
for technique in techniques.values():
    if technique.get("art") and technique.get("description", "").endswith("편제할 수 있다."):
        technique["description"] = technique["description"].rsplit(". ", 1)[0] + "."

(assets / "technique-balance.json").write_text(
    json.dumps({"limits": limits, "techniques": techniques, "soldierTypes": soldiers}, ensure_ascii=False,
        indent=2) + "\n", encoding="utf8")

# --- 시나리오 시작 기법 ---
WEI = ["wood", "fire", "metal", "earth", "water"]
preferences = {
    **{n: (WEI, "3k_main_tech_wood_tier3_agricultural_garrisons")
        for n in ("조조", "조비", "조예", "조방", "조모", "조환")},
    **{n: (["earth", "water", "fire", "wood", "metal"], "3k_main_tech_earth_tier3_mandate_of_heaven")
        for n in ("유비", "유선")},
    **{n: (["fire", "water", "metal", "wood", "earth"], "3k_main_tech_fire_tier3_hereditary_buqu")
       for n in ("손견", "손책", "손권", "손량", "손휴", "손호")},
    **{n: (["earth", "fire", "wood", "metal", "water"], None) for n in ("원소", "원상", "원담")},
    "원술": (["metal", "earth", "fire", "water", "wood"], None),
    **{n: (["fire", "earth", "metal", "wood", "water"], "3k_main_tech_fire_tier3_barded_mounts")
        for n in ("동탁", "이각")},
    **{n: (["fire", "wood", "metal", "earth", "water"], "3k_main_tech_fire_tier3_barded_mounts")
        for n in ("마등", "마초", "한수")},
    **{n: (["fire", "wood", "earth", "metal", "water"], "3k_main_tech_fire_tier2_shock_warfare")
       for n in ("공손찬", "공손도", "공손강", "공손공", "공손연")},
    "유표": (["water", "wood", "earth", "metal", "fire"], None),
    **{n: (["wood", "metal", "earth", "water", "fire"], None) for n in ("유언", "유장")},
    **{n: (["water", "wood", "earth", "fire", "metal"], "3k_main_tech_water_tier3_way_of_great_peace")
       for n in ("장각", "장로", "장연")},
    "사섭": (["water", "metal", "wood", "earth", "fire"], None),
    "맹획": (["fire", "wood", "earth", "metal", "water"], None),
    "하진": (["earth", "fire", "metal", "wood", "water"], None),
}

# 세력 고유 기법의 계통 표식(기획서 6.3): 시나리오 군주로 정하고, 같은 세력의 군주가 바뀌어도 잇는다.
LINEAGE = {
    **{n: "cao" for n in ("조조", "조비", "조예", "조방", "조모", "조환")},
    **{n: "liu" for n in ("유비", "유선")},
    **{n: "sun" for n in ("손견", "손책", "손권", "손량", "손휴", "손호")},
    **{n: "yuan" for n in ("원소", "원상", "원담")},
    **{n: "liang" for n in ("동탁", "이각", "여포", "마등", "마초")},
}
ROTATION = [["fire", "wood", "metal", "earth", "water"], ["earth", "metal", "wood", "water", "fire"],
            ["wood", "earth", "fire", "water", "metal"], ["metal", "water", "earth", "fire", "wood"]]


def era(year):
    steps = [(184, 0), (185, 1), (189, 2), (192, 3), (196, 4), (200, 6), (205, 8), (210, 10), (215, 12), (220, 14),
             (227, 16), (241, 19), (249, 21), (257, 24), (263, 26)]
    return max(count for start, count in steps if year >= start)


def chain(target, opened):
    """target 을 열기 위해 아직 안 연 선행을 순서대로."""
    out = []

    def visit(key):
        if key in opened or key in out:
            return
        for required in requires[key]:
            visit(required)
        out.append(key)

    visit(target)
    return out


def pick(lord_name, lord_id, count):
    order, signature = preferences.get(lord_name, (ROTATION[lord_id % len(ROTATION)], None))
    opened = []
    if signature and count >= 3:
        path = chain(signature, set(opened))
        if len(path) <= count:
            opened += path

    while len(opened) < count:
        ready = [k for k in requires if k not in opened and all(r in opened for r in requires[k])]
        if not ready:
            break
        ready.sort(key=lambda k: (tier(k), order.index(element(k)) if element(k) in order else 9, k))
        best_rank = min(order.index(element(k)) for k in ready)

        # 같은 단계라면 좋아하는 계열을 먼저, 그래도 두 단계 넘게 깊어지면 얕은 기법을 먼저.
        ready.sort(key=lambda k: (order.index(element(k)) + 2 * tier(k), k))
        opened.append(ready[0])

    return opened


scenarios = {}
for line in Path(sys.argv[1]).read_text(encoding="utf8").splitlines():
    if not line.startswith('{"scenario"'):
        continue
    entry = json.loads(line)
    number = entry["scenario"]
    year, month = number // 1000, number % 100

    # 가상 시나리오(제목 화면 목록 끝의 번호들). 264110 은 실제 시나리오(종회·등애)다.
    virtual = number in (184101, 184201, 184301, 184401, 208101, 192107, 219207, 198101)
    forces = {}
    for ruler in sorted(entry["rulers"], key=lambda r: (-len(r["cities"]), r["id"])):
        cities = len(ruler["cities"])
        count = era(year) + round(2 * math.sqrt(max(0, cities - 1)))
        if cities == 1 and ruler["name"] not in preferences:
            count = max(0, count - 2)
        if number in (184101, 184201, 184301, 184401):
            count = 0
        count = min(count, len(requires))
        forces[str(ruler["id"])] = {"lord": ruler["name"], "opened": pick(ruler["name"], ruler["id"], count)}
        if ruler["name"] in LINEAGE:
            forces[str(ruler["id"])]["lineage"] = LINEAGE[ruler["name"]]

    scenarios[str(number)] = {"name": f"{year}년 {month}월" + (" (가상)" if virtual else ""), "forces": forces}

(assets / "technique-start.json").write_text(
    json.dumps({"scenarios": scenarios}, ensure_ascii=False, indent=1) + "\n", encoding="utf8")
print(len(techniques), "기법,", len(scenarios), "시나리오")
