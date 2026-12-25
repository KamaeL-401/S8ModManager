"""Build an offline gallery from the installed Korean PK textures and music.
Usage: python tools/chronicle_gallery.py GAME_DIRECTORY OUTPUT.html (requires Pillow, lz4 and ffmpeg).
"""
import argparse
import base64
import csv
import html
import io
import mmap
import re
import struct
import subprocess
import sys
from pathlib import Path

import lz4.block
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "docs/research/city-facility"))
from fdata import records


def preview(archive, record):
    at, size, stored, length = record[:4]
    pos = at + size - stored
    if stored == length:
        data = archive[pos:at + size]
    else:
        data = bytearray()
        while pos < at + size and len(data) < length:
            n, = struct.unpack_from("<H", archive, pos)
            if pos + 10 + n > at + size:
                raise ValueError("Truncated background texture")
            data.extend(lz4.block.decompress(archive[pos + 10:pos + 10 + n], uncompressed_size=65536))
            pos += 10 + n

    if len(data) != length or data[:8] != b"GT1G0600" or data[37] != 0x5b:
        raise ValueError("Unexpected EventBG texture format")
    dims = data[38]
    image = Image.frombytes("RGBA", (2 ** (dims & 15), 2 ** (dims >> 4)), bytes(data[56:]), "bcn", 3)
    image = image.crop(image.getbbox()).convert("RGB")
    image.thumbnail((384, 216), Image.Resampling.LANCZOS)
    encoded = io.BytesIO()
    image.save(encoded, format="JPEG", quality=82)

    return base64.b64encode(encoded.getvalue()).decode()


def music_preview(archive, key):
    # KTSR streaming records carry a stock sound ID followed by the offset to their KOVS data.
    needle = struct.pack("<II", key, 32)
    pos = archive.find(needle)
    if pos < 8 or archive[pos - 8:pos - 4] != bytes.fromhex("09 d4 f4 15"):
        raise ValueError(f"Missing sound-bank entry {key:08x}")
    start = pos - 8 + 32
    size, = struct.unpack_from("<I", archive, start + 4)
    if archive[start:start + 4] != b"KOVS" or start + 32 + size > len(archive):
        raise ValueError(f"Invalid KOVS sound {key:08x}")
    ogg = bytearray(archive[start + 32:start + 32 + size])
    for i in range(256):
        ogg[i] ^= i
    if ogg[:4] != b"OggS":
        raise ValueError("Unsupported sound encoding")
    clip = subprocess.run(["ffmpeg", "-v", "error", "-i", "pipe:0", "-t", "8", "-f", "mp3", "pipe:1"],
                          input=ogg, stdout=subprocess.PIPE, check=True)

    return base64.b64encode(clip.stdout).decode()


def build(game, output):
    assets = (ROOT / "src/scripting/managed/S8.Scripting/ChronicleAssets.cs").read_text(encoding="utf-8-sig")
    names = re.findall(r'public static ChronicleBackground (\w+) .*?new\((\d+), "([^"]+)"\)', assets)
    pack = game / "0002"

    with (pack / "EventBGTexture.fdata.info").open(encoding="utf-8-sig") as info:
        textures = {}
        for row in csv.DictReader(info):
            if row["ResName"].startswith("R_G1T"):
                name = re.search(r"texture_stl_event_bg_(\d+)", row["ResName"])
                if name:
                    textures[int(name[1])] = (name[0], row["ResHash"])

    if set(textures) != {int(slot) for _, slot, _ in names}:
        raise ValueError("Installed EventBG manifest and SDK catalogue differ")
    cards = []
    with (pack / "0x98561b5c.fdata").open("rb") as file, mmap.mmap(file.fileno(), 0,
        access=mmap.ACCESS_READ) as archive:
        by_key = {rec[5]: rec for rec in records(archive)}
        for symbol, slot, title in names:
            texture, key = textures[int(slot)]
            picture = preview(archive, by_key[int(key, 16)])
            cards.append(f'<figure><img alt="{html.escape(title)}" src="data:image/jpeg;base64,{picture}">'
                         f'<figcaption><b>{html.escape(title)}</b><code>ChronicleBackground.{symbol}</code>'
                         f'<small>{texture} · {key}</small></figcaption></figure>')

    music = re.findall(r'public static ChronicleMusic (\w+) .*?new\(\d+, "([^"]+)", (0x[0-9a-f]+)\)', assets)
    tracks = []
    with (pack / "data/0x272c6efb.file").open("rb") as file, mmap.mmap(file.fileno(), 0,
        access=mmap.ACCESS_READ) as bank:
        for symbol, source, key in music:
            audio = music_preview(bank, int(key, 16))
            tracks.append(f'<figure><figcaption><b>{html.escape(source)}</b><code>ChronicleMusic.{symbol}</code>'
                          f'<audio controls preload="none" src="data:audio/mpeg;base64,{audio}"></audio></figcaption></figure>')

    output.write_text('''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width">
<title>연의전 에셋</title><style>body{font:16px system-ui;background:#faf8f3;color:#29251e;margin:2rem}
main{display:grid;grid-template-columns:repeat(auto-fit,minmax(245px,1fr));gap:1.1rem}
figure{margin:0;background:white;border:1px solid #ddd}img{width:100%;height:155px;object-fit:contain;background:#272521}
figcaption{padding:10px}small,code{display:block;margin-top:5px}small{color:#655f56}</style>
<h1>연의전 에셋</h1><nav><a href="#backgrounds">배경</a> · <a href="#music">음악</a></nav>
<h2 id="backgrounds">배경</h2><p>그림 아래의 C# 이름을 장면에 사용합니다. 마지막 줄은 설치본의 텍스처 이름과 리소스 해시입니다.</p>
<main>''' + "".join(cards) + '</main><h2 id="music">음악</h2><p>원작 사용 장면과 기본 음원의 처음 8초입니다.</p><main>'
                      + "".join(tracks) + "</main></html>", encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    build(args.game, args.output)
