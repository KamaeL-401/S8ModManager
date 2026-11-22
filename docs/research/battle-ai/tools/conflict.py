"""우리 모드(xinput1_4.dll)의 패치 자리와 hid.dll 패치 자리의 겹침을 센다.
자료: diff.pkl(실행 중 바뀐 자리), ai_sites.txt(전략 AI 122곳), site_map.txt(hid.dll 안 주소 상수)."""
import pickle, re, sys
from r8 import *
from heads import head_of

d = pickle.load(open('diff.pkl', 'rb'))
ours, hid_live = [], []
for s, e, disk, lv, target, own in d['runs']:
    if 'XINPUT' in own.upper():
        ours.append((s, e, own))
    elif 'usertab' in own.lower():
        pass
    else:
        hid_live.append((s, e, own))

ai = []
for line in open('ai_sites.txt', encoding='utf-8'):
    p = line.split()
    if len(p) >= 3:
        ai.append((p[0], int(p[1], 16), len(p[2]) // 2, 'applied' in line))

# hid.dll 안에 상수로만 있는(꺼져 있을 수 있는) 자리
hid_static = set()
for line in open('site_map.txt', encoding='utf-8', errors='replace'):
    m = re.match(r'\s+imm ([0-9A-F]+) @hid', line)
    if m:
        hid_static.add(int(m.group(1), 16))


def fn(r):
    return head_of(r) or 0


our_fn = {}
for s, e, own in ours:
    our_fn.setdefault(fn(s), []).append((s, e, own))

print('우리 자리 %d, hid 실행 중 %d, 전략 AI 표 %d, hid 상수 %d' % (len(ours), len(hid_live), len(ai), len(hid_static)))

print('\n== 1. 바이트가 겹치는 자리')
n = 0
for s, e, own in ours:
    for name, a, ln, ap in ai:
        if s < a + ln and a < e:
            print('  우리 %X-%X  <-> 전략AI %s %X' % (s, e, name, a)); n += 1
    for hs, he, how in hid_live:
        if s < he and hs < e:
            print('  우리 %X-%X  <-> hid %X-%X' % (s, e, hs, he)); n += 1
    for a in hid_static:
        if s - 8 <= a < e:
            print('  우리 %X-%X  <-> hid 상수 %X' % (s, e, a)); n += 1
print('  합계', n)

print('\n== 2. 같은 함수 안에 함께 있는 자리')
seen = set()
rows = []
for name, a, ln, ap in ai:
    f = fn(a)
    if f in our_fn:
        rows.append((f, '전략AI %s %X%s' % (name, a, '' if ap else '(미적용)')))
for hs, he, how in hid_live:
    f = fn(hs)
    if f in our_fn:
        rows.append((f, 'hid %X-%X' % (hs, he)))
for a in hid_static:
    f = fn(a)
    if f in our_fn and not any(hs <= a < he for hs, he, _ in hid_live):
        rows.append((f, 'hid 상수 %X' % a))
for f in sorted(set(r[0] for r in rows)):
    print('  함수 %X' % f)
    for s, e, own in our_fn[f]:
        print('     우리 %X-%X -> %s' % (s, e, own.split('->')[-1].strip()))
    for r in sorted(set(x[1] for x in rows if x[0] == f)):
        print('     ' + r)
print('  함수 수', len(set(r[0] for r in rows)))

print('\n== 3. 우리 자리의 구역 분포')
import collections
c = collections.Counter('%X' % (s >> 16) for s, e, own in ours)
print('  ' + ' '.join('%s0000:%d' % kv for kv in sorted(c.items(), key=lambda kv: int(kv[0], 16))))
c2 = collections.Counter('%X' % (a >> 16) for name, a, ln, ap in ai)
print('  전략AI ' + ' '.join('%s0000:%d' % kv for kv in sorted(c2.items(), key=lambda kv: int(kv[0], 16))))
