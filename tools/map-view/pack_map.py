"""export_map.py 가 뽑은 지도(판 2)를 화면에 보이는 구역만 그릴 수 있게 나누고(판 3), 땅 그림에 구워진 길을 지운다.

    python pack_map.py 판2.s8map 판3.s8map

그리기마다 구역 범위(최소·최대 xyz)를 그리기 표 뒤에 붙인다. 길은 roads_layer.py 의 층이 대신 그린다.
"""
import struct
import sys
from pathlib import Path

import cv2
import numpy as np

REGION = Path("../S8ModManager/out/tw-blender/regional")
TILE, FINE, LARGE = 40.0, 20.0, 30000

# 낙양에서 진류로 가는 육로를 막던 성벽 토막(가운데 자리 x0, y0, x1, y1)
GAP = 295.8, 370.5, 296.9, 373.8


def erase_roads(image):
    size = image.shape[0]
    distance = np.minimum(np.load(REGION / "check-hydro/road-distance.npy"), np.load(REGION / "wind/clear.npy"))
    at = (np.arange(size, dtype="f4") + 0.5) / size * 600
    road = (cv2.remap(distance, *np.meshgrid(at * 6, (570 - at) * 6), cv2.INTER_LINEAR,
        borderValue=99) < 0.65).astype("f4")
    keep = 1 - road
    rgb = image[..., :3].astype("f4")
    blur = lambda v: cv2.GaussianBlur(v, (0, 0), 7)
    fill = blur(rgb * keep[..., None]) / np.maximum(blur(keep), 1e-3)[..., None]
    soft = cv2.GaussianBlur(road, (0, 0), 1.5)[..., None]
    out = image.copy()
    out[..., :3] = np.clip(rgb + (fill - rgb) * np.maximum(soft, road[..., None]), 0, 255)

    return out


