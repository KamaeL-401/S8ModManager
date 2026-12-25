"""기법 화면의 그림 재료를 모두 코드로 그린다(다른 게임의 그림을 쓰지 않는다).

기법 자료(위치·선행·이름·설명)만 읽고, 나무 먹 재료(순서·결·모양), 흐름 지도, 종이, 설명창 먹,
꽃 송이, 표식, 단추를 새로 만든다. 게임 쪽 셰이더와 연출 코드는 그대로 쓴다: 파일 이름과 형식은
build_reform_preview.py 가 만들던 것과 같다.

    python build_reform_art.py [<기법 자료 json>] [<출력 폴더>]
"""
from __future__ import annotations

import gzip
import json
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

from build_titles import g1t

ROOT = Path(__file__).resolve().parents[2]
NODES = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "out/reform-original/reform-nodes.ko.json"
OUTPUT = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT / "out/reform-art/reform-bloom"
HEADER = (ROOT / "src/scripting/managed/S8.Titles/assets/lineage-ceremony-rim.g1t").read_bytes()
SERIF = "C:/Windows/Fonts/HANBatangB.ttf"
BODY = "C:/Windows/Fonts/malgun.ttf"
BODY_BOLD = "C:/Windows/Fonts/malgunbd.ttf"
W, H = 1920, 1080

# 잠긴 가지는 이만큼 옅게 둔다(열리면 가지 조각이 다시 채운다).
LOCKED_FADE = 0.8
# 꽃 셰이더의 자람(C# BloomConstants 의 Kit.w 와 같아야 한다).
GROW = 4

# 오행 갈래의 표식 색.
ELEMENT_COLOUR = {"wood": (74, 116, 62), "fire": (164, 44, 40), "earth": (158, 116, 44),
                  "metal": (104, 104, 112), "water": (44, 84, 138)}
CATEGORY = {"wood": "농업 개혁", "metal": "기반시설과 경제", "earth": "행정 개혁",
            "fire": "군사 정책", "water": "철학과 교역"}


# ── 공용 ──────────────────────────────────────────────────────────────────────

def resize_channels(picture: Image.Image, size: tuple[int, int]) -> Image.Image:
    """채널마다 따로 크기를 바꾼다(알파가 순서 값이라 곱해 줄이면 안 된다)."""
    return Image.merge(picture.mode, [band.resize(size, Image.Resampling.LANCZOS) for band in picture.split()])


def raw_g1t(picture: Image.Image, size: tuple[int, int] | None = None) -> bytes:
    """압축 없는 g1t(형식 1, BGRA). 먹 재료의 순서·모양 값을 덩어리로 뭉개지 않는다."""
    if size:
        picture = resize_channels(picture, size)
    width, height = picture.size
    pixels = np.asarray(picture.convert("RGBA"))[..., [2, 1, 0, 3]].tobytes()
    raw = bytearray(HEADER[:56])
    raw[37] = 0x01
    raw[38] = (height.bit_length() - 1) * 16 + (width.bit_length() - 1)
    raw[8:12] = (56 + len(pixels)).to_bytes(4, "little")

    return bytes(raw) + pixels


def save(name: str, picture: Image.Image, size: tuple[int, int] | None = None) -> None:
    if size:
        picture = picture.resize(size, Image.Resampling.LANCZOS)
    (OUTPUT / name).write_bytes(g1t(picture, HEADER))


def ink_kit(order: np.ndarray, grain: np.ndarray, shape: np.ndarray) -> Image.Image:
    """셰이더 먹 재료: g 결, b 모양, a 닿는 순서."""
    channels = [np.zeros_like(order), grain, shape, order]
    return Image.fromarray(np.rint(np.clip(np.dstack(channels), 0, 1) * 255).astype("uint8"), "RGBA")


def periodic_noise(shape: tuple[int, int], smooth: float, seed: int, power: float = 1.0) -> np.ndarray:
    """가장자리가 이어지는 잡음(0~1). smooth 는 가장 큰 무늬의 크기(화소)."""
    rng = np.random.default_rng(seed)
    field = np.fft.fft2(rng.standard_normal(shape))
    fy = np.fft.fftfreq(shape[0])[:, None]
    fx = np.fft.fftfreq(shape[1])[None, :]
    radius = np.sqrt(fx * fx + fy * fy)
    spectrum = np.exp(-(radius * smooth) ** 2 * 0.5) / np.maximum(radius, 1.0 / max(shape)) ** power
    out = np.real(np.fft.ifft2(field * spectrum))
    out -= out.min()

    return out / max(out.max(), 1e-9)


def blur(field: np.ndarray, radius: float) -> np.ndarray:
    """가우스 흐림(주파수 영역). 가장자리 바깥은 0 으로 본다."""
    pad = int(radius * 3)
    padded = np.pad(field.astype(np.float64), pad)
    fy = np.fft.fftfreq(padded.shape[0])[:, None]
    fx = np.fft.rfftfreq(padded.shape[1])[None, :]
    kernel = np.exp(-2 * (math.pi * radius) ** 2 * (fx * fx + fy * fy))
    out = np.fft.irfft2(np.fft.rfft2(padded) * kernel, s=padded.shape)

    return out[pad:pad + field.shape[0], pad:pad + field.shape[1]]


def smoothstep(edge0: float, edge1: float, x: np.ndarray) -> np.ndarray:
    t = np.clip((x - edge0) / (edge1 - edge0), 0, 1)
    return t * t * (3 - 2 * t)


# ── 나무 뼈대 ─────────────────────────────────────────────────────────────────

class Stroke:
    """붓 한 획: 중심선 점들과 그 점의 반지름. owner 는 이 획이 열리는 기법(-1 은 처음부터 보이는 줄기)."""

    def __init__(self, points: np.ndarray, radii: np.ndarray, owner: int, start: float):
        self.points, self.radii, self.owner = points, radii, owner
        steps = np.r_[0, np.cumsum(np.linalg.norm(np.diff(points, axis=0), axis=1))]
        self.distance = start + steps  # 밑동에서 이 점까지 먹이 지나온 길이

    @property
    def end_distance(self) -> float:
        return float(self.distance[-1])


def bezier(p0, p1, p2, p3, count: int) -> np.ndarray:
    t = np.linspace(0, 1, count)[:, None]
    return ((1 - t) ** 3) * p0 + 3 * ((1 - t) ** 2) * t * p1 + 3 * (1 - t) * t * t * p2 + t ** 3 * p3


