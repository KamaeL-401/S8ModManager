"""기법 계통도 바탕과 표식, 개화 연출 및 조합 예시를 만든다."""
from pathlib import Path
from math import cos, sin, pi

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from build_titles import g1t

root = Path(__file__).resolve().parents[2]
assets = root / "src/scripting/managed/S8.Titles/assets"
preview = root / "docs/design/기법화면"
preview.mkdir(exist_ok=True)
template = (assets / "lineage-ceremony-rim.g1t").read_bytes()


def export(name, picture):
    data = g1t(picture, template)
    assert len(data) == 56 + picture.width * picture.height
    (assets / f"reform-{name}.g1t").write_bytes(data)


def ring(x, y, radius, count=8):
    return [(x + radius*cos((i+.5)*2*pi/count),
             y + radius*sin((i+.5)*2*pi/count)) for i in range(count)]


rng = np.random.default_rng(8)
y, x = np.mgrid[:512, :1024]
shade = 7*np.sin(x/130+y/63) - 16*((x-512)/512)**2 + rng.normal(0, 2, x.shape)
paper = Image.fromarray(np.clip(np.array([231, 216, 185])+shade[:,:,None], 0, 255).astype("uint8")).convert("RGBA")
export("paper", paper)
marks = []

for name, ink, metal in [
        ("locked", "#514d47", "#948975"), ("available", "#725438", "#dcc392"),
        ("selected", "#994423", "#ffdc80"), ("opened", "#536242", "#eed092")]:
    mark = Image.new("RGBA", (128, 128))
    d = ImageDraw.Draw(mark)
    for radius, fill in [(62, "#4b3427"), (59, metal), (55, ink)]:
        d.polygon(ring(64, 64, radius), fill=fill)
    d.line(ring(64, 64, 49)+ring(64, 64, 49)[:1], fill=metal, width=2)

    # 안쪽은 기법별 그림을 얹을 자리다.
    marks.append(mark)
    export(name, mark)

book = Image.new("RGBA", (128,128))
d = ImageDraw.Draw(book)
d.rounded_rectangle((20,29,105,98), 6, fill="#a77542", outline="#523728", width=4)
for i in range(8):
    d.rounded_rectangle((23+i*10,25,31+i*10,99), 3, fill="#dab87a", outline="#85603d")
for h in (40,81):
    d.line((21,h,104,h+2), fill="#7b392c", width=5)
export("book", book)

strip = Image.new("RGBA",(1024,128))
for i in range(8):
    d = ImageDraw.Draw(strip)
    cx, cy = 64+i*128, 64
    for j in range(5):
        angle = j*2*pi/5-pi/2
        petals = [(cx,cy)]
        for k in range(33):
            t = k*pi/32
            u = (1-cos(2*t))*(8+i*2.5)/2
            v = sin(2*t)*(1+.15*i)*6
            petals.append((cx+u*cos(angle)-v*sin(angle),cy+u*sin(angle)+v*cos(angle)))

        d.polygon(petals, fill="#e8be97", outline="#ad664b")

    d.ellipse((cx-4,cy-4,cx+4,cy+4), fill="#ffe1a0")

export("bloom",strip)

scene = paper.resize((1200,640))
d = ImageDraw.Draw(scene)
fontfile = "C:/Windows/Fonts/malgun.ttf"


def label(pos, word, size, color="#43372e", anchor="la"):
    d.text(pos,word,font=ImageFont.truetype(fontfile,size),fill=color,anchor=anchor)


label((48,26),"기법",44)
label((49,94),"평정    /    세력 기법",17)
scene.alpha_composite(book.resize((48,48)),(938,37))
label((991,48),"기법 개방서   1권",19)
d.line((48,131,1152,131),fill="#947954",width=2)
nodes = [(112,342),(351,237),(351,445),(608,194),(608,330),(608,489)]

for a,b in [(0,1),(0,2),(1,3),(1,4),(2,5)]:
    ax,ay = nodes[a]
    bx,by = nodes[b]
    route = []

    for i in range(65):
        t = i/64
        route.append((ax+(bx-ax)*t,ay+(by-ay)*t*t*(3-2*t)))

    d.line(route,fill="#80664a",width=7)
    d.line(route,fill="#b89e72",width=2)

for (cx,cy),state,word in zip(nodes,[3,2,1,0,0,0],["군정","수성","군량","성벽","망루","수송"]):
    scene.alpha_composite(marks[state].resize((78,78)),(cx-39,cy-39))
    label((cx,cy),word,19,"#fff2cd","mm")

d.rounded_rectangle((769,167,1152,552),8,fill="#eee4cd",outline="#a68b62",width=2)
label((800,201),"개방 가능",17,"#875136")
label((800,246),"수성",38)
label((800,338),"선행 기법     군정",21)
label((800,387),"후속 기법     성벽 · 망루",21)
label((800,462),"개방서         1권 → 0권",21)
label((48,590),"계통도 배치 예시 · 기법명은 임시 표기",16)
scene.convert("RGB").save(preview/"계통도.png")
