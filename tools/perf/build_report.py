"""out/perf/*.json 측정 결과를 유니티 프로파일러 꼴 그래프 한 장짜리 HTML 로 묶는다.

사용: python tools/perf/build_report.py out/perf out/perf/report.html [회차 접두어=r2] [머리글 HTML 파일]
같은 구간 이름에 -off / -on / -fixed(우리 쪽 수정 뒤, 치트 켬) 가 있으면 나란히 그린다.
머리글 파일을 주면 「요약」 앞에 그대로 넣는다(그 회차에서 달라진 점을 적는 칸).
"""
import json
import statistics
import sys
from collections import Counter
from pathlib import Path

GROUPS = ["게임 본체", "통합 치트", "우리 네이티브", "우리 관리형", "그래픽 드라이버", "스팀", "소리", "기타",
    "시스템 스레드"]
SECTIONS = {"1-boot": "1. 시작 화면까지", "2-outing": "2. 도시 → 외출", "3-council": "3. 야간 평정 → 새벽"}
DIGITS = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"


def encode(values: list[int]) -> str:
    """틀마다 표본 수(=밀리초)를 글자 하나로. 62 이상은 「~」 뒤 세 글자."""
    out = []
    for v in values:
        if v < 61:
            out.append(DIGITS[v])
        else:
            v = min(v, 62 ** 3 - 1)
            out.append("~" + DIGITS[v // 3844] + DIGITS[v // 62 % 62] + DIGITS[v % 62])

    return "".join(out)


def pct(sorted_vals: list, p: float) -> float:
    return sorted_vals[min(len(sorted_vals) - 1, int(len(sorted_vals) * p))]


def summarize(d: dict) -> dict:
    frames_ms = [f / 1000 for f in d["frame_us"]]
    s = sorted(frames_ms)
    dur = (d["end_us"] - d["start_us"]) / 1e6
    totals = Counter()
    for b in d["cpu_bins"].values():
        totals.update(b)
    total = sum(totals.values())

    return {
        "frame": encode([round(f) for f in frames_ms]),
        "main": {g: encode([f.get(g, 0) for f in d["frame_main"]]) for g in GROUPS},
        "all": {g: encode([f.get(g, 0) for f in d["frame_all"]]) for g in GROUPS},
        "totals": {g: totals.get(g, 0) for g in GROUPS},
        "entries": [e for e in d["kernel_entries"][:12]],
        "total_samples": total,
        "stats": {
            "duration": round(dur, 1), "count": len(frames_ms), "cores": round(total / 1000 / dur, 2),
            "median": round(statistics.median(frames_ms), 2), "p95": round(pct(s, 0.95), 2),
            "p99": round(pct(s, 0.99), 2), "max": round(s[-1], 1),
            "over33": sum(f > 33.4 for f in frames_ms), "over100": sum(f > 100 for f in frames_ms),
        },
    }


def main() -> None:
    src, out = Path(sys.argv[1]), Path(sys.argv[2])
    prefix = sys.argv[3] if len(sys.argv) > 3 else "r2"
    header = Path(sys.argv[4]).read_text(encoding="utf-8") if len(sys.argv) > 4 else ""
    data = {}

    for key, title in SECTIONS.items():
        runs = {}
        for mode in ("off", "on", "fixed"):
            f = src / f"{prefix}-{key}-{mode}.json"
            if f.exists():
                runs[mode] = summarize(json.loads(f.read_text(encoding="utf-8")))

        data[key] = {"title": title, "runs": runs}

    template = (Path(__file__).parent / "report_template.html").read_text(encoding="utf-8")
    template = template.replace("<h2>요약</h2>", header + "<h2>요약</h2>", 1)
    html = template.replace("/*DATA*/null", json.dumps({"groups": GROUPS, "sections": data}, ensure_ascii=False))
    out.write_text(html, encoding="utf-8")
    print(out, f"{len(html) // 1024}KB")


if __name__ == "__main__":
    main()
