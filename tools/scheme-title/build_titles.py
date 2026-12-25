"""Draw scheme (비책) titles in the look of the game's turning-point (전기) titles.

The game keeps each turning-point title as four pictures: the navy lettering, a white copy with a wide
glow, a zoom-blurred copy and a small glowing mask. This script draws the same four from a brush font and
places the lettering where turning point 6 (유명무실) has it, because the mod shows its titles on that
turning point's panes.

    python build_titles.py <font.ttf> <preview folder> [--assets <S8.Titles assets folder>]
"""

from io import BytesIO
from pathlib import Path
import struct
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

# 12PK 비책 이름. 연출 제목은 「○○지책」으로 쓴다.
SCHEMES = [
    "이간", "수탈", "봉인", "절도", "독천", "오합", "망기", "봉도", "금귀", "금출",
    "귀진", "위보", "원병", "채배", "명공", "구현", "포박", "공성", "치유", "절충",
    "축지", "복병", "용중", "구재", "점량", "고무", "무책", "연환", "혈공", "원망",
]
# 실제로 게임에 싣는 제목: 파일 이름 → 낱말.
SHIPPED = {"alienation": "이간지책", "seal": "봉인지책", "plunder": "수탈지책", "rabble": "오합지책",
           "wealth": "구재지책", "granary": "점량지책", "cutoff": "절도지책",
           "throng": "용중지책", "rally": "고무지책", "heal": "치유지책",
           "poison": "독천지책", "chain": "연환지책", "artless": "무책지책"}

# 유명무실 원본에서 잰 값: 그림 크기, 글씨 중심, 글씨 높이.
# used = 그림에서 조각이 실제로 쓰는 영역(왼쪽 위부터). 게임에 끼운 그림은 조각 영역이 아니라 그림 전체가
# 칸에 그려지므로, 싣는 그림은 이 영역을 그림 전체로 늘려 둔다.
NAME = dict(size=(4096, 1024), center=(1518.5, 449), height=604, used=(3112, 904))
WHITE = dict(size=(4096, 1024), center=(1962.5, 509.5), height=601, used=(4000, 1024))
MASK = dict(size=(512, 128), center=(189.5, 55.5), height=75.5, used=(389, 113))
BLUR = dict(size=(512, 512), center=(234.5, 134), height=67, used=(480, 270))
MAX_WIDTH = 2950
STROKE = 0  # 900 크기 글꼴에 덧입히는 획. 덧입히면 원본 굵기에 가깝지만 글자 속이 메워져 읽기 어렵다
GAP = 0.02  # 글자 사이 간격 (글씨 높이 대비)

# 글씨 뒤 빛의 색. 원본 전기 연출(연한 하늘빛·보라)과 구분되게 짙은 파랑으로 잡는다.
GLOW_NAME = (96, 150, 255)
GLOW_WHITE = (36, 84, 214)
GLOW_MASK = (58, 104, 240)
GLOW_BLUR = (52, 104, 230)
NAME_FILL, NAME_SHADE = (16, 23, 40), (17, 21, 32)

# 붉은 제목(전역 선포, 12-10 결정): 같은 네 장을 붉은 빛으로 그린다. 파일 이름 → 낱말.
RED_SHIPPED = {"campaign": "전역"}
RED = dict(GLOW_NAME=(255, 96, 72), GLOW_WHITE=(196, 30, 24), GLOW_MASK=(232, 58, 44), GLOW_BLUR=(224, 52, 40),
           NAME_FILL=(44, 10, 8), NAME_SHADE=(40, 14, 10))


