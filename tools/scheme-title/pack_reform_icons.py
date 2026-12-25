"""Pack the technique tree's node artwork after build_reform_distribution.py.

The flower sprites and layout stay in reform-bloom. The centre stamp is drawn
separately so it never passes through the flower atlas's block compressor.
"""
import json
import math
import struct
import tempfile
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

from PIL import Image, ImageColor, ImageDraw, ImageFilter

ROOT = Path(__file__).resolve().parents[2]
DIST = ROOT / "out/reform-distribution"
REVIEW = DIST / "검토원화"
TONES = {"earth": "#6e4a8c", "fire": "#9c383b", "metal": "#596269",
         "water": "#416982", "wood": "#507657"}


def raw_texture(picture, template):
    width, height = picture.size
    pixels = picture.tobytes("raw", "BGRA")
    header = bytearray(template)
    header[37] = 1
    header[38] = ((height.bit_length() - 1) << 4) | (width.bit_length() - 1)
    struct.pack_into("<I", header, 8, len(header) + len(pixels))

    return header + pixels


def icon_faces(mask, tone):
    # Draw at 4x and filter once. At a 55px pane the disk is 52px and
    # the longest dimension of the emblem is 41px.
    mask = mask.crop(mask.getbbox())
    # Keep a rectangular stamp's outer corners clear of the circular rim.
    cx, cy = mask.width / 2, mask.height / 2
    radius = max(math.hypot(x + 0.5 - cx, y + 0.5 - cy)
                 for y in range(mask.height) for x in range(mask.width)
                 if mask.getpixel((x, y)) >= 48)
    scale = min(192 / max(mask.size), 107 / max(1, radius))
    mask = mask.resize(tuple(max(1, round(x * scale)) for x in mask.size),
                       Image.Resampling.LANCZOS).filter(ImageFilter.MaxFilter(3))

    for state in ("available", "focus", "muted", "ready"):
        picture = Image.new("RGBA", (256, 256))
        draw = ImageDraw.Draw(picture)
        fill = "#e7e2d8" if state == "muted" else "#f6f1e5"
        ink = (tuple(round(c * 0.3 + neutral * 0.7)
                     for c, neutral in zip(ImageColor.getrgb(tone), (133, 126, 117)))
               if state == "muted" else tone)

        if state in ("available", "focus"):
            ink = "#fff6dd"
            draw.ellipse((8, 8, 247, 247), fill=tone, outline=ink, width=6)
            if state == "focus":
                draw.ellipse((1, 1, 254, 254), outline=tone, width=5)
                draw.ellipse((19, 19, 236, 236), outline=ink, width=4)
        else:
            draw.ellipse((8, 8, 247, 247), fill=fill, outline=ink, width=8)

        picture.paste(ink, ((256-mask.width)//2, (256-mask.height)//2,
                            (256+mask.width)//2, (256+mask.height)//2), mask)
        if state in ("ready", "muted"):
            cell = Image.new("RGBA", (64, 64))
            cell.paste(picture.resize((48, 48), Image.Resampling.LANCZOS), (8, 0))
            yield state, cell
        else:
            yield state, picture.resize((64, 64), Image.Resampling.LANCZOS)


def unique_icon_faces(source):
    """Four gilt cloud ornaments around a lacquer seal, with the original emblem in gold."""
    with Image.open(source) as image:
        mask = image.convert("RGBA").getchannel("A")
    mask = mask.crop(mask.getbbox())

    # Fit the opaque silhouette (including rectangular seals) inside the inner rim.
    cx, cy = mask.width / 2, mask.height / 2
    radius = max(math.hypot(x + .5 - cx, y + .5 - cy)
                 for y in range(mask.height) for x in range(mask.width) if mask.getpixel((x, y)) >= 48)
    scale = min(176 / max(mask.size), 90 / max(1, radius))
    size = tuple(max(1, round(n * scale)) for n in mask.size)
    mask = mask.resize(size, Image.Resampling.LANCZOS)
    origin = ((256 - size[0]) // 2, (256 - size[1]) // 2)

    for state in ("available", "focus", "muted", "ready"):
        edge, bronze, gold, glint, lacquer = {
            "muted": ("#493624", "#816034", "#bc995a", "#dbbd80", "#443a2d"),
            "focus": ("#4c2e11", "#b37c2c", "#ffdb79", "#fff4bd", "#382611"),
        }.get(state, ("#442b14", "#936021", "#e5b755", "#ffe5a0", "#352719"))
        picture = Image.new("RGBA", (256, 256))
        draw = ImageDraw.Draw(picture)
        draw.ellipse((12, 12, 243, 243), fill=edge)
        draw.ellipse((17, 17, 238, 238), fill=bronze, outline=gold, width=5)
        draw.ellipse((26, 26, 229, 229), fill=lacquer, outline=edge, width=5)
        draw.ellipse((32, 32, 223, 223), outline=gold, width=4)

        # A raised lozenge and two scrolls on each cardinal point.
        crest = Image.new("RGBA", picture.size)
        ornament = ImageDraw.Draw(crest)
        for sign in (-1, 1):
            scroll = [(128 + sign*x, y) for x, y in
                      ((4, 24), (16, 13), (28, 10), (36, 14), (33, 22), (25, 23))]
            ornament.line(scroll, fill=edge, width=12, joint="curve")
            ornament.line(scroll, fill=gold, width=6, joint="curve")

        ornament.polygon([(128, 0), (144, 15), (128, 32), (111, 15)], fill=edge)
        ornament.polygon([(128, 4), (139, 15), (128, 26), (117, 15)], fill=gold)
        ornament.polygon([(128, 4), (128, 16), (117, 15)], fill=glint)
        for turn in range(4):
            picture.alpha_composite(crest.rotate(90 * turn))

        # Broad facets remain legible after the game scales the seal to about 52 px.
        for start in (28, 118, 208, 298):
            draw.arc((18, 18, 237, 237), start, start + 32, fill=glint, width=5)
        if state == "focus":
            draw.ellipse((27, 27, 228, 228), outline=glint, width=7)
        picture.paste(ImageColor.getrgb(bronze), (origin[0], origin[1] + 3), mask)
        picture.paste(ImageColor.getrgb(gold), origin, mask)

        if state in ("ready", "muted"):
            cell = Image.new("RGBA", (64, 64))
            cell.paste(picture.resize((48, 48), Image.Resampling.LANCZOS), (8, 0))
            yield state, cell
        else:
            yield state, picture.resize((64, 64), Image.Resampling.LANCZOS)


def pack_icons():
    folder = DIST / "reform-bloom"
    nodes = json.loads((folder / "nodes.json").read_text(encoding="utf-8"))
    template = (folder / "ready-00.g1t").read_bytes()[:56]
    balance = ROOT / "src/scripting/managed/S8.Titles/assets/technique-balance.json"
    output = ROOT / "resources/reform-node-icons.zip"

    with tempfile.TemporaryDirectory(dir=output.parent) as temporary:
        target = Path(temporary) / output.name
        with ZipFile(target, "w") as pack:
            def add(name, picture):
                entry = ZipInfo(name)
                entry.compress_type = ZIP_DEFLATED
                pack.writestr(entry, raw_texture(picture, template))

            def add_faces(key, stem, source):
                tone = TONES[key.split("_tech_")[1].split("_")[0]]
                with Image.open(source) as image:
                    mask = image.convert("RGBA").getchannel("A")
                for state, picture in icon_faces(mask, tone):
                    add(stem.format(state), picture)

            for i, node in enumerate(nodes):
                key = node["Key"]
                source = REVIEW / "기법별" / f"{i+1:02}-{node['Name'].strip()}.png"
                add_faces(key, "{}-" + f"{i:02}.g1t", source)
                bounds = node["Bloom"]
                flowers = Image.new("RGBA", tuple(bounds[2:]))

                with Image.open(REVIEW / "변환전" / f"bloom-{i:02}.png") as atlas:
                    # The final part is the centre stamp. Only bake the petals.
                    if node["Parts"][-1][6:8] != [1, 1]:
                        raise ValueError(f"Missing final stamp for {key}")
                    for x, y, w, h, sx, sy, *_ in node["Parts"][:-1]:
                        petal = atlas.crop((sx+4*w, sy, sx+5*w, sy+h))
                        flowers.alpha_composite(petal, (x, y))

                add(f"flowers-{i:02}.g1t", flowers)

            for technique in json.loads(balance.read_text(encoding="utf-8"))["techniques"].values():
                art = technique.get("art")
                if not art or not (folder / "unique" / art / "layout.json").is_file():
                    continue
                for state, picture in unique_icon_faces(ROOT / "resources/unique-techniques" / (art + ".png")):
                    add(f"unique/{art}/{state}.g1t", picture)

        with ZipFile(target) as pack:
            if bad := pack.testzip():
                raise ValueError(f"Corrupt node texture: {bad}")

        target.replace(output)


if __name__ == "__main__":
    pack_icons()
