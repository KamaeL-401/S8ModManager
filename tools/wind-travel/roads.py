"""Build the travel field from authored terrain samples, hydrology and the road atlas."""
import json
from pathlib import Path
import cv2
import numpy as np

out = Path("out/wind-travel")
region = Path("../S8ModManager/out/tw-blender/regional")
anchors = json.loads((out / "bindings.json").read_text("utf8"))["anchors"]
terrain = np.load(out / "terrain.npz")
height = terrain["height"]
dry = np.load(region / "check-hydro/dry-distance.npy")[::2, ::2]

# 화면에 그리는 길(tools/map-view/roads_layer.py)의 중심선을 그대로 따라간다.
line = np.load(out / "roads.npy")
canvas = np.zeros(height.shape, "u1")
for number in np.unique(line[:, 2]):
    points = np.round(line[line[:, 2] == number, :2] * 3 * 16).astype("i4")
    cv2.polylines(canvas, [points[:, None]], False, 1, 1, cv2.LINE_4, 4)

road = canvas > 0
# 모서리로만 맞닿은 칸은 걸어서 지나지 못하므로(journey.h) 한 칸을 더해 잇는다.
for one, two, left, right in ((road[:-1, :-1], road[1:, 1:], road[1:, :-1], road[:-1, 1:]),
                              (road[:-1, 1:], road[1:, :-1], road[1:, 1:], road[:-1, :-1])):
    right |= one & two & ~left & ~right

dy, dx = np.gradient(height, 1/3)
SEA = -.2 # tools/map-view/coast.py 의 LEVEL
dry_land = (dry > 0) & (height > SEA)
walkable = (dry_land | road) & (road | (np.hypot(dx, dy) < .75))
terrain = dict(terrain)
terrain["obstacle"][1114:1122, 886:892] = -100  # 낙양 동쪽 육로에서 뺀 성벽(pack_map.py 의 GAP)
walkable &= (terrain["obstacle"] <= height + .23) & ~terrain["lake"] & (height > -90)
rows, cols = height.shape

# 우거진 수풀(forest.py)은 못 들어간다. 길과 명승지(landmarks.json) 둘레는 들어갈 수 있다.
woods = np.load(out / "forest.npy") > .45
woods &= cv2.dilate(road.astype("u1"), np.ones((7, 7), "u1")) == 0
for _, x0, y0, x1, y1 in json.loads(Path(__file__).with_name("landmarks.json").read_text("utf8")):
    woods[max(0, int((y0-2)*3)):int((y1+2)*3), max(0, int((x0-2)*3)):int((x1+2)*3)] = False
walkable &= ~woods

# 길과 명승지를 둘러싼 윤곽에서 12칸까지만 다닌다. 그 바깥은 구름(map-battle.hlsl 의 aerial)이 덮는다.
marks = json.loads(Path(__file__).with_name("landmarks.json").read_text("utf8"))
corners = [(x*3, y*3) for _, x0, y0, x1, y1 in marks for x, y in ((x0, y0), (x1, y0), (x0, y1), (x1, y1))]
hull = cv2.convexHull(np.concatenate([np.argwhere(road)[:, ::-1], np.array(corners, "i4")]).astype("i4"))


def beyond(shape):
    board = np.zeros((1800, 1800), "u1")
    cv2.fillPoly(board, [shape], 1)
    return (cv2.distanceTransform(1 - board, cv2.DIST_L2, 5) - cv2.distanceTransform(board, cv2.DIST_L2, 5)) / 3 - 12


outside = beyond(hull)
# 교지에서 회계까지의 앞바다와 영창·운남 바깥은 넓게 보이게 구름만 멀리 물린다.
OPEN = [(24, 300), (22, 235), (45, 165), (100, 95), (165, 45), (260, 30), (380, 50), (475, 120), (510, 220), (505, 300)]
cloudy = beyond(cv2.convexHull(np.concatenate([hull[:, 0], np.array(OPEN, "i4") * 3]).astype("i4")))

# 진양 북쪽 산 너머는 다닐 일이 없어 능선 뒤부터 막고 구름으로 덮는다.
BEHIND = [(170, 494), (235, 488), (258, 480), (308, 479), (325, 485), (345, 489), (375, 496), (375, 590), (170, 590)]
behind = -12 - beyond(np.array(BEHIND, "i4") * 3)
outside, cloudy = np.maximum(outside, behind), np.maximum(cloudy, behind + 10)