def lettering(font_path: str, text: str) -> Image.Image:
    """The word as a tight white-on-black mask, 604 high, letters spaced like the game's titles."""
    font = ImageFont.truetype(font_path, 900)
    glyphs = []

    for letter in text:
        box = font.getbbox(letter, stroke_width=STROKE)
        glyph = Image.new("L", (box[2] - box[0], box[3] - box[1]), 0)
        ImageDraw.Draw(glyph).text((-box[0], -box[1]), letter, font=font, fill=255, stroke_width=STROKE,
                                   stroke_fill=255)
        glyphs.append((glyph, box[1]))

    top = min(offset for _, offset in glyphs)
    bottom = max(offset + glyph.height for glyph, offset in glyphs)
    scale = NAME["height"] / (bottom - top)
    letters_width = sum(glyph.width for glyph, _ in glyphs) * scale
    gap = GAP * NAME["height"]
    full = letters_width + gap * (len(text) - 1)

    if full > MAX_WIDTH:
        scale *= MAX_WIDTH / full
        gap *= MAX_WIDTH / full
        letters_width *= MAX_WIDTH / full

    width = round(letters_width + gap * (len(text) - 1))
    word = Image.new("L", (width, round((bottom - top) * scale)), 0)
    x = 0.0

    for glyph, offset in glyphs:
        scaled = glyph.resize((max(1, round(glyph.width * scale)), max(1, round(glyph.height * scale))),
                              Image.Resampling.LANCZOS)
        word.paste(scaled, (round(x), round((offset - top) * scale)), scaled)
        x += glyph.width * scale + gap

    return word


def place(word: Image.Image, layer: dict) -> np.ndarray:
    """The lettering scaled to a layer's height and centred where the original has it, as 0..1 floats."""
    scale = layer["height"] / NAME["height"]
    scaled = word.resize((max(1, round(word.width * scale)), max(1, round(word.height * scale))),
                         Image.Resampling.LANCZOS)
    canvas = Image.new("L", layer["size"], 0)
    canvas.paste(scaled, (round(layer["center"][0] - scaled.width / 2), round(layer["center"][1] - scaled.height / 2)))

    return np.asarray(canvas, dtype=np.float32) / 255


