"""Assemble the PK event guide from the research tables. Does not require a game installation."""
import collections
import csv
import json
from pathlib import Path

from condition_labels import describe

DATA = Path(__file__).resolve().with_name("data")


def rows(name):
    with (DATA / name).open(encoding="utf-8-sig", newline="") as f:
        yield from csv.DictReader(f)


def unique_lines(seq):
    return "\n".join(dict.fromkeys(s for s in seq if s))


def condition(node, depth=0):
    op, neg, args, *nested = node
    label = describe(op, args, edition="pk", negated=bool(neg))
    labels = {99998: "모두 충족", 99999: "하나 이상 충족", 99997: "아래 조건을 모두 만족하는 무장이 존재",
              99995: "아래 조건을 모두 만족하는 무장 수를 비교",
              99980: "주인공 무장에 따른 하위 조건", 99985: "주인공 세력에 따른 하위 조건",
              99990: "주인공 신분에 따른 하위 조건", 99992: "게임 설정에 따른 하위 조건"}
    if op in labels:
        label = labels[op] + (f" {args}" if args else "")
    if not label:
        label = f"명령 {op}({', '.join(map(str, args))})"
    if neg:
        label = ("[적용 범위 부호 1] " if op in (99980, 99985, 99990, 99992) else "[부정] ") + label
    yield "  " * depth + label
    if nested:
        for child in nested[0]:
            yield from condition(child, depth + 1)


def main():
    programs, scenes, dialogues = {}, collections.defaultdict(list), collections.defaultdict(list)
    summaries, results, run_results, deadlines = (collections.defaultdict(list) for _ in range(4))
    scene_deadlines = collections.defaultdict(list)
    with (DATA / "event_programs.jsonl").open(encoding="utf-8") as source:
        for line in source:
            p = json.loads(line)
            if p["edition"] == "pk":
                programs.setdefault(p["event"], []).append(p)
    for r in rows("event_scenes.csv"):
        if r["edition"] == "pk":
            scenes[int(r["event"])].append((r["scene_archive"], r["scene"]))
    for r in rows("scene_dialogue.csv"):
        dialogues[r["scene_archive"], r["scene"]].append(r["xl"])
    for source in ("result_examples.csv", "result_indirect_examples.csv"):
        for r in rows(source):
            summaries[int(r["event"])].append(r["result_ko"])
    for r in rows("event_preview_refs.csv"):
        results[int(r["event"])].append(r["text_ko"])
    for r in rows("event_result_refs.csv"):
        run_results[int(r["event"])].append(r["text_ko"])
    for r in rows("scene_commands.csv"):
        if r["opcode"] == "1713":
            scene_deadlines[r["archive"], r["scene"]].append(f"현재 달 + {r['operands']}개월로 기한 갱신")
    for r in rows("date_rules.csv"):
        if r["edition"] == "pk" and r["opcode"] in ("5", "7"):
            v = json.loads(r["args"])
            label = (f"현재 달 + {v[0]}개월" if r["opcode"] == "5" else
                     f"{v[0]}년 {v[1]}월까지 판정. 종료월은 그 달과 현재 달 + {v[2]}개월 중 늦은 쪽")
            deadlines[int(r["event"])].append(label)

    with (DATA / "pk-event-guide.csv").open("w", encoding="utf-8-sig", newline="") as output:
        writer = csv.writer(output, lineterminator="\n")
        writer.writerow(("사건_ID", "사건명", "묶음_ID", "묶음명", "분류", "설명", "대표무장_명시",
                         "선행_사건_ID", "배타_사건_ID", "세부각본수", "첫각본_앞조건", "첫각본_가운데조건",
                         "첫각본_뒤조건", "S13_기한설정", "실행장면_기한갱신", "개별_검증_결과", "UI_결과문구_후보",
                         "실행장면_결과문구_후보", "UI_미리보기_뱅크_번호", "실행장면_뱅크_번호", "실행대화표_XL_ID"))
        for r in rows("chronicle-events.csv"):
            if r["판본"] != "PK":
                continue
            event = int(r["사건_ID"])
            records = programs[event]
            gates = records[0]["gates"]
            labels = ["\n".join(condition(gate)) if gate[3] else "" for gate in gates]
            refs = scenes[event]
            writer.writerow((event, r["사건명"], r["묶음_ID"], r["묶음명"], r["종류"], r["설명문"],
                             ", ".join(r[f"대표무장{i}"] for i in (1, 2, 3) if r[f"대표무장{i}"]),
                             " ".join(i for n in (1, 2, 3) if (i := r[f"관련사건_{n}"])),
                             " ".join(i for n in (4, 5, 6) if (i := r[f"관련사건_{n}"])),
                             len(records), *labels, unique_lines(deadlines[event]),
                             unique_lines(text for scene in refs for text in scene_deadlines[scene]),
                             unique_lines(summaries[event]), unique_lines(results[event]), unique_lines(run_results[event]),
                             f"0/{event - 501}",
                             " ".join(dict.fromkeys("/".join(pair) for pair in refs)),
                             " ".join(dict.fromkeys(xl for scene in refs for xl in dialogues[scene]))))


if __name__ == "__main__":
    main()
