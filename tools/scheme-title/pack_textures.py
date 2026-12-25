"""Build the runtime texture pack from the project's evaluated deployment paths."""
import os
import sys
import tempfile
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo


def pack(list_file, destination):
    names = set()
    with tempfile.TemporaryDirectory(dir=destination.parent) as work:
        temporary = Path(work) / destination.name
        with ZipFile(temporary, "w") as archive:
            for row in sorted(list_file.read_text(encoding="utf-8-sig").splitlines()):
                source, name = row.split("|", 1)
                name = name.replace("\\", "/")
                if name.casefold() in names or not name.endswith(".g1t"):
                    raise ValueError(f"Unexpected texture entry: {name}")
                names.add(name.casefold())
                entry = ZipInfo(name)
                entry.compress_type = ZIP_DEFLATED
                archive.writestr(entry, Path(source).read_bytes())

        if not names:
            raise ValueError("Empty texture pack")
        os.replace(temporary, destination)


if __name__ == "__main__":
    pack(Path(sys.argv[1]), Path(sys.argv[2]))
