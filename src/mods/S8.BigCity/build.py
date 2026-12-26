"""S8.BigCity.dll 을 만들고, 자료와 함께 모드 폴더로 묶는다.

    python -X utf8 src/mods/S8.BigCity/build.py

자료(out/bigcity/stages/files)는 tools/pack_bigcity_stage.py 로 먼저 만들어 둔다. 결과는 out/bigcity/mod 에 놓는다.
"""
import json
import os
import shutil
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT, CITIES = HERE.parents[2], HERE.parent / "S8.Pungun.Cities"
FILES, OUT = ROOT / "out/bigcity/stages/files", ROOT / "out/bigcity/mod/finridori.bigcity"
OBJECTS = ROOT / "out/bigcity/obj"


def compile_dll():
    installer = Path(os.environ["ProgramFiles(x86)"]) / "Microsoft Visual Studio/Installer/vswhere.exe"
    studio = subprocess.check_output([installer, "-latest", "-products", "*", "-property", "installationPath"],
                                     text=True).strip()
    setup = Path(studio) / "VC/Auxiliary/Build/vcvars64.bat"
    args = ["cl", "/nologo", "/utf-8", "/std:c++latest", "/EHsc", "/O2", "/Gy", "/W4", "/MT", "/LD",
            str(HERE / "stage.cpp"), str(HERE / "stage_data.cpp"), str(CITIES / "mid_hook.cpp"), str(CITIES / "city_expansion.cpp"),
            "/link", "/OPT:REF", f"/OUT:{OUT / 'S8.BigCity.dll'}", f"/IMPLIB:{OBJECTS / 'S8.BigCity.lib'}"]
    subprocess.run(f'call "{setup}" >nul && ' + subprocess.list2cmdline(args), cwd=OBJECTS, shell=True, check=True)


def main():
    OBJECTS.mkdir(parents=True, exist_ok=True)
    (OUT / "files").mkdir(parents=True, exist_ok=True)
    compile_dll()
    for name in ("stage.data", "stage.append.lz4", "root.records", "root.overrides"):
        shutil.copy2(FILES / name, OUT / "files" / name)
    manifest = json.loads((HERE / "mod.json").read_text(encoding="utf-8"))
    manifest["gameFiles"] = json.loads((FILES / "gamefiles.json").read_text(encoding="utf-8"))
    (OUT / "mod.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
