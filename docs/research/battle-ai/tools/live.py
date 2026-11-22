"""실행 중인 SAN8RPK.exe 를 읽기만 한다(ReadProcessMemory). 쓰기·중단은 없다."""
import ctypes as C, ctypes.wintypes as W, subprocess

k = C.WinDLL('kernel32', use_last_error=True)
ps = C.WinDLL('psapi')
pid = int(subprocess.check_output('tasklist /FI "IMAGENAME eq SAN8RPK.exe" /FO CSV /NH', text=True).split(',')[1].strip('"'))
h = k.OpenProcess(0x0410, False, pid)
assert h, C.get_last_error()
k.ReadProcessMemory.argtypes = [W.HANDLE, C.c_void_p, C.c_void_p, C.c_size_t, C.POINTER(C.c_size_t)]


def rd(a, n):
    b = C.create_string_buffer(n)
    r = C.c_size_t()
    ok = k.ReadProcessMemory(h, C.c_void_p(a), b, n, C.byref(r))
    return b.raw[:r.value] if ok else None


def rdbig(a, n, step=0x10000):
    out = bytearray()
    for o in range(0, n, step):
        part = rd(a + o, min(step, n - o))
        out += part if part else b'\0' * min(step, n - o)
    return bytes(out)


def q(a):
    d = rd(a, 8)
    return int.from_bytes(d, 'little') if d else 0


class MODULEINFO(C.Structure):
    _fields_ = [('base', C.c_void_p), ('size', W.DWORD), ('entry', C.c_void_p)]


def modules():
    arr = (C.c_void_p * 2048)()
    need = W.DWORD()
    ps.EnumProcessModulesEx(h, arr, C.sizeof(arr), C.byref(need), 3)
    out = []
    ps.GetModuleFileNameExW.argtypes = [W.HANDLE, C.c_void_p, C.c_wchar_p, W.DWORD]
    ps.GetModuleInformation.argtypes = [W.HANDLE, C.c_void_p, C.POINTER(MODULEINFO), W.DWORD]
    for i in range(need.value // 8):
        name = C.create_unicode_buffer(520)
        ps.GetModuleFileNameExW(h, arr[i], name, 520)
        info = MODULEINFO()
        ps.GetModuleInformation(h, arr[i], C.byref(info), C.sizeof(info))
        out.append((arr[i], info.size, name.value))
    return out


class MBI(C.Structure):
    _fields_ = [('BaseAddress', C.c_void_p), ('AllocationBase', C.c_void_p), ('AllocationProtect', W.DWORD),
                ('PartitionId', W.WORD), ('RegionSize', C.c_size_t), ('State', W.DWORD), ('Protect', W.DWORD),
                ('Type', W.DWORD)]


k.VirtualQueryEx.argtypes = [W.HANDLE, C.c_void_p, C.POINTER(MBI), C.c_size_t]


def region(a):
    m = MBI()
    if not k.VirtualQueryEx(h, C.c_void_p(a), C.byref(m), C.sizeof(m)):
        return None
    return m.AllocationBase or 0, m.BaseAddress or 0, m.RegionSize, m.Protect, m.Type
