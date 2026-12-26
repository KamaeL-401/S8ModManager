"""그림에서 모델이 실제로 쓰는 칸을 찾고, 나머지 칸을 비운다. pack_bigcity_stage.py 가 쓴다.

물체는 모델과 그림 목록을 가리키고, 모델의 재질은 그 목록의 순번과 좌표 층을 적는다. 여덟 도시와 익주 무대의
모든 물체를 따라가 삼각형이 덮는 칸을 칠한다. 쓰는 칸은 한 바이트도 바꾸지 않는다.
"""
import struct
import sys
from functools import lru_cache

sys.path.append(__import__("site").getusersitepackages())
import numpy as np
from PIL import Image, ImageDraw

from pack_bigcity import G1T_HEAD, u32

OBJECT, OBJECT_MODEL, OBJECT_PICTURES = 0xD40B3C8F, 0x8AB68B3F, 0xF92C5190
MATERIALS, VERTICES, LAYOUTS, INDICES, PARTS = 0x10002, 0x10004, 0x10005, 0x10007, 0x10008
TEXCOORD, STRIPS = 5, (4, 5)
# 정점 좌표의 형식 -> 개수, 자료형, 나눌 값
FORMATS = {0: (1, "f4", 1), 1: (2, "f4", 1), 2: (3, "f4", 1), 3: (4, "f4", 1), 5: (4, "u1", 1), 7: (4, "u2", 1),
           10: (2, "f2", 1), 11: (4, "f2", 1), 13: (4, "u1", 255)}
MARGIN = 3  # 걸러 읽기가 옆 칸까지 닿으므로 쓰는 칸 둘레를 이만큼 더 남긴다
KEPT_MIP = 16  # 가로 칸 수가 이 이하인 축소 단계는 비우지 않는다
MAX_REPEAT = 8  # 이보다 많이 되풀이해 까는 삼각형은 그림 전체를 쓴다고 본다


def sections(model: bytes) -> dict[int, tuple[int, int]]:
    """G1M 의 도형 묶음: 종류 -> (내용 자리, 개수)"""
    at = u32(model, 12)
    while model[at:at + 4] != b"GM1G":
        at += u32(model, at + 8)
    out, count, at = {}, u32(model, at + 44), at + 48
    for _ in range(count):
        kind, length, items = struct.unpack_from("<3I", model, at)
        out[kind] = at + 12, items
        at += length
    return out


def material_pictures(model: bytes, at: int, count: int) -> list[list[tuple[int, int]]]:
    """재질마다 (물체 그림 목록의 순번, 좌표 층)"""
    out = []
    for _ in range(count):
        pictures = u32(model, at + 4)
        out.append([struct.unpack_from("<2H", model, at + 16 + 12 * i) for i in range(pictures)])
        at += 16 + 12 * pictures
    return out


def buffers(model: bytes, at: int, count: int, head: int, item_size, align: int):
    out = []
    for _ in range(count):
        first, second, third = struct.unpack_from("<3I", model, at)
        size, items = item_size(first, second, third)
        out.append((at + head, size, items))
        at = (at + head + size * items + align - 1) & ~(align - 1)
    return out


def layouts(model: bytes, at: int, count: int):
    out = []
    for _ in range(count):
        size = u32(model, at)
        sources = struct.unpack_from(f"<{size}I", model, at + 4)
        at += 4 + 4 * size
        size = u32(model, at)
        out.append((sources, [struct.unpack_from("<2H4B", model, at + 4 + 8 * i) for i in range(size)]))
        at += 4 + 8 * size
    return out


def coordinates(model: bytes, vertices, layout) -> dict[int, np.ndarray]:
    sources, attributes = layout
    out = {}
    for source, offset, kind, _, meaning, layer in attributes:
        if meaning != TEXCOORD:
            continue
        at, stride, count = vertices[sources[source]]
        items, number, divisor = FORMATS[kind]
        view = np.ndarray((count,), buffer=model, offset=at, dtype={
            "names": ["uv"], "formats": [(number, items)], "offsets": [offset], "itemsize": stride})
        out[layer] = view["uv"].astype(float) / divisor
    return out


