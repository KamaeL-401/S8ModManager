import sys,pefile,capstone,bisect,pickle,os
EXE=r"C:\Users\lance\Documents\SAN8RPK-analysis-20261104\SAN8RPK.exe.unpacked.exe"
pe=pefile.PE(EXE,fast_load=True); pe.parse_data_directories(directories=[3])
img=pe.get_memory_mapped_image(); base=pe.OPTIONAL_HEADER.ImageBase
funcs=sorted((e.struct.BeginAddress,e.struct.EndAddress) for e in pe.DIRECTORY_ENTRY_EXCEPTION)
starts=[f[0] for f in funcs]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=False
def func_of(rva):
    i=bisect.bisect_right(starts,rva)-1
    return funcs[i] if i>=0 and funcs[i][0]<=rva<funcs[i][1] else None
def dis(a,b):
    return list(md.disasm(img[a:b],base+a))
import re as _re, struct
text=[s for s in pe.sections if s.Name.startswith(b'.text')][0]
T0=text.VirtualAddress; TB=img[T0:T0+text.Misc_VirtualSize]
def callers(target):
    out=[]
    for m in _re.finditer(b'\xe8',TB):
        p=m.start()
        if p+5>len(TB): break
        d=struct.unpack_from('<i',TB,p+1)[0]
        if T0+p+5+d==target: out.append(T0+p)
    return out
def show(rva,n=None):
    f=func_of(rva); a,b=f if f else (rva,rva+0x200)
    for i in dis(a,b if n is None else a+n): print(hex(i.address-base),i.mnemonic,i.op_str)
def vtable_of(name):
    s=bytes(img); i=s.find(('.?AV'+name+'@@').encode())
    td=i-0x10
    out=[]
    for m in _re.finditer(struct.pack('<I',td),s):
        col=m.start()-0xc
        if struct.unpack_from('<I',s,col)[0]==1:  # signature 1 for x64
            colva=base+col
            for n in _re.finditer(struct.pack('<Q',colva),s):
                out.append(n.start()+8)
    return out
def vfuncs(vt,n=16):
    return [struct.unpack_from('<Q',img,vt+8*k)[0]-base for k in range(n)]
