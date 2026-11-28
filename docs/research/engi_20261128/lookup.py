"""연의전 이름 또는 사건 ID로 로컬 조사 자료를 조회한다."""

import argparse
import csv
import hashlib
import json
import sys
from collections import defaultdict
from pathlib import Path

from condition_labels import describe

DATA = Path(__file__).resolve().parent / "data"
EDITION = {"pk": "PK", "base": "기본판"}
MOD_EVENT = "1100"


def records(filename):
    with (DATA / filename).open(encoding="utf-8-sig", newline="") as file:
        yield from csv.DictReader(file)


def programs_for(edition, event_id):
    with (DATA / "event_programs.jsonl").open(encoding="utf-8") as file:
        for line in file:
            row = json.loads(line)
            if row["edition"] == edition and row["event"] == int(event_id):
                yield row


def compact(text):
    return " ".join(text.split())


def display_name(row):
    return f"{row['사건_ID']} {row['사건명'] or '(이름 없음)'}"


def find_events(events, query):
    if query.isdecimal():
        return [row for row in events if int(row["사건_ID"]) == int(query)]
    match = compact(query).casefold()
    named = [row for row in events if row["사건명"] or row.get("묶음명")]
    exact = [row for row in named if compact(row["사건명"]).casefold() == match]
    return exact or [row for row in named if any(
        match in compact(row.get(column, "")).casefold() for column in ("사건명", "묶음명")
    )]


def show_metadata(row, by_id, groups):
    print(f"[{row['판본']}] {display_name(row)}")
    if "묶음_ID" not in row:
        print("연의전 묶음 연결 없음")
        return
    group = groups[row["묶음_ID"]]
    print(f"묶음 {row['묶음_ID']} {row['묶음명']} | 분류 {row['종류']} ({row['종류값']})")
    print("설명문", compact(row["설명문"]) or "문자열 없음")
    officers = [f"{row[f'대표무장{i}']} ({row[f'대표무장{i}_ID']})"
                for i in range(1, 4) if row[f"대표무장{i}_ID"]]
    print("대표무장", ", ".join(officers) or "사건 레코드에 명시 없음")
    for caption, slots in (("선행 사건", range(1, 4)), ("배제 사건", range(4, 7))):
        ids = [row[f"관련사건_{slot}"] for slot in slots if row[f"관련사건_{slot}"]]
        print(caption, ", ".join(display_name(by_id[i]) if i in by_id else i for i in ids) or "지정 없음")
    year = group.get("198년_캡처_종료연_원값")
    month = group.get("198년_캡처_종료월_원값")
    if not year:
        print("기한  해당 판본의 관측값 없음")
    elif year == month == "0":
        print("기한  198년 저장 상태에서 묶음 종료 연·월 0/0. 고정 기한은 미확인")
    else:
        print(f"기한  198년 저장 상태에서 묶음 종료 연·월 원값 {year}/{month}")


def show_results(row, details):
    if row["판본"] == "PK":
        examples = [r for filename in ("result_examples.csv", "result_indirect_examples.csv")
                    if (DATA / filename).is_file() for r in records(filename) if r["event"] == row["사건_ID"]]
        for result in examples:
            print("확인된 결과 명령 ", result["result_ko"])
            if details:
                print("  근거 ", result["evidence"])
        sources = (("S13 실행", "event_result_refs.csv"), ("화면 미리보기", "event_preview_refs.csv"))
        by_scene = defaultdict(dict)
        scene_sources = defaultdict(list)
        for source, filename in sources:
            for ref in records(filename):
                if ref["event"] != row["사건_ID"]:
                    continue
                scene = ref["archive"], ref["scene"]
                if source not in scene_sources[scene]:
                    scene_sources[scene].append(source)
                key = ref["block"], ref["command"], ref["kind"], ref["message_key"], ref["text_ko"]
                by_scene[scene][key] = ref
        if "묶음_ID" in row:
            preview = "0", str(int(row["사건_ID"]) - 501)
            if "화면 미리보기" not in scene_sources.get(preview, []):
                print(f"화면 미리보기  장면 {preview[0]}/{preview[1]}의 결과 문구 후보 미확인")
        labels = {"handler-template-candidate": "처리기 후보", "current-event-text": "현재 사건 문구",
                  "designated-event-text": "지정 사건 문구", "indirect-effect-reference": "간접 효과 근거"}
        for (archive, entry), unique_refs in by_scene.items():
            refs = unique_refs.values()
            source = "·".join(scene_sources[archive, entry])
            print(f"장면 {archive}/{entry} {source} 결과 문구 후보 (분기·게임 상태에 따라 달라짐)")
            if details:
                for ref in refs:
                    target = f" → {ref['message_key']}" if ref["message_key"] else ""
                    print(f"  장면 {ref['archive']}/{ref['scene']} 블록 {ref['block']} 명령 {ref['command']}"
                          f"  {ref['opcode']}({ref['operands']}){target}"
                          f"  {labels[ref['kind']]}  {compact(ref['text_ko'])}")
            else:
                strings = list(dict.fromkeys((labels[ref["kind"]], compact(ref["text_ko"])) for ref in refs))
                for label, caption in strings[:3]:
                    print(f"  {label}  {caption}")
                if len(strings) > 3:
                    print(f"  그 외 {len(strings) - 3}종 (--details)")
        if not by_scene and not examples:
            print("결과 명령  조사 자료에서 이 사건에 연결된 결과 문구 미확인")
    note = row.get("217_같은칸_문구", "")
    if note and details:
        print(f"참고용 217번 그룹 같은 칸 ({row['217_같은칸_키']}, 장면별 사용 여부 다름)"
              f"  {compact(note)}")


