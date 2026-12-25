"""세력 고유 기법 노드의 기법 화면 그림을 만든다.

계통 세력에서는 대표 기법 노드가 고유 기법으로 바뀐다(technique-balance.json 의 replaces·art).
바뀐 노드는 자리·꽃 송이는 그대로 두고, 표식·이름표·설명판·꽃 가운데 표식만 고유 기법 것으로 바꾼다.

입력:
- resources/unique-techniques/<art>.png (고유 문양 원화)
- out/reform-distribution/reform-bloom/nodes.json 과 검토원화/변환전/bloom-NN.png (build_reform_distribution.py 결과)
- 게임 글꼴(SAN8R_GAME_DIR, build_reform_distribution.py 와 같은 곳)

  python build_unique_nodes.py [생성할 표식 폴더]

출력: out/reform-distribution/reform-bloom/unique/<art>/ 에 그림과 layout.json.
"""
import json
import os
import shutil
import struct
import sys
from functools import lru_cache
from pathlib import Path

import lz4.block
from PIL import Image, ImageDraw

from build_titles import g1t
from pack_reform_icons import pack_icons, unique_icon_faces

root = Path(__file__).resolve().parents[2]
distribution = root / "out/reform-distribution/reform-bloom"
before = root / "out/reform-distribution/검토원화/변환전"
header = (root / "src/scripting/managed/S8.Titles/assets/lineage-ceremony-rim.g1t").read_bytes()[:56]
balance = json.loads((root / "src/scripting/managed/S8.Titles/assets/technique-balance.json").read_text(encoding="utf8"))
records = json.loads((distribution / "nodes.json").read_text(encoding="utf8"))
markers = Path(sys.argv[1]) if len(sys.argv) > 1 else None

# 게임 글꼴(build_reform_distribution.py 와 같은 방법으로 읽는다).
game = Path(os.environ.get("SAN8R_GAME_DIR", "C:/Program Files (x86)/Steam/steamapps/common/SAN8R"))
archive = (game / "0002/0x4d6df5f2.fdata").read_bytes()
record = archive.index(bytes.fromhex("be41518e")) - 36
font = bytearray()
cursor = record + 56

while len(font) < struct.unpack_from("<Q", archive, record + 24)[0]:
    length = struct.unpack_from("<H", archive, cursor)[0]
    font.extend(lz4.block.decompress(archive[cursor + 10:cursor + 10 + length], uncompressed_size=16384))
    cursor += 10 + length

del archive
table = struct.unpack_from("<I", font, 36)[0]
payload = struct.unpack_from("<I", font, 20)[0]


