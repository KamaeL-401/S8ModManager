"""Export the Korean retail chronicle index from the local game, read-only."""
import argparse
import collections
import csv
import hashlib
import json
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "romance-events"))
import msg

def u16(b, at):
    return struct.unpack_from("<H", b, at)[0]

def u32(b, at):
    return struct.unpack_from("<I", b, at)[0]

def unpack_names(file):
    packed = file.read_bytes()
    cursor = 0x800
    blocks = []
    for _ in range(u32(packed, 12)):
        size = u32(packed, cursor)
        blocks.append(zlib.decompress(packed[cursor + 4:cursor + 4 + size]))
        cursor = (cursor + 4 + size + 127) & ~127
    raw = b"".join(blocks)
    if len(raw) != u32(packed, 4):
        raise ValueError(f"Invalid expanded length of {file}")
    parent = u32(raw, 4)
    group = parent + u32(raw, parent + 4)
    end = group + u32(raw, parent + 8)
    table = group + u32(raw, group + 16)
    offsets = [table + u32(raw, table + 4 * i) for i in range(u16(raw, group + 8))] + [end]
    return [raw[a:b].decode("utf-16-le").split("\0", 1)[0] for a, b in zip(offsets, offsets[1:])]

def find_tables(payload, stride, min_rows=50):
    # The serialized row ID and title slot both match the index in these tables.
    pattern = bytes.fromhex("01 00 01 00")
    offset = 0
    while (marker := payload.find(pattern, offset)) >= 0:
        offset = marker + 1
        start = marker - stride
        if start < 8 or payload[marker + stride:marker + stride + 4] != bytes.fromhex("02 00 02 00"):
            continue
        count = u32(payload, start - 4)
        if count < min_rows or count > (len(payload) - start) // stride:
            continue
        if all(u32(payload, start + i * stride) == i + (i << 16) for i in range(count)):
            yield start, count


KIND = {0: "일반 필터 제외", 1: "역사", 2: "교류", 3: "의뢰", 4: "목표", 5: "고유", 6: "지도", 7: "종극"}


def require_table(payload, stride, expected):
    matches = [start for start, count in find_tables(payload, stride) if count == expected]
    if len(matches) != 1:
        raise ValueError(f"Expected one {expected}-row table of stride {stride}, got {matches}")
    return matches[0]


