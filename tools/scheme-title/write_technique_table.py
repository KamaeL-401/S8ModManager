"""풍운 기법 노드별 효과를 md 표로 적는다.

python tools/scheme-title/write_technique_table.py <nodes.json> <technique-balance.json> <출력.md>
"""
import json
import re
import sys

CATEGORY = {"wood": "농업 개혁", "metal": "기반시설과 경제", "earth": "행정 개혁",
            "fire": "군사 정책", "water": "철학과 교역"}
ORDER = ["earth", "fire", "metal", "water", "wood"]
TROOP = {"infantry": "보병 ", "cavalry": "기병 ", "archer": "궁병 ", "ship": "수군 "}
SIDE = {"defending": "수비 시 ", "attacking": "공격 시 "}
TRACK = {"scheme": "비책 연구", "guard": "방책 연구", "technique": "공방 연구"}
SOLDIER = {17: "근위병", 18: "친위대", 19: "금위궁", 20: "호표기"}
LIMIT_NAME = {"gold": "도시 금 수입", "grain": "도시 군량 수입", "troops": "도시 병력 수입",
              "salary": "장수 봉록", "grainUpkeep": "병량 소비", "attack": "공격", "defense": "방어",
              "move": "부대 이동력", "research": "고급 연구 점수", "publicOrder": "매달 도시 치안"}


def signed(value):
    return f"+{value}" if value > 0 else str(value)


# TechniqueText.Describe 와 같은 문구.
def describe(effect):
    kind = effect["kind"]
    percent = effect.get("percent", 0)
    troop = TROOP.get(effect.get("troop", "all"), "")
    side = SIDE.get(effect.get("side", "any"), "")

    return {
        "gold": f"도시 금 수입 {signed(percent)}%",
        "grain": f"도시 군량 수입 {signed(percent)}%",
        "troops": f"도시 병력 수입 {signed(percent)}%",
        "salary": f"장수 봉록 {signed(percent)}%",
        "grainUpkeep": f"병량 소비 {signed(percent)}%",
        "attack": f"{side}{troop}공격 {signed(percent)}%",
        "defense": f"{side}{troop}방어 {signed(percent)}%",
        "move": f"부대 이동력 {signed(percent)}%",
        "research": f"{TRACK.get(effect.get('track'), '고급 연구')} 점수 {signed(percent)}%",
        "publicOrder": f"매달 도시 치안 +{effect.get('amount', 0)}",
        "soldierType": f"출진 병종 「{SOLDIER.get(effect.get('amount'), '?')}」 편제",
    }[kind]


def main(nodes_path, balance_path, output_path):
    nodes = json.load(open(nodes_path, encoding="utf8"))
    balance = json.load(open(balance_path, encoding="utf8"))
    techniques = balance["techniques"]
    for node in nodes:
        node["Name"] = node["Name"].strip()
    names = {node["Key"]: node["Name"] for node in nodes}
    lines = ["# 풍운 기법 노드별 효과", "",
             "`technique-balance.json` 과 기법 화면 노드(`reform-bloom/nodes.json`)에서 뽑은 표다. "
             "수치를 고치면 `python tools/scheme-title/write_technique_table.py` 로 다시 뽑는다.", "",
             f"노드 {len(nodes)}개. 효과는 세력 단위로 걸리며, 같은 종류는 더한 뒤 아래 한도에서 자른다.", "",
             "## 종류별 합계 한도", "", "| 종류 | 한도 |", "|---|---|"]

    for kind, limit in balance["limits"].items():
        unit = "" if kind == "publicOrder" else "%"
        lines.append(f"| {LIMIT_NAME.get(kind, kind)} | {signed(limit)}{unit} |")

    lines.append("")
    lines.append("출진 병종 편제 효과는 hid.dll 의 신병종(`bBattleUnit`)이 켜져 있을 때만 걸린다.")
    lines.append("")

    def tier(key):
        found = re.search(r"_tier(\d+)_", key)
        return int(found.group(1)) if found else 9

    for family in ORDER:
        group = sorted((node for node in nodes if f"_tech_{family}_" in node["Key"]),
                       key=lambda node: (tier(node["Key"]), node["Name"]))
        if not group:
            continue
        lines += [f"## {CATEGORY[family]} ({len(group)}개)", "",
                  "| 단계 | 기법 | 효과 | 선행 기법 |", "|---|---|---|---|"]

        for node in group:
            effects = techniques.get(node["Key"], {}).get("effects", [])
            text = "<br>".join(describe(effect) for effect in effects) or "(효과 없음)"
            requires = ", ".join(names.get(key, key) for key in (node.get("Requires") or [])) or "—"
            lines.append(f"| {tier(node['Key'])} | {node['Name']} | {text} | {requires} |")

        lines.append("")

    missing = [node["Name"] for node in nodes if node["Key"] not in techniques]
    if missing:
        lines += ["## 효과 표에 없는 노드", "", ", ".join(missing), ""]
    open(output_path, "w", encoding="utf8", newline="\n").write("\n".join(lines))


if __name__ == "__main__":
    main(*sys.argv[1:4])
