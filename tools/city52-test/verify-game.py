"""Verify a full 195 scenario capture against the corresponding Steam game frames."""
import argparse
import json
import shutil
from datetime import datetime
from pathlib import Path

import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

ROOT = Path(__file__).resolve().parents[2]
TEST = ROOT / "out/city52"
ART = TEST / "city52-art"
TAGS = ["empty", "start", "middle", "approach", "end", "occupation", "occupied", "after"]


def read_events(path):
    return [json.loads(line) for line in path.read_text(encoding="utf8").splitlines()]


def game_frames(directory, events):
    shots = [row for row in events if row["event"] == "frame"]
    if [row["tag"] for row in shots] != TAGS:
        raise ValueError("The game did not capture all phases in order")
    frames = sorted(directory.glob("??????????????_*.jpg"))
    used = set()
    result = {}

    for row in shots:
        t = row["time"] / 1000
        matches = []
        for path in frames:
            stamp = datetime.strptime(path.stem.split("_")[0], "%Y%m%d%H%M%S").timestamp()
            if path not in used and -1.0 < stamp - t < 1.0:
                matches.append(path)

        if not matches:
            raise ValueError(f"Missing Steam frame for {row['tag']}")
        result[row["tag"]] = matches[0]
        used.add(matches[0])

    return result


def territory_masks():
    layout = json.loads((ART / "game/place.json").read_text())
    pieces = json.loads((ART / "pieces.json").read_text())["pieces"]
    coverage = np.zeros((1080, 1920), dtype=np.uint8)
    counts = {}

    for city in ("8", "13", "52"):
        x, y, width, height = layout[city]
        data = (ART / "game" / f"area{city}.g1t").read_bytes()
        dimensions = data[38]
        size = (1 << (dimensions & 15), 1 << (dimensions >> 4))
        tex = Image.frombytes("RGBA", size, data[56:], "bcn", 3)
        mask = np.asarray(tex.getchannel("A"))[:height, :width] >= 128
        coverage[y:y+height, x:x+width] += mask
        counts[city] = int(mask.sum())

    overlap = int(np.count_nonzero(coverage > 1))
    correct = overlap == 0 and all(counts[c] == pieces[c]["pixels"] for c in counts)
    return correct, {"pixels": counts, "overlap": overlap}


def verify(directory, output):
    events = read_events(TEST / "visual-test.jsonl")
    frames = game_frames(directory, events)
    images = {tag: Image.open(path).convert("RGB") for tag, path in frames.items()}
    if any(im.size != (1920, 1080) for im in images.values()):
        raise ValueError("Expected 1920 by 1080 game frames")
    rgb = {tag: np.asarray(im).astype(np.int16) for tag, im in images.items()}
    snapshots = {e["tag"]: e for e in events if e["event"] == "map"}
    points = [e for e in events if e["event"] == "path"]
    if not points:
        raise ValueError("Missing native portrait positions")
    source = np.array([1164, 265])
    target = np.array([1206, 236])
    errors = [np.linalg.norm(np.array([e["x"], e["y"]]) -
              (source + e["t"] * (target - source))) for e in points]
    path_ok = all(e["src"] == 13 and e["dst"] == 52 for e in points)
    path_ok &= points[0]["t"] == 0 and points[-1]["t"] == 1
    path_ok &= max(errors) < 0.01
    exterior = ImageChops.lighter(
        Image.open(ART / "game/area52.png").getchannel("A").crop((0, 0, 77, 83)),
        Image.open(ART / "outline_52.png").getchannel("A"))
    y, x = np.mgrid[201:284, 1165:1242]
    mask = (np.asarray(exterior.filter(ImageFilter.MaxFilter(9))) == 0) & ((y < 237) | (x > 1228))
    dark = {}

    for tag in ("occupation", "occupied"):
        delta = (rgb[tag] - rgb["empty"])[201:284, 1165:1242].mean(axis=2)[mask]
        dark[tag] = float((delta < -30).mean())

    # Off-centre points avoid the white lettering and anti-aliased flag outlines.
    samples = {"flag52": (1198, 228), "flag8": (1240, 237), "flag13": (1156, 257),
               "territory52": (1206, 268), "westRoad": (1183, 244), "eastRoad": (1226, 236)}
    pixels = {tag: {name: rgb[tag][y, x].tolist() for name, (x, y) in samples.items()}
              for tag in ("empty", "after")}
    neutral, owned = pixels["empty"], pixels["after"]
    blue = lambda v: v[2] > max(v[:2]) + 100
    roads_ok = all(min(pixels[tag][name]) > 155 and
                   max(pixels[tag][name]) - min(pixels[tag][name]) < 65
                   for tag in pixels for name in ("westRoad", "eastRoad"))
    pos = json.loads((TEST / "occupation52-position.json").read_text())
    before, after = snapshots["empty"], snapshots["after"]
    regions_ok, regions = territory_masks()
    checks = {"territories": regions_ok, "portrait": bool(path_ok),
        "vacant": before["force"] == 0 and min(neutral["flag52"]) > 245,
              "occupied": after["force"] == 1 and blue(owned["flag52"]) and blue(owned["territory52"]) and
                          after["areas"][1]["color"] == after["areas"][2]["color"],
              "occupationPosition": pos["calibrated"] and pos["wanted"] == pos["measured"],
              "occupationExterior": max(dark.values()) < 0.01, "roads": roads_ok}
    report = {"pid": events[0]["pid"], "scenario": 195004, "checks": checks, "territories": regions,
              "samples": pixels, "maxPortraitErrorPixels": float(max(errors)), "portraitFrames": len(points),
              "portraitStart": points[0], "portraitEnd": points[-1], "occupation": pos,
              "exteriorPixelCount": int(mask.sum()), "darkenedFraction": dark,
              "screenshots": {tag: path.name for tag, path in frames.items()}}
    output.mkdir(parents=True, exist_ok=True)
    (output / "verification.json").write_text(json.dumps(report, indent=2), encoding="utf8")
    shutil.copyfile(TEST / "visual-test.jsonl", output / "events.jsonl")
    for tag, file in frames.items():
        shutil.copyfile(file, output / (tag + ".jpg"))
    sheet = Image.new("RGB", (4*310, 2*240), "#202124")
    pen = ImageDraw.Draw(sheet)
    font = ImageFont.truetype("C:/Windows/Fonts/malgun.ttf", 16)
    captions = ["공백지", "복양 출발", "이동 중", "제북 도착 직전", "제북 도착", "점령 시작", "세력색 전환", "점령 후"]

    for i, (tag, caption) in enumerate(zip(TAGS, captions)):
        x, y = (i % 4) * 310, (i // 4) * 240
        crop = images[tag].crop((1100, 150, 1300, 290)).resize((300, 210))
        sheet.paste(crop, (x, y))
        pen.text((x+4, y+211), caption, font=font, fill="white")

    sheet.save(output / "timeline.jpg", quality=96)
    print(json.dumps(checks))
    return all(checks.values())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("screenshots", type=Path)
    parser.add_argument("--output", type=Path, default=TEST / "visual-evidence/final")
    options = parser.parse_args()
    raise SystemExit(0 if verify(options.screenshots, options.output) else 1)
