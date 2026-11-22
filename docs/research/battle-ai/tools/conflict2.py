"""우리 소스에 적힌 모든 게임 주소를 hid.dll 패치 자리와 견준다.
(1) 머리 16바이트 검증표와 겹침 (2) 되돌아갈 주소 비교가 hid 가 옮긴 호출과 겹침
(3) hid 가 호출 대상을 바꿔 우리 훅을 건너뛰는 곳 (4) 소스에만 있는 훅 대상의 같은 함수 겹침"""
import pickle, re, os, struct, sys
from r8 import *
from heads import head_of

SRC = r'C:\Users\lance\source\S8ModManager\src'
d = pickle.load(open('diff.pkl', 'rb'))
hid = [(s, e, disk, lv) for s, e, disk, lv, target, own in d['runs'] if 'XINPUT' not in own.upper() and 'usertab' not in own.lower()]
ours_live = set(s for s, e, disk, lv, target, own in d['runs'] if 'XINPUT' in own.upper())
ai = []
for line in open('ai_sites.txt', encoding='utf-8'):
    p = line.split()
    if len(p) >= 3:
        ai.append((p[1] and int(p[1], 16), len(p[2]) // 2, p[0]))
static = set()
for line in open('site_map.txt', encoding='utf-8', errors='replace'):
    m = re.match(r'\s+imm ([0-9A-F]+) @hid', line)
    if m:
        static.add(int(m.group(1), 16))
allhid = [(s, e, 'hid 실행 중') for s, e, _, _ in hid] + [(a, a + n, '전략AI ' + nm) for a, n, nm in ai] + [(a, a + 1, 'hid 상수') for a in static]

text = [s for s in pe.sections if s.Name.startswith(b'.text')][0]
lo, hi = text.VirtualAddress, text.VirtualAddress + text.Misc_VirtualSize
addr = {}
for root, _, files in os.walk(SRC):
    for f in files:
        if not f.endswith(('.cpp', '.h', '.inl', '.cs', '.hpp')):
            continue
        p = os.path.join(root, f)
        for i, line in enumerate(open(p, encoding='utf-8', errors='replace'), 1):
            for m in re.finditer(r'0x([0-9A-Fa-f]{5,7})\b', line):
                v = int(m.group(1), 16)
                if lo <= v < hi:
                    addr.setdefault(v, []).append('%s:%d' % (os.path.relpath(p, SRC), i))
print('소스의 코드 주소 %d개 (실행 중 훅 %d개)' % (len(addr), len(ours_live)))

heads = {v for v in addr if head_of(v) == v}
mids = {v for v in addr if head_of(v) not in (v, None, 0)}
print('함수 머리 %d, 함수 안 %d, 머리 못 찾음 %d' % (len(heads), len(mids), len(addr) - len(heads) - len(mids)))

print('\n== (1) 우리 주소의 앞 16바이트 안에 hid 변경이 있는 곳')
n = 0
for v in sorted(addr):
    for s, e, what in allhid:
        if v <= s < v + 16 or (s < v < e):
            print('  %X  %s %X-%X   %s' % (v, what, s, e, addr[v][0])); n += 1
print('  합계', n)

print('\n== (2) 함수 안 주소(되돌아갈 주소 등) 바로 앞 호출이 hid 변경과 겹치는 곳')
n = 0
for v in sorted(mids):
    for s, e, what in allhid:
        if s < v and v - 6 < e:
            print('  %X  %s %X-%X   %s' % (v, what, s, e, addr[v][0])); n += 1
print('  합계', n)

print('\n== (3) hid 가 덮은 원본 명령이 우리가 훅을 건 함수를 부르던 곳')
n = 0
hooked = heads | ours_live
for s, e, disk, lv in hid:
    f = head_of(s) or s
    try:
        ins = [i for i in dis(max(f, s - 0x40), e + 8)]
    except Exception:
        continue
    for i in ins:
        a = i.address - base
        if a + i.size > s and a < e and i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x'):
            t = int(i.op_str, 16) - base
            if t in hooked:
                print('  hid %X-%X 가 덮은 %s %X  (우리: %s)' % (s, e, i.mnemonic, t, (addr.get(t) or ['실행 중 훅'])[0])); n += 1
print('  합계', n)

print('\n== (4) 우리 함수 머리와 같은 함수 안에 hid 변경이 있는 곳')
fn = {}
for s, e, what in allhid:
    fn.setdefault(head_of(s) or -1, set()).add('%s %X' % (what, s))
n = 0
for v in sorted(heads | ours_live):
    if v in fn:
        print('  %X %s  %s' % (v, '(실행 중)' if v in ours_live else '(소스만)', (addr.get(v) or ['?'])[0]))
        for w in sorted(fn[v]):
            print('       ' + w)
        n += 1
print('  합계', n)
