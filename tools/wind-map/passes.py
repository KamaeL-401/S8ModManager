"""Match 13PK names to the gates already painted into the 910 road pane."""
import json

import numpy as np
from PIL import Image, ImageDraw


# 13PK message index, name, 8RE road endpoints, gate centre, caption offset.
# Yangping sits on the shared western approach to Hanzhong.
SITES = [
    (570, "호관",   [10, 5],  (1027, 214), (0, -26)),
    (571, "호로관", [18, 14], (1009, 303), (20, 24)),
    (572, "함곡관", [19, 18], (920, 312),  (-8, -25)),
    (573, "동관",   [20, 19], (832, 321),  (-12, -25)),
    (574, "무관",   [20, 32], (797, 357),  (0, 25)),
    (575, "양평관", [25],     (630, 422),  (27, -27)),
    (576, "가맹관", [29, 25], (544, 458),  (-18, -24)),
    (577, "면죽관", [27, 29], (450, 552),  (41, 8)),
]


def selection():
    # Hollow centre leaves the native battlements and opening visible.
    y, x = np.indices((128, 128), dtype=float)
    dx = np.abs((x + .5) / 4 - 16) - 8
    dy = np.abs((y + .5) / 4 - 16) - 6.5
    d = np.hypot(np.maximum(dx, 0), np.maximum(dy, 0))
    knots = [0, .7, 1.2, 2.1, 2.9, 3.6, 6.6]
    colors = np.array([
        [75, 38, 7, 0], [75, 38, 7, 0], [75, 38, 7, 220],
        [255, 249, 181, 255], [255, 211, 80, 255],
        [219, 136, 27, 115], [219, 136, 27, 0],
    ])
    a = np.stack([np.interp(d, knots, c) for c in colors.T], axis=-1)

    return Image.fromarray(a.astype("uint8")).resize((32,32), Image.Resampling.BOX)


def build_passes(root, out, road, origin, cities, base, emit, font):
    sites = root / "out/tw-blender/regional/passes/sites.json"
    # Detect changes in the companion placement list without editing that project.
    source = None
    if sites.exists():
        records = json.loads(sites.read_text(encoding="utf-8"))
        source = {r["name"]: r["link"] for r in records}
        assert len(records) == len(source) == len(SITES)

    focus = emit("pass-cursor", selection())
    assert not focus.getchannel("A").crop((8,10,24,22)).getbbox()
    entries = []

    for msg, name, ends, (x,y), _ in SITES:
        link = "–".join(cities[i]["name"] for i in ends)
        if len(ends) == 1:
            link += " 서쪽 진입로"
        if source is not None:
            assert source[name] == link, (name, link)
        u, v = x-origin[0], y-origin[1]

        # Check the arch and white flanks in the original road AND final composite.
        for layer, a, b in [(road,u,v),(base,x,y)]:
            for dx in (-5,5):
                assert min(layer.getpixel((a+dx,b+1))) > 190, name
            assert max(layer.getpixel((a,b+3))[:3]) < 100, name

        frame = [x-16,y-16,32,32]
        entries.append(dict(message13=msg,name=name,cityIds=ends,link=link,
                            marker=[x,y],cursorFrame=frame))
        base.alpha_composite(focus,frame[:2])

    # Label only the inspection image. Render at 2x for Korean text clarity.
    box = (370,132,1130,645)
    detail = base.crop(box).resize((1520,1026),Image.Resampling.LANCZOS)
    pen = ImageDraw.Draw(detail)

    def project(x,y):
        return (2*(x-box[0]),2*(y-box[1]))

    for i,c in cities.items():
        x,y=c["marker"]
        if not (box[0]+20<x<box[2]-20 and box[1]+10<y<box[3]-25):
            continue
        dx,dy={10:(-21,-14),5:(14,17),18:(-1,18),19:(12,17),
               20:(0,-18),57:(28,0),25:(15,17),26:(-25,0)}.get(i,(0,17))
        pen.text(project(x+dx,y+dy),c["name"],font=font(25),anchor="mm",
                 fill="#fff8e8",stroke_width=3,stroke_fill="#302b24")

    for _,name,_,(x,y),(dx,dy) in SITES:
        px,py=project(x+dx,y+dy)
        half=16*len(name)+8
        pen.rounded_rectangle((px-half,py-22,px+half,py+22),radius=6,
                              fill="#2b2924",outline="#e4bd6c",width=2)
        pen.text((px,py-2),name,font=font(29),anchor="mm",fill="#ffe6a2")

    detail.convert("RGB").save(out/"Wind65-passes.png")
    return dict(canvas=[1920,1080],base="910_prt_map_base_m_road",
                cursor="pass-cursor.g1t",passes=entries)
