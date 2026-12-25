"""Extract the ceremony board and its eight independently movable meshes."""

from io import BytesIO
from math import cos, pi, sin
from pathlib import Path
import struct
from zipfile import ZipFile

import numpy as np
from PIL import Image, ImageDraw


assets = Path(__file__).resolve().parents[2] / "src/scripting/managed/S8.Titles/assets"
with ZipFile(assets / "lineage-ceremony-assembly.zip") as archive:
    original = archive.read("36")

image = Image.frombytes("RGBA", (2048, 2048), original[56:], "bcn", 3)
image = image.crop((512, 512, 1536, 1536))
header = bytearray(original[:56])
header[38] = 0xAA
struct.pack_into("<I", header, 8, 56 + 1024 * 1024)

with BytesIO() as output:
    image.save(output, "DDS", pixel_format="DXT5")
    (assets / "lineage-ceremony-board.g1t").write_bytes(header + output.getvalue()[128:])

# The four corners describe one piece before it is rotated around the board.
# Each vertex stores its board-space position followed by its atlas coordinates.
corners = [(336, 88), (688, 88), (594, 317), (430, 317)]
mesh = bytearray(struct.pack("<4sII", b"S8CM", 1, 8))
for piece in range(8):
    angle = piece * pi / 4
    for x, y in corners:
        x, y = x - 512, y - 512
        x, y = x * cos(angle) - y * sin(angle), x * sin(angle) + y * cos(angle)
        mesh.extend(struct.pack("<4f", x / 512, -y / 512, (x + 512) / 1024, (y + 512) / 1024))

(assets / "lineage-ceremony-board.mesh").write_bytes(mesh)

with ZipFile(assets / "lineage-ceremony-motion.zip") as archive:
    original = archive.read("73")
image = Image.frombytes("RGBA", (1024, 512), original[56:], "raw", "BGRA")
image = image.resize((1024, 576), Image.Resampling.LANCZOS).crop((398, 169, 628, 382))
image = image.resize((512, 512), Image.Resampling.LANCZOS)
mask = Image.new("L", image.size)
ImageDraw.Draw(mask).ellipse((1, 1, 510, 510), fill=255)
pixels = np.asarray(image).astype(np.int16)
keep = ((pixels[:, :, 0] - pixels[:, :, 1] > 8) |
        (pixels[:, :, :3].max(axis=2) < 15))
alpha = np.minimum(pixels[:, :, 3], np.asarray(mask)) * keep
image.putalpha(Image.fromarray(alpha.astype(np.uint8)))
header = bytearray((assets / "lineage-ceremony-rim.g1t").read_bytes()[:56])
header[38] = 0x99
struct.pack_into("<I", header, 8, 56 + 512 * 512)

with BytesIO() as output:
    image.save(output, "DDS", pixel_format="DXT5")
    (assets / "lineage-ceremony-yin.g1t").write_bytes(header + output.getvalue()[128:])
