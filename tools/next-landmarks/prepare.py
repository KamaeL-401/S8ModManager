"""Read only the campaign architecture needed for the four local studies."""
import argparse
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import xml.etree.ElementTree as ET

import numpy as np
from PIL import Image

OUT = Path(__file__).resolve().parents[2] / 'out/next-landmarks'
DATA = Path(r'C:\Program Files (x86)\Steam\steamapps\common\Total War THREE KINGDOMS\data')
PARTS = """
area_of_interest/great_wall/great_wall_tower_1
area_of_interest/great_wall/great_wall_broken_tower_1
area_of_interest/great_wall/great_wall_broken_straight
area_of_interest/stone_forest/stone_forest_pillar_1
area_of_interest/canals/canal_dujiangyan_main
settlements/props/shrine_2
settlements/props/shrine_3 settlements/props/shrine_4
settlements/props/statue_1 settlements/props/statue_2 settlements/props/statue_3
settlements/prop_archway_2
settlements/palaceroof_1_level3 settlements/roof_temple_1_level3
settlements/roof_tower_level3
settlements/props/bridge_decorative_1
settlements/stairs_1 settlements/platform_tiered_1
settlements/fence_1_level2
""".split()


def catalog(data):
    index = {}
    for pack in ['data.pack', 'terrain.pack', 'terrain2.pack', 'models.pack', 'models2.pack', 'fast.pack']:
        path = data / pack
        with path.open('rb') as file:
            header = file.read(28)
            block = file.read(struct.unpack_from('<I', header, 20)[0])
            offset = file.tell()

        i = 0
        while i < len(block):
            size = struct.unpack_from('<I', block, i)[0]
            end = block.index(0, i + 5)
            key = block[i+5:end].decode().replace('\\', '/').lower()
            if key.startswith('rigidmodels/campaign/'):
                index[key] = path, offset, size
            offset += size
            i = end + 1

    return index


def png(data, path):
    if data[84:88] == b'DX10':
        fmt = struct.unpack_from('<I', data, 128)[0]
        fmt = {72: 71, 75: 74, 78: 77, 99: 98}.get(fmt, fmt)
        if fmt in (71, 74, 77):
            fourcc = {71: b'DXT1', 74: b'DXT3', 77: b'DXT5'}[fmt]
            data = data[:84] + fourcc + data[88:128] + data[148:]
        else:
            data = data[:128] + struct.pack('<I', fmt) + data[132:]

    with Image.open(io.BytesIO(data)) as image:
        image.convert('RGB').save(path)


def extract(data):
    OUT.mkdir(exist_ok=True, parents=True)
    index = catalog(data)
    written = set()
    records = {}
    models = {}

    def read(key):
        path, offset, size = index[key]
        with path.open('rb') as file:
            file.seek(offset)
            blob = file.read(size)

        if len(blob) != size:
            raise ValueError(f'Incomplete input {key}')
        records[key] = dict(pack=path.name, size=size, sha256=hashlib.sha256(blob).hexdigest())
        return blob

    for name in PARTS:
        path = 'rigidmodels/campaign/' + name
        ws = path + '.wsmodel'
        slots = {}

        if ws in index:
            for slot in ET.fromstring(read(ws)).findall('.//material'):
                if slot.get('lod_index', '0') == '0':
                    slots[int(slot.get('part_index', '0'))] = slot.text.lower().replace('\\', '/')

        key = path + '.rigid_model_v2'
        blob = read(key)
        at = struct.unpack_from('<I', blob, 152)[0]
        parts = []

        for i in range(struct.unpack_from('<I', blob, 140)[0]):
            _, size, vstart, nv, istart, ni = struct.unpack_from('<6I', blob, at)
            if (istart-vstart) // nv not in (28, 32, 36, 40, 48) or ni % 3:
                raise ValueError(f'Unexpected geometry {name}')
            verts = np.frombuffer(blob[at+vstart:at+istart], '<f2').reshape(nv, -1)
            pos = verts[:, :3].astype('f')
            bounds = np.frombuffer(blob, '<f4', 6, at+24).reshape(2, 3)
            pos += bounds.mean(0) - (pos.min(0) + pos.max(0)) / 2
            uv = verts[:, 4:6].astype('f')
            uv[:, 1] = 1 - uv[:, 1]
            faces = np.frombuffer(blob, '<u2', ni, at+istart).reshape(-1, 3)[:, ::-1]
            if not np.isfinite(pos).all() or not np.isfinite(uv).all() or faces.max() >= nv:
                raise ValueError(f'Invalid buffer {name}')
            mat = slots.get(i)
            texture = None

            if mat in index:
                for entry in ET.fromstring(read(mat)).findall('.//texture'):
                    if entry.findtext('slot') == 's_xml_base_colour':
                        texture = entry.findtext('source').lower().replace('\\', '/')

            if texture not in index:
                maps = re.findall(rb'rigidmodels/[\w/]+\.dds', blob[at:at+vstart].lower())
                if maps:
                    texture = maps[0].decode()

            if texture not in index and 'great_wall_broken' in name:
                texture = 'rigidmodels/campaign/area_of_interest/textures/great_wall_broken_tower_basecolour.dds'
            if texture not in index and texture:
                texture = 'rigidmodels/campaign/settlements/textures/' + Path(texture).name
            if texture not in index:
                raise ValueError(f'Missing texture {texture} on {name}')
            file = Path(texture).stem + '-' + hashlib.sha1(texture.encode()).hexdigest()[:6] + '.png'

            if texture not in written:
                png(read(texture), OUT / file)
                written.add(texture)

            parts.append(dict(xyz=pos[:, [0, 2, 1]].tolist(), uv=uv.tolist(),
                              faces=faces.tolist(), file=file, texture=texture))
            at += size

        models[Path(name).name] = dict(key=key, parts=parts)
        print(name, sum(len(part['faces']) for part in parts), [part['file'] for part in parts])

    (OUT / 'parts.json').write_text(json.dumps(models, allow_nan=False), encoding='utf8')
    (OUT / 'sources.json').write_text(json.dumps(records, indent=2), encoding='utf8')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--data', type=Path, default=DATA)
    extract(parser.parse_args().data)
