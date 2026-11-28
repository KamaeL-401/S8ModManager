"""Match predicate handlers to Korean condition text via immediate GameMsg keys.

Requires pefile and capstone. Supply a readable PE of the build used by ops.json.
The traversal only decodes instructions; it never loads the game or modifies it.
"""
import argparse
import csv
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

import capstone
import pefile

HERE = Path(__file__).resolve().parent
LEGACY = HERE.parent / "romance-events"
sys.path.insert(0, str(LEGACY))
import msg


class Code:
    def __init__(self, path):
        self.pe = pefile.PE(str(path), fast_load=True)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.dis = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        self.text = next(s for s in self.pe.sections if s.Name.startswith(b".text"))
        self.blob = self.text.get_data()

    def walk(self, entry):
        """Follow local branches, with an explicit unresolved case for jump tables."""
        pending = [entry]
        seen = set()
        while pending:
            rva = pending.pop()
            index = rva - self.text.VirtualAddress
            if rva in seen or not 0 <= index < len(self.blob) or abs(rva - entry) > 0x5000:
                continue
            code = self.blob[index:index + 0x1800]
            next_rva = rva
            for va, size, mnemonic, operands in self.dis.disasm_lite(code, self.base + rva):
                addr = va - self.base
                if addr in seen:
                    break
                seen.add(addr)
                next_rva = addr + size
                yield addr, mnemonic, operands
                if mnemonic.startswith("j"):
                    if operands.startswith("0x"):
                        pending.append(int(operands, 16) - self.base)
                    if mnemonic == "jmp":
                        break
                if mnemonic in ("ret", "int3", "ud2"):
                    break
            else:
                if next_rva == rva + len(code) and len(code) == 0x1800:
                    pending.append(next_rva)


def matches(code, entry, count):
    direct, calls = defaultdict(set), set()
    for addr, mnemonic, operands in code.walk(entry):
        if mnemonic == "call" and operands.startswith("0x"):
            calls.add(int(operands, 16) - code.base)
        if mnemonic != "mov":
            continue
        m = re.search(r", 0x([0-9a-f]+)$", operands)
        if m:
            value = int(m.group(1), 16) - 200000
            if 0 <= value < count:
                direct[value].add(addr)
    return direct, calls


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("executable", type=Path)
    p.add_argument("gamemsg", type=Path)
    p.add_argument("--output", type=Path, default=HERE / "data" / "condition_templates.csv")
    args = p.parse_args()
    code = Code(args.executable)
    messages = msg.load(args.gamemsg)[10]
    rows = json.loads((LEGACY / "ops.json").read_text("utf-8"))["cond"]
    cols = ("opcode", "handler_rva", "source_rva", "instruction_rvas", "message_key",
            "group", "cell", "template_ko", "evidence")
    with args.output.open("w", encoding="utf-8-sig", newline="") as f:
        out = csv.writer(f)
        out.writerow(cols)
        for opcode, _, _, entry in rows:
            if opcode is None:
                continue
            if not any(m == "cmp" and a == f"dword ptr [rcx], {opcode:#x}"
                       or m == "cmp" and a == f"dword ptr [rcx], {opcode}"
                       for _, m, a in code.walk(entry)):
                raise ValueError(f"The input executable has no matching predicate {opcode} at {entry:#x}")
            keys, calls = matches(code, entry, len(messages))
            results = [(entry, keys)]
            # Contiguous native event-condition routines in this PK build.
            # Other direct callees include UI formatting, global access and allocation.
            for callee in sorted(calls):
                if 0x1B40000 <= callee < 0x1BA0000:
                    results.append((callee, matches(code, callee, len(messages))[0]))
            found = False
            for source, by_key in results:
                for cell, addresses in sorted(by_key.items()):
                    found = True
                    out.writerow([opcode, hex(entry), hex(source),
                                  " ".join(hex(a) for a in sorted(addresses)),
                                  200000 + cell, 10, cell, msg.plain(messages[cell]),
                                  "handler immediate" if source == entry else "direct callee immediate"])
            if not found:
                out.writerow([opcode, hex(entry), "", "", "", "", "", "", "no immediate match"])


if __name__ == "__main__":
    main()
