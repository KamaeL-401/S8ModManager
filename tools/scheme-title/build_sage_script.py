"""현자 각본(docs/design/Wind_Central_Debater_Sages_Script.md)을 위명 모드 자산 sage-script.json 으로 옮긴다.
사용: python build_sage_script.py  (저장소 뿌리 기준 경로를 쓴다)"""
import json, os, re

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
SRC = os.path.join(ROOT, 'docs', 'design', 'Wind_Central_Debater_Sages_Script.md')
OUT = os.path.join(ROOT, 'src', 'scripting', 'managed', 'S8.Titles', 'assets', 'sage-script.json')
SCENES = {'①': 'arrive', '②': 'ask', '③-보조': 'winAlt', '③': 'win', '④': 'after', '⑤': 'lose'}


def cells(line):
    return [c.strip() for c in line.strip().strip('|').split('|')]


sages, sage, scene, table = {}, None, None, None
for line in open(SRC, encoding='utf-8'):
    if m := re.match(r'## \d+\. (\S+)\((\d+)\)', line):
        sage = {'name': m.group(1), 'scenes': {}, 'notices': {}, 'picker': {}}
        sages[m.group(2)] = sage
        continue

    if line.startswith('## '):
        sage = None
        continue

    if sage is None:
        continue
    if line.startswith('#### '):
        head = line[5:].strip()
        scene = next((key for mark, key in SCENES.items() if head.startswith(mark)), None)
        table = 'notices' if head.startswith('알림') else 'picker' if head.startswith('고르기') else 'scene' if scene else None
        continue

    if not line.startswith('|') or line.startswith('| ---') or line.startswith('| 번호') or line.startswith('| 때') or line.startswith('| 칸'):
        continue
    row = cells(line)
    if table == 'scene':
        down, level, up = row[2], row[3], row[4]
        level = down if level == '〃' else level
        up = level if up == '〃' else up
        speaker = 'hero' if row[1] == '주인공' else 'sage'

        for text in (down, level, up):
            if len(text) > 34:
                raise SystemExit(f'너무 긴 줄: {text}')

        sage['scenes'].setdefault(scene, []).append({'speaker': speaker, 'down': down, 'level': level, 'up': up})
    elif table in ('notices', 'picker'):
        sage[table][row[0]] = row[1]

os.makedirs(os.path.dirname(OUT), exist_ok=True)
json.dump(sages, open(OUT, 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
print(OUT, {k: {s: len(v) for s, v in x['scenes'].items()} for k, x in sages.items()})
