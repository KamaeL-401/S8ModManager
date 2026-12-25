"""경계 자리(bound-sites.json, map-sites.json)마다 뒤따르는 도시 번호 색인 메모리 접근을 찾아
(변위, 배수) 묶음으로 모은다. 65도시로 넓힐 때 뒤 칸이 모자란 배열을 가려내려는 조사용이다.

사용: python scan_city_arrays.py <언팩 SAN8RPK.exe> > city-arrays.txt
"""

import json
import sys
from collections import defaultdict
from pathlib import Path

import capstone
from capstone import x86
import pefile

HERE = Path(__file__).resolve().parent
WINDOW = 48  # 경계 뒤로 볼 명령 수


FAMILIES = {}
for names in (("rax", "eax", "ax", "al"), ("rbx", "ebx", "bx", "bl"), ("rcx", "ecx", "cx", "cl"),
              ("rdx", "edx", "dx", "dl"), ("rsi", "esi", "si", "sil"), ("rdi", "edi", "di", "dil"),
              ("rbp", "ebp", "bp", "bpl")):
    for name in names:
        FAMILIES[name] = names[0]

for n in range(8, 16):
    for suffix in ("", "d", "w", "b"):
        FAMILIES[f"r{n}{suffix}"] = f"r{n}"


def family(name: str) -> str:
    return FAMILIES.get(name, name)


def main() -> None:
    pe = pefile.PE(sys.argv[1], fast_load=True)
    image = pe.get_memory_mapped_image()
    cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    cs.detail = True

    sites = [int(b["rva"], 16) for b in json.loads((HERE / "bound-sites.json").read_text(encoding="utf-8"))]
    sites += [m["rva"] for m in json.loads((HERE / "map-sites.json").read_text(encoding="utf-8")) if m["step"] == 1]

    found = defaultdict(list)
    for site in sorted(set(sites)):
        # 즉값 자리를 품은 명령의 시작을 찾는다(최대 6바이트 앞).
        start = None
        for back in range(1, 8):
            try:
                ins = next(cs.disasm(bytes(image[site - back:site - back + 15]), site - back, 1))
            except StopIteration:
                continue

            if ins.address + ins.size > site:
                start = ins.address
                break

        if start is None:
            continue
        # 경계 명령이 비교하는 값을 만든 명령(lea eax,[reg-1] / movzx)에서 도시 번호 레지스터를 잡는다.
        prior = list(cs.disasm(bytes(image[start - 24:start]), start - 24))
        tainted: set[str] = set()

        for ins in reversed(prior):
            if ins.address + ins.size != start and not tainted:
                pass
            if ins.mnemonic in ("lea", "movzx", "mov") and len(ins.operands) == 2:
                src = ins.operands[1]
                if src.type == x86.X86_OP_MEM and src.mem.base and src.mem.index == 0 and ins.mnemonic == "lea":
                    tainted.add(family(ins.reg_name(src.mem.base)))
                elif src.type == x86.X86_OP_REG:
                    tainted.add(family(ins.reg_name(src.reg)))

                break

        if not tainted:
            continue
        for ins in cs.disasm(bytes(image[start:start + WINDOW * 8]), start):
            if ins.address - start > WINDOW * 6:
                break
            ops = ins.operands
            for op in ops:
                if op.type != x86.X86_OP_MEM or op.mem.index == 0:
                    continue
                index_city = family(ins.reg_name(op.mem.index)) in tainted
                base_city = op.mem.scale == 1 and op.mem.base and family(ins.reg_name(op.mem.base)) in tainted
                if not (index_city or base_city):
                    continue
                key = (op.mem.disp, op.mem.scale, op.size)
                found[key].append(f"{site:X}:{ins.address:X} {ins.mnemonic} {ins.op_str}")

            # 비트 묶음: 도시 번호로 비트를 고르는 명령(65번은 64비트를 넘는다)
            if ins.mnemonic in ("bt", "bts", "btr", "btc", "shl", "shr", "sar",
                "rol") and len(ops) == 2                     and ops[1].type == x86.X86_OP_REG and family(ins.reg_name(ops[1].reg)) in tainted:
                found[("bit", ins.mnemonic, 0)].append(f"{site:X}:{ins.address:X} {ins.mnemonic} {ins.op_str}")

            # 색 전파: 도시 번호에서 나온 값을 받는 레지스터를 더하고, 덮이면 뺀다.
            if len(ops) == 2 and ops[0].type == x86.X86_OP_REG:
                dst = family(ins.reg_name(ops[0].reg))
                src = ops[1]
                from_city = (src.type == x86.X86_OP_REG and family(ins.reg_name(src.reg)) in tainted) or (
                    ins.mnemonic == "lea" and src.type == x86.X86_OP_MEM and src.mem.index == 0 and src.mem.base
                    and family(ins.reg_name(src.mem.base)) in tainted)

                if ins.mnemonic in ("mov", "movzx", "movsxd", "movsx", "lea"):
                    if from_city:
                        tainted.add(dst)
                    else:
                        tainted.discard(dst)
                elif ins.mnemonic in ("xor",) and src.type == x86.X86_OP_REG and src.reg == ops[0].reg:
                    tainted.discard(dst)

            if ins.mnemonic in ("call",):
                tainted -= {"rax", "rcx", "rdx", "r8", "r9", "r10", "r11"}
            if not tainted or ins.mnemonic == "ret":
                break

    for (disp, scale, size), uses in sorted(found.items(), key=lambda kv: (-len(kv[1]), str(kv[0]))):
        label = f"비트 {scale}" if disp == "bit" else f"변위 {disp:#x} 배수 {scale} 크기 {size}"
        print(f"{label}: {len(uses)}곳")
        for use in uses[:4]:
            print("    " + use)


if __name__ == "__main__":
    main()
