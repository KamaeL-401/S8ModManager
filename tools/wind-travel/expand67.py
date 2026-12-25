"""Build Wind 67 from the existing 65-city travel bake (retained as input).
Run from the repository root. The output folder contains only changed assets.
"""
from pathlib import Path
import heapq
import json
import struct
import sys

import cv2
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'map-view'))
from roads_layer import smooth, field, chain
from road_profiles import load_profiles, profile, TYPES, SURFACE_ONLY

src = Path("out/wind-travel")
dest = src / "wind67"
mod = Path("src/mods/S8.Pungun.Cities")
config = json.loads((mod / "cities.json").read_text("utf8"))
rules = config["roads"]
bindings = json.loads((src / "bindings.json").read_text("utf8"))
anchors = bindings["anchors"]
new = {66: (29, 166, 319), 67: (28, 249, 286)}
types = {tuple(sorted(pair)): i for i, name in enumerate(["가도", "산길", "수로", "잔도"])
         for pair in rules["routes"].get(name, [])}
pair = lambda x, y: tuple(sorted((x, y)))
edges = {pair(i, j) for i, city in enumerate(config["cities"], 52) for j in city["neighbours"]}
edges.update(pair(*row) for row in rules["addNative"])
added = edges - {pair(*e) for e in bindings["addedEdges"]}

# The Yiling-Wuling fork already exists in the base field. Reuse it once
# both approaches to the new castle have been built.
shared = {(40,67)}
assert shared <= added
added -= shared
types.update(SURFACE_ONLY)
profiles = load_profiles()

# Route labels describe the map. The player can change caps without rebaking
# it, even reversing which surface has the tighter limit on a mixed route.
removed = {pair(path[0], path[-1]) for path in rules["removeNative"]}
extra = {(pair(a,b), TYPES.index(name)) for name, rows in rules["additionalSurfaces"].items() for a,b in rows}
expected = set()

for edge, runs in profiles.items():
    if edge in removed:
        continue
    kinds = {k for k,_ in runs}
    primary = types.get(edge, 0)
    assert primary in kinds, edge
    expected.update((edge,k) for k in kinds if k != primary)

assert extra == expected, extra ^ expected
overlay = json.loads(Path(__file__).with_name('roads67.json').read_text('utf8'))
assert added == {tuple(map(int,k.split('-'))) for k in overlay}, "2D and 3D roads differ"
bindings.update(addedEdges=sorted(edges), removedEdges=[[p[0],p[-1]] for p in rules["removeNative"]])
for folder in ["travel", "map-test"]:
    (dest / folder).mkdir(parents=True, exist_ok=True)

raw = (src / "travel/roads.bin").read_bytes()
magic, width, height = struct.unpack_from("<4sii", raw)
assert magic == b"W65E"
shape = height, width
gates = np.full(68, -1, "<i4")
gates[:66] = np.frombuffer(raw, "<i4", 66, 12)
z = np.frombuffer(raw, "<f4", width*height, 276).reshape(shape).copy()
cost = np.frombuffer(raw, "u1", width*height, 276 + width*height*4).reshape(shape).copy()
terrain = np.load(src / "terrain.npz")
h = terrain["height"]
water = np.load(src / "water.npz")
river = (cost == 3) | ((water["kind"] == 7) & (water["level"] > h - .02))
land = (h > -.2) & ~river & ~terrain["lake"]
block = ((terrain["obstacle"] > h + .23) | ~land) & ~river & (cost != 1)

# Pick dry, level ground. All 65 original castles remain in place.
yy, xx = np.indices(shape, dtype="f4")
for i, (_, x, y) in new.items():
    spread = cv2.dilate(h, np.ones((13,13), "u1")) - cv2.erode(h, np.ones((13,13), "u1"))
    score = spread + .006*((xx-3*x)**2+(yy-3*y)**2)
    score[cv2.dilate((block | river).astype("u1"), np.ones((15,15), "u1")) > 0] = np.inf
    row, col = np.unravel_index(score.argmin(), shape)
    assert score[row,col] < 6
    gates[i] = row * width + col
    anchors[str(i)] = dict(name=config["cities"][i-52]["name"], xyz=[float(col/3), float(row/3), float(h[row,col])])
    print(i, anchors[str(i)], "relief", spread[row,col], flush=True)


