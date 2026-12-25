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
    encoder = result['road_g1t' if name.startswith('road') else 'g1t']
    data = bytearray(encoder(padded, template))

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
roads_only = '--roads-only' in sys.argv

if not roads_only:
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
            assert np.all((saved[...,3]>127)==(pic[crop][...,3]>127)) or np.max(abs(saved[...,
                3].astype(int)-pic[crop][...,3]))<35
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

# Tint the actual road sprites. Linking marker centres with straight lines
# would cross the curved native roads and sometimes the neighbouring city.
import heapq

sys.path.insert(0, str(result['ROOT'] / 'tools/wind-travel'))
from road_profiles import load_profiles, profile, TYPES, SURFACE_ONLY

profiles = load_profiles()
anchors = json.loads((result['ROOT']/'tools/wind-travel/roads67.json').read_text('utf8'))
roads = {tuple(map(int,k.split('-'))): v for k,v in anchors.items()}
types = {tuple(sorted(p)):TYPES.index(name) for name,group in config['roads']['routes'].items() for p in group}
colours = [(255,250,225), (246,207,136), (158,225,241), (252,158,91)]
base = Image.new('RGBA',(1920,1080))
base.alpha_composite(Image.open(source/'910_prt_map_base_m_road.png').convert("RGBA"),tuple(place['road'][:2]))

# Rebuild the original Jibei/Wind65 branches from their quadratic controls.
# Never use the old compressed overlay as a colour or coverage source.
native = np.array(base)
stock_alpha = native[...,3].copy()
branch_bends = {
    (8,52):(1226,232), (13,52):(1181,238), (3,53):(1101,119), (4,53):(1115,153),
    (10,57):(990,258), (18,57):(979,272), (49,60):(618,729), (30,60):(681,678),
    (47,62):(1164,682), (48,62):(1190,700), (62,64):(1155,850),
}
assert branch_bends.keys().isdisjoint(roads)
new_lines = {}
t = np.linspace(0,1,128)[:,None]
guide = ImageDraw.Draw(base)

for (a,b),bend in branch_bends.items():
    p = (1-t)**2*xy(a) + 2*t*(1-t)*bend + t*t*xy(b)
    new_lines[a,b] = p
    guide.line([tuple(v) for v in np.rint(p).astype(int)], colours[0], width=5)

rgba = np.asarray(base)
light = ((rgba[...,0]>180)&(rgba[...,3]>128)).astype("u1")
depth = cv2.distanceTransform(light,cv2.DIST_L2,5)
weight = np.where(light,1.+.6/(.2+depth),np.where(rgba[...,3]>50,5.,25.)).ravel().tolist()