def mips(image):
    levels = [image]
    while max(levels[-1].shape[:2]) > 1:
        h, w = levels[-1].shape[:2]
        levels.append(cv2.resize(levels[-1], (max(w // 2, 1), max(h // 2, 1)), interpolation=cv2.INTER_AREA))

    return levels


def morton(x, y):
    code = np.zeros(len(x), "u8")
    for bit in range(12):
        code |= ((x >> bit) & 1).astype("u8") << np.uint64(2 * bit) | ((y >> bit) & 1).astype("u8") << np.uint64(2 * bit + 1)
    return code


def runs(keys):
    edge = np.flatnonzero(np.diff(keys)) + 1
    return zip(np.concatenate([[0], edge]), np.concatenate([edge, [len(keys)]]))


def main(source, dest):
    data = np.memmap(source, "u1", "r")
    magic, version, nv, ni, nn, nd, nm, nt = struct.unpack("<4s7I", data[:32].tobytes())
    if magic != b"S8MP" or version != 2:
        raise ValueError("판 2 지도가 아니다")
    p, textures = 128, []

    for _ in range(nt):
        w, h, m = struct.unpack("<3I", data[p:p + 12].tobytes())
        size = sum(max(w >> k, 1) * max(h >> k, 1) * 4 for k in range(m))
        textures.append((w, h, m, p, 12 + size))
        p += 12 + size

    materials = data[p:p + 64 * nm].tobytes()
    blend = np.frombuffer(materials, "<i4").reshape(nm, 16)[:, 3]
    p += 64 * nm
    draws = np.frombuffer(data[p:p + 24 * nd].tobytes(), "<u4").reshape(nd, 6).astype("i8")
    p += 24 * nd
    vertices = np.frombuffer(data, "<f4", nv * 8, p).reshape(nv, 8)
    p += 32 * nv
    indices = np.frombuffer(data, "<u4", ni, p).copy()
    instances = np.frombuffer(data, "<f4", nn * 12, p + 4 * ni).reshape(nn, 3, 4).copy()

    road = np.rint(np.load(dest.with_name("roads.npy"))[:, :2] * 6).astype("i8")  # roads_layer.py 가 먼저 만든다.
    clear = np.zeros((3600, 3600), "u1")
    clear[road[:, 1], road[:, 0]] = 1
    fresh = np.zeros_like(clear)  # 진류로 새로 낸 길은 숲을 지나므로 나무에 가리지 않게 더 넓게 비운다.
    fresh[374 * 6:379 * 6, 308 * 6:321 * 6] = clear[374 * 6:379 * 6, 308 * 6:321 * 6]
    circle = lambda size: cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (size, size))
    clear = (cv2.dilate(clear, circle(11)) | cv2.dilate(fresh, circle(27))) > 0
    out, bounds, sorted_groups = [], [], {}

    for index, count, base, first, number, material in draws:
        position = vertices[base + indices[index:index + count].astype("i8"), :3]
        if number == 1 and count > LARGE:
            m = instances[first]
            world = position @ m[:, :3].T + m[:, 3]
            center = world.reshape(-1, 3, 3).mean(1)[:, :2]
            tile = np.floor(center / FINE).astype("i8")
            key = (tile[:, 1] + 500) * 1000 + tile[:, 0] + 500
            inner = np.clip((center - tile * FINE) / FINE * 1024, 0, 1023).astype("i8")
            order = np.lexsort((morton(*inner.T), key))
            indices[index:index + count] = indices[index:index + count].reshape(-1, 3)[order].ravel()
            world, key = world.reshape(-1, 3, 3)[order], key[order]

            for a, b in runs(key):
                box = world[a:b].reshape(-1, 3)
                out.append((index + 3 * a, 3 * (b - a), base, first, 1, material))
                bounds.append(np.concatenate([box.min(0), box.max(0)]))

            continue

        low, high = position.min(0), position.max(0)
        group = int(first), int(number)
        if group not in sorted_groups:
            rows = instances[first:first + number]
            tile = np.floor(rows[:, :2, 3] / TILE).astype("i8")
            key = (tile[:, 1] + 500) * 1000 + tile[:, 0] + 500
            order = np.argsort(key, kind="stable")
            instances[first:first + number] = rows[order]
            sorted_groups[group] = list(runs(key[order]))

        rows = instances[first:first + number]
        center = rows[:, :, :3] @ ((low + high) / 2) + rows[:, :, 3]
        rows[(center[:, 0] > GAP[0]) & (center[:, 1] > GAP[1]) & (center[:, 0] < GAP[2]) & (center[:, 1] < GAP[3])
             & (count < 3000), :, :3] = 0

        if blend[material] == 6:  # 길을 덮는 나무
            at = np.clip(np.rint(center[:, :2] * 6).astype("i8"), 0, 3599)
            rows[clear[at[:, 1], at[:, 0]], :, :3] = 0

        radius = np.linalg.norm(high - low) / 2 * np.linalg.norm(rows[:, :, :3], axis=1).max(1)
        for a, b in sorted_groups[group]:
            out.append((index, count, base, first + a, b - a, material))
            bounds.append(np.concatenate([(center[a:b] - radius[a:b, None]).min(0),
                (center[a:b] + radius[a:b, None]).max(0)]))

    temp = dest.with_suffix(".tmp")
    with temp.open("wb") as file:
        file.write(struct.pack("<4s7I", magic, 3, nv, ni, nn, len(out), nm, nt) + data[32:128].tobytes())
        for number, (w, h, m, at, size) in enumerate(textures):
            if number == 0 and w == 8192:
                image = np.frombuffer(data, "u1", w * h * 4, at + 12).reshape(h, w, 4)
                file.write(struct.pack("<3I", w, h, m))
                for level in mips(erase_roads(image)):
                    level.tofile(file)
            else:
                data[at:at + size].tofile(file)

        file.write(materials)
        np.asarray(out, "<u4").tofile(file)
        np.asarray(bounds, "<f4").tofile(file)
        vertices.tofile(file)
        indices.tofile(file)
        instances.tofile(file)

    temp.replace(dest)
    print("그리기", nd, "→", len(out))


if __name__ == "__main__":
    main(*map(Path, sys.argv[1:3]))
