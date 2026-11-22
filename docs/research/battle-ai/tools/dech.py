"""hid.dll 의 함수(RVA)를 Ghidra 로 디컴파일해 ch/<rva>.c 로 남긴다. 사용: python dech.py 193910 ..."""
import os, subprocess, sys
from h import *

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.join(HERE, 'ghidra', 'projh')
OUT = os.path.join(HERE, 'ch')
GH = r'C:\Users\lance\Downloads\ghidra_12.1.4_PUBLIC\support\analyzeHeadless.bat'
os.makedirs(OUT, exist_ok=True)
os.makedirs(PROJ, exist_ok=True)
unwind = {e.struct.BeginAddress: e.struct.UnwindData for e in pe.DIRECTORY_ENTRY_EXCEPTION}


def is_head(rva):
    return rva in unwind and not ((img[unwind[rva]] >> 3) & 4)


rows = []
for a in sys.argv[1:]:
    rva = int(a, 16)
    f = func_of(rva)
    if not f:
        continue
    a0 = f[0]
    while not is_head(a0):
        a0 = starts[bisect.bisect_left(starts, a0) - 1]
    i = bisect.bisect_right(starts, a0)
    end = funcs[i - 1][1]
    while i < len(starts) and not is_head(starts[i]) and starts[i] - end < 0x40:
        end = funcs[i][1]
        i += 1
    name = '%X' % a0
    if os.path.exists(os.path.join(OUT, name + '.c')):
        continue
    rows.append('%X\t%X\t%s' % (base + a0, base + end, name))
if not rows:
    sys.exit(0)
lst = os.path.join(HERE, 'ghidra', 'listh.tsv')
open(lst, 'w').write('\n'.join(dict.fromkeys(rows)) + '\n')
first = not os.path.exists(os.path.join(PROJ, 'hid.gpr'))
cmd = [GH, PROJ, 'hid']
cmd += ['-import', HID, '-noanalysis'] if first else ['-process', 'hid.dll', '-noanalysis']
cmd += ['-scriptPath', os.path.join(HERE, 'ghidra'), '-postScript', 'DecompRanges.java', lst, OUT]
r = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
log = r.stdout + r.stderr
open(os.path.join(HERE, 'ghidra', 'lasth.log'), 'w', encoding='utf-8').write(log)
print('\n'.join(l for l in log.splitlines() if 'DONE ' in l or 'FAIL ' in l)[:2000])
