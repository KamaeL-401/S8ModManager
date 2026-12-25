"""Recolour the lightning and flash pictures of the turning-point (전기) sequence for schemes (비책).

A scheme plays the game's turning-point sequence; to tell the two apart its purple lightning becomes a
deep blue. Each pane of the sequence takes its picture by name, so this cuts every wanted piece out of
the game's own texture pack, recolours it and writes it as one G1T per name. The mod puts the picture on
the pane whole, which is why each piece is stretched over its own texture.

The storm behind the opening is drawn by the effect engine from three grey clouds instead; those are
written with the red taken out, under the effect's name, and the mod lends them to the effect.

    python build_effects.py <folder with the pack's textures as 01bdac91_<index>.png and the clouds as
                             storm_<key>.png> <S8.Titles assets folder>

The textures are the game's and are not kept in this repository: extract them from the game first.
"""

from pathlib import Path
import sys

import numpy as np
from PIL import Image

from build_titles import g1t

PACK = "01bdac91"
# 이름, 묶음 안의 그림 번호, 그 그림에서 쓰는 영역(왼쪽, 위, 오른쪽, 아래), 싣는 크기.
PIECES = (
    ("045_ani_tenki_bg_01", 6, (0, 0, 0.9375, 0.527344), (1024, 512)),
    ("045_prt_tenki_biribiri_00", 3, (0.625732, 0.297363, 0.860107, 0.561035), (2048, 1024)),
    ("045_prt_tenki_txt_storm_00", 3, (0, 0.371582, 0.234375, 0.635254), (2048, 1024)),
    ("045_prt_tenki_txt_storm_01", 3, (0.234619, 0.371582, 0.468994, 0.635254), (2048, 1024)),
    ("045_prt_tenki_txt_storm_02", 3, (0.469238, 0.561523, 0.703613, 0.825195), (2048, 1024)),
    ("045_prt_thunder_l", 3, (0.469238, 0.352051, 0.571777, 0.539551), (1024, 1024)),
    ("045_prt_thunder_r", 3, (0.860352, 0.547852, 0.962891, 0.797852), (1024, 1024)),
    ("045_tenki_strom2_00", 13, (0, 0, 0.9375, 0.527344), (2048, 1024)),
    ("045_tenki_strom2_01", 17, (0, 0, 0.9375, 0.527344), (2048, 1024)),
    ("045_tenki_strom2_02", 18, (0, 0, 0.9375, 0.527344), (2048, 1024)),
    ("045_tenki_strom2_03", 19, (0, 0, 0.9375, 0.527344), (2048, 1024)),
)

# 화면 전체 섬광은 흰 그림 한 장에 연출이 연보라색을 곱해 만든다. 그림에서 붉은 기만 조금 빼서
# 보라 대신 옅은 푸른 흰빛이 되게 한다. 짙은 파랑을 넣으면 화면이 파란 막으로 덮여 보인다.
FLASH = ("045_ani_tenki_white", (4, 4), (217, 255, 255))
# 연출 처음의 소용돌이와 창밖 하늘은 효과 엔진이 회색 구름 그림 세 장에 보라색을 곱해 직접 그린다
# (0002/0x1dc9f169.fdata 의 5f833efb, 0da1c759, 512ce51a; storm_<번호>.png 로 꺼내 둔다). 이름으로 끼울 수도,
# 곱하는 색을 바꿀 수도 없어서, 구름에서 붉은 기를 뺀 그림을 효과 이름으로 싣는다(모드가 연출 동안 효과가
# 쥔 그림 자리에 빌려준다). 보라를 곱해도 붉은 기가 없으니 짙은 파랑이 된다.
STORM = "eff_045_00_TURNING_POINT_BACK_GROUND_00"
CLOUDS = (("a", "5f833efb"), ("b", "0da1c759"), ("c", "512ce51a"))
CLOUD_SIZE = (1024, 1024)
CLOUD_TINT = (0.3, 1.0, 1.0)
HUE = 158  # 짙은 파랑 (0..255 눈금, 약 223도)
SATURATION = 1.25
VALUE = 0.9
GREY = 28  # 이보다 채도가 낮은 점(흰 심지, 회색)은 색을 건드리지 않는다


def recoloured(picture: Image.Image) -> Image.Image:
    """Every coloured pixel moved to one deep blue hue; white cores and the alpha stay as they are."""
    alpha = picture.getchannel("A")
    hsv = np.asarray(picture.convert("RGB").convert("HSV"), dtype=np.float32)
    coloured = hsv[..., 1] > GREY
    hsv[..., 0] = np.where(coloured, HUE, hsv[..., 0])
    hsv[..., 1] = np.where(coloured, np.clip(hsv[..., 1] * SATURATION + 16, 0, 255), hsv[..., 1])
    hsv[..., 2] = np.where(coloured, hsv[..., 2] * VALUE, hsv[..., 2])
    result = Image.fromarray(hsv.astype(np.uint8), "HSV").convert("RGB")
    result.putalpha(alpha)

    return result


def main() -> None:
    textures, assets = Path(sys.argv[1]), Path(sys.argv[2])
    template = (assets / "lineage-ceremony-rim.g1t").read_bytes()
    loaded: dict[int, Image.Image] = {}

    for name, index, (left, top, right, bottom), size in PIECES:
        if index not in loaded:
            loaded[index] = Image.open(textures / f"{PACK}_{index}.png").convert("RGBA")
        sheet = loaded[index]
        box = (round(left * sheet.width), round(top * sheet.height), round(right * sheet.width),
               round(bottom * sheet.height))
        piece = recoloured(sheet.crop(box).resize(size, Image.Resampling.LANCZOS))
        (assets / f"scheme-effect-{name}.g1t").write_bytes(g1t(piece, template))

    for letter, key in CLOUDS:
        cloud = Image.open(textures / f"storm_{key}.png").convert("RGBA").resize(CLOUD_SIZE, Image.Resampling.LANCZOS)
        pixels = np.asarray(cloud, dtype=np.float32) * np.asarray(CLOUD_TINT + (1.0,), dtype=np.float32)
        cloud = Image.fromarray(pixels.astype(np.uint8), "RGBA")
        (assets / f"scheme-effect-{STORM}.{letter}.g1t").write_bytes(g1t(cloud, template))

    name, size, colour = FLASH
    (assets / f"scheme-effect-{name}.g1t").write_bytes(g1t(Image.new("RGBA", size, colour + (255,)), template))


if __name__ == "__main__":
    main()
