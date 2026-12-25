"""Draw the header caption 「비책」 in the look of the game's own captions.

The game keeps its captions (the lettering at the top left of a screen, such as 「동맹」) as pieces of
one picture, 000_cmn_txt_caption: 400 x 88 each, 800 x 176 in the large set. The values below were
measured on the large 「동맹」 (000_txt_caption_020_04_05_00): where the lettering sits, its ink from
top to bottom and the pale glow around it. The game's brush font is not ours, so the letter shapes differ.

The mod puts the picture whole on the caption's pane, so it is stretched to a power-of-two texture.

    python build_caption.py <font.ttf> <S8.Titles assets folder> [<preview.png>]
"""

from pathlib import Path
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

from build_titles import g1t

WIDTH, HEIGHT = 800, 176
TOP, BOTTOM, LEFT = 38, 145, 40
INK_TOP, INK_BOTTOM = (117, 111, 92), (53, 50, 50)
GLOW = (244, 244, 234)
STROKE = 0     # 덧입히는 획. 이 글꼴은 그대로도 원본만큼 굵다
WIDEN = 1.1    # 원본 글씨가 더 넓적하다

# 원본은 글자 안팎에 빈 곳이 많다. 네모를 꽉 채우는 글자를 같은 높이로 그리면 더 커 보이므로 줄인다.
SCALE = 0.86
TEXTURE = (1024, 256)
CAPTIONS = {"비책": "scheme-caption", "비책연구": "research-scheme-caption", "방책연구": "research-guard-caption",
            "기법연구": "research-technique-caption", "방책": "guard-caption", "기법": "technique-caption",
            "비책준비": "research-scheme-stock-caption", "방책준비": "research-guard-stock-caption"}


def caption(font_path: str, text: str) -> Image.Image:
    size = 200
    font = ImageFont.truetype(font_path, size)
    sheet = Image.new("L", (size * len(text) * 2, size * 3), 0)
    ImageDraw.Draw(sheet).text((size // 2, size // 2), text, font=font, fill=255, stroke_width=STROKE,
                               stroke_fill=255)
    word = sheet.crop(sheet.getbbox())
    room = BOTTOM - TOP + 1
    tall = round(room * SCALE)
    word = word.resize((round(word.width * tall / word.height * WIDEN), tall), Image.LANCZOS)
    mask = Image.new("L", (WIDTH, HEIGHT), 0)
    mask.paste(word, (LEFT, TOP + (room - tall) // 2))

    letters = np.asarray(mask, dtype=np.float32) / 255
    down = np.clip((np.arange(HEIGHT) - TOP) / (BOTTOM - TOP), 0, 1)[:, None, None]
    ink = np.broadcast_to(np.array(INK_TOP) * (1 - down) + np.array(INK_BOTTOM) * down, (HEIGHT, WIDTH, 3))
    glow = np.asarray(mask.filter(ImageFilter.MaxFilter(9)).filter(ImageFilter.GaussianBlur(4)),
                      dtype=np.float32) / 255
    glow = np.clip(glow * 1.25, 0, 0.93) * (1 - letters)
    alpha = letters + glow
    colour = (ink * letters[..., None] + np.array(GLOW) * glow[..., None]) / np.maximum(alpha, 1e-6)[..., None]
    pixels = np.dstack([colour, alpha[..., None] * 255]).round().clip(0, 255).astype(np.uint8)

    return Image.fromarray(pixels, "RGBA")


def main() -> None:
    font, assets = sys.argv[1], Path(sys.argv[2])
    template = (assets / "lineage-ceremony-rim.g1t").read_bytes()

    # 「비책」은 비책 일람과 대상 지도, 「…연구」는 공방에서 연구를 실행하는 화면의 제목이다. 두 글자 셋은
    # 태수가 연구 카드에서 여는 장수 목록의 제목이기도 하다.
    for text, name in CAPTIONS.items():
        picture = caption(font, text)
        if len(sys.argv) > 3 and name == "scheme-caption":
            picture.save(sys.argv[3])
        (assets / f"{name}.g1t").write_bytes(g1t(picture.resize(TEXTURE, Image.LANCZOS), template))


if __name__ == "__main__":
    main()
