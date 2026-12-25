"""Run the stock outing accept/cancel branches up to the location write.
UI calls and record validity are fixtures. Does not run or edit a save.
"""
import hashlib, sys, struct
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_RAX, UC_X86_REG_RSP, UC_X86_REG_RBX, UC_X86_REG_RIP

image=sys.argv[1]
assert hashlib.sha256(open(image,
    'rb').read()).hexdigest()=='0ce6b3cd5b0a7ed303ed449e7190b7833c7f38f89d9c0a824339f3f4c9b4e42b'
code=pefile.PE(image,fast_load=True).get_memory_mapped_image()
assert code[0x182719f:0x18271af]==bytes.fromhex("e86cf57efe85c07517c7435005000000")
assert code[0x18271cc:0x18271d7]==bytes.fromhex("488b5318488b8230010000")
u=Uc(UC_ARCH_X86,UC_MODE_64)
u.mem_map(0,0x5000000)
u.mem_write(0,code)
world=0x5000000
u.mem_map(world,0x300000)
task,player,home,away,dest,vt=range(0x5210000,0x5216000,0x1000)


def put(p,v):u.mem_write(p,struct.pack('<Q',v))


def get(p):return struct.unpack('<Q',u.mem_read(p,8))[0]


for p,v in [(0x2e98bc8,world),(world+0xe0,player),(task+0x40,player),(task+0x48,dest),
            (player+0x20,home),(player,vt),(dest,vt),(dest+8,18),(vt+0x48,vt+0x80)]:
    put(p,v)

u.mem_write(vt+0x80,bytes.fromhex("b801000000c3"))


def stop(u,addr,size,_):
    if addr in (0x18271af,0x181b133):u.emu_stop()
    if addr==0x181b09c:u.reg_write(UC_X86_REG_RIP,0x181b0f5) # skip scene setup


u.hook_add(UC_HOOK_CODE,stop)
for origin in [13,14,15,19,32,57]:
    for remote in (False,True):
        for accepted in (False,True):
            put(home+8,origin if not remote else 1)
            put(away+8,origin)
            start=away if remote else 0
            put(world+0xf0,start)
            put(task+0x50,0)
            for reg,value in [(UC_X86_REG_RSP,0x52ff000),(UC_X86_REG_RAX,int(accepted)),(UC_X86_REG_RBX,task)]:
                u.reg_write(reg,value)
            u.emu_start(0x18271a4,0,count=150)
            assert get(world+0xf0)==(dest if accepted else start)
            assert get(player+0x20)==home and get(task+0x50)==(0 if accepted else 5)

print("24 original branch/location checks passed (UI and validity mocked)")

