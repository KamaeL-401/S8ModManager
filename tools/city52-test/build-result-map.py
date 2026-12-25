"""Build the 200 battle-result art from the 910 territory partitions."""
import json
import sys
from pathlib import Path

import cv2
import numpy as np
from PIL import Image


def distance(mask):
    return cv2.distanceTransform(mask.astype("uint8"), cv2.DIST_L2, 5)


ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/scheme-title"))
from build_titles import g1t


def decode(data):
    size = 1 << (data[38] & 15), 1 << (data[38] >> 4)
    if data[37] == 1:
        bgra = np.frombuffer(data, "u1", offset=56).reshape(size[1], size[0], 4)
        return bgra[..., [2, 1, 0, 3]].copy()

    return np.array(Image.frombytes("RGBA", size, data[56:], "bcn", (3, "DXT5")))


def road_g1t(picture, template):
    # Match travel-minimap's uncompressed UI format. A BC3 block cannot keep
    # the thin rim, coloured fill and transparent edge independent.
    width, height = picture.size
    if picture.mode != "RGBA" or width & (width-1) or height & (height-1):
        raise ValueError("Expected a padded power-of-two RGBA road texture")
    rgba = np.asarray(picture)
    header = bytearray(template[:56])
    header[37] = 1
    header[38] = (height.bit_length()-1) << 4 | (width.bit_length()-1)
    header[8:12] = (56 + rgba.nbytes).to_bytes(4, "little")
    data = bytes(header) + rgba[..., [2, 1, 0, 3]].tobytes()
    if not np.array_equal(decode(data), rgba):
        raise ValueError("Road pixels changed during G1T encoding")

    return data


