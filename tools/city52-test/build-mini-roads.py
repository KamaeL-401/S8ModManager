"""Build the transparent road overlay, without modifying the 915 base atlas.
Usage: python tools/city52-test/build-mini-roads.py out/spy-check/game-image.bin
"""
import json
from pathlib import Path
import runpy
import sys

import numpy as np
from PIL import Image, ImageDraw

tools = Path(__file__).resolve().parents[1]
art = runpy.run_path(str(Path(__file__).with_name("build-result-map.py")))
mod = tools.parent / "src/mods/S8.Pungun.Cities"
config = json.loads((mod / "cities.json").read_text("utf8"))

with Path(sys.argv[1]).open("rb") as image:
    image.seek(0x2c113b0)
    slots = np.frombuffer(image.read(52 * 16), "<i4").reshape(52, 4).tolist()

assert slots[0] == [0, 0, 356, 236]
slots += [row["signboard"] for row in config["cities"]]
assert len(slots) == 68
centres = np.array([[x+w/2, y+h/2] for x, y, w, h in slots])
for i in range(52,68):
    assert np.max(abs(centres[1:i]-centres[i]),axis=1).min() >= 9, i

edges = {tuple(sorted((i,j))) for i, row in enumerate(config["cities"],52) for j in row["neighbours"]}
edges.update(tuple(sorted(row)) for row in config["roads"]["addNative"])
bends = json.loads((tools / "wind-travel/roads67.json").read_text("utf8"))

# On this smaller board the direct Wuwei-Anding segment runs under
# Jincheng. Keep the direct route distinct from the two links via Jincheng.
mini_bends = {(22,58): [(99,34),(108,39)]}
# The 915 sprite and its signboard children have different display scales.
# In the reference crop the board spans 760x504, starting at (1,4).
# The painted pane shows its 712x472 texels at 1:1. Sign centres have
# a small inset relative to the nominal midpoint of the 24x24 anchors.
# Apply the same board -> texture transform to bends, endpoints and masks.
extent = np.array([712,472])


def project(points):
    return points * (np.array([760,504]) / slots[0][2:]) - [3,6.5]


scale = 4
layer = Image.new("RGBA", tuple(extent*scale))
draw = ImageDraw.Draw(layer)
lines = []

for a,b in sorted(edges):
    via = [(x/4.5-14.6, y/4.5) for x,y in bends.get(f"{a}-{b}",[])]
    p = np.array([centres[a], *mini_bends.get((a,b),via), centres[b]])
    for _ in range(3):
        p = np.vstack([p[0],np.stack([.75*p[:-1]+.25*p[1:],.25*p[:-1]+.75*p[1:]],1).reshape(-1,2),p[-1]])
    lines.append([tuple(xy) for xy in np.rint(project(p)*scale).astype(int)])

for width,colour in [(25,(58,53,35,205)),(15,(255,249,221,255))]:
    for line in lines:
        draw.line(line,colour,width=width,joint="curve")

# End underneath the marker border so rounding cannot leave a visible gap.
markers = np.rint(project(centres[1:])).astype(int)
out = Image.new("RGBA",(1024,512))
out.paste(layer.resize(tuple(extent),Image.Resampling.LANCZOS))
for x,y in markers:
    out.paste((0,0,0,0), (x-6,y-6,x+6,y+6))
data = art["road_g1t"](out,(mod/"map/area52.g1t").read_bytes())
pixels = art["decode"](data)
for x,y in markers:
    assert not pixels[y-6:y+6,x-6:x+6,3].any()
(mod/"map/mini-roads.g1t").write_bytes(data)
print(len(slots)-1,"cities,",len(lines),"connections, all marker interiors transparent")
