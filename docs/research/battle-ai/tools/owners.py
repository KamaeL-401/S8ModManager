"""실행 중 바뀐 409곳의 주인을 다시 가린다.
근거: (가) 건너간 곳이 어느 모듈인가 (나) 주소가 우리 소스에 적혀 있는가 (다) 주소가 hid.dll 안 상수/전략 AI 표에 있는가
(라) 같은 메모리 덩어리(할당 기준 주소)를 쓰는 다른 자리의 주인."""
import pickle, re, os, collections
from r8 import *
from heads import head_of

SRC = r'C:\Users\lance\source\S8ModManager\src'
d = pickle.load(open('diff.pkl', 'rb'))
runs = d['runs']

src = {}
for root, _, files in os.walk(SRC):
    for f in files:
        if f.endswith(('.cpp', '.h', '.inl', '.cs', '.hpp')):
            p = os.path.join(root, f)
            for i, line in enumerate(open(p, encoding='utf-8', errors='replace'), 1):
                for m in re.finditer(r'0x([0-9A-Fa-f]{5,7})\b', line):
                    src.setdefault(int(m.group(1), 16), '%s:%d' % (os.path.relpath(p, SRC), i))
hidc = set()
for line in open('site_map.txt', encoding='utf-8', errors='replace'):
    m = re.match(r'\s+imm ([0-9A-F]+) @hid', line)
    if m:
        hidc.add(int(m.group(1), 16))
ai = {}
for line in open('ai_sites.txt', encoding='utf-8'):
    p = line.split()
    if len(p) >= 3:
        ai[int(p[1], 16)] = p[0]

lines = {}
for line in open('diff.txt', encoding='utf-8', errors='replace'):
    m = re.match(r'([0-9A-F]+)-([0-9A-F]+) len', line)
    if m:
        lines[int(m.group(1), 16)] = line
alloc_of = {}
for s, l in lines.items():
    m = re.search(r'alloc ([0-9A-F]+)', l)
    if m:
        alloc_of[s] = m.group(1)

rows = []
for s, e, disk, lv, target, own in runs:
    u = own.upper()
    ev = []
    if 'XINPUT' in u:
        ev.append('우리:모듈')
    if 'USERTAB' in u:
        ev.append('usertab')
    if 'HID.DLL' in u:
        ev.append('hid:모듈')
    if any((s + k) in src for k in range(-5, e - s + 1)):
        ev.append('우리:소스')
    if any((s + k) in hidc for k in range(-2, e - s + 1)):
        ev.append('hid:상수')
    if any((s + k) in ai for k in range(-2, e - s + 1)):
        ev.append('hid:전략AI')
    rows.append([s, e, ev, alloc_of.get(s)])

# 덩어리로 주인 넓히기
vote = collections.defaultdict(collections.Counter)
for s, e, ev, al in rows:
    if al:
        for x in ev:
            vote[al][x.split(':')[0]] += 1
for r in rows:
    if not r[2] and r[3] and vote[r[3]]:
        r[2].append(vote[r[3]].most_common(1)[0][0] + ':덩어리')


def side(ev):
    k = set(x.split(':')[0] for x in ev)
    return '+'.join(sorted(k)) if k else '모름'


c = collections.Counter(side(r[2]) for r in rows)
print(dict(c))
print('\n덩어리별:')
for al, v in sorted(vote.items()):
    print('  ', al, dict(v))
print('\n== 양쪽 근거가 다 있는 자리')
for s, e, ev, al in rows:
    if '+' in side(ev) and 'usertab' not in side(ev):
        print('  %X-%X %s  %s' % (s, e, ev, lines.get(s, '')[:110].strip()))
print('\n== 주인 모름')
for s, e, ev, al in rows:
    if side(ev) == '모름':
        print('  ' + lines.get(s, '%X' % s)[:150].strip())
pickle.dump([(s, e, side(ev), ev) for s, e, ev, al in rows], open('owners.pkl', 'wb'))
