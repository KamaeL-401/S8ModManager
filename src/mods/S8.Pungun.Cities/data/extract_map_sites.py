"""Frida 시험 스크립트(c8.js)의 지도 창·세력·작은 지도 고칠 자리를 map-sites.json 으로 옮긴다.

사용: python extract_map_sites.py <c8.js> <언팩 SAN8RPK.exe>
각 자리는 즉값 자리 하나다: {rva, size, from, to, step}.
to 는 도시를 하나 더할 때(52번까지) 값이고, 도시를 n 곳 더하면 to + step*(n-1) 을 쓴다.
step 은 0(옮긴 배열 변위처럼 고정), 1(도시 수 경계·고리 끝), 8(포인터 배열 크기·끝)이다.
모든 자리는 언팩 사본의 원래 값과 맞춰 본 뒤에만 쓴다.
"""

import json
import re
import sys
from pathlib import Path

import capstone
import pefile

HERE = Path(__file__).resolve().parent


def step_of(old: int, new: int, size: int) -> int:
    if new - old == 1:
        return 1
    if (old, new) in ((0x198, 0x1A0),):
        return 8
    if (old, new) in ((0x500, 0x6B0), (0x378, 0x528), (0x378, 0x520)):
        return 8

    return 0


def main() -> None:
    script = Path(sys.argv[1]).read_text(encoding="utf-8")
    pe = pefile.PE(sys.argv[2], fast_load=True)
    image = pe.get_memory_mapped_image()
    disasm = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

    def read(rva: int, size: int) -> int:
        return int.from_bytes(image[rva:rva + size], "little")

    sites: dict[int, dict] = {}

    def add(rva: int, size: int, old: int, new: int, why: str, step: int | None = None) -> None:
        current = read(rva, size)
        if current != old:
            raise SystemExit(f"{rva:X}: 원래 값 {current:X} != {old:X} ({why})")
        if rva in sites:
            same = sites[rva]
            if (same["size"], same["from"], same["to"]) == (size, old, new):
                return  # 시험 스크립트의 두 묶음에 같은 자리가 겹쳐 있다
            raise SystemExit(f"{rva:X}: 두 번 나옴 ({why})")

        sites[rva] = {"rva": rva, "size": size, "from": old, "to": new,
                      "step": step_of(old, new, size) if step is None else step, "why": why}

    # 1. 지도 창 배열 옮기기
    patches = json.loads(re.search(r"const PATCHES = (\[\[.*?\]\]);", script).group(1))
    for rva, size, old, new, why in patches:
        if rva == 0x16550EC:  # 시험에서도 건너뛴 자리
            continue
        add(rva, size, old, new, "map " + why)

    # 2. 단일 바이트 0x32 -> 0x33 묶음(지도 칸 경계 24곳, 길 잇기 8곳)
    guards = json.loads(re.search(r"const GUARDS = (\[.*?\]);", script).group(1))
    for rva in guards:
        add(rva, 1, 0x32, 0x33, "map guard")
    roads = re.search(r"for \(const o of \[(0x16527f4[^\]]*)\]", script).group(1)
    for text in roads.split(","):
        add(int(text, 16), 1, 0x32, 0x33, "map road pair")

    # 3. [자리, 원래, 새값] 이나 [자리, 크기, 원래, 새값] 목록들
    for marker, size in (("[[0x1655143", 1), ("[[23366294", 4)):
        start = script.index(marker)
        body = script[start:script.index("]]", start) + 2]
        for item in json.loads(re.sub(r"0x[0-9A-Fa-f]+", lambda m: str(int(m.group(0), 16)), body)):
            add(item[0], size, item[1], item[2], "map loop")

    for marker in ("[[23666434", "[[23395508"):
        start = script.index(marker)
        body = script[start:script.index("]]", start) + 2]
        for rva, size, old, new in json.loads(body):
            add(rva, size, old, new, "map tint")

    # 4. 깃발 자리: 명령 첫 주소에서 즉값 자리를 찾는다.
    start = script.index("const SITES = [")
    body = script[start:script.index("];", start)]
    triples = re.findall(r"L\((0x[0-9A-F]+), (0x[0-9A-F]+), (0x[0-9A-F]+)\)", body)
    singles = re.findall(r"\[(0x[0-9A-F]+), (0x[0-9A-F]+), (0x[0-9A-F]+), (\d)\]", body)
    flag = []
    for lea, cnt, lea2 in triples:
        flag += [(int(lea, 16), 0x2F8, 0x508, 4), (int(lea2, 16), 0x198, 0x1A0, 4), (int(cnt, 16), 0x33, 0x34, 4)]
    flag += [(int(a, 16), int(b, 16), int(c, 16), int(d)) for a, b, c, d in singles]

    for at, old, new, size in flag:
        ins = next(disasm.disasm(bytes(image[at:at + 15]), at, 1))
        hits = [i for i in range(1, ins.size - size + 1) if read(at + i, size) == old]
        if len(hits) != 1:
            raise SystemExit(f"{at:X}: 즉값 {old:X} 자리 {len(hits)}개 ({ins.mnemonic} {ins.op_str})")
        add(at + hits[0], size, old, new, f"map flag {ins.mnemonic} {ins.op_str}")

    # 5. 세력 도시 배열 경계
    start = script.index("const sites = [[0x13B1E42")
    for rva, old in re.findall(r"\[(0x[0-9A-F]+),(0x[0-9A-F]+)\]", script[start:script.index("];", start)]):
        add(int(rva, 16), 1, int(old, 16), int(old, 16) + 1, "force bound")

    # 6. 작은 지도 간판 배열
    body = re.search(r"const P = (\[\[.*?\]\]);", script).group(1)
    for rva, old, new in json.loads(body):
        size = len(old) // 2
        add(rva, size, int.from_bytes(bytes.fromhex(old), "little"), int.from_bytes(bytes.fromhex(new), "little"),
            "minimap")

    # 경계 목록(bound-sites.json)이 이미 같은 값으로 넓히는 자리는 뺀다.
    bound = {int(b["rva"], 16) for b in json.loads((HERE / "bound-sites.json").read_text(encoding="utf-8"))}
    ordered = sorted((s for s in sites.values() if s["rva"] not in bound), key=lambda s: s["rva"])
    (HERE / "map-sites.json").write_text(json.dumps(ordered, ensure_ascii=False, indent=1), encoding="utf-8")
    counts: dict[int, int] = {}
    for s in ordered:
        counts[s["step"]] = counts.get(s["step"], 0) + 1
    print(len(ordered), "자리", counts)


if __name__ == "__main__":
    main()