def file_digest(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()


def extract(game, edition):
    pk = edition == "PK"
    suffix = "_PK" if pk else ""
    stride = 36 if pk else 35
    title0, group0 = (15730, 18132) if pk else (15408, 17810)
    fixed = game / f"0010{suffix}" / "fixdata.bin"
    data = game / f"0001{suffix}_KR" / "data_msg.bin"
    message = data.with_name("GameMsg.bin")
    packed = fixed.read_bytes()
    body = zlib.decompress(packed[20:])
    if len(body) != u32(packed, 16):
        raise ValueError(f"Wrong fixdata size for {edition}")
    labels = unpack_names(data)
    groups = msg.load(message)
    if labels[title0 + 501] != "수경의 가르침" or labels[group0 + 1] != "수경의 가르침：교류":
        raise ValueError(f"Unrecognized title table for {edition}")
    events_start = require_table(body, stride, 1201)
    tales_start = require_table(body, 25, 301)
    officers = {}
    for i in range(u32(body, 4)):
        pos = 8 + 65 * i
        officers[u16(body, pos)] = labels[u16(body, pos + 2)] + labels[u16(body, pos + 4)]

    linked = []
    unlinked = []
    tale_events = collections.defaultdict(list)
    for i in range(1201):
        offset = events_start + i * stride
        row = body[offset:offset + stride]
        tale = u16(row, 7)
        if tale > 300:
            raise ValueError(f"Invalid tale ID at event {i}")
        title = labels[title0 + u16(row, 2)]
        if not tale:
            unlinked.append({"판본": edition, "사건_ID": i, "사건명": title, "사건_유형값": row[4],
                             "디스크_레코드": row.hex()})
            continue
        tale_events[tale].append(i)
        rec = tales_start + 25 * tale
        kind = body[rec + 4]
        slot = i - 499
        if not 0 <= slot < min(len(groups[216]), len(groups[217])):
            raise ValueError(f"No message pair at linked event {i}")
        ids = [u16(row, j) for j in range(stride - 6, stride, 2)]
        # BASE serialized +13..24, PK +14..25 are two triplets of EventData references.
        refs = struct.unpack_from("<6H", row, stride - 22)
        linked.append({
            "판본": edition, "사건_ID": i, "사건명": title, "묶음_ID": tale,
            "묶음명": labels[group0 + u16(body, rec + 2)], "종류값": kind, "종류": KIND[kind],
            "사건_유형값": row[4], "묶음명_문자열_ID": group0 + u16(body, rec + 2),
            "사건명_문자열_ID": title0 + u16(row, 2), "설명_키": 216 * 20000 + slot,
            "설명문": msg.plain(groups[216][slot]),
            "217_같은칸_키": 217 * 20000 + slot, "217_같은칸_문구": msg.plain(groups[217][slot]),
            **{f"대표무장{j}_ID": val or "" for j, val in enumerate(ids, 1)},
            **{f"대표무장{j}": officers[val] if val else "" for j, val in enumerate(ids, 1)},
            "대표무장_지정": "명시" if ids[0] else "명시 없음",
            **{f"관련사건_{j}": val or "" for j, val in enumerate(refs, 1)},
            "관련임무_ID": u16(row, stride - 8) or "",
            "fixdata_압축해제_오프셋": hex(offset),
        })
    tales = []
    for i in range(301):
        offset = tales_start + i * 25
        row = body[offset:offset + 25]
        tales.append({"판본": edition, "묶음_ID": i, "묶음명": labels[group0 + u16(row, 2)],
                      "종류값": row[4], "종류": KIND[row[4]], "소속_사건수": len(tale_events[i]),
                      "소속_사건_ID": " ".join(map(str, tale_events[i])),
                      "디스크_레코드": row.hex(), "fixdata_압축해제_오프셋": hex(offset)})
    summary = {
        "source_sha256": {f.relative_to(game).as_posix(): file_digest(f) for f in (fixed, data, message)},
        "events": len(linked), "unlinked_slots": len(unlinked),
        "groups_with_linked_events": sum(bool(g["소속_사건수"]) for g in tales),
        "events_per_kind": dict(sorted(collections.Counter(e["종류값"] for e in linked).items())),
        "groups_per_kind_with_events": dict(sorted(collections.Counter(
            g["종류값"] for g in tales if g["소속_사건수"]).items())),
        "event_table_start": events_start, "event_stride": stride, "tale_table_start": tales_start,
        "tale_stride": 25, "event_title_base": title0, "tale_title_base": group0,
    }
    return linked, unlinked, tales, summary


def check_snapshot(path, events, tales):
    capture = json.loads(path.read_text(encoding="utf-8"))
    by_address = {g["address"]: g["number"] for g in capture["romances"]}
    disk = {e["사건_ID"]: e for e in events}
    if len(capture["events"]) != 1201 or len(capture["romances"]) != 301:
        raise ValueError("Incomplete snapshot")
    for item in capture["events"]:
        i = item["number"]
        row = bytes.fromhex(item["raw"])
        parent = struct.unpack_from("<Q", row, 0x10)[0]
        if (by_address[parent] if parent else 0) != (disk[i]["묶음_ID"] if i in disk else 0):
            raise ValueError(f"Snapshot parent mismatch at {i}")
    for item in capture["romances"]:
        i = item["number"]
        row = bytes.fromhex(item["raw"])
        tale = tales[i]
        expected = [int(v) for v in tale["소속_사건_ID"].split()] if tale["종류값"] else []
        if row[12] != tale["종류값"] or row[0x58] > 7:
            raise ValueError(f"Unexpected snapshot layout in tale {i}")
        children = struct.unpack_from(f"<{row[0x58]}H", row, 0x4a)
        if sorted(children) != sorted(expected):
            raise ValueError(f"Snapshot child list mismatch in tale {i}")
        tale.update({"198년_캡처_자식사건수": len(children), "198년_캡처_종료연_원값": u16(row, 0x6A),
                     "198년_캡처_종료월_원값": row[0x6C]})
    for event in events:
        tale = tales[event["묶음_ID"]]
        event["198년_캡처_묶음종료연_원값"] = tale["198년_캡처_종료연_원값"]
        event["198년_캡처_묶음종료월_원값"] = tale["198년_캡처_종료월_원값"]
    return {"sha256": file_digest(path), "event_parent_slots_checked": 1201,
            "group_kind_and_child_lists_checked": 301}


def write_csv(directory, name, rows):
    # The archive opens directly in Korean Excel. Preserve original in-cell newlines.
    fields = dict.fromkeys(field for row in rows for field in row)
    with (directory / name).open("w", newline="", encoding="utf-8-sig") as stream:
        writer = csv.DictWriter(stream, fields)
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_dir", type=Path)
    parser.add_argument("--out", type=Path, default=Path(__file__).with_name("data"))
    parser.add_argument("--snapshot", type=Path, help="Optional evdump.json for snapshot cross-check")
    args = parser.parse_args()
    events, unlinked, tales, summaries = [], [], [], {}
    indexed = {}
    for edition in ("기본판", "PK"):
        rows, other, groups, summary = extract(args.game_dir, edition)
        if edition == "PK" and args.snapshot:
            summary["snapshot_cross_check"] = check_snapshot(args.snapshot, rows, groups)
        indexed[edition] = {row["사건_ID"]: row for row in rows}
        events.extend(rows)
        unlinked.extend(other)
        tales.extend(groups)
        summaries[edition] = summary
    base, pk = indexed["기본판"], indexed["PK"]
    summaries["PK_added_linked_event_ids"] = sorted(pk.keys() - base.keys())
    summaries["PK_removed_linked_event_ids"] = sorted(base.keys() - pk.keys())
    common = sorted(base.keys() & pk.keys())
    summaries["common_event_changed_ids_by_field"] = {
        field: [i for i in common if base[i][field] != pk[i][field]]
        for field in ("사건명", "묶음_ID", "묶음명", "종류값", "사건_유형값", "설명문", "217_같은칸_문구",
                      *(f"대표무장{j}_ID" for j in range(1, 4)), *(f"관련사건_{j}" for j in range(1, 7)),
                      "관련임무_ID")
    }
    args.out.mkdir(parents=True, exist_ok=True)
    write_csv(args.out, "chronicle-events.csv", events)
    write_csv(args.out, "chronicle-groups.csv", tales)
    write_csv(args.out, "event-slots-without-chronicle.csv", unlinked)
    (args.out / "catalog-evidence.json").write_text(
        json.dumps(summaries, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
