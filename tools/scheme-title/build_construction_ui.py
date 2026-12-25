"""평정 「건설」 화면의 그림을 게임 그림(g1t)으로 바꾼다.

사용: python build_construction_ui.py <construction-ui 폴더> <제목 글꼴.ttf> <S8.Titles/assets 폴더>
<construction-ui 폴더> 는 construction-ui.zip 을 푼 곳이다(배경·카드).
압축하지 않는다(화소 그대로 BGRA, build_reform_art.raw_g1t). g1t 는 크기를 2의 거듭제곱으로만 적으므로 그
크기로만 맞춘다(원본을 빈 칸에 덧대 크게 그리면 화면 밖으로 넘친 칸을 네이티브가 거절한다).
단추와 일람표는 게임 것을 쓰므로 여기서 만들지 않는다. 제목판 「건설」은 build_caption.py 와 같은 꼴로 그린다.
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

from build_caption import TEXTURE, caption
from build_reform_art import raw_g1t

PARTS = {
    "landscape.jpg": "construction-landscape",
    "card.png": "construction-card",
    "card-special.png": "construction-card-special",
    "card-disabled.png": "construction-card-disabled",
}

# 카드 세 장은 위 용머리 장식·아래 받침 장식은 그대로 두고, 좌우 난간이 곧은 가운데 줄(시안 200~560)만 늘려
# 카드 전체를 9% 높인다(사용자 결정: 가운데 면과 좌우 직선 난간만 8~10%).
CARD_BAND, CARD_GROW = (200, 560), 0.09


def taller_card(picture: Image.Image) -> Image.Image:
    top, bottom = CARD_BAND
    width, height = picture.size
    band = round(bottom - top + height * CARD_GROW)
    result = Image.new("RGBA", (width, height - (bottom - top) + band))
    result.paste(picture.crop((0, 0, width, top)), (0, 0))
    result.paste(picture.crop((0, top, width, bottom)).resize((width, band), Image.LANCZOS), (0, top))
    result.paste(picture.crop((0, bottom, width, height)), (0, top + band))

    return result


# 「+」 단추는 시안 add.png(80×80, 매끄럼 없음)를 96 칸에 늘리면 원 테두리가 계단지므로 같은 색·비율로 새로 그린다.
# 네 배 크기로 그린 뒤 줄여 가장자리를 매끄럽게 한다.
ADD_SIZE = 256
ADD_FILL, ADD_RING, ADD_CROSS = (25, 59, 57, 255), (163, 158, 113, 255), (233, 223, 180, 255)

# 비활성 카드(card-disabled.png, 은회색 틀·검은 바탕)에 맞춘 잿빛 「+」. 공사가 하나 진행 중이면 다른 카드에 쓴다.
ADD_DISABLED = (30, 30, 30, 255), (118, 118, 114, 255), (158, 158, 154, 255)


def add_button(size: int = ADD_SIZE, scale: int = 4,
               colors: tuple = (ADD_FILL, ADD_RING, ADD_CROSS)) -> Image.Image:
    fill, ring_color, cross = colors
    big = size * scale
    picture = Image.new("RGBA", (big, big), (0, 0, 0, 0))
    draw = ImageDraw.Draw(picture)
    unit = big / 80  # 시안 한 화소
    middle, radius, ring = big / 2, 38 * unit, 2 * unit
    draw.ellipse((middle - radius, middle - radius, middle + radius, middle + radius), fill=ring_color)
    inner = radius - ring
    draw.ellipse((middle - inner, middle - inner, middle + inner, middle + inner), fill=fill)
    arm, half = 16 * unit, 1.5 * unit
    draw.rectangle((middle - arm, middle - half, middle + arm, middle + half), fill=cross)
    draw.rectangle((middle - half, middle - arm, middle + half, middle + arm), fill=cross)

    return picture.resize((size, size), Image.LANCZOS)


def power_of_two(size: tuple[int, int]) -> tuple[int, int]:
    return tuple(1 << (side - 1).bit_length() for side in size)


def main() -> None:
    source, font, assets = Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3])
    for file_name, name in PARTS.items():
        picture = Image.open(source / file_name).convert("RGBA")
        if file_name.startswith("card"):
            picture = taller_card(picture)
        (assets / f"{name}.g1t").write_bytes(raw_g1t(picture, power_of_two(picture.size)))
        print(name, picture.size)

    (assets / "construction-add.g1t").write_bytes(raw_g1t(add_button(), (ADD_SIZE, ADD_SIZE)))
    (assets / "construction-add-disabled.g1t").write_bytes(
        raw_g1t(add_button(colors=ADD_DISABLED), (ADD_SIZE, ADD_SIZE)))

    # 제목판은 게임이 칸 전체에 펴 그리므로 다른 제목판처럼 1024×256 에 맞춘다(압축만 하지 않는다).
    (assets / "construction-caption.g1t").write_bytes(raw_g1t(caption(font, "건설"), TEXTURE))
    # 완공한 특수 시설의 「운용」 실행 창 제목.
    (assets / "operate-caption.g1t").write_bytes(raw_g1t(caption(font, "운용"), TEXTURE))


if __name__ == "__main__":
    main()
