"""길 중심선을 매끄럽게 펴서 거리 그림(roads.layer)으로 만든다.

    python roads_layer.py 출력/roads.layer

파일: "S8ROAD01" → 그림 둘(너비·높이·밉 수·DXGI 형식 → 밉). 첫째는 길 중심까지의 거리(0~REACH),
둘째는 길바닥 흙(RGB)과 풀밭 잔무늬(A)다.
"""
import struct
import sys
from pathlib import Path

import cv2
import numpy as np

SIZE, SPAN, TOP, REACH, STEP = 8192, 600.0, 570.0, 0.9, 0.12
REGION = Path("../S8ModManager/out/tw-blender/regional")
LAND = REGION.parent / "battle-hybrid"


def thin(mask):
    """장-쑨 방식으로 굵은 길을 한 칸 폭 선으로 줄인다."""
    image = np.pad(mask.astype("u1"), 1)
    while True:
        changed = False
        for first in (True, False):
            n = [np.roll(image, shift, (0, 1)) for shift in
                 ((1, 0), (1, -1), (0, -1), (-1, -1), (-1, 0), (-1, 1), (0, 1), (1, 1))]
            count = sum(n)
            turns = sum((n[i] == 0) & (n[(i + 1) % 8] == 1) for i in range(8))
            a = n[0] * n[2] * (n[4] if first else n[6])
            b = (n[2] if first else n[0]) * n[4] * n[6]
            drop = (image == 1) & (count >= 2) & (count <= 6) & (turns == 1) & (a == 0) & (b == 0)

            if drop.any():
                image[drop] = 0
                changed = True

        if not changed:
            return image[1:-1, 1:-1].astype(bool)


def chains(line):
    """갈림길과 끝점 사이의 점 줄들."""
    cells = set(map(tuple, np.argwhere(line)))
    around = [(-1, 0), (0, 1), (1, 0), (0, -1), (-1, 1), (1, 1), (1, -1), (-1, -1)]

    def near(p):
        found = [(p[0] + a, p[1] + b) for a, b in around if (p[0] + a, p[1] + b) in cells]
        # 대각선 이웃은 곧은 이웃을 거쳐 갈 수 있으면 세지 않는다.
        return [q for q in found if p[0] == q[0] or p[1] == q[1]
                or ((p[0], q[1]) not in cells and (q[0], p[1]) not in cells)]

    links = {p: near(p) for p in cells}
    nodes = {p for p, q in links.items() if len(q) != 2}
    seen, result = set(), []

    def walk(start, step):
        path = [start, step]
        while path[-1] not in nodes and path[-1] != start:
            ahead = [q for q in links[path[-1]] if q != path[-2]]
            if not ahead:
                break
            path.append(ahead[0])

        return path

    for p in nodes:
        for q in links[p]:
            if (p, q) not in seen:
                path = walk(p, q)
                seen.add((path[0], path[1]))
                seen.add((path[-1], path[-2]))
                result.append(path)

    visited = {p for path in result for p in path}
    for p in cells - visited:
        if p not in visited:
            path = walk(p, links[p][0]) if links[p] else [p]
            visited.update(path)
            result.append(path)

    ends = {p for p in nodes if len(links[p]) == 1}
    return [(np.array(c, "f8")[:, ::-1] / 6, c[0] in ends or c[-1] in ends) for c in result if len(c) > 1]


def smooth(points, sigma=1.1):
    """양 끝을 둔 채 길이 방향으로 고르게 다시 찍고 부드럽게 편다."""
    length = np.concatenate([[0], np.cumsum(np.linalg.norm(np.diff(points, axis=0), axis=1))])
    n = max(int(length[-1] / STEP), 1) + 1
    at = np.linspace(0, length[-1], n)
    p = np.stack([np.interp(at, length, points[:, k]) for k in (0, 1)], 1)
    pad = min(int(3 * sigma / STEP), n - 1)
    if pad < 2:
        return p
    wide = np.concatenate([2 * p[0] - p[pad:0:-1], p, 2 * p[-1] - p[-2:-pad - 2:-1]])
    k = np.exp(-0.5 * (np.arange(-pad, pad + 1) * STEP / sigma) ** 2)
    k /= k.sum()

    return np.stack([np.convolve(wide[:, i], k, "valid") for i in (0, 1)], 1)


def centerlines():
    distance = np.minimum(np.load(REGION / "check-hydro/road-distance.npy"), np.load(REGION / "wind/clear.npy"))
    mask = cv2.morphologyEx((distance <= 0.2).astype("u1"), cv2.MORPH_CLOSE, np.ones((5, 5), "u1"))
    lines = [smooth(p) for p, loose in chains(thin(mask)) if not loose or len(p) > 9]

    return lines


