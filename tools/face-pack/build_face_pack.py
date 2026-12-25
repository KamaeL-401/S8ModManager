"""Build game-resource face packs (DLCFace_N) for SAN8R.

Usage:
  python build_face_pack.py --game GAME --prefix PREFIX.append --out OUT \
      5892=IMGDIR [5893=IMGDIR ...]

IMGDIR holds anime.png, center.png, ss.png, otomo.png at the template's sizes.
Instead of a folder, an ADD_FACE large portrait (EDIT_KAO_L_<slot>.bin.zp) may be given;
the four pictures are then cut from it.

Outputs in OUT:
  faces.append     append to 0002/0x01e1e380.fdata after PREFIX (packs + registry db)
  faces.records    new root.rdb records (manager "records")
  faces.overrides  same-length replacements for existing root.rdb records (registry)
  dlcFaces.json    numbers for mod.json "dlcFaces"

Why each step matters (all found the hard way, see docs/research/face-pack.md):
  - Data must live in fid 8 (0x01e1e380.fdata); bytes appended to MountPoint_* are not read.
  - Stored uncompressed: archive header +0x2e = 0, crc32 of the data at +0x30.
  - 5500..5899 use "_pk_" texture names, so they are cloned from 5500; 5000..5399 from 5000.
  - The pack registry is copied into every layout object of SLECommonResource.motor.kidsobjdb
    (504 of them). The game reads the copy for the current screen, so all must get the entry,
    or the request misses and later portraits stop drawing too.
"""
import argparse, glob, io, json, os, re, struct, subprocess, sys, zlib

M32 = 1 << 32
DEST_FID = 0x8
DEST_NAME = '0x01e1e380.fdata'

# Unmodded size: the installed file may already carry mod appends, so its size is not the base.
DEST_BASE = 84442447
REGISTRY_NAME = 'SLECommonResource.motor.kidsobjdb'
TEX_KINDS = {'anime': 'anime', 'center': 'center', 'ss': 'ss', 'unique_otomo': 'otomo'}
F_PACK, F_SETTINGS, F_SINGLETON = 0x16ac4d88, 0x35851775, 0xc4f8efeb


def kh(s):
    r = 0
    for i, c in enumerate(s.encode('utf-8')):
        r = (r + (c - 256 if c > 127 else c) * pow(31, i + 1, M32)) % M32
    return r


def lz4(src, size):
    out = bytearray()
    i = 0
    while len(out) < size:
        t = src[i]
        i += 1
        n = t >> 4

        if n == 15:
            while True:
                b = src[i]
                i += 1
                n += b
                if b != 255: break

        out += src[i:i + n]
        i += n
        if len(out) >= size: break
        off = src[i] | src[i + 1] << 8
        i += 2
        m = t & 15

        if m == 15:
            while True:
                b = src[i]
                i += 1
                m += b
                if b != 255: break

        for _ in range(m + 4): out.append(out[-off])

    return bytes(out)


def read_resource(path, at):
    with open(path, 'rb') as f:
        f.seek(at)
        head = f.read(32)
        assert head[:8] == b'IDRK0000', (path, at)
        total = struct.unpack_from('<I', head, 8)[0]
        f.seek(at)
        d = f.read(total)

    cs, us = struct.unpack_from('<QQ', d, 16)
    hl = total - cs
    header = d[:hl]
    p = hl
    if d[0x2e] & 0x50 == 0:
        return header, d[p:p + us]
    out = bytearray()

    while p < total and len(out) < us:
        n = struct.unpack_from('<H', d, p)[0]
        out += lz4(d[p + 10:p + 10 + n], min(0x4000, us - len(out)))
        p += 10 + n

    return header, bytes(out)


def unzp(path):
    d = open(path, 'rb').read()
    n = struct.unpack_from('<I', d, 12)[0]
    at = 2048
    out = b''

    for _ in range(n):
        size = struct.unpack_from('<I', d, at)[0]
        out += zlib.decompress(d[at + 4:at + 4 + size])
        at += 4 + size
        at += -at % 128

    return out


