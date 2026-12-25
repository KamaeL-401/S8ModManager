"""혼인 전용 장수 초상(1024x1536 RGBA)을 게임 얼굴 추가 칸 파일(EDIT_KAO_L/M/S/SS_<칸>.bin.zp)로 만든다.

사용: python build_marriage_faces.py <초상 폴더> <출력 폴더> <s8-mod-assets.exe> [첫 칸]
첫 칸을 주면 초상 01~ 을 그 칸부터 차례로 둔다(10PK 배우자 여덟: 984).
출력 폴더 아래 EDIT_KAO_L 등 네 폴더가 생긴다. 칸 번호는 SLOTS 순서(초상 파일 이름 앞 두 자리)를 따른다.

형식(기존 칸 파일에서 확인, 2026-12-07):
- zp1 묶음: "zp1\0", 풀린 길이, 블록 크기 0x40000, 블록 수, 블록별 (압축 길이+4) 표, 2048 바이트부터 블록들.
  블록마다 u32 압축 길이 + zlib 자료, 128 바이트 정렬.
- 안은 G1T 그림 하나(머리말 0x34 바이트, 밉맵 1장).
  L·M 1024x1024 BC3(투명 바탕 상반신), S 512x512 BC1(회색 바탕), SS 64x64 BC3(투명 바탕, 머리~어깨).
- 구도: L 은 x 184~838, 위에서 900줄까지, M 은 x 28~607, 위에서 900줄까지 상반신이 놓인다.
"""
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

import numpy as np
from PIL import Image

# 초상 파일 이름 앞 두 자리 → 칸. 얼굴 번호는 7000+칸. 사용자 개인 칸(앞쪽)과 겹치지 않게 맨 끝을 쓴다.
# 01~07 은 혼인 장수 일곱(993~999), 08 은 견희 이스터에그용 추가 얼굴(992).
SLOTS = {"01": 993, "02": 994, "03": 995, "04": 996, "05": 997, "06": 998, "07": 999, "08": 992}
BLOCK = 0x40000

# 종류: (크기, 형식 바이트, 압축 이름)
KINDS = {"L": (1024, 0x08, "bc3"), "M": (1024, 0x08, "bc3"), "S": (512, 0x06, "bc1"), "SS": (64, 0x08, "bc3")}


def g1t(pixels: bytes, size: int, fmt: int) -> bytes:
    side = size.bit_length() - 1
    body = bytes([0x10, fmt, side * 16 + side, 0, 0, 0x10, 0x21, 0x10]) + struct.pack("<III", 12, 0, 0x01000000)
    head_len = 0x1C + 4
    total = head_len + len(body) + len(pixels)
    head = b"GT1G0600" + struct.pack("<IIIIII", total, 0x1C, 1, 0, 0, 4)

    return head + body + pixels


def zp(data: bytes) -> bytes:
    blocks = [data[i:i + BLOCK] for i in range(0, len(data), BLOCK)]
    packed = [zlib.compress(b, 9) for b in blocks]
    out = bytearray(b"zp1\0" + struct.pack("<III", len(data), BLOCK, len(blocks)))
    out += b"".join(struct.pack("<I", len(p) + 4) for p in packed)
    out += bytes(2048 - len(out))

    for p in packed:
        out += struct.pack("<I", len(p)) + p
        out += bytes(-len(out) % 128)

    return bytes(out)


def place(portrait: Image.Image, left: int, right: int, bottom: int) -> Image.Image:
    height = bottom
    width = round(portrait.width * height / portrait.height)
    scaled = portrait.resize((width, height), Image.LANCZOS)
    canvas = Image.new("RGBA", (1024, 1024), (0, 0, 0, 0))
    canvas.alpha_composite(scaled, ((left + right) // 2 - width // 2, 0))

    return canvas


def icon_box(large: Image.Image) -> tuple[int, int, int, int]:
    # 원본 장수 목록 아이콘처럼 머리 끝부터 어깨까지 들어가는 정사각형(L 1024 안에서 한 변 430).
    # 얼굴만 크게 잡으면 목록 액자에서 이마·눈만 보였다(12-12).
    side = 430
    alpha = np.array(large)[:, :, 3] > 128
    rows = np.where(alpha.any(axis=1))[0]
    top = int(rows[0])
    cols = np.where(alpha[top:top + 240].sum(axis=0) > 3)[0]
    center = (int(cols[0]) + int(cols[-1])) // 2
    left = min(max(center - side // 2, 0), 1024 - side)
    y = min(max(top - 12, 0), 1024 - side)

    return left, y, left + side, y + side


def images(portrait: Image.Image) -> dict[str, Image.Image]:
    large = place(portrait, 184, 838, 900)
    middle = place(portrait, 28, 607, 900)
    background = Image.new("RGBA", (654, 654), (108, 118, 132, 255))
    background.alpha_composite(large.crop((184, 30, 838, 684)))
    small = background.resize((512, 512), Image.LANCZOS)
    tiny = large.crop(icon_box(large))  # 투명 바탕 그대로

    return {"L": large, "M": middle, "S": small, "SS": tiny.resize((64, 64), Image.LANCZOS)}


def main(source: Path, output: Path, tool: Path, first: int | None = None) -> None:
    global SLOTS
    portraits = sorted(source.glob("*.png"))
    if first is not None:
        SLOTS = {p.name[:2]: first + i for i, p in enumerate(portraits)}
    unknown = [p.name for p in portraits if p.name[:2] not in SLOTS]
    if unknown or len(portraits) != len(SLOTS):
        raise SystemExit(f"초상은 01~08 로 시작하는 {len(SLOTS)}장이어야 합니다: {unknown or len(portraits)}")

    with tempfile.TemporaryDirectory() as work:
        for path in portraits:
            slot = SLOTS[path.name[:2]]
            for kind, picture in images(Image.open(path).convert("RGBA")).items():
                size, fmt, codec = KINDS[kind]
                png, raw = Path(work) / f"{kind}.png", Path(work) / f"{kind}.bin"
                picture.save(png)
                subprocess.run([str(tool), "bc-raw", codec, str(png), str(raw)], check=True)
                folder = output / f"EDIT_KAO_{kind}"
                folder.mkdir(parents=True, exist_ok=True)
                (folder / f"EDIT_KAO_{kind}_{slot}.bin.zp").write_bytes(zp(g1t(raw.read_bytes(), size, fmt)))
                if kind == "L":
                    picture.save(output / f"preview_{slot}.png")

            print(slot, path.name)


if __name__ == "__main__":
    main(Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3]), int(sys.argv[4]) if len(sys.argv) > 4 else None)
