"""Regenerate the 67-city strategy and battle-result maps from the 2K sprite export.

python tools/city52-test/expand67.py ../S8ModManager/out/city52/san8/UITexture2K
"""
import json
from pathlib import Path
from runpy import run_path
import sys
import cv2
import numpy as np
from PIL import Image, ImageDraw

result = run_path(str(Path(__file__).with_name("build-result-map.py")))
folder = result['ROOT'] / 'src/mods/S8.Pungun.Cities/map'
source = Path(sys.argv[1])
config = json.loads((folder.parent/'cities.json').read_text('utf8'))
layout = json.loads((folder/'cities-map.json').read_text('utf8'))
place = json.loads((folder/'place.json').read_text('utf8'))
cities = layout['cities']
template = (folder/'area52.g1t').read_bytes()


def save(name, pixels):
    h,w = pixels.shape[:2]
    padded = Image.new('RGBA', (1 << (w-1).bit_length(), 1 << (h-1).bit_length()))
    padded.paste(Image.fromarray(pixels))
    data = bytearray(result['g1t'](padded, template))
    if name.startswith("area"):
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
    (folder/(name+'.g1t')).write_bytes(data)
    return result['decode'](data)[:h,:w]


def xy(i):
    return tuple(cities[str(i)]['marker'])


for i, row in enumerate(config['cities'], 52):
    cities.setdefault(str(i), {}).update(name=row['name'], neighbours=row['neighbours'])
layout['cityCount'] = len(cities)
# Split inside the native silhouettes. Keep the parent sprite frame unchanged.
edge = result['decode']((folder/'edge.g1t').read_bytes())
ex,ey,ew,eh = place['edge']
for i, parent, marker in [(66,30,[620,518]), (67,37,[840,576])]:
    info = cities[str(parent)]
    l,t,w,h = info['frame']
    original = np.array(Image.open(source / f'910_prt_map_{parent:02}.png').convert('RGBA'))
    assert original.shape[:2] == (h,w)
    x,y = np.meshgrid(np.arange(l,l+w),np.arange(t,t+h))
    if i == 66:
        cut = y < 563 + 4*np.sin((x-580)*.11) + 2*np.cos(x*.28)
    else:
        cut = x < 871 + 3*np.sin((y-545)*.14) - 2*np.cos(y*.27)
    active = original[:,:,3]>0
    mask = active & cut
    assert mask[marker[1]-t,marker[0]-l] and not mask[xy(parent)[1]-t,xy(parent)[0]-l]
    info['override'] = True
    place[str(parent)] = info['frame']
    bx,by,bw,bh = cv2.boundingRect(mask.astype('u1'))
    left,top,right,bottom = max(0,bx-5),max(0,by-5),min(w,bx+bw+5),min(h,by+bh+5)
    rect = [l+left,t+top,right-left,bottom-top]
    cities[str(i)].update(marker=marker, splitFrom=parent, frame=rect, override=True)
    place[str(i)] = rect
    original_alpha = original[...,3]
    for key, chosen in [(parent,~cut),(i,cut)]:
        crop = np.s_[top:bottom,left:right] if key==i else np.s_[:,:]
        pic = original.copy()
        pic[~chosen,3] = 0
        saved = save(f'area{key}',pic[crop])
        assert np.all((saved[...,3]>127)==(pic[crop][...,3]>127)) or np.max(abs(saved[...,3].astype(int)-pic[crop][...,3]))<35
        solid = pic[...,3]>=128
        dist = result['distance'](solid)+result['distance'](~solid)
        for name,radius,colour in [('cursor',5,(255,245,167)), ('outline',3.5,(255,238,143))]:
            pic[...,:3] = colour
            pic[...,3] = np.clip((radius-dist)*112,0,255)
            save(f'{name}{key}', pic[crop])
    seam = (cv2.dilate(cut.astype('u1'),None)!=cv2.erode(cut.astype('u1'),None)) & (original_alpha>=128)
    # Only touch compression blocks that contain the new seam.
    band = edge[t-ey:t-ey+h,l-ex:l-ex+w]
    band[seam] = [94,88,73,219]
    for file in ('area','cursor','outline'):
        assert (folder/f'{file}{i}.g1t').exists()

# Keep the original edge blocks intact outside the new borders.
base = (folder/'edge.g1t').read_bytes()
old = result['decode'](base)
diff = np.any(old!=edge,axis=2)
update = diff.reshape(512,4,512,4).any((1,3)).ravel()
if update.any():
    packed = bytearray(base)
    changed = result['g1t'](Image.fromarray(edge), template)
    blocks = lambda d: np.frombuffer(d,'u1',offset=56).reshape(-1,16)
    blocks(packed)[update] = blocks(changed)[update]
    (folder/'edge.g1t').write_bytes(packed)

# Two transparent layers keep the largest BC3 texture within the original 2K limit.
anchors = json.loads((result['ROOT']/'tools/wind-travel/roads67.json').read_text('utf8'))
roads = {tuple(map(int,k.split('-'))): v for k,v in anchors.items()}
types = {tuple(sorted(p)):name for name,group in config['roads']['routes'].items() for p in group}
colours = {'가도':(255,250,225), '산길':(246,207,136), '수로':(158,225,241), '잔도':(252,158,91)}
for layer in (66,67):
    art = Image.new('RGBA',(1920*3,1080*3))
    draw = ImageDraw.Draw(art)
    for ids,points in roads.items():
        a,b = ids
        if (min(xy(a)[0],xy(b)[0])<720) != (layer==66): continue
        kind = types.get(ids,'가도')
        p = np.array([xy(a),*points,xy(b)],float)
        for _ in range(4):
            p = np.vstack([p[0],np.stack([.75*p[:-1]+.25*p[1:],.25*p[:-1]+.75*p[1:]],1).reshape(-1,2),p[-1]])
        line = [tuple(pt) for pt in np.rint(3*p).astype(int)]
        draw.line(line,(80,66,45,228),width=29,joint='curve')
        draw.line(line,colours[kind],width=13,joint='curve')
    for i in (66,67):
        x,y = xy(i)
        if (x<720) != (layer==66): continue
        for r,c in [(40,(80,66,45)), (24,(255,250,225))]:
            draw.ellipse((3*x-r,3*y-r,3*x+r,3*y+r),fill=c)
    pic = art.resize((1920,1080),Image.Resampling.LANCZOS)
    l,t,r,b = pic.getbbox()
    place[f'road{layer}'] = [l,t,r-l,b-t]
    save(f'road{layer}',np.array(pic.crop((l,t,r,b))))
for name,obj in [('place',place),('cities-map',layout)]:
    (folder/f'{name}.json').write_text(json.dumps(obj,indent=2,ensure_ascii=False)+'\n','utf8',newline='\n')
result['build'](source,folder)
