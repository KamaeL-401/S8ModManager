import struct,zlib,sys,os
from collections import Counter

sys.stdout.reconfigure(encoding='utf-8')
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../../out/scheme-battle-test/game/')
SZ=[65,104,10,8,10,29,25,29,13,14,29,5,10,21,36,52,24,4,8,68,7,24,2,20,22,6,9,32,73,43,10,32,7,20,6,25,9,55,30,46,14,5,
    8,16,133,11,45,32,18,50,6,17,6,51,15,44,6]
I=lambda b,o:struct.unpack_from('<I',b,o)[0]
U=lambda b,o:struct.unpack_from('<H',b,o)[0]
s=open(R+'0010_PK/fixdata.bin','rb').read()
b=zlib.decompress(s[20:])
T={}
p=0

for i in range(1,58):
    c=I(b,p+4)
    T[i]=[b[p+8+k*SZ[i-1]:p+8+(k+1)*SZ[i-1]] for k in range(c)]
    p+=8+c*SZ[i-1]

m=open(R+'0001_PK_KR/data_msg.bin','rb').read()
tot,ch,n=struct.unpack_from('<III',m,4)
raw=b''
q=(16+4*n+2047)&~2047

for k in range(n):
    z=I(m,q)
    raw+=zlib.decompress(m[q+4:q+4+z])
    q=(q+4+z+127)&~127

pa=I(raw,4)
g=pa+I(raw,pa+4)
t=g+I(raw,g+16)
cnt=U(raw,g+8)
off=[t+I(raw,t+4*i) for i in range(cnt)]+[g+I(raw,pa+8)]
N=[raw[off[i]:off[i+1]].decode('utf-16-le','replace').split('\0')[0] for i in range(cnt)]
P={U(r,0):r for r in T[1] if U(r,0)}
name={k:N[U(r,2)]+N[U(r,4)] for k,r in P.items()}
