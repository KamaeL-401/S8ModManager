"""시험용 아틀라스를 게임의 원본과 대조하고 장치 전송 묶음을 만든다."""
import hashlib
import json
import os
import subprocess
from collections import defaultdict
from pathlib import Path
from struct import pack as encode
from zipfile import ZipFile

import numpy as np

root = Path('out/pungun-atlas-trial')
mod = Path('out/scheme-battle-test/game/scripts/mods/s8.pungun')
dest = root / 'runtime'
dest.mkdir(exist_ok=True)
originals = root / 'reference'
originals.mkdir(exist_ok=True)
pack = ZipFile(mod / 'assets/pungun-textures.zip')
lines = []
groups = ['founding', 'scheme-title', 'scheme-card', 'technique-facility', 'lineage-acquired',
          'wheel-material', 'rim-source', 'rim-fallback', 'map']

for group in groups:
    folder = root / ('wheel-rim' if group in groups[5:8] else '') / group
    if group == 'map':
        road = (mod / 'map-test/roads.layer').read_bytes()[24:24+89478485]
        (originals / 'road').write_bytes(road)
        m = json.loads((folder / 'layout.json').read_text())
        body = (folder / 'distance.r8').read_bytes()
        index = (folder / 'indices.r16').read_bytes()
        tail = (folder / 'tail.r8').read_bytes()

        for r in m['levels']:
            s = r['size']
            if s >= 16:
                start = r['indexByteOffset']
                ids = memoryview(index)[start:start+2*(s//16)**2].cast('H')
                rebuilt = b''.join(body[((v//128*16+y)*2048+v%128*16):((v//128*16+y)*2048+v%128*16+16)]
                                   for j in range(0,len(ids),s//16) for y in range(16) for v in ids[j:j+s//16])
            else:
                rebuilt = tail[r['tailOffset']:r['tailOffset']+s*s]

            assert road[:s*s] == rebuilt
            road = road[s*s:]

        assert not road
        payload = body + index + tail
        (dest / 'map.bin').write_bytes(payload + bytes(-len(payload)%4))
        continue

    meta = json.loads((folder / 'regions.json').read_text())
    tiled = 'images' in meta
    if tiled:
        pixels = bytearray()
        t = meta['tileSize']
        for page in meta['pages']:
            raw = (folder / page['file']).read_bytes()[56:]
            w, h = page['width'], page['height']
            if t == 1:
                pixels.extend(raw)
            else:
                for y in range(0,h,t):
                    for x in range(0,w,t):
                        for row in range(y,y+t):
                            pixels.extend(raw[4*(row*w+x):4*(row*w+x+t)])

        base = len(pixels)
        pixels.extend((folder / 'indices.bin').read_bytes())
        (dest / (group+'.bin')).write_bytes(pixels)
        names = dict.fromkeys(r['file'] for r in meta['images'])
    else:
        names = meta['originalSizes']
        for name in meta['pages']:
            (dest / (name+'.bin')).write_bytes((folder / name).read_bytes()[56:])

    for name in names:
        key = ('reform-bloom/founding/' if group == 'founding' else 'assets/textures/')+name
        data = pack.read(key) if key in pack.namelist() else (mod / key).read_bytes()
        source = Path('resources/founding-technique-cards' if group=='founding'
            else 'src/scripting/managed/S8.Titles/assets') / name
        assert data == source.read_bytes(), name
        (originals / name).write_bytes(data)
        w,h = 1<<(data[38]&15),1<<(data[38]>>4)

        if tiled:
            page = group
            pw = ph = 0
            offset = base + next(r['offset'] for r in meta['images'] if r['file']==name)
            rects = []
        else:
            rects = [r for r in meta['regions'] if name in r['targets']]
            page, = {r['page'] for r in rects}
            pw,ph = meta['pages'][page]
            offset = 0

        row = [group,name,hashlib.sha256(data).hexdigest(),page,w,h,pw,ph,offset,len(rects)]
        for r in rects:
            row.extend(r['atlasXY']+r['sourceXY']+r['size'])
        lines.append(' '.join(map(str,row)))

(dest / 'index.txt').write_text('\n'.join(lines)+'\n',encoding='ascii')
print(len(lines),sum(p.stat().st_size for p in dest.glob('*.bin')))

# 큰 판은 장치의 64 KiB 타일 풀을 사용한다. 일반 그림은 같은 판의 사각형을 직접 읽는다.
direct = root / 'direct'
direct.mkdir(exist_ok=True)
pools = defaultdict(dict)
sheets = defaultdict(list)
records = []
for page in ('wheel-material','rim-source','map'):
    (direct/(page+'.bin')).write_bytes((dest/(page+'.bin')).read_bytes())

for line in lines:
    group, name, signature, page, w, h, pw, ph, offset, *_ = line.split()
    w,h = int(w),int(h)
    raw = (originals / name).read_bytes()[56:]

    if group in ('wheel-material','rim-source'):
        records.append([group,name,signature,page,w,h,0,0,offset,0])
    elif group in ('founding','rim-fallback') or (group=='scheme-title' and w==4096):
        page = name.rsplit('-',1)[0] if group!='rim-fallback' else 'rim-fallback'
        bc = group=='scheme-title'
        side = 256 if bc else 128
        rows = 64 if bc else 128
        tiles = np.frombuffer(raw,'u1').reshape(h//side,rows,w//side,side*4).transpose(0,2,1,3).reshape(-1,65536)
        pool = pools[page]
        ids = [pool.setdefault(bytes(t),len(pool)) for t in tiles]
        (direct/(name+'.ids')).write_bytes(encode('<%dI'%len(ids),*ids))
        records.append([group,name,signature,page,w,h,0,0,0,0])
    else:
        if group=='scheme-title':
            page = name.rsplit('-',1)[0]+'-small'
        sheets[page].append((group,name,signature,w,h,raw))

for page,pool in pools.items():
    (direct/(page+'.bin')).write_bytes(b''.join(pool))


def bc3_border(block_row, row):
    """압축 블록의 색과 투명도 표를 유지하고 지정한 한 줄을 네 번 복제한다."""
    border = bytearray(block_row)
    for pos in range(0, len(border), 16):
        alpha = int.from_bytes(border[pos+2:pos+8], 'little')
        selectors = (alpha >> (12 * row)) & 0xfff
        border[pos+2:pos+8] = (selectors * 0x1001001001).to_bytes(6, 'little')
        border[pos+12:pos+16] = bytes([border[pos+12+row]]) * 4

    return border


for page,entries in sheets.items():
    # 세로로 맞닿는 두 그림의 경계에 각각 한 블록씩 둔다.
    width = entries[0][3]
    height = sum(e[4] for e in entries) + 8 * (len(entries) - 1)
    y = 0
    body = bytearray()

    for j,(group,name,signature,w,h,raw) in enumerate(entries):
        assert w==width and len(raw)==w*h
        if j:
            body.extend(bc3_border(raw[:4*w], 0))
            y += 4

        records.append([group,name,signature,page,w,h,width,height,0,1,0,y,0,0,w,h])
        body.extend(raw)
        y+=h

        if j+1 < len(entries):
            body.extend(bc3_border(raw[-4*w:], 3))
            y += 4

    (direct/(page+'.bin')).write_bytes(body)

(direct/'index.txt').write_text(''.join(' '.join(map(str,r))+'\n' for r in records),encoding='ascii')
print(len(records),sum(p.stat().st_size for p in direct.glob('*.bin')))

assets = Path('src/scripting/managed/S8.Titles/assets')
fxc = Path(os.environ['ProgramFiles(x86)']) / 'Windows Kits/10/bin/10.0.26100.0/x64/fxc.exe'
for name, entry, profile, flag in [
    ('wheel-direct', 'main', 'ps', 'BODY'),
    ('wheel-cell', 'main', 'ps', 'WHEEL'),
    ('wheel-glow', 'Glow', 'ps', 'WHEEL'),
    ('wheel-rim', 'main', 'cs', 'RIM'),
    ('map-view', 'pixel', 'ps', 'ROAD'),
    ('map-battle', 'composite', 'ps', 'ROAD'),
]:
    subprocess.run([fxc, '/nologo', '/O3', '/D', flag+'_ATLAS=1', '/T', profile+'_5_0',
                    '/E', entry, '/Fo', direct/(name+'.cso'), assets/(name+'.hlsl')], check=True)
