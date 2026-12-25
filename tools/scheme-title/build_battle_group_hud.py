"""Build the battle-map number frames and unit-panel ornaments for s8.pungun."""

from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile

from PIL import Image

from build_reform_art import raw_g1t


ROOT = Path(__file__).resolve().parents[2]
SOURCE = Path(__file__).with_name("battle-group-hud")
ASSETS = ROOT / "src/scripting/managed/S8.Titles/assets"
PACKAGE = ROOT / "out/battle-group-hud/battle-group-hud-textures.zip"
VARIANTS = ("rare-1", "rare-2", "rare-3", "normal-2")


def main() -> None:
    PACKAGE.parent.mkdir(parents=True, exist_ok=True)
    with ZipFile(PACKAGE, "w", compression=ZIP_DEFLATED) as archive:
        for role, size in (("number", 128), ("panel", 512)):
            for variant in VARIANTS:
                stem = f"battle-group-{role}-{variant}"
                with Image.open(SOURCE / f"{stem}.png") as sprite:
                    if sprite.mode != "RGBA" or sprite.size != (size, size):
                        raise ValueError(f"Expected {size}x{size} RGBA: {stem}")
                    texture = raw_g1t(sprite)

                name = f"{stem}.g1t"
                (ASSETS / name).write_bytes(texture)
                archive.writestr(f"scripts/mods/s8.pungun/assets/textures/{name}", texture)

    print(PACKAGE)


if __name__ == "__main__":
    main()
