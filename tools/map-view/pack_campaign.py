"""1·2단계 정리가 끝난 5판 지도와 수풀 재질을 별도 폴더에 압축한다."""
import argparse
import os
from pathlib import Path
import struct
import tempfile

import numpy as np

from compress_bc7 import HEADER, DDS_SIZE, BC7, RGBA8, byte_count, copy_bytes, encode


def pack_map(src, dst):
    header = bytearray(src.read(HEADER))
    magic, version, nv, ni, instances, draws, materials, count = struct.unpack_from("<4s7I", header)
    if magic != b"S8MP" or version != 5:
        raise ValueError("5판 지도가 필요합니다")
    struct.pack_into("<I", header, 4, 6)
    dst.write(header)

    for _ in range(count):
        desc = src.read(24)
        w, h, levels, fmt, _ = struct.unpack("<4IQ", desc)
        if fmt not in (RGBA8, BC7) or not 1 <= levels <= 15:
            raise ValueError("지원하지 않는 지도 그림입니다")
        dst.write(desc)
        copy_bytes(src, dst, byte_count(w, h, levels, fmt))

    copy_bytes(src, dst, materials * 64 + draws * 72)
    if os.fstat(src.fileno()).st_size - src.tell() != nv * 32 + ni * 4 + instances * 48:
        raise ValueError("지도 형상 자료 크기가 일치하지 않습니다")
    for start in range(0, nv, 262144):
        n = min(nv - start, 262144)
        vertices = np.fromfile(src, "<f4", n * 8).reshape(n, 8)
        normals = vertices[:, 3:6]
        if not np.all(np.abs(normals) <= 1):
            raise ValueError("법선 범위를 벗어났습니다")
        packed = np.zeros(n, dtype=[("pos", "<f4", 3), ("normal", "i1", 4), ("uv", "<f4", 2)])
        packed["pos"] = vertices[:, :3]
        packed["normal"][:, :3] = np.rint(normals * 127)
        packed["uv"] = vertices[:, 6:]
        packed.tofile(dst)

    copy_bytes(src, dst, ni * 4 + instances * 48)


def pack_foliage(src, dst, work, tool):
    magic, materials, bases, count = struct.unpack("<8s3I", src.read(20))
    if magic != b"S8LEAF01" or not 0 < count <= materials:
        raise ValueError("1판 수풀 재질이 필요합니다")
    dst.write(struct.pack("<8s3I", b"S8LEAF02", materials, bases, count))
    copy_bytes(src, dst, materials * 68 + bases * 12)
    textures = []

    for _ in range(count):
        w, h, levels = struct.unpack("<3I", src.read(12))
        if w % 4 or h % 4 or not (0 < w <= 16384 and 0 < h <= 16384 and 1 <= levels <= 15):
            raise ValueError("수풀 그림 크기가 잘못되었습니다")
        textures.append((w, h, levels, src.tell()))
        src.seek(byte_count(w, h, levels, RGBA8), 1)

    if src.tell() != os.fstat(src.fileno()).st_size:
        raise ValueError("수풀 그림 크기가 일치하지 않습니다")
    encode(src, textures, set(), work, tool)
    for i, (w, h, levels, _) in enumerate(textures):
        with (work / f"t{i}_bc7.dds").open("rb") as image:
            desc = image.read(DDS_SIZE)
            if (desc[:4] != b"DDS " or struct.unpack_from("<2I", desc, 12) != (h, w)
                    or struct.unpack_from("<I", desc, 28)[0] != levels
                    or struct.unpack_from("<I", desc, 128)[0] != BC7):
                raise ValueError(f"수풀 그림 {i}의 압축 형식이 잘못되었습니다")

            dst.write(struct.pack("<3I", w, h, levels))
            copy_bytes(image, dst, byte_count(w, h, levels, BC7))
            if image.read(1):
                raise ValueError("수풀 압축 자료가 남았습니다")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("campaign", "foliage", "output", "texconv"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)

    with tempfile.TemporaryDirectory(dir=args.output) as folder:
        temp = Path(folder)
        with args.campaign.open("rb") as source, (temp / "campaign.s8map").open("wb") as target:
            pack_map(source, target)
        with args.foliage.open("rb") as source, (temp / "foliage.materials").open("wb") as target:
            pack_foliage(source, target, temp, args.texconv.resolve())
        for name in ("campaign.s8map", "foliage.materials"):
            (temp / name).replace(args.output / name)
