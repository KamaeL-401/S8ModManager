"""Separate the ceremony flash from the retired board animation."""

from io import BytesIO
from pathlib import Path
import struct
from zipfile import ZIP_DEFLATED, ZipFile

import numpy as np
from PIL import Image


assets = Path(__file__).resolve().parents[2] / "src/scripting/managed/S8.Titles/assets"
header = bytearray((assets / "lineage-ceremony-rim.g1t").read_bytes()[:56])
header[38] = 0x89
struct.pack_into("<I", header, 8, 56 + 512 * 256)

y, x = np.mgrid[:576, :1024]
x = (x - 512) / 288
y = (y - 288) / 288
radius = np.hypot(x, y)
angle = np.arctan2(y, x)
random = np.random.default_rng(402)
beam = np.zeros((576, 1024))

for direction, width, power in zip(random.uniform(-np.pi, np.pi, 105),
                                    random.uniform(.0015, .025, 105),
                                    random.uniform(.20, 1, 105)):
    delta = np.abs((angle - direction + np.pi) % (2 * np.pi) - np.pi)
    beam = np.maximum(beam, power * np.exp(-.5 * (delta / width) ** 2))

field = (.85 * beam + .78 * np.exp(-((radius - .36) / .29) ** 2))
field *= np.clip((radius - .07) / .18, 0, 1) * np.exp(-.6 * radius)

with ZipFile(assets / "lineage-ceremony-motion.zip") as original, \
     ZipFile(assets / "lineage-ceremony-flash.zip", "w", ZIP_DEFLATED, compresslevel=3) as result:
    for frame in range(91, 98):
        strength = (frame - 91) * 1.15 / 3 if frame <= 94 else 1.15 + (frame - 94) * .95 / 3
        alpha = Image.fromarray(np.clip(field * strength * 255, 0, 255).astype(np.uint8))
        light = Image.new("RGBA", (1024, 576), (255, 250, 232, 0))
        light.putalpha(alpha)

        with BytesIO() as output:
            light.resize((512, 256), Image.Resampling.LANCZOS).save(output, "DDS", pixel_format="DXT5")
            result.writestr(str(frame), header + output.getvalue()[128:])

    for frame in range(98, 132):
        result.writestr(str(frame), original.read(f"flash/{frame}"))
