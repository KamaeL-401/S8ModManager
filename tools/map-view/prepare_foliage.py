"""Read the authored Blender materials and bake albedo inputs for the battle cutout shader.

blender -b map.blend --python-exit-code 1 --python prepare_foliage.py -- campaign.s8map foliage.materials
"""
import hashlib
import struct
import sys
from pathlib import Path

import bpy
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
from export_map import parse_material, texture_bytes


def linear(rgb):
    return np.where(rgb <= .04045, rgb / 12.92, ((rgb + .055) / 1.055) ** 2.4)


def encoded(rgb):
    return np.where(rgb <= .0031308, rgb * 12.92, 1.055 * np.maximum(rgb, 0) ** (1 / 2.4) - .055)


def atlas_levels(image, record):
    w, h = image.size
    texels = np.empty((h, w, 4), dtype=np.float32)
    image.pixels.foreach_get(texels.reshape(-1))
    texels = texels[::-1].copy()
    rgb, alpha = texels[:, :, :3], texels[:, :, 3:]

    # 게임 전장 나무(*_wd)는 sRGB 로 묶여 있어도 선형 색이다. 한 번 더 풀면 검게 나온다.
    battle = image.name.endswith('_wd.png')
    if image.colorspace_settings.name == 'sRGB' and not image.is_float and not battle:
        rgb[:] = linear(rgb)
    v = rgb.max(axis=2, keepdims=True)
    saturation, value = record[13:15]

    if battle:  # 장면의 보정값은 검게 읽힌 그림에 맞춘 것이라 쓰지 않는다. 숲의 나머지 나무와 같은 푸른빛으로 맞춘다.
        saturation, value = 1.2, .8
        record = (*record[:8], .46, .57, .26, 1., .5, saturation, value, 0.)

    # Hue/Saturation node, neutral hue and full influence for the exported tree materials.
    rgb[:] = np.maximum(0, v - (v - rgb) * saturation) * value
    tint = linear(np.asarray(record[8:11], dtype=np.float32))
    if tint.max() > tint.min():
        # Blender Color blend takes hue and saturation from Color2 and value from Color1.
        colored = rgb.max(axis=2, keepdims=True) * (tint / tint.max())
        rgb[:] += record[12] * (colored - rgb)

    # Filter straight alpha in linear space. Match the 49th-slot shader's 0.4984 cutout.
    rgb[:] = np.clip(rgb, 0, 1)
    coverage = np.mean(alpha >= 128 / 255)
    chain = []

    while True:
        out = np.empty(texels.shape, dtype=np.uint8)
        out[:, :, :3] = np.clip(encoded(rgb) * 255 + .5, 0, 255)
        gain = 1.

        if chain and 0 < coverage < 1 and min(h, w) >= 4:
            threshold = np.quantile(alpha, 1 - coverage)
            if threshold > 0:
                gain = (128 / 255) / threshold

        out[:, :, 3:] = np.clip(alpha * (255 * gain) + .5, 0, 255)
        chain.append(out.tobytes())
        if w == h == 1:
            break

        # All current foliage atlases are power of two.
        if w & (w-1) or h & (h-1):
            raise ValueError(f"Unsupported foliage mip dimensions {w}x{h}")
        texels[:, :, :3] *= alpha
        if h == 1:
            texels = np.repeat(texels, 2, axis=0)
        if w == 1:
            texels = np.repeat(texels, 2, axis=1)
        w, h = max(1, w//2), max(1, h//2)
        texels = texels.reshape(h, 2, w, 2, 4).mean(axis=(1, 3))
        rgb, alpha = texels[:, :, :3], texels[:, :, 3:]
        rgb /= np.maximum(alpha, 1e-8)

    return chain


def source_hash(data):
    value = 14695981039346656037
    for byte in data:
        value = ((value ^ byte) * 1099511628211) & 0xffffffffffffffff
    return value


def prepare(scene, dest):
    layout = struct.Struct('<4i12f')
    with scene.open('rb') as f:
        magic, version, _, _, _, _, nm, nt = struct.unpack('<4s7I', f.read(32))
        if magic != b'S8MP' or version != 2:
            raise ValueError('Expected a version 2 campaign map')
        f.seek(128)
        textures = []

        for _ in range(nt):
            w, h, m = struct.unpack('<3I', f.read(12))
            textures.append((f.tell(), w, h))
            f.seek(sum(max(1,w>>k)*max(1,h>>k)*4 for k in range(m)), 1)

        table = f.read(nm*layout.size)
        materials = list(layout.iter_unpack(table))
        sources = {}

        for tex in sorted({r[0] for r in materials if r[3] == 6}):
            pos, w, h = textures[tex]
            f.seek(pos)
            data = f.read(w*h*4)
            sources[tex] = (hashlib.sha256(data).digest(), source_hash(data))

    images = {}
    for mat in bpy.data.materials:
        if 'tree_' not in mat.name or not mat.node_tree:
            continue
        spec = parse_material(mat)
        image = spec['image']
        if not spec['alpha'] or not image or image.name in images:
            continue
        if image.colorspace_settings.name not in ('sRGB', 'Non-Color'):
            raise ValueError(f"Unknown tree texture color space: {image.name}")

        # Identify the original atlas by its actual packed pixels, independently of object order.
        w, h = image.size
        legacy = texture_bytes(image, True)
        images[image.name] = (hashlib.sha256(legacy[12:12+w*h*4]).digest(), image)

    by_digest = dict(images.values())
    indices, atlases = [], {}
    for r in materials:
        if r[3] != 6:
            indices.append(0xffffffff)
            continue

        key = (r[0], *r[8:15])
        if key not in atlases:
            atlases[key] = (len(atlases), by_digest[sources[r[0]][0]], r)
        indices.append(atlases[key][0])

    temp = dest.with_suffix('.tmp')
    with temp.open('wb') as out:
        out.write(b'S8LEAF01' + struct.pack('<III', nm, len(sources), len(atlases)) + table)
        out.write(struct.pack(f'<{nm}I', *indices))
        for tex, (_, signature) in sources.items():
            out.write(struct.pack('<IQ', tex, signature))

        for _, image, r in atlases.values():
            chain = atlas_levels(image, r)
            out.write(struct.pack('<3I', *image.size, len(chain)))
            for level in chain:
                out.write(level)

    temp.replace(dest)
    print(f'{len(sources)} source atlases, {len(atlases)} foliage material variants')


if __name__ == '__main__':
    prepare(*map(Path, sys.argv[sys.argv.index('--')+1:]))
