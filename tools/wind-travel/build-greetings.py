"""Build the Korean dialogue DLL from the authored officer roster."""
import csv
import json
import os
from pathlib import Path
import subprocess


ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "officer-greetings"
SOURCE = ROOT / "src" / "mods" / "S8.Pungun.Greetings"
CITIES = SOURCE.parent / "S8.Pungun.Cities"


def write_table():
    roster = ROOT / "docs/design/Wind_Travel_Officer_Greetings_KR.csv"
    entries = {}
    with roster.open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            officer = int(row["무장 ID"])
            styles = ("하대", "대등", "공대")
            introduction = [row[f"초면 소개·{style}"].strip() for style in styles]
            daily = [row[f"일상 방문·{style}"].strip() for style in styles]
            topic = [row[f"담화 일화·{style}"].strip() for style in ("하대", "공대")]
            if officer in entries or any(not line or "\0" in line for line in introduction + daily + topic):
                raise ValueError(f"Invalid dialogue for officer {officer}")
            if any(len(set(group)) < 2 for group in (introduction, daily, topic)):
                raise ValueError(f"Missing native speech variants for officer {officer}")

            # Group 21:10 has five randomized leads, and shares the familiar leaf
            # between two registers. Keep all five choices without a second RNG roll.
            familiar = ("그러고 보니, ", "문득 생각났네. ", "내 경우는 이렇네. ", "가만 생각해 보니, ", "")
            polite = ("그러고 보니, ", "문득 생각났습니다. ", "제 경우는 이렇습니다. ", "가만 생각해 보니, ", "")
            replies = [lead + line for leads, line in ((familiar, topic[0]), (polite, topic[1]))
                       for lead in leads]
            entries[officer] = (introduction, daily, replies)

    if entries.keys() != set(range(1, 1001)) | set(range(2001, 2050)) | set(range(2068, 2078)):
        raise ValueError("Historical officer IDs differ from the authored roster")

    def cpp_array(strings):
        return "{" + ", ".join("L" + json.dumps(s, ensure_ascii=False) for s in strings) + "}"

    table = (f"{{{officer}, " + ", ".join(map(cpp_array, fields)) + "},\n"
             for officer, fields in sorted(entries.items()))
    (OUT / "greetings.inc").write_text("".join(table), encoding="utf-8")


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    write_table()
    installer = Path(os.environ["ProgramFiles(x86)"]) / "Microsoft Visual Studio/Installer/vswhere.exe"
    vs = subprocess.check_output([installer, "-latest", "-products", "*", "-requires",
                                  "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
                                  "-property", "installationPath"], text=True).strip()
    setup = Path(vs) / "VC/Auxiliary/Build/vcvars64.bat"
    args = ["cl", "/nologo", "/utf-8", "/std:c++20", "/EHsc", "/O2", "/Gy", "/W4", "/MT",
            "/LD", f"/I{OUT}", str(SOURCE / "greetings.cpp"), str(CITIES / "mid_hook.cpp"),
            str(CITIES / "city_expansion.cpp"), "/link", "/OPT:REF", "/OUT:S8.Pungun.Greetings.dll"]
    command = f'call "{setup}" >nul && ' + subprocess.list2cmdline(args)
    subprocess.run(command, cwd=OUT, shell=True, check=True)
