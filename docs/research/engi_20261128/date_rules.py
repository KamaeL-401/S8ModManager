"""Index time-related nodes from the validated on-disk event programs."""
import csv
import json
from pathlib import Path

DATA = Path(__file__).resolve().parent / "data"
KINDS = {
    5: "기한 설정 · 현재월 + 개월",
    7: "기한 설정 · 목표월 검사와 최소 여유 개월",
    100: "개시 후 경과 개월",
    110: "연의전 완료 후 경과 개월",
    115: "연의전 완료 후 경과 개월",
    116: "연의전 완료 후 경과 개월",
    120: "이벤트 실행 후 경과 개월",
    121: "이벤트 실행 후 경과 개월",
    125: "이벤트 실행 후 경과 개월",
    126: "이벤트 실행 후 경과 개월",
    130: "현재 연월 비교",
    131: "현재 월 검사",
    133: "시나리오 시작 연월 검사",
}


def visit(node, path, groups):
    op, neg, args, *children = node
    if op in KINDS:
        yield path, groups, op, neg, args
    if children:
        for index, child in enumerate(children[0]):
            yield from visit(child, f"{path}/{index}", (*groups, f"{'!' if neg else ''}{op}"))


def main():
    with (DATA / "event_programs.jsonl").open(encoding="utf-8-sig") as source, (
        DATA / "date_rules.csv"
    ).open("w", encoding="utf-8-sig", newline="") as dest:
        out = csv.writer(dest)
        out.writerow(["edition", "event", "sub", "gate", "path", "ancestor_opcodes", "opcode",
                      "neg", "args", "role_ko"])
        for line in source:
            row = json.loads(line)
            for gate, tree in enumerate(row["gates"]):
                for path, groups, op, neg, args in visit(tree, "root", ()):
                    out.writerow([row["edition"], row["event"], row["sub"], gate, path,
                                  "/".join(groups), op, neg, json.dumps(args), KINDS[op]])


if __name__ == "__main__":
    main()
