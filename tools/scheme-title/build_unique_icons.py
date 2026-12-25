"""도시 고유 시설의 그림을 만든다: 도시 화면 아이콘(build_city_icons.py 와 같은 조각)과 건설 카드 아이콘
(build_facility_icons.py 와 같은 보통·마우스 올림 두 장).

사용: python build_unique_icons.py <고유 폴더> <S8.Titles/assets 폴더>
<고유 폴더> 는 prosperity-special-facilities.zip 의 unique/(<도시>/<이름>-{base,text}-{normal,hi,dim}.png).
unique-facilities.json 의 시설마다 <도시>=folder, <이름>=name 을 읽어 열쇠(key)로 쓴다.
"""
import json
import sys
from pathlib import Path

from build_city_icons import build, loader
from build_facility_icons import composite, square
from build_titles import g1t


def main() -> None:
    unique, assets = map(Path, sys.argv[1:3])
    template = (assets / "lineage-ceremony-rim.g1t").read_bytes()
    table = json.loads((assets / "unique-facilities.json").read_text(encoding="utf-8"))

    for facility in table["facilities"]:
        folder, name, key = unique / facility["folder"], facility["name"], facility["key"]
        build(loader(folder, f"{name}-"), assets / "city-icons" / key)
        box = composite(folder, name, "normal").getbbox()

        for state, suffix in (("normal", "normal"), ("hi", "hover")):
            picture = square(composite(folder, name, state), box)
            (assets / f"technique-facility-{key}-{suffix}.g1t").write_bytes(g1t(picture, template))

        print("만듦:", key)


if __name__ == "__main__":
    main()
