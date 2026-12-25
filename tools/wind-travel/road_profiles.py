"""Import the Korean 10 PK mixed road profiles for the shared city pairs.
Run from the repository root with paths to San10PK.exe and fieldmap.s10.
The forward order is the smaller Wind city ID first. No game files are changed.
"""
from collections import deque
from itertools import groupby
import json
from pathlib import Path
import struct
import sys
import numpy as np

HERE = Path(__file__).resolve().parent
MOD = HERE.parents[1] / "src/mods/S8.Pungun.Cities"
TYPES = ("가도", "산길", "수로", "잔도")


# Original 10PK reference tracks, kept only for the physical map surface.
SPLIT_PROFILES = {(4,5),(4,6),(5,6),(7,11),(21,22),(21,24),(22,24),(27,49)}
# Other original tracks are plain roads. Keep the mixed crossings and coast
# under the new junctions without making them neighbours for dispatch.
SURFACE_ONLY = {(21,22):2, (21,24):2, (27,49):1, (46,51):2}


def load_profiles():
    raw = json.loads((HERE / "profiles67.json").read_text("utf8"))
    return {tuple(map(int, key.split("-"))): runs for key, runs in raw.items()}


def profile(runs, fallback, points):
    if not runs:
        return np.full(len(points), fallback, "u1")
    length = np.r_[0., np.cumsum(np.linalg.norm(np.diff(points, axis=0), axis=1))]
    ends = np.cumsum([count for _, count in runs])
    index = np.searchsorted(ends[:-1], length * ends[-1] / length[-1], side="right")

    return np.array([kind for kind, _ in runs], "u1")[index]


def import_profiles(exe, field):
    assert field[:19] == b"\x12San10MainMapEditor" and field[23:25] == bytes([100,128])
    cells = np.frombuffer(field, "u1", offset=89).reshape(127*199+100,5)
    gates = [np.flatnonzero(cells[:,2] == i).item() for i in range(50)]
    near = np.frombuffer(exe, "<i4", 400, 0x44f848).reshape(50,8)
    layout = json.loads((MOD / "map/cities-map.json").read_text("utf8"))["cities"]
    ids = {row["name"]:int(key) for key,row in layout.items()}
    ids["건업"] = 44
    wind = []

    for i in range(50):
        addr = struct.unpack_from("<I",exe,0x51f020+4*i)[0]-0x400000
        wind.append(ids[exe[addr:exe.index(b"\0",addr)].decode("cp949")])

    assert len(set(wind)) == 50
    # Staggered rows alternate 100 and 99 cells. A ferry landing (6) belongs
    # to the crossing. Plains (3) and open water (4) are not road edges.
    road = {0:0, 1:1, 2:2, 5:3, 6:2}

    def trace(start,goal):
        prev = {start:None}
        todo = deque([start])
        while todo:
            k = todo.popleft()
            if k == goal:
                sequence = []
                while prev[k] != start:
                    k = prev[k]
                    sequence.append(road[cells[k,1]])

                return sequence[::-1]

            for step in (-99,99,-100,100):
                j = k+step
                if not 0 <= j < len(cells) or j in prev or cells[j,1] not in road:
                    continue
                if abs(j%199%100-k%199%100)>1 or (cells[j,2]<50 and j!=goal):
                    continue
                prev[j]=k
                todo.append(j)

        raise ValueError((start,goal))

    traces = {}
    for i,row in enumerate(near):
        for j in row:
            if j<=i: continue
            assert i in near[j]
            seq = trace(gates[i],gates[j])
            if wind[i]>wind[j]: seq.reverse()
            traces[tuple(sorted((wind[i],wind[j])))] = seq

    assert len(traces)==112
    cfg = json.loads((MOD/"cities.json").read_text("utf8"))
    native = (HERE.parents[1]/"out/wind-travel/wind67/neighbours.bin").read_bytes()
    assert len(native)==51*6
    edges = {tuple(sorted((i//6+1,j))) for i,j in enumerate(native) if j}
    edges.update(tuple(sorted((i,j))) for i,row in enumerate(cfg["cities"],52) for j in row["neighbours"])
    edges.update(map(tuple,cfg["roads"]["addNative"]))
    edges.difference_update((path[0],path[-1]) for path in cfg["roads"]["removeNative"])
    assert len(edges)==125 and len(edges & traces.keys())==66

    # Preserve source profiles for continuous ground under the split routes.
    edges.update(SPLIT_PROFILES)
    assert len(edges & traces.keys())==74

    # Keep the explicit restriction on the shortcut around Jiameng Pass.
    traces[26,29] = [3]
    lines = []
    for a,b in sorted(edges & traces.keys()):
        runs = [[kind,len(list(group))] for kind,group in groupby(traces[a,b])]
        lines.append(f'  "{a}-{b}": {json.dumps(runs)}')

    (HERE/"profiles67.json").write_text("{\n"+",\n".join(lines)+"\n}\n","utf8")


if __name__=="__main__":
    import_profiles(*(Path(p).read_bytes() for p in sys.argv[1:]))
