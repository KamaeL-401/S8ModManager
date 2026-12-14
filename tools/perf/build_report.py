"""out/perf/*.json 측정 결과를 그래프 한 장짜리 HTML 로 묶는다.

사용: python tools/perf/build_report.py out/perf out/perf/report.html
같은 구간 이름에 -off / -on 짝이 있으면 겹쳐 그린다.
"""
import json
import statistics
import sys
from pathlib import Path

GROUPS = ["커널", "ntdll", "게임 본체", "그래픽 드라이버", "통합 치트", "우리 네이티브", "우리 관리형", "기타"]
SECTIONS = {"r2-1-boot": "1. 시작 화면까지", "r2-2-outing": "2. 도시 → 외출", "r2-3-council": "3. 야간 평정 → 새벽"}


def pct(sorted_vals: list, p: float) -> float:
    return sorted_vals[min(len(sorted_vals) - 1, int(len(sorted_vals) * p))]


def peak_per_bucket(times: list, frames: list, width: float) -> list:
    """틀이 수천 개라 그래프용으로 묶음마다 가장 긴 틀만 남긴다. 끊김은 최댓값이라 안 사라진다."""
    peaks: dict = {}
    for t, f in zip(times, frames):
        k = int(t / width)
        if f > peaks.get(k, (0, 0))[1]:
            peaks[k] = (t, f)
    return [[round(t, 2), round(f, 1)] for _, (t, f) in sorted(peaks.items())]


def summarize(d: dict) -> dict:
    bin_us, start = d["bin_us"], d["start_us"]
    bins = sorted(d["cpu_bins"].items(), key=lambda kv: int(kv[0]))
    cpu = [{"t": int(k) * bin_us / 1e6, **{g: v.get(g, 0) for g in GROUPS}} for k, v in bins]
    totals = {g: sum(b[g] for b in cpu) for g in GROUPS}
    frames = [f / 1000 for f in d["frame_us"]]
    times = [(p - start) / 1e6 for p in d["presents_us"][1:]]
    s = sorted(frames)
    dur = (d["end_us"] - start) / 1e6
    return {
        "cpu": cpu,
        "totals": totals,
        "frames": peak_per_bucket(times, frames, 0.1),
        "stats": {
            "duration": round(dur, 1),
            "count": len(frames),
            "cores": round(sum(totals.values()) / 1000 / dur, 2),
            "median": round(statistics.median(frames), 2),
            "p95": round(pct(s, 0.95), 2),
            "p99": round(pct(s, 0.99), 2),
            "max": round(s[-1], 1),
            "over33": sum(f > 33.4 for f in frames),
            "over100": sum(f > 100 for f in frames),
        },
    }


def main() -> None:
    src, out = Path(sys.argv[1]), Path(sys.argv[2])
    data = {}
    for key, title in SECTIONS.items():
        runs = {}
        for mode in ("off", "on"):
            f = src / f"{key}-{mode}.json"
            if f.exists():
                runs[mode] = summarize(json.loads(f.read_text(encoding="utf-8")))
        data[key] = {"title": title, "runs": runs}
    template = (Path(__file__).parent / "report_template.html").read_text(encoding="utf-8")
    html = template.replace("/*DATA*/null", json.dumps({"groups": GROUPS, "sections": data}, ensure_ascii=False))
    out.write_text(html, encoding="utf-8")
    print(out)


if __name__ == "__main__":
    main()