def g1t_image(b):
    from PIL import Image

    tb = struct.unpack_from('<I', b, 0x0C)[0]
    t = tb + struct.unpack_from('<I', b, tb)[0]
    w = 1 << (b[t + 2] & 15)
    h = 1 << (b[t + 2] >> 4)
    four = b'DXT1' if b[t + 1] in (0x06, 0x59) else b'DXT5'
    px = b[t + 8 + struct.unpack_from('<I', b, t + 8)[0]:]
    dds = (b'DDS ' + struct.pack('<7I', 124, 0x81007, h, w, 0, 0, 0) + b'\0' * 44 +
           struct.pack('<2I4s5I', 32, 4, four, 0, 0, 0, 0, 0) + struct.pack('<5I', 0x1000, 0, 0, 0, 0))

    return Image.open(io.BytesIO(dds + px)).convert('RGBA')


# Where the eyes (midpoint) sit in the game's own DLCFace5500 pictures, and the scale used.
EYES_AT = {'anime': (332, 222, 1.0), 'center': (240, 148, 0.8), 'otomo': (544, 312, 1.0)}


def placed(big, eyes, size, where):
    from PIL import Image

    ex, ey = eyes
    tx, ty, scale = where
    im = big if scale == 1 else big.resize((round(1024 * scale),) * 2, Image.LANCZOS)
    out = Image.new('RGBA', (size, size))
    out.paste(im, (round(tx - ex * scale), round(ty - ey * scale)), im)

    return out


