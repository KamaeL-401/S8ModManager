"""교류 「약속」 단추 그림을 게임 판에 얹을 무압축 g1t 로 만든다.

판은 그림 전체를 자기 크기(4K 344x120)에 맞춰 그리므로, 조각을 2의 거듭제곱 크기(512x128)로 늘려 저장한다.
입력은 build_exchange_promise_button.py 가 만든 out/exchange-promise-button/promise/*_4k.png.
"""
from pathlib import Path

from PIL import Image

root = Path(__file__).resolve().parents[2]
source = root / "out" / "exchange-promise-button" / "promise"
target = root / "src" / "scripting" / "managed" / "S8.Titles" / "assets"
header = (source / "070_txt_btn_command_promise_0_4k-raw.g1t").read_bytes()[:56]

for state in range(6):
    piece = Image.open(source / f"070_txt_btn_command_promise_{state}_4k.png").convert("RGBA")
    filled = piece.resize((512, 128), Image.Resampling.LANCZOS)
    pixels = filled.tobytes("raw", "BGRA")
    h = bytearray(header)
    h[37:39] = bytes((1, 7 * 16 + 9))
    h[8:12] = (56 + len(pixels)).to_bytes(4, "little")
    (target / f"exchange-promise-{state}.g1t").write_bytes(bytes(h) + pixels)
