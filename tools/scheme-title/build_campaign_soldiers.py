"""전역 연출의 창병: 원작 전투 「연계」 때 화면 아래에서 솟는 창병 그림(전투 그림 묶음
0x6cfd30bf.fdata 의 e9ed623d, 0번 그림)에서 아래쪽 병사 두 판을 잘라 화면 크기 한 장의 아래에 늘어세운다.
모드는 전역 연출 동안 화면 전체 칸 045_prt_vignetting 에 이 그림을 통째로 끼운다.

    python build_campaign_soldiers.py <e9ed623d_0.png> <S8.Titles assets 폴더> <틀로 쓸 G1T(lineage-ceremony-rim.g1t)>
"""

from pathlib import Path
import sys

from PIL import Image

from build_titles import g1t

# 그림 안의 두 판(왼쪽, 위, 오른쪽, 아래) — 원작 칸 050_ani_troops_spear_a_l, a_r.
LEFT = (0, 0, 859, 631)
RIGHT = (864, 0, 1375, 590)
BRIGHTNESS = 2.4  # 끼우는 칸(화면 가장자리 그림자)이 어둡게 그려서 밝혀 둔다
SIZE = (2048, 1024)  # 2의 거듭제곱. 칸에 통째로 늘여 그려진다(화면 1920×1080)
HEIGHT = 700  # 그림에서 병사 줄의 높이(화면 1080 중 약 740)


def brightened(picture: Image.Image) -> Image.Image:
    alpha = picture.getchannel("A")
    result = picture.convert("RGB").point(lambda value: min(255, round(value * BRIGHTNESS)))
    result.putalpha(alpha)

    return result


def main() -> None:
    sheet = Image.open(sys.argv[1]).convert("RGBA")
    assets = Path(sys.argv[2])
    canvas = Image.new("RGBA", SIZE, (0, 0, 0, 0))
    left = sheet.crop(LEFT)
    right = sheet.crop(RIGHT)
    left = left.resize((round(left.width * HEIGHT / left.height), HEIGHT), Image.Resampling.LANCZOS)
    right = right.resize((round(right.width * HEIGHT / right.height), HEIGHT), Image.Resampling.LANCZOS)
    left, right = brightened(left), brightened(right)
    canvas.alpha_composite(left, (0, SIZE[1] - HEIGHT))
    canvas.alpha_composite(right, (SIZE[0] - right.width, SIZE[1] - HEIGHT))
    template = Path(sys.argv[3]).read_bytes()
    (assets / "campaign-soldiers.g1t").write_bytes(g1t(canvas, template))
    canvas.save(assets.parent / "campaign-soldiers-preview.png") if len(sys.argv) > 4 else None


if __name__ == "__main__":
    main()
