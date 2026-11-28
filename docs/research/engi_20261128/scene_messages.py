"""Index scene records and Korean message references from an installed copy."""

import argparse
import csv
from functools import lru_cache
from pathlib import Path
import struct
import zlib


def words(buf, offset, count):
    return struct.unpack_from(f"<{count}I", buf, offset)


def decompress(blob):
    if blob[:4] != b"zp1\0":
        raise ValueError("Expected zp1 archive")
    size, chunk_size, count = words(blob, 4, 3)
    chunks = []
    pos = 0x800
    for i in range(count):
        packed, = words(blob, pos, 1)
        chunk = zlib.decompress(blob[pos + 4:pos + 4 + packed])
        if len(chunk) != min(chunk_size, size - i * chunk_size):
            raise ValueError("Unexpected decompressed chunk size")
        chunks.append(chunk)
        pos = (pos + 4 + packed + 127) & ~127
    raw = b"".join(chunks)
    if len(raw) != size:
        raise ValueError("Incomplete zp1 archive")
    return raw


def parts(buf, directory_offset):
    count, = words(buf, 4 if directory_offset == 16 else 0, 1)
    previous = directory_offset + 8 * count
    for i in range(count):
        offset, length = words(buf, directory_offset + 8 * i, 2)
        if offset < previous or offset + length > len(buf):
            raise ValueError("Invalid resource directory")
        yield buf[offset:offset + length]
        previous = offset + length


def load_members(archive):
    blob = archive.read_bytes()
    if blob[:4] != b"LINK":
        raise ValueError("Expected LINK archive")
    return list(parts(blob, 16))


def load_messages(path):
    groups = []
    for group in parts(decompress(path.read_bytes()), 4):
        n, = words(group, 0, 1)
        offsets = (*words(group, 4, n), len(group))
        if offsets[0] < 4 + 4*n or list(offsets) != sorted(offsets):
            raise ValueError("Invalid message index")
        groups.append([group[a:b] for a, b in zip(offsets, offsets[1:])])
    return groups


# PK message converter, ordinary scene path. The upper bound is inclusive and
# the next group starts at local index 1. Some scene contexts only use group 23.
GROUP_LIMITS = ((23, 3410), (24, 800), (25, 345), (26, 448), (27, 318),
                (28, 127), (30, 266), (31, 332), (32, 295), (33, 100),
                (34, 237), (35, 43), (36, 309), (37, 1298), (231, 1259))


def message_key(message):
    for group, limit in GROUP_LIMITS:
        if message <= limit:
            return group * 20000 + message
        message -= limit
    raise ValueError("Message outside PK conversion table")


def tokens(cell):
    literals, refs = [], []
    at = 0
    while at < len(cell):
        if cell.startswith(b"\x07\x07\x01", at):
            start = at + 3
            at = start
            while at + 2 < len(cell) and not cell.startswith(b"\x07\x07\x02", at):
                at += 2
            if not cell.startswith(b"\x07\x07\x02", at):
                raise ValueError("Unterminated literal")
            literal = cell[start:at].decode("utf-16-le")
            if literal:
                literals.append(literal)
            at += 3
        elif cell.startswith(b"\x01\x4a", at):
            refs.append(words(cell, at + 2, 1)[0])
            at += 6
        else:
            at += 1
    return literals, refs


def display_literal_cell(cell):
    """Preserve the positions of text substitutions and unexpanded controls."""
    fragments = []
    pos = 0
    while pos < len(cell):
        start = cell.find(b"\x07\x07\x01", pos)
        control = cell[pos:start if start != -1 else len(cell)]
        if start == -1 and control.endswith(b"\x05\x05\x05"):
            control = control[:-3]
        if control:
            fragments.append("[" + control.hex(" ") + "]")
        if start == -1:
            break
        pos = start + 3
        end = pos
        while cell[end:end + 3] != b"\x07\x07\x02":
            if end + 2 >= len(cell):
                raise ValueError("Unterminated literal")
            end += 2
        fragments.append(cell[pos:end].decode("utf-16-le"))
        pos = end + 3
    return "".join(fragments)


