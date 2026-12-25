"""Compile the 65-city middle map from the stock 910 panes and the tested Jibei kit."""
import json
import sys
from pathlib import Path
import cv2
import numpy as np
from PIL import Image, ImageDraw, ImageFont

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "tools/scheme-title"))
from build_titles import g1t

SRC = ROOT / "out/city52"
KIT = SRC / "city52-art/game"
STOCK = SRC / "san8/UITexture2K"
OUT = ROOT / "out/Wind65"
OUT.mkdir(exist_ok=True)
(OUT / "png").mkdir(exist_ok=True)
GAME = OUT / "game"
GAME.mkdir(exist_ok=True)
template = (KIT / "area52.g1t").read_bytes()


def read(p):
    return json.loads(p.read_text(encoding="utf-8"))


def write(p, data):
    p.write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")


def stock(key):
    return Image.open(STOCK / f"910_prt_map_{key}.png").convert("RGBA")


reg = read(ROOT / "out/departure52/registration.json")
cities = {c["sprite"]:dict(name=c["city"], marker=c["marker"]) for c in reg["cities"][:51]}
cities[52] = dict(name="제북", marker=[1206,236], neighbours=[8,13])
layout = read(KIT / "place.json")
rows = read(HERE / "districts.json")
frames = {c["sprite"]:c["origin"] + list(stock(f'{c["sprite"]:02}').size) for c in reg["cities"][:51]}
frames[52] = layout["52"]
for n, name, donor, center, side, cut, links, bends in rows:
    cities[n] = dict(name=name,marker=center,neighbours=links,splitFrom=donor)
assert list(cities)==list(range(1,66))

for n in range(52,66):
    for b in cities[n]["neighbours"]:
        assert b in cities and (b<52 or n in cities[b]["neighbours"])


def decode(data):
    size = (2**(data[38]&15),2**(data[38]>>4))
    assert len(data)==56+size[0]*size[1]
    return Image.frombytes("RGBA", size, data[56:], "bcn", 3)


def emit(key, im, reuse=False):
    if reuse:
        data = (KIT / (key+".g1t")).read_bytes()
    else:
        padded = Image.new("RGBA",tuple(max(4,2**(d-1).bit_length()) for d in im.size))
        padded.paste(im)
        data = g1t(padded,template)

    decoded = decode(data).crop((0,0,*im.size))
    if key.startswith("area"):
        a = np.asarray(im)[:,:,3]
        b = np.asarray(decoded)[:,:,3]
        assert not np.any((a==0)&(b>0)) and not np.any((a==255)&(b<255)),key

    assert decoded.getchannel("A").getbbox(),key
    im.save(OUT / "png" / (key+".png"))
    (GAME / (key+".g1t")).write_bytes(data)

    return decoded


def distance(mask):
    return cv2.distanceTransform(mask.astype("uint8"),cv2.DIST_L2,5)


def signed(mask):
    return distance(mask)-distance(~mask)


def profile(kind):
    # Sample actual glow falloff on stock Jiaozhi, excluding empty distance bins.
    sd = np.rint(signed(np.array(stock("51"))[:,:,3]>127)*2)
    a = np.array(stock(kind+"_51"))
    keys = [i for i in range(-18,49) if np.any(sd==i)]

    return np.array(keys)/2,np.array([np.median(a[sd==i],axis=0) for i in keys])


profiles = {kind:profile(kind) for kind in ("cursor","outline")}


def contour(sd,kind):
    k,v=profiles[kind]
    return np.stack([np.interp(sd,k,b) for b in v.T],axis=2).astype("uint8")


areas = {n:stock(f"{n:02}") for n in range(1,52)}
for n in (8,13,52):
    frames[n]=layout[str(n)]
    for kind in ("area","cursor","outline"):
        key=f"{kind}{n}"
        size=layout[str(n)][2:]
        p=KIT/(key+".png")
        im=Image.open(p) if p.exists() else decode((KIT/(key+".g1t")).read_bytes())
        decoded=emit(key, im.crop((0,0,*size)),True)
        if kind=="area":
            areas[n]=decoded

