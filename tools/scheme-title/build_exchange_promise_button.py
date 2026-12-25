"""낮 교류 화면 아래 명령띠의 단추 그림 「약속」을 원본 「대련」 단추와 같은 모양으로 만든다.

원본: 그림 묶음 070_kouryu_txt(한국어 판, 조각 42장 = 명령 7개 x 상태 6장)와 070_kouryu_txt_pk(12장).
조각 이름은 070_txt_btn_command_<명령>_<상태 0~5>, 그림 번호는 0xA30 + 조각 순번(대련 = 0xA42).
조각은 바탕 판이 없는 금색 아이콘 + 글자 그림이다(바탕 붉은 판은 게임이 따로 그린다).
상태 0 보통(금색), 1·2·4 마우스 올림 계열(갈색 + 주황빛), 3 비활성(은색), 5 비활성 눌림(짙은 회색).

만드는 법
- 글자: 게임 글꼴(0x4d6df5f2.fdata, build_unique_nodes.py 와 같은 읽기)로 「약속」을 원본 글자 자리·높이에 맞춰 그린다.
- 아이콘: 두루마리(서약서) 실루엣을 새로 그린다. 원본 아이콘 자리·크기에 맞춘다.
- 꾸밈: 원본 대련 조각에서 글자·아이콘 몸통(투명도 250 이상)을 뺀 바깥 화소를 몸통 모양의 41x41 겹침 커널로
  최소제곱 추정(번짐·그림자·빛무리)한 뒤 새 모양에 그대로 입힌다. 몸통 안은 상태별 가로줄 평균 색 + 원본 거칠기.

  python build_exchange_promise_button.py [출력 폴더]   (기본 out/exchange-promise-button)

출력: <출력>/original/ (원본 PNG·layout.json), <출력>/promise/ (새 PNG·G1T), <출력>/compare.png
"""
import json
import mmap
import os
import struct
import sys
from io import BytesIO
from pathlib import Path

import lz4.block
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_titles import g1t  # noqa: E402

root = Path(__file__).resolve().parents[2]
game = Path(os.environ.get("SAN8R_GAME_DIR", "C:/Program Files (x86)/Steam/steamapps/common/SAN8R"))
out_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else root / "out/exchange-promise-button"

# (이름, 묶음 이름, 그림 파일, 기록 번호, 번호 시작) - 기록 번호 N 은 그림, N+1 은 조각표. 한국어 판.
PACKS = [
    ("2k", "TexturePack_LangGlobal2K_070_kouryu_txt_KR", "0x16527403", 48, 0xA30, 0x1B3D8AD9),
    ("4k", "TexturePack_LangGlobal4K_070_kouryu_txt_KR", "0xb7a63005", 48, 0xA30, 0x2B9E0A97),
    ("pk2k", "TexturePack_LangPKGlobal2K_070_kouryu_txt_pk_KR", "0x88aed061", 48, 0xA5A, 0x76C08F82),
    ("pk4k", "TexturePack_LangPKGlobal4K_070_kouryu_txt_pk_KR", "0x4c6a639f", 48, 0xA5A, 0xF10017C0),
]
REFERENCE = "070_txt_btn_command_practice_"   # 대련
NEW_NAME = "070_txt_btn_command_promise_"
STATES = 6
KERNEL = 20                                   # 겹침 커널 반지름(4K 기준 화소)


