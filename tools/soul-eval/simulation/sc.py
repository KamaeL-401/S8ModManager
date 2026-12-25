from fx import *
import glob

W=(41,10,8,6,7,22,32,8,17,32,7)


def scen(n):
    v=zlib.decompress(open(R+f'0010_PK/scenario{n}.bin','rb').read()[10220:])
    p=0
    t=[]

    for w in W:
        c=I(v,p+4)
        p+=8
        t.append([v[p+i*w:p+(i+1)*w] for i in range(c)])
        p+=c*w

    return t,len(v)-p
