"""기록 꼬리표를 쓰는 hid.dll 함수마다, 그 안의 게임 주소 상수(RVA 후보)를 모은다."""
import io, re, struct, sys
from h import *

tags = sys.argv[1:]
strings = {}
for line in io.open('hid_strings.txt', encoding='utf-8'):
    off, kind, text = line.rstrip('\n').split(' ', 2)
    if kind == 'U' and any(text.startswith('[' + t + ']') for t in tags):
        strings[int(off, 16)] = text

# .text 의 모든 rip 상대 lea 대상 -> 함수
by_func = {}
for f in funcs:
    if f[0] < T0 or f[1] > T0 + len(TB):
        continue
    blob = img[f[0]:f[1]]
    for m in re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]', blob):
        p = f[0] + m.start()
        t = p + 7 + struct.unpack_from('<i', img, p + 3)[0]
        if t in strings:
            by_func.setdefault(f, []).append(t)

for f, refs in sorted(by_func.items()):
    print('== fn %X-%X' % f)
    for t in dict.fromkeys(refs):
        print('   "%s"' % strings[t][:110])
    consts = []
    for i in dis(f[0], f[1]):
        for m in re.finditer(r'0x([0-9a-f]{5,7})\b', i.op_str):
            v = int(m.group(1), 16)
            if 0x10000 <= v < 0x3600000 and 'rip' not in i.op_str:
                consts.append('%X@%X(%s)' % (v, i.address - base, i.mnemonic))
    print('   consts:', ' '.join(dict.fromkeys(consts)))
