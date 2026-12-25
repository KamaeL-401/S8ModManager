"""기법 설명창의 건설형 시설 아이콘(보통·마우스 올림)을 만든다.

사용: python build_facility_icons.py <그림 폴더>... <S8.Titles/assets 폴더>
<그림 폴더> 는 시설 그림 묶음을 푼 곳이다. 건설형은 prosperity-special-facilities.zip 의 special/,
기존 시설 증축은 prosperity-existing-upgrades.zip 을 푼 맨 위 폴더. 앞 폴더부터 찾는다.
technique-facilities.json 의 시설마다 <계열>/Lv<단계>/<이름>-{base,text}-{normal,hi}.png 를 겹쳐
technique-facility-<key>-{normal,hover}.g1t 를 쓴다.
"""
import json
import sys
from pathlib import Path

from PIL import Image

from build_titles import g1t

SIZE = 128  # 설명창 아이콘 칸(80×80)보다 크게, 2의 거듭제곱.


def composite(folder: Path, name: str, state: str) -> Image.Image:
    picture = Image.open(folder / f"{name}-base-{state}.png").convert("RGBA")
    picture.alpha_composite(Image.open(folder / f"{name}-text-{state}.png").convert("RGBA"))
    return picture


def square(picture: Image.Image, box: tuple[int, int, int, int]) -> Image.Image:
    # 두 상태가 같은 자리에 오도록 보통 그림의 범위로 정사각형을 잘라 줄인다.
    x0, y0, x1, y1 = box
    side = max(x1 - x0, y1 - y0)
    cx, cy = (x0 + x1) // 2, (y0 + y1) // 2
    crop = picture.crop((cx - side // 2, cy - side // 2, cx - side // 2 + side, cy - side // 2 + side))

    return crop.resize((SIZE, SIZE), Image.LANCZOS)


def main() -> None:
    *pictures, assets = map(Path, sys.argv[1:])
    template = (assets / "lineage-ceremony-rim.g1t").read_bytes()
    table = json.loads((assets / "technique-facilities.json").read_text(encoding="utf-8"))

    for facility in table["facilities"]:
        part = Path(facility["line"]) / f"Lv{facility['tier']}"
        folder = next(root / part for root in pictures
            if (root / part / f"{facility['name']}-base-normal.png").exists())
        normal = composite(folder, facility["name"], "normal")
        box = normal.getbbox()

        for state, suffix in (("normal", "normal"), ("hi", "hover")):
            picture = square(composite(folder, facility["name"], state), box)
            (assets / f"technique-facility-{facility['key']}-{suffix}.g1t").write_bytes(g1t(picture, template))


if __name__ == "__main__":
    main()
