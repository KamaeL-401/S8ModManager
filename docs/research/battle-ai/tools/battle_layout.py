"""전장 배치 덤프(mod_manager.log 의 「전장 배치 …」 줄)를 육각 칸 지도로 그린다.

쓰임:
  python battle_layout.py [기록 파일] [--day N] [--from-line N]
기록 파일을 빼면 out/scheme-battle-test/game/scripts/mod_manager.log 를 읽는다.
--day 를 빼면 마지막 덤프를 그린다.

칸 좌표는 게임과 같다. 홀수 x 열이 반 칸 위로 올라간 육각 배치이다
(battle_ai_services.inl 의 이웃 계산 axial_y = y - (x+1)/2 와 같은 규칙).
지도 아래에 건물마다 각 부대까지의 육각 걸음 수(지형 무시 직선 걸음)를 표로 적는다.
"""
import argparse
import pathlib
import re
import sys

DEFAULT_LOG = pathlib.Path(__file__).resolve().parents[4] / "out/scheme-battle-test/game/scripts/mod_manager.log"

START = re.compile(r"전장 배치 시작 (\d+)일 x (-?\d+)\.\.(-?\d+) y (-?\d+)\.\.(-?\d+) 판단 편 (\d+) 판단 부대 (\d+)")
BUILDING = re.compile(r"전장 배치 건물 (\d+) 종류 (\d+) 편 (\d+) 위치 (-?\d+),(-?\d+) 핵심 (\d+) 요격 (\d+)")
UNIT = re.compile(r"전장 배치 부대 (\d+) 편 (\d+) 병종 (\d+) 병사 (\d+) 위치 (-?\d+),(-?\d+) 전력 (\d+) 이동 (\d+) "
                  r"자동 (\d) 지휘관 (\d) (?:상태 \S+ )?수비 (\S+)")
TERRAIN = re.compile(r"전장 배치 지형 (-?\d+) (.*)$")
END = re.compile(r"전장 배치 끝 (\d+)일")


def troop_name(troop):
    if 1 <= troop <= 4 or troop in (17, 18):
        return "보병"
    if 5 <= troop <= 8 or troop == 20:
        return "기병"
    if 9 <= troop <= 12 or troop == 19:
        return "궁"
    if 13 <= troop <= 16:
        return "배"
    return f"병종{troop}"


def read_dumps(lines):
    dumps, current = [], None
    for number, line in enumerate(lines, 1):
        if m := START.search(line):
            current = {"line": number, "day": int(m[1]), "x": (int(m[2]), int(m[3])), "y": (int(m[4]), int(m[5])),
                       "side": int(m[6]), "actor": int(m[7]), "buildings": [], "units": [], "rows": {}}
        elif current is None:
            continue
        elif m := BUILDING.search(line):
            current["buildings"].append({"index": int(m[1]), "kind": int(m[2]), "side": int(m[3]),
                                         "pos": (int(m[4]), int(m[5])), "core": int(m[6]), "intercept": int(m[7])})
        elif m := UNIT.search(line):
            current["units"].append({"number": int(m[1]), "side": int(m[2]), "troop": int(m[3]), "soldiers": int(m[4]),
                                     "pos": (int(m[5]), int(m[6])), "strength": int(m[7]), "move": int(m[8]),
                                     "auto": m[9] == "1", "commander": m[10] == "1", "guard": m[11]})
        elif m := TERRAIN.search(line):
            current["rows"][int(m[1])] = m[2]
        elif END.search(line):
            dumps.append(current)
            current = None
    return dumps


def cube(point):
    x, y = point
    z = y - (x + 1) // 2
    return x, z, -x - z


def steps(a, b):
    ax, ay, az = cube(a)
    bx, by, bz = cube(b)
    return max(abs(ax - bx), abs(ay - by), abs(az - bz))


def render(dump):
    (min_x, max_x), (min_y, max_y) = dump["x"], dump["y"]
    width = 3
    marks = {}
    for b in dump["buildings"]:
        marks[b["pos"]] = f"B{b['index']}"
    for u in dump["units"]:
        marks[u["pos"]] = ("d" if u["side"] == dump["side"] else "a") + str(u["number"])
    # 줄 번호 = 2*y + (짝수 x 이면 1). 홀수 x 열이 반 칸 위다.
    lines = {}
    for y in range(min_y, max_y + 1):
        row = dump["rows"].get(y, "")
        for x in range(min_x, max_x + 1):
            i = x - min_x
            terrain = row[i] if i < len(row) else " "
            text = marks.get((x, y), {".": " . ", "#": "###", " ": "   "}.get(terrain, " ? "))
            line = 2 * (y - min_y) + (1 if x % 2 == 0 else 0)
            buf = lines.setdefault(line, [" "] * ((max_x - min_x + 1) * width))
            buf[i * width:i * width + width] = list(text.ljust(width)[:width])
    header = "     " + "".join(str(x).rjust(width) if x % 2 == 0 else " " * width for x in range(min_x, max_x + 1))
    out = [header]
    for line in sorted(lines):
        label = str(min_y + line // 2).rjust(3) + ("  " if line % 2 else "  ")
        out.append(label + "".join(lines[line]).rstrip())
    return "\n".join(out)


def report(dump):
    print(f"== {dump['day']}일 덤프 (기록 {dump['line']}줄, 판단 편 {dump['side']}, 판단 부대 {dump['actor']}) ==")
    print("표시: aN 공격 편 부대, dN 수비 편 부대, BN 건물, ### 못 지나감(판단 부대 기준), . 지나감")
    print(render(dump))
    print("\n건물:")
    for b in dump["buildings"]:
        print(f"  B{b['index']} 종류 {b['kind']} 편 {b['side']} 위치 {b['pos'][0]},{b['pos'][1]} "
              f"핵심 {b['core']} 요격 {b['intercept']}")
    print("\n부대:")
    for u in sorted(dump["units"], key=lambda u: (u["side"], u["number"])):
        tags = [t for t, on in (("자동", u["auto"]), ("지휘관", u["commander"])) if on]
        guard = "" if u["guard"] == "-" else f" 수비 {u['guard']}"
        print(f"  {'d' if u['side'] == dump['side'] else 'a'}{u['number']} {troop_name(u['troop'])} 병사 {u['soldiers']} "
              f"위치 {u['pos'][0]},{u['pos'][1]} 전력 {u['strength']} 이동 {u['move']} {' '.join(tags)}{guard}")
    print("\n건물에서 부대까지 직선 걸음(지형 무시):")
    for b in dump["buildings"]:
        near = sorted(dump["units"], key=lambda u: steps(b["pos"], u["pos"]))
        cells = ", ".join(f"{'d' if u['side'] == dump['side'] else 'a'}{u['number']} {steps(b['pos'], u['pos'])}" for u in near)
        print(f"  B{b['index']}(편 {b['side']}): {cells}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("log", nargs="?", default=str(DEFAULT_LOG))
    parser.add_argument("--day", type=int)
    parser.add_argument("--from-line", type=int, default=0, help="이 줄 뒤의 덤프만 본다")
    args = parser.parse_args()
    lines = pathlib.Path(args.log).read_text(encoding="utf-8", errors="replace").splitlines()
    dumps = [d for d in read_dumps(lines) if d["line"] > args.from_line]
    if args.day is not None:
        dumps = [d for d in dumps if d["day"] == args.day]
    if not dumps:
        sys.exit("전장 배치 덤프를 찾지 못함")
    report(dumps[-1])


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
