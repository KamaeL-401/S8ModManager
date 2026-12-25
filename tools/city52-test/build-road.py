"""Connect Jibei to Jinan and Puyang on the 2K middle map."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/scheme-title"))
from build_titles import g1t


def build(source=ROOT / "out", destination=None):
    test = source / "city52"
    art = test / "city52-art"
    game = destination or art / "game"
    path = game / "place.json"
    layout = json.loads(path.read_text(encoding="utf8"))
    reg = json.loads((source / "departure52/registration.json").read_text(encoding="utf8"))
    origin = np.array(reg["road"])
    stock = {c["sprite"]: np.array(c["marker"]) - origin for c in reg["cities"]}
    centre = np.array(json.loads((art / "pieces.json").read_text())["seed52"]) - origin
    road = Image.open(test / "san8/UITexture2K/910_prt_map_base_m_road.png").convert("RGBA")

    # Draw the two branches in the foreground road pane.
    margin = 14
    lo = np.minimum.reduce([centre, stock[8], stock[13]]).astype(int) - margin
    hi = np.maximum.reduce([centre, stock[8], stock[13]]).astype(int) + margin + 1
    scale = 4
    overlay = Image.new("RGBA", tuple((hi - lo) * scale))
    pen = ImageDraw.Draw(overlay)
    t = np.linspace(0, 1, 61)[:, None]

    for width, color in [(10, (82, 72, 54, 65)), (7, (89, 78, 60, 190)), (4, (255, 244, 219, 255))]:
        for city, bend in [(8, [20, -4]), (13, [-25, 2])]:
            curve = (1-t)**2 * centre + 2*t*(1-t)*(centre + bend) + t*t*stock[city]
            pen.line([tuple(v) for v in ((curve-lo)*scale).round().astype(int)], fill=color, width=width*scale)

    overlay = overlay.resize(tuple(hi-lo), Image.Resampling.LANCZOS)
    # The dynamic territory covers part of the native 8-13 road. Restore the
    # original pixels under the fork, extending three pixels across the border
    # so texture filtering cannot open a seam. Leave both old junctions alone.
    area = Image.open(art / "area_52.png").getchannel("A")
    left, top, width, height = layout["52"]
    if area.size != (width, height):
        raise ValueError("Jibei territory does not match place.json")
    mask = Image.new("L", overlay.size)
    mask.paste(area, tuple(np.array([left, top]) - origin - lo))
    direct = road.crop((*lo, *hi))
    direct.putalpha(ImageChops.multiply(direct.getchannel("A"), mask.filter(ImageFilter.MaxFilter(7))))

    # Keep transparent RGB outside the repair unchanged for BC3 compression.
    direct.paste((0, 0, 0, 0), mask=direct.getchannel("A").point(lambda a: 255 if a == 0 else 0))
    overlay = Image.alpha_composite(direct, overlay)

    # Reuse the original marker's radial profile, excluding the two road exits.
    a = np.array(road)
    x, y = stock[8]
    rr = np.hypot(*np.mgrid[-12:13, -12:13])
    sample = a[y-12:y+13, x-12:x+13]
    yy, xx = np.mgrid[-12:13, -12:13]
    profile = np.array([np.median(sample[(abs(rr-r)<0.75)&(abs(xx)<=abs(yy)+.1)], axis=0) for r in range(13)])
    profile[-1, 3] = 0
    dot = np.stack([np.interp(rr, np.arange(13), v) for v in profile.T], axis=2).astype('uint8')
    overlay.alpha_composite(Image.fromarray(dot), tuple((centre-lo).astype(int)-12))
    padded = Image.new("RGBA", tuple(1 << (s-1).bit_length() for s in overlay.size))
    padded.paste(overlay)
    template = (game / "area52.g1t").read_bytes()
    (game / "road52.g1t").write_bytes(g1t(padded, template))
    frame = [*(origin+lo).tolist(), *overlay.size]

    if layout.get("road52") != frame:
        layout["road52"] = frame
        path.write_text(json.dumps(layout, ensure_ascii=False, indent=2) + "\n", encoding="utf8")


if __name__ == "__main__":
    build(*(Path(arg) for arg in sys.argv[1:]))