# ---------------------------------------------------------------- fdata 읽기
def lz4_stream(src, start, end, out):
    i = start
    while i < end:
        token = src[i]
        i += 1
        n = token >> 4

        if n == 15:
            while True:
                b = src[i]
                i += 1
                n += b
                if b != 255:
                    break

        out += src[i:i + n]
        i += n
        if i >= end:
            break
        offset = src[i] | (src[i + 1] << 8)
        i += 2
        m = token & 15

        if m == 15:
            while True:
                b = src[i]
                i += 1
                m += b
                if b != 255:
                    break

        m += 4
        pos = len(out) - offset
        if offset >= m:
            out += out[pos:pos + m]
        else:
            out += (bytes(out[pos:pos + offset]) * (m // offset + 1))[:m]


def records(mm):
    at = 16
    while at + 48 <= len(mm) and mm[at:at + 8] == b"IDRK0000":
        size, = struct.unpack_from("<Q", mm, at + 8)
        stored, unpacked = struct.unpack_from("<QQ", mm, at + 16)
        _, key, kind = struct.unpack_from("<III", mm, at + 32)
        yield at, size, stored, unpacked, key, kind
        at = (at + size + 15) & ~15


def unpack(mm, rec):
    at, size, stored, unpacked = rec[:4]
    pos = at + size - stored
    if stored == unpacked:
        return bytes(mm[pos:pos + stored])
    out = bytearray()
    end = at + size

    while pos < end and len(out) < unpacked:
        length, = struct.unpack_from("<H", mm, pos)
        lz4_stream(mm, pos + 10, pos + 10 + length, out)
        pos += 10 + length

    return bytes(out)


def dds(width, height, data):
    header = struct.pack("<4sIIIIIII44sII4sIIIII", b"DDS ", 124, 0x81007, height, width, len(data), 0, 1,
                         b"\0" * 44, 32, 4, b"DXT5", 0, 0, 0, 0, 0) + struct.pack("<5I", 0x1000, 0, 0, 0, 0)
    return header[:128] + data


def read_pack(spec):
    """그림(RGBA)·G1T 머리 56바이트·조각 목록(이름, UV 네 모서리, 화소 사각형)을 돌려준다."""
    _, _, file, index, _, key = spec
    with open(game / "0002" / f"{file}.fdata", "rb") as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as mm:
        recs = list(records(mm))
        if recs[index][4] != key:
            raise SystemExit(f"{file} 의 {index}번 기록 열쇠가 다르다: {recs[index][4]:#x} != {key:#x}")
        texture, table = unpack(mm, recs[index]), unpack(mm, recs[index + 1])

    width, height = 1 << (texture[38] & 15), 1 << (texture[38] >> 4)
    picture = Image.open(BytesIO(dds(width, height, texture[56:]))).convert("RGBA")
    sprites = []

    for j in range(struct.unpack_from("<I", table, 0)[0]):
        entry = table[4 + j * 104:4 + (j + 1) * 104]
        name = entry[:64].split(b"\0")[0].decode()
        _, u0, v0, u1, _, _, _, _, v1, _ = struct.unpack_from("<i9f", entry, 64)

        # 값 순서: 왼위(u,v) 오른위(u,v) 왼아래(u,v) 오른아래(u,v) -> 위에서 u1 은 오른위 u, v1 은 왼아래 v
        sprites.append(dict(name=name, uv=[u0, v0, u1, v1], rect=[round(u0 * width), round(v0 * height),
                                                                    round(u1 * width), round(v1 * height)]))

    return picture, bytes(texture[:56]), sprites


# ---------------------------------------------------------------- 게임 글꼴
def load_font():
    archive = (game / "0002/0x4d6df5f2.fdata").read_bytes()
    record = archive.index(bytes.fromhex("be41518e")) - 36
    font = bytearray()
    cursor = record + 56

    while len(font) < struct.unpack_from("<Q", archive, record + 24)[0]:
        length = struct.unpack_from("<H", archive, cursor)[0]
        font.extend(lz4.block.decompress(archive[cursor + 10:cursor + 10 + length], uncompressed_size=16384))
        cursor += 10 + length

    return font


def font_word(font, text):
    """게임 글꼴 글자 마스크(64 높이 칸, 가로 이어 붙임)."""
    table, payload = struct.unpack_from("<I", font, 36)[0], struct.unpack_from("<I", font, 20)[0]
    canvas, x = Image.new("L", (64 * len(text), 64), 0), 0

    for char in text:
        index = struct.unpack_from("<H", font, table + 2 * ord(char))[0]
        width, height, _, _, advance, _, _, _, offset = struct.unpack_from("<8BI", font, table + 131072 + 12 * index)
        raw = np.frombuffer(font, np.uint8, (width * height + 1) // 2, payload + offset)
        pixels = np.stack((raw >> 4, raw & 15), axis=1).ravel()[:width * height]
        canvas.paste(Image.fromarray(pixels.reshape(height, width) * 17), (x, 0))
        x += advance

    return canvas.crop((0, 0, x, 64))


# ---------------------------------------------------------------- 마스크 만들기
def fit(mask, box):
    """마스크 잉크 사각형을 box(왼, 위, 오른, 아래)의 같은 가운데·같은 높이 또는 너비(큰 쪽 맞춤)로 옮긴다."""
    ink = mask.getbbox()
    piece = mask.crop(ink)
    bw, bh = box[2] - box[0], box[3] - box[1]
    scale = min(bw / piece.width, bh / piece.height)
    piece = piece.resize((max(1, round(piece.width * scale)), max(1, round(piece.height * scale))),
                         Image.Resampling.LANCZOS)
    canvas = Image.new("L", (344, 120), 0)
    cx, cy = (box[0] + box[2]) / 2, (box[1] + box[3]) / 2
    canvas.paste(piece, (round(cx - piece.width / 2), round(cy - piece.height / 2)))

    return canvas


TEXT_CUT, ICON_SCALE = 70, 0.86


def scroll_icon(box):
    """두루마리(서약서) 실루엣. 위아래 말이 + 종이 + 글줄·낙관 구멍."""
    unit = 8
    s = Image.new("L", (100 * unit, 100 * unit), 0)
    d = ImageDraw.Draw(s)
    r = lambda x0, y0, x1, y1, rad, fill: d.rounded_rectangle(
        [x0 * unit, y0 * unit, x1 * unit, y1 * unit], rad * unit, fill=fill)

    # 원본 아이콘처럼 속이 찬 실루엣. 크기는 ICON_SCALE 로 원본 아이콘 면적(4K 2800~3200 화소)에 맞춘다.
    r(6, 3, 94, 19, 8, 255)
    r(6, 81, 94, 97, 8, 255)
    r(15, 23, 85, 77, 3, 255)
    for y0, x1 in ((31, 74), (42, 74), (53, 56)):
        r(27, y0, x1, y0 + 6, 3, 0)
    d.ellipse([(62 - 9) * unit, (60 - 9) * unit, (62 + 9) * unit, (60 + 9) * unit], fill=0)
    d.ellipse([(62 - 5) * unit, (60 - 5) * unit, (62 + 5) * unit, (60 + 5) * unit], fill=255)
    cx, cy, half = (box[0] + box[2]) / 2, (box[1] + box[3]) / 2, (box[2] - box[0]) * ICON_SCALE / 2
    box = (cx - half, cy - half, cx + half, cy + half)

    return fit(s, box)


# ---------------------------------------------------------------- 꾸밈 옮기기
def estimate_kernel(core, premult):
    """바깥 화소(premult: 4 x H x W)를 core(0/1 몸통)의 겹침으로 설명하는 (2K+1)^2 커널을 채널별로 구한다."""
    h, w = core.shape
    pad = np.pad(core.astype(np.float32), KERNEL)
    outside = ~core.astype(bool)
    ys, xs = np.nonzero(outside)
    size = 2 * KERNEL + 1
    design = np.empty((len(ys), size * size), np.float32)

    for dy in range(size):
        for dx in range(size):
            design[:, dy * size + dx] = pad[ys + 2 * KERNEL - dy, xs + 2 * KERNEL - dx]

    gram = design.T @ design + 2.0 * np.eye(size * size, dtype=np.float32)
    kernels = []
    for channel in premult:
        kernels.append(np.linalg.solve(gram, design.T @ channel[ys, xs]).reshape(size, size))

    return np.stack(kernels)


def convolve(mask, kernel):
    """mask(H x W, 0..1) 와 커널의 겹침(푸리에). 커널 중심은 가운데."""
    h, w = mask.shape
    size = kernel.shape[0]
    pad_w, pad_h = w + size, h + size
    full = np.fft.irfft2(np.fft.rfft2(mask, (pad_h, pad_w)) * np.fft.rfft2(kernel, (pad_h, pad_w)), (pad_h, pad_w))
    half = size // 2

    return full[half:half + h, half:half + w]


def grain_of(piece, core, region):
    """몸통 안 가로줄 평균색과 거칠기(휘도 표준편차)."""
    rows = np.zeros((piece.shape[0], 3), np.float32)
    have = np.zeros(piece.shape[0], bool)

    for y in range(piece.shape[0]):
        sel = core[y] & region[y]
        if sel.sum() > 3:
            rows[y], have[y] = piece[y][sel][:, :3].mean(0), True

    idx = np.nonzero(have)[0]
    for c in range(3):
        rows[:, c] = np.interp(np.arange(piece.shape[0]), idx, rows[idx, c])
    resid = (piece[..., :3] - rows[:, None, :])[core & region]

    return rows, float(resid.std())


def restyle(reference, new_mask, seed):
    """reference(대련 한 상태 RGBA)의 꾸밈을 새 마스크(0..1 H x W)에 입힌다."""
    piece = np.asarray(reference, np.float32)
    core = piece[..., 3] >= 250
    alpha = piece[..., 3] / 255
    premult = np.concatenate([piece[..., :3] / 255 * alpha[..., None], alpha[..., None]], -1).transpose(2, 0, 1)
    kernels = estimate_kernel(core, premult)
    halo = np.stack([convolve(new_mask, k) for k in kernels]).clip(0, 1)
    columns = np.arange(piece.shape[1])
    icon_region = np.broadcast_to(columns < 136, core.shape)
    rng = np.random.default_rng(seed)
    fill = np.zeros(core.shape + (3,), np.float32)

    for region in (icon_region, ~icon_region):
        rows, sigma = grain_of(piece, core, region)
        noise = np.asarray(Image.fromarray((rng.standard_normal(core.shape) * 40 + 128).clip(0, 255).astype(np.uint8))
                           .filter(ImageFilter.GaussianBlur(1.0)), np.float32)
        noise = (noise - noise.mean()) / max(noise.std(), 1e-6) * sigma
        fill = np.where(region[..., None], rows[:, None, :] + noise[..., None], fill)

    cover = new_mask[..., None]
    rgb = fill / 255 * cover + halo[:3].transpose(1, 2, 0) * (1 - cover)
    a = new_mask + halo[3] * (1 - new_mask)
    straight = np.where(a[..., None] > 1e-4, rgb / np.maximum(a[..., None], 1e-4), 0)

    return Image.fromarray(np.dstack([straight * 255, a * 255]).round().clip(0, 255).astype(np.uint8), "RGBA")


# ---------------------------------------------------------------- 쓰기
def raw_g1t(picture, header):
    pixels = picture.tobytes("raw", "BGRA")
    h = bytearray(header)
    h[37:39] = bytes((1, (picture.height.bit_length() - 1) * 16 + picture.width.bit_length() - 1))
    h[8:12] = (56 + len(pixels)).to_bytes(4, "little")

    return bytes(h) + pixels


def power_canvas(picture):
    w, h = 1, 1
    while w < picture.width:
        w *= 2
    while h < picture.height:
        h *= 2
    canvas = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    canvas.paste(picture, (0, 0))

    return canvas


def main():
    original, promise = out_dir / "original", out_dir / "promise"
    original.mkdir(parents=True, exist_ok=True)
    promise.mkdir(parents=True, exist_ok=True)
    layout, packs = {}, {}

    for spec in PACKS:
        label, pack, file, _, first, key = spec
        picture, header, sprites = read_pack(spec)
        packs[label] = (picture, header, sprites)

        for number, sprite in enumerate(sprites):
            x0, y0, x1, y1 = sprite["rect"]
            sprite["number"] = first + number
            picture.crop((x0, y0, x1, y1)).save(original / f"{first + number:04X}_{sprite['name']}_{label}.png")

        layout[label] = dict(texture=pack, file=f"0002/{file}.fdata", key=f"{key:#x}", size=list(picture.size),
                             sprites=sprites)
        picture.save(original / f"_texture_{label}.png")

    (original / "layout.json").write_text(json.dumps(layout, ensure_ascii=False, indent=1), encoding="utf8")

    font = load_font()
    word = font_word(font, "약속")
    built = {}

    for label in ("4k", "2k"):
        picture, header, sprites = packs[label]
        refs = [s for s in sprites if s["name"].startswith(REFERENCE)]
        if label == "4k":
            ref_pieces = [picture.crop(tuple(s["rect"])) for s in refs]
            icon_box, text_box = (43, 19, 116, 92), (157, 22, 289, 90)
            icon, text = scroll_icon(icon_box), fit(word, text_box)

            # 원본 단추 글자 획 굵기(4K 기준 3.4~4.3 화소)에 맞춘다. 불리지 않고 가장자리만 또렷하게 한다(12-06 사용자 지적: 굵음).
            text = text.point(lambda v: min(255, max(0, round((v - TEXT_CUT) * 255 / 110))))
            mask = np.maximum(np.asarray(icon, np.float32), np.asarray(text, np.float32)) / 255
            made = [restyle(ref, mask, 7 + i) for i, ref in enumerate(ref_pieces)]
            built["4k"] = made
        else:
            made = [p.resize((p.width // 2, p.height // 2), Image.Resampling.LANCZOS) for p in built["4k"]]

        built[label] = made
        records_out = []
        for state, picture_out in enumerate(made):
            name = f"{NEW_NAME}{state}_{label}"
            picture_out.save(promise / f"{name}.png")
            sheet = power_canvas(picture_out)
            (promise / f"{name}.g1t").write_bytes(g1t(sheet, header))
            (promise / f"{name}-raw.g1t").write_bytes(raw_g1t(sheet, header))
            records_out.append(dict(name=f"{NEW_NAME}{state}", piece=list(picture_out.size), texture=list(sheet.size),
                                    uv=[0, 0, picture_out.width / sheet.width, picture_out.height / sheet.height]))

        layout[f"promise_{label}"] = records_out

    (promise / "layout.json").write_text(json.dumps({k: v for k, v in layout.items() if k.startswith("promise")},
                                                    ensure_ascii=False, indent=1), encoding="utf8")

    ref_pieces = [packs["4k"][0].crop(tuple(s["rect"])) for s in packs["4k"][2] if s["name"].startswith(REFERENCE)]
    panel = Image.new("RGBA", (344 * 2, 120 * STATES), (150, 40, 40, 255))
    for state in range(STATES):
        panel.alpha_composite(ref_pieces[state], (0, state * 120))
        panel.alpha_composite(built["4k"][state], (344, state * 120))

    panel.save(out_dir / "compare.png")


if __name__ == "__main__":
    main()
