"""꿈·선악 초안과 담화 문장으로 시험판을 만들고 계산을 검사한다.

python tools/soul-eval/build-soul.py   결과는 out/soul
"""
import csv
import json
import math
import os
from pathlib import Path
import random
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "soul"
MOD = ROOT / "src/mods/S8.Pungun.Soul"
CITIES = MOD.parent / "S8.Pungun.Cities"
DRAFT = ROOT / "docs/design/Pungun_Soul_Officer_Draft.csv"
TALK = ROOT / "docs/design/Pungun_Soul_Talk_Lines_KR.csv"

# soul_talk.h 의 Topic 과 같은 순서. 값은 선·중·악(꿈은 꿈마다) 갈래에 있어야 할 문장 수.
REPLIES = "승낙 거절 충절 자유 귀순 해방 권유 사면 불허".split()
TOPICS = {"상생": 3, "좋음": 3, "보통": 3, "어색": 3, "흥미맞음": 3, "흥미어긋남": 3, "꿈": 3,
          **{kin + mood: 2 for kin in ("부모", "자식", "형제", "친척") for mood in ("좋음", "보통", "어색")},
          "배우자": 2, "의형제": 2, **dict.fromkeys(REPLIES, 1), "가족응답": 2, "사관포부": 1}
LINE_LIMIT = 27
sys.path.insert(0, str(Path(__file__).parent / "simulation"))
import soul  # noqa: E402


def read_draft():
    with DRAFT.open(encoding="utf-8-sig", newline="") as stream:
        records = list(csv.DictReader(stream))
        rows = {int(r["번호"]): (soul.DN.index(r["꿈"]), int(r["선악"]), soul.DN.index(r["보조꿈"])) for r in records}

    if len(records) != 1000 or rows.keys() != set(range(1, 1001)) or any(abs(good) > 100 for _, good,
        _ in rows.values()):
        raise ValueError("초안의 번호나 선악 값이 올바르지 않습니다")

    return rows


def expected(distance, a, b):
    affinity = (soul.soul(a, b) + soul.soul(b, a)) / 2
    shift = 10 * max(-1, min(1, (affinity - 20) / 40))
    return max(0, min(75, math.floor(distance - shift + .5)))


def write_tables(draft):
    (OUT / "soul.inc").write_text(
        "{0, 0, 0},\n" + "".join(f"{{{d}, {g}, {b}}},\n" for _, (d, g, b) in sorted(draft.items())), encoding="utf-8")
    lines, dice = [], random.Random(8)
    for scenario in ("102", "206"):
        people = list(soul.people(scenario).values())
        for person in people:
            dream, person.good, _ = draft[person.id]
            person.dream = soul.DN[dream]

        row = lambda o: "{%d, %d, %d, %d, %d, %d, %d, %d, %d}" % (
            soul.DN.index(o.dream), o.good, o.per, o.greed, o.hob, o.val, *o.fame)
        for _ in range(2000):
            a, b = dice.sample(people, 2)
            distance = soul.sd(a, b)
            lines.append(f"{{{row(a)}, {row(b)}, {distance}, {expected(distance, a, b)}}},\n")

    (OUT / "soul_cases.inc").write_text("".join(lines), encoding="utf-8")


def tags(topic):
    if topic in ("꿈", "사관포부"):
        return soul.DN
    return REPLIES if topic == "가족응답" else ("선", "중", "악")


