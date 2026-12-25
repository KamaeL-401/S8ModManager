"""외출 지도의 주인공 판 그림을 만든다: 받은 그림(Wind65-Outing-HUD).

    python tools/wind-travel/hud.py <Wind65-Outing-HUD 폴더>
"""
import cv2
import numpy as np
from PIL import Image, ImageDraw, ImageEnhance, ImageFont

from ui import piece, save

INK = (62, 34, 18, 255)


def plain_seal(picture):
    """위명 칸 오른쪽 절반의 진행 막대를 지우고, 왼쪽 테두리를 뒤집어 온전한 고리로 잇는다."""
    a = np.array(picture)
    cx, cy, left, right, tall = 1142, 121, 76, 76, 77  # 가운데와 반지름
    y, x = np.indices(a.shape[:2])
    inside = (x >= cx) & (((x - cx) / right) ** 2 + ((y - cy) / tall) ** 2 <= 1)

    # 막대를 따라 그어진 붉은 줄은 둘레의 가죽색으로 메운다.
    rgb = a[..., :3].astype(int)
    line = (x >= cx - 2) & ~inside & (np.hypot(x - cx, y - cy) < 80) & (rgb[..., 0] > 75)
    line = cv2.dilate((line | inside).astype("u1"), np.ones((5, 5), "u1")) * ((a[..., 3] == 255) & (x >= cx))
    a[..., :3] = cv2.inpaint(a[..., :3].copy(), line, 3, cv2.INPAINT_TELEA)
    flipped = cv2.remap(np.array(picture), np.float32(cx - 1 - (x - cx) * left / right), np.float32(y),
        cv2.INTER_LINEAR)
    a[inside] = flipped[inside]

    return Image.fromarray(a)


def medallion(text, sign, bright=1.0):
    """이동 상태를 적은 금색 원판. 글자 밑에 작은 표시를 둔다."""
    s = 4
    size = 74 * s
    picture = ImageEnhance.Brightness(piece("time-medallion.png")).enhance(bright).resize((size, size),
        Image.Resampling.LANCZOS)
    draw = ImageDraw.Draw(picture)
    font = ImageFont.truetype("C:/Windows/Fonts/NotoSerifKR-VF.ttf", 16 * s)
    font.set_variation_by_axes([900])
    draw.text((37 * s, 30 * s), text, INK, font, anchor="mm")
    shapes = {
        "stop": [[(33, 41), (36, 41), (36, 48), (33, 48)], [(38, 41), (41, 41), (41, 48), (38, 48)]],
        "go": [[(33.5, 40.5), (41.5, 44.5), (33.5, 48.5)]],
        "home": [[(37, 40), (43, 45), (40.5, 45), (40.5, 49), (33.5, 49), (33.5, 45), (31, 45)]],
    }
    for shape in shapes[sign]:
        draw.polygon([(x * s, y * s) for x, y in shape], fill=INK)

    return picture


save("hud-base", plain_seal(piece("hud-base.png")), 1024, 256)
save("hud-strip", piece("renown-strip.png"), 1024, 64)
save("hud-flag", piece("flag-cloth-white.png"), 64, 128)
save("hud-flag-trim", piece("flag-bronze-trim.png"), 64, 128)
save("hud-stop", medallion("정지", "stop"), 256, 256)
save("hud-go", medallion("이동", "go"), 256, 256)
save("hud-return", medallion("귀환", "home", 1.15), 256, 256)
