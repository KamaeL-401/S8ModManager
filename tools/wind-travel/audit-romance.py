"""Read-only checks for Wind65. Pass the PK game directory and matching decoded PK image.
Requires pefile and unicorn. No process, installed game or save is modified.
"""
import hashlib
import json
from pathlib import Path
import struct
import sys
import zlib

import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_64
from unicorn.x86_const import (UC_X86_REG_RSP, UC_X86_REG_RCX, UC_X86_REG_RDX,
                              UC_X86_REG_R8, UC_X86_REG_RIP)

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root/'docs/research/engi_20261128'))
from scene_commands import scene_commands, load_members
from extract_catalog import u16, u32

ids = set(range(4034,4040))


def handoff(image):
    # Real opcode 940 handler and ID resolver, synthetic world/validity checks.
    # Stop BEFORE relationship mutation. Addresses are RVAs of the tested build.
    code = pefile.PE(str(image), fast_load=True).get_memory_mapped_image()
    entry, stop = 0x1bb3650, 0x17926b0

    def target(site):
        assert code[site] == 0xe8
        return site+5+struct.unpack_from('<i',code,site+1)[0]

    assert target(0x1b9b39c)==entry and target(0x1bb3a1d)==stop
    u = Uc(UC_ARCH_X86,UC_MODE_64)
    u.mem_map(0x1000,0x3000000)
    for lo,hi in [(0x1b45c10,0x1b46150),(entry,0x1bb3a40)]:
        u.mem_write(lo,code[lo:hi])
    world=0x5000000
    u.mem_map(world,0x300000)
    pc,npc,vt,cmd,stack,done = (world+k for k in (4096,8192,12288,16384,65536,70000))

    def ptr(a,n): u.mem_write(a,struct.pack('<Q',n))

    def ret(a,n): u.mem_write(a,b'\xb8'+struct.pack('<I',n)+b'\xc3')

    ptr(0x2e98bc8,world)
    ptr(0x2e9c960,world)
    ptr(world+0xe0,pc)
    ptr(pc,vt)
    ptr(npc,vt)
    ptr(vt+0x48,vt+0x80)
    ret(vt+0x80,1)
    for site in [0x16e5fd0,0x16ec880,0x1c67f90]:ret(site,0)
    ret(0xf740,world)

    for i in [4022,4028,4030,*sorted(ids)]:
        slot=world+0x21bdf0+i*8
        for present in [False,True]:
            ptr(slot,npc if present else 0)
            u.mem_write(npc+0x30,bytes([int(i not in (4028,4037,4038,4039))]))
            u.mem_write(cmd,struct.pack('<4I',940,i,2,0))
            ptr(stack,done)
            u.reg_write(UC_X86_REG_RSP,stack)
            u.reg_write(UC_X86_REG_RCX,cmd)
            u.emu_start(entry,stop if present else done,count=2000)
            assert u.reg_read(UC_X86_REG_RIP)==(stop if present else done)
            if present:
                assert [u.reg_read(r) for r in (UC_X86_REG_RCX,UC_X86_REG_RDX,UC_X86_REG_R8)]==[npc,pc,2]

    from unicorn.x86_const import (UC_X86_REG_RAX, UC_X86_REG_RBX,
                                   UC_X86_REG_RBP, UC_X86_REG_RSI)

    # Condition 300, after officer ID resolution and before text formatting.
    # The validity method and affiliation are synthetic. Rank is a separate gate.
    assert target(0x65ca50)==0x1b73d20
    lo,hi=0x1b73d85,0x1b73e34
    u.mem_write(lo,code[lo:hi])
    ptr(world+0x21bdf0+8,pc)
    u.mem_write(cmd,struct.pack('<5I',300,0,1,3,3000))
    results={}

    for n in (2999,3000,3001,None):
        ptr(pc+0x18,npc if n is not None else 0)
        ptr(npc+0x284,n or 0)
        ptr(stack+0x3a4,0)

        for r,v in [(UC_X86_REG_RAX,1),(UC_X86_REG_RBX,0),(UC_X86_REG_RBP,stack),
                    (UC_X86_REG_RSI,cmd),(UC_X86_REG_RSP,stack)]:
            u.reg_write(r,v)

        u.emu_start(lo,hi,count=200)
        assert u.reg_read(UC_X86_REG_RIP)==hi
        result=u32(u.mem_read(stack+0x3a4,4),0)
        assert result==int(n is not None and n>=3000)
        results[str(n) if n is not None else 'missing_group']=result

    return {"valid_target_handoffs":9,"missing_target_skips":9,"mutation_tested":False,
            "condition_300_ge_3000":results}


def check(game,image):
    fixed=game/'0010_PK/fixdata.bin'
    scene=game/'RES_PK/res_0004.bin'

    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()

    output={'sha256':{f.name:sha(f) for f in (fixed,scene,image,game/'SAN8RPK.exe')}}
    b=zlib.decompress(fixed.read_bytes()[20:])
    table={u16(b,p):b[p:p+65] for p in range(8,8+65*u32(b,4),65)}
    assert len({table[k][2:23]+table[k][25:] for k in ids})==1

    for i in ids:
        a=table[i]
        assert not any(a[2:10]) and u16(a,15)==190 and a[18:23]==bytes([50])*5

    output['fixed_rows']=len(table)
    paths=list((game/'0010_PK').glob('scenario*.bin'))
    assert paths

    for f in paths:
        v=zlib.decompress(f.read_bytes()[10220:])
        p=0
        for t,w in enumerate((41,10,8,6,7,22,32,8,17,32,7)):
            n=u32(v,p+4)
            p+=8
            assert p+n*w<=len(v)
            for off in {2:[0,2],4:[2],7:[4,6],8:[0],10:[4]}.get(t,[]):
                assert not any(u16(v,k) in ids for k in range(p+off,p+n*w+off,w))
            p+=n*w

    output['pk_scenarios']=len(paths)
    result={}
    commands=0

    for ar,sc,bl,j,word,op,args,note,tail in scene_commands(load_members(scene)):
        commands+=1
        assert not ids.intersection(args)
        if op==940 and list(args[1:])==[2,0] and 4021<=args[0]<=4030:
            result[args[0]]=[ar,sc,bl]

    assert len(result)==10
    output.update(commands=commands,original_routes=result,emulation=handoff(image))
    return output


if __name__=='__main__':
    print(json.dumps(check(*map(Path,sys.argv[1:])),indent=2))
