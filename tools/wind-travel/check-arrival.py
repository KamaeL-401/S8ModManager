"""이슈 56: 통합치트가 0x18271BF 에서 도착을 거절해도 3D 지도의 도착은 성사되어야 한다.
python check-arrival.py <언팩한 게임 파일> <check-arrival.exe>. 화면·기록 유효성은 대역이다."""
import struct, subprocess, sys
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_RBX, UC_X86_REG_RIP, UC_X86_REG_RSP, UC_X86_REG_RAX

stub = bytes.fromhex(subprocess.check_output([sys.argv[2]], text=True))
code = pefile.PE(sys.argv[1], fast_load=True).get_memory_mapped_image()
assert code[0x182719f:0x18271af] == bytes.fromhex("e86cf57efe85c07517c7435005000000")
assert code[0x18271bf:0x18271cc] == bytes.fromhex("488b5348488b4b40e8643effff")
STUB, FLAG, WORLD, TOP = 0x5200000, 0x5300000, 0x5000000, 0x52ff000
TASK, PLAYER, HOME, AWAY, DEST, VT = range(0x5210000, 0x5216000, 0x1000)


def run(arrived, remote, answer, cheat, fixed):
    """(도착 여부, 외출 단계, 확인창을 띄웠는지, 남은 표시, 스택)"""
    u = Uc(UC_ARCH_X86, UC_MODE_64)
    u.mem_map(0, 0x5000000)
    u.mem_write(0, code)
    u.mem_map(WORLD, 0x400000)
    put = lambda p, v: u.mem_write(p, struct.pack('<Q', v))
    get = lambda p: struct.unpack('<Q', u.mem_read(p, 8))[0]

    for p, v in [(0x2e98bc8, WORLD), (WORLD + 0xe0, PLAYER), (TASK + 0x40, PLAYER), (TASK + 0x48, DEST),
                 (PLAYER + 0x20, HOME), (PLAYER, VT), (DEST, VT), (DEST + 8, 18), (VT + 0x48, VT + 0x80),
                 (HOME + 8, 1), (AWAY + 8, 22), (WORLD + 0xf0, AWAY if remote else 0)]:
        put(p, v)

    u.mem_write(VT + 0x80, bytes.fromhex("b801000000c3"))
    u.mem_write(STUB, stub)
    u.mem_write(FLAG, bytes([arrived]))
    u.mem_write(0x182719f, b'\xe8' + struct.pack('<i', STUB - 0x18271a4))
    asked = []

    def step(u, at, size, _):
        if at == 0x16710 or (at == STUB and not fixed and arrived):  # 확인창, 또는 예전 처리(곧바로 예)
            if at == 0x16710: asked.append(1)
            sp = u.reg_read(UC_X86_REG_RSP)
            u.reg_write(UC_X86_REG_RAX, answer if at == 0x16710 else 1)
            u.reg_write(UC_X86_REG_RSP, sp + 8)
            u.reg_write(UC_X86_REG_RIP, get(sp))
        elif at == 0x18271bf and cheat:
            u.reg_write(UC_X86_REG_RIP, 0x18271a8)
        elif at == 0x181b09c:
            u.reg_write(UC_X86_REG_RIP, 0x181b0f5)  # 사건 장면은 건너뛴다
        elif at in (0x18271af, 0x181b133):
            u.emu_stop()

    u.hook_add(UC_HOOK_CODE, step)
    u.reg_write(UC_X86_REG_RSP, TOP)
    u.reg_write(UC_X86_REG_RBX, TASK)
    u.emu_start(0x182719f, 0, count=400)

    return get(WORLD + 0xf0) == DEST, struct.unpack('<i', u.mem_read(TASK + 0x50, 4))[0], bool(asked), u.mem_read(FLAG,
        1)[0]


checks = 0
for remote in (False, True):
    assert run(1, remote, 0, True, False)[:2] == (False, 5), "수정 전 결함이 재현되지 않음"
    for cheat in (False, True):
        assert run(1, remote, 0, cheat, True) == (True, 0, False, 0)
        # 지도를 거치지 않은 원작 확인창은 그대로다: 치트의 제한도 남는다.
        for answer in (0, 1):
            went = bool(answer) and not cheat
            assert run(0, remote, answer, cheat, True) == (went, 0 if went else 5, True, 0)
            checks += 1

        checks += 1

print(f"수정 전 거절 2건 재현, 수정 후 {checks}건 통과")