def write_talk():
    """한 줄에 하대·대등·공대. 비운 말투는 가장 가까운 말투로 채운다(부모는 하대뿐, 자식은 공대뿐이다)."""
    topics, rows, counts = list(TOPICS), [], {}
    with TALK.open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            topic, tag = row["상황"], row["선악·꿈"]
            number = tags(topic).index(tag)
            down, even, up = (row[tone] for tone in ("하대", "대등", "공대"))
            texts = (down or even or up, up or even or down, even or down or up)

            for text in texts:
                parts = text.split("/")
                if len(parts) > 2 or any(not p or p != p.strip() or len(p) > LINE_LIMIT for p in parts):
                    raise ValueError(f"문장 모양이 올바르지 않습니다: {text!r}")

            counts[topic, number] = counts.get((topic, number), 0) + 1
            rows.append("{static_cast<s8::pungun::soul::Topic>(%d), %d, {%s}},\n" % (topics.index(topic), number,
                ", ".join(
                "L" + json.dumps(text.replace("/", "\n"), ensure_ascii=False) for text in texts)))

    expected = {(topic, number): count for topic, count in TOPICS.items()
                for number in range(len(tags(topic)))}
    if counts != expected:
        raise ValueError(f"문장 수가 맞지 않습니다: {sorted(set(counts.items()) ^ set(expected.items()))}")
    (OUT / "soul_talk.inc").write_text("".join(rows), encoding="utf-8")

    # 동명이인은 장수 번호로 가른다. 명부에 삽입·이동이 생겨도 말투가 뒤바뀌지 않게 한다.
    with DRAFT.open(encoding="utf-8-sig", newline="") as stream:
        roster = {int(r["번호"]): r["이름"] for r in csv.DictReader(stream)}
    # 같은 표를 관리 모듈에도 포함한다. 화법 번호와 변형은 장수마다 한 쌍이다.
    kinds = "담백 호방 거침 과묵 신중 책략 냉소 위엄 온화 유쾌 당찬 공손".split()
    styles = {}

    with (DRAFT.parent / "Pungun_Soul_Officer_Styles.csv").open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            officer = int(row["번호"])
            kind, variant = int(row["화법번호"]), int(row["변형"])
            if (officer in styles or roster.get(officer) != row["이름"] or
                    not 0 <= kind < len(kinds) or row["화법"] != kinds[kind] or not 0 <= variant <= 255):
                raise ValueError(f"화법표 오류: {row}")

            styles[officer] = (kind, variant)

    if styles.keys() != roster.keys() or len(set(styles.values())) != len(roster):
        raise ValueError("장수별 화법 누락 또는 중복")
    (OUT / "soul_styles.inc").write_text("".join(
        f"{{{styles[i][0]}, {styles[i][1]}}},\n" for i in sorted(styles)), encoding="utf-8")

    portraits, spoken = {}, {}
    with (DRAFT.parent / "Pungun_Soul_Officer_Voices_KR.csv").open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            officer = int(row["번호"])
            if officer in portraits or roster.get(officer) != row["이름"]:
                raise ValueError(f"화자 번호·이름 불일치 또는 중복: {officer}")
            texts = [row[tone] for tone in ("하대", "공대", "대등")]

            for text in texts:
                if not text or text != text.strip() or len(text.encode("utf-16-le")) > LINE_LIMIT * 2 or any(
                        c in text for c in "\r\n{}|/"):
                    raise ValueError(f"장수 {officer}의 담화 형식 오류: {text!r}")

                if text in spoken:
                    raise ValueError(f"장수 {spoken[text]}·{officer} 담화 중복: {text}")
                spoken[text] = officer

            portraits[officer] = "{" + ", ".join("L" + json.dumps(s, ensure_ascii=False) for s in texts) + "},\n"

    if portraits.keys() != roster.keys():
        raise ValueError(f"개별 담화 누락: {sorted(roster.keys() - portraits.keys())}")
    (OUT / "soul_portraits.inc").write_text("".join(portraits[i] for i in sorted(roster)), encoding="utf-8")


def compile_all():
    installer = Path(os.environ["ProgramFiles(x86)"]) / "Microsoft Visual Studio/Installer/vswhere.exe"
    vs = subprocess.check_output([installer, "-latest", "-products", "*", "-requires",
                                  "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
                                  "-property", "installationPath"], text=True).strip()
    setup = Path(vs) / "VC/Auxiliary/Build/vcvars64.bat"
    common = ["cl", "/nologo", "/utf-8", "/std:c++20", "/EHsc", "/O2", "/W4", "/MT", f"/I{OUT}"]

    for args in (common + [str(ROOT / "tests/soul_score_tests.cpp"), "/Fe:soul_score_tests.exe"],
                 common + [str(ROOT / "tests/soul_talk_tests.cpp"), "/Fe:soul_talk_tests.exe"],
                 common + [str(ROOT / "tests/soul_event_tests.cpp"), "/Fe:soul_event_tests.exe"],
                 common + ["/Gy", "/LD", str(MOD / "soul.cpp"), str(CITIES / "mid_hook.cpp"),
                           str(CITIES / "city_expansion.cpp"), "/link", "/OPT:REF", "/OUT:S8.Pungun.Soul.dll"]):
        subprocess.run(f'call "{setup}" >nul && ' + subprocess.list2cmdline(args), cwd=OUT, shell=True, check=True)

    for test in ("soul_score_tests.exe", "soul_talk_tests.exe", "soul_event_tests.exe"):
        subprocess.run([OUT / test], check=True)