def parts(model: bytes):
    """부분마다 (재질의 그림들, 삼각형, 좌표 층들)"""
    found = sections(model)
    materials = material_pictures(model, *found[MATERIALS])
    vertices = buffers(model, *found[VERTICES], 16, lambda _, stride, count: (stride, count), 1)
    shapes = layouts(model, *found[LAYOUTS])
    indices = buffers(model, *found[INDICES], 12, lambda count, bits, _: (bits // 8, count), 4)
    at, count = found[PARTS]
    for i in range(count):
        part = struct.unpack_from("<14I", model, at + 56 * i)
        start, size, _ = indices[part[7]]
        index = np.frombuffer(model, f"<u{size}", part[13], start + size * part[12]).astype(int)
        if part[9] in STRIPS:
            index = np.stack([index[:-2], index[1:-1], index[2:]], 1)
            index = index[(index[:, 0] != index[:, 1]) & (index[:, 1] != index[:, 2]) & (index[:, 0] != index[:, 2])]
        yield materials[part[6]], index.reshape(-1, 3), coordinates(model, vertices, shapes[part[1]])


def covered(triangles: np.ndarray, size: int) -> np.ndarray:
    image = Image.new("1", (size, size))
    draw = ImageDraw.Draw(image)
    for triangle in triangles:
        triangle = triangle - np.floor(triangle.min(0))
        repeat = np.ceil(triangle.max(0)).astype(int)
        if repeat.max() > MAX_REPEAT:
            return np.ones((size, size), bool)
        for x in range(max(1, repeat[0])):
            for y in range(max(1, repeat[1])):
                draw.polygon([((u - x) * size, (v - y) * size) for u, v in triangle], fill=1, outline=1)
    return np.array(image)


def tiles_across(picture: bytes) -> int:
    """가장 큰 단계의 가로 칸 수"""
    return 1 << ((len(picture) - G1T_HEAD) * 3 // 64).bit_length() // 2


def used_tiles(objects, swaps: dict[int, set[int]], load) -> dict[int, np.ndarray]:
    """objects: (모델 열쇠, 물체 그림 목록의 색 그림 열쇠들). swaps: 원래 그림 열쇠 -> 그 자리에 쓰는 새 그림들."""
    model_parts = lru_cache(maxsize=None)(lambda key: list(parts(load(key))))
    done, out = set(), {}
    for model, pictures in objects:
        for number, (materials, triangles, layers) in enumerate(model_parts(model)):
            for picture, layer in materials:
                old = pictures[picture] if picture < len(pictures) else None
                for new in swaps.get(old, ()):
                    if (model, number, layer, new) in done:
                        continue
                    done.add((model, number, layer, new))
                    uv = layers[layer if layer in layers else 0]
                    grid = covered(uv[triangles][:, :, :2], tiles_across(load(new)))
                    out[new] = out[new] | grid if new in out else grid
    return out


def widened(grid: np.ndarray) -> np.ndarray:
    for axis in (0, 1):
        grid = np.logical_or.reduce([np.roll(grid, step, axis) for step in range(-MARGIN, MARGIN + 1)])
    return grid


def blank(picture: bytes, used: np.ndarray) -> bytes:
    """안 쓰는 칸을 모든 축소 단계에서 0 으로 채운다."""
    out, at, size = bytearray(picture), G1T_HEAD, used.shape[0]
    while size > KEPT_MIP:
        tiles = np.frombuffer(out, "<u8", size * size * 2, at).reshape(-1, 2)
        tiles[~widened(used).ravel()] = 0
        at += size * size * 16
        used = used[0::2] | used[1::2]
        used = used[:, 0::2] | used[:, 1::2]
        size //= 2
    return bytes(out)
