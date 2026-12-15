"""신고에 실린 압축 자료를 푼다(윈도우 전용: 보낼 때와 같은 LZMS 압축 API 를 쓴다).

  python read_report.py cheat "S8C1:...."        치트 설정 한 줄을 JSON 으로
  python read_report.py bundle 받은.s8rz 풀_폴더   덤프·저장 파일·등록 무장 묶음을 폴더로
"""
import base64
import ctypes
import json
import pathlib
import struct
import sys

LZMS = 5


def decompress(data: bytes) -> bytes:
    cabinet = ctypes.WinDLL("cabinet", use_last_error=True)
    handle = ctypes.c_void_p()
    if not cabinet.CreateDecompressor(LZMS, None, ctypes.byref(handle)):
        raise ctypes.WinError(ctypes.get_last_error())
    cabinet.Decompress.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_size_t,
                                   ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
    needed = ctypes.c_size_t()
    cabinet.Decompress(handle, data, len(data), None, 0, ctypes.byref(needed))
    out = ctypes.create_string_buffer(needed.value)
    if not cabinet.Decompress(handle, data, len(data), out, needed.value, ctypes.byref(needed)):
        raise ctypes.WinError(ctypes.get_last_error())
    cabinet.CloseDecompressor(handle)
    return out.raw[:needed.value]


def cheat(line: str) -> dict:
    text = decompress(base64.b64decode(line[line.index("S8C1:") + 5:].strip())).decode("utf-8")
    names, bits, *rest = text.split("\n")
    flags = bytes.fromhex(bits)
    config = {name: bool(flags[i // 8] >> (i % 8) & 1) for i, name in enumerate(filter(None, names.split(",")))}
    for item in filter(None, rest):
        key, _, value = item.partition("=")
        config[key] = json.loads(value)
    return config


def bundle(source: pathlib.Path, target: pathlib.Path) -> None:
    packed = source.read_bytes()
    if packed[:4] != b"S8RZ":
        raise SystemExit("S8RZ 묶음이 아닙니다(MDMP 로 시작하면 덤프 원본 그대로입니다).")
    raw = decompress(packed[12:])
    if raw[:4] != b"S8RB" or len(raw) != struct.unpack_from("<Q", packed, 4)[0]:
        raise SystemExit("묶음이 깨졌습니다.")
    count, at = struct.unpack_from("<I", raw, 4)[0], 8
    root = target.resolve()
    for _ in range(count):
        length = struct.unpack_from("<H", raw, at)[0]
        name = raw[at + 2:at + 2 + length].decode("utf-8")
        size = struct.unpack_from("<Q", raw, at + 2 + length)[0]
        at += 10 + length
        path = (root / name).resolve()
        if root not in path.parents:  # 이름은 남이 보낸 자료다: 폴더 밖으로 못 나가게 한다
            raise SystemExit(f"폴더 밖을 가리키는 이름: {name}")
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(raw[at:at + size])
        at += size
        print(f"{size:>10}  {name}")


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "cheat":
        print(json.dumps(cheat(sys.argv[2]), ensure_ascii=False, indent=1))
    elif len(sys.argv) == 4 and sys.argv[1] == "bundle":
        bundle(pathlib.Path(sys.argv[2]), pathlib.Path(sys.argv[3]))
    else:
        raise SystemExit(__doc__)
