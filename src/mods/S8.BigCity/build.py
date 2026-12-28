"""S8.BigCity.dll 을 만들고, 자료와 함께 모드 폴더로 묶는다.

    python -X utf8 src/mods/S8.BigCity/build.py --scene out/bigcity/chengdu/v19/files

--base는 기본 무대 자료, --scene은 세 도시를 합친 최종 자료 폴더다.
기본 무대만 묶을 때는 --scene을 생략한다.
"""
import argparse
import json
import os
import shutil
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT, CITIES = HERE.parents[2], HERE.parent / "S8.Pungun.Cities"
MINHOOK = ROOT / "third_party/minhook"
OBJECTS = ROOT / "out/bigcity/obj"


def compile_dll(out):
    installer = Path(os.environ["ProgramFiles(x86)"]) / "Microsoft Visual Studio/Installer/vswhere.exe"
    studio = subprocess.check_output([installer, "-latest", "-products", "*", "-property", "installationPath"],
                                     text=True).strip()
    setup = Path(studio) / "VC/Auxiliary/Build/vcvars64.bat"
    args = ["cl", "/nologo", "/utf-8", "/std:c++latest", "/EHsc", "/O2", "/Gy", "/W4", "/MT", "/LD",
            f"/I{ROOT / 'third_party/nlohmann_json/include'}",
            str(HERE / "stage.cpp"), str(HERE / "stage_data.cpp"), str(CITIES / "mid_hook.cpp"), str(CITIES / "city_expansion.cpp"),
            f"/I{MINHOOK / 'include'}", str(CITIES / "city_night_material.cpp"),
            *(str(MINHOOK / "src" / name) for name in ("buffer.c", "hook.c", "trampoline.c", "hde/hde64.c")),
            "/link", "/OPT:REF", f"/OUT:{out / 'S8.BigCity.dll'}", f"/IMPLIB:{OBJECTS / 'S8.BigCity.lib'}"]
    subprocess.run(f'call "{setup}" >nul && ' + subprocess.list2cmdline(args), cwd=OBJECTS, shell=True, check=True)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--base", type=Path, default=ROOT / "out/bigcity/stages-v3/files")
    parser.add_argument("--scene", type=Path)
    parser.add_argument("--output", type=Path, default=ROOT / "out/bigcity/mod")
    args = parser.parse_args()
    out = args.output.resolve() / "finridori.bigcity"
    OBJECTS.mkdir(parents=True, exist_ok=True)
    (out / "files").mkdir(parents=True, exist_ok=True)
    compile_dll(out)
    for name in ("stage.data", "root.records"):
        shutil.copy2((args.scene or args.base) / name, out / "files" / name)
    for name in ("stage.append.lz4", "root.overrides"):
        shutil.copy2(args.base / name, out / "files" / name)
    manifest = json.loads((HERE / "mod.json").read_text(encoding="utf-8"))
    manifest["gameFiles"] = json.loads((args.base / "gamefiles.json").read_text(encoding="utf-8"))
    (out / "mod.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
