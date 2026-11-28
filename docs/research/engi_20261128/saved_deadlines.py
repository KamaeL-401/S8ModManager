"""Count stored RomanceData expiry fields in local PK saves, grouped without save names."""
import argparse
import collections
import csv
import struct
import zlib
from pathlib import Path


def romance_records(path):
    blob = path.read_bytes()
    payload = zlib.decompress(blob[476:])
    if len(payload) != struct.unpack_from("<I", blob, 472)[0]:
        raise ValueError(f"Unexpected expanded size in {path.name}")
    marker = struct.pack("<II", 27, 301)
    end = struct.pack("<II", 28, 8)
    positions = []
    offset = payload.find(marker)
    while offset >= 0:
        pos = offset + len(marker)
        if payload[pos + 301 * 31:pos + 301 * 31 + len(end)] == end:
            positions.append(pos)
        offset = payload.find(marker, offset + 1)
    if len(positions) != 1:
        raise ValueError(f"Unsupported RomanceData section in {path.name}")
    for idx in range(301):
        start = positions[0] + idx * 31
        yield idx, struct.unpack_from("<HB", payload, start + 10)


def main():
    here = Path(__file__).resolve().parent / "data"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("save_directory", type=Path)
    parser.add_argument("--out", type=Path, default=here / "saved_deadlines.csv")
    args = parser.parse_args()
    dates = collections.defaultdict(collections.Counter)
    paths = sorted(args.save_directory.glob("*savedataPK*KR.bin"))
    if not paths:
        parser.error("No matching Korean PK saves")
    for path in paths:
        for group, (year, month) in romance_records(path):
            if year or month:
                dates[group][year, month] += 1
    with args.out.open("w", encoding="utf-8-sig", newline="") as out:
        writer = csv.writer(out, lineterminator="\n")
        writer.writerow(("묶음_ID", "종료연_원값", "종료월_원값", "유효_연월", "관측_저장수", "검사_저장수"))
        for group, values in sorted(dates.items()):
            for (year, month), count in sorted(values.items()):
                writer.writerow((group, year, month, int(year > 0 and 1 <= month <= 12), count, len(paths)))


if __name__ == "__main__":
    main()
