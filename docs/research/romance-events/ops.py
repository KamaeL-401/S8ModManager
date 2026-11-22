from r8 import *
import re, json
res={}
for name,tab,n in (('cond',0x209e6c0,0xe6),('poss',0x209edf0,0x5b)):
    out=[]
    for k in range(n):
        r=struct.unpack_from('<Q',img,tab+8*k)[0]-base
        f=func_of(r); a,b=f if f else (r,r+0x260)
        op=None; calls=[]; adv=set()
        for i in dis(a,b):
            if i.mnemonic=='cmp' and op is None:
                m=re.match(r'dword ptr \[rcx\], (0x[0-9a-f]+|\d+)$',i.op_str)
                if m: op=int(m.group(1),0)
            if i.mnemonic=='call' and i.op_str.startswith('0x'): calls.append(int(i.op_str,16)-base)
            m=re.match(r'rax, \[r\w+ \+ (0x[0-9a-f]+|\d+)\]$',i.op_str)
            if i.mnemonic=='lea' and m: adv.add(int(m.group(1),0))
            if not f and i.mnemonic=='ret': break
        out.append((op,sorted(adv),calls[:4],r))
    res[name]=out
    print(name)
    for o in out: print(' op %s len %s impl %s @%X'%(o[0],o[1],' '.join('%X'%c for c in o[2]),o[3]))
json.dump(res,open(sys.argv[1],'w'))