def resolver(groups):
    @lru_cache(maxsize=None)
    def resolve(key):
        group, local = divmod(key, 20000)
        literals, refs = tokens(groups[group][local])
        leaves = set([key] if literals else [])
        for child in set(refs):
            leaves.update(resolve(child))
        return sorted(leaves)
    return resolve


def xl_rows(member):
    for xl, data in enumerate(parts(decompress(member), 4)):
        total, fields, nrows, stride = struct.unpack_from("<4H", data, 4)
        head, = words(data, 16, 1)
        size_valid = total == len(data) or (total == 0 and nrows == 0)
        if (data[:4] != b"XL\x13\0" or not size_valid or (fields, stride, head) != (38, 78, 60)
                or data[20:58] != bytes([2] * 37 + [4]) or len(data) != head + nrows * stride):
            raise ValueError(f"Unexpected XL layout in entry {xl}")
        for ordinal, row in enumerate(struct.iter_unpack("<37HI", data[head:])):
            yield xl, ordinal, row


def scene_blocks(archive, member):
    for scene, data in enumerate(parts(decompress(member), 4)):
        if data[:4] != b"C31S" or len(data) % 4:
            raise ValueError("Unexpected scene format")
        array = words(data, 0, len(data) // 4)
        count = array[3]
        code = array[4 + count:]
        offsets = [offset // 4 for offset in array[4:4 + count]] + [len(code)]
        if offsets != sorted(offsets) or offsets[0] != 0 or any(n % 4 for n in array[4:4 + count]):
            raise ValueError("Invalid scene block offsets")
        for block, (start, end) in enumerate(zip(offsets, offsets[1:])):
            yield archive, scene, block, code[start:end]


def find_scene_dialogue(members):
    from scene_commands import scene_commands

    for archive, scene, index, _, word, op, operands, _, _ in scene_commands(members):
        if op == 1700:
            xl, = operands
            yield archive, scene, index, word, xl, "command-boundary"


def join_numbers(values):
    return " ".join(map(str, values))


def command_fields(row, start, end):
    return " ".join(f"{row[i]}/{row[i+1]}" for i in range(start, end, 2)
                    if row[i] or row[i + 1] not in (0, 65535))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="SAN8R installation directory")
    parser.add_argument("out", type=Path, help="Directory for both CSV files")
    parser.add_argument("--show", type=int, help="Also print local text alternatives for one XL")
    args = parser.parse_args()
    members = load_members(args.game / "RES_PK/res_0004.bin")
    groups = load_messages(args.game / "0001_PK_KR/GameMsg.bin")
    resolve = resolver(groups)
    args.out.mkdir(parents=True, exist_ok=True)
    with (args.out / "dialogue_rows.csv").open("w", encoding="utf-8", newline="") as f:
        out = csv.writer(f, lineterminator="\n")
        out.writerow(("xl", "row", "place", "left", "left_flag", "center", "center_flag",
                      "right", "right_flag", "side", "speaker", "message", "face", "commands",
                      "insert_1", "insert_2", "insert_3", "insert_4", "extra_pairs", "last_u32",
                      "group", "cell", "literal_keys"))
        for xl, ordinal, row in xl_rows(members[2]):
            key = message_key(row[9]) if row[9] not in (0, 65535) else None
            leaves = resolve(key) if key is not None else []
            group, cell = divmod(key, 20000) if key is not None else ("", "")
            out.writerow((xl, ordinal, *row[:11], command_fields(row, 11, 21),
                          *row[21:25], command_fields(row, 25, 37), row[37],
                          group, cell, join_numbers(leaves)))
            if args.show == xl and key is not None:
                for leaf in leaves:
                    g, i = divmod(leaf, 20000)
                    print(f"XL {xl} [{ordinal}] speaker={row[8]} {g}/{i}",
                          display_literal_cell(groups[g][i]))
    with (args.out / "scene_dialogue.csv").open("w", encoding="utf-8", newline="") as f:
        out = csv.writer(f, lineterminator="\n")
        out.writerow(("scene_archive", "scene", "block", "word_in_block", "xl", "evidence"))
        out.writerows(find_scene_dialogue(members))


if __name__ == "__main__":
    main()