def chaikin(points: np.ndarray, rounds: int) -> np.ndarray:
    for _ in range(rounds):
        q = points[:-1] * 0.75 + points[1:] * 0.25
        r = points[:-1] * 0.25 + points[1:] * 0.75
        points = np.vstack([points[:1], np.column_stack([q, r]).reshape(-1, 2), points[-1:]])

    return points


def bough(start, end, rng, bend: float, droop: float) -> np.ndarray:
    """두 점을 잇는 매화 가지: 크게 한 번 휘고, 마디마다 꺾인다(모서리는 조금만 둥글린다)."""
    start, end = np.asarray(start, float), np.asarray(end, float)
    span = end - start
    length = float(np.linalg.norm(span)) or 1.0
    side = np.array([-span[1], span[0]]) / length
    sway = rng.uniform(-1, 1) * bend
    joints = max(2, int(length / 55))
    ts = np.linspace(0, 1, joints + 1)
    points = [start + span * t + side * length * sway * math.sin(math.pi * t) + np.array([0, droop * length * t * t])
              for t in ts]
    for k in range(1, joints):
        points[k] = points[k] + side * rng.uniform(-0.16, 0.16) * length / joints
    line = chaikin(np.array(points), 2)

    # 고르게 나눈다(붓 도장 간격이 고르도록).
    steps = np.r_[0, np.cumsum(np.linalg.norm(np.diff(line, axis=0), axis=1))]
    marks = np.linspace(0, steps[-1], max(8, int(steps[-1] / 2)))
    return np.column_stack([np.interp(marks, steps, line[:, 0]), np.interp(marks, steps, line[:, 1])])


def nearest(strokes: list[Stroke], point) -> tuple[Stroke, int]:
    best, best_index, best_gap = strokes[0], 0, float("inf")
    for stroke in strokes:
        gaps = np.linalg.norm(stroke.points - point, axis=1)
        index = int(np.argmin(gaps))

        # 굵은 줄기에 붙는 쪽을 조금 더 반긴다(가는 잔가지 끝에 큰 가지가 달리지 않게).
        gap = gaps[index] - stroke.radii[index] * 2.5
        if gap < best_gap:
            best, best_index, best_gap = stroke, index, gap

    return best, best_index


def grow_tree(nodes: list[dict], seed: int = 8) -> list[Stroke]:
    rng = np.random.default_rng(seed)
    keys = [node["Key"] for node in nodes]
    centre = {node["Key"]: np.array(node["Position"], float) + 17 for node in nodes}
    children: dict[str, list[str]] = {key: [] for key in keys}

    for node in nodes:
        if node["Requires"]:
            children[node["Requires"][0]].append(node["Key"])

    weight: dict[str, int] = {}

    def total(key: str) -> int:
        if key not in weight:
            weight[key] = 1 + sum(total(child) for child in children[key])
        return weight[key]

    for key in keys:
        total(key)

    strokes: list[Stroke] = []
    # 밑동은 왼쪽 아래 화면 밖에서 솟아 오른쪽 위로 크게 휜다. 뿌리 두 갈래가 땅을 움켜쥔다.
    trunk_line = np.vstack([
        bezier(np.array([190., 1150.]), np.array([240., 960.]), np.array([180., 860.]), np.array([330., 800.]), 120),
        bezier(np.array([330., 800.]), np.array([520., 730.]), np.array([760., 700.]), np.array([930., 600.]), 160)[1:],
        bezier(np.array([930., 600.]), np.array([1050., 530.]), np.array([1150., 470.]), np.array([1290., 430.]),
            120)[1:],
    ])
    along = np.linspace(0, 1, len(trunk_line))

    # 줄기 굵기는 마디마다 불룩하고 잘록하다.
    trunk_radii = (58 * (1 - along) ** 1.35 + 9) * (1 + 0.16 * np.sin(along * 23 + 1.3) * np.sin(along * 7.1))
    strokes.append(Stroke(trunk_line, trunk_radii, -1, 0.0))
    for root_start, root_end in (((230, 1060), (60, 1110)), ((250, 1050), (420, 1120))):
        line = bough(root_start, root_end, rng, 0.12, 0.05)
        strokes.append(Stroke(line, np.linspace(26, 6, len(line)), -1, 30.0))

    roots = sorted((k for k in keys if not centre_requires(nodes, k)),
                   key=lambda k: np.linalg.norm(centre[k] - trunk_line[0]))
    index_of = {key: i for i, key in enumerate(keys)}
    end_of: dict[str, Stroke] = {}

    for key in roots:
        host, at = nearest(strokes, centre[key])
        line = bough(host.points[at], centre[key], rng, 0.16, 0.04)
        size = math.sqrt(weight[key])
        radii = np.linspace(min(host.radii[at] * 0.8, 3.5 + 3.2 * size), 2.2 + 1.3 * size, len(line))
        stroke = Stroke(line, radii, -1, float(host.distance[at]))
        strokes.append(stroke)
        end_of[key] = stroke

    def branch_out(key: str) -> None:
        for child in children[key]:
            parent_stroke = end_of[key]
            line = bough(centre[key], centre[child], rng, 0.18, 0.06)
            size = math.sqrt(weight[child])
            radii = np.linspace(min(parent_stroke.radii[-1], 1.8 + 1.5 * size), 1.3 + 0.9 * size, len(line))
            stroke = Stroke(line, radii, index_of[child], parent_stroke.end_distance)
            strokes.append(stroke)
            end_of[child] = stroke
            branch_out(child)

    for key in roots:
        branch_out(key)

    # 잔가지: 기법마다 한두 갈래가 마디 너머로 뻗고, 줄기 곳곳에서도 짧은 가지가 돋는다.
    for key in keys:
        base = end_of[key]
        heading = base.points[-1] - base.points[-6]
        heading /= np.linalg.norm(heading) or 1

        for _ in range(int(rng.integers(1, 3))):
            angle = math.atan2(heading[1], heading[0]) + rng.uniform(-0.9, 0.9)
            reach = rng.uniform(28, 85)
            tip = centre[key] + np.array([math.cos(angle), math.sin(angle) - 0.25]) * reach
            line = bough(centre[key], tip, rng, 0.2, 0.05)
            radii = base.radii[-1] * 0.7 * (1 - np.linspace(0, 1, len(line))) ** 0.6 + 0.5
            owner = -1 if base.owner < 0 else base.owner
            strokes.append(Stroke(line, radii, owner, base.end_distance))

    for _ in range(12):
        at = int(rng.integers(40, len(trunk_line) - 20))
        point = trunk_line[at]
        tangent = trunk_line[at + 5] - trunk_line[at - 5]
        tangent /= np.linalg.norm(tangent)
        normal = np.array([tangent[1], -tangent[0]]) * rng.choice([-1, 1])
        if normal[1] > 0.3:
            normal = -normal  # 아래로 처지는 잔가지는 적게
        tip = point + (normal * 0.8 + tangent * rng.uniform(-0.2, 0.7)) * rng.uniform(60, 190)
        line = bough(point, tip, rng, 0.22, 0.08)
        radii = (trunk_radii[at] * 0.22 + 2) * (1 - np.linspace(0, 1, len(line))) ** 0.6 + 0.5
        twig = Stroke(line, radii, -1, float(strokes[0].distance[at]))
        strokes.append(twig)

        # 한 번 갈라진다.
        fork = int(len(line) * rng.uniform(0.45, 0.7))
        heading = line[fork] - line[fork - 3]
        angle = math.atan2(heading[1], heading[0]) + rng.choice([-1, 1]) * rng.uniform(0.5, 0.9)
        far = line[fork] + np.array([math.cos(angle), math.sin(angle)]) * rng.uniform(30, 70)
        branch = bough(line[fork], far, rng, 0.2, 0.04)
        strokes.append(Stroke(branch, radii[fork] * 0.8 * (1 - np.linspace(0, 1, len(branch))) ** 0.6 + 0.5, -1,
                              float(twig.distance[fork])))

    return strokes