def reroute(lines):
    """낙양과 진류 사이는 육로다. 원본처럼 황하를 두 번 건너지 않고 호뢰관을 지나 남쪽 기슭을 따라간다."""

    def find(a, b):
        fit = [max(np.linalg.norm(p[0] - a), np.linalg.norm(p[-1] - b)) for p in lines]
        back = [max(np.linalg.norm(p[-1] - a), np.linalg.norm(p[0] - b)) for p in lines]
        i = int(np.argmin(np.minimum(fit, back)))
        if min(fit[i], back[i]) > 1:
            raise ValueError("고칠 길을 찾지 못했다")

        return i, lines[i] if fit[i] <= back[i] else lines[i][::-1]

    luoyang, ford, xuchang, ferry = (287.2, 371.3), (305.7, 378.3), (307.3, 359.5), (316.8, 382.2)
    chenliu = (320.3, 377.7)
    drop, west = find(luoyang, ford)
    cross, _ = find(ford, ferry)
    spur, south = find(xuchang, ford)
    meet = south[south[:, 1] < 373.6][-1]
    land = np.concatenate([west[west[:, 0] < 292.3][::8],
        [(294.4, 373.2), (296.2, 372.8), (299, 373), (302.4, 373.5), meet,
                                                          (309.5, 374.2), (313.5, 375.4), (317, 376.8), chenliu]])
    kept = [p for i, p in enumerate(lines) if i not in (drop, cross, spur)]

    return kept + [smooth(land), south[south[:, 1] <= meet[1]],
                   smooth(np.array([ferry, (317.7, 380.6), (318.9, 379), chenliu])),
                   smooth(np.array([chenliu, (322.5, 378.8), (325.4, 379.7), (328, 379.4)]))]


def field(lines):
    """중심선까지의 정확한 거리."""
    a = np.concatenate([p[:-1] for p in lines])
    b = np.concatenate([p[1:] for p in lines])
    scale = SIZE / SPAN
    to = lambda p: np.stack([p[:, 0] * scale, (TOP - p[:, 1]) * scale], 1) - 0.5
    a, b, reach = to(a), to(b), REACH * scale
    out = np.full(SIZE * SIZE, 255, "f4")
    r = int(reach + STEP * scale) + 1
    dy, dx = (v.ravel() for v in np.mgrid[-r:r + 1, -r:r + 1])

    for i in range(0, len(a), 4000):
        p, q = a[i:i + 4000, None], b[i:i + 4000, None]
        c = np.rint((p + q) / 2)
        x, y = c[..., 0] + dx, c[..., 1] + dy
        d = q - p
        t = np.clip(((x - p[..., 0]) * d[..., 0] + (y - p[..., 1]) * d[..., 1]) / np.maximum((d ** 2).sum(-1), 1e-9), 0,
            1)
        value = np.hypot(x - p[..., 0] - t * d[..., 0], y - p[..., 1] - t * d[..., 1]) / reach * 255
        ok = (value < 255) & (x >= 0) & (y >= 0) & (x < SIZE) & (y < SIZE)
        np.minimum.at(out, (y[ok] * SIZE + x[ok]).astype("i8"), value[ok].astype("f4"))

    return np.rint(out).astype("u1").reshape(SIZE, SIZE)


def chain(image, dxgi):
    levels = [image]
    while max(levels[-1].shape[:2]) > 1:
        h, w = levels[-1].shape[:2]
        levels.append(cv2.resize(levels[-1], (max(w // 2, 1), max(h // 2, 1)), interpolation=cv2.INTER_AREA))

    return struct.pack("<4I", image.shape[1], image.shape[0], len(levels), dxgi) + b"".join(v.tobytes() for v in levels)


def surface():
    dirt = cv2.imread(str(LAND / "land9.png"))[..., ::-1]
    grass = cv2.imread(str(LAND / "land5.png")).astype("f4").mean(-1)
    relief = grass / np.maximum(cv2.GaussianBlur(np.tile(grass, (3, 3)), (0, 0), 60)[1024:2048, 1024:2048], 1)

    return np.dstack([dirt, np.clip(relief * 127, 0, 255).astype("u1")]).copy()


if __name__ == "__main__":
    lines = reroute(centerlines())
    print("길", len(lines), "줄", round(sum(len(p) for p in lines) * STEP), "칸")
    distance = field(lines)
    with Path(sys.argv[1]).open("wb") as file:
        file.write(b"S8ROAD01" + chain(distance, 61) + chain(surface(), 28))
    np.save(Path(sys.argv[1]).with_suffix(".npy"),
        np.concatenate([np.column_stack([p, np.full(len(p), i)]) for i, p in enumerate(lines)]))
