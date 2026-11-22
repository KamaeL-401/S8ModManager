"""실행 중 .text 와 디스크의 언팩 사본을 비교해, 바뀐 자리와 그 점프 대상의 주인을 적는다."""
import pickle, struct, sys
import pefile
from live import *

EXE = r'C:\Users\lance\Documents\SAN8RPK-analysis-20261104\SAN8RPK.exe.unpacked.exe'
pe = pefile.PE(EXE, fast_load=True)
pe.parse_data_directories(directories=[5])
img = pe.get_memory_mapped_image()
pbase = pe.OPTIONAL_HEADER.ImageBase
mods = modules()
base = mods[0][0]
print('pid', pid, 'base', hex(base), 'preferred', hex(pbase))
relocs = set()
for blk in getattr(pe, 'DIRECTORY_ENTRY_BASERELOC', []):
    for e in blk.entries:
        if e.type == 10:
            relocs.update(range(e.rva, e.rva + 8))


def owner(a):
    for b, s, n in mods:
        if b <= a < b + s:
            return n.split('\\')[-1] + '+%X' % (a - b)
    r = region(a)
    return 'private(alloc %X, prot %X)' % (r[0], r[3]) if r else '?'


runs = []
for sec in pe.sections:
    if not (sec.Characteristics & 0x20000000):
        continue
    a, n = sec.VirtualAddress, sec.Misc_VirtualSize
    live = rdbig(base + a, n)
    disk = img[a:a + n]
    cur = None
    for i in range(n):
        if live[i] != disk[i] and (a + i) not in relocs:
            if cur and a + i - cur[1] <= 8:
                cur[1] = a + i + 1
            else:
                cur = [a + i, a + i + 1]
                runs.append(cur)
    open('live_%s.bin' % sec.Name.strip(b'\0').decode().strip('.'), 'wb').write(live)
    print(sec.Name, hex(a), hex(n), 'runs so far', len(runs))

out = []
for s, e in runs:
    live = rd(base + s, e - s + 16)
    disk = img[s:e]
    target = None
    b = live
    if b[0] == 0xE9 or b[0] == 0xE8:
        target = base + s + 5 + struct.unpack_from('<i', b, 1)[0]
    elif b[:2] == b'\xff\x25':
        target = q(base + s + 6 + struct.unpack_from('<i', b, 2)[0])
    elif b[:2] == b'\x48\xb8' and b[10:12] == b'\xff\xe0':
        target = struct.unpack_from('<Q', b, 2)[0]
    own = owner(target) if target else ''
    # 점프가 다시 점프(썽크)면 한 번 더 따라간다
    hop = ''
    if target:
        t = rd(target, 16) or b''
        if t[:2] == b'\xff\x25':
            t2 = q(target + 6 + struct.unpack_from('<i', t, 2)[0])
            hop = ' -> ' + owner(t2)
        elif t[:2] == b'\x48\xb8' and t[10:12] == b'\xff\xe0':
            hop = ' -> ' + owner(struct.unpack_from('<Q', t, 2)[0])
        elif t[:1] == b'\xe9':
            hop = ' -> ' + owner(target + 5 + struct.unpack_from('<i', t, 1)[0])
    out.append((s, e, disk.hex(), live[:e - s].hex(), target, own + hop))
    print('%X-%X len %d disk %s live %s %s %s' % (s, e, e - s, disk.hex()[:40], live[:e - s].hex()[:40],
                                                '-> %X' % target if target else '', own + hop))
pickle.dump({'base': base, 'mods': mods, 'runs': out}, open('diff.pkl', 'wb'))
