"""외출 지도 화면 그림을 만든다: 받은 그림(Wind65-Travel-UI)과 지형으로 그린 지도.

    python tools/wind-travel/ui.py <Wind65-Travel-UI 폴더>
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

SERIF = "C:/Windows/Fonts/HANBatangB.ttf"
# 그림 묶음(g1t) 머리 56바이트. 압축 없는 BGRA 로 쓴다.
HEADER = bytes.fromhex("47543147303630303800100020000000010000000a0000000000000000000000040000001008aa00111021100c0000000000000000000001")
KIT = Path(sys.argv[1])
OUT = Path("src/scripting/managed/S8.Titles/assets")
DATA = Path("out/wind-travel/wind67")

# 지도에서 보여 주는 범위(지도 칸). view.cpp 의 MiniPlace 도 같은 값을 쓴다.
LEFT, BOTTOM, SIZE = 25, 75, 450


def piece(name):
    return Image.open(KIT / name).convert("RGBA")


def save(name, picture, width=None, height=None):
    """그림 칸은 그림 전체를 늘여 쓰므로 크기를 2의 거듭제곱으로 맞춘다."""
    size = tuple(1 << max(2, (v - 1).bit_length()) for v in (width or picture.width, height or picture.height))
    (OUT / f"travel-{name}.g1t").write_bytes(raw_g1t(picture.resize(size, Image.Resampling.LANCZOS)))


def raw_g1t(picture):
    width, height = picture.size
    pixels = np.asarray(picture)[..., [2, 1, 0, 3]].tobytes()
    raw = bytearray(HEADER)
    raw[37] = 1
    raw[38] = (height.bit_length() - 1) * 16 + width.bit_length() - 1
    raw[8:12] = (56 + len(pixels)).to_bytes(4, "little")

    return bytes(raw) + pixels


def panel(width, height):
    """은색 틀 아홉 조각을 두 배 크기 판으로 잇는다."""
    parts = [piece(f"panels/{233 + i}-silver-frame-{n}.png") for i,
        n in enumerate(("tl", "t", "tr", "l", "center", "r", "bl", "b", "br"))]
    out = Image.new("RGBA", (width * 2, height * 2))
    xs, ys = (0, 32, width * 2 - 32, width * 2), (0, 32, height * 2 - 32, height * 2)

    for i, part in enumerate(parts):
        col, row = i % 3, i // 3
        out.paste(part.resize((xs[col + 1] - xs[col], ys[row + 1] - ys[row])), (xs[col], ys[row]))

    return out


def terrain(pixels):
    """높이 자료로 그린 먹빛 전국 지도."""
    data = (DATA / "travel/roads.bin").read_bytes()
    width, height = struct.unpack_from("<2i", data, 4)
    count, start = width * height, 12 + (68 if data[:4] == b'W67E' else 66) * 4
    z = np.frombuffer(data, "<f4", count, start).reshape(height, width)
    cost = np.frombuffer(data, "u1", count, start + 4 * count).reshape(height, width)
    part = np.s_[BOTTOM * 3:(BOTTOM + SIZE) * 3, LEFT * 3:(LEFT + SIZE) * 3]
    z, cost = z[part][::-1], cost[part][::-1]
    sea = z < -2
    smooth = np.asarray(Image.fromarray(np.uint8((np.clip(z, -2, 14) + 2) * 15)).filter(ImageFilter.GaussianBlur(2)),
        "f4") / 15 - 2
    dy, dx = np.gradient(smooth)
    shade = np.clip(1 + .55 * (dx + dy), .62, 1.25)[..., None]
    low, high = np.array([196, 178, 136.]), np.array([128, 112, 82.])
    land = (low + (high - low) * np.clip(smooth / 10, 0, 1)[..., None]) * shade
    picture = np.where(sea[..., None], np.array([54, 78, 84.]), land)
    coast = np.asarray(Image.fromarray(np.uint8(sea) * 255).filter(ImageFilter.GaussianBlur(3)), "f4") / 255
    picture *= (1 - .55 * (coast * (1 - coast) * 4))[..., None]
    picture[cost == 3] = (72, 100, 106)
    picture[(cost == 1) & ~sea] *= .74

    if data[:4] == b'W67E':
        kind = np.frombuffer(data, "u1", count, start + 5 * count).reshape(height,width)[part][::-1]
        for idx,tint in enumerate([(119,93,57),(165,95,36),(47,103,127),(151,56,31)]):
            picture[(cost==1) & (kind==idx) & ~sea] = tint

    return Image.fromarray(np.uint8(np.clip(picture, 0, 255))).convert("RGBA").resize((pixels, pixels),
        Image.Resampling.LANCZOS)


def mouse(button):
    """게임의 조작 안내와 같은 마우스 그림. 누르는 곳은 주황색이다."""
    s = 8
    body = Image.new("RGBA", (20 * s, 28 * s))
    draw = ImageDraw.Draw(body)
    draw.rounded_rectangle((s, s, 19 * s, 27 * s), 8 * s, fill=(60, 58, 66, 255))
    light = Image.new("RGBA", body.size)

    if button in ("left", "right"):
        x = 0 if button == "left" else 10 * s
        ImageDraw.Draw(light).rectangle((x, 0, x + 10 * s, 15 * s), fill=(246, 168, 30, 255))
        light.putalpha(Image.fromarray(np.minimum(np.asarray(light.getchannel("A")), np.asarray(body.getchannel("A")))))
        body.alpha_composite(light)

    draw.rounded_rectangle((s, s, 19 * s, 27 * s), 8 * s, outline=(214, 214, 218, 255), width=int(1.6 * s))
    wheel = (246, 168, 30, 255) if button in ("wheel", "middle") else (255, 255, 255, 255)
    draw.rounded_rectangle((7.6 * s, 6.5 * s, 12.4 * s, 15 * s), 2.4 * s, fill=wheel)

    if button == "wheel":
        for up in (-1, 1):
            y = 4.4 * s if up < 0 else 17.2 * s
            draw.polygon([(7.4 * s, y), (12.6 * s, y), (10 * s, y + up * 2.6 * s)], fill=wheel)

    return body.resize((80, 112), Image.Resampling.LANCZOS)


def main():
    for state, number in (("", 1), ("-on", 2)):
        save("command" + state, piece(f"buttons/254-gold-0{number}.png"))
        save("place" + state, piece(f"buttons/258-compact-blue-0{number}.png"))
        save("yes" + state, piece(f"buttons/267-small-red-0{number}.png"))
        save("no" + state, piece(f"buttons/264-small-gold-0{number}.png"))

    for i in range(1, 5):
        save(f"rider-{i}", piece(f"markers/207-down-arrow-0{i}.png"))
    for i in range(1, 4):
        save(f"target-{i}", piece(f"markers/276-green-reticle-0{i}.png"))
    for name in ("left", "right", "wheel", "middle"):
        save(f"mouse-{name}", mouse(name))
    save("dialog", panel(540, 200), 1024, 512)
    save("status", panel(336, 84), 512, 128)

    plate = np.zeros((32, 128, 4), "uint8")
    plate[..., :3] = (14, 24, 26)
    across = np.clip(np.minimum(np.arange(128), np.arange(127, -1, -1)) / 26, 0, 1)
    plate[..., 3] = 178 * across
    save("label", Image.fromarray(plate))

    anchors = json.loads((DATA / "bindings.json").read_text("utf8"))["anchors"]
    big = terrain(1800)
    frame = panel(320, 320)
    frame.alpha_composite(big.resize((600, 600), Image.Resampling.LANCZOS), (20, 20))
    draw = ImageDraw.Draw(frame)
    spots = {int(i): ((a["xyz"][0] - LEFT) / SIZE, 1 - (a["xyz"][1] - BOTTOM) / SIZE, a["name"]) for i,
        a in anchors.items()}

    for x, y, _ in spots.values():
        x, y = 20 + x * 600, 20 + y * 600
        draw.rectangle((x - 5, y - 5, x + 5, y + 5), fill=(120, 24, 20), outline=(250, 226, 160), width=2)

    save("minimap", frame, 512, 512)

    board = panel(960, 960)
    board.alpha_composite(big, (60, 60))
    board = board.resize((1920, 1920))
    draw = ImageDraw.Draw(board)
    font = ImageFont.truetype(SERIF, 30)
    taken = []

    for x, y, name in spots.values():
        x, y = 60 + x * 1800, 60 + y * 1800
        taken.append((x - 14, y - 14, x + 14, y + 14))

    for city, (x, y, name) in spots.items():
        x, y = 60 + x * 1800, 60 + y * 1800
        draw.rectangle((x - 11, y - 11, x + 11, y + 11), fill=(128, 26, 20), outline=(252, 230, 168), width=3)
        width = draw.textlength(name, font)
        spaces = [(x - width / 2, y + 14), (x - width / 2, y - 54), (x + 18, y - 20), (x - 18 - width, y - 20),
                  (x + 10, y + 10), (x + 10, y - 50), (x - 10 - width, y + 10), (x - 10 - width, y - 50)]
        cover = lambda at: sum(max(0, min(at[0] + width, r[2]) - max(at[0], r[0])) * max(0,
            min(at[1] + 44, r[3]) - max(at[1], r[1])) for r in taken)
        at = min(spaces, key=cover)
        taken.append((at[0], at[1], at[0] + width, at[1] + 44))

        if city != 44:
            draw.text(at, name, (255, 248, 226), font, stroke_width=4, stroke_fill=(38, 26, 16))
            continue

        # 말릉은 연의전에서 건업이 되므로 이름을 따로 떼어 둔다(TitleTravel.cs 가 골라 얹는다).
        moling = tuple(round(v / 2) - 4 for v in at)
        for file, text in (("moling", "말릉"), ("jianye", "건업")):
            label = Image.new("RGBA", (128, 64), (38, 26, 16, 0))
            ImageDraw.Draw(label).text((at[0] - 2 * moling[0], at[1] - 2 * moling[1]), text, (255, 248, 226), font,
                stroke_width=4, stroke_fill=(38, 26, 16))
            save("atlas-" + file, label)

    save("atlas", board, 1024, 1024)
    rows = "".join(f'        [{i}] = ("{name}", {x:.4f}f, {y:.4f}f),\n' for i, (x, y, name) in spots.items())
    Path("src/scripting/managed/S8.Titles/TitleTravelCities.cs").write_text(f"""namespace S8.Titles;

// tools/wind-travel/ui.py 가 만든다: 도시 이름과 전국 지도 안의 자리(0~1).
internal static class TravelCities
{{
    public const int MolingX = {moling[0]}, MolingY = {moling[1]}; // 전국 지도 그림 안에서 말릉 이름 자리
    public static readonly IReadOnlyDictionary<int, (string Name, float X, float Y)> All = new Dictionary<int, (string, float, float)>
    {{
{rows}    }};
}}
""", "utf8")
    save("blank", Image.new("RGBA", (8, 8)))
    ring = Image.new("RGBA", (64, 64))
    ImageDraw.Draw(ring).ellipse((6, 6, 58, 58), outline=(255, 214, 96, 255), width=6)
    save("ring", ring)
    if len(sys.argv) > 2:
        board.resize((1000, 1000)).save(sys.argv[2])


if __name__ == "__main__":
    main()
