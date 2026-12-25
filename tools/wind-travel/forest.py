"""지도 파일의 나무 배치로 수풀이 우거진 자리를 구한다: forest.npy(이동 칸마다 나무가 덮은 정도).

    python tools/wind-travel/forest.py <campaign.s8map>
"""
import struct
import sys

import cv2
import numpy as np


def trees(path):
    """나무마다 (x, y, 반지름, 키)."""
    data = np.memmap(path, "u1", "r")
    _, _, vertices, indices, instances, draws, materials, textures = struct.unpack("<4s7I", data[:32].tobytes())
    at = 128

    for _ in range(textures):
        w, h, mips = struct.unpack("<3I", data[at:at + 12].tobytes())
        at += 12 + sum(max(w >> i, 1) * max(h >> i, 1) * 4 for i in range(mips))

    blend = np.frombuffer(data[at:at + 64 * materials].tobytes(), "<i4").reshape(materials, 16)[:, 3]
    at += 64 * materials
    table = np.frombuffer(data[at:at + 24 * draws].tobytes(), "<u4").reshape(draws, 6).astype("i8")
    at += 48 * draws  # 그리기마다 구역 범위 24바이트가 더 있다.
    vertex = np.frombuffer(data, "<f4", vertices * 8, at).reshape(vertices, 8)
    at += 32 * vertices
    index = np.frombuffer(data, "<u4", indices, at)
    rows = np.frombuffer(data, "<f4", instances * 12, at + 4 * indices).reshape(instances, 3, 4)
    out, boxes = [], {}

    for first, count, base, start, number, material in table:
        if blend[material] != 6:
            continue
        key = first, base
        if key not in boxes:
            p = vertex[base + index[first:first + count].astype("i8"), :3]
            boxes[key] = p.min(0), p.max(0)

        low, high = boxes[key]
        m = rows[start:start + number]
        size = np.linalg.norm(m[:, :, :3], axis=1).max(1)
        centre = m[:, :, :3] @ ((low + high) / 2) + m[:, :, 3]
        out.append(np.column_stack([centre[:, :2], size * max(high[:2] - low[:2]) / 2,
            size * (high[2] - low[2])])[size > 0])

    return np.concatenate(out)


if __name__ == "__main__":
    rows, cols = np.load("out/wind-travel/terrain.npz")["height"].shape
    canopy = np.zeros((rows * 2, cols * 2), "u1")
    for x, y, radius, height in trees(sys.argv[1]):
        if height > .6:  # 덤불은 막지 않는다.
            cv2.circle(canopy, (int(x * 6), int(y * 6)), max(1, int(radius * 4.5)), 1, -1)

    cover = cv2.resize(cv2.GaussianBlur(canopy.astype("f4"), (0, 0), 9), (cols, rows), interpolation=cv2.INTER_AREA)
    np.save("out/wind-travel/forest.npy", cover)
    print("우거진 칸", np.count_nonzero(cover > .45), "/", cover.size)
