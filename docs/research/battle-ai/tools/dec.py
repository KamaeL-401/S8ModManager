"""게임 본체의 함수(RVA)를 Ghidra 로 디컴파일해 c/<rva>.c 로 남긴다. 사용: python dec.py 1D8E700 1491B10 ..."""
import os, subprocess, sys
from r8 import *
from heads import is_head

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.join(HERE, 'ghidra', 'proj')
OUT = os.path.join(HERE, 'c')
GH = r'C:\Users\lance\Downloads\ghidra_12.1.4_PUBLIC\support\analyzeHeadless.bat'
os.makedirs(OUT, exist_ok=True)
os.makedirs(PROJ, exist_ok=True)
rows = []
for a in sys.argv[1:]:
    rva = int(a, 16)
    f = func_of(rva)
    if not f:
        # pdata 가 없는 잎 함수: ret/jmp 까지 최대 0x200
        end = rva + 0x200
        for i in dis(rva, rva + 0x200):
            if i.mnemonic in ('ret', 'jmp', 'int3'):
                end = i.address - base + i.size
                break
        f = (rva, end)
    else:
        # 이어 붙은 조각까지: 다음 함수 머리 앞에서 끝난 마지막 조각의 끝
        i = bisect.bisect_right(starts, f[0])
        end = f[1]
        while i < len(starts) and not is_head(starts[i]) and starts[i] - end < 0x40:
            end = funcs[i][1]
            i += 1
        f = (f[0], end)
    name = '%X' % f[0]
    if os.path.exists(os.path.join(OUT, name + '.c')):
        continue
    rows.append('%X\t%X\t%s' % (base + f[0], base + f[1], name))
if not rows:
    sys.exit(0)
lst = os.path.join(HERE, 'ghidra', 'list.tsv')
open(lst, 'w').write('\n'.join(rows) + '\n')
first = not os.path.exists(os.path.join(PROJ, 's8.gpr'))
cmd = [GH, PROJ, 's8']
cmd += ['-import', EXE, '-noanalysis'] if first else ['-process', os.path.basename(EXE), '-noanalysis']
cmd += ['-scriptPath', os.path.join(HERE, 'ghidra'), '-postScript', 'DecompRanges.java', lst, OUT]
r = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
log = r.stdout + r.stderr
open(os.path.join(HERE, 'ghidra', 'last.log'), 'w', encoding='utf-8').write(log)
print('\n'.join(l for l in log.splitlines() if 'DONE ' in l or 'FAIL ' in l or 'ERROR' in l)[:3000])
