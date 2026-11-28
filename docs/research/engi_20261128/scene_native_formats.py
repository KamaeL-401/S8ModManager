"""Read C31S dispatch/return RVAs from an offline PK analysis PE and cross-check the archive."""
import argparse
import collections
import csv
import functools
import re
import struct
from pathlib import Path

from scene_messages import load_members, scene_blocks


def dispatch_cases(pe, decoder):
    # The equality branch in each comparison has its own case. The range below
    # the comparison is handled by a byte-indexed array of relative addresses.
    heads = (0x1B97C64, 0x1B98F56, 0x1B99A1E, 0x1B9B058, 0x1B9B72E,
             0x1B9C376, 0x1B9C508, 0x1B9C670, 0x1B9C82C)
    cases = {99997: 0x1B9C98B}
    for head in heads:
        code = list(decoder.disasm(pe.get_data(head, 0x50), head))
        equals = int(code[0].op_str.split(", ")[1], 0)
        cases[equals] = int(code[2].op_str, 0)
        start = next(((-int(i.op_str.split(", ")[1], 0)) & 0xffffffff
                      for i in code[:5] if i.mnemonic == "add" and i.op_str.startswith("ebx,")), 0)
        count = 1 + next(int(i.op_str.split(", ")[1], 0) for i in code[3:]
                         if i.mnemonic == "cmp" and i.op_str.startswith("ebx,"))
        indexes = next(int(re.search(r"0x[0-9a-f]+", i.op_str)[0], 16) for i in code
                       if i.mnemonic == "movzx" and "byte ptr" in i.op_str)
        targets = next(int(re.search(r"0x[0-9a-f]+", i.op_str)[0], 16) for i in code
                       if i.mnemonic == "mov" and "dword ptr [rdx +" in i.op_str)
        for n, index in enumerate(pe.get_data(indexes, count)):
            target, = struct.unpack("<I", pe.get_data(targets + 4 * index, 4))
            if target != 0x1B9C987:
                cases[start + n] = target
    return cases


def native_formats(exe):
    import capstone
    import pefile

    pe = pefile.PE(str(exe), fast_load=True)
    d = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    cases = dispatch_cases(pe, d)
    main = {i.address: i for i in d.disasm(pe.get_data(0x1B97BC0, 0x4DE0), 0x1B97BC0)}
    formats = {}
    for op, start in cases.items():
        active = [start]
        seen = set()
        direct, delegated = set(), set()
        while active:
            at = active.pop()
            if at in seen or at == 0x1B9C99B or at not in main:
                continue
            seen.add(at)
            i = main[at]
            after = at + i.size
            if i.mnemonic == "lea" and (m := re.fullmatch(r"rax, \[rsi \+ (0x[0-9a-f]+|[0-9]+)\]", i.op_str)):
                direct.add((int(m[1], 0) // 4, at))
            returns = after == 0x1B9C99B or (after in main and main[after].mnemonic == "jmp"
                                             and main[after].op_str == "0x1b9c99b")
            if i.mnemonic == "call" and returns and i.op_str.startswith("0x"):
                delegated.add(int(i.op_str, 16))
            if i.mnemonic.startswith("j"):
                if i.op_str.startswith("0x"):
                    active.append(int(i.op_str, 16))
                if i.mnemonic == "jmp":
                    continue
            if i.mnemonic not in ("int3", "ret"):
                active.append(after)
        advances = direct.copy()
        for helper in delegated:
            regs = {"rcx"}
            for i in d.disasm(pe.get_data(helper, 0x3000), helper):
                if i.mnemonic == "mov" and (m := re.fullmatch(r"(rbx|rdi|rsi|rbp|r1[2-5]), rcx", i.op_str)):
                    regs.add(m[1])
                if i.mnemonic == "lea" and (m := re.fullmatch(r"rax, \[(\w+) \+ (0x[0-9a-f]+|[0-9]+)\]", i.op_str)):
                    n = int(m[2], 0)
                    if m[1] in regs and n % 4 == 0 and 4 <= n <= 128:
                        advances.add((n // 4, i.address))
                if i.mnemonic in ("int3", "ret"):
                    break
        sizes = {n for n, rva in advances}
        if len(sizes) != 1 or len(delegated) > 1:
            raise ValueError(f"Native width unresolved at opcode {op}: {advances!r}")
        formats[op] = (start, next(iter(delegated), None), sizes.pop(), sorted(addr for _, addr in advances))
    if len(formats) != 247:
        raise ValueError("Unrecognized PK dispatch table")
    return formats


def split_block(block, widths):
    @functools.lru_cache(maxsize=None)
    def walk(pos, count):
        if count == 0:
            return [()] if pos == len(block) else []
        if pos >= len(block) or len(block) - pos < count:
            return []
        choices = []
        for size in widths.get(block[pos], ()):
            for tail in walk(pos + size, count - 1):
                choices.append((size,) + tail)
                if len(choices) == 2:
                    return choices
        return choices
    return walk(1, block[0])


def physical_counts(members, formats):
    widths = {op: {native} for op, (_, _, native, _) in formats.items()}
    # Nine one-command blocks have four words of opcode 28. The four physical tails
    # on 1710 are in two-command blocks following a width-two command (1700).
    if widths[28] != {8} or widths[1710] != {9}:
        raise ValueError("Unrecognized PK native widths")
    widths[28].add(4)
    widths[1710].add(11)
    occurrences = collections.defaultdict(collections.Counter)
    rows = {}
    for archive in (0, 4, 6):
        for _, scene, block, data in scene_blocks(archive, members[archive]):
            solutions = split_block(data, widths)
            if len(solutions) != 1:
                raise ValueError(f"Unresolved block {archive}/{scene}/{block}")
            at = 1
            for ordinal, size in enumerate(solutions[0]):
                op = data[at]
                if size != formats[op][2] and ordinal != data[0] - 1:
                    raise ValueError(f"Unexpected internal boundary difference at {archive}/{scene}/{block}")
                occurrences[op][size] += 1
                # scene_commands.csv counts from the first opcode, after the command count.
                rows[archive, scene, block, ordinal] = (at - 1, op)
                at += size
    return occurrences, rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("exe", type=Path, help="Readable, local analysis image of the PK executable")
    parser.add_argument("--out", type=Path, default=Path(__file__).with_name("data") / "scene_native_formats.csv")
    parser.add_argument("--check", type=Path, help="Cross-check an independently decoded scene_commands.csv")
    args = parser.parse_args()
    formats = native_formats(args.exe)
    members = load_members(args.game / "RES_PK" / "res_0004.bin")
    counts, rows = physical_counts(members, formats)
    if args.check:
        with args.check.open(encoding="utf-8-sig", newline="") as f:
            other = {tuple(int(r[k]) for k in ("archive", "scene", "block", "command")):
                     (int(r["word_in_block"]), int(r["opcode"])) for r in csv.DictReader(f)}
        if rows != other:
            raise ValueError("Command indexes, offsets or opcodes differ from the independent extraction")
    with args.out.open("w", newline="", encoding="utf-8") as f:
        out = csv.writer(f, lineterminator="\n")
        out.writerow(("opcode", "case_rva", "delegated_rva", "native_words", "advance_instruction_rvas",
                      "occurrences", "archive_word_span_and_count"))
        for op, (case, helper, native, advances) in sorted(formats.items()):
            out.writerow((op, hex(case), hex(helper) if helper else "", native,
                          " ".join(map(hex, advances)), sum(counts[op].values()),
                          " ".join(f"{n}:{c}" for n, c in sorted(counts[op].items()))))


if __name__ == "__main__":
    main()