def dream_art(package, env):
    design = (ROOT / "docs/design/Pungun_Soul_Integrated_v0.3.md").read_text(encoding="utf-8-sig")
    goals = {p[1].strip(): p[2].strip() for p in
             (line.split("|") for line in design.split("## 꿈 11종")[1].split("###")[0].splitlines())
             if len(p) == 6}
    rows = []

    for name in soul.DN:
        others = sorted((d for d in soul.DN if d != name), key=lambda d: soul.DS[name, d])
        rows.append([name, goals[name], others[-1], others[0]])

    data = OUT / "dream-text.json"
    data.write_text(json.dumps(rows, ensure_ascii=False), encoding="utf-8")

    # 꿈 선택 화면: 코덱스 설계(out/soul/ui-study/v3/Program.csx)를 그대로 그려 내보낸다(tools/soul-eval/dream-picker).
    picker = ROOT / "tools/soul-eval/dream-picker"
    subprocess.run(["dotnet", "build", picker / "DreamPicker.csproj", "-c", "Release", "-m:1",
                    "-p:UseSharedCompilation=false", "-p:NuGetAudit=false"], env=env, check=True)
    shutil.rmtree(package / "dream", ignore_errors=True)
    subprocess.run(["dotnet", picker / "bin/Release/net10.0-windows/DreamPicker.dll", package / "dream", data,
                    MOD / "dream-cards.png"], cwd=ROOT / "out/soul/ui-study/v3", env=env, check=True)

    # 좌상단 제목 「꿈 선택」 글자(게임 제목 띠에 끼움). tools/scheme-title/build_caption.py 로 만든 것.
    shutil.copy2(MOD / "dream-caption.g1t", package / "dream/caption.g1t")


def intro_movie(package):
    # 인트로를 게임 영상 형식(VP9·Opus, 1920x1080, 29.97)으로 바꿔 movie/SOUL_INTRO.webm 에 둔다.
    source = ROOT / "out/soul/film/Pungun-Soul-Intro-Meteor.mp4"
    target = package / "movie/SOUL_INTRO.webm"
    target.parent.mkdir(exist_ok=True)
    if target.exists() and target.stat().st_mtime >= source.stat().st_mtime:
        return
    ffmpeg = shutil.which("ffmpeg") or r"C:/Program Files/ffmpeg-2023-08-20-git-f0b1cab538-essentials_build/bin/ffmpeg.exe"
    subprocess.run([ffmpeg, "-y", "-v", "error", "-i", source, "-r", "30000/1001", "-c:v", "libvpx-vp9", "-b:v", "6M",
                    "-deadline", "good", "-cpu-used", "4", "-row-mt", "1", "-c:a", "libopus", "-b:a", "160k",
                    "-ar", "48000", "-ac", "2", target], check=True)


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    write_tables(read_draft())
    write_talk()
    compile_all()
    env = dict(os.environ, DOTNET_CLI_TELEMETRY_OPTOUT="1", DOTNET_CLI_HOME=str(OUT / "dotnet"))
    tests = ROOT / "tests/soul-save"
    subprocess.run(["dotnet", "build", tests / "SoulSaveTests.csproj", "-c", "Release", "-m:1",
                    "-p:UseSharedCompilation=false", "-p:NuGetAudit=false"], env=env, check=True)
    subprocess.run(["dotnet", tests / "bin/Release/net10.0/SoulSaveTests.dll",
                    OUT / "S8.Pungun.Soul.dll", MOD / "soul-rules.draft.json"], env=env, check=True)
    package = OUT / "s8.pungun-soul"
    package.mkdir(exist_ok=True)
    dream_art(package, env)
    intro_movie(package)

    for source in (OUT / "S8.Pungun.Soul.dll", MOD / "bin/Release/net10.0/S8.Soul.World.dll",
                   MOD / "soul-rules.json", MOD / "soul-rules.draft.json", MOD / "mod.json"):
        shutil.copy2(source, package)

    print(package)
