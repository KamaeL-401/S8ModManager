"""Builds S8.Titles/files/bgm.append: the title mod's two tracks in the game's
stream format (KOVS = Ogg Vorbis with the first 0x100 bytes XORed by index).

The mod manager appends the result to 0002/data/0x272c6efb.file, the game's
background music stream file. TitleEngineSound.cs reads the table at the start.

  python build_append.py <13PK pk/bgm/BGM67.g1l> <title-acquisition.wav> <out>

Needs ffmpeg (libvorbis) on PATH for the wav.
"""
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

MAGIC = b"S8TM"
TABLE_SIZE = 0x30
CHANNEL_MASK = 3
NO_LOOP = 0xFFFFFFFF


def ogg_samples(ogg: bytes) -> int:
    return struct.unpack_from("<q", ogg, ogg.rindex(b"OggS") + 6)[0]


def kovs(ogg: bytes, loop_start: int) -> bytes:
    looped = loop_start != NO_LOOP
    head = struct.pack("<4sIIII12x", b"KOVS", len(ogg), loop_start if looped else 0, CHANNEL_MASK, 0 if looped else 1)
    scrambled = bytes(b ^ i for i, b in enumerate(ogg[:0x100])) + ogg[0x100:]
    return head + scrambled


def music_from_g1l(path: Path) -> tuple[bytes, int]:
    data = path.read_bytes()
    start = data.index(b"KOVS")
    size, loop_start = struct.unpack_from("<II", data, start + 4)
    body = data[start + 0x20:start + 0x20 + size]
    ogg = bytes(b ^ i for i, b in enumerate(body[:0x100])) + body[0x100:]
    return ogg, loop_start


def ogg_from_wav(path: Path) -> bytes:
    with tempfile.TemporaryDirectory() as folder:
        out = Path(folder) / "out.ogg"
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(path), "-c:a", "libvorbis", "-q:a", "6",
                        "-ar", "48000", "-ac", "2", str(out)], check=True)
        return out.read_bytes()


def main() -> None:
    g1l, wav, out = (Path(arg) for arg in sys.argv[1:4])
    music, loop_start = music_from_g1l(g1l)
    tracks = [(music, loop_start), (ogg_from_wav(wav), NO_LOOP)]

    table = bytearray(struct.pack("<4sI", MAGIC, len(tracks)))
    body = bytearray()
    for ogg, loop in tracks:
        if not ogg.startswith(b"OggS"):
            raise SystemExit("not an Ogg stream")
        body += b"\0" * (-len(body) % 0x10)
        blob = kovs(ogg, loop)
        table += struct.pack("<IIII", TABLE_SIZE + len(body), len(blob), ogg_samples(ogg), loop)
        body += blob
    out.write_bytes(bytes(table).ljust(TABLE_SIZE, b"\0") + bytes(body))
    print(f"{out}: {out.stat().st_size} bytes, tracks {[(len(o), l) for o, l in tracks]}")


if __name__ == "__main__":
    main()