edge = Image.open(KIT/"edge.png").convert("RGBA")
inner = Image.new("RGBA",edge.size)
for parent in sorted({r[2] for r in rows}):
    x,y,w,h=frames[parent]
    original=np.array(areas[parent])
    yy,xx=np.indices((h,w))
    owner=np.full((h,w),parent,np.uint8)
    land=original[:,:,3]>127
    group=[parent]

    for n,_,donor,_,side,cut,_,_ in rows:
        if donor!=parent: continue
        group.append(n)

        # The control points are in stock pane space. Subpixel ripples keep
        # the new internal seams close to the irregular stock district lines.
        u,v=(yy+y,xx+x) if side in "EW" else (xx+x,yy+y)
        a,b=np.array(cut).T
        if side in "EW": a,b=b,a
        assert np.all(np.diff(a)>0)
        seam=np.interp(u,a,b)+.95*np.sin(u*.55+n)+.55*np.sin(u*1.22)
        keep=v>=seam if side in "ES" else v<seam
        owner[keep & (owner==parent)]=n

    # Resolve slivers from concave coastal masks to the nearest main piece.
    cores={}
    for n in group:
        _,labels,stats,_=cv2.connectedComponentsWithStats((land & (owner==n)).astype("uint8"))
        cores[n]=labels==1+np.argmax(stats[1:,-1])

    near=np.stack([distance(~cores[n]) for n in group])
    owner=np.array(group)[near.argmin(0)]
    total=np.zeros((h,w),int)

    for n in group:
        mask=land & (owner==n)
        mx,my=cities[n]["marker"]
        assert mask[my-y,mx-x],(n,"marker")
        _,_,stats,_=cv2.connectedComponentsWithStats(mask.astype("uint8"))
        assert len(stats)==2,(n,stats[1:,-1])
        area=original.copy()
        area[owner!=n,3]=0
        total+=area[:,:,3]
        sd=signed(mask)
        box=(0,0,w,h)

        if n!=parent:
            l,t,r,b=Image.fromarray(area[:,:,3]).getbbox()
            box=(max(0,l-8),max(0,t-8),min(w,r+8),min(h,b+8))

        l,t,r,b=box
        frames[n]=layout[str(n)]=[x+l,y+t,r-l,b-t]
        areas[n]=emit(f"area{n}",Image.fromarray(area).crop(box))
        for kind in profiles:
            emit(f"{kind}{n}",Image.fromarray(contour(sd,kind)).crop(box))

    assert np.array_equal(total,original[:,:,3])
    # Native province borders, coasts and gates remain untouched.
    d=np.sort(np.stack([distance(owner!=n) for n in group]),axis=0)[1]-.5
    line=np.zeros((h,w,4),np.uint8)
    line[:,:,:3]=np.where((d<=.55)[:,:,None], [215,211,198],[43,36,29])
    line[:,:,3]=np.clip(2.35-d,0,1)*original[:,:,3]*.81
    inner.alpha_composite(Image.fromarray(line),(x-103,y-5))

inner.alpha_composite(edge)
edge=emit("edge",inner)

road=stock("base_m_road")
x,y=np.array(cities[8]["marker"])-reg["road"]
sample=np.array(road)[y-12:y+13,x-12:x+13]
yy,xx=np.mgrid[-12:13,-12:13]
rr=np.hypot(xx,yy)
radial=np.array([np.median(sample[(abs(rr-r)<.75)&(abs(xx)<=abs(yy))],axis=0) for r in range(13)])
radial[-1,3]=0
dot=Image.fromarray(np.stack([np.interp(rr,range(13),v) for v in radial.T],2).astype("uint8"))
roads={52:emit("road52",decode((KIT/"road52.g1t").read_bytes()).crop((0,0,*layout["road52"][2:])),True)}

for n,_,_,center,_,_,links,bends in rows:
    points=[center,*bends.values(),*[cities[int(b)]["marker"] for b in bends]]
    lo=np.min(points,axis=0)-14
    size=np.max(points,axis=0)-lo+15
    layer=Image.new("RGBA",tuple(size*4))
    pen=ImageDraw.Draw(layer)
    t=np.linspace(0,1,100)[:,None]

    for width,color in [(11,(82,72,54,65)),(8,(89,78,60,190)),(5,(255,244,219,255))]:
        for b,bend in bends.items():
            assert int(b) in links
            end=cities[int(b)]["marker"]
            path=(1-t)**2*center+2*t*(1-t)*bend+t*t*end

            # Keep the native junction rim visible.
            path=path[np.linalg.norm(path-end,axis=1)>7]
            pen.line([tuple(q) for q in np.rint((path-lo)*4).astype(int)],color,width*4,joint="curve")

    if not bends:
        a,b=np.array(center)-reg["road"]
        assert np.array(road)[b-3:b+4,a-3:a+4,3].max()>200,n

    layer=layer.resize(tuple(size),Image.Resampling.LANCZOS)
    layer.alpha_composite(dot,tuple(center-lo-12))
    roads[n]=emit(f"road{n}",layer)
    layout[f"road{n}"]=lo.tolist()+size.tolist()

