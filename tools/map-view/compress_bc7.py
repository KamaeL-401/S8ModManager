"""Build a version 5 campaign map from the uncompressed version 4 master.

    python tools/map-view/compress_bc7.py campaign-v4.s8map campaign-v5.s8map --texconv texconv.exe

Requires Microsoft DirectXTex texconv. All image levels come from the source
map. Cutouts, foliage and data maps keep their RGBA bytes. Other textures use
BC7_UNORM with alpha, without gamma conversion or premultiplication.
"""
import argparse
import os
import shutil
import struct
import subprocess
import tempfile
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

RGBA8, BC7 = 28, 98  # DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_BC7_UNORM
HEADER = 128
DDS_SIZE = 148


def base_hash(source, offset, size):
    # Same FNV-1a as BattleMapEnvironment::loadFoliage. Hash the original base
    # pixels so a lossy representation can still identify its foliage set.
    value = 14695981039346656037
    with source.open("rb") as src:
        src.seek(offset)
        while size:
            chunk = src.read(min(1 << 20, size))
            if not chunk:
                raise ValueError("Truncated source texture")
            size -= len(chunk)
            for byte in chunk:
                value = ((value ^ byte) * 1099511628211) & 0xffffffffffffffff

    return value


def byte_count(w, h, mips, fmt):
    total = 0
    for _ in range(mips):
        total += w * h * 4 if fmt == RGBA8 else ((w + 3) // 4) * ((h + 3) // 4) * 16
        w, h = max(1, w // 2), max(1, h // 2)

    return total


def dds_header(w, h, mips):
    flags = 0x100f | (0x20000 if mips > 1 else 0)  # DDSD_PITCH, DDSD_MIPMAPCOUNT
    caps = 0x1000 | (0x400008 if mips > 1 else 0)
    return b"DDS " + struct.pack(
        "<36I", 124, flags, h, w, w * 4, 0, mips, *([0] * 11),
        32, 4, int.from_bytes(b"DX10", "little"), *([0] * 5),
        caps, 0, 0, 0, 0, RGBA8, 3, 0, 1, 0)


def copy_bytes(src, dst, size):
    while size:
        chunk = src.read(min(4 << 20, size))
        if not chunk:
            raise ValueError("Truncated map data")
        dst.write(chunk)
        size -= len(chunk)


def read_layout(src):
    header = bytearray(src.read(HEADER))
    magic, version, vertices, indices, instances, draws, materials, count = struct.unpack_from("<4s7I", header)
    if len(header) != HEADER or magic != b"S8MP" or version != 4 or not 0 < count <= 4096:
        raise ValueError("Expected an S8MP version 4 map")
    textures = []

    for _ in range(count):
        w, h, mips = struct.unpack("<III", src.read(12))
        if not (0 < w <= 16384 and 0 < h <= 16384 and 0 < mips <= max(w, h).bit_length()):
            raise ValueError("Invalid texture dimensions or mip count")
        textures.append((w, h, mips, src.tell()))
        src.seek(byte_count(w, h, mips, RGBA8), os.SEEK_CUR)

    tail = src.tell()
    expected = tail + materials * 64 + draws * 72 + vertices * 32 + indices * 4 + instances * 48
    if expected != os.fstat(src.fileno()).st_size:
        raise ValueError("Map length does not match version 4 tables")
    keep = set()

    for _ in range(materials):
        base, detail, alpha, blend = struct.unpack_from("<4i", src.read(64))
        if alpha or blend == 6:
            keep.add(base)
        if detail >= 0:
            keep.add(detail)

    struct.pack_into("<I", header, 4, 5)
    return header, textures, tail, keep


def encode(src, textures, keep, work, tool):
    groups = defaultdict(list)
    for i, (w, h, mips, offset) in enumerate(textures):
        if i in keep or w % 4 or h % 4:
            continue
        name = f"t{i}.dds"
        groups[mips].append(name)

        with (work / name).open("wb") as image:
            image.write(dds_header(w, h, mips))
            src.seek(offset)
            copy_bytes(src, image, byte_count(w, h, mips, RGBA8))

    for mips, names in groups.items():
        print(f"BC7: {len(names)} textures with {mips} levels", flush=True)
        subprocess.run([tool, "-nologo", "-bc", "x", "-aw", "2", "-m", str(mips),
                        "-f", "BC7_UNORM", "-sx", "_bc7", *names], cwd=work, check=True)


def write_geometry(src, dst, header):
    """재질표에서 시작해 일반 그림과 원거리 나무 두 단계의 형상을 함께 정리한다."""
    import numpy as np

    nv, ni, instances, draws, materials = struct.unpack_from("<5I", header, 8)
    copy_bytes(src, dst, materials * 64)
    commands = np.fromfile(src, "<u4", draws * 6).reshape(draws, 6)
    bounds = src.read(draws * 24)
    trees = np.fromfile(src, "<u4", draws * 6).reshape(-1, 3)
    vertices = np.fromfile(src, "V32", nv)
    indices = np.fromfile(src, "<u4", ni)

    # 위치, 법선, 그림 좌표를 바이트 단위로 비교하고 첫 등장 순서를 유지한다.
    _, first, inverse = np.unique(vertices, return_index=True, return_inverse=True)
    order = first.argsort()
    remap = order.argsort().astype("<u4")[inverse.ravel()]
    shared = {}
    size = 0

    # 일반 명령은 시작, 개수, 기준 정점 순이고 원거리 나무는 앞 두 칸이 반대다.
    for table, start_col, count_col in ((commands, 0, 1), (trees, 1, 0)):
        for row in table:
            start, count, base = int(row[start_col]), int(row[count_col]), int(row[2])
            if not count:
                row[start_col] = row[2] = 0
                continue

            block = indices[start:start + count]
            if len(block) != count or base + int(block.max()) >= nv:
                raise ValueError("그리기 범위가 지도 형상 자료를 벗어났습니다")
            mapped = remap[block + base]

            # 기준 정점만 다른 삼각형 목록도 한 번만 저장한다.
            row[2] = mapped.min()
            mapped -= row[2]
            key = mapped.tobytes()

            if key not in shared:
                shared[key] = size
                size += count

            row[start_col] = shared[key]

    commands.tofile(dst)
    dst.write(bounds)
    trees.tofile(dst)
    vertices[first[order]].tofile(dst)
    for block in shared:
        dst.write(block)
    copy_bytes(src, dst, instances * 48)
    dst.seek(8)
    dst.write(struct.pack("<2I", len(first), size))
    dst.seek(0, os.SEEK_END)
    print(f"정점 {nv:,} → {len(first):,}, 인덱스 {ni:,} → {size:,}")


def write_map(src, dst, work, header, textures, tail, keep, hashes):
    total = compressed = count = 0
    dst.write(header)
    for i, (w, h, mips, offset) in enumerate(textures):
        raw = byte_count(w, h, mips, RGBA8)
        total += raw
        keep_rgba = i in keep or w % 4 or h % 4
        fmt = RGBA8 if keep_rgba else BC7
        dst.write(struct.pack("<4IQ", w, h, mips, fmt, hashes[i].result()))

        if keep_rgba:
            src.seek(offset)
            copy_bytes(src, dst, raw)
            compressed += raw
            continue

        size = byte_count(w, h, mips, BC7)
        with (work / f"t{i}_bc7.dds").open("rb") as image:
            data = image.read(DDS_SIZE)
            if (data[:4] != b"DDS " or data[84:88] != b"DX10" or
                    struct.unpack_from("<2I", data, 12) != (h, w) or
                    struct.unpack_from("<I", data, 28)[0] != mips or
                    struct.unpack_from("<4I", data, 128) != (BC7, 3, 0, 1) or
                    os.fstat(image.fileno()).st_size != DDS_SIZE + size):
                raise ValueError(f"Unexpected BC7 image at texture {i}")

            copy_bytes(image, dst, size)

        count += 1
        compressed += size

    src.seek(tail)
    write_geometry(src, dst, header)
    print(f"Textures: {count} BC7, {len(textures) - count} RGBA8. {total:,} -> {compressed:,} bytes.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--texconv", default="texconv.exe")
    parser.add_argument("--workers", type=int, default=min(3, os.cpu_count() or 1))
    args = parser.parse_args()

    if args.source.resolve() == args.output.resolve() or (
            args.output.exists() and args.source.samefile(args.output)):
        parser.error("Write the converted map to a different file")

    tool = shutil.which(args.texconv)
    if not tool:
        parser.error("Set --texconv to the path of Microsoft DirectXTex texconv.exe")
    args.output.parent.mkdir(parents=True, exist_ok=True)

    with args.source.open("rb") as src, tempfile.TemporaryDirectory(dir=args.output.parent) as tmp:
        work = Path(tmp)
        header, textures, tail, keep = read_layout(src)
        with ProcessPoolExecutor(max_workers=args.workers) as pool:
            hashes = [pool.submit(base_hash, args.source, offset, w * h * 4) for w, h, _, offset in textures]
            encode(src, textures, keep, work, Path(tool).resolve())
            with (work / "map.tmp").open("wb") as dst:
                write_map(src, dst, work, header, textures, tail, keep, hashes)

        os.replace(work / "map.tmp", args.output)


if __name__ == "__main__":
    main()
