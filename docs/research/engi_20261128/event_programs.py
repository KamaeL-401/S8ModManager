"""Inspect installed RES event programs without starting the game. All IDs are decimal."""
from __future__ import annotations

import argparse
import collections
import csv
import functools
import hashlib
import json
import struct
import zlib
from pathlib import Path


def u32(blob, offset):
    return struct.unpack_from("<I", blob, offset)[0]


def words(blob):
    return struct.unpack(f"<{len(blob) // 4}i", blob)


def entries(blob, table, count):
    for i in range(count):
        offset, size = struct.unpack_from("<II", blob, table + i * 8)
        if offset < table + count * 8 or offset + size > len(blob):
            raise ValueError(f"Invalid archive member {i}")
        yield blob[offset:offset + size]


def uncompress(blob):
    if blob[:4] != b"zp1\0":
        raise ValueError("Expected zp1")
    size, chunk, count = struct.unpack_from("<III", blob, 4)
    pos = (16 + 4 * count + 2047) & ~2047
    out = bytearray()
    for i in range(count):
        stored = u32(blob, pos)
        if u32(blob, 16 + i * 4) != 4 + stored:
            raise ValueError("Chunk length mismatch")
        part = zlib.decompress(blob[pos + 4:pos + 4 + stored])
        if len(part) != min(chunk, size - len(out)):
            raise ValueError("Chunk expands to unexpected size")
        out.extend(part)
        pos = (pos + 4 + stored + 127) & ~127
    if len(out) != size:
        raise ValueError("Incomplete archive")
    return out


def archives(path):
    blob = path.read_bytes()
    if blob[:4] != b"LINK":
        raise ValueError("Expected LINK")
    members = list(entries(blob, 16, u32(blob, 4)))
    return {i: list(entries(raw, 4, u32(raw, 0)))
            for i, member in enumerate(members) if member[:4] == b"zp1\0"
            for raw in (uncompress(member),)}


def subprograms(pack):
    for bank, first in ((1, 501), (5, 1)):
        for entry, data in enumerate(pack[bank]):
            if data[:4] != b"S13\0":
                raise ValueError(f"Unexpected program signature: {data[:4]!r}")
            count = u32(data, 20)
            starts = [u32(data, 24 + i * 4) for i in range(count)] + [len(data)]
            for sub, (start, end) in enumerate(zip(starts, starts[1:])):
                h = words(data[start:start + 48])
                p, q, r, count_a, a, count_b, b = h[5:]
                if not (start + 48 == p <= q <= r <= a <= b <= end):
                    raise ValueError(f"Invalid subprogram boundaries at {bank}/{entry}/{sub}")
                yield (entry + first, bank, entry, sub, h,
                       tuple(words(data[i:j]) for i, j in ((p,q), (q,r), (r,a))),
                       ((count_a, words(data[a:b])), (count_b, words(data[b:end]))))


# The last two header words of a group encode child count and payload size in words.
GROUP_HEADERS = {99980: 9, 99985: 9, 99990: 9, 99992: 4, 99995: 6,
                 99997: 4, 99998: 4, 99999: 4}


def learn_action_list(sequence, count, widths):
    """Learn the last command's width from the declared end of its action list."""
    for ordinal in range(count):
        op = sequence[0]
        if ordinal == count - 1:
            width = len(sequence)
            if widths.setdefault(op, width) != width:
                raise ValueError(f"Inconsistent width of opcode {op}")
        elif op in widths:
            width = widths[op]
        else:
            return
        sequence = sequence[width:]
    if sequence:
        raise ValueError("Incorrect operation count or size")


def action_widths(subs):
    # Remaining mixed streams have no terminal examples. Their lengths are established
    # by the following known operation and the declared end/count of each action block.
    action = {900: 2, 910: 2, 915: 2, 1020: 10, 1190: 2, 1220: 3}
    while True:
        before = len(action)
        for *_, actions in subs:
            for count, seq in actions:
                learn_action_list(seq, count, action)
        if before == len(action):
            return action


