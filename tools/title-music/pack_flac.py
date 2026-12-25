"""Create the fallback soundtrack atomically and check its decoded PCM."""
import hashlib
import os
import subprocess
import sys
import tempfile
import wave
from pathlib import Path


def encode(source, output):
    with wave.open(str(source), "rb") as wav:
        if (wav.getnchannels(), wav.getsampwidth(), wav.getframerate()) != (2, 2, 48000):
            raise ValueError(f"Expected 48 kHz stereo PCM16: {source}")
        original = hashlib.md5()
        while block := wav.readframes(262144):
            original.update(block)

    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as folder:
        flac = Path(folder) / output.name
        ffmpeg = ["ffmpeg", "-nostdin", "-v", "error", "-i"]
        subprocess.run([*ffmpeg, source, "-map_metadata", "-1", "-c:a", "flac", flac], check=True)
        digest = subprocess.check_output([*ffmpeg, flac, "-c:a", "pcm_s16le", "-f", "md5", "-"], text=True)
        if digest.strip() != "MD5=" + original.hexdigest():
            raise ValueError(f"FLAC round trip failed: {source}")
        os.replace(flac, output)


if __name__ == "__main__":
    encode(Path(sys.argv[1]), Path(sys.argv[2]))
