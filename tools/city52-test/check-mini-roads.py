"""Verify decoded 915 roads against observed signboards, independent of the builder.

Usage: python tools/city52-test/check-mini-roads.py [mod-directory]
"""
import json
from pathlib import Path
import runpy
import sys

import cv2
import numpy as np

here = Path(__file__).resolve().parent
folder = Path(sys.argv[1]) if len(sys.argv) > 1 else here.parents[1]/"src/mods/S8.Pungun.Cities"
config = json.loads((folder/"cities.json").read_text("utf8"))
edges = {tuple(sorted((i,j))) for i,row in enumerate(config["cities"],52) for j in row["neighbours"]}
edges.update(tuple(sorted(pair)) for pair in config["roads"]["addNative"])

# City IDs 1..67 in the 762x508 officer info crop. Do not derive these points
# from the texture projection: that made the original scale error invisible.
centres = np.array([
    (691,23),(579,40),(509,40),(511,80),(479,104),(561,82),(617,112),(559,112),
    (447,70),(431,104),(611,162),(561,158),(519,122),(479,140),(461,172),(521,182),
    (489,212),(421,145),(369,154),(305,154),(223,137),(177,72),(637,208),(185,110),
    (283,202),(235,172),(177,282),(313,272),(219,239),(259,288),(97,346),(421,184),
    (415,214),(401,246),(465,254),(335,224),(395,282),(461,330),(371,376),(381,318),
    (455,384),(553,214),(553,256),(607,236),(675,246),(661,278),(511,296),(551,314),
    (237,352),(159,394),(333,440),(539,110),(483,66),(501,100),(539,80),(605,136),
    (455,124),(237,102),(209,96),(291,352),(175,332),(517,352),(631,350),(493,430),
    (413,440),(261,242),(363,278)
])
assert len(centres) == 51 + len(config["cities"]) and len(edges) == 50 and {(40,67),(5,57),(12,42)} <= edges
decode = runpy.run_path(str(here/"build-result-map.py"))["decode"]
pixels = decode((folder/"map/mini-roads.g1t").read_bytes())[:472,:712]
road = ((pixels[:,:,0] > 170) & (pixels[:,:,3] > 100)).astype("uint8")

for dx in (1,0,2):
    for dy in (4,3,5):
        # Mask out all cities before labelling. A path that goes through
        # an intervening city must not count as a direct connection.
        visible = road.copy()
        points = centres - [dx,dy]
        for x,y in points:
            visible[y-8:y+9,x-8:x+9] = 0
        _,labels = cv2.connectedComponents(visible, connectivity=8)
        touching = {i:set(np.unique(labels[y-9:y+10,x-9:x+10])) - {0}
                    for i,(x,y) in enumerate(points,1)}
        gaps = [(a,b) for a,b in sorted(edges) if not touching[a] & touching[b]]
        assert not gaps, (dx,dy,gaps)

print("67 observed markers, 50 connected roads, 9 alignment offsets OK")
