"""패치 자리 하나를 보여 준다: 원본 역어셈블 창 + (실행 중 바뀌어 있으면) 끼워 넣은 코드.
사용: python site.py <rva> [앞 바이트 수] [뒤 바이트 수]   (실행 중인 게임은 읽기만 한다)"""
import pickle, struct, sys
import capstone
from r8 import *
from heads import head_of
import live

d = pickle.load(open('diff.pkl', 'rb'))
lbase = d['base']
mods = d['mods']
runs = d['runs']
md2 = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)


def where(a):
    for b, s, n in mods:
        if b <= a < b + s:
            return n.split('\\')[-1] + '+%X' % (a - b)
    return '%X' % a


def show_orig(rva, before, after):
    h = head_of(rva) or rva
    start = max(h, rva - before)
    # 명령 경계를 맞추려고 함수 머리부터 흘려 읽는다
    ins = [i for i in dis(h, rva + after) if i.address - base >= start] if rva - h < 0x4000 else dis(rva, rva + after)
    for i in ins:
        mark = '>>' if i.address - base == rva else '  '
        print('%s %X  %-8s %s' % (mark, i.address - base, i.mnemonic, i.op_str))


def show_cave(addr, limit=0x180):
    data = live.rd(addr, limit) or b''
    n = 0
    for i in md2.disasm(data, addr):
        note = ''
        ops = i.op_str
        if i.mnemonic in ('jmp', 'call', 'je', 'jne', 'ja', 'jb', 'jae', 'jbe', 'jl', 'jg', 'jle', 'jge') and ops.startswith('0x'):
            note = '   ; ' + where(int(ops, 16))
        if 'rip' in ops and i.mnemonic in ('jmp', 'call', 'mov', 'lea', 'cmp'):
            import re
            m = re.search(r'rip ([+-]) (0x[0-9a-f]+)\]', ops)
            if m:
                t = i.address + i.size + (int(m.group(2), 16) if m.group(1) == '+' else -int(m.group(2), 16))
                if i.mnemonic in ('jmp', 'call') or 'qword' in ops:
                    note = '   ; [%X] = %s' % (t, where(live.q(t)))
        if i.mnemonic == 'movabs':
            v = int(ops.split(',')[1].strip(), 16)
            note = '   ; ' + where(v)
        print('   %X  %-8s %s%s' % (i.address, i.mnemonic, ops, note))
        n += 1
        if i.mnemonic in ('ret', 'int3') or (i.mnemonic == 'jmp' and (n > 2 or not ops.startswith('0x'))) or n > 70:
            break


rva = int(sys.argv[1], 16)
before = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x20
after = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x30
print('=== 자리 %X (함수 %X)' % (rva, head_of(rva) or 0))
print('--- 원본')
show_orig(rva, before, after)
for s, e, disk, lv, target, own in runs:
    if s < rva + 16 and e > rva - 1 and 'XINPUT' not in own:
        print('--- 실행 중 변경 %X-%X: %s -> %s  %s' % (s, e, disk, lv, own))
        if not target:
            for back in (1, 2):
                b = live.rd(lbase + s - back, 8) or b''
                if b[:1] and b[0] in (0xE8, 0xE9) and back == 1:
                    target = lbase + s - 1 + 5 + struct.unpack_from('<i', b, 1)[0]
                    own = where(target)
                    print('    (호출 대상만 바뀜) -> %s' % own)
        if target and 'SAN8RPK' not in own:
            print('--- 끼워 넣은 코드 @%X' % target)
            show_cave(target)
