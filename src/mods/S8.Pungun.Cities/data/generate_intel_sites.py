"""도시별 첩보 기한 배열(뿌리+0xFA+도시 번호)을 읽고 쓰는 자리를 찾아 city_intel_sites.inl 로 만든다.

사용: python generate_intel_sites.py <언팩 SAN8RPK.exe>
경계 검사(cmp 도시, 0x34)가 바로 앞에 있는 [번호 + 기준 + 0x22 또는 0xFA] 바이트 접근만 고른다. 게임 판 1.0.1.17109.
"""

import re
import struct
import sys
from pathlib import Path

import capstone
import pefile

REGS = "rax rcx rdx rbx rsp rbp rsi rdi r8 r9 r10 r11 r12 r13 r14 r15".split()
DWORD = dict(zip("eax ecx edx ebx esp ebp esi edi".split(), REGS))
LAST_CODE = 0x1FC0000


def main() -> None:
    pe = pefile.PE(sys.argv[1], fast_load=True)
    image = bytes(pe.get_memory_mapped_image())
    table = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
    disassembler = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    lines = []

    for at in range(table.VirtualAddress, table.VirtualAddress + table.Size, 12):
        begin, end = struct.unpack_from("<II", image, at)
        if not begin or begin >= LAST_CODE or b"\x34" not in image[begin:end]:
            continue
        code = list(disassembler.disasm(image[begin:end], begin))

        for k, i in enumerate(code):
            found = re.search(r"byte ptr \[(\w+) \+ (\w+) \+ (0x22|0xfa)\]", i.op_str)
            if not found or "rsp" in found[0]:
                continue
            bound = next((x for x in reversed(code[max(0, k - 17):k])
                          if x.mnemonic == "cmp" and x.op_str.endswith(", 0x34")), None)
            if not bound:
                continue
            assert i.size >= 5, hex(i.address)
            number, base = REGS.index(found[1]), REGS.index(found[2])
            target = i.op_str.split(",")[0]
            overwrites = int(i.mnemonic == "movzx" and DWORD.get(target) == found[2])
            data = ", ".join(f"0x{b:02X}" for b in i.bytes)
            lines.append(f"    {{0x{i.address:X}, 0x{bound.address + bound.size - 1:X}, {number}, {base}, "
                         f"{overwrites}, {i.size}, {{{data}}}}},")

    output = Path(__file__).resolve().parent.parent / "city_intel_sites.inl"
    output.write_text("\n".join([
        "// generate_intel_sites.py 가 만든 파일이다. 손으로 고치지 말 것.",
        "// {명령, 경계 즉값, 번호 레지스터, 기준 레지스터, 결과가 기준을 덮음, 길이, 원래 바이트}",
        f"inline constexpr IntelSite INTEL_SITES[{len(lines)}]{{", *lines, "};", ""]), encoding="utf-8", newline="\n")
    print(len(lines))


if __name__ == "__main__":
    main()
