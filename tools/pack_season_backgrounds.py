"""Convert seasons.bin to a legacy LZ4 stream without changing the appended data."""
import hashlib
import struct
import sys
import tempfile
from pathlib import Path

import lz4.block


def pack(source, output):
    digest = hashlib.md5()
    with tempfile.TemporaryDirectory(dir=output.parent) as work:
        path = Path(work) / output.name
        with source.open("rb") as src, path.open("wb") as dest:
            dest.write(struct.pack("<I", 0x184C2102))
            while block := src.read(8 << 20):
                payload = lz4.block.compress(block, mode="high_compression", store_size=False)
                if lz4.block.decompress(payload, uncompressed_size=len(block)) != block:
                    raise ValueError("LZ4 round trip failed")
                dest.write(struct.pack("<I", len(payload)))
                dest.write(payload)
                digest.update(block)

        path.replace(output)

    print(f"{source.stat().st_size} bytes, MD5 {digest.hexdigest()}, packed {output.stat().st_size}")


if __name__ == "__main__":
    pack(Path(sys.argv[1]), Path(sys.argv[2]))
