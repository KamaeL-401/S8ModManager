"""주인을 다시 가린 표(owners.pkl)로 우리 자리와 hid 자리의 같은 함수 겹침을 다시 센다."""
import pickle, re, collections
from r8 import *
from heads import head_of

own = pickle.load(open('owners.pkl', 'rb'))
ai = {}
for line in open('ai_sites.txt', encoding='utf-8'):
    p = line.split()
    if len(p) >= 3:
        ai[int(p[1], 16)] = (p[0], 'applied' in line)
tags = {}
cur = None
for line in open('site_map.txt', encoding='utf-8', errors='replace'):
    m = re.match(r'([0-9A-F]+) len', line)
    if m:
        cur = int(m.group(1), 16)
    m = re.match(r'\s+imm [0-9A-F]+ @hid\+[0-9A-F]+ fn [0-9A-F-]+ : (.*)', line)
    if m and cur is not None and cur not in tags:
        tags[cur] = m.group(1)[:60]


def fn(a):
    return head_of(a) or None


ours = [(s, e, ev) for s, e, side, ev in own if side == '우리']
both = [(s, e, ev) for s, e, side, ev in own if side == 'hid+우리']
hid = [(s, e, ev) for s, e, side, ev in own if side == 'hid']
unk = [(s, e, ev) for s, e, side, ev in own if side == '모름']
print('우리 %d / hid %d / 양쪽 %d / 모름 %d' % (len(ours), len(hid), len(both), len(unk)))

byfn = collections.defaultdict(lambda: {'우리': [], 'hid': [], 'AI': []})
for s, e, ev in ours:
    byfn[fn(s)]['우리'].append(s)
for s, e, ev in hid:
    byfn[fn(s)]['hid'].append(s)
for a, (nm, ap) in ai.items():
    byfn[fn(a)]['AI'].append((a, nm, ap))

print('\n== 전략 AI 표(122곳)와 우리 자리가 같은 함수에 있는 곳')
n = 0
for f, v in sorted(byfn.items(), key=lambda kv: kv[0] or 0):
    if f and v['우리'] and v['AI']:
        n += 1
        print('  함수 %X' % f)
        print('     우리: ' + ' '.join('%X' % x for x in sorted(v['우리'])))
        for a, nm, ap in sorted(v['AI']):
            near = min(abs(a - x) for x in v['우리'])
            print('     AI %-28s %X %s  (가장 가까운 우리 자리까지 %d바이트)' % (nm, a, '' if ap else '미적용', near))
print('  함수 수', n)

print('\n== 그 밖의 hid 자리와 우리 자리가 같은 함수에 있는 곳')
n = 0
for f, v in sorted(byfn.items(), key=lambda kv: kv[0] or 0):
    hs = [x for x in v['hid'] if x not in ai]
    if f and v['우리'] and hs:
        n += 1
        print('  함수 %X  우리: %s' % (f, ' '.join('%X' % x for x in sorted(v['우리']))))
        for x in sorted(hs):
            print('     hid %X  %s' % (x, tags.get(x, '')))
print('  함수 수', n)

print('\n== 함수 머리를 못 찾은 자리 가운데 64바이트 안에 서로 있는 곳')
for s, e, ev in ours:
    for hs, he, hev in hid:
        if abs(s - hs) < 64 and fn(s) is None:
            print('  우리 %X  hid %X' % (s, hs))
