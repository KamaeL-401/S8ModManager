"""풍운 기법 화면의 배포용 그림. 입력은 기법 목록과 게임 그림의 파일 머리뿐이다."""
import json
import math
import struct
import os
import lz4.block
from functools import lru_cache
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

from build_titles import g1t
from pack_reform_icons import pack_icons

root = Path(__file__).resolve().parents[2]
out = root / "out/reform-distribution/reform-bloom"
out.mkdir(parents=True, exist_ok=True)
review = out.parent / "검토원화"
textures = review / "변환전"
icons = review / "기법별"
for folder in (textures, icons):
    folder.mkdir(parents=True, exist_ok=True)
header = (root / "src/scripting/managed/S8.Titles/assets/lineage-ceremony-rim.g1t").read_bytes()[:56]
nodes = json.loads((root / "out/reform-original/reform-nodes.ko.json").read_text(encoding="utf8"))
rng = np.random.default_rng(831)
game = Path(os.environ.get("SAN8R_GAME_DIR", "C:/Program Files (x86)/Steam/steamapps/common/SAN8R"))
archive = (game / "0002/0x4d6df5f2.fdata").read_bytes()
record = archive.index(bytes.fromhex("be41518e")) - 36
font = bytearray()
cursor = record + 56

while len(font) < struct.unpack_from("<Q", archive, record+24)[0]:
    length = struct.unpack_from("<H", archive, cursor)[0]
    font.extend(lz4.block.decompress(archive[cursor+10:cursor+10+length], uncompressed_size=16384))
    cursor += 10+length

del archive
table = struct.unpack_from("<I",font,36)[0]
payload = struct.unpack_from("<I",font,20)[0]


