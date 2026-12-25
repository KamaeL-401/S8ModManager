"""모드 묶음에서 큰 자산을 따로 낸 자료 묶음으로 나눈다.

    python -I tools/release/split_data_package.py <모드 묶음.zip> <자료 판> <출력 폴더> [경로 앞부분 ...]

모드 묶음(예: s8.pungun-1.1.14.zip)을 두 개로 나눈다.
- <출력>/<모드 id>-<모드 판>.zip : 자료를 뺀 나머지(코드·작은 파일)
- <출력>/<모드 id>-data-<자료 판>.zip : 자료 파일. 경로는 모드 폴더 그대로 두고,
  버전 표식 scripts/mods/<모드 id>-data/mod.json(runtime "data")을 하나 더한다.

자료 파일은 받는 쪽에서 모드 폴더에 그대로 풀리므로 모드 코드는 고칠 것이 없다.
릴리스 목록에는 release_manifest.ps1 -Requires 로 {"<모드 id>": ["<모드 id>-data"]} 를 넘긴다.
자료 판은 자료가 바뀔 때만 올린다. 판이 같으면 매니저가 다시 받지 않는다.
"""
import json
import shutil
import sys
import zipfile
from pathlib import Path

# 풍운에서 크고 거의 바뀌지 않는 것들(1.1.13 기준 약 1.2기가바이트, 남는 코드 묶음은 약 20메가바이트).
DEFAULT_PREFIXES = [
    "map-test/",
    "travel/",
    "assets/terrain.dds",
    "assets/models/",
    "assets/shaders/",
    "map-shaders/",
    "reform-bloom/",
    "map/",
    "assets/pungun-textures.zip",
    "assets/textures/",
    "assets/sounds/",
    "files/bgm.append",
    "files/night.append.lz4",
]


def mod_json(source: zipfile.ZipFile) -> tuple[str, dict]:
    names = [n for n in source.namelist()
        if n.count("/") == 3 and n.startswith("scripts/mods/") and n.endswith("/mod.json")]
    if len(names) != 1:
        raise SystemExit(f"mod.json 이 하나가 아닙니다: {names}")
    return names[0].rsplit("/", 1)[0] + "/", json.loads(source.read(names[0]).decode("utf-8-sig"))


def main() -> None:
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    package, data_version, out = Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3])
    prefixes = sys.argv[4:] or DEFAULT_PREFIXES
    out.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(package) as source:
        folder, manifest = mod_json(source)
        data_id = manifest["id"] + "-data"
        code_path = out / f"{manifest['id']}-{manifest['version']}.zip"
        data_path = out / f"{data_id}-{data_version}.zip"
        if code_path.resolve() == package.resolve():
            raise SystemExit("출력이 입력 묶음과 같습니다. 다른 폴더를 주십시오.")
        is_data = lambda name: name.startswith(folder) and any(name[len(folder):].startswith(p) for p in prefixes)
        moved = 0

        with zipfile.ZipFile(code_path, "w") as code, zipfile.ZipFile(data_path, "w") as data:
            for item in source.infolist():
                target = data if is_data(item.filename) else code
                moved += target is data and not item.is_dir()
                with source.open(item) as src, target.open(item, "w") as dst:
                    shutil.copyfileobj(src, dst, 1 << 20)

            marker = {
                "id": data_id,
                "name": manifest.get("name", manifest["id"]) + " 자료",
                "version": data_version,
                "apiVersion": manifest["apiVersion"],
                "runtime": "data",
                "author": manifest.get("author", ""),
            }
            data.writestr(f"scripts/mods/{data_id}/mod.json", json.dumps(marker, ensure_ascii=False, indent=2),
                          zipfile.ZIP_DEFLATED)

    if not moved:
        raise SystemExit("자료로 옮긴 파일이 없습니다. 경로 앞부분을 확인하십시오.")
    for path in (code_path, data_path):
        print(f"{path.name}: {path.stat().st_size / 1e6:.1f}메가바이트")
    print(f"자료 파일 {moved}개")


if __name__ == "__main__":
    main()
