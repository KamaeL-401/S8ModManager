"""Check prospective Pungun rows against installed PK data. Read-only, no game launch."""
from pathlib import Path
import argparse
import struct
import sys
import zlib

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "docs/research/engi_20261128"))
from extract_catalog import require_table, unpack_names, u16, u32


def verify(game):
    data = (game / "0010_PK/fixdata.bin").read_bytes()
    body = zlib.decompress(data[20:])
    if len(body) != u32(data, 16):
        raise ValueError("Incorrect PK fixdata size")
    events = require_table(body, 36, 1201)
    groups = require_table(body, 25, 301)
    proposed_groups = range(236, 244)
    proposed_events = range(1168, 1200)

    for ids, start, size in [(proposed_groups, groups, 25), (proposed_events, events, 36)]:
        for i in ids:
            row = body[start + i * size:start + (i + 1) * size]
            if row != struct.pack("<HH", i, i) + bytes(size - 4):
                raise ValueError(f"Occupied row {i}")

    for i in range(1201):
        row = events + i * 36
        if u16(body, row + 7) in proposed_groups or any(
            x in proposed_events for x in struct.unpack_from("<6H", body, row + 14)
        ):
            raise ValueError(f"Existing reference from event {i}")

    files = sorted(game.glob("0001_PK_*/data_msg.bin"))
    if game / "0001_PK_KR/data_msg.bin" not in files:
        raise ValueError("Missing Korean titles")
    for file in files:
        names = unpack_names(file)
        occupied = [i for ids, base in [(proposed_groups, 0x46D4), (proposed_events, 0x3D72)]
                    for i in ids if names[base + i]]
        print(file.parent.name, f"{len(occupied)} occupied title cells" if occupied else "8 groups and 32 events blank")
        if file.parent.name == "0001_PK_KR" and occupied:
            raise ValueError(f"Korean titles occupied: {occupied}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, nargs="+")
    for directory in parser.parse_args().game:
        print(directory)
        verify(directory)