def build(source, folder):
    cities = json.loads((folder / 'cities-map.json').read_text(encoding='utf8'))['cities']
    place = json.loads((folder / 'place.json').read_text())
    line = np.array(Image.open(source / "200_ani_map_lineart.png").convert('RGBA'))
    dist = distance(line[..., 3] < 80).astype('float32')
    groups = {8: [8, 13, 52]}

    for key, city in cities.items():
        if 'splitFrom' in city:
            parent = city['splitFrom']
            groups.setdefault(parent, [parent]).append(int(key))

    template = (folder / 'area52.g1t').read_bytes()
    frames, masks = {}, {}
    for i in sorted([*groups, 13]):
        a = np.array(Image.open(source / f"200_prt_map_{i:04}.png"))[..., 3]
        h, w = a.shape
        rim = (a >= 128) ^ (cv2.erode(a, None) >= 128)

        # Register each native silhouette against the paper map's ink.
        scores = cv2.matchTemplate(dist, rim.astype('float32'), cv2.TM_CCORR) / rim.sum()
        y, x = map(int, np.unravel_index(scores.argmin(), scores.shape))
        assert scores.min() < 0.4, f'Cannot register city {i}'
        masks[i] = np.zeros(dist.shape, np.uint8)
        masks[i][y:y+h, x:x+w] = a
        frames[i] = x,y,w,h

    def save(name, rgba):
        h, w = rgba.shape[:2]
        padded = Image.new('RGBA', (1 << (w-1).bit_length(), 1 << (h-1).bit_length()))
        padded.paste(Image.fromarray(rgba))
        data = bytearray(g1t(padded, template))

        if name.startswith('result-area'):
            # Fix both endpoints so BC3 cannot bleed opaque pixels across a divide.
            a = np.asarray(padded)[...,3].astype(np.uint16)
            ranks = ((7*a+127)//255).reshape(a.shape[0]//4,4,-1,4)
            lut = np.array([1,7,6,5,4,3,2,0],np.uint64)
            codes = lut[ranks.transpose(0,2,1,3).reshape(-1,16)]
            bits = (codes << (3*np.arange(16,dtype=np.uint64))).sum(axis=1)
            blocks = np.frombuffer(data,dtype=np.uint8,offset=56).reshape(-1,16)
            blocks[:,:2] = [255,0]
            blocks[:,2:8] = bits.astype('<u8').view(np.uint8).reshape(-1,8)[:,:6]

        data = bytes(data)
        (folder / (name+'.g1t')).write_bytes(data)
        return decode(data)[:h, :w, 3]

    layout = {}
    for parent, ids in groups.items():
        stocks = [i for i in ids if i <= 51]
        x, y = min(frames[i][0] for i in stocks), min(frames[i][1] for i in stocks)
        w = max(frames[i][0]+frames[i][2] for i in stocks)-x
        h = max(frames[i][1]+frames[i][3] for i in stocks)-y
        region = np.s_[y:y+h, x:x+w]
        native = np.stack([masks[i][region] for i in stocks])
        coverage = np.minimum(255, native.sum(axis=0)).astype('uint8')

        # Extend the nearest middle-map region through small coastline differences.
        rects = [place[str(i)] for i in stocks]
        left, top = min(r[0] for r in rects), min(r[1] for r in rects)
        width = max(r[0]+r[2] for r in rects)-left
        height = max(r[1]+r[3] for r in rects)-top
        fields = []

        for i in ids:
            l,t,u,v = place[str(i)]
            a = np.zeros((height,width), np.uint8)
            a[t-top:t-top+v,l-left:l-left+u] = decode((folder/f'area{i}.g1t').read_bytes())[:v,:u,3]
            fields.append(cv2.resize(distance(a>=128)-distance(a<128),(w,h)))

        owner = np.array(ids, np.uint8)[np.argmax(fields,axis=0)]
        ink = line[region]
        if parent == 8:
            # Jibei spans two stock frames. Keep their original divide outside Jibei.
            owner = np.where(owner == 52, owner, np.array(stocks,np.uint8)[native.argmax(axis=0)])
            interior = distance(coverage >= 128) > 2
            ink[(owner==52) & interior, 3] = 0

        seam = (cv2.dilate(owner,None)!=cv2.erode(owner,None)) & (coverage>=128)
        strength = cv2.GaussianBlur(seam.astype('uint8')*235,(3,3),0.58)
        add = strength > ink[...,3]
        ink[add,:3] = (49,40,33)
        ink[...,3] = np.maximum(ink[...,3],strength)
        recovered = np.zeros((h,w),np.uint16)

        for i in ids:
            alpha = np.where(owner==i,coverage,0)
            if i in stocks:
                l,t,u,v = frames[i]
            else:
                bx,by,bw,bh = cv2.boundingRect(alpha)
                l,t = max(x,x+bx-6),max(y,y+by-6)
                u,v = min(x+w,x+bx+bw+6)-l,min(y+h,y+by+bh+6)-t

            crop = np.s_[t-y:t-y+v,l-x:l-x+u]
            assert alpha[crop].sum() == alpha.sum() and alpha.max()==255
            layout[str(i)] = [i if i in stocks else parent,l,t,u,v]
            rgba = np.full((v,u,4),255,np.uint8)
            rgba[...,3] = alpha[crop]
            restored = save(f'result-area{i}',rgba)
            assert not np.any(restored[alpha[crop]==0])
            recovered[crop] += restored
            solid = alpha[crop]>=128
            radius = distance(solid)+distance(~solid)
            rgba[...,:3] = (255,239,156)
            rgba[...,3] = np.clip((3.5-radius)*155,0,255)
            save(f'result-outline{i}',rgba)

        assert np.max(np.abs(recovered.astype(int)-coverage)) <= 32

    assert set(map(int,layout)) == {int(k) for k in place if k.isdigit()}
    save('result-lines',line)
    (folder/'result-map.json').write_text(json.dumps(layout,sort_keys=True,indent=2)+'\n')
    print(f'Verified {len(layout)} battle regions')


if __name__ == '__main__':
    build(Path(sys.argv[1]), ROOT / 'src/mods/S8.Pungun.Cities/map')
