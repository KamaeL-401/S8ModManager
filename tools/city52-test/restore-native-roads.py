"""더한 도시의 땅이 덮는 원본 길을 road53~65 그림에 되살린다. 여러 번 돌려도 결과가 같다.

사용: python restore-native-roads.py <910_prt_map_base_m_road.png>
"""
import io
import json
import struct
import subprocess
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/scheme-title"))
from build_titles import g1t

MAP = ROOT / "src/mods/S8.Pungun.Cities/map"
place = json.loads((MAP / "place.json").read_text(encoding="utf8"))


if "road66" in place and "road67" in place:
    # The 67-city map composes native road repairs and branches in one pass.
    subprocess.run([sys.executable, str(Path(__file__).with_name("expand67.py")),
                    str(Path(sys.argv[1]).parent), "--roads-only"], check=True)
    sys.exit(0)


def canvas(picture, frame):
    whole = Image.new("RGBA", (1920, 1080))
    whole.paste(picture, tuple(frame[:2]))
    return whole


def texture(name, frame):
    width, height = (1 << (s - 1).bit_length() for s in frame[2:])
    header = b"DDS " + struct.pack("<7I44x", 124, 0x1007, height, width, width * height, 0, 0)
    header += struct.pack("<2I4s5I", 32, 4, b"DXT5", 0, 0, 0, 0, 0) + struct.pack("<5I", 0x1000, 0, 0, 0, 0)
    data = (MAP / f"{name}.g1t").read_bytes()[-width * height:]

    return canvas(Image.open(io.BytesIO(header + data)).convert("RGBA").crop((0, 0, *frame[2:])), frame)


native = np.array(canvas(Image.open(sys.argv[1]).convert("RGBA"), place["road"]))
for city in range(53, 66):  # 52 는 build-road.py 가 이미 넣는다.
    key = f"road{city}"
    # 땅의 경계에서 틈이 벌어지지 않게 3픽셀 넓힌다.
    land = np.array(texture(f"area{city}", place[str(city)]).getchannel("A").filter(ImageFilter.MaxFilter(7))) > 0
    road = np.array(texture(key, place[key]))
    missing = land & (native[..., 3] > road[..., 3])
    if not (land & (native[..., 3] > 128) & (road[..., 3] < 100)).any():
        continue
    road[missing] = native[missing]
    ys, xs = np.nonzero(road[..., 3])
    left, top, right, bottom = int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1
    frame = [left, top, right - left, bottom - top]
    padded = Image.new("RGBA", tuple(1 << (s - 1).bit_length() for s in frame[2:]))
    padded.paste(Image.fromarray(road).crop((left, top, right, bottom)))
    (MAP / f"{key}.g1t").write_bytes(g1t(padded, (MAP / "area52.g1t").read_bytes()))
    place[key] = frame
    print(key, frame, int(missing.sum()))

(MAP / "place.json").write_text(json.dumps(place, ensure_ascii=False, indent=2) + "\n", encoding="utf8", newline="\n")
