"""바뀐 자리(RVA)가 hid.dll 어디에서 상수로 쓰이는지 찾아, 그 함수가 쓰는 기록 글로 기능을 추정한다."""
import io, pickle, re, struct
from h import *

d = pickle.load(open('diff.pkl', 'rb'))
image = bytes(img)
out = io.open('site_map.txt', 'w', encoding='utf-8')


def func_strings(f):
    seen = []
    for i in dis(f[0], f[1]):
        m = re.search(r'rip ([+-]) (0x[0-9a-f]+)\]', i.op_str)
        if not m:
            continue
        t = i.address + i.size + (int(m.group(2), 16) if m.group(1) == '+' else -int(m.group(2), 16)) - base
        if 0x235000 <= t < 0x594000:
            s = cstr(t)
            if s and len(s) > 5 and any(ord(c) > 0x7f for c in s) or (s and s.startswith('[')):
                if s not in seen:
                    seen.append(s)
    return seen


cache = {}
for s, e, disk, live, target, own in d['runs']:
    if 'XINPUT1_4' in own:
        continue
    hits = []
    for cand in {s, s - 1, s - 2, s - 3, s - 4}:
        pat = struct.pack('<I', cand)
        for m in re.finditer(re.escape(pat), image):
            p = m.start()
            f = func_of(p)
            if f:
                hits.append((cand, p, f))
            elif p >= 0x235000:
                hits.append((cand, p, None))
    line = '%X len %d disk %s live %s | %s' % (s, e - s, disk[:32], live[:32], own)
    out.write(line + '\n')
    done = set()
    for cand, p, f in hits[:12]:
        if f:
            if f in done:
                continue
            done.add(f)
            if f not in cache:
                cache[f] = func_strings(f) if f[1] - f[0] < 0x6000 else ['(큰 함수)']
            out.write('    imm %X @hid+%X fn %X-%X : %s\n' % (cand, p, f[0], f[1], ' / '.join(x[:70] for x in cache[f][:4])))
        else:
            out.write('    data %X @hid+%X\n' % (cand, p))
    if not hits:
        out.write('    (hid.dll 안에 상수 없음)\n')
out.close()