def route(a, b, kind, fresh):
    # Prefer the existing corridors. Minimise earthworks and stay off other castles.
    start, goal = int(gates[a]), int(gates[b])
    r, c = divmod(goal, width)
    weight = np.where(cost == 1, .83 if fresh else .22, np.where(cost == 2, 1., 1.3))
    weight[river] = .33 if kind == 2 else 2.2

    if not fresh:
        # Match the already baked road instead of cutting a new line on land.
        weight[cost == 0] = np.inf
        weight[cost == 1] = .22
    elif (a,b) == (28,67):
        # Both gates are on the same bank. Keep the waterway fare on its
        # approach without sending the rider north to seek open water.
        weight[river] = 1.3

    weight[block] = np.inf
    for k in gates[1:]:
        if k not in (start, goal):
            y, x = divmod(int(k), width)
            weight[y-9:y+10, x-9:x+10] = np.inf

    weight = weight.ravel()
    best, prev = {start:0.}, {}
    heap = [(0.,0.,start)]
    flat = z.ravel()

    while heap:
        _, paid, cell = heapq.heappop(heap)
        if paid > best[cell]: continue
        if cell == goal:
            path = [goal]
            while path[-1] != start: path.append(prev[path[-1]])
            return np.array([(p%width,p//width) for p in reversed(path)], "i4")

        for step in (1,-1,width,-width,width+1,width-1,1-width,-width-1):
            j = cell + step
            if j < 0 or j >= len(flat) or abs(j%width-cell%width)>1: continue
            v = float(weight[j])
            if v == np.inf: continue
            diag = abs(step) not in (1,width)
            if diag and (weight[cell//width*width+j%width]==np.inf or weight[j//width*width+cell%width]==np.inf):
                continue
            dz = abs(float(flat[j])-float(flat[cell]))
            value = paid + v*(1.414 if diag else 1.) + dz*(1.5 if kind==3 else 4.)

            if value < best.get(j, np.inf):
                best[j],prev[j]=value,cell
                estimate = max(abs(j%width-c),abs(j//width-r))*(.7 if fresh and kind!=2 else .22)
                heapq.heappush(heap, (value+estimate, value, j))

    raise ValueError((a,b))


# Rasterise in the same coordinate space as the navigation field. A road's
# class never switches the actor to a boat unless its surface is actually wet.
classes = np.where(river,2,0).astype("u1")
new_road = np.zeros(shape, "u1")
tracks, paths = [], {}
nearest = np.full(shape, 100, "i4")

for a,b in sorted(added | types.keys(), key=lambda e: (e in shared, e in added, e)):
    kind = types.get((a,b), 0)
    line = route(a,b,kind,(a,b) in added)
    paths[f"{a}-{b}"] = line.tolist()
    mask = np.zeros(shape, "u1")
    cv2.polylines(mask, [line], False, 1, 3 if (a,b) in added else 5)
    band = (mask>0) & ~block

    if (a,b) in added:
        # A thin navigation corridor keeps the path traversable at diagonal turns.
        new_road[band] = 1
        cost[band] = np.where(river[band], 3, 1)
        tracks.append(smooth(line / 3., .32))
        print(a,b,kind,len(line),flush=True)

    # Use the closest centreline at junctions. Preserve true water cells.
    # On a shared pixel the same traversal cost must apply in both directions.
    kinds = profile(profiles.get((a,b)), kind, line)
    radius = 2 if (a,b) in added else 3
    for dx in range(-radius,radius+1):
        for dy in range(-radius,radius+1):
            x,y = line[:,0]+dx, line[:,1]+dy
            distance = dx*dx+dy*dy
            valid = (x>=0)&(y>=0)&(x<width)&(y<height)
            x,y = x[valid],y[valid]
            take = band[y,x] & (distance < nearest[y,x]) & (cost[y,x]==1)
            xx,yy = x[take],y[take]
            classes[yy,xx] = kinds[valid][take]
            nearest[yy,xx] = distance

classes[cost == 3] = 2
classes[cost == 0] = 0

# Keep boat height on newly opened crossings.
wet = (new_road>0) & river
z[wet] = np.maximum(z[wet], water["level"][wet])
assert np.all(cost.flat[gates[1:]] != 0)
_, labels = cv2.connectedComponents((cost>0).astype("u1"), connectivity=4)
assert len(set(labels.flat[gates[1:]])) == 1

with (dest / "travel/roads.bin").open("wb") as f:
    f.write(struct.pack("<4sii", b"W67E", width, height))
    for v in (gates,z,cost,classes): v.tofile(f)

(dest / "bindings.json").write_text(json.dumps(bindings, ensure_ascii=False, indent=2), "utf8")
(dest / "paths.json").write_text(json.dumps(paths), "utf8")

if "--routes-only" in sys.argv:
    sys.exit(0)

grid = np.fromfile(src / "map-test/roads.grid", "u1").reshape(600,600,4)
grid[:height//3,:width//3,0][((new_road>0)&~river).reshape(height//3,3,width//3,3).any((1,3))] = 255
grid.tofile(dest / "map-test/roads.grid")
old = (src / "map-test/roads.layer").read_bytes()
assert old[:8]==b"S8ROAD01" and struct.unpack_from("<4I",old,8)==(8192,8192,14,61)
layer = field(tracks)
np.minimum(layer, np.frombuffer(old,"u1",layer.size,24).reshape(layer.shape), out=layer)
first = chain(layer, 61)
(dest / "map-test/roads.layer").write_bytes(old[:8]+first+old[8+len(first):])


def pack():
    """Reuse the actual city meshes and extend the v4 draw, bounds and LOD tables."""
    data = np.memmap(src / 'map-test/campaign.s8map','u1','r')
    tag,ver,nv,ni,nn,nd,nm,nt = struct.unpack_from('<4s7I',data)
    assert tag == b'S8MP' and ver == 4
    p = 128

    for _ in range(nt):
        w,h,m = struct.unpack_from('<3I',data,p)
        p += 12 + sum(max(w>>k,1)*max(h>>k,1)*4 for k in range(m))

    blend = np.frombuffer(data,'<i4',nm*16,p).reshape(-1,16)[:,3]
    p += 64*nm

    def table(offset, dtype):
        return np.frombuffer(data,dtype,nd*6,p+offset*nd).reshape(nd,6).copy()

    draws,bounds,lod = table(0,'<u4'),table(24,'<f4'),table(48,'<u4')
    end = p + 72*nd
    pos = end + 32*nv + 4*ni
    inst = np.frombuffer(data,'<f4',nn*12,pos).reshape(nn,3,4).copy()
    assert pos + nn*48 == data.size
    clear = cv2.dilate(new_road,np.ones((5,5),'u1'))

    for city,(donor,_,_) in new.items():
        origin = np.array(anchors[str(donor)]["xyz"])
        target = np.array(anchors[str(city)]["xyz"])
        cv2.circle(clear, tuple(np.rint(target[:2]*3).astype(int)), 11, 1, -1)
        f = np.flatnonzero(np.linalg.norm(inst[:,:,3]-origin,axis=1)<.01)
        assert len(f)==1
        rows = (draws[:,3]==f[0]) & (draws[:,4]==1)
        assert rows.sum()==8
        more = draws[rows].copy()
        more[:,3] = len(inst)
        copy = inst[f].copy()
        copy[0,:,3] = target
        inst = np.vstack([inst,copy])
        draws = np.vstack([draws,more])
        bounds = np.vstack([bounds,(bounds[rows]+np.tile(target-origin,2)).astype('<f4')])
        lod = np.vstack([lod,lod[rows]])

    # The tree groups share instance ranges across material draws.
    trees = np.zeros(len(inst),bool)
    for _,_,_,first,count,mat in draws:
        if blend[mat] == 6: trees[first:first+count]=True
    x,y = np.rint(inst[:,:2,3].T*3).astype(int)
    remove = trees & (clear[y.clip(0,height-1),x.clip(0,width-1)]!=0)
    inst[remove,2,3] = -120

    with (dest/'map-test/campaign.s8map').open('wb') as f:
        f.write(struct.pack('<4s7I',tag,ver,nv,ni,len(inst),len(draws),nm,nt))
        for item in [data[32:p],draws,bounds,lod,data[end:pos],inst]: item.tofile(f)

    print('draws',len(draws),'instances',len(inst),'cleared trees',remove.sum())


pack()