def centre_requires(nodes: list[dict], key: str) -> list[str]:
    return next(node["Requires"] for node in nodes if node["Key"] == key)


# ── 붓으로 그리기 ─────────────────────────────────────────────────────────────

BRISTLES = periodic_noise((256, 1024), 2.0, 31, power=0.6)  # 가로: 획을 가로지르는 털, 세로: 획을 따라


def bristle(across: np.ndarray, along: np.ndarray, seed: float) -> np.ndarray:
    """마른 붓 자국: 획을 가로지르는 위치마다 털 하나가 획을 따라 길게 끌린다."""
    rows = ((across * 0.5 + 0.5) * 60 + seed * 37) % BRISTLES.shape[0]
    cols = (along * 0.08 + seed * 101) % BRISTLES.shape[1]

    return BRISTLES[rows.astype(int), cols.astype(int)]


def paint(strokes: list[Stroke], max_distance: float):
    """획들을 화면 크기로 그린다. 돌려주는 것: 모양, 닿는 순서, 흐름 방향, 기법별 덮임."""
    shape = np.zeros((H, W))
    order = np.ones((H, W))
    direction = np.zeros((H, W, 2))
    owned: dict[int, np.ndarray] = {}
    rough = periodic_noise((64, 1024), 3.0, 77)

    for number, stroke in enumerate(strokes):
        seed = number * 0.6180339
        tangents = np.gradient(stroke.points, axis=0)
        tangents /= np.maximum(np.linalg.norm(tangents, axis=1, keepdims=True), 1e-6)
        mask = None
        if stroke.owner >= 0:
            mask = owned.setdefault(stroke.owner, np.zeros((H, W), dtype=np.float32))
        step_from = 0

        for i in range(len(stroke.points)):
            r = float(stroke.radii[i])
            if i > step_from and np.linalg.norm(stroke.points[i] - stroke.points[step_from]) < max(0.6, r * 0.22):
                continue
            step_from = i

            # 테두리가 들쭉날쭉하다: 반지름이 획을 따라 흔들린다.
            wobble = rough[int(number * 7) % 64, int(stroke.distance[i] * 0.6) % 1024]
            r *= 0.82 + 0.36 * wobble
            cx, cy = stroke.points[i]
            x0, x1 = max(int(cx - r - 2), 0), min(int(cx + r + 3), W)
            y0, y1 = max(int(cy - r - 2), 0), min(int(cy + r + 3), H)
            if x0 >= x1 or y0 >= y1:
                continue
            ys, xs = np.mgrid[y0:y1, x0:x1]
            dx, dy = xs + 0.5 - cx, ys + 0.5 - cy
            tx, ty = tangents[i]
            across = (dx * -ty + dy * tx) / max(r, 0.5)
            reach = np.sqrt(dx * dx + dy * dy) / max(r, 0.5)

            # 테두리는 굵기와 상관없이 2~3 화소만 부드럽다(굵은 줄기 가장자리가 뿌옇지 않게).
            soft = min(0.28, 2.6 / max(r, 0.5))
            cover = smoothstep(1.0, 1.0 - soft, reach)

            # 굵은 획일수록 털 자국이 뚜렷하다. 가는 잔가지는 거의 꽉 찬 먹.
            dry = bristle(across, stroke.distance[i], seed)
            dryness = min(0.8, r / 45)

            # 굵은 획은 가장자리로 갈수록 붓털이 갈라져 종이가 비친다.
            split = dryness * smoothstep(0.62, 0.22, dry) * (0.45 + 0.55 * np.abs(across))
            cover = cover * (1 - split)
            region = shape[y0:y1, x0:x1]
            stronger = cover > region
            region[stronger] = cover[stronger]
            arrive = stroke.distance[i] / max_distance
            hit = cover > 0.15
            np.minimum(order[y0:y1, x0:x1], np.where(hit, arrive, 1.0), out=order[y0:y1, x0:x1])
            dir_region = direction[y0:y1, x0:x1]
            dir_region[stronger] = (tx, ty)
            if mask is not None:
                np.maximum(mask[y0:y1, x0:x1], cover, out=mask[y0:y1, x0:x1])

    return shape, order, direction, owned


# ── 꽃 ────────────────────────────────────────────────────────────────────────

PALETTES = [((150, 18, 48), (226, 60, 102), (250, 168, 196)),   # 짙은 홍매
            ((176, 34, 74), (238, 102, 150), (255, 206, 222))]  # 분홍 매화


