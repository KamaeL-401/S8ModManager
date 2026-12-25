"""Builds S8.Titles/files/bgm.append: the title mod's tracks in the game's
stream format (KOVS = Ogg Vorbis with the first 0x100 bytes XORed by index).

The mod manager appends the result to 0002/data/0x272c6efb.file, the game's
background music stream file. TitleEngineSound.cs reads the table at the start
(magic, track count, then offset/size/samples/loop start per track; offsets
count from the table's start). Track numbers are TitleEngineSound's constants.

  python build_append.py <13PK pk/bgm/BGM67.g1l> <title-acquisition.wav> <12PK SND/BGM/Common/BGM01.kvs> <out>
  python build_append.py --extend <existing bgm.append> <audio> <out> [loudness]

--extend keeps the existing tracks as they are and adds one looping track,
brought to the loudness of the game's own tracks (the 13PK source of track 0 is
not needed). Needs ffmpeg (libvorbis) on PATH.
The original technique KVS carries the loop point. A replacement supplied as
plain audio loops from its beginning.
"""
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

MAGIC = b"S8TM"
CHANNEL_MASK = 3
NO_LOOP = 0xFFFFFFFF
GAME_LOUDNESS = -14.0  # LUFS. The game's tracks measure about -13 to -15.5.


def ogg_samples(ogg: bytes) -> int:
    return struct.unpack_from("<q", ogg, ogg.rindex(b"OggS") + 6)[0]


def kovs(ogg: bytes, loop_start: int) -> bytes:
    looped = loop_start != NO_LOOP
    head = struct.pack("<4sIIII12x", b"KOVS", len(ogg), loop_start if looped else 0, CHANNEL_MASK, 0 if looped else 1)
    scrambled = bytes(b ^ i for i, b in enumerate(ogg[:0x100])) + ogg[0x100:]

    return head + scrambled


def music_from_kovs(path: Path) -> tuple[bytes, int]:
    data = path.read_bytes()
    start = data.index(b"KOVS")
    size, loop_start = struct.unpack_from("<II", data, start + 4)
    body = data[start + 0x20:start + 0x20 + size]
    ogg = bytes(b ^ i for i, b in enumerate(body[:0x100])) + body[0x100:]

    return ogg, loop_start


def tracks_from_append(path: Path) -> list[tuple[bytes, int]]:
    data = path.read_bytes()
    magic, count = struct.unpack_from("<4sI", data, 0)
    if magic != MAGIC:
        raise SystemExit("not a bgm.append")
    tracks = []

    for index in range(count):
        offset, size, _, loop = struct.unpack_from("<IIII", data, 8 + index * 16)
        body = data[offset + 0x20:offset + size]
        tracks.append((bytes(b ^ i for i, b in enumerate(body[:0x100])) + body[0x100:], loop))

    return tracks


def write_append(tracks: list[tuple[bytes, int]], out: Path) -> None:
    table_size = -(-(8 + 16 * len(tracks)) // 0x10) * 0x10
    table = bytearray(struct.pack("<4sI", MAGIC, len(tracks)))
    body = bytearray()

    for ogg, loop in tracks:
        if not ogg.startswith(b"OggS"):
            raise SystemExit("not an Ogg stream")
        body += b"\0" * (-len(body) % 0x10)
        blob = kovs(ogg, loop)
        table += struct.pack("<IIII", table_size + len(body), len(blob), ogg_samples(ogg), loop)
        body += blob

    out.write_bytes(bytes(table).ljust(table_size, b"\0") + bytes(body))
    print(f"{out}: {out.stat().st_size} bytes, tracks {[(len(o), l) for o, l in tracks]}")


def game_level(path: Path, target: float) -> str:
    report = subprocess.run(["ffmpeg", "-hide_banner", "-nostats", "-i", str(path), "-af", "ebur128", "-f", "null",
        "-"],
                            check=True, capture_output=True, text=True, encoding="utf-8").stderr
    loudness = float(report.rsplit("I:", 1)[1].split()[0])
    return f"volume={target - loudness:.2f}dB,alimiter=limit=0.95:level=disabled"


def ogg_from_wav(path: Path, filters: str = "anull") -> bytes:
    with tempfile.TemporaryDirectory() as folder:
        out = Path(folder) / "out.ogg"
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(path), "-af", filters, "-c:a", "libvorbis", "-q:a",
            "6",
                        "-ar", "48000", "-ac", "2", str(out)], check=True)
        return out.read_bytes()


def main() -> None:
    if sys.argv[1] == "--extend":
        existing, audio, out = (Path(arg) for arg in sys.argv[2:5])
        target = float(sys.argv[5]) if len(sys.argv) > 5 else GAME_LOUDNESS
        write_append(tracks_from_append(existing) + [(ogg_from_wav(audio, game_level(audio, target)), 0)], out)

        return

    g1l, wav, technique, out = (Path(arg) for arg in sys.argv[1:5])
    technique_track = (music_from_kovs(technique) if technique.suffix.lower() == ".kvs"
                       else (ogg_from_wav(technique), 0))
    write_append([music_from_kovs(g1l), (ogg_from_wav(wav), NO_LOOP), technique_track], out)


if __name__ == "__main__":
    main()