def condition_formats(subs, handlers):
    valid = {op for op, *_ in handlers if op is not None}
    widths = {op: {k // 4 for k in lengths if k % 4 == 0 and 8 <= k <= 64}
              for op, lengths, *_ in handlers if op is not None}
    # Disk layouts sometimes predate the current handler. Collect length evidence from
    # bounded one-child groups before using widths to segment larger sibling lists.
    def inspect(seq):
        op = seq[0]
        if op not in GROUP_HEADERS:
            valid.add(op)
            widths.setdefault(op, set()).add(len(seq))
            return
        h = GROUP_HEADERS[op]
        count, size = seq[h - 2:h]
        if len(seq) != h + size:
            raise ValueError("Invalid group payload size")
        if count == 1:
            inspect(seq[h:])
    for *_, trees, _ in subs:
        for tree in trees:
            inspect(tree)
    # Alternate disk widths are bounded by the child count and adjacent opcodes.
    # See 768/sub0 (720) and 6, 48, 183/sub0 (1510). Event 82/sub0 holds 981.
    widths[720].add(6)
    widths[1510].add(5)
    widths[981].add(5)
    missing = {op for op in widths if not widths[op]}
    first_pass = condition_parser(valid, widths)
    established = collections.defaultdict(set)
    def visit(node):
        op, _, args, *children = node
        if children:
            for child in children[0]:
                visit(child)
        elif op in missing:
            established[op].add(2 + len(args))
    for *_, trees, _ in subs:
        for tree in trees:
            solutions = first_pass(tree, 1)
            if len(solutions) == 1:
                visit(solutions[0][0])
    for op, lengths in established.items():
        widths[op].update(lengths)
    return valid, widths


def condition_parser(valid, widths):
    @functools.lru_cache(maxsize=16384)
    def parse(seq, count):
        if not count:
            return [()] if not seq else []
        if len(seq) < count * 2 or seq[0] not in valid or seq[1] not in (0, 1):
            return []
        op, neg = seq[:2]
        header = GROUP_HEADERS.get(op)
        if header:
            if len(seq) < header:
                return []
            children, size = seq[header - 2:header]
            end = header + size
            if min(children, size) < 0 or end > len(seq):
                return []
            options = [(end, (op, neg, seq[2:header - 2], kids))
                       for kids in parse(seq[header:end], children)]
        else:
            # Only infer a width where the remaining child count and operand boundaries fit.
            ends = widths[op] or range(2, len(seq) - (count - 1) * 2 + 1)
            options = [(k, (op, neg, seq[2:k])) for k in ends if 2 <= k <= len(seq)]
        result = []
        for end, node in options:
            for rest in parse(seq[end:], count - 1):
                result.append((node,) + rest)
                if len(result) == 2:
                    return result
        return result
    return parse


def split_actions(count, seq, widths):
    output = []
    for _ in range(count):
        width = widths[seq[0]]
        output.append(seq[:width])
        seq = seq[width:]
    if seq:
        raise ValueError("Unexpected action operands")
    return output


def verify_snapshot(path, subs):
    """Join the first condition stream copied by evread.py to the middle disk gate."""
    capture = json.loads(path.read_text(encoding="utf-8"))
    matches = {}
    for bank, chain in ((1, 0x50), (5, 0x68)):
        disk = [row for row in subs if row[1] == bank]
        memory = [row for row in capture["scripts"] if row["list"] == chain]
        if len(disk) != len(memory):
            raise ValueError(f"Different number of scripts in bank {bank}")
        for (event, _, _, sub, _, gates, _), row in zip(disk, memory):
            gate = struct.pack(f"<{len(gates[1])}i", *gates[1])
            blob = bytes.fromhex(row["code"])
            if u32(bytes.fromhex(row["head"]), 12) != sub or not blob.startswith(gate):
                raise ValueError(f"Snapshot differs at {event}/{sub}")
        matches[str(bank)] = len(disk)
    return matches


def main():
    here = Path(__file__).resolve().parent
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="SAN8R installation directory")
    parser.add_argument("--out", type=Path, default=here / "data")
    parser.add_argument("--snapshot", type=Path, help="Optional evread.py JSON for the same PK build")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    editions = {}
    report = {}
    for edition, directory in (("base", "RES"), ("pk", "RES_PK")):
        path = args.game / directory / "res_0004.bin"
        pack = archives(path)
        editions[edition] = list(subprograms(pack))
        report[edition] = {"sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
                           "member_counts": {str(k): len(v) for k, v in pack.items()}}
    ops = json.loads((here.parent / "romance-events/ops.json").read_text(encoding="utf-8"))
    valid, widths = condition_formats(editions["base"] + editions["pk"], ops["cond"])
    parse = condition_parser(valid, widths)
    with ((args.out / "event_programs.jsonl").open("w", encoding="utf-8", newline="\n") as programs,
          (args.out / "event_scenes.csv").open("w", encoding="utf-8", newline="") as scenes):
        writer = csv.writer(scenes, lineterminator="\n")
        writer.writerow(("edition", "event", "sub", "action_stream", "action_index",
                         "opcode", "scene_archive", "scene"))
        for edition, subs in editions.items():
            counts = collections.Counter()
            asizes = action_widths(subs)
            for event, bank, entry, sub, _, trees, streams in subs:
                gates = []
                for tree in trees:
                    solutions = parse(tree, 1)
                    if len(solutions) != 1:
                        raise ValueError(f"{edition} {event}/{sub}: undetermined condition layout")
                    gates.append(solutions[0][0])
                actions = [split_actions(count, seq, asizes) for count, seq in streams]
                for stream_no, stream in enumerate(actions):
                    for i, (op, *params) in enumerate(stream):
                        counts[op] += 1
                        if op in (100, 110):
                            scene_bank = 0 if op == 100 else 4
                            if not 0 <= params[0] < report[edition]["member_counts"][str(scene_bank)]:
                                raise ValueError(f"Scene outside archive at {edition} {event}/{sub}")
                            writer.writerow((edition, event, sub, "AB"[stream_no], i, op, scene_bank, params[0]))
                json.dump(dict(edition=edition, event=event, archive=bank, entry=entry,
                               sub=sub, gates=gates, actions=actions), programs, separators=(",", ":"))
                programs.write("\n")
            report[edition].update(subprograms=len(subs), condition_trees=3 * len(subs),
                                   event_scripts=len({x[0] for x in subs}),
                                   action_occurrences=dict(sorted(counts.items())))
    if args.snapshot:
        report["snapshot_matches_middle_gate"] = verify_snapshot(args.snapshot, editions["pk"])
    (args.out / "program-evidence.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