def pictures_from_add_face(path, out, eyes):
    """Cuts anime/center/ss/otomo from a 1024 transparent bust, lining its eyes up with the
    game's own pictures (eyes = midpoint between the eyes in the 1024 bust)."""
    import numpy as np
    from PIL import Image

    big = g1t_image(unzp(path))
    pics = {k: placed(big, eyes, 512 if k == 'center' else 1024, w) for k, w in EYES_AT.items()}
    side = 430
    ex, ey = eyes
    x1 = max(0, min(ex - side // 2, 1024 - side))
    y1 = max(0, ey - 190)
    pics['ss'] = Image.new('RGBA', (512, 512))
    pics['ss'].alpha_composite(big.crop((x1, y1, x1 + side, y1 + side)).resize((64, 64), Image.LANCZOS))
    os.makedirs(out, exist_ok=True)

    for name, im in pics.items():
        # Some screens draw these without alpha; the game's own pictures keep a grey-brown
        # under the clear parts (101, 99, 87 in texture_chara_center_0001), ours would show black.
        px = np.array(im)
        clear = px[:, :, 3] == 0
        px[clear, :3] = (101, 99, 87)
        Image.fromarray(px).save(os.path.join(out, f'{name}.png'))

    return out


class Game:
    def __init__(self, root):
        self.dir = os.path.join(root, '0002')
        self.rdb = open(os.path.join(self.dir, 'root.rdb'), 'rb').read()
        self.fdata = glob.glob(os.path.join(self.dir, '**', '*.fdata'), recursive=True)

    def record(self, key):
        i = self.rdb.find(struct.pack('<I', key))
        while i >= 0 and self.rdb[i - 0x24:i - 0x1c] != b'IDRK0000':
            i = self.rdb.find(struct.pack('<I', key), i + 1)
        assert i > 0, f'root.rdb has no key {key:08x}'
        s = i - 0x24
        n = struct.unpack_from('<I', self.rdb, s + 8)[0]

        return self.rdb[s:s + n]

    def load(self, key):
        r = self.record(key)
        off = struct.unpack_from('<I', r, len(r) - 11)[0]
        for p in self.fdata:
            with open(p, 'rb') as f:
                f.seek(off)
                if f.read(8) != b'IDRK0000': continue
                f.seek(off + 0x24)
                if struct.unpack('<I', f.read(4))[0] != key: continue

            return (r, *read_resource(p, off))

        raise LookupError(f'no data for key {key:08x}')


class Appender:
    def __init__(self, base):
        self.base = base
        self.blob = bytearray()

    def add(self, header, data):
        pos = (self.base + len(self.blob) + 15) // 16 * 16
        self.blob += bytes(pos - self.base - len(self.blob))
        h = bytearray(header)
        struct.pack_into('<I', h, 8, len(h) + len(data))
        struct.pack_into('<QQ', h, 16, len(data), len(data))
        h[0x2e] = 0
        struct.pack_into('<I', h, 0x30, zlib.crc32(data))
        self.blob += h + data

        return pos, len(h) + len(data), bytes(h)


def locate(record, key, unpacked, pos, stored):
    n = len(record)
    x = bytearray(record[:n - 13])
    struct.pack_into('<I', x, 0x24, key)
    x[0x2e] = 2
    struct.pack_into('<Q', x, 24, unpacked)
    x += bytes([1, 4]) + struct.pack('<IIH', pos, stored, DEST_FID) + b'\0'
    struct.pack_into('<I', x, 8, len(x))

    return bytes(x) + bytes(-len(x) % 4)


def template_for(num):
    if 5000 <= num <= 5399: return 5000, '_', 'MountPoint_1'
    if 5500 <= num <= 5899: return 5500, '_pk_', 'MountPoint_8'
    raise SystemExit(f'{num}: only 5000..5399 and 5500..5899 are routed to DLCFace packs')


def build_pack(game, app, num, img, encoder, work):
    tpl, pk, mount = template_for(num)
    T, N = str(tpl), str(num)
    info = open(os.path.join(game.dir, mount, f'DLCFace{T}Texture.fdata.info'), encoding='utf-8').read()
    names = [l.split(',')[2] for l in info.splitlines()[1:]]
    names += [f'TexturePack_DLCFace_{T}.kidssingletondb', f'TexturePack_DLCFace_{T}.kidssingletondb.name']
    assert len(names) == 10, names
    _, _, name_db = game.load(kh(f'TexturePack_DLCFace_{T}.kidssingletondb.name'))
    strs = set(names) | {f'DLCFace_{T}'} | {f'texture_chara_{k}{pk}{T}' for k in TEX_KINDS}

    for x in re.findall(rb'[\x20-\xff]{3,}', name_db):
        s = x.decode('utf-8', 'ignore')
        strs.add(s)
        strs.update(re.split('[［］]', s))

    remap = {kh(s): kh(s.replace(T, N)) for s in strs if T in s}

    def swap(b):
        b = bytearray(b)
        for i in range(0, len(b) - 3, 4):
            w = struct.unpack_from('<I', b, i)[0]
            if w in remap: struct.pack_into('<I', b, i, remap[w])

        return bytes(b)

    records = bytearray()
    for name in names:
        rec, hdr, data = game.load(kh(name))
        if name.startswith('R_G1T'):
            kind = next(v for k, v in TEX_KINDS.items() if f'_chara_{k}{pk}{T}' in name)
            raw = os.path.join(work, f'{num}_{kind}.bin')
            subprocess.run([encoder, 'bc-raw', 'bc3', os.path.join(img, f'{kind}.png'), raw], check=True)
            px = open(raw, 'rb').read()
            if len(px) != len(data) - 0x38:
                raise SystemExit(f'{num} {kind}.png has the wrong size for template {tpl}')
            data = data[:0x38] + px
        elif name.startswith('R_TEXINFO'):
            data = data.replace(T.encode(), N.encode())
        elif name.endswith('.name'):
            data = swap(data.replace(T.encode(), N.encode()))
        else:
            data = swap(data)

        key = kh(name.replace(T, N))
        h = bytearray(hdr)
        struct.pack_into('<I', h, 0x24, key)
        pos, stored, _ = app.add(h, data)
        records += locate(rec, key, len(data), pos, stored)

    return bytes(records)


def patch_registry(game, app, nums):
    rec, hdr, d = game.load(kh(REGISTRY_NAME))
    add = {F_PACK: [], F_SETTINGS: [], F_SINGLETON: []}
    for n in nums:
        add[F_PACK].append(kh(f'DLCFace_{n}'))
        add[F_SETTINGS].append(kh(f'SLETexturePackSettings［DLCFace_{n}］'))
        add[F_SINGLETON].append(kh(f'TexturePack_DLCFace_{n}.kidssingletondb'))

    marker = struct.pack('<I', kh('DLCFace_5000'))
    out = [d[:0x1c]]
    p = 0x1c
    edited = 0

    while p < len(d):
        size = struct.unpack_from('<I', d, p + 8)[0]
        o = d[p:p + size]
        p += size
        nf = struct.unpack_from('<I', o, 20)[0]
        hl = 24 + 12 * nf

        if nf < 200 and hl <= len(o):
            fields = [struct.unpack_from('<III', o, 24 + 12 * i) for i in range(nf)]
            if any(fh == F_PACK for _, _, fh in fields):
                q = hl
                vals = []
                for _, cnt, _ in fields:
                    vals.append(o[q:q + 4 * cnt])
                    q += 4 * cnt

                pack = next(v for (_, _, fh), v in zip(fields, vals) if fh == F_PACK)
                if any(pack[i:i + 4] == marker for i in range(0, len(pack), 4)):
                    nb = bytearray(o[:24])
                    body = b''
                    for (ty, cnt, fh), arr in zip(fields, vals):
                        extra = add.get(fh, [])
                        nb += struct.pack('<III', ty, cnt + len(extra), fh)
                        body += arr + b''.join(struct.pack('<I', v) for v in extra)

                    nb += body + o[q:]
                    struct.pack_into('<I', nb, 8, len(nb))
                    o = bytes(nb)
                    edited += 1

        out.append(o)

    new = bytearray(b''.join(out))
    struct.pack_into('<I', new, 24, len(new))
    if edited == 0: raise SystemExit('registry: no layout object holds DLCFace_5000')
    pos, stored, _ = app.add(hdr, bytes(new))
    print(f'registry: {edited} layout objects, {len(d)} -> {len(new)} bytes')

    # Patched in place so the record keeps its length; the manager cannot add a second record
    # under an existing key.
    over = bytearray(rec)
    struct.pack_into('<Q', over, 24, len(new))
    struct.pack_into('<IIH', over, len(over) - 11, pos, stored, DEST_FID)

    return bytes(over) + bytes(-len(over) % 4)  # records are 4-byte aligned in root.rdb


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--game', required=True, help='SAN8R folder with untouched 0002')
    ap.add_argument('--prefix', help='append file that goes before ours on 0x01e1e380.fdata')
    ap.add_argument('--out', required=True)
    ap.add_argument('--base', type=int, default=DEST_BASE, help='unmodded size of 0x01e1e380.fdata')
    ap.add_argument('--encoder', default=os.path.join(os.path.dirname(__file__), '..', 'mod-assets',
                                                       'target', 'release', 's8-mod-assets.exe'))
    ap.add_argument('--eyes', action='append', default=[],
                    help='NUMBER=X,Y: midpoint between the eyes in an ADD_FACE bust')
    ap.add_argument('faces', nargs='+', help='NUMBER=IMAGE_FOLDER or NUMBER=EDIT_KAO_L_<slot>.bin.zp')
    a = ap.parse_args()
    eyes_of = {int(n): v for n, v in (x.split('=', 1) for x in a.eyes)}
    faces = sorted((int(n), img) for n, img in (x.split('=', 1) for x in a.faces))
    game = Game(a.game)
    base = a.base
    if a.prefix: base += os.path.getsize(a.prefix)
    os.makedirs(a.out, exist_ok=True)
    app = Appender(base)
    records = bytearray()

    for num, img in faces:
        if os.path.isfile(img):
            eyes = tuple(map(int, eyes_of[num].split(','))) if num in eyes_of else (520, 230)
            img = pictures_from_add_face(img, os.path.join(a.out, 'pictures', str(num)), eyes)

        records += build_pack(game, app, num, img, a.encoder, a.out)
        print(f'pack {num}')

    over = patch_registry(game, app, [n for n, _ in faces])
    open(os.path.join(a.out, 'faces.append'), 'wb').write(app.blob)
    open(os.path.join(a.out, 'faces.records'), 'wb').write(records)
    open(os.path.join(a.out, 'faces.overrides'), 'wb').write(over)
    json.dump([n for n, _ in faces], open(os.path.join(a.out, 'dlcFaces.json'), 'w'))
    for f in glob.glob(os.path.join(a.out, '*_*.bin')): os.remove(f)
    print(f'append {len(app.blob)} bytes at {base}')


if __name__ == '__main__':
    main()