def template_index():
    texts = defaultdict(list)
    for row in records("condition_templates.csv"):
        text = compact(row["template_ko"])
        if text and text not in texts[int(row["opcode"])]:
            texts[int(row["opcode"])].append(text)
    return texts


def condition_hint(op, negated, args, children, edition, templates, details):
    meaning = describe(op, args, edition=edition, negated=bool(negated))
    if meaning:
        return meaning
    if edition == "pk" and op == 1211 and len(args) == 2 and args[0] == 3:
        return f"보주 계통을 {args[1]}개 이상 모두 개방"
    choices = templates.get(op, [])
    # Generic comparator strings do not identify the operands of an unknown leaf.
    hints = [hint for hint in choices if "{" in hint] or (choices if children else [])
    return " / ".join(hints) if details else next(iter(hints), "")


def tree_lines(node, edition, templates, depth=0):
    op, negated, args, *children = node
    operands = " ".join(map(str, args))
    line = f"{'  ' * depth}{'NOT ' if negated else ''}{op}" + (f" [{operands}]" if operands else "")
    hint = condition_hint(op, negated, args, children, edition, templates, True)
    if hint:
        line += "  " + hint
    yield line
    for child in children[0] if children else []:
        yield from tree_lines(child, edition, templates, depth + 1)


def show_programs(programs, edition, templates, details):
    if not programs:
        print("조건·동작 프로그램  연결 자료 없음")
        return
    print(f"조건·동작 프로그램  아카이브 {programs[0]['archive']}, 엔트리 {programs[0]['entry']}, "
          f"하위 프로그램 {len(programs)}개")
    if not details:
        gate = programs[0]["gates"][1]
        nodes = gate[3] if len(gate) == 4 else [gate]
        print(f"  첫 하위 프로그램 가운데 조건의 직접 항목 {len(nodes)}개 (전체 트리는 --details)")
        for node in nodes:
            op, neg, args, *nested = node
            hint = condition_hint(op, neg, args, nested, edition, templates, False)
            child_count = f", 하위 {len(nested[0])}개" if nested else ""
            print(f"    {'NOT ' if neg else ''}{op} {args}{child_count}  {hint}".rstrip())
        return
    for program in programs:
        print(f"  하위 프로그램 {program['sub']}")
        for label, gate in zip(("앞", "가운데", "뒤"), program["gates"]):
            print(f"    {label} 조건 트리")
            for line in tree_lines(gate, edition, templates):
                print("      " + line)
        for label, actions in zip(("A", "B"), program["actions"]):
            print(f"    동작 {label}  " + (", ".join(str(action) for action in actions) or "없음"))


