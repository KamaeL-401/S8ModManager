"""원본 모드 폴더, terrain.npz, 출력 폴더, check-destinations.cpp의 기존 경로 출력 순으로 지정한다."""
import json
import re
import struct
import sys
from pathlib import Path

import cv2
import numpy as np

src, terrain, out, paths = map(Path, sys.argv[1:])
roads = bytearray((src / 'travel/roads.bin').read_bytes())
magic, w, h = struct.unpack_from('<4sII', roads)
gates = np.frombuffer(roads, '<i4', 68, 12)[1:]
assert magic == b'W67E' and len(roads) == 284 + w*h*6
z = np.frombuffer(roads, '<f4', w*h, 284).reshape(h,w)
cost = np.frombuffer(roads, 'u1', w*h, 284+4*w*h).reshape(h,w)
blocked = cost == 0
grid = np.fromfile(src / 'map-test/roads.grid', 'u1').reshape(600,600,4)
land = np.load(terrain)
marks = json.loads(Path(__file__).with_name('landmarks.json').read_text('utf8'))
data = np.memmap(src / 'map-test/campaign.s8map', 'u1', 'r')
_, version, nv, ni, count, n, materials = struct.unpack_from('<4s6I', data)
assert (version, materials) == (6,83)
offset = len(data) - nv*24 - ni*4 - count*48 - n*72
draws = np.frombuffer(data,'<u4',n*6,offset).reshape(n,6).copy()
boxes = np.frombuffer(data,'<f4',n*6,offset+n*24).reshape(n,6).copy()
rows = data[-count*48:].view('<f4').reshape(count,12)
trees = np.flatnonzero(np.isin(draws[:,5], [40,*range(43,64),67,68,69,70,71]))
rng = np.random.default_rng(31036)