def existing(a,b):
    x,y = xy(a)
    X,Y = xy(b)
    start,goal = y*1920+x,Y*1920+X
    heap = [(0.,0.,start)]
    best,prev = {start:0.},{}

    while heap:
        _,paid,cell = heapq.heappop(heap)
        if paid>best[cell]: continue
        if cell==goal:
            path = [goal]
            while path[-1]!=start: path.append(prev[path[-1]])
            points = np.array([(i%1920,i//1920) for i in path[::-1]])
            assert len(path) < 2.5*np.hypot(X-x,Y-y), (a,b,len(path))

            return points

        for d in (1,-1,1920,-1920,1921,-1921,1919,-1919):
            j = cell+d
            if not 0<=j<len(weight) or abs(j%1920-cell%1920)>1: continue
            score = paid+weight[j]*(1 if abs(d) in (1,1920) else 1.414)

            if score<best.get(j,1e12):
                best[j],prev[j]=score,cell
                heapq.heappush(heap,(score+np.hypot(j%1920-X,j//1920-Y),score,j))

    raise ValueError((a,b))


scale = 4
size = (1920*scale,1080*scale)
art = Image.new('RGBA',size)
draw = ImageDraw.Draw(art)


def paint(ids,points,width=round(13*scale/3)):
    kinds = profile(profiles.get(ids),types.get(ids,0),points)
    line = [tuple(pt) for pt in np.rint(points*scale).astype(int)]
    start = 0

    for end in range(1,len(line)):
        if kinds[end]!=kinds[start] or end==len(line)-1:
            draw.line(line[start:end+1],colours[kinds[start]],width=width,joint='curve')
            start=end


types.update(SURFACE_ONLY)
for ids in sorted(types.keys()-roads.keys()-new_lines.keys()):
    paint(ids,existing(*ids),width=round(25*scale/3))

# Constrain the recolouring to the centres of the already drawn roads.
# Use continuous coverage at the rim. The hard pathfinding threshold creates
# jagged colour transitions if reused as an alpha mask.
art = art.resize((1920,1080),Image.Resampling.BOX)
core = np.clip((native[...,0].astype("f4")-105)/135, 0, 1)
coverage = core*core*(3-2*core) * (native[...,3]/255.)
art.putalpha(Image.fromarray(np.rint(np.asarray(art.getchannel("A"))*coverage).astype("u1")))

# Dynamic fills can cover the stock road, including untyped stretches.
# Restore its full rim and centre out to the same 3px margin as the original
# 52..65 repair. Keep this in the final split layers, below the typed paint.
land = np.zeros((1080,1920), "u1")
for i in range(1,68):
    if str(i) not in place:
        continue
    x,y,w,h = place[str(i)]
    alpha = result["decode"]((folder/f"area{i}.g1t").read_bytes())[:h,:w,3]
    np.maximum(land[y:y+h,x:x+w], alpha, out=land[y:y+h,x:x+w])

covered = cv2.dilate(land, np.ones((7,7),"u1")) > 0
native[~covered] = 0
art = Image.alpha_composite(Image.fromarray(native), art)
added = Image.new('RGBA',size)
draw = ImageDraw.Draw(added)

for ids,points in roads.items():
    a,b = ids
    p = np.array([xy(a),*points,xy(b)],float)
    for _ in range(4):
        p = np.vstack([p[0],np.stack([.75*p[:-1]+.25*p[1:],.25*p[:-1]+.75*p[1:]],1).reshape(-1,2),p[-1]])
    new_lines[ids] = p

for p in new_lines.values():
    draw.line([tuple(pt) for pt in np.rint(scale*p).astype(int)],(80,66,45,228),width=round(26*scale/3),joint='curve')
for ids,p in new_lines.items():
    paint(ids,p)
art.alpha_composite(added.resize((1920,1080),Image.Resampling.BOX))

# Finish all junctions last, including the old endpoints. The native sprite
# has a 16px centre with a thin rim. A shared stamp prevents later road
# segments (including those on the other texture) from covering any disc.
stamp = Image.new('RGBA',(22*8,22*8))
brush = ImageDraw.Draw(stamp)
for r,colour in [(76,(82,74,55)),(64,(255,251,219))]:
    brush.ellipse((88-r,88-r,87+r,87+r),fill=colour)
stamp = stamp.resize((22,22),Image.Resampling.LANCZOS)

for i in range(1,68):
    x,y = xy(i)
    art.alpha_composite(stamp,(x-11,y-11))

# Split the composed image, never split a city or draw it twice.
split = next(x for x in range(900,1050) if all(abs(x-xy(i)[0])>12 for i in range(1,68)))
# city_map.cpp draws every road key in place.json. Retire the old layers
# so their compressed borders cannot bleed through the new ones.
for i in range(52,66):
    place.pop(f"road{i}",None)
check = Image.new("RGBA",art.size)

for layer,left,right in [(66,0,split),(67,split,1920)]:
    pic = art.crop((left,0,right,1080))
    l,t,r,b = pic.getbbox()
    place[f'road{layer}'] = [l+left,t,r-l,b-t]
    decoded = save(f'road{layer}',np.array(pic.crop((l,t,r,b))))
    check.alpha_composite(Image.fromarray(decoded),(left+l,t))

pixels = np.asarray(check)
missing = (native[...,3] >= 150) & (pixels[...,3] < 100)
assert not missing.any(), ("road missing over dynamic area", np.argwhere(missing)[:8])
print("Verified stock road coverage over all replacement territories and 3px margins")

for i in range(1,68):
    x,y = xy(i)
    inside = pixels[y-5:y+5,x-5:x+5]
    assert inside[...,3].min()>=245 and inside[...,:3].min()>=190, i

assert np.array_equal(pixels, np.asarray(art)), "Road changed at atlas split"
# Check the in-game layer order. Under a replacement territory only the
# restored road can connect the neighbouring cities.
stock_alpha[covered] = 0
_, components = cv2.connectedComponents((np.maximum(stock_alpha, pixels[...,3]) > 128).astype("u1"))
groups = {components[xy(i)[1],xy(i)[0]] for i in range(1,68)}
assert len(groups) == 1 and 0 not in groups, "Disconnected city marker"
print("Verified 67 connected marker centres and pixel-exact BGRA road layers")
for name,obj in [('place',place),('cities-map',layout)]:
    (folder/f'{name}.json').write_text(json.dumps(obj,indent=2,ensure_ascii=False)+'\n','utf8',newline='\n')
if not roads_only: result['build'](source,folder)