def show_dates(edition, row, by_id, details):
    if edition == "pk" and row.get("묶음_ID"):
        observed = [r for r in records("saved_deadlines.csv")
                    if r["묶음_ID"] == row["묶음_ID"] and r["유효_연월"] == "1"]
        if observed:
            totals = sum(int(r["관측_저장수"]) for r in observed)
            print(f"  PK 저장 {observed[0]['검사_저장수']}개 중 {totals}개에서 이 묶음의 유효 종료 "
                  f"연·월 {len(observed)}종 관측")
            dates = observed if details else observed[:3]
            print("  관측값  " + ", ".join(f"{r['종료연_원값']}/{r['종료월_원값']}" for r in dates)
                  + (" …" if len(dates) < len(observed) else ""))
    matches = [r for r in records("date_rules.csv")
               if r["edition"] == edition and r["event"] == row["사건_ID"]]
    seen = set()
    for ref in matches:
        key = (ref["opcode"], ref["neg"], ref["args"])
        if not details and key in seen:
            continue
        seen.add(key)
        op = int(ref["opcode"])
        args = json.loads(ref["args"])
        meaning = ref["role_ko"]
        if op == 5:
            meaning = f"기한 설정, 현재월 + {args[0]}개월"
        elif op == 7:
            meaning = f"기한 설정, 목표 {args[0]}년 {args[1]}월 / 최소 여유 {args[2]}개월"
        elif edition == "pk" and op == 130 and 0 <= args[2] <= 4:
            comparison = ("미만", "이하", "같음", "이상", "초과")[args[2]]
            meaning = f"현재 연월이 {args[0]}년 {args[1]}월 {comparison}"
        elif edition == "pk" and op == 120 and args[1] == 3:
            ref_id = str(args[0] + 501)
            name = display_name(by_id[ref_id]) if ref_id in by_id else ref_id
            meaning = f"사건 {name} 실행 후 {args[2]}개월 이상 경과"
        print(f"시간 규칙  하위 프로그램 {ref['sub']}, 트리 {ref['gate']} {ref['path']}  "
              f"{'NOT ' if ref['neg'] == '1' else ''}{meaning}  ({op} {args})")


def local_messages(game_dir):
    from scene_messages import load_messages
    path = game_dir / "0001_PK_KR" / "GameMsg.bin"
    catalog = json.loads((DATA / "catalog-evidence.json").read_text(encoding="utf-8"))
    expected = catalog["PK"]["source_sha256"]["0001_PK_KR/GameMsg.bin"]
    with path.open("rb") as file:
        if hashlib.file_digest(file, "sha256").hexdigest() != expected:
            raise ValueError("한국어 GameMsg.bin의 SHA-256이 이 조사 자료의 판본과 다릅니다.")
    return load_messages(path)


def show_talk(talk_rows, groups, details):
    known_speakers = {"0": "서술", "5005": "사마휘", "5007": "좌자", "9051": "주인공"}
    for row in talk_rows:
        if not details and not row["group"]:
            continue
        caption = f"    행 {row['row']}"
        if row["group"]:
            speaker = known_speakers.get(row["speaker"], "")
            caption += f" 화자 {row['speaker']} {speaker} 메시지 {row['group']}/{row['cell']}"
        if details:
            caption += (f" 장소 {row['place']}, 좌·중·우 {row['left']}/{row['center']}/{row['right']}"
                        f", 표정 {row['face']}, 제어 {row['commands'] or '없음'}")
        print(caption)
        if groups is not None and row["group"]:
            from scene_messages import tokens
            for key in row["literal_keys"].split():
                group, cell = divmod(int(key), 20000)
                fragments, _ = tokens(groups[group][cell])
                print(f"      {group}/{cell}", " | ".join(compact(part) for part in fragments))


