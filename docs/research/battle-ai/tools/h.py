"""hid.dll 조사 도구: 구획, 함수 범위, 역어셈블, 글자열 참조."""
import bisect, io, re, struct, sys
import capstone, pefile

HID = r'C:\Users\lance\AppData\Local\Temp\claude\70b31ea8da4e8ce2\409b195d-e6f0-4bd5-b5e5-7d5ea8097cae\scratchpad\hid\hid.dll'
pe = pefile.PE(HID, fast_load=True)
pe.parse_data_directories(directories=[3])
img = pe.get_memory_mapped_image()
base = pe.OPTIONAL_HEADER.ImageBase
funcs = sorted((e.struct.BeginAddress, e.struct.EndAddress) for e in pe.DIRECTORY_ENTRY_EXCEPTION)
starts = [f[0] for f in funcs]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
text = [s for s in pe.sections if s.Name.startswith(b'.text')][0]
T0 = text.VirtualAddress
TB = img[T0:T0 + text.Misc_VirtualSize]


def func_of(rva):
    i = bisect.bisect_right(starts, rva) - 1
    return funcs[i] if i >= 0 and funcs[i][0] <= rva < funcs[i][1] else None


def dis(a, b):
    return list(md.disasm(img[a:b], base + a))


def cstr(rva, limit=200):
    raw = img[rva:rva + limit]
    end = raw.find(b'\0')
    raw = raw[:end if end >= 0 else limit]
    try:
        return raw.decode('utf-8')
    except UnicodeDecodeError:
        return None


def wstr(rva, limit=200):
    raw = img[rva:rva + limit * 2]
    out = []
    for k in range(0, len(raw) - 1, 2):
        c = struct.unpack_from('<H', raw, k)[0]
        if not c:
            break
        out.append(chr(c))
    return ''.join(out)


def lea_refs(target):
    """.text 안에서 target(rva)을 rip 상대로 가리키는 명령의 rva들."""
    out = []
    for m in re.finditer(rb'[\x48\x4c][\x8d\x8b\x89\x39\x3b].', TB, re.S):
        p = m.start()
        modrm = TB[p + 2]
        if modrm & 0xC7 != 0x05:
            continue
        d = struct.unpack_from('<i', TB, p + 3)[0]
        if T0 + p + 7 + d == target:
            out.append(T0 + p)
    return out


def any_refs(target):
    """rip 상대 disp32 가 target 을 가리키는 모든 자리(명령 길이 4~11 가정)."""
    out = []
    for p in range(len(TB) - 4):
        d = struct.unpack_from('<i', TB, p)[0]
        for tail in (0, 1, 2, 4):
            if T0 + p + 4 + tail + d == target:
                out.append((T0 + p, tail))
    return out


def callers(target):
    out = []
    for m in re.finditer(b'\xe8', TB):
        p = m.start()
        if p + 5 > len(TB):
            break
        d = struct.unpack_from('<i', TB, p + 1)[0]
        if T0 + p + 5 + d == target:
            out.append(T0 + p)
    return out


def show(rva, n=None, out=sys.stdout):
    f = func_of(rva)
    a, b = f if f else (rva, rva + 0x200)
    for i in dis(a, b if n is None else a + n):
        note = ''
        m = re.search(r'rip ([+-]) (0x[0-9a-f]+)\]', i.op_str)
        if m:
            t = i.address + i.size + (int(m.group(2), 16) if m.group(1) == '+' else -int(m.group(2), 16)) - base
            s = cstr(t) if 0 <= t < len(img) else None
            note = '  ; %x' % t + (' "%s"' % s[:60] if s and len(s) > 3 and s.isprintable() else '')
        print('%x %s %s%s' % (i.address - base, i.mnemonic, i.op_str, note), file=out)


def find_str(text_bytes):
    return [m.start() for m in re.finditer(re.escape(text_bytes), img)]