# 안쪽이라도 길·명승지·강·바다에서 먼 빈 땅은 구름이 덮는다(값은 구름 속으로 들어간 거리).
water = np.load(out / "water.npz")
river = (water["kind"] == 7) & (water["level"] > height - .02)
sights = np.zeros(height.shape, "u1")
for _, x0, y0, x1, y1 in marks:
    sights[int(y0*3):int(y1*3)+1, int(x0*3):int(x1*3)+1] = 1
sights[45*3:97*3, 198*3:262*3] = sights[88*3:152*3, 412*3:455*3] = 1 # 앞바다의 두 섬
cv2.circle(sights, (62*3, 225*3), 45*3, 1, -1) # 영창과 운남 둘레
shores = cv2.morphologyEx(np.uint8(height < SEA), cv2.MORPH_OPEN, np.ones((25, 25), "u1"))
apart = lambda mask: cv2.distanceTransform(1 - np.uint8(mask), cv2.DIST_L2, 5) / 3
empty = np.minimum.reduce([apart(road) - 17, apart(sights) - 9, apart(river) - 11, apart(shores) - 14])
empty = cv2.GaussianBlur(empty.astype("f4"), (0, 0), 20)
walkable &= (outside[:rows, :cols] < 0) & (empty < 7)
gates = np.full(66, -1, "<i4")

for key, anchor in anchors.items():
    x, y, _ = anchor["xyz"]
    c, r = round(x*3), round(y*3)
    gates[int(key)] = r*cols+c

    # The actor can cross the city footprint; water at a riverbank stays impassable.
    area = np.s_[r-6:r+7, c-6:c+7]
    walkable[area] |= dry_land[area] & ~terrain["lake"][area]
    assert walkable[r,c], (key,r,c)

# 강은 배로 지난다. 배는 수면(water.py) 위에 뜬다.
# 만을 건너는 길도 배로 지난다.
strait = road & walkable & (height < SEA) & ~river
river |= strait
walkable |= river
height = np.where(river, np.where(strait, SEA, np.maximum(water["level"], SEA)), height)
_, component = cv2.connectedComponents(walkable.astype("u1"), connectivity=4)
valid = component == component.flat[gates[18]]
assert all(valid.flat[i] for i in gates[1:]), [i for i in range(1,66) if not valid.flat[gates[i]]]
cost = np.where(valid, np.where(river, 3, np.where(road, 1, 2)), 0).astype("u1")

with (out / "travel/roads.bin").open("wb") as file:
    file.write(b"W65E")
    np.array([cols,rows], "<i4").tofile(file)
    gates.tofile(file)
    height.astype("<f4").tofile(file)
    cost.tofile(file)

# 화면의 격자: 지도 한 칸마다 길 255, 갈 수 있는 땅 128, 못 가는 곳과 강 0.
cell = cost[:rows//3*3, :cols//3*3].reshape(rows//3, 3, cols//3, 3).transpose(0, 2, 1, 3).reshape(rows//3, cols//3, 9)
grid = np.zeros((600, 600), "u1")
grid[:rows//3, :cols//3] = np.where((cell == 1).any(-1), 255, np.where((cell == 2).sum(-1) > 4, 128, 0))

# 구름: 윤곽 밖으로 나간 거리와 땅 높이(골을 메워 구름이 봉우리 위를 덮게 한다).
cloudy[:rows, :cols] = np.maximum(cloudy[:rows, :cols], np.minimum(empty * 2 - 10, 40))
land = np.full((1800, 1800), SEA, "f4")
land[:rows, :cols] = np.maximum(terrain["height"], SEA)
land = cv2.GaussianBlur(cv2.dilate(land, np.ones((25, 25), "u1")), (0, 0), 12)
small = lambda v: cv2.resize(v.astype("f4"), (600, 600), interpolation=cv2.INTER_AREA)
byte = lambda v: np.uint8(np.clip(v + .5, 0, 255))
layers = np.dstack([grid, byte(64 + small(cloudy) * 3), byte((small(land) + 2) * 12), np.full_like(grid, 255)])
(out / "roads.grid").write_bytes(layers.tobytes())
print("walkable", np.count_nonzero(cost), "road", np.count_nonzero(cost==1), "river", np.count_nonzero(cost==3), "/",
    np.count_nonzero(river), "cities", len(gates)-1)

