"""지도(.s8map 판 3)의 물 메시를 길찾기 칸에 옮겨 칸마다 수면 높이를 적는다(물이 없으면 -100).

    python water.py campaign.s8map
"""
import struct
import sys
from pathlib import Path

import numpy as np

RIVER, SEA = 7, 8  # 재질의 섞는 방식
out = Path("out/wind-travel")


def surfaces(path):
    data = np.memmap(path, "u1", "r")
    _, version, nv, ni, nn, nd, nm, nt = struct.unpack("<4s7I", data[:32].tobytes())
    if version != 3:
        raise ValueError("판 3 지도가 아니다")
    p = 128

    for _ in range(nt):
        w, h, mips = struct.unpack("<3I", data[p:p + 12].tobytes())
        p += 12 + sum(max(w >> k, 1) * max(h >> k, 1) * 4 for k in range(mips))

    kind = np.frombuffer(data[p:p + 64 * nm].tobytes(), "<i4").reshape(nm, 16)[:, 3]
    p += 64 * nm
    draws = np.frombuffer(data[p:p + 24 * nd].tobytes(), "<u4").reshape(nd, 6).astype("i8")
    p += 48 * nd
    vertices = np.frombuffer(data, "<f4", nv * 8, p).reshape(nv, 8)
    indices = np.frombuffer(data, "<u4", ni, p + 32 * nv)
    instances = np.frombuffer(data, "<f4", nn * 12, p + 32 * nv + 4 * ni).reshape(nn, 3, 4)

    for index, count, base, first, number, material in draws:
        if kind[material] in (RIVER, SEA):
            position = vertices[base + indices[index:index + count].astype("i8"), :3]
            for m in instances[first:first + number]:
                yield kind[material], (position @ m[:, :3].T + m[:, 3]).reshape(-1, 3, 3)


def main(path):
    shape = np.load(out / "terrain.npz")["height"].shape
    level, kinds = np.full(shape, -100, "f4"), np.zeros(shape, "u1")
    for kind, triangles in surfaces(path):
        grid = triangles[:, :, :2] * 3
        low = np.maximum(np.ceil(grid.min(1) - 1e-3).astype("i8"), 0)
        high = np.minimum(np.floor(grid.max(1) + 1e-3).astype("i8"), np.array(shape[::-1]) - 1)

        for i in np.flatnonzero((low <= high).all(1)):
            (ax, ay), (bx, by), (cx, cy) = grid[i]
            area = (bx - ax) * (cy - ay) - (cx - ax) * (by - ay)
            if abs(area) < 1e-9:
                continue
            x, y = np.meshgrid(np.arange(low[i, 0], high[i, 0] + 1), np.arange(low[i, 1], high[i, 1] + 1))
            v = ((x - ax) * (cy - ay) - (cx - ax) * (y - ay)) / area
            w = ((bx - ax) * (y - ay) - (x - ax) * (by - ay)) / area
            inside = (v >= -1e-3) & (w >= -1e-3) & (v + w <= 1.001)
            z = triangles[i, 0, 2] * (1 - v - w) + triangles[i, 1, 2] * v + triangles[i, 2, 2] * w
            x, y, z = x[inside], y[inside], z[inside]
            higher = z > level[y, x]
            level[y[higher], x[higher]], kinds[y[higher], x[higher]] = z[higher], kind

    np.savez_compressed(out / "water.npz", level=level, kind=kinds)
    print("강", np.count_nonzero(kinds == RIVER), "바다", np.count_nonzero(kinds == SEA))


if __name__ == "__main__":
    main(sys.argv[1])