@lru_cache(maxsize=None)
def glyph(char):
    import numpy as np

    index = struct.unpack_from("<H", font, table + 2 * ord(char))[0]
    width, height, _, _, advance, _, _, _, offset = struct.unpack_from("<8BI", font, table + 131072 + 12 * index)
    raw = np.frombuffer(font, np.uint8, (width * height + 1) // 2, payload + offset)
    pixels = np.stack((raw >> 4, raw & 15), axis=1).ravel()[:width * height]

    return Image.fromarray(pixels.reshape(height, width) * 17), advance


def measure(value, size):
    return sum(glyph(char)[1] for char in value) * size / 64


def lettering(draw, pos, value, size, color, anchor="mm"):
    if not value.strip():
        return
    mask = Image.new("L", (int(measure(value, 64)), 64))
    x = 0

    for char in value:
        piece, advance = glyph(char)
        mask.paste(piece, (x, 0))
        x += advance

    mask = mask.resize((max(1, round(x * size / 64)), size), Image.Resampling.LANCZOS)
    left = pos[0] if anchor == "lm" else pos[0] - mask.width / 2
    draw.bitmap((round(left), round(pos[1] - size / 2)), mask, fill=color)


def blank(w, h):
    return Image.new("RGBA", (w, h))


def write(folder, name, picture, size=None, lettered=False):
    if size:
        picture = picture.resize(size, Image.Resampling.LANCZOS)
    picture = picture.convert("RGBA")
    if not lettered:
        (folder / (name + ".g1t")).write_bytes(g1t(picture, header))
        return

    # 글자가 든 그림은 압축하면 둘레에 점이 생긴다. 원본 화소 그대로(BGRA) 싣는다.
    pixels = picture.tobytes("raw", "BGRA")
    h = bytearray(header)
    h[37:39] = bytes((1, (picture.height.bit_length() - 1) * 16 + picture.width.bit_length() - 1))
    h[8:12] = (56 + len(pixels)).to_bytes(4, "little")
    (folder / (name + ".g1t")).write_bytes(h + pixels)


names = {r["Key"]: r["Name"].strip() for r in records}
built = 0
for key, unique in balance["techniques"].items():
    if "lineage" not in unique:
        continue
    art = unique["art"]
    source = root / "resources/unique-techniques" / (art + ".png")
    if not source.is_file() or (markers is not None and not (markers / art).is_dir()):
        continue
    index = next(i for i, r in enumerate(records) if r["Key"] == unique["replaces"])
    rec = records[index]
    folder = distribution / "unique" / art
    folder.mkdir(parents=True, exist_ok=True)
    suffix = f"{index:02}"
    name = unique["name"]

    faces = dict(unique_icon_faces(source))
    for state, picture in faces.items():
        write(folder, state, picture, lettered=True)
    marker = faces["available"]

    # 이름표(build_reform_distribution.py 와 같은 모양).
    for prefix, fg, bg in [("label", "#fbf3dd", "#302b29"), ("label-inactive", "#595654", "#e6e1d8")]:
        label = blank(128, 96)
        dr = ImageDraw.Draw(label)
        cut = (len(name) + 1) // 2
        rows = [name] if len(name) <= 4 else [name[:cut], name[cut:]]
        size = min(26, int(110 / max(measure(row, 1) for row in rows)))
        half = 19 if len(rows) == 1 else 32
        dr.polygon([(4, 48 - half), (115, 48 - half), (125, 48), (115, 48 + half), (4, 48 + half)], fill=bg)
        dr.line((5, 49 - half, 112, 49 - half), fill="#ad9876", width=2)
        for j, row in enumerate(rows):
            lettering(dr, (61, 48 + (j - (len(rows) - 1) / 2) * 29), row, size, fg)
        write(folder, prefix, label, (128, 128), lettered=True)

    # 꽃: 송이는 그 노드 그대로, 가운데 표식(Parts 의 마지막 조각)만 바꾼다.
    kit = Image.open(before / f"bloom-{suffix}.png").convert("RGBA")
    x, y, w, h, sx, sy = (int(v) for v in rec["Parts"][-1][:6])
    piece = marker.resize((w, h), Image.Resampling.LANCZOS)
    for stage in range(5):
        kit.paste(piece, (sx + stage * w, sy))
    full = blank(128, 128)

    for part in rec["Parts"][:-1]:
        px, py, pw, ph, psx, psy = (int(v) for v in part[:6])
        full.alpha_composite(kit.crop((psx + 4 * pw, psy, psx + 5 * pw, psy + ph)), (px, py))

    full.alpha_composite(piece, (x, y))
    write(folder, "bloom", kit)
    write(folder, "open", full, lettered=True)  # 작은 표식이라 압축하지 않는다(배포 그림과 같게).

    # 설명판: 표식·이름·설명·선행. 효과 줄은 화면이 technique-balance.json 에서 글자로 얹는다.
    detail = blank(364, 450)
    dr = ImageDraw.Draw(detail)
    detail.alpha_composite(marker.resize((46, 46), Image.Resampling.LANCZOS), (86, 96))
    lettering(dr, (142, 119), name, 22, "#ffefd0", "lm")
    dr.line((90, 156, 343, 156), fill="#ae8c61")
    lines = []

    # 게임 글꼴에 가운뎃점·홑낫표가 없어(점 두 개, 다른 글자로 보인다) 쉼표와 작은따옴표로 쓴다.
    requires = "선행 기법  " + (", ".join(names[k] for k in rec["Requires"]) or "없음")
    for paragraph in [unique.get("description", ""), f"세력 고유 기법, '{names[unique['replaces']]}' 자리", requires]:
        line = ""
        for char in paragraph:
            if measure(line + char, 16) > 250:
                lines.append(line)
                line = ""

            line += char

        lines.extend([line, ""])

    for row, line in enumerate(lines):
        lettering(dr, (90, 172 + row * 20), line, 16, "#ece1cb", "lm")
    write(folder, "detail", detail, (512, 512), lettered=True)
    detail_extra = round(64 + (162 + len(lines) * 20) * .813 - 400)
    (folder / "layout.json").write_text(json.dumps(
        {"DetailExtra": detail_extra, "PanelHeight": 272 + detail_extra, "LabelShift": rec.get("LabelShift", 0)}),
        encoding="utf8")
    built += 1
    print(f"{name}: 노드 {index} ({names[unique['replaces']]}) → {folder}")

print(built, "개 고유 기법 노드")

# 고유 기법 표식 뒤에 까는 금빛 글로우(모든 고유 기법이 같이 쓴다). 화면의 반복 애니메이션 칸은
# 선택 테두리가 쓰므로 멈춘 그림 한 장으로 만든다.
import numpy as np

glow_folder = distribution / "unique"
glow_folder.mkdir(parents=True, exist_ok=True)
for old in glow_folder.glob("glow-*.g1t"):
    old.unlink()
yy, xx = np.mgrid[:128, :128]
radius = np.hypot(xx - 63.5, yy - 63.5)
halo = np.exp(-(radius / 30) ** 2) * 0.85 + np.exp(-(radius / 52) ** 2) * 0.35
halo = np.where(radius < 60, halo, halo * np.clip((64 - radius) / 4, 0, 1))
pixels = np.zeros((128, 128, 4), np.uint8)
pixels[..., 0], pixels[..., 1], pixels[..., 2] = 255, 214, 120
pixels[..., 3] = np.uint8(np.clip(halo * 0.9, 0, 1) * 255)
write(glow_folder, "glow", Image.fromarray(pixels, "RGBA"))
print("글로우 1장")

# 창업 세력의 고유 기법 선택 카드(카드 묶음 founding-technique-cards.zip 을 푼 곳). 그림·cards.json 그대로 옮긴다.
founding_source = root / "resources/founding-technique-cards"
if (founding_source / "cards.json").exists():
    founding_folder = distribution / "founding"
    founding_folder.mkdir(parents=True, exist_ok=True)
    cards = json.loads((founding_source / "cards.json").read_text(encoding="utf8"))
    names = ["cards.json"] + [state for card in cards["cards"] for state in card["states"].values()]
    for file in names:
        shutil.copyfile(founding_source / file, founding_folder / file)
    print("창업 선택 카드", len(cards["cards"]), "장")
else:
    print("창업 선택 카드 없음:", founding_source)

pack_icons()
