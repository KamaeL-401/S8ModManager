"""Index potential result text by C31S opcode, retaining the static evidence path.

The game evaluates flags, arguments and the current world before showing any result.
This is a reference index for investigating an event, not a simulated preview.
"""
import argparse
import collections
import csv
import functools
import re
import sys
from pathlib import Path

import capstone
import pefile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "romance-events"))
import msg


def references(exe, messages):
    from scene_native_formats import dispatch_cases
    pe = pefile.PE(str(exe), fast_load=True)
    dis = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    cases = dispatch_cases(pe, dis)
    text = next(section for section in pe.sections if section.Name.startswith(b".text"))
    blob, base = text.get_data(), text.VirtualAddress

    @functools.lru_cache(maxsize=None)
    def instruction(addr):
        i = addr - base
        if not 0 <= i < len(blob):
            return None
        return next(dis.disasm_lite(blob[i:i + 15], addr), None)

    @functools.lru_cache(maxsize=None)
    def inspect(entry):
        pending, visited = [entry], set()
        calls, emitters = set(), []
        while pending:
            addr = pending.pop()
            # The main case bodies share an epilogue. Other helpers stay within a
            # bounded neighborhood. Indirect switch targets are left unresolved.
            while (addr not in visited and addr != 0x1B9C99B and
                   abs(addr - entry) < 0x6000 and (inst := instruction(addr))):
                visited.add(addr)
                _, size, mnemonic, arg = inst
                if mnemonic in ("int3", "ret", "ud2"):
                    break
                if mnemonic == "call" and arg.startswith("0x"):
                    target = int(arg, 16)
                    if 0x600000 <= target < 0x690000 or 0x1B90000 <= target < 0x1C00000:
                        calls.add(target)
                if mnemonic == "mov" and (m := re.fullmatch(r"edx, (0x[0-9a-f]+)", arg)):
                    key = int(m[1], 16)
                    if 220000 <= key < 220000 + len(messages):
                        # Require both an indirect message fetch and a straight-line
                        # call submitting its result. An immediate alone is weaker.
                        at, fetched = addr + size, False
                        for _ in range(18):
                            nxt = instruction(at)
                            if not nxt:
                                break
                            _, step, name, operand = nxt
                            if name.startswith("j") or name in ("ret", "int3"):
                                break
                            if name == "call":
                                if operand == "0x64dd30" and fetched:
                                    emitters.append((key, addr, at))
                                    break
                                if operand.startswith("qword ptr") and "+ 8]" in operand:
                                    fetched = True
                            at += step
                if mnemonic.startswith("j"):
                    if arg.startswith("0x"):
                        pending.append(int(arg, 16))
                    if mnemonic == "jmp":
                        break
                addr += size
        return calls, emitters

    for op, case in sorted(cases.items()):
        queue = collections.deque([(case, (case,))])
        seen = set()
        while queue:
            addr, chain = queue.popleft()
            if addr in seen:
                continue
            seen.add(addr)
            calls, hits = inspect(addr)
            for key, load, submit in hits:
                yield (op, key, key - 220000, msg.plain(messages[key - 220000]),
                       " ".join(hex(i) for i in chain), hex(load), hex(submit))
            if len(chain) < 3:
                for target in sorted(calls - seen):
                    queue.append((target, chain + (target,)))


def index_events(data):
    def read(name):
        with (data / name).open(encoding="utf-8-sig", newline="") as source:
            return list(csv.DictReader(source))

    linked = {int(r["사건_ID"]): r for r in read("chronicle-events.csv") if r["판본"] == "PK"}
    templates = collections.defaultdict(dict)
    for row in read("result_template_refs.csv"):
        templates[int(row["opcode"])][row["message_key"]] = row["template_ko"]
    indirect = collections.defaultdict(dict)
    for row in read("result_indirect.csv"):
        indirect[int(row["opcode"])][row["message_key"]] = row["template_ko"]
    scenes = collections.defaultdict(list)
    for r in read("scene_commands.csv"):
        scenes[int(r["archive"]), int(r["scene"])].append(r)
    calls = [(int(e["event"]), e["sub"], e["action_stream"], e["action_index"],
              (int(e["scene_archive"]), int(e["scene"]))) for e in read("event_scenes.csv")
             if e["edition"] == "pk" and int(e["event"]) in linked]
    previews = [(event, "", "UI", "", (0, event - 501)) for event in linked]
    for filename, contexts in (("event_result_refs.csv", calls), ("event_preview_refs.csv", previews)):
        with (data / filename).open("w", newline="", encoding="utf-8-sig") as out:
            w = csv.writer(out, lineterminator="\n")
            w.writerow(("event", "sub", "action_stream", "action_index", "archive", "scene", "block",
                        "command", "opcode", "operands", "kind", "message_key", "text_ko"))
            for row in result_rows(contexts, scenes, linked, templates, indirect):
                w.writerow(row)


def result_rows(contexts, scenes, linked, templates, indirect):
    for event, sub, stream, index, key in contexts:
        if key not in scenes:
            raise ValueError(f"Missing C31S scene {key} for event {event}")
        for r in scenes[key]:
            op = int(r["opcode"])
            args = [int(i) for i in r["operands"].split()]
            prefix = (event, sub, stream, index, *key, r["block"], r["command"], op, r["operands"])
            if op in (1745, 1750):
                target = event if op == 1745 else int(r["operands"].split()[0]) + 501
                if target in linked:
                    source = linked[target]
                    yield (*prefix, "current-event-text" if op == 1745 else "designated-event-text",
                           source["217_같은칸_키"], source["217_같은칸_문구"])
                else:
                    yield (*prefix, "event-text-outside-roster", 4339501 + target, "")
            for message, text in templates[op].items():
                yield (*prefix, "handler-template-candidate", message, text)
            for message, text in indirect[op].items():
                # 11/203 is an execution notification. Aggregate preview lines
                # may vary with other commands, but cannot reverse this command's direction.
                cell = int(message) - 220000
                if op == 750 and cell == 203:
                    continue
                if op == 650 and args[1] == 0 and cell in (5, 128, 218):
                    continue
                if op in (660, 1030):
                    direction = args[2] if op == 660 else args[1]
                    if direction == 0 and cell in (207, 208, 220):
                        continue
                    if direction == 1 and cell not in (207, 208, 220):
                        continue
                if op == 650 and args[1] == 1 and cell in (4, 127, 217):
                    continue
                if message not in templates[op]:
                    yield (*prefix, "indirect-effect-reference", message, text)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("pe", type=Path, help="Readable executable for the documented build")
    p.add_argument("game", type=Path)
    p.add_argument("--out", type=Path, default=HERE / "data" / "result_template_refs.csv")
    args = p.parse_args()
    messages = msg.load(args.game / "0001_PK_KR/GameMsg.bin")[11]
    with args.out.open("w", encoding="utf-8-sig", newline="") as out:
        w = csv.writer(out, lineterminator="\n")
        w.writerow(("opcode", "message_key", "cell_11", "template_ko", "case_to_helper",
                    "load_rva", "submit_rva"))
        w.writerows(references(args.pe, messages))
    index_events(args.out.parent)


if __name__ == "__main__":
    main()