# 영창 성문과 진도 쪽 길 주변은 남기고 외곽 비탈의 일반 이동 칸만 닫는다.
y,x = np.indices(z.shape, dtype='f4') / 3
distance = cv2.distanceTransform((cost != 1).astype('u1'), cv2.DIST_L2, 5)/3
radius = np.hypot(x-gates[30]%w/3, y-gates[30]//w/3)
dy,dx = np.gradient(z, 1/3)
slope = np.hypot(dx,dy)
edge = ((x-49)/25)**2 + ((y-237)/25)**2
close = (edge<1) & (radius>5) & (cost==2) & (distance>3.5) & (distance+4*slope>5+5*edge)
cost[close] = 0
_, labels = cv2.connectedComponents((cost>0).astype('u1'), connectivity=4)
isolated = (cost>0) & (labels!=labels.flat[gates[30]])
assert np.all(cost.flat[gates]) and np.all(cost[isolated]==2) and np.all(edge[isolated]<1.2)
cost[isolated] = 0
close |= isolated

# 길이 없는 평지는 남기고, 길에서 충분히 먼 비탈과 지도의 외곽만 좁힌다.
# 명승지 모형의 범위와 게임에서 표시하는 관문·명승지 위치를 모두 보호한다.
view = Path(__file__).resolve().parents[2] / 'src/mods/S8.Pungun.Travel/view.cpp'
spots = view.read_text('utf-8-sig').split('constexpr Point spots[]')[1].split(';')[0]
protected = np.zeros_like(cost)

# 무릉에서 북상하는 지름길처럼 도로 밖을 지나는 기존 경로의 양옆도 남긴다.
trips = paths.read_text().splitlines()
assert len(trips)==396
for trip in trips:
    protected.flat[np.array(trip.split()[9:],dtype=int)] = 1
protected = cv2.dilate(protected,np.ones((11,11),'u1'))
for gate in gates:
    cv2.circle(protected,(int(gate%w),int(gate//w)),20,1,-1)
for a,b in re.findall(r'\{([\d.]+)f,([\d.]+)f,',spots):
    cv2.circle(protected,(round(float(a)*3),round(float(b)*3)),14,1,-1)
for _,a,b,c,d in marks:
    protected[max(0,int(b*3)-7):int(d*3)+8,max(0,int(a*3)-7):int(c*3)+8] = 1
shore = cv2.distanceTransform((cost!=3).astype('u1'),cv2.DIST_L2,5)/3
relief = z-cv2.erode(z,np.ones((31,31),'u1'))
eligible = (cost==2) & (protected==0) & (shore>2.5) & (distance>6)
outer = eligible & (((distance+4*slope>10) & ((relief>.95)|(slope>.4))) |
                    ((distance>16) & (z>4)) | ((distance>20) & (relief>.35)))
outer = cv2.morphologyEx(outer.astype('u1'),cv2.MORPH_OPEN,
                         cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(5,5)))>0

# 보호 구역이 고립되면 주변 통로를 다시 열고, 연결이 끊긴 자투리만 정리한다.
while True:
    _, labels = cv2.connectedComponents(((cost>0)&~outer).astype('u1'),connectivity=4)
    isolated = (cost>0) & ~outer & (labels!=labels.flat[gates[0]])
    keep = np.unique(labels[isolated & ((protected>0)|(cost!=2)|(shore<=2.5))])
    if not len(keep):
        break
    reopen = cv2.dilate(np.isin(labels,keep).astype('u1'),np.ones((7,7),'u1'))>0
    assert (outer & reopen).any()
    outer[reopen] = False

outer |= isolated
cost[outer] = 0
print('외곽 이동 제외',outer.sum(),'영창 기존',close.sum())
cells = cost.reshape(h//3,3,w//3,3)
changed = (close|outer).reshape(cells.shape).any((1,3))
visible = np.where((cells==1).any((1,3)),255,np.where((cells==2).sum((1,3))>4,128,0))
grid[:h//3,:w//3,0][changed] = visible[changed]

# 바위 바로 옆을 우선해 석림의 나무를 덜어낸다.
stones = np.array([[(a+c)/2,(b+d)/2] for name,a,b,c,d in marks if name.startswith('stone_forest')])
indexes = np.concatenate([np.arange(s,s+l,dtype=int) for s,l in draws[trees,3:5]])
points = rows[indexes][:,[3,7]]
near = np.full(len(points),np.inf)
for a,b in stones:
    np.minimum(near,np.hypot(points[:,0]-a,points[:,1]-b),out=near)
remove = np.zeros(count,bool)
remove[indexes] = (near<4) & (rng.random(len(near)) < np.where(near<1.2,.28,.07)) & (rows[indexes,11]>-1)
print('stone',sum(near<4),remove.sum())

# 기존 숲에서 이어지는 산등성이만 고른다. 성문, 큰 바위, 물가와 길은 비운다.
forest = np.ones(z.shape,'u1')
u,v = np.rint(points[(rows[indexes,11]>-1) & ~remove[indexes]]*3).astype(int).T
forest[v.clip(0,h-1),u.clip(0,w-1)] = 0
gap = cv2.distanceTransform(forest,cv2.DIST_L2,5)/3
ridge = ((gap<6.5) & (relief>.86) & (z>1.2) & (cost==0) & ~outer) | close
ridge &= (gap>.78) & (distance>1.3) & (slope<.78) & (z>0) & ~land['lake'].astype(bool)
ridge &= cv2.dilate(((cost==3)|(land['obstacle']>z+.23)).astype('u1'),np.ones((3,3),'u1'))==0
ridge &= ~((x>111)&(x<150)&(y>156)&(y<194))
for gate in gates:
    cv2.circle(ridge.view('u1'),(int(gate%w),int(gate//w)),13,0,-1)
for _,a,b,c,d in marks:
    ridge[max(0,int(b*3)-1):int(d*3)+2,max(0,int(a*3)-1):int(c*3)+2] = False

# 불규칙한 군락과 빈틈을 남긴다. 기존 나무의 회전과 크기를 물려받는다.
noise = cv2.resize(rng.random((h//7,w//7),dtype='f4'),(w,h),interpolation=cv2.INTER_CUBIC)
highland = ((gap>1) & (relief>1.4) & (z>4)) | close
candidates = np.argwhere(ridge & (noise>np.where(highland,.19,.31)) &
                         (rng.random(z.shape)<np.where(highland,.32,.16)))
rng.shuffle(candidates)
busy = np.zeros(z.shape,'u1')
chosen = []

for v,u in candidates:
    if busy[v,u]:
        continue
    chosen.append((u,v))
    cv2.circle(busy,(int(u),int(v)),1 if highland[v,u] else 2,1,-1)

# 이미 보강한 산림은 유지하고 새로 닫은 비탈에만 숲을 잇는다.
cover = outer & (gap>.85) & (gap<12) & (noise>.36) & (z>.2) & (slope<.72)
cover &= ~land['lake'].astype(bool) & (land['obstacle']<=z+.23)
cover &= ~((x>111)&(x<150)&(y>156)&(y<194))
more = np.argwhere(cover & (rng.random(z.shape)<.18))
rng.shuffle(more)

for v,u in more:
    if busy[v,u]:
        continue
    chosen.append((u,v))
    cv2.circle(busy,(int(u),int(v)),2,1,-1)

# 영창 서쪽은 원래부터 통행할 수 없는 긴 비탈이라 양쪽 숲 사이를 따로 잇는다.
west = np.zeros_like(cost)
cv2.fillPoly(west,[np.array([(17,236),(29,221),(42,225),(37,245),(31,260),(15,258)],'i4')*3],1)
west &= (cost==0) & (gap>.85) & (distance>2) & (z>0) & (slope<.95)
west &= ~land['lake'].astype(bool) & (land['obstacle']<=z+.23)
patch = np.argwhere(west & (noise>.15) & (rng.random(z.shape)<.27))
rng.shuffle(patch)
before = len(chosen)

for v,u in patch:
    if busy[v,u]:
        continue
    chosen.append((u,v))
    cv2.circle(busy,(int(u),int(v)),1,1,-1)

print('영창 서쪽 추가',len(chosen)-before)
# 이미 심은 나무까지 포함해 원래 통행 불가였던 땅의 빈터를 다시 잰다.
u,v = np.array(chosen).T
forest[v,u] = 0
gap = cv2.distanceTransform(forest,cv2.DIST_L2,5)/3

# 전국도 시점의 이동 윤곽 밖으로 갈수록 군락을 줄인다.
hull = np.ones_like(cost)
cv2.fillConvexPoly(hull,cv2.convexHull(cv2.findNonZero(cost)),0)
margin = cv2.distanceTransform(hull,cv2.DIST_L2,5)/3
clear = blocked & (protected==0) & (distance>2) & (shore>2.5) & (z>.2) & (slope<.85)
clear &= cv2.dilate(((land['lake']!=0)|(land['obstacle']>z+.23)).astype('u1'),np.ones((3,3),'u1'))==0
clear &= ~((x>111)&(x<150)&(y>156)&(y<194))
clear &= (margin<24) & (gap>1.25) & (gap<22) & ((relief>.35)|(slope>.15)|(gap<7))

# 반경 세 칸 이상 비어 있는 군락만 채우고 작은 틈은 남긴다.
_, labels, stats, _ = cv2.connectedComponentsWithStats(clear.astype('u1'),connectivity=4)
fill = (stats[:,cv2.CC_STAT_AREA]>=54) & (np.bincount(labels[gap>=3],minlength=len(stats))>0)
fill[0] = False
weight = np.clip((24-margin)/16,0,1)*np.clip((22-gap)/9,0,1)
patch = np.argwhere(fill[labels] & (noise>.21) & (rng.random(z.shape)<.23*weight))
rng.shuffle(patch)
before = len(chosen)

for v,u in patch:
    if busy[v,u]:
        continue
    chosen.append((u,v))
    cv2.circle(busy,(int(u),int(v)),1 if weight[v,u]>.7 else 2,1,-1)

u,v = np.array(chosen[before:],dtype=int).reshape(-1,2).T
print('기존 통행 불가 산지',len(np.unique(labels[v,u])),'곳 추가',len(u))
print('보강 전후 숲에서 세 칸 이상 떨어진 칸',np.count_nonzero(fill[labels] & (gap>=3)),end=' ')
forest[v,u] = 0
print(np.count_nonzero(fill[labels] & (cv2.distanceTransform(forest,cv2.DIST_L2,5)>=9)))
u,v = np.array(chosen).T
xy = np.column_stack((u,v))/3
owner = np.repeat(trees,draws[trees,4].astype(int))
valid = (rows[indexes,11]>-1) & (rows[indexes,10]>0) & ~remove[indexes]
seeds = np.full(z.shape,-1,'i4')
sx,sy = np.rint(points[valid]*3).astype(int).T
seeds[sy.clip(0,h-1),sx.clip(0,w-1)] = np.flatnonzero(valid)
_, regions = cv2.distanceTransformWithLabels((seeds<0).astype('u1'),cv2.DIST_L2,5,labelType=cv2.DIST_LABEL_PIXEL)
nearest = seeds[seeds>=0][regions[v,u]-1]
added = rows[indexes[nearest]].copy()
added[:,3],added[:,7],added[:,11] = u/3,v/3,z[v,u]-.035
print('나무 추가',len(added),'영창',close[v,u].sum(),'전국 외곽',outer[v,u].sum())
for a,b in [(231,322),(204,359),(50,240)]:
    print(a,b,((abs(xy[:,0]-a)<8)&(abs(xy[:,1]-b)<8)).sum())

# 나무 묶음만 늘리고 공유하는 나머지 배치의 참조 위치를 함께 옮긴다.
parts = []
cursor = 0
shift = np.zeros(count+1,'i4')

for i in trees[np.argsort(draws[trees,3])]:
    start,length = map(int,draws[i,3:5])
    end = start+length
    assert cursor<=start
    extra = added[owner[nearest]==i]
    group = rows[start:end][~remove[start:end]]
    assert len(group)+len(extra)
    parts.extend([rows[cursor:start],group,extra])

    if len(extra):
        xyz = extra[:,[3,7,11]]
        boxes[i,:3] = np.minimum(boxes[i,:3],xyz.min(0)-[1,1,.25])
        boxes[i,3:] = np.maximum(boxes[i,3:],xyz.max(0)+[1,1,3])

    draws[i,4] = len(group)+len(extra)
    shift[end] = int(draws[i,4])-length
    cursor = end

parts.append(rows[cursor:])
new = np.concatenate(parts)
draws[:,3] = draws[:,3].astype(int)+shift.cumsum()[draws[:,3]]
assert np.all(draws[:,3]+draws[:,4]<=len(new))
(out/'travel').mkdir(parents=True,exist_ok=True)
(out/'map-test').mkdir(parents=True,exist_ok=True)
(out/'travel/roads.bin').write_bytes(roads)
grid.tofile(out/'map-test/roads.grid')

with (out/'map-test/campaign.s8map').open('wb') as f:
    f.write(data[:16])
    f.write(struct.pack('<I',len(new)))
    f.write(data[20:offset])
    draws.tofile(f)
    boxes.tofile(f)
    f.write(data[offset+n*48:-count*48])
    new.tofile(f)
