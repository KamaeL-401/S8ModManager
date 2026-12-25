"""Pack docs/design/pungun-logo.png into the start-screen logo texture."""

from io import BytesIO
from pathlib import Path
import struct

from PIL import Image

root = Path(__file__).resolve().parents[2]
assets = root / "src/scripting/managed/S8.Titles/assets"

# 텍스처는 2의 거듭제곱 크기여야 한다: 512x256 칸 위쪽에 로고를 맞춰 넣는다.
logo = Image.open(root / "docs/design/pungun-logo.png").convert("RGBA")
height = round(logo.height * 512 / logo.width)
canvas = Image.new("RGBA", (512, 256), (0, 0, 0, 0))
canvas.paste(logo.resize((512, height), Image.Resampling.LANCZOS), (0, 256 - height))

header = bytearray((assets / "lineage-ceremony-rim.g1t").read_bytes()[:56])
header[38] = 0x89  # 가로 2^9, 세로 2^8
struct.pack_into("<I", header, 8, 56 + 512 * 256)

with BytesIO() as output:
    canvas.save(output, "DDS", pixel_format="DXT5")
    (assets / "title-start-logo.g1t").write_bytes(header + output.getvalue()[128:])
