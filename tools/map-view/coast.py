"""바다 수면을 강 높이까지 올려 해안과 강어귀를 잇는다. pack_map.py 다음에 한 번 돌린다.

    python tools/map-view/coast.py 판3.s8map 새지도.s8map

원본은 바다가 강보다 2칸 남짓 낮아 강이 절벽에서 끊기고, 칠해 둔 얕은 바닥이 물 밖으로 드러난다.
수면 아래로 내려간 땅의 면을 바다 면으로 쓴다(map-battle.hlsl 의 coast 가 LEVEL 높이로 편다).
"""
import struct
import sys

import cv2
import numpy as np

LEVEL = -0.2    # map-battle.hlsl 의 seaLevel 과 같다
OLD = -2.4      # 원본 바다 바닥
GROUND, OCEAN = 0, 1
SIDE, SCALE = 1830, 3


def sections(data):
    _, _, nv, ni, nn, nd, nm, nt = struct.unpack("<4s7I", data[:32].tobytes())
    at = 128
    for _ in range(nt):
        w, h, mips = struct.unpack("<3I", data[at:at + 12].tobytes())
        at += 12 + sum(max(w >> k, 1) * max(h >> k, 1) * 4 for k in range(mips))

    out = {}
    for name, size in (("materials", 64 * nm), ("draws", 24 * nd), ("bounds", 24 * nd), ("vertices", 32 * nv),
                       ("indices", 4 * ni), ("instances", 48 * nn)):
        out[name] = at, size
        at += size

    return out


def sea_mask(world):
    """원본 바다에 이어진, 수면보다 낮은 칸"""
    height = np.full((SIDE, SIDE), 99, "f4")
    points = world.reshape(-1, 3)
    at = np.clip(np.rint(points[:, :2] * SCALE).astype("i8"), 0, SIDE - 1)
    np.minimum.at(height, (at[:, 1], at[:, 0]), points[:, 2])
    height = cv2.erode(height, np.ones((3, 3)))
    _, label = cv2.connectedComponents(np.uint8(height < LEVEL), connectivity=8)
    seas = np.unique(label[height < OLD])

    return cv2.dilate(np.uint8(np.isin(label, seas[seas > 0])), np.ones((3, 3))) > 0


def main(source, dest):
    data = np.memmap(source, "u1", "r")
    part = sections(data)
    read = lambda name, kind: np.frombuffer(data, kind, part[name][1] // 4, part[name][0])
    draws, bounds = read("draws", "<u4").reshape(-1, 6).astype("i8"), read("bounds", "<f4").reshape(-1, 6)
    vertices, indices = read("vertices", "<f4").reshape(-1, 8), read("indices", "<u4")
    instances = read("instances", "<f4").reshape(-1, 3, 4)
    tiles = []

    for index, count, base, first, number, material in draws[draws[:, 5] == GROUND]:
        own = indices[index:index + count].reshape(-1, 3)
        m = instances[first]
        tiles.append((own, base, first, (vertices[base + own.astype("i8"), :3] @ m[:, :3].T + m[:, 3])))

    mask = sea_mask(np.concatenate([t[3] for t in tiles]))

    keep = draws[:, 5] != OCEAN
    out, boxes, extra, at = list(draws[keep]), list(bounds[keep]), [], len(indices)
    for own, base, first, world in tiles:
        center = np.clip(np.rint(world[..., :2].mean(1) * SCALE).astype("i8"), 0, SIDE - 1)
        wet = (world[..., 2].min(1) < LEVEL) & mask[center[:, 1], center[:, 0]]
        if not wet.any():
            continue
        box = world[wet].reshape(-1, 3)
        out.append((at, 3 * wet.sum(), base, first, 1, OCEAN))
        boxes.append((*box[:, :2].min(0), LEVEL - .01, *box[:, :2].max(0), LEVEL + .01))
        extra.append(own[wet].ravel())
        at += 3 * wet.sum()

    head = list(struct.unpack("<4s7I", data[:32].tobytes()))
    head[3], head[5] = at, len(out)
    with open(dest, "wb") as file:
        file.write(struct.pack("<4s7I", *head))
        data[32:part["draws"][0]].tofile(file)
        np.asarray(out, "<u4").tofile(file)
        np.asarray(boxes, "<f4").tofile(file)
        vertices.tofile(file)
        indices.tofile(file)
        np.concatenate(extra).astype("<u4").tofile(file)
        instances.tofile(file)

    print("바다 면", sum(map(len, extra)) // 3, "그리기", len(draws), "→", len(out))


if __name__ == "__main__":
    main(*sys.argv[1:3])
