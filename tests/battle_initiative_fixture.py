"""MSVC x64 developer prompt. Test the production arithmetic and the
emitted PK instructions without attaching to a game. Requires unicorn."""
import re
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UC_HOOK_CODE
from unicorn.x86_const import (UC_X86_REG_R14, UC_X86_REG_RSP, UC_X86_REG_RDI,
                              UC_X86_REG_RCX, UC_X86_REG_EDX, UC_X86_REG_EAX,
                              UC_X86_REG_R8D, UC_X86_REG_RBX)

src = (Path(__file__).resolve().parents[1] / "src/scripting/battle_stat_services.inl").read_text(encoding="utf8")
vals = (0, 1, 100, 254, 255, 256, 257, 511, 512, 999, 1200, 65535)


def helper():
    # Exercise both live load modes plus unknown bytes with the actual C++ callback.
    code = """
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cassert>
std::uintptr_t native_ui_module;
""" + src[src.index("constexpr std::uint8_t initiative_byte_load"):src.index("int adjust_battle_initiative(")]
    code += """
int main(){
  unsigned char load[5]{};
  native_ui_module=reinterpret_cast<std::uintptr_t>(load)-0x1E20648;
  int full,x;
  while(std::scanf("%d%d",&full,&x)==2) {
    if(full==2) std::memset(load,0,sizeof(load));
    else std::memcpy(load,full?initiative_full_load:initiative_byte_load,5);
    const int result=initiative_partial(load,23,x);
    assert(initiative_sample.actor==load && initiative_sample.leadership==x);
    assert(result==(full?23:23+x-x%256));
    std::printf("%d\\n",result);
  }
}
"""
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        (folder/"callback.cpp").write_text(code,encoding="utf8")
        subprocess.run(["cl","/nologo","/utf-8","/std:c++latest","/O2","callback.cpp"],cwd=temp,check=True)
        cases = [(full,x) for full in range(3) for x in vals]
        out = subprocess.check_output([str(folder/"callback.exe")],cwd=temp,text=True,
                                      input="".join(f"{full} {x}\n" for full,x in cases))

        return dict(zip(cases,map(int,out.split()),strict=True))


def code_bytes(name):
    data = src.split("std::uint8_t " + name + "[]{",1)[1].split("};",1)[0]
    return bytes(int(x.strip(),0) for x in re.sub(r"//.*","",data).split(",") if x.strip())


def emulate(full,leadership,partial):
    cpu = Uc(UC_ARCH_X86,UC_MODE_64)
    cpu.mem_map(0x10000,0x20000)
    capture,combine = bytearray(code_bytes("capture")),bytearray(code_bytes("combine"))

    # Dummy vcall and return addresses, replacing only the embedded pointers.
    capture[-8:] = struct.pack("<Q",0x11000)
    combine[-8:] = struct.pack("<Q",0x13000)
    struct.pack_into("<Q",combine,len(code_bytes("original_sum"))+6,0x14000)
    assert combine[:15]==code_bytes("original_sum")
    assert capture[4:13]==code_bytes("original_save")
    cpu.mem_write(0x10000,bytes(capture))
    cpu.mem_write(0x12000,bytes(combine))
    cpu.mem_write(0x13000,code_bytes("initiative_full_load" if full else "initiative_byte_load")+b"\x03\xd0")
    cpu.mem_write(0x14000,b"\xc3")
    cpu.mem_write(0x15000,b"\xc3")
    cpu.mem_write(0x16000,struct.pack("<Q",0x17000))
    cpu.mem_write(0x170f8,struct.pack("<Q",0x15000))
    cpu.reg_write(UC_X86_REG_R14,0x19009)
    cpu.reg_write(UC_X86_REG_RSP,0x20000)
    cpu.reg_write(UC_X86_REG_RDI,0x16000)
    cpu.reg_write(UC_X86_REG_RCX,0x16000)
    cpu.reg_write(UC_X86_REG_EAX,leadership)
    cpu.mem_write(0x19008,bytes([leadership%256,29]))
    if full:
        cpu.mem_write(0x19000,struct.pack("<I",leadership))
    cpu.emu_start(0x10000,0x11000,count=12)
    assert cpu.reg_read(UC_X86_REG_RBX)==0x17000
    assert cpu.mem_read(0x19000,4)==struct.pack("<I",leadership)
    cpu.reg_write(UC_X86_REG_EAX,0xfffa)  # signed -6, plus 29

    def callback(emu,addr,size,data):
        assert emu.reg_read(UC_X86_REG_RSP)==0x1fff8
        assert emu.reg_read(UC_X86_REG_RCX)==0x16000
        assert emu.reg_read(UC_X86_REG_R8D)==leadership
        assert emu.reg_read(UC_X86_REG_EDX)==23
        emu.reg_write(UC_X86_REG_RCX,0)
        emu.reg_write(UC_X86_REG_EAX,partial)

    cpu.hook_add(UC_HOOK_CODE,callback,begin=0x14000,end=0x14000)
    cpu.emu_start(0x12000,0x13007,count=32)
    assert cpu.reg_read(UC_X86_REG_EDX)==23+leadership
    assert cpu.reg_read(UC_X86_REG_RSP)==0x20000 and cpu.reg_read(UC_X86_REG_RCX)==0x16000
    assert cpu.mem_read(0x19004,2)==b"\xfa\xff"


if __name__=="__main__":
    for (mode,x),value in helper().items():
        if mode!=2:
            emulate(mode,x,value)

    print("initiative arithmetic and x64 stubs OK")
