"""전투단 명판(docs/design/battle-group-plaques-v5.zip)을 압축 없는 g1t 로 만든다.

쓰는 그림(docs/design/Battle_Group.md): 회색 empty-0 은 「전투단 없음」, 초록 normal-2 는 고유 시설 전투단(★2 고정),
보라 rare-1~3 은 주인공 전투단. 묶음에 든 g1t 는 DXT5 라 쓰지 않고 PNG 에서 다시 만든다.
"""
import io
import sys
import zipfile
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).parent))
from build_reform_art import raw_g1t  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "docs/design/battle-group-plaques-v5.zip"
OUTPUT = ROOT / "src/scripting/managed/S8.Titles/assets"
PICTURES = {
    "empty-0.png": "battle-group-empty.g1t",
    "normal-2.png": "battle-group-normal.g1t",
    "rare-1.png": "battle-group-rare-1.g1t",
    "rare-2.png": "battle-group-rare-2.g1t",
    "rare-3.png": "battle-group-rare-3.g1t",
}


def main() -> None:
    with zipfile.ZipFile(SOURCE) as archive:
        for source, target in PICTURES.items():
            picture = Image.open(io.BytesIO(archive.read(source))).convert("RGBA")
            (OUTPUT / target).write_bytes(raw_g1t(picture))
            print(target, picture.size)


if __name__ == "__main__":
    main()
