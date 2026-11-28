"""Readable predicates for verified operand layouts. Negation and grouping stay with the caller."""
import argparse
import csv
import functools
import json
import zlib
from pathlib import Path


DATA = Path(__file__).with_name("data")
CMP = ("미만", "이하", "동일", "이상", "초과")
# Display templates for these operations are indexed by condition_templates.csv.
# Subject positions include only officers/faction rulers, never cities or values.
PEOPLE = {
    200: range(8), 210: (0,), 212: (0,), 220: (0,), 225: (0,), 228: (0, 1),
    440: (0, 1), 450: (0,), 625: (0, 1), 630: (0,), 635: (0, 1), 650: (0,),
    680: (0,), 690: (0, 1), 703: (0,), 705: (0,), 730: (0,), 1100: (0,), 1332: (0,),
}


def build_names(game):
    from extract_catalog import u16, u32, unpack_names

    ids = set()
    def collect(node):
        op, _, args, *children = node
        ids.update(args[j] for j in PEOPLE.get(op, ()) if j < len(args) and args[j] > 0)
        if children:
            for child in children[0]:
                collect(child)
    for line in (DATA / "event_programs.jsonl").read_text(encoding="utf-8").splitlines():
        for root in json.loads(line)["gates"]:
            collect(root)
    sets = {}
    for edition, suffix, province0, status0 in (("pk", "_PK", 14277, 19399), ("base", "", 13955, 19077)):
        fixed = zlib.decompress((game / f"0010{suffix}" / "fixdata.bin").read_bytes()[20:])
        text = unpack_names(game / f"0001{suffix}_KR" / "data_msg.bin")
        people = {}
        for i in range(u32(fixed, 4)):
            pos = 8 + 65 * i
            officer = u16(fixed, pos)
            if officer in ids:
                name = text[u16(fixed, pos + 2)] + text[u16(fixed, pos + 4)]
                if name:
                    people[str(officer)] = name
        sets[edition] = {"officer": people, "city": text[9026:9026 + 52],
                         "province": text[province0:province0 + 18], "rank": text[status0:status0 + 15]}
        if (sets[edition]["city"][3], sets[edition]["province"][6], sets[edition]["rank"][10]) != ("계", "연주", "재야"):
            raise ValueError(f"Unknown {edition} name dictionary")
    # Store two dictionaries only when a localized name actually differs by edition.
    base = sets.pop("base")
    sets["base_changes"] = {
        "officer": {k: base["officer"].get(k) for k in sorted(base["officer"].keys() | sets["pk"]["officer"].keys())
                    if sets["pk"]["officer"].get(k) != base["officer"].get(k)},
        **{k: value for k, value in base.items() if k != "officer" and sets["pk"][k] != value}
    }
    (DATA / "condition-names.json").write_text(
        json.dumps(sets, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")


@functools.lru_cache(maxsize=2)
def dictionary(edition):
    source = json.loads((DATA / "condition-names.json").read_text(encoding="utf-8"))
    names = source["pk"]
    if edition in ("base", "기본판"):
        for key, values in source["base_changes"].items():
            if key == "officer":
                names[key].update(values)
            else:
                names[key] = values
    return names


@functools.lru_cache(maxsize=4)
def chronicle_titles(edition, group):
    wanted = "기본판" if edition in ("base", "기본판") else "PK"
    table, field = ("chronicle-groups.csv", "묶음") if group else ("chronicle-events.csv", "사건")
    with (DATA / table).open(encoding="utf-8-sig", newline="") as stream:
        return {int(row[f"{field}_ID"]): row[f"{field}명"] for row in csv.DictReader(stream)
                if row["판본"] == wanted}


def describe(op, args, *, edition="pk", negated=False):
    """Return a positive operand for the lookup tree's NOT wrapper, or None for unknown layouts."""
    edition = edition.lower()
    names = dictionary(edition)
    a = args
    def person(i):
        return names["officer"].get(str(i)) or {9001: "주인공", 9002: "주인공의 군주",
                                                9051: "주인공"}.get(i) or f"무장 참조 {i}"
    def force(i):
        return "주인공 세력" if i == 9050 else person(i) + " 세력"
    def place(table, i):
        return names[table][i] if 0 < i < len(names[table]) else None
    def compare(i, value):
        return f"{value} {CMP[i]}" if 0 <= i < len(CMP) else f"{value} (비교값 {i})"

    if op == 5 and len(a) == 1:
        return f"현재 월에서 {a[0]}개월 뒤로 기한 설정"
    if op == 100 and len(a) == 2:
        return "시나리오 개시 후 경과 기간 " + compare(a[0], f"{a[1]}개월")
    if op in (115, 120) and len(a) == 3:
        # 0x1B80725 indexes the group directly. 0x1B7FE79 first adds 501.
        group = op == 115
        ref = a[0] if group else a[0] + 501
        title = chronicle_titles(edition, group).get(ref) or str(ref)
        what = "연의전 완료" if group else "사건 실행"
        return f"「{title}」 {what} 후 경과 기간 {compare(a[1], f'{a[2]}개월')}"
    if op == 200 and len(a) == 9:
        # 0x1B7BB80 compares the number of rulers with the number of subjects.
        # For a negated predicate 0x1B7BB96 instead checks whether any ruler exists.
        subjects = [person(i) for i in a[:8] if i]
        if subjects:
            s = "·".join(subjects)
            qualifier = (" 중 한 명 이상의 세력이 존재" if negated else "의 세력이 모두 존재")
            return (s + (" 세력이 존재" if len(subjects) == 1 else qualifier)
                    + (" (방랑군 포함)" if a[8] else ""))
    if op == 205 and len(a) == 2:
        return "세력 수 " + compare(a[0], a[1])
    if op == 210 and len(a) == 3:
        return f"{force(a[0])}의 지배 도시 수 {compare(a[1], a[2])}"
    if op == 212 and len(a) == 4 and (province := place("province", a[1])):
        return f"{force(a[0])}의 {province} 내 지배 도시 수 {compare(a[2], a[3])}"
    if op == 220 and len(a) == 8 and sum(bool(i) for i in a[1:]) == 1 and (city := place("city", a[1])):
        return f"{force(a[0])}의 {city} 지배"
    if op == 225 and len(a) == 3 and (city := place("city", a[1])):
        return f"{force(a[0])}의 지배 도시가 {city}{' 또는 그 인접 도시' if a[2] else '의 인접 도시'} 포함"
    if op in (228, 440, 635) and len(a) == 2:
        if op == 635:
            return f"{person(a[0])}·{person(a[1])}의 소속 세력이 같음"
        return f"{force(a[0])}·{force(a[1])}" + ("의 도시가 인접" if op == 228 else " 간 동맹 성립")
    if op == 450 and len(a) == 1:
        return f"{force(a[0])}에 대항하는 연합 존재"
    if op == 625 and len(a) == 3 and a[2] == 0:
        return f"{person(a[0])}의 소속이 {force(a[1])}"
    if op == 630 and len(a) == 2:
        return f"{person(a[0])}에게 소속 세력이 있음" + (" (방랑군 제외)" if a[1] else "")
    if op == 650 and len(a) == 2 and (rank := place("rank", a[1])):
        return f"{person(a[0])}의 신분이 {rank}"
    if op == 680 and len(a) == 2 and (city := place("city", a[1])):
        # 0x1B6B520 resolves the city from its 51-entry table. 0x1B6B576 compares
        # it with person +0x20, the person's affiliated city.
        return f"{person(a[0])}의 소속 도시가 {city}"
    if op == 690 and len(a) == 3 and a[2] == 1:
        return f"{person(a[0])}·{person(a[1])}가 의형제 관계"
    if op == 703 and len(a) == 2 and a[1] > 0:
        return f"{person(a[0])}의 의형제 빈칸 {a[1]}개 이상"
    if op == 705 and len(a) == 1:
        return f"{person(a[0])}의 배우자 칸이 비어 있음"
    if op == 730 and len(a) == 4 and a[1] in (1, 2, 4):
        fame = {1: "무명", 2: "문명", 4: "악명"}[a[1]]
        return f"{person(a[0])}의 {fame} {compare(a[2], a[3])}"
    if op == 1100 and len(a) == 1:
        return f"주인공 무장이 {person(a[0])}"
    if op in (1330, 1332) and len(a) == (1 if op == 1330 else 2) and 0 <= a[-1] <= 3:
        emperor = ("후한 황제", "영제", "소제", "헌제")[a[-1]]
        return f"{emperor} 재위" if op == 1330 else f"{force(a[0])}의 {emperor} 옹립"
    if op in (130, 133) and len(a) == 3 and 1 <= a[1] <= 12 and 0 <= a[2] <= 4:
        date = f"{a[0]}년 {a[1]}월"
        when = (" 전", " 또는 이전", "과 같음", " 또는 이후", " 후")[a[2]]
        return ("현재 날짜 " if op == 130 else "시나리오 개시 날짜 ") + date + when
    return None


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Rebuild localized predicate names from local game records.")
    parser.add_argument("game", type=Path)
    build_names(parser.parse_args().game)
