"""Build the middle-map occupation outlines from the same city pieces as the territory masks."""

import argparse
import json
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/scheme-title"))
from build_titles import g1t


def build(art: Path) -> None:
    game = art / "game"
    layout = json.loads((game / "place.json").read_text(encoding="utf-8"))
    pieces = json.loads((art / "pieces.json").read_text(encoding="utf-8"))["pieces"]
    template = (ROOT / "src/scripting/managed/S8.Titles/assets/lineage-ceremony-rim.g1t").read_bytes()

    for city in ("8", "13", "52"):
        x, y, width, height = layout[city]
        left, top = pieces[city]["topleft"]
        with Image.open(art / f"outline_{int(city):02d}.png") as outline:
            logical = Image.new("RGBA", (width, height))
            logical.paste(outline.convert("RGBA"), (left - x, top - y))

        padded = Image.new("RGBA", tuple(max(4, 1 << (n - 1).bit_length()) for n in logical.size))
        padded.paste(logical, (0, 0))
        data = g1t(padded, template)
        decoded = Image.frombytes("RGBA", padded.size, data[56:], "bcn", 3)

        # BC3 stores intermediate alpha approximately. The transparent padding and
        # the visible contour must survive compression and remain in the area frame.
        alpha = decoded.getchannel("A")
        if alpha.getbbox() != padded.getchannel("A").getbbox() or alpha.getextrema() != (0, 255):
            raise ValueError(f"Invalid compressed occupation outline for city {city}")
        (game / f"outline{city}.g1t").write_bytes(data)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("art", type=Path, nargs="?", default=ROOT / "out/city52/city52-art")
    build(parser.parse_args().art)