@lru_cache(maxsize=None)
def glyph(char):
    index = struct.unpack_from("<H",font,table+2*ord(char))[0]
    width,height,_,_,advance,_,_,_,offset = struct.unpack_from("<8BI",font,table+131072+12*index)
    raw = np.frombuffer(font,np.uint8,(width*height+1)//2,payload+offset)
    pixels = np.stack((raw>>4,raw&15),axis=1).ravel()[:width*height]

    return Image.fromarray(pixels.reshape(height,width)*17),advance


def measure(value,size):
    return sum(glyph(char)[1] for char in value)*size/64


def write(name, picture, size=None):
    lettered = name.startswith(("label-", "detail-", "unlock-", "book-seal", "link-")) or name=="reform-guide"
    # 기법 표식은 48칸에 그려지는 작은 그림이라 압축(DXT5)하면 무늬가 뭉개진다. 글자 그림처럼 원본 화소로 싣는다.
    raw = lettered or name.startswith(("available-", "focus-", "ready-", "muted-", "open-", "hover-"))
    if lettered:
        display = review / "표시비율"
        display.mkdir(exist_ok=True)
        picture.save(display / (name+".png"))

    if size:
        picture = picture.resize(size, Image.Resampling.LANCZOS)
    picture.save(textures / (name+".png"))
    picture = picture.convert("RGBA")

    if not raw:
        (out / (name + ".g1t")).write_bytes(g1t(picture, header))
        return

    # 글자가 든 그림과 가는 연결선은 압축(DXT5)하면 둘레에 붉고 누런 점이 생긴다. 원본 화소 그대로(BGRA) 싣는다.
    pixels = picture.tobytes("raw", "BGRA")
    h = bytearray(header)
    h[37:39] = bytes((1, (picture.height.bit_length()-1)*16 + picture.width.bit_length()-1))
    h[8:12] = (56+len(pixels)).to_bytes(4, "little")
    (out / (name + ".g1t")).write_bytes(h+pixels)


def field(name, channels, size):
    # 각 통로는 색이 아닌 재질 입력이다. 투명도로 미리 곱하지 않고 따로 확대한다.
    planes = [Image.fromarray(np.uint8(np.clip(c, 0, 1)*255)).resize(size, Image.Resampling.BILINEAR)
              for c in channels]
    packed = Image.merge("RGBA", planes)
    packed.save(textures / (name+".png"))
    pixels = packed.tobytes("raw", "BGRA")
    h = bytearray(header)
    h[37:39] = bytes((1, (size[1].bit_length()-1)*16 + size[0].bit_length()-1))
    h[8:12] = (56+len(pixels)).to_bytes(4, "little")
    (out / (name+".g1t")).write_bytes(h+pixels)


def texture(w, h):
    coarse = Image.fromarray(rng.integers(0, 256, (max(3,h//28),max(3,w//28)), dtype="uint8"))
    return np.asarray(coarse.resize((w,h), Image.Resampling.BICUBIC))/255


def ink(name, coverage, order, grain, size):
    field(name, [np.zeros_like(coverage),grain,coverage,order],size)


def flow(name,w,h,angle):
    noise = texture(w,h)
    direction = angle + (noise-.5)*1.6
    field(name, [.5+.48*np.cos(direction),.5+.48*np.sin(direction),noise,texture(w,h)], (w,h))


def lettering(draw, pos, value, size, color, anchor="mm"):
    if not value.strip():
        return
    mask = Image.new("L",(int(measure(value,64)),64))
    x = 0

    for char in value:
        piece, advance = glyph(char)
        mask.paste(piece,(x,0))
        x += advance

    mask = mask.resize((max(1,round(x*size/64)),size),Image.Resampling.LANCZOS)
    left = pos[0] if anchor=="lm" else pos[0]-mask.width/2
    draw.bitmap((round(left),round(pos[1]-size/2)),mask,fill=color)


def blank(w,h):
    return Image.new("RGBA",(w,h))


def power(n):
    return 1 << (n-1).bit_length()


# 한지 섬유와 번진 먹의 가장자리. 종이는 그 자리에 두고 먹만 흐르게 한다.
grain = texture(1920,1080)
paper = 211 + (grain-.5)*10 + rng.normal(0,1.6,grain.shape)
write("paper",Image.fromarray(np.uint8(np.clip(paper,0,255))), (1024,512))
for name,w,h,angle in [("tree",1024,512,-.47),("panel",512,1024,1.8),("top",512,256,2.8)]:
    flow(name+"-flow",w,h,angle)

for name,w,h in [("panel",512,1024),("heading",512,256)]:
    y,x=np.mgrid[0:h,0:w]
    u,v=(x+.5)/w,(y+.5)/h
    n=texture(w,h)
    margin=np.minimum.reduce([u*.9,1.12-u,v,1.0-v])
    shape=np.clip((margin-.026+(n-.5)*.106)*28,0,1)

    # 설명창은 설명창 원화, 위쪽 가운데 개방서 표시판은 개방서 표시판 원화(top-brush)로 그린다.
    if name in ("heading","panel"):
        brush=Image.open(Path(__file__).with_name("reform-art")/({"panel":"panel-brush",
            "heading":"top-brush"}[name]+".png"))
        shape=1-np.asarray(brush.resize((w,h),Image.Resampling.LANCZOS),dtype=float)/255

    ink(name+"-ink",shape,np.clip(.12+.52*(1-u)+.24*v+.17*n,0,.93),n,(w,h))

# 그림의 먹 자국을 따라가는 최단 거리로 발묵 순서와 붓결 방향을 구한다.
from heapq import heappop, heappush

art_folder = Path(__file__).with_name("reform-art")
drawing = Image.open(art_folder/"plum-tree.png").convert("L").resize((1920,1080),Image.Resampling.LANCZOS)
density = np.clip((248-np.asarray(drawing,dtype=float))/239,0,1)
grid = np.asarray(Image.fromarray(np.uint8(density*255)).resize((480,270),Image.Resampling.BILINEAR))/255
cost = 1+24*(1-grid)**3


def travel(seeds):
    dist = np.full(grid.shape,np.inf)
    owner = np.full(grid.shape,-1,dtype=int)
    queue = []

    for label,(x,y) in enumerate(seeds):
        x,y=int(x)//4,int(y)//4
        dist[y,x]=0
        owner[y,x]=label
        heappush(queue,(0.,x,y))

    while queue:
        d,x,y=heappop(queue)
        if d != dist[y,x]:
            continue
        for dx,dy in ((1,0),(-1,0),(0,-1),(0,1),(1,1),(-1,-1),(-1,1),(1,-1)):
            nx,ny=x+dx,y+dy
            if 0<=nx<480 and 0<=ny<270:
                v=d+(cost[ny,nx]+cost[y,x])*(.7071 if dx and dy else .5)
                if v<dist[ny,nx]:
                    dist[ny,nx]=v
                    owner[ny,nx]=owner[y,x]
                    heappush(queue,(v,nx,ny))

    return dist,owner


dist,_=travel([(45,1040)])
gy,gx=np.gradient(dist)
norm=np.maximum(np.hypot(gx,gy),1e-6)
field("tree-flow",[(1+gx/norm)/2,(1+gy/norm)/2,texture(480,270),texture(480,270)],(1024,512))
coarse_order=np.clip(dist/np.percentile(dist[grid>.15],99.8)*.86,0,.88)
order=np.asarray(Image.fromarray(coarse_order.astype("float32")).resize((1920,1080),Image.Resampling.BILINEAR))

# 계열마다 큰 가지 하나: 뿌리에서 가지 끝까지 먹을 따라 가장 싼 길을 내고, 그 위에 선행 순서대로 놓는다.
# 먼저 적힌 계열이 함께 지나는 줄기를 차지하고, 뒤 계열은 그 줄기에서 갈라진 뒤부터 쓴다.
branch_tips={"water":(470,250),"earth":(1820,720),"wood":(880,960),"metal":(1740,120),"fire":(1840,360),
    "wood_up":(800,85)}


def path_to(tx,ty):
    x,y=tx//4,ty//4
    route=[(x,y)]
    while dist[y,x]>0:
        x,y=min(((x+dx,y+dy) for dx in (-1,0,1) for dy in (-1,0,1) if 0<=x+dx<480 and 0<=y+dy<270),
                key=lambda q:dist[q[1],q[0]])
        route.append((x,y))

    return np.array(route[::-1])*4+2


def element(key):
    return key.split("_tech_")[1].split("_")[0]


# 계열을 넘는 배치(아이콘 색은 제 계열 그대로).
# 군사(화) 넷은 위쪽 시설·노동(금) 가지로 올리고 그 금 기법을 선행으로 잇는다.
# 농사(목)는 둘로 나눠 구휼·수운 여섯은 위쪽 새 가지(wood_up)에 「관영 곡창」을 뿌리로 새 그래프를 세운다.
T="3k_main_tech_"
requires_override={
    T+"fire_tier1_provincial_military_forges":[T+"fire_tier1_military_markets",T+"metal_tier2_shaft_mining"],
    T+"fire_tier2_convict_drafts":[T+"fire_tier1_garrison_conscripts",T+"metal_tier2_convict_workforce"],
    T+"fire_tier3_strategic_fortresses":[T+"fire_tier2_supply_canals",T+"metal_tier3_rammed_earth"],
    T+"wood_tier2_disaster_relief_systems":[T+"wood_tier2_government_controlled_granaries"],
    T+"wood_tier1_transverse_bulkheads":[T+"wood_tier2_government_controlled_granaries"],
}
for key,value in requires_override.items():
    assert key in nodes and all(k in nodes for k in value),key
    nodes[key]["requires"]=value

lane_override={k:"metal" for k in [T+"fire_tier1_provincial_military_forges",T+"fire_tier2_convict_drafts",
    T+"fire_tier3_strategic_fortresses",T+"fire_tier3_swiftness_is_the_key_in_war"]}
lane_override.update({k:"wood_up" for k in [T+"wood_tier2_government_controlled_granaries",
    T+"wood_tier2_disaster_relief_systems",T+"wood_tier3_agricultural_garrisons",T+"wood_tier1_transverse_bulkheads",
    T+"wood_tier2_junks",T+"wood_tier2_permission_to_forage",
    # 농경 기술(풍구→관개, 농서→집약 경작)도 위로. 풍구의 선행(아래 농기구 공방)은 그대로라 아래에서 위로 잇는다.
    T+"wood_tier1_winnowing_machines",T+"wood_tier2_irrigation_systems",
    T+"wood_tier2_manual_of_farming_techniques",T+"wood_tier3_intensive_cultivation_techniques"]})


def lane(key):
    return lane_override.get(key,element(key))


def depth(key):
    return 0 if not nodes[key]["requires"] else 1+max(depth(k) for k in nodes[key]["requires"])


# 줄기에는 놓지 않는다: 가지가 줄기를 떠나는 자리(그림에서 고름)부터 쓴다. 화는 금과 갈라진 곳부터.
branch_starts={"water":(110,480),"earth":(260,700),"wood":(420,880),"metal":(480,420),"fire":(480,420),
    "wood_up":(480,420)}
routes={}
for el,tip in branch_tips.items():
    route=path_to(*tip)
    route=route[int(np.argmin(np.sum((route-branch_starts[el])**2,axis=1))):]
    if routes:
        others=np.concatenate(list(routes.values()))
        shared=np.array([np.min(np.sum((others-pt)**2,axis=1))<30**2 for pt in route])
        if shared.any():
            route=route[max(0,int(np.where(shared)[0].max())-5):]

    routes[el]=route

# 계열의 땅: 잔가지까지(옅은 먹 포함) 각 계열 길에서 먹을 따라 가장 가까운 칸.
ink_mask=grid>.06
for x0,y0,x1,y1 in [(0,0,480,95),(845,0,1100,100),(1770,0,1920,80),(900,945,1020,1080)]:
    ink_mask[y0//4:(y1+3)//4,x0//4:(x1+3)//4]=False

# 꽃 칸(사방 64)과 왼쪽 이름표(88)가 화면 안에 들어야 캔버스가 받는다.
ink_mask[:18,:]=ink_mask[-18:,:]=False
ink_mask[:,:23]=ink_mask[:,-18:]=False


def geodesic(seeds,mask):
    """seeds: (x,y,label) 화면 좌표. mask 안에서만 먹 비용으로 퍼진다."""
    far=np.full(grid.shape,np.inf)
    label=np.full(grid.shape,-1,dtype=int)
    queue=[]

    for x,y,l in seeds:
        gx,gy=int(x)//4,int(y)//4
        if far[gy,gx]>0:
            far[gy,gx]=0
            label[gy,gx]=l
            heappush(queue,(0.,gx,gy))

    while queue:
        d,x,y=heappop(queue)
        if d!=far[y,x]:
            continue
        for dx,dy in ((1,0),(-1,0),(0,-1),(0,1),(1,1),(-1,-1),(-1,1),(1,-1)):
            nx,ny=x+dx,y+dy
            if 0<=nx<480 and 0<=ny<270 and mask[ny,nx]:
                v=d+(cost[ny,nx]+cost[y,x])*(.7071 if dx and dy else .5)*4
                if v<far[ny,nx]:
                    far[ny,nx]=v
                    label[ny,nx]=label[y,x]
                    heappush(queue,(v,nx,ny))

    return far,label


# 먹(잔가지 포함) 칸마다 가장 가까운 계열 길과 그 길 위 위치(뿌리 쪽부터 잰 길이), 길에서 떨어진 거리.
iy,ix=np.where(ink_mask)
# 먹 굵기: 28 화소 상자 평균. 큰 가지 몸통은 높고 잔가지는 낮다.
thick_map=np.asarray(Image.fromarray(np.uint8(grid*255)).filter(ImageFilter.BoxBlur(3)),dtype=float)/255
thick=thick_map[iy,ix]
cand=np.stack((ix*4+2,iy*4+2),axis=1)
best_lat=np.full(len(cand),np.inf)
best_el=np.full(len(cand),-1)
best_s=np.zeros(len(cand))
elements=list(routes)

for e,el in enumerate(elements):
    route=routes[el]
    along=np.r_[0,np.cumsum(np.hypot(*np.diff(route,axis=0).T))]
    for i in range(0,len(cand),4096):
        part=cand[i:i+4096]
        gap=np.hypot(*(part[:,None,:]-route[None]).transpose(2,0,1))
        j=np.argmin(gap,axis=1)
        lat=gap[np.arange(len(part)),j]
        better=lat<best_lat[i:i+4096]
        best_lat[i:i+4096][better]=lat[better]
        best_el[i:i+4096][better]=e
        best_s[i:i+4096][better]=(along[j]/along[-1])[better]

# 계열 안: 선행 깊이마다 가지 길이를 나눠 준다(기법이 많은 깊이에 더 길게). 자식은 늘 부모보다 바깥 구간이다.
# 한 구간 안의 기법은 큰 가지 위와 거기서 뻗은 잔가지(길에서 50~200 떨어진 먹) 위로 번갈아 놓는다.
if os.environ.get("REFORM_LANE_DEBUG"):
    view=Image.new("RGB",(480,270),"white")
    px=view.load()
    colors=[(48,112,160),(176,128,48),(48,128,64),(96,104,112),(192,48,48),(120,200,80)]

    for (x,y),e,l in zip(cand,best_el,best_lat):
        c=colors[e]
        px[x//4,y//4]=c if l<320 else (200,200,200)

    view.resize((1440,810)).save(os.environ["REFORM_LANE_DEBUG"])
    raise SystemExit

# 표식(지름 40) 사이 최소 간격. 붙어 보이지 않게 넉넉히.
MIN_GAP=80
chosen_at={}
placed=[]

for e,el in enumerate(elements):
    keys=[k for k in nodes if lane(k)==el]
    # 줄기(뿌리에서 이 가지 시작점까지)와 굵은 몸통 위에는 놓지 않는다.
    begin=routes[el][0]
    mine=(best_el==e)&(best_lat<320)&(best_s>.02)&(dist[iy,ix]>dist[begin[1]//4,begin[0]//4])&(thick<.55)

    # 계열 안에서 선행으로 이어진 묶음(서로 독립이라 동시에 열 수 있다)마다 가지 한 구간을 크기만큼 준다.
    group={k:k for k in keys}

    def top(k):
        while group[k]!=k: k=group[k]
        return k

    for k in keys:
        for r in nodes[k]["requires"]:
            if r in group: group[top(k)]=top(r)

    bundles={}
    for k in keys: bundles.setdefault(top(k),[]).append(k)
    bundles=sorted(bundles.values(),key=lambda ks:-len(ks))

    # 자리: 이 가지 몫 먹 안에서 서로 가장 멀리 떨어지는 칸을 기법 수만큼(잔가지 다발까지 고르게 덮는다).
    pool=np.where(mine)[0]
    # 다른 계열이 이미 놓은 표식과 MIN_GAP 안쪽 칸은 처음부터 뺀다(첫 자리도 겹치지 않게).
    if placed:
        gap_placed=np.min(np.hypot(*(cand[pool][:,None,:]-np.array(placed)[None]).transpose(2,0,1)),axis=1)
        pool=pool[gap_placed>=MIN_GAP]

    picks=[pool[int(np.argmin(best_s[pool]))]]
    far=np.hypot(*(cand[pool]-cand[picks[0]]).T)

    # 가지 길에서 먼 만큼 깎아 잔가지 끝으로만 쏠리지 않게 한다. 토(환관 등)는 큰 가지 가까이로 세게 당긴다.
    pull=best_lat[pool]*(1.1 if el=="earth" else .35)
    while len(picks)<len(keys):
        k=int(np.argmax(np.where(far>=MIN_GAP,far-pull,-np.inf)))
        picks.append(pool[k])
        far=np.minimum(far,np.hypot(*(cand[pool]-cand[pool[k]]).T))

    # 뿌리 쪽부터 줄 세운 자리에, 묶음(큰 것부터)마다 선행 깊이 순으로 차례로 앉힌다.
    picks=sorted(picks,key=lambda i:best_s[i])
    sequence=[]
    for ks in bundles:
        sequence+=sorted(ks,key=lambda k:(depth(k),k))

    for key,i in zip(sequence,picks):
        chosen_at[key]=cand[i]
        placed.append(cand[i])

records=[]
positions={}
for key,node in nodes.items():
    chosen=chosen_at[key]
    cx,cy=map(int,chosen)
    positions[key]=chosen
    records.append(dict(Key=key,Name=node["name"],Position=[cx-17,cy-17],Requires=node["requires"],
        Order=float(order[cy,cx])))

_,regions=travel(list(positions.values()))
# 줄기(어느 계열 가지도 갈라지기 전)는 늘 다 칠한다. 갈라진 뒤의 가지와 잔가지만 기법 몫으로 나눠 열 때 짙어진다.
gy_,gx_=np.mgrid[0:270,0:480]
cells=np.stack((gx_.ravel()*4+2,gy_.ravel()*4+2),axis=1)

# 칸마다 가장 가까운 계열 길을 찾고, 그 길의 시작점보다 뿌리에서 먼(먹을 따라) 칸만 가지로 본다.
near_gap=np.full(len(cells),np.inf)
near_branch=np.zeros(len(cells))
flat_dist=dist.ravel()

for route in routes.values():
    begin=dist[route[0][1]//4,route[0][0]//4]
    for i in range(0,len(cells),8192):
        part=cells[i:i+8192]
        gap=np.hypot(*(part[:,None,:]-route[None]).transpose(2,0,1))
        j=np.argmin(gap,axis=1)
        g=gap[np.arange(len(part)),j]
        closer=g<near_gap[i:i+8192]
        near_gap[i:i+8192][closer]=g[closer]

        # 시작점에서 먹 길이로 약 100 화소(25 칸)에 걸쳐 0→1: 줄기와 가지 경계가 칼자국처럼 보이지 않게.
        ramp=np.clip((flat_dist[i:i+8192]-begin)/25,0,1)*((j>len(route)*.03)&(g<230))
        near_branch[i:i+8192][closer]=ramp[closer]

on_branch=near_branch
branch_area=on_branch.reshape(270,480).repeat(4,axis=0).repeat(4,axis=1)


# 기법 몫을 칼로 자르듯 나누면, 연 기법과 닫힌 이웃의 경계에서 가지 먹이 뚝 끊긴다.
# 몫을 흐려 섞인 비율(w)로 나누고, 먹은 곱셈으로 겹치게 한다: 칸마다 다 열면 원래 먹이 된다.
def soften(plane, sigma=8):
    k=np.exp(-.5*(np.arange(-3*sigma,3*sigma+1)/sigma)**2)
    k/=k.sum()
    r=len(k)//2

    for axis in (0,1):
        padded=np.pad(plane,[(r,r) if a==axis else (0,0) for a in (0,1)],mode="edge")
        plane=sum(w*np.take(padded,range(j,j+plane.shape[axis]),axis=axis) for j,w in enumerate(k))

    return plane


shares=[soften((regions==index).astype(float)) for index in range(len(records))]
total=np.maximum(sum(shares),1e-6)
up=lambda plane: plane.repeat(4,axis=0).repeat(4,axis=1)

# 다 닫혔을 때의 먹 비(T): 열면 1-(1-먹)을 T^w 로 나눈 만큼 짙어진다.
faded=density*(1-.76*branch_area)
# 가지 원화는 옅은 담묵이 많아, 열어도 원래 농도로는 칠한 티가 안 난다. 연 가지는 원화보다 짙게(농묵) 칠한다.
opened=density+((1-(1-density)**2.5)-density)*branch_area
whole=np.where(branch_area>0,(1-opened)/np.maximum(1-faded,1e-6),1)
closed=np.zeros_like(density)

for index,rec in enumerate(records):
    if rec["Requires"]:
        closed+=up(shares[index]/total)

# 1-(1-opened)/T^closed 를 나눗셈 없이(먹이 꽉 찬 칸의 0/0 을 피한다).
closed=np.clip(closed,0,1)
base=np.where(branch_area>0,1-(1-opened)**(1-closed)*(1-faded)**closed,density)
for index,rec in enumerate(records):
    if not rec["Requires"]:
        continue
    share=up(shares[index]/total)
    mask=(share>.02)&(density>.012)&(branch_area>0)
    if not mask.any():
        continue
    y,x=np.where(mask)
    box=[max(0,int(x.min())-12),max(0,int(y.min())-12),min(1920,int(x.max())+13),min(1080,int(y.max())+13)]
    x0,y0,x1,y1=box
    sl=np.s_[y0:y1,x0:x1]
    lift=np.where(mask[sl],1-whole[sl]**share[sl],0)
    ink(f"branch-{index:02}",lift,order[sl],grain[sl],(power(x1-x0),power(y1-y0)))
    rec.update(Branch=[x0,y0,x1-x0,y1-y0],BranchOrder=[float(order[mask].min()),float(order[mask].max())])

ink("tree-ink",base,order,grain,(2048,1024))

sheet=Image.open(art_folder/"plum-blossoms.png").convert("RGBA")


@lru_cache(maxsize=120)
def blossom(seed,stage):
    row=seed%2
    w,h=sheet.size
    part=sheet.crop((round(stage*w/5),round(row*h/2),round((stage+1)*w/5),round((row+1)*h/2)))

    return part.rotate((seed%7-3)*7,Image.Resampling.BICUBIC,expand=True).resize((96,96),Image.Resampling.LANCZOS)


stamp_sheet = Image.open(art_folder/"technique-stamps.png").convert("L")
row_edges = [0,151,295,445,594,731,856,988,1096,1190]
column_edges = [
    [0,139,277,411,533,668,804,932,1061,1191,1322],
    [0,132,276,408,531,665,795,932,1063,1193,1322],
    [0,140,271,398,527,652,791,936,1065,1189,1322],
    [0,145,253,399,534,658,805,927,1060,1186,1322],
    [0,133,267,397,532,664,793,927,1058,1190,1322],
    [0,134,264,396,529,661,786,923,1052,1189,1322],
    [0,140,268,391,528,660,792,916,1058,1190,1322],
    [0,128,263,396,529,655,794,926,1061,1190,1322],
    [0,132,286,413,544,660,795,925,1059,1185,1322],
]
board = Image.new("RGB",(1120, ((len(records)+7)//8)*90),"#ebe8e0")
board_draw = ImageDraw.Draw(board)

# 토(행정 개혁, 환관 줄)는 금갈색이면 세력 고유 기법의 금빛 표식과 헷갈려 보라로 둔다.
colors={"earth":"#6e4a8c","fire":"#9c383b","metal":"#6c747d","water":"#416982","wood":"#507657"}
for index,(rec,node) in enumerate(zip(records,nodes.values())):
    suffix=f"{index:02}"
    tone=colors[rec["Key"].split("_tech_")[1].split("_")[0]]
    marker=blank(96,96)
    d=ImageDraw.Draw(marker)
    d.ellipse((9,9,87,87),fill="#f1ede3",outline=tone,width=4)
    d.arc((16,16,80,80),22,310,fill=tone,width=2)
    row,col = divmod(index,10)
    edges = column_edges[row]
    tile = stamp_sheet.crop((edges[col],row_edges[row],edges[col+1],row_edges[row+1]))
    mask = tile.point(lambda v: max(0, min(255, (246-v)*255//215)))
    mask = mask.crop(mask.getbbox())
    emblem = Image.new("RGBA",mask.size,tone)
    emblem.putalpha(mask)
    emblem.save(icons/f"{index+1:02}-{rec['Name'].strip()}.png")
    emblem.thumbnail((61,61),Image.Resampling.LANCZOS)
    marker.alpha_composite(emblem,((96-emblem.width)//2,(96-emblem.height)//2))
    bx,by = index%8*140,index//8*90
    thumb=marker.resize((48,48),Image.Resampling.LANCZOS)
    board.paste(thumb,(bx+46,by+4),thumb)
    lettering(board_draw,(bx+70,by+67),rec["Name"].strip(),min(15,135//max(1,len(rec["Name"].strip()))),"#292825")

    for prefix in ("available","focus","ready","muted"):
        art=marker.copy()
        if prefix=="focus":
            ImageDraw.Draw(art).ellipse((3,3,93,93),outline="#d39c49",width=4)
        if prefix=="muted":
            art.putalpha(art.getchannel("A").point(lambda a:a*2//5))

        if prefix in ("ready","muted"):
            cell=blank(64,64)
            cell.alpha_composite(art.resize((48,48),Image.Resampling.LANCZOS),(8,0))
            art=cell

        write(f"{prefix}-{suffix}",art,(128,128) if prefix in ("available","focus") else None)

    for prefix,fg,bg in [("label","#fbf3dd","#302b29"),("label-inactive","#595654","#e6e1d8")]:
        label=blank(128,96)
        dr=ImageDraw.Draw(label)
        name=rec["Name"].strip()
        cut=(len(name)+1)//2
        rows=[name] if len(name)<=4 else [name[:cut],name[cut:]]
        size=min(26,int(110/max(measure(row,1) for row in rows)))
        half=19 if len(rows)==1 else 32
        dr.polygon([(4,48-half),(115,48-half),(125,48),(115,48+half),(4,48+half)],fill=bg)
        dr.line((5,49-half,112,49-half),fill="#ad9876",width=2)
        for j,row in enumerate(rows):
            lettering(dr,(61,48+(j-(len(rows)-1)/2)*29),row,size,fg)
        write(f"{prefix}-{suffix}",label,(128,128))

    kit=blank(256,256)
    full=blank(128,128)
    parts=[]

    # 표식과 둘레의 매화 여섯 송이. 화면을 다시 열어도 같은 송이가 같은 위치에 남는다.
    cx,cy=map(int,positions[rec["Key"]])
    # 화면 가장자리 기법도 같은 128 칸을 보도록 바깥은 빈 종이로 채워 자른다.
    nearby=np.pad(density,64)[cy:cy+128,cx:cx+128]
    by,bx=np.where(nearby>.18)
    bloom_sites=np.column_stack((bx,by))
    bloom_sites=bloom_sites[np.all((bloom_sites>=20)&(bloom_sites<=108),axis=1)]
    separation=np.sum((bloom_sites-64)**2,axis=1)

    for i in range(7):
        angle=i*2.4+index*.17
        # 표식은 다른 표식과 같은 40 화소(96 칸 중 78 이 원)로 맞춘다.
        w=49 if i==0 else int(rng.integers(27,41))
        x=64-w//2 if i==0 else round(64+42*math.cos(angle)-w/2)
        y=64-w//2 if i==0 else round(64+37*math.sin(angle)-w/2)

        # 각 행의 높이를 실제 조각 크기만큼 확보한다.
        if i and len(bloom_sites):
            target=np.array([x+w/2,y+w*.75])
            best=np.argmin(np.sum((bloom_sites-target)**2,axis=1)+9*np.maximum(0,19-np.sqrt(separation))**2)
            site=bloom_sites[best]
            x,y=map(int,np.clip(site-[w/2,w*.75],0,128-w))
            separation=np.minimum(separation,np.sum((bloom_sites-site)**2,axis=1))

        sy=sum(int(p[3]) for p in parts)
        if sy+w>kit.height:
            expanded=blank(256,512)
            expanded.paste(kit)
            kit=expanded

        for stage in range(5):
            piece=(marker if i==0 else blossom(index*13+i,stage)).resize((w,w),Image.Resampling.LANCZOS)
            kit.paste(piece,(stage*w,sy))

        if i:
            full.alpha_composite(piece,(x,y))
        else:
            mark=(piece,(x,y))

        parts.append([x,y,w,w,0,sy,1 if i==0 else .55,1 if i==0 else i*.045,.5,.5,0,1.571])

    # 꽃 셰이더와 open 그림 모두 나중 조각이 위에 온다. 표식을 맨 뒤로 보내 꽃 위에 보이게 한다.
    full.alpha_composite(*mark)
    parts=parts[1:]+parts[:1]
    cx,cy=positions[rec["Key"]].astype(int)
    rec.update(Bloom=[int(cx)-64,int(cy)-64,128,128],Parts=parts,Kit=list(kit.size))
    write("bloom-"+suffix,kit)
    write("open-"+suffix,full)

    # 글은 위 450 줄 안에서 끝난다. 그 칸만 싣는다(화면 296x366).
    detail=blank(364,450)
    dr=ImageDraw.Draw(detail)

    # 설명창 머리 먹(화면 81~273) 안에 들도록 위로 올리고 아이콘을 키운다.
    # 붓 획 왼쪽 결이 성긴 곳을 피해 글은 90 부터 놓는다.
    detail.alpha_composite(marker.resize((46,46)),(86,96))
    lettering(dr,(142,119),rec["Name"],22,"#ffefd0","lm")
    dr.line((90,156,343,156),fill="#ae8c61")
    lines=[]

    # 원작 효과 줄(설치물·마름쇠·연막 등)은 8 리메이크에 없으므로 싣지 않는다. 실제 효과는 화면이 따로 쓴다.
    for paragraph in [node["description"],
        "선행 기법  "+(" · ".join(nodes[k]["name"] for k in rec["Requires"]) or "없음")]:
        line=""
        for char in paragraph:
            if measure(line+char,16)>250:
                lines.append(line)
                line=""

            line+=char

        lines.extend([line,""])

    for row,line in enumerate(lines):
        lettering(dr,(90,172+row*20),line,16,"#ece1cb","lm")
    # 상태 줄(화면 y = 400 + DetailExtra)은 글 끝 빈 줄 바로 다음에 온다. 글자 그림은 화면에서 0.813 배.
    rec["DetailExtra"]=round(64+(162+len(lines)*20)*.813-400)
    rec["PanelHeight"]=272+rec["DetailExtra"]
    write("detail-"+suffix,detail,(512,512))

write("hit",blank(4,4))
for role,word in [("governor","건의"),("ruler","개방")]:
    for state,bg in [("active","#693832"),("hover","#925148"),("down","#452925")]:
        button=blank(260,80)
        dr=ImageDraw.Draw(button)
        for inset,fill in [(2,"#362c29"),(5,"#bb9a68"),(7,bg)]:
            l,t,r,b=inset,inset,259-inset,79-inset
            dr.polygon([(l+16,t),(r-16,t),(r,t+16),(r,b-16),(r-16,b),(l+16,b),(l,b-16),(l,t+16)],fill=fill)

        for x in (31,229):
            dr.polygon([(x,35),(x+4,40),(x,45),(x-4,40)],fill="#d2b984")
        lettering(dr,(130,40+(2 if state=="down" else 0)),word,36,"#fff2d6")
        write(f"unlock-{role}-{state}",button,(256,128))

# 개방서 권수 도장: 붉은 인주가 고르지 않게 묻은 네모 인장. 숫자는 화면에서 그 가운데에 얹는다.
seal_noise=texture(128,128)
yy,xx=np.mgrid[0:128,0:128]
edge=np.minimum.reduce([xx-12,115-xx,yy-12,115-yy])+(seal_noise-.5)*9
ink_body=np.clip(edge/2.5,0,1)
inner=np.minimum.reduce([xx-22,105-xx,yy-22,105-yy])
ink_body*=np.where((inner>-3)&(inner<0),.18,1)
speckle=rng.random((128,128))
ink_body*=np.where(speckle<.05,.45,1)*(.82+.18*seal_noise)
seal=np.zeros((128,128,4),np.uint8)
seal[...,0],seal[...,1],seal[...,2]=158,38,34
seal[...,3]=np.uint8(np.clip(ink_body,0,1)*235)
seal=Image.fromarray(seal,"RGBA").rotate(-4,Image.Resampling.BICUBIC)
write("book-seal",seal)
guide=blank(260,342)
dr=ImageDraw.Draw(guide)
dr.polygon([(5,5),(240,5),(255,20),(255,337),(19,337),(5,323)],fill="#272627",outline="#ac9269",width=2)
dr.rectangle((24,28,28,55),fill="#ae5049")
lettering(dr,(39,42),"기법 개방",26,"#f4e9d5","lm")

for y,title,lines in [(92,"개방서",["공방 연구 1,000점마다","개방서 한 권을 얻습니다."]),
    (216,"평정",["군주는 직접 개방합니다.","태수와 도독은 주군에게","개방을 건의할 수 있습니다."])]:
    dr.line((25,y-18,232,y-18),fill="#716453")
    lettering(dr,(25,y),title,19,"#dcc398","lm")
    for i,line in enumerate(lines):
        lettering(dr,(25,y+33+i*24),line,16,"#eee7da","lm")

write("reform-guide",guide,(512,512))
y,x=np.mgrid[:128,:128]
r=np.hypot(x-64,y-64)

for frame in range(40):
    wave=(1-math.cos(frame*math.pi/20))/2
    pic=Image.new("RGBA",(128,128),(234,180,99,0))
    pic.putalpha(Image.fromarray(np.uint8(120*np.exp(-((r-37-wave*4)/6)**2)*(.5+.5*wave))))
    write(f"hover-{frame:02}",pic)

# 선행 연결선: 기법을 누르면 이름표 경로와 함께 보인다. 부모 표식 가장자리에서 자식 표식 가장자리까지 곧은 먹선.
for old in out.glob("link-*.g1t"):
    old.unlink()
for old in textures.glob("link-*.png"):
    old.unlink()
center={r["Key"]:np.array(r["Position"],float)+17 for r in records}

for i,rec in enumerate(records):
    links=[]
    for k,req in enumerate(rec["Requires"]):
        a_,b_=center[req],center[rec["Key"]]
        span=np.hypot(*(b_-a_))
        if span<50:
            links.append([0,0,0,0])
            continue

        u=(b_-a_)/span
        p0,p1=a_+u*22,b_-u*22
        x0,y0=np.floor(np.minimum(p0,p1)-4).astype(int)
        x1,y1=np.ceil(np.maximum(p0,p1)+4).astype(int)
        w,h=int(x1-x0),int(y1-y0)
        s=4
        big=Image.new("L",(w*s,h*s),0)
        ImageDraw.Draw(big).line([tuple((p0-[x0,y0])*s),tuple((p1-[x0,y0])*s)],fill=255,width=4*s)
        alpha=big.resize((w,h),Image.Resampling.LANCZOS)

        # 선은 자식 기법의 계열 색으로 진하게.
        tone=tuple(int(colors[element(rec["Key"])][c:c+2],16) for c in (1,3,5))
        line=Image.new("RGBA",(w,h),tone+(0,))
        line.putalpha(alpha)
        write(f"link-{i:02}-{k}",line,(min(1024,power(max(8,w//2))),min(1024,power(max(8,h//2)))))
        links.append([int(x0),int(y0),w,h])

    rec["Links"]=links

(out/"nodes.json").write_text(json.dumps(records,ensure_ascii=False),encoding="utf8")
pack_icons()

board.save(review/'기법표식-83종.png')

