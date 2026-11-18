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
SHIPPED = {"alienation": "이간지책"}

# 유명무실 원본에서 잰 값: 그림 크기, 글씨 중심, 글씨 높이.
# used = 그림에서 조각이 실제로 쓰는 영역(왼쪽 위부터). 게임에 끼운 그림은 조각 영역이 아니라 그림 전체가
# 칸에 그려지므로, 싣는 그림은 이 영역을 그림 전체로 늘려 둔다.
NAME = dict(size=(4096, 1024), center=(1518.5, 449), height=604, used=(3112, 904))
WHITE = dict(size=(4096, 1024), center=(1962.5, 509.5), height=601, used=(4000, 1024))
MASK = dict(size=(512, 128), center=(189.5, 55.5), height=75.5, used=(389, 113))
BLUR = dict(size=(512, 512), center=(234.5, 134), height=67, used=(480, 270))
MAX_WIDTH = 2950
STROKE = 20  # 원본 글씨가 더 굵어서, 900 크기 글꼴에 이만큼 획을 덧입힌다
GAP = 0.02  # 글자 사이 간격 (글씨 높이 대비)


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
    fill = np.asarray([16, 23, 40], np.float32) + shade[:, None] * np.asarray([17, 21, 32], np.float32)
    fill = np.broadcast_to(fill[:, None, :], mask.shape + (3,))
    glow = np.maximum(np.clip(blurred(mask, 11) * 3.2, 0, 1), np.clip(blurred(mask, 24) * 2.4, 0, 1) * 0.75)
    return over(fill, mask, (205, 222, 255), glow)


def white_layer(word: Image.Image) -> Image.Image:
    mask = place(word, WHITE)
    glow = np.maximum(np.clip(blurred(mask, 16) * 2.5, 0, 1) * 0.9, np.clip(blurred(mask, 60) * 2.4, 0, 1) * 0.8)
    return over(np.full(mask.shape + (3,), 255, np.float32), mask, (115, 149, 200), glow)


def mask_layer(word: Image.Image) -> Image.Image:
    mask = place(word, MASK)
    glow = np.clip(blurred(mask, 8) * 3.2, 0, 1) * 0.95
    return over(np.full(mask.shape + (3,), 250, np.float32), mask, (153, 156, 230), glow)


def blur_layer(word: Image.Image) -> Image.Image:
    """Zoom blur: the small lettering averaged over copies stretched away from its centre."""
    mask = Image.fromarray((place(word, BLUR) * 255).astype(np.uint8))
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
    streak = np.clip(blurred(total / len(steps), 2.5) * 2.0, 0, 1)
    core = np.clip(streak * 1.4 - 0.4, 0, 1)
    rgb = np.asarray([165, 187, 220], np.float32) + core[..., None] * np.asarray([90, 68, 35], np.float32)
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


if __name__ == "__main__":
    main()
