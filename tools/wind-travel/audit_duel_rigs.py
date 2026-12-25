"""Check the shipped G1M skeletons against the joint tracks of the shipped G2A clips."""
import argparse
import csv
import json
import mmap
from pathlib import Path, PureWindowsPath
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'docs/research/city-facility'))
from fdata import records, unpack


def indexed_blobs(data, catalog, archive, pattern):
    with (data / (catalog + '.fdata.info')).open(encoding='utf-8-sig', newline='') as f:
        keys = {int(row['ResHash'], 16): PureWindowsPath(row['ResSourcePath']).stem
                for row in csv.DictReader(f) if pattern.fullmatch(PureWindowsPath(row['ResSourcePath']).name)}

    if not keys:
        raise ValueError(f'{catalog}: no matching entries')
    with (data / archive).open('rb') as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as mm:
        for rec in records(mm):
            if rec[5] in keys:
                yield keys.pop(rec[5]), unpack(mm, rec)

    if keys:
        raise ValueError(f'{catalog}: missing {len(keys)} resources')


def model_rig(blob):
    offset = struct.unpack_from('<I', blob, 12)[0]
    chunks = {}
    while offset < len(blob):
        tag, version, size = struct.unpack_from('<4s4sI', blob, offset)
        if size < 12 or offset + size > len(blob):
            raise ValueError('Invalid G1M chunk size')
        chunks[tag] = blob[offset:offset + size]
        offset += size

    skeleton = chunks[b'SM1G']
    joints, _, count, slots = struct.unpack_from('<IIHH', skeleton, 12)
    indices = struct.unpack_from(f'<{slots}H', skeleton, 28)
    parents = [struct.unpack_from('<i', skeleton, joints + i * 48 + 12)[0] for i in range(count)]
    if any(p < -1 or p >= i for i, p in enumerate(parents)):
        raise ValueError('Invalid G1MS hierarchy')
    geometry = chunks[b'GM1G']
    sections = {}
    offset = 48

    for _ in range(struct.unpack_from('<I', geometry, 44)[0]):
        tag, size, entries = struct.unpack_from('<III', geometry, offset)
        sections[tag & 255] = (offset + 12, entries)
        offset += size

    offset, layouts = sections[5]
    weighted = 0
    for _ in range(layouts):
        streams = struct.unpack_from('<I', geometry, offset)[0]
        offset += 4 * (1 + streams)
        attributes = struct.unpack_from('<I', geometry, offset)[0]
        offset += 4
        semantics = {struct.unpack_from('<H', geometry, offset + 8 * i + 6)[0] for i in range(attributes)}
        weighted += {1, 2} <= semantics
        offset += 8 * attributes

    return indices, dict(bones=count, weightedLayouts=weighted, layouts=layouts,
                         clothChunks=[tag[::-1].decode() for tag in (b'ONUN', b'VNUN') if tag in chunks])


def motion(blob):
    magic, version, size, fps, packed, timing_bytes, coefficients = struct.unpack_from('<4s4sIfIII', blob)
    if (magic, version, size) != (b'_A2G', b'0400', len(blob)):
        raise ValueError('Unsupported G2A header')
    tracks, frames = packed >> 20, packed & 0xfffff
    if 32 + 4 * tracks + timing_bytes + 32 * coefficients != size:
        raise ValueError('Invalid G2A track or coefficient extent')
    ids = []
    keyed_channels = 0
    table_end = 32 + 4 * tracks

    for joint, offset in struct.iter_unpack('<HH', blob[32:table_end]):
        ids.append(joint >> 4)
        cursor = table_end + offset * 4
        for _ in range(joint & 15):
            channel, keys, first_coefficient = struct.unpack_from('<HHI', blob, cursor)
            times = struct.unpack_from(f'<{keys}H', blob, cursor + 8)
            cursor += 8 + 4 * ((keys + 1) // 2)

            if (not keys or cursor > table_end + timing_bytes or channel > 2
                    or first_coefficient + keys > coefficients or times[-1] > frames
                    or any(a >= b for a, b in zip(times, times[1:]))):
                raise ValueError('Invalid G2A channel extent or key times')

            keyed_channels += keys > 1

    return ids, dict(fps=fps, frames=frames, tracks=tracks, multiKeyChannels=keyed_channels)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    models = indexed_blobs(args.data, 'Chara', '0xabfa3235.fdata',
                           re.compile(r'(?:MP0(?:0[1-9]|1[0-6])_\w+|MH001_HORSE)_A\.g1m', re.I))
    rigs = {name.upper(): model_rig(blob) for name, blob in models}
    if len(rigs) != 17:
        raise ValueError(f'Expected 16 officers and one horse, found {len(rigs)}')
    report = {name: dict(rig, motions={}) for name, (_, rig) in sorted(rigs.items())}
    clips = indexed_blobs(args.data, 'SystemDefaultG1a', '0x34cdafe5.fdata',
                          re.compile(r'(?:50[1-4]_DUEL_\w+|5\d\d_DUEL_F_GENERAL_\w+)\.g2a', re.I))

    for clip, data in clips:
        group = int(clip[:3])
        ids, description = motion(data)
        for model, (slots, rig) in rigs.items():
            if model.startswith('MH'):
                matches = group == 504
            else:
                # Inventory common tracks for every officer; runtime clip selection
                # is a separate question from compatibility of the skeleton slots.
                matches = group in (501, 502, 503) or group == 505 + int(model[2:5])

            if matches:
                missing = [i for i in ids if i >= len(slots) or slots[i] >= rig['bones']]
                report[model]['motions'][clip] = dict(description, unmappedJoints=missing)

    args.output.write_text(json.dumps(report, indent=2), encoding='utf8')


if __name__ == '__main__':
    main()

