"""도시 화면 시설 아이콘(원판·글자 두 겹, 보통·강조·흐림)을 게임 칸 자리에 맞춰 g1t 로 만든다.

사용: python build_city_icons.py <건설 중 폴더> <증축 폴더> <특수 폴더> <S8.Titles/assets 폴더> [<기존 시설 폴더> <시장 폴더>]
<건설 중 폴더> 는 construction-site-layers.zip 을 푼 곳({base,text}-{normal,hi,dim}.png),
<증축 폴더> 는 prosperity-existing-upgrades.zip 을 푼 맨 위(<시설>/Lv<n>/<이름>-…),
<특수 폴더> 는 prosperity-special-facilities.zip 의 special/(<계열>/Lv<n>/<이름>-…).
<기존 시설 폴더> 는 docs/research/city-facility/facility-nine-layers.zip 을 푼 곳(<시설>/<시설>-…), <시장 폴더> 는
market-layer-test.zip 을 푼 곳(mk-…). 원래 도시 시설(Lv.1)의 그림이 되며 열쇠는 ORIGINAL 의 <열쇠>-1 이다.
쓰는 곳: <assets>/city-icons/<열쇠>/<조각>.g1t. 열쇠는 construction 과 technique-facilities.json 의 key.
조각은 원판·글자 세 상태와 마우스 올림 빛 테두리 둘(frame-gold, frame-white)이다. 받은 그림은 칸 가득 그린 판이라
원본 아이콘 칸(120) 자리로 줄여 옮긴다(docs/research/city-facility/fit_all.py 와 같은 변환). 압축하지 않는다.
"""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageChops, ImageFilter

from build_reform_art import raw_g1t

SIZE = 128                      # 원본 칸(120)에 가까운 2의 거듭제곱
WORK = 256                      # 맞춤은 받은 그림 크기에서 한다
K = WORK / 120
BASE_BOX, TEXT_BOX = (17, 12, 102, 97), (34, 78, 83, 103)   # 원본 칸에서 원판·글자 자리
MARKET_TEXT = (72, 189, 176, 245)  # 받은 그림들의 글자는 모두 같은 자리·글꼴: 시장 글자 범위로 같은 변환을 쓴다
STATES = ("normal", "hi", "dim")

# 원래 시설 Lv.1: 그림 폴더 이름 → 아이콘 열쇠(증축 열쇠 <계열>-2·-3 과 같은 계열 이름). 자택·여관은 시설 9 의 두 갈래.
ORIGINAL = {"palace": "palace", "farm": "village", "camp": "camp", "workshop": "workshop", "gate": "gate",
            "tavern": "tavern", "residence": "residence", "inn": "inn", "shrine": "shrine"}


def bbox(picture: Image.Image, threshold: int) -> tuple[int, int, int, int]:
    alpha = np.array(picture.getchannel("A"))
    ys, xs = np.where(alpha > threshold)
    return xs.min(), ys.min(), xs.max(), ys.max()


def mover(box, target):
    x0, y0, x1, y1 = box
    tx0, ty0, tx1, ty1 = [value * K for value in target]
    scale = min((tx1 - tx0) / (x1 - x0 + 1), (ty1 - ty0) / (y1 - y0 + 1))

    def move(source: Image.Image) -> Image.Image:
        # 잘라 내지 않고 그림 전체를 줄여 옮긴다(범위 밖 빛번짐도 살린다).
        whole = source.resize((round(source.width * scale), round(source.height * scale)), Image.LANCZOS)
        cx, cy = (x0 + x1 + 1) / 2 * scale, (y0 + y1 + 1) / 2 * scale
        canvas = Image.new("RGBA", source.size, (0, 0, 0, 0))
        canvas.paste(whole, (round((tx0 + tx1) / 2 - cx), round((ty0 + ty1) / 2 - cy)))

        return canvas

    return move


def frames(base: Image.Image) -> dict[str, Image.Image]:
    # 마우스 올림 빛 테두리: 원판 모양 바깥선을 따라 도는 빛(금빛, 흰빛).
    shape = base.getchannel("A").point(lambda value: 255 if value > 90 else 0)
    inner = shape.filter(ImageFilter.MinFilter(3))
    line = ImageChops.subtract(shape.filter(ImageFilter.MaxFilter(5)), inner).filter(ImageFilter.GaussianBlur(0.8))
    halo = ImageChops.subtract(shape.filter(ImageFilter.MaxFilter(11)).filter(ImageFilter.GaussianBlur(5)), inner)
    alpha = ImageChops.lighter(halo.point(lambda value: int(value * 0.75)), line)
    out = {}

    for key, color in (("frame-gold", (255, 205, 110)), ("frame-white", (245, 240, 225))):
        frame = Image.new("RGBA", shape.size, color + (0,))
        frame.putalpha(alpha)
        out[key] = frame

    return out


def build(load, destination: Path) -> None:
    move_base = mover(bbox(load("base-normal"), 20), BASE_BOX)
    move_text = mover(MARKET_TEXT, TEXT_BOX)
    pieces = {}

    for state in STATES:
        pieces[f"base-{state}"] = move_base(load(f"base-{state}"))
        pieces[f"text-{state}"] = move_text(load(f"text-{state}"))

    pieces.update(frames(pieces["base-normal"]))
    destination.mkdir(parents=True, exist_ok=True)
    for name, picture in pieces.items():
        (destination / f"{name}.g1t").write_bytes(raw_g1t(picture, (SIZE, SIZE)))


def loader(folder: Path, prefix: str):
    def load(piece: str) -> Image.Image:
        picture = Image.open(folder / f"{prefix}{piece}.png").convert("RGBA")
        return picture if picture.size == (WORK, WORK) else picture.resize((WORK, WORK), Image.LANCZOS)

    return load


def main() -> None:
    site, upgrades, special, assets = map(Path, sys.argv[1:5])
    output = assets / "city-icons"
    build(loader(site, ""), output / "construction")
    table = json.loads((assets / "technique-facilities.json").read_text(encoding="utf-8"))

    for facility in table["facilities"]:
        root = upgrades if facility.get("existing") else special
        folder = root / facility["line"] / f"Lv{facility['tier']}"
        if not (folder / f"{facility['name']}-base-normal.png").exists():
            print("그림 없음:", facility["key"], folder)
            continue

        build(loader(folder, f"{facility['name']}-"), output / facility["key"])

    if len(sys.argv) > 6:
        nine, market = Path(sys.argv[5]), Path(sys.argv[6])
        for folder, key in ORIGINAL.items():
            build(loader(nine / folder, f"{folder}-"), output / f"{key}-1")
        build(loader(market, "mk-"), output / "market-1")

    print("완료:", len(list(output.iterdir())), "벌")


if __name__ == "__main__":
    main()