def show_scenes(edition, event_id, in_chronicle, details, game_dir):
    scenes = defaultdict(list)
    for row in records("event_scenes.csv"):
        if row["edition"] == edition and row["event"] == event_id:
            scenes[row["scene_archive"], row["scene"]].append(row)
    if not scenes:
        print("실행 장면  S13 사건 동작에서 직접 참조한 장면 없음")
    preview = ("0", str(int(event_id) - 501)) if edition == "pk" and in_chronicle else None
    if preview:
        scenes.setdefault(preview, [])
    if not scenes:
        return
    commands = defaultdict(list)
    by_xl = defaultdict(list)
    groups = None
    if edition == "pk":
        for command in records("scene_commands.csv"):
            key = command["archive"], command["scene"]
            if key in scenes:
                commands[key].append(command)
        for row in records("dialogue_rows.csv"):
            by_xl[row["xl"]].append(row)
        if game_dir:
            groups = local_messages(game_dir)
    for (archive, entry), triggers in scenes.items():
        print(f"장면  {archive}/{entry}")
        if (archive, entry) == preview:
            print("  ← 화면 미리보기의 사건 번호 조회")
        for trigger in triggers:
            print(f"  ← 하위 프로그램 {trigger['sub']} 동작 {trigger['action_stream']}"
                  f"[{trigger['action_index']}] 명령 {trigger['opcode']}")
        if edition != "pk":
            print("  대화 색인은 PK판에서만 조사")
            continue
        scene_code = commands[archive, entry]
        if details:
            for command in scene_code:
                print(f"    블록 {command['block']} 명령 {command['command']}  {command['opcode']}"
                      f"({command['operands']})")
        refs = [command for command in scene_code if command["opcode"] == "1700"]
        if not refs:
            print("  이 장면의 직접 대화 참조 없음")
        shown = set()
        for ref in refs:
            xl = ref["operands"]
            kind = "명령 경계 확인" if ref["evidence"] == "dispatcher-and-block" else ref["evidence"]
            rows = by_xl[xl]
            count = sum(bool(row["group"]) for row in rows)
            print(f"  블록 {ref['block']} → 대화 XL {xl} ({kind}, 메시지 행 {count}개)")
            if (details or groups is not None) and xl not in shown:
                show_talk(rows, groups, details)
                shown.add(xl)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("query", help="사건 번호, 사건명 또는 묶음명")
    parser.add_argument("--edition", choices=EDITION, default="pk", help="pk(기본값) 또는 base(기본판)")
    parser.add_argument("--details", action="store_true", help="모든 조건 트리, 동작 스트림, 대화 행 표시")
    parser.add_argument("--dialogue", metavar="SAN8R", type=Path,
                        help="지정한 설치 폴더에서 한국어 대사 텍스트 후보를 읽어서 표시 (PK)")
    args = parser.parse_args()
    if args.dialogue and args.edition != "pk":
        parser.error("--dialogue는 --edition pk에서만 사용할 수 있습니다.")
    if not args.query.strip():
        parser.error("사건 번호나 이름을 입력하세요.")
    edition = EDITION[args.edition]
    rows = [row for filename in ("chronicle-events.csv", "event-slots-without-chronicle.csv")
            for row in records(filename) if row["판본"] == edition]
    query = args.query.strip()
    if args.edition == "pk" and query in ("전투단", "전투단 창설", "직속 전투단 창설"):
        query = MOD_EVENT
    matches = find_events(rows, query)
    if not matches:
        print("일치하는 사건이 없습니다.", file=sys.stderr)
        return 1
    if len(matches) > 1:
        print(f"[{edition}] 검색 결과 {len(matches)}건. 사건 번호로 상세 조회할 수 있습니다.")
        for row in matches:
            print(f"  {display_name(row)}  |  {row.get('묶음명', '연의전 묶음 연결 없음')}")
        return 0
    row = matches[0]
    groups = {g["묶음_ID"]: g for g in records("chronicle-groups.csv") if g["판본"] == edition}
    by_id = {r["사건_ID"]: r for r in rows}
    show_metadata(row, by_id, groups)
    if args.edition == "pk" and row["사건_ID"] == MOD_EVENT:
        titles = DATA.parents[3] / "src/scripting/managed/S8.Titles"
        story = json.loads((titles / "assets/battle-group-story.json").read_text(encoding="utf-8-sig"))
        messages = json.loads((titles / "files/story-messages.json").read_text(encoding="utf-8-sig"))
        print(f"풍운모드 등록  묶음 284 {story['groupTitle']} / 1100 {story['title']} (목표)")
        print("모드 대표무장  현재 주인공   기한  없음")
        print("모드 설명·조건  216[440] ", compact(messages["216"]["440"]))
        print("모드 결과 미리보기 ", story["resultPreview"])
        print("모드 진행  소개 메시지 → 후보 선택·결정 → 지급 → 선택별 대사와 맺음말")
        print("           지급 전에 취소하면 재실행할 수 있다. 지급 후에는 획득 상태를 유지한다.")
        print("모드 각본·연출·시험 근거 ", DATA.parent / "battlegroup.md")
        return 0
    show_dates(args.edition, row, by_id, args.details)
    show_results(row, args.details)
    programs = list(programs_for(args.edition, row["사건_ID"]))
    show_programs(programs, args.edition, template_index() if args.edition == "pk" else {}, args.details)
    show_scenes(args.edition, row["사건_ID"], "묶음_ID" in row, args.details, args.dialogue)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError) as exc:
        sys.exit(f"조회 실패. {exc}")
