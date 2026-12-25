"""Start-S8AiTest.ps1 의 -Out 파일을 구성별 평균 표(마크다운)로 요약한다.
사용: python summarize.py <결과.tsv>"""
import collections
import json
import sys

COLUMNS = [
    ("도시", lambda r: r["before"]["cities"]),
    ("세력 공격 결정", lambda r: r["counts"]["marchesOnForces"]),
    ("플레이어 공격 결정", lambda r: r["counts"]["marchesOnPlayer"]),
    ("빈 도시 출진 결정", lambda r: r["counts"]["marchesOnVacant"]),
    ("수송", lambda r: r["counts"]["transports"]),
    ("징병", lambda r: r["counts"]["drafts"]),
    ("계략 결정", lambda r: r["counts"]["schemes"]),
    ("내정 처리", lambda r: r["counts"]["cityWork"]),
]


def main(path):
    runs = collections.OrderedDict()
    states = {}
    failed = collections.Counter()

    for line in open(path, encoding="utf-8-sig"):
        level, hid, year, run, text = line.rstrip("\n").split("\t", 4)
        if not text.startswith("{"):
            continue
        event = json.loads(text)
        key = (level, hid, year)

        if event["event"] == "ai-test-state":
            states[key] = event
        elif event["event"] == "ai-test-result":
            runs.setdefault(key, []).append(event)
        elif event["event"] in ("ai-test-failed", "ai-test-ended", "script-error"):
            failed[key] += 1

    print("| 단계 | hid AI | 연도 | 횟수 | " + " | ".join(name for name, _ in COLUMNS) + " |")
    print("|---|---|---|---:|" + "---:|" * len(COLUMNS))
    for (level, hid, year), results in runs.items():
        cells = []
        for _, pick in COLUMNS:
            values = [pick(result) for result in results]
            mean = sum(values) / len(values)
            cells.append("%.1f (%d~%d)" % (mean, min(values), max(values)) if min(values) != max(values)
                else "%d" % mean)

        print("| %s | %s | %s | %d | %s |" % (level, hid, year, len(results), " | ".join(cells)))

    for key, count in failed.items():
        print("실패 %s: %d회" % ("/".join(key), count))

    print()
    for (level, hid, year), state in states.items():
        print("%s/%s/%s 설정 %s" % (level, hid, year, json.dumps(state["settings"], ensure_ascii=False)))
        print("%s/%s/%s 자리 %s" % (level, hid, year, json.dumps(state["sites"], ensure_ascii=False)))


if __name__ == "__main__":
    main(sys.argv[1])
