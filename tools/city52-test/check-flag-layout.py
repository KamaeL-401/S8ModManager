"""Check nationwide map badges and portrait rings in 1920x1080 canvas pixels.
Measure the flag and counter at 0.68 using the 2048x1152 capture. Window offsets
are canvas pixels. The child windows do not inherit the flag scale.
"""
from itertools import combinations
from pathlib import Path
import json
import sys

folder = Path(sys.argv[1]) if len(sys.argv)>1 else Path("src/mods/S8.Pungun.Cities")
layout = json.loads((folder/"map/cities-map.json").read_text("utf8"))
scale = layout["flagScale"] / .68
boxes, faces = {}, {}

for key, city in layout["cities"].items():
    i = int(key)
    x,y = city["marker"]
    assert not any(city.get("flagOffset", (0, 0))), (i, "flag moved off road")

    # Reproduce the integer top-left window placement, not a centred zoom.
    for point,half in zip((x,y),(14,18)):
        half_size = half * layout["flagScale"]
        assert abs(round(point-half_size)+half_size-point) <= .5

    tx,ty = city.get("troopOffset",[0,0])
    px,py = city.get("portraitOffset",[0,0])
    boxes[i,"flag"] = (x-12*scale,y-15*scale,x+12*scale,y+15*scale)
    boxes[i,"troops"] = (x+tx-53*scale,y+ty-39*scale,x+tx+11*scale,y+ty-18*scale)
    faces[i] = (x+34+px,y+py)

assert len(faces)==67
assert faces[5][0] < boxes[5,"flag"][0]
assert boxes[5,"troops"][1] > boxes[5,"flag"][3]
assert boxes[54,"troops"][3] < boxes[54,"flag"][1]

for a,b in combinations(boxes,2):
    l,t,r,d = boxes[a]
    L,T,R,D = boxes[b]
    assert min(r-L,R-l,d-T,D-t)<=0, (a,b)

for i,(x,y) in faces.items():
    radius = 19*scale
    assert radius<=x<=1920-radius and radius<=y<=1080-radius, i
    for key,(l,t,r,d) in boxes.items():
        dx,dy = max(l-x,x-r,0),max(t-y,y-d,0)
        assert dx*dx+dy*dy>=radius**2, (i,key,(dx*dx+dy*dy)**.5)

print("67 flags, five-digit troop counts and 67 possible player portraits clear")