def blurred(mask: np.ndarray, radius: float) -> np.ndarray:
    picture = Image.fromarray((mask * 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(radius))
    return np.asarray(picture, dtype=np.float32) / 255


def over(fill_rgb: np.ndarray, fill_alpha: np.ndarray, glow_rgb, glow_alpha: np.ndarray) -> Image.Image:
    """Fill drawn over a glow of one colour, kept as straight (not premultiplied) alpha."""
    alpha = fill_alpha + glow_alpha * (1 - fill_alpha)
    glow = np.asarray(glow_rgb, dtype=np.float32)
    rgb = (fill_rgb * fill_alpha[..., None] + glow * (glow_alpha * (1 - fill_alpha))[..., None]) / np.maximum(
        alpha, 1e-6)[..., None]
    rgb = np.where(alpha[..., None] > 0, rgb, glow)

    return Image.fromarray(np.dstack([rgb, alpha * 255]).clip(0, 255).astype(np.uint8), "RGBA")


def name_layer(word: Image.Image) -> Image.Image:
    mask = place(word, NAME)
    rows = np.linspace(0, 1, mask.shape[0], dtype=np.float32)
    top, bottom = 147 / 1024, 751 / 1024
    shade = np.clip((rows - top) / (bottom - top), 0, 1) ** 1.6
    fill = np.asarray(NAME_FILL, np.float32) + shade[:, None] * np.asarray(NAME_SHADE, np.float32)
    fill = np.broadcast_to(fill[:, None, :], mask.shape + (3,))
    glow = np.maximum(np.clip(blurred(mask, 7) * 2.6, 0, 1) * 0.9, np.clip(blurred(mask, 15) * 1.8, 0, 1) * 0.45)

    return over(fill, mask, GLOW_NAME, glow)


def white_layer(word: Image.Image) -> Image.Image:
    mask = place(word, WHITE)
    glow = np.maximum(np.clip(blurred(mask, 10) * 2.2, 0, 1) * 0.85, np.clip(blurred(mask, 34) * 1.7, 0, 1) * 0.45)
    return over(np.full(mask.shape + (3,), 255, np.float32), mask, GLOW_WHITE, glow)


def mask_layer(word: Image.Image) -> Image.Image:
    mask = place(word, MASK)
    glow = np.clip(blurred(mask, 5) * 2.6, 0, 1) * 0.85
    return over(np.full(mask.shape + (3,), 250, np.float32), mask, GLOW_MASK, glow)


def blur_layer(word: Image.Image) -> Image.Image:
    """Zoom blur: the small lettering averaged over copies stretched away from its centre."""
    # The strokes are thinned first, so the copies leave streaks instead of one wide smear.
    mask = Image.fromarray((place(word, BLUR) * 255).astype(np.uint8)).filter(ImageFilter.MinFilter(3))
    cx, cy = BLUR["center"]
    total = np.zeros(mask.size[::-1], np.float32)
    steps = np.linspace(0.0, 1.0, 96)

    for step in steps:
        # Stretched mostly sideways, as the original streaks run; output samples centre + (p - centre) / scale.
        wide, tall = 1 + 0.8 * step, 1 + 0.3 * step
        stretched = mask.transform(mask.size, Image.Transform.AFFINE,
                                   (1 / wide, 0, cx - cx / wide, 0, 1 / tall, cy - cy / tall),
                                   Image.Resampling.BILINEAR)
        total += np.asarray(stretched, np.float32) / 255 * (1 - 0.6 * step)

    streak = np.clip(blurred(total / len(steps), 1.2) * 1.7, 0, 1) * 0.85
    core = np.clip(streak * 1.6 - 0.7, 0, 1)
    rgb = np.asarray(GLOW_BLUR, np.float32) + core[..., None] * (255 - np.asarray(GLOW_BLUR, np.float32))

    return Image.fromarray(np.dstack([rgb, streak * 255]).clip(0, 255).astype(np.uint8), "RGBA")


LAYERS = (("name", name_layer, NAME), ("white", white_layer, WHITE), ("blur", blur_layer, BLUR),
          ("mask", mask_layer, MASK))


def stretched(picture: Image.Image, layer: dict) -> Image.Image:
    """The part of the picture the game's sprite uses, stretched over the whole picture."""
    return picture.crop((0, 0) + layer["used"]).resize(picture.size, Image.Resampling.LANCZOS)


def g1t(picture: Image.Image, template: bytes) -> bytes:
    """One DXT5 texture in the game's G1T wrapper; sizes are powers of two."""
    header = bytearray(template[:56])
    width, height = picture.size
    header[38] = (height.bit_length() - 1) * 16 + (width.bit_length() - 1)
    struct.pack_into("<I", header, 8, 56 + width * height)

    with BytesIO() as output:
        picture.save(output, "DDS", pixel_format="DXT5")
        return bytes(header) + output.getvalue()[128:]


def main() -> None:
    font, preview = sys.argv[1], Path(sys.argv[2])
    assets = Path(sys.argv[sys.argv.index("--assets") + 1]) if "--assets" in sys.argv else None
    preview.mkdir(parents=True, exist_ok=True)
    words = {scheme: scheme + "지책" for scheme in SCHEMES}

    for scheme, text in words.items():
        word = lettering(font, text)
        for layer, draw, _ in LAYERS:
            draw(word).save(preview / f"{text}_{layer}.png")

    if assets:
        template = (assets / "lineage-ceremony-rim.g1t").read_bytes()
        for file_name, text in SHIPPED.items():
            word = lettering(font, text)
            for layer, draw, place_in in LAYERS:
                picture = stretched(draw(word), place_in)
                (assets / f"scheme-title-{file_name}-{layer}.g1t").write_bytes(g1t(picture, template))

        globals().update(RED)
        for file_name, text in RED_SHIPPED.items():
            word = lettering(font, text)
            for layer, draw, place_in in LAYERS:
                draw(word).save(preview / f"{text}_{layer}.png")
                (assets / f"scheme-title-{file_name}-{layer}.g1t").write_bytes(g1t(stretched(draw(word), place_in),
                    template))


if __name__ == "__main__":
    main()