def blossom(width: int, height: int, stage: int, palette: int, turn: float, kind: str) -> Image.Image:
    """매화 한 송이(다섯 단계: 0 봉오리 → 4 만개). kind 'bud' 는 봉오리 달린 잔가지."""
    scale = 4
    canvas = Image.new("RGBA", (width * scale, height * scale))
    pen = ImageDraw.Draw(canvas)
    deep, mid, light = PALETTES[palette]

    if kind == "bud":
        # 아래 왼쪽 밑동에서 오른쪽 위로 뻗는 가는 가지와 봉오리 셋.
        base = np.array([0.08 * width, 0.92 * height]) * scale
        tip = np.array([0.92 * width, 0.12 * height]) * scale
        pen.line([tuple(base), tuple((base + tip) / 2 + np.array([-4, 6]) * scale), tuple(tip)],
                 fill=(22, 18, 20, 255), width=max(2, int(1.6 * scale)), joint="curve")
        grown = (stage + 1) / 5

        for t, size in ((0.45, 0.22), (0.72, 0.18), (0.98, 0.15)):
            spot = base + (tip - base) * t
            radius = size * min(width, height) * scale * (0.45 + 0.55 * grown)
            pen.ellipse((spot[0] - radius, spot[1] - radius * 1.15, spot[0] + radius, spot[1] + radius * 0.9),
                        fill=deep + (255,))
            pen.ellipse((spot[0] - radius * 0.5, spot[1] - radius * 0.9, spot[0] + radius * 0.3,
                spot[1] - radius * 0.2),
                        fill=mid + (200,))

        return canvas.resize((width, height), Image.Resampling.LANCZOS)

    cx, cy = width * scale / 2, height * scale / 2
    full = min(width, height) * scale * 0.46
    opening = (0.18, 0.4, 0.66, 0.86, 1.0)[stage]

    if stage == 0:
        radius = full * 0.32
        pen.ellipse((cx - radius, cy - radius * 1.1, cx + radius, cy + radius), fill=deep + (255,))
        pen.ellipse((cx - radius * 0.45, cy - radius * 0.8, cx + radius * 0.2, cy - radius * 0.2), fill=mid + (220,))

        return canvas.resize((width, height), Image.Resampling.LANCZOS)

    petal = full * 0.52 * opening
    spread = full * 0.48 * opening
    for k in range(5):
        angle = turn + k * 2 * math.pi / 5
        px, py = cx + math.cos(angle) * spread, cy + math.sin(angle) * spread

        # 꽃잎: 안은 짙고 끝은 밝다(동심원 세 겹).
        for colour, shrink in ((deep, 1.0), (mid, 0.86), (light, 0.52)):
            r = petal * shrink
            ox, oy = math.cos(angle) * petal * (1 - shrink) * 0.6, math.sin(angle) * petal * (1 - shrink) * 0.6
            pen.ellipse((px + ox - r, py + oy - r, px + ox + r, py + oy + r), fill=colour + (255,))

    centre = full * 0.2 * opening
    pen.ellipse((cx - centre, cy - centre, cx + centre, cy + centre), fill=deep + (255,))
    if stage >= 3:
        for k in range(11):
            angle = turn * 1.7 + k * 2 * math.pi / 11
            reach = full * 0.42 * opening
            ex, ey = cx + math.cos(angle) * reach, cy + math.sin(angle) * reach
            pen.line([(cx, cy), (ex, ey)], fill=(250, 236, 200, 230), width=max(1, scale // 2))
            pen.ellipse((ex - scale, ey - scale, ex + scale, ey + scale), fill=(255, 214, 90, 255))

    return canvas.resize((width, height), Image.Resampling.LANCZOS)


def final_shrink(scale: float, cap: float) -> float:
    """재질 시각 1 의 축소 배율. 셰이더의 마지막 장면과 정지 그림이 같아야 한다."""
    return 1 / scale + (1 - 1 / scale) * math.sin(min(GROW / 3, cap))


def blossom_parts(index: int, x: int, y: int, heading: np.ndarray) -> list[tuple]:
    """기법 하나의 송이 배치: (화면 x, y, 너비, 높이, 종류, 앞뒤, 색, 회전, 시작 크기, 시작 시각, 중심, 나타나기)."""
    rng = np.random.default_rng(1000 + index)
    cx, cy = x + 17, y + 17
    back_angle = math.atan2(-heading[1], -heading[0])  # 가지가 들어오는 쪽
    parts = []

    for k in range(int(rng.integers(7, 10))):
        angle = back_angle + rng.uniform(-1.6, 1.6) + (math.pi if k % 3 == 0 else 0)
        reach = rng.uniform(26, 62)
        size = int(rng.integers(30, 50))
        px, py = cx + math.cos(angle) * reach - size / 2, cy + math.sin(angle) * reach - size / 2
        parts.append((px, py, size, size, "flower", "back", int(rng.integers(0, 2)), rng.uniform(0, 1.3),
                      rng.uniform(0.55, 0.85), rng.choice([0.0, 0.25]), (0.5, 0.5), 0.0))

    for _ in range(2):
        angle = back_angle + rng.uniform(-2.4, 2.4)
        reach = rng.uniform(30, 55)
        w, h = 44, 52
        px, py = cx + math.cos(angle) * reach - 4, cy + math.sin(angle) * reach - h + 4
        parts.append((px, py, w, h, "bud", "back", 0, 0.0, 0.7, 0.0, (0.08, 0.92), 0.0))

    for _ in range(int(rng.integers(3, 5))):
        angle = rng.uniform(0, 2 * math.pi)
        reach = rng.uniform(20, 40)
        size = int(rng.integers(26, 40))
        px, py = cx + math.cos(angle) * reach - size / 2, cy + math.sin(angle) * reach - size / 2
        parts.append((px, py, size, size, "flower", "front", int(rng.integers(0, 2)), rng.uniform(0, 1.3),
                      rng.uniform(0.6, 0.9), 0.25, (0.5, 0.5), float(rng.random() < 0.5)))

    return [(round(px), round(py), *rest) for px, py, *rest in parts]


# ── 표식 ──────────────────────────────────────────────────────────────────────

def disk(size: int, fill, ring, ring_width: float, glyph: str | None, glyph_colour, glow=None) -> Image.Image:
    """종이 원판 표식. 가운데 글자는 기법 이름의 첫 글자(도장처럼)."""
    scale = 4
    big = size * scale
    picture = Image.new("RGBA", (big, big))
    pen = ImageDraw.Draw(picture)
    margin = big * 0.06

    if glow:
        halo = Image.new("RGBA", (big, big))
        ImageDraw.Draw(halo).ellipse((margin * 0.2, margin * 0.2, big - margin * 0.2, big - margin * 0.2), fill=glow)
        picture.alpha_composite(halo.filter(ImageFilter.GaussianBlur(big * 0.05)))

    pen.ellipse((margin + scale, margin + 2 * scale, big - margin + scale, big - margin + 2 * scale),
        fill=(0, 0, 0, 60))
    pen.ellipse((margin, margin, big - margin, big - margin), fill=fill)
    if ring:
        inset = margin + ring_width * scale / 2
        pen.ellipse((inset, inset, big - inset, big - inset), outline=ring, width=int(ring_width * scale))

    if glyph:
        font = ImageFont.truetype(SERIF, int(big * 0.48))
        pen.text((big / 2, big / 2 + big * 0.02), glyph, font=font, anchor="mm", fill=glyph_colour)

    return picture.resize((size, size), Image.Resampling.LANCZOS)


def markers(node: dict, element: str) -> dict[str, Image.Image]:
    glyph = node["Name"].strip()[0]
    colour = ELEMENT_COLOUR[element]
    ink = (28, 22, 24, 255)
    researched = disk(48, (244, 238, 226, 255), colour + (255,), 3.2, glyph, colour + (255,))
    ready = disk(48, (236, 232, 224, 255), ink, 2.2, glyph, (40, 34, 36, 255))
    muted = disk(48, (248, 247, 244, 150), (255, 255, 255, 120), 1.5, glyph, (120, 116, 112, 60))
    pictures = {"researched": researched, "ready": ready, "muted": muted}

    for state, glow in (("available", (255, 214, 120, 150)), ("hover", (255, 240, 200, 210))):
        canvas = Image.new("RGBA", (96, 96))
        ring = (196, 150, 60, 255) if state == "available" else colour + (255,)
        canvas.alpha_composite(disk(72, (0, 0, 0, 0), None, 0, None, None, glow).resize((96, 96)), (0, 0))
        canvas.alpha_composite(disk(48, (240, 236, 226, 255), ring, 3.0, glyph, (40, 34, 36, 255)), (24, 24))
        pictures[state] = canvas

    big = Image.new("RGBA", (96, 96))
    big.alpha_composite(researched, (24, 24))
    pictures["acquired"] = big

    return pictures


def lock_mark() -> Image.Image:
    """건물이 딸린 기법의 작은 자물쇠."""
    picture = Image.new("RGBA", (64, 64))
    pen = ImageDraw.Draw(picture)
    pen.arc((18, 6, 46, 36), 180, 360, fill=(20, 18, 18, 255), width=6)
    pen.rounded_rectangle((12, 26, 52, 58), 6, fill=(20, 18, 18, 255))
    pen.ellipse((28, 36, 36, 44), fill=(200, 190, 170, 255))

    return picture.resize((16, 16), Image.Resampling.LANCZOS)


# ── 먹판(설명창·윗머리·개방서 판) ─────────────────────────────────────────────

def ink_plate(size: tuple[int, int], seed: int, spread: str, ragged: float) -> tuple[np.ndarray, ...]:
    """번진 먹판 하나: (모양, 결, 순서). spread 는 먹이 번지는 방향."""
    height, width = size[1], size[0]
    ys, xs = np.mgrid[0:height, 0:width] / np.array([height, width])[:, None, None]
    edge_noise = periodic_noise((height, width), 6.0, seed)
    soft = periodic_noise((height, width), 24.0, seed + 1)

    if spread == "down":
        border = np.minimum.reduce([xs * 6, (1 - xs) * 6, ys * 30, (1 - ys) * 5])
        order = np.clip(ys * 0.85 + (soft - 0.5) * 0.25 + 0.05, 0, 1)
        streak = periodic_noise((height, width // 8 or 1), 1.5, seed + 2)
        grain = np.asarray(Image.fromarray((streak * 255).astype("uint8")).resize((width, height),
            Image.Resampling.BICUBIC)) / 255
    elif spread == "smoke":
        # 오른쪽 아래가 짙고 왼쪽 위로 갈수록 연기처럼 흩어진다.
        reach = (xs * 0.9 + ys * 0.7)
        border = (reach - 0.35) * 3 + (edge_noise - 0.5) * 2.2
        border = np.minimum(border, np.minimum((1 - xs) * 40, (1 - ys) * 40))
        order = np.clip(1 - reach / 1.6 + (soft - 0.5) * 0.3, 0, 1)
        grain = periodic_noise((height, width), 3.0, seed + 3)
    else:  # "right": 왼쪽에서 오른쪽으로 긋는 붓
        border = np.minimum.reduce([xs * 9, (1 - xs) * 7, ys * 7, (1 - ys) * 7])
        order = np.clip(xs * 0.85 + (soft - 0.5) * 0.3 + 0.05, 0, 1)
        grain = periodic_noise((height, width), 2.0, seed + 4)

    shape = smoothstep(0.0, 1.0, border + (edge_noise - 0.5) * ragged)
    shape *= 0.82 + 0.18 * soft
    return shape, grain, order


def flow_kit(direction: np.ndarray, strength: float, size: tuple[int, int], seed: int) -> Image.Image:
    """흐름 그림: rg 흐름 방향(0.5 가 정지), b·a 이어지는 잡음 두 갈래."""
    width, height = size
    field = np.dstack([resize(direction[..., 0], size), resize(direction[..., 1], size)])
    rg = np.clip(0.5 + field * 0.5 * strength, 0, 1)
    noise_b = periodic_noise((height, width), 10.0, seed)
    noise_a = periodic_noise((height, width), 5.0, seed + 1)
    channels = np.dstack([rg[..., 0], rg[..., 1], noise_b, noise_a])

    return Image.fromarray(np.rint(channels * 255).astype("uint8"), "RGBA")


def resize(field: np.ndarray, size: tuple[int, int]) -> np.ndarray:
    return np.asarray(Image.fromarray(field.astype(np.float32), "F").resize(size, Image.Resampling.BILINEAR))


def plate_direction(shape: tuple[int, int], dx: float, dy: float, seed: int) -> np.ndarray:
    swirl = periodic_noise(shape, 20.0, seed) * 2 * math.pi
    return np.dstack([dx + np.cos(swirl) * 0.35, dy + np.sin(swirl) * 0.35])


# ── 바탕 ──────────────────────────────────────────────────────────────────────

def paper() -> Image.Image:
    """옅은 회색 화선지: 왼쪽 아래가 조금 어둡고, 섬유와 얼룩이 비친다."""
    ys, xs = np.mgrid[0:H, 0:W] / np.array([H, W])[:, None, None]
    light = 214 - 26 * np.clip((0.35 - xs) * 1.6, 0, 1) * np.clip(ys * 1.4, 0, 1) - 8 * np.clip(xs - 0.8, 0, 1) * 4
    blotch = periodic_noise((H // 2, W // 2), 60.0, 5)
    fibre = periodic_noise((H // 2, W // 2), 1.2, 6, power=0.4)
    light += (resize(blotch, (W, H)) - 0.5) * 10 + (resize(fibre, (W, H)) - 0.5) * 9
    picture = Image.fromarray(np.clip(light, 0, 255).astype("uint8")).convert("RGBA")
    pen = ImageDraw.Draw(picture, "RGBA")
    rng = np.random.default_rng(9)

    for _ in range(0):  # 종이 섬유(지금은 쓰지 않는다: 줄로 도드라진다)
        x, y = rng.uniform(0, W), rng.uniform(0, H)
        angle, length = rng.uniform(0, math.pi), rng.uniform(6, 28)
        tone = int(rng.choice([150, 240]))
        pen.line([(x, y), (x + math.cos(angle) * length, y + math.sin(angle) * length)],
                 fill=(tone, tone, tone, int(rng.integers(5, 12))), width=1)

    tint = np.asarray(picture, dtype=float)
    tint[..., 0] *= 1.006
    tint[..., 2] *= 0.985

    return Image.fromarray(np.clip(tint, 0, 255).astype("uint8"), "RGBA")


def dark_panel(size: tuple[int, int], seed: int) -> Image.Image:
    """안내·정보 창 바탕: 가장자리가 붓으로 번진 짙은 먹판."""
    width, height = size
    shape, grain, _ = ink_plate(size, seed, "right", 1.6)
    tone = 18 + grain * 16
    alpha = np.clip(shape * 1.15, 0, 1) * 245
    picture = np.dstack([tone, tone * 0.92, tone * 0.95, alpha])

    return Image.fromarray(np.clip(picture, 0, 255).astype("uint8"), "RGBA")


def ink_button(text: str, face: str) -> Image.Image:
    """개방·건의 단추: 가로로 그은 먹 붓 위에 금빛 글자."""
    size = (260, 80)
    shape, grain, _ = ink_plate(size, 40 + len(text), "right", 1.2)
    tone = {"active": 22, "hover": 52, "down": 10}[face]
    gold = {"active": (232, 196, 120), "hover": (255, 226, 150), "down": (196, 160, 96)}[face]
    pixels = np.dstack([tone + grain * 18, tone + grain * 14, tone + grain * 12, np.clip(shape * 1.2, 0, 1) * 250])
    picture = Image.fromarray(np.clip(pixels, 0, 255).astype("uint8"), "RGBA")
    pen = ImageDraw.Draw(picture)
    offset = 2 if face == "down" else 0
    pen.text((130 + offset, 40 + offset), text, anchor="mm", font=ImageFont.truetype(SERIF, 36), fill=gold + (255,))

    return picture


def seal() -> Image.Image:
    """개방서 도장: 붉은 인주 네모 안에 흰 「書」."""
    big = 512
    picture = Image.new("RGBA", (big, big))
    pen = ImageDraw.Draw(picture)
    pen.rounded_rectangle((40, 40, big - 40, big - 40), 60, fill=(172, 32, 30, 255))
    pen.text((big / 2, big / 2), "書", anchor="mm", font=ImageFont.truetype(SERIF, 330), fill=(250, 236, 222, 255))
    worn = periodic_noise((big, big), 3.0, 91)
    alpha = np.asarray(picture.getchannel("A"), dtype=float) * (0.7 + 0.3 * smoothstep(0.25, 0.6, worn))
    picture.putalpha(Image.fromarray(alpha.astype("uint8")))

    return picture.resize((128, 128), Image.Resampling.LANCZOS)


# ── 설명창 글자 ───────────────────────────────────────────────────────────────

def detail_texture(node: dict, nodes_by_key: dict, element: str, emblem: Image.Image) -> tuple[Image.Image, int]:
    title_font = ImageFont.truetype(BODY_BOLD, 24)
    body_font = ImageFont.truetype(BODY, 20)
    content = Image.new("RGBA", (320, 770))
    pen = ImageDraw.Draw(content)
    content.alpha_composite(emblem.resize((50, 50), Image.Resampling.LANCZOS), (12, 8))
    heading_font = title_font
    while pen.textlength(node["name"], font=heading_font) > 240:
        heading_font = heading_font.font_variant(size=heading_font.size - 1)
    pen.text((70, 17), CATEGORY[element], anchor="lm", font=body_font.font_variant(size=14), fill="#c5beb3")
    pen.text((70, 41), node["name"], anchor="lm", font=heading_font, fill="white")
    pen.line((16, 60, 304, 60), fill="#9b8968")
    paragraphs = [(node["description"], "#c5ab82"),
                  ("선행 기법  " + (" · ".join(nodes_by_key[k]["name"] for k in node["requires"]) or "없음"), "white")]
    y_text, lines = 77, []

    for paragraph, colour in paragraphs:
        line = ""
        for word in paragraph.split():
            candidate = (line + " " + word).strip()
            if line and body_font.getlength(candidate) > 286:
                lines.append((y_text, line, colour))
                y_text += body_font.size + 3
                line = word
            else:
                line = candidate

        lines.append((y_text, line, colour))
        y_text += body_font.size + 10

    for y, line, colour in lines:
        pen.text((16, y), line, font=body_font, fill=colour)
    texture = Image.new("RGBA", (364, 900))
    texture.alpha_composite(content, (44, 130))
    card_height = 532 + max(0, y_text - 278)

    return texture.resize((512, 1024), Image.Resampling.LANCZOS), card_height


def label_pictures(name: str) -> tuple[dict[str, Image.Image], int]:
    font = ImageFont.truetype(BODY_BOLD, 13)
    words = name.strip().split()
    split = (min(range(1, len(words)),
        key=lambda i: max(font.getlength(" ".join(words[:i])), font.getlength(" ".join(words[i:]))))
             if len(words) > 1 else 1)
    lines = [" ".join(words[:split]),
        " ".join(words[split:])] if font.getlength(" ".join(words)) > 52 else [" ".join(words)]
    lines = [line for line in lines if line]
    while max(map(font.getlength, lines)) > 58:
        font = font.font_variant(size=font.size - 1)
    w = round(max(map(font.getlength, lines))) + 6
    h = 17 * len(lines) + 4
    pictures = {}

    for prefix, fill, border, text in (("label", "#e6e1d6", "#191715", "#000000"),
                                       ("label-inactive", "#6d6b68c8", "#282624b0", "#c0c0c0")):
        label = Image.new("RGBA", (64, 48))
        pen = ImageDraw.Draw(label)
        pen.rectangle((63 - w, (48 - h) // 2, 63, (48 + h) // 2), fill=fill, outline=border, width=2)
        for row, line in enumerate(lines):
            pen.text((63 - w / 2, 24 + (row - (len(lines) - 1) / 2) * 17), line, anchor="mm", font=font, fill=text)
        pictures[prefix] = label.resize((64, 64), Image.Resampling.LANCZOS)

    return pictures, w


# ── 조립 ──────────────────────────────────────────────────────────────────────

def main() -> None:
    OUTPUT.mkdir(parents=True, exist_ok=True)
    source = json.loads(NODES.read_text(encoding="utf8"))
    keys = list(source)
    nodes = [{"Key": key, "Position": list(source[key]["position"]), "Name": source[key]["name"],
              "Requires": list(source[key]["requires"])} for key in keys]
    index_of = {key: i for i, key in enumerate(keys)}

    strokes = grow_tree(nodes)
    max_distance = max(stroke.end_distance for stroke in strokes) * 1.02
    shape, order, direction, owned = paint(strokes, max_distance)
    grain = periodic_noise((H, W), 2.5, 12, power=0.8)

    # 먹의 농담: 굵은 줄기 안쪽에 먹이 고여 짙고, 큰 얼룩이 은은히 진하고 옅다.
    pooling = blur(shape, 6)
    wide = smoothstep(0.55, 0.95, blur(shape, 12))
    wash = periodic_noise((H, W), 30.0, 13)

    # 넓은 줄기 안은 먹이 고이거나 엷게 번져 농담이 생긴다. 가는 가지는 진한 먹 그대로.
    density = np.clip(shape * (0.75 + 0.25 * pooling) * (1 - 0.42 * wide * smoothstep(0.65, 0.25, wash)), 0, 1)
    locked = np.zeros((H, W), dtype=np.float32)
    for owner, mask in owned.items():
        if nodes[owner]["Requires"]:
            np.maximum(locked, mask, out=locked)

    base_shape = density * (1 - LOCKED_FADE * locked)
    save_raw = lambda name, picture, size=None: (OUTPUT / name).write_bytes(raw_g1t(picture, size))
    save_raw("tree-ink.g1t", ink_kit(order, grain, base_shape), (2048, 1024))

    # 흐름: 획 방향을 넓게 번져 먹 바깥까지 채운다.
    flow = np.dstack([blur(direction[..., 0] * shape, 14), blur(direction[..., 1] * shape, 14)])
    weight = blur(shape, 14)[..., None]
    flow = flow / np.maximum(weight, 0.05)
    save_raw("tree-flow.g1t", flow_kit(flow, 0.8, (1024, 512), 21))

    panel_shape, panel_grain, panel_order = ink_plate((512, 1024), 51, "down", 1.4)
    save_raw("panel-ink.g1t", ink_kit(panel_order, panel_grain, panel_shape))
    save_raw("panel-flow.g1t", flow_kit(plate_direction((1024, 512), 0, 0.6, 52), 0.8, (512, 1024), 53))
    top_shape, top_grain, top_order = ink_plate((512, 256), 61, "smoke", 2.4)
    save_raw("top-ink.g1t", ink_kit(top_order, top_grain, top_shape))
    save_raw("top-flow.g1t", flow_kit(plate_direction((256, 256), -0.6, -0.3, 62), 0.8, (256, 256), 63))
    head_shape, head_grain, head_order = ink_plate((256, 128), 71, "right", 1.8)
    save_raw("heading-ink.g1t", ink_kit(head_order, head_grain, head_shape))

    save("paper.g1t", paper(), (2048, 1024))
    save("book-seal.g1t", seal())
    save("hit.g1t", Image.new("RGBA", (4, 4)))
    glow = Image.new("RGBA", (64, 64))
    ImageDraw.Draw(glow).ellipse((8, 8, 56, 56), fill=(255, 236, 190, 255))
    glow = glow.filter(ImageFilter.GaussianBlur(7))

    for tick in range(40):
        opacity = (0.45 + 0.35 * math.sin(tick / 40 * 2 * math.pi - math.pi / 2)) * 0.8
        frame = glow.copy()
        frame.putalpha(glow.getchannel("A").point(lambda a: round(a * opacity)))
        save(f"hover-{tick:02}.g1t", frame)

    for role, caption in (("ruler", "개방"), ("governor", "건의")):
        for face in ("active", "hover", "down"):
            save(f"unlock-{role}-{face}.g1t", ink_button(caption, face), (256, 64))

    guide_title = ImageFont.truetype(BODY_BOLD, 25)
    guide_body = ImageFont.truetype(BODY, 18)
    for name, title, body in (
        ("reform-guide", "기법 개방",
            "공방 연구 1000점마다 기법\n개방서 한 권을 얻습니다.\n\n기법을 누르면 설명이 고정되고,\n"
         "다시 누르면 고정이 풀립니다.\n\n선행 기법을 모두 열었으면\n군주는 「개방」을, 태수와 도독은\n"
         "「건의」를 누르십시오. 군주는\n건의를 받아들입니다.\n\n확정하면 개방서 한 권을 씁니다."),
        ("reform-info", "기법 정보", ""),
    ):
        plate = dark_panel((320, 420), 81 + len(name))
        pen = ImageDraw.Draw(plate)
        pen.text((16, 18), title, font=guide_title, fill="#fff4cf")
        pen.line((16, 60, 304, 60), fill="#9b8968")
        if body:
            pen.multiline_text((16, 72), body, font=guide_body, spacing=3, fill="white")
        save(f"{name}.g1t", plate, (512, 512))

    lock = lock_mark()
    records = []
    for index, key in enumerate(keys):
        node, record = source[key], dict(nodes[index])
        x, y = record["Position"]
        element = key.split("_")[3]
        pictures = markers(record, element)
        save(f"focus-{index:02}.g1t", pictures["hover"], (128, 128))
        save(f"available-{index:02}.g1t", pictures["available"], (128, 128))
        labels, width = label_pictures(record["Name"])
        for prefix, picture in labels.items():
            save(f"{prefix}-{index:02}.g1t", picture)
        left_edge, right_edge = x - 8 - width, x - 7
        height = 17 * (1 + (len(labels) > 1)) + 4

        def covered(shift: int) -> float:
            return sum(max(0, min(right_edge + shift, nx + 41) - max(left_edge + shift, nx - 7))
                       * max(0, min(y + 17 + height / 2, ny + 41) - max(y + 17 - height / 2, ny - 7))
                       for other in nodes if other["Key"] != key for nx, ny in [other["Position"]])

        record["LabelShift"] = width + 50 if covered(width + 50) < covered(0) else 0
        detail, card_height = detail_texture(node, source, element, pictures["researched"])
        save(f"detail-{index:02}.g1t", detail)
        record["DetailExtra"] = round(max(0, card_height - 532) * 296 / 364)
        record["PanelHeight"] = round(64 + card_height * 296 / 364) - 225

        # 꽃: 뒤 송이·봉오리 가지, 획득 표식, 앞 송이 순으로 겹친다.
        stroke = next((s for s in strokes if s.owner == index), None)
        heading = (stroke.points[-1] - stroke.points[-6]) if stroke is not None else np.array([1.0, -0.4])
        heading = heading / (np.linalg.norm(heading) or 1)
        parts = blossom_parts(index, x, y, heading)
        x0 = max(0, min([x - 31] + [p[0] for p in parts]))
        y0 = max(0, min([y - 31] + [p[1] for p in parts]))
        x1 = min(W, max([x + 65] + [p[0] + p[2] for p in parts]))
        y1 = min(H, max([y + 65] + [p[1] + p[3] for p in parts]))
        record["Bloom"] = [x0, y0, x1 - x0, y1 - y0]
        ordered = [p for p in parts if p[5] == "back"] + [None] + [p for p in parts if p[5] == "front"]
        strips, shelf_x, shelf_y, shelf_h = [], 0, 0, 0

        for part in ordered:
            w, h = (96, 96) if part is None else part[2:4]
            if shelf_x + 5 * w > 1024:
                shelf_x, shelf_y, shelf_h = 0, shelf_y + shelf_h, 0
            strips.append((shelf_x, shelf_y))
            shelf_x += 5 * w
            shelf_h = max(shelf_h, h)

        kit_size = (1024, 1 << (shelf_y + shelf_h - 1).bit_length())
        kit = Image.new("RGBA", kit_size)
        final = Image.new("RGBA", (x1 - x0, y1 - y0))
        table = []
        cap = 2.03

        for part, (sx, sy) in zip(ordered, strips):
            if part is None:
                for step in range(5):
                    kit.alpha_composite(pictures["acquired"], (sx + step * 96, sy))
                final.alpha_composite(pictures["acquired"], (x - 31 - x0, y - 31 - y0))
                table.append([x - 31 - x0, y - 31 - y0, 96, 96, sx, sy, 1, 1, 0.5, 0.5, 0, 2])
                continue

            px, py, w, h, kind, _, palette, turn, scale, start, pivot, fade = part
            frames = [blossom(w, h, step, palette, turn, kind) for step in range(5)]
            for step, frame in enumerate(frames):
                kit.alpha_composite(frame, (sx + step * w, sy))
            shrink = final_shrink(scale, cap)
            size = (max(1, round(w / shrink)), max(1, round(h / shrink)))
            spot = (round(px - x0 + pivot[0] * w * (1 - 1 / shrink)), round(py - y0 + pivot[1] * h * (1 - 1 / shrink)))
            final.alpha_composite(frames[4].resize(size, Image.Resampling.LANCZOS), (max(spot[0], 0), max(spot[1], 0)))
            table.append([px - x0, py - y0, w, h, sx, sy, round(scale, 3), start, pivot[0], pivot[1], fade, cap])

        assert len(table) <= 40, key
        record["Parts"] = table
        record["Kit"] = list(kit_size)
        cx, cy = min(H - 1, y + 17), min(W - 1, x + 17)
        record["Order"] = round(float(order[cx, cy]), 4)
        save(f"bloom-{index:02}.g1t", kit)
        (OUTPUT / f"flower-{index:02}.rgba.gz").write_bytes(gzip.compress(final.tobytes(), mtime=0))
        save(f"open-{index:02}.g1t", final, tuple(1 << (n - 1).bit_length() for n in final.size))

        if record["Requires"] and index in owned:
            mask = owned[index]
            rows, cols = np.nonzero(mask > 0.02)
            pad = 24
            mx, my = max(int(cols.min()) - pad, 0), max(int(rows.min()) - pad, 0)
            mw, mh = min(int(cols.max()) + pad, W) - mx, min(int(rows.max()) + pad, H) - my
            record["Branch"] = [mx, my, mw, mh]
            full = density[my:my + mh, mx:mx + mw]
            dimmed = base_shape[my:my + mh, mx:mx + mw]
            alpha = mask[my:my + mh, mx:mx + mw]
            lift = np.clip((full - dimmed) / np.maximum(1 - dimmed, 1e-3), 0, 1) * alpha
            inside = order[my:my + mh, mx:mx + mw][alpha * full > 0.1]
            record["BranchOrder"] = [round(float(inside.min()), 4),
                round(float(inside.max()), 4)] if inside.size else [0, 1]
            branch = ink_kit(order[my:my + mh, mx:mx + mw], grain[my:my + mh, mx:mx + mw], lift)
            save_raw(f"branch-{index:02}.g1t", branch, tuple(1 << (n - 1).bit_length() for n in branch.size))
            ready, muted = pictures["ready"], pictures["muted"]
        else:
            ready = muted = pictures["ready"]

        for prefix, marker in (("ready", ready), ("muted", muted)):
            cell = Image.new("RGBA", (64, 64))
            cell.alpha_composite(marker, (8, 0))
            if node.get("originalBuildings"):
                cell.alpha_composite(lock, (31, 43))
            save(f"{prefix}-{index:02}.g1t", cell)

        records.append(record)

    (OUTPUT / "nodes.json").write_text(json.dumps(records, ensure_ascii=False), encoding="utf8")

    # 확인용 정지 그림: 종이 위에 다 번진 나무와 표식.
    preview = paper().convert("RGB")
    ink = np.asarray(preview, dtype=float) * (1 - base_shape[..., None] * 0.93) + 14 * base_shape[..., None] * 0.93
    preview = Image.fromarray(np.clip(ink, 0, 255).astype("uint8")).convert("RGBA")

    for index, record in enumerate(records):
        x, y = record["Position"]
        marker = markers(record, keys[index].split("_")[3])
        preview.alpha_composite(marker["ready" if not record["Requires"] else "muted"], (x - 7, y - 7))

    preview.convert("RGB").save(OUTPUT.parent / "preview.jpg", quality=90)
    print("기법", len(records), "획", len(strokes))


if __name__ == "__main__":
    main()