write(GAME/"place.json",layout)
for n,c in cities.items():
    c["frame"]=frames[n]
    c["override"]=str(n) in layout

write(GAME/"cities-map.json",dict(canvas=reg["canvas"],cityCount=65,cities=cities))
assert len(set(c["name"] for c in cities.values()))==65
for n,im in areas.items():
    x,y,w,h=frames[n]
    assert im.size==(w,h)
    mx,my=cities[n]["marker"]
    assert im.getpixel((mx-x,my-y))[3]>127,n


def render():
    im=stock("base_m")
    for n,p in areas.items():
        rgba=np.array(p)
        tint=(.49,1.03,.95) if n>=52 else (.84,.81,.75)
        rgba[:,:,:3]=np.clip(rgba[:,:,:3]*tint,0,255)
        rgba[:,:,3]=rgba[:,:,3]*.91
        im.alpha_composite(Image.fromarray(rgba),frames[n][:2])

    im.alpha_composite(edge,layout["edge"][:2])
    im.alpha_composite(road,reg["road"])
    for n,p in roads.items():
        im.alpha_composite(p,layout[f"road{n}"][:2])

    return im


def font(size):
    return ImageFont.truetype("C:/Windows/Fonts/malgunbd.ttf",size)


im=render()
# Inspection marks and names are confined to the preview.
draw=ImageDraw.Draw(im)
occupied=[]

for n,c in cities.items():
    x,y=c["marker"]
    occupied.append((x-9,y-9,x+9,y+9))
    if n>=52:
        draw.ellipse((x-10,y-10,x+10,y+10),fill="#183c38",outline="#ffe3a2",width=2)
        draw.polygon([(x,y-6),(x+6,y),(x,y+6),(x-6,y)],fill="#ffe3a2")


def overlap(a,b):
    return max(0,min(a[2],b[2])-max(a[0],b[0]))*max(0,min(a[3],b[3])-max(a[1],b[1]))


for n in [*range(52,66),*range(1,52)]:
    x,y=cities[n]["marker"]
    tag=cities[n]["name"]
    f=font(19 if n>=52 else 15)
    options=[]
    offsets={53:(-14,20),58:(31,-12),60:(0,22),62:(-34,0),63:(-28,-18),64:(-27,-20),61:(-28,14),57:(32,-7),56:(-33,0)}

    for dx,dy in [offsets.get(n,(0,-23)),(0,-23),(0,21),(-33,-2),(33,-2),(-20,-23),(20,-23),(-20,21),(20,21),(-34,18),
        (34,-19)]:
        pt=(x+dx,y+dy)
        rect=draw.textbbox(pt,tag,font=f,anchor="mm",stroke_width=3)
        options.append((sum(overlap(rect,q) for q in occupied),len(options),pt,rect))

    collision,_,pt,rect=min(options)
    assert not collision,(n,collision)
    draw.text(pt,tag,font=f,anchor="mm",fill="#ffe4a2" if n>=52 else "#f4eee1",stroke_width=2,stroke_fill="#181a18")
    occupied.append(rect)

im.crop((66,0,1640,1080)).convert("RGB").save(OUT/"Wind65.png")

# Check the actual BC3 textures at runtime frame sizes.
sheet=Image.new("RGB",(1560,7*172),"#22272a")
pen=ImageDraw.Draw(sheet)
for n in range(52,66):
    col,row=divmod(n-52,7)
    x,y=col*780,row*172
    pen.rectangle((x+3,y+3,x+776,y+168),fill="#303537")
    pen.text((x+52,y+63),str(n),font=font(16),anchor="mm",fill="#bdb69d")
    pen.text((x+52,y+91),cities[n]["name"],font=font(23),anchor="mm",fill="#ffe4a2")
    a=areas[n]
    assert cv2.connectedComponents((np.array(a)[:,:,3]>127).astype("uint8"))[0]==2,n

    for i,k in enumerate(("area","cursor","outline")):
        img=decode((GAME/f"{k}{n}.g1t").read_bytes()).crop((0,0,*a.size))
        assert img.getchannel("A").getextrema()==(0,255),(k,n)
        img.thumbnail((214,150),Image.Resampling.LANCZOS)
        sheet.paste(img,(x+214+i*222-img.width//2,y+86-img.height//2),img)

sheet.save(OUT/"Wind65-layers.png")

from passes import build_passes

passes = build_passes(ROOT, OUT, road, reg["road"], cities, render(), emit, font)
write(GAME/"passes-map.json", passes)
