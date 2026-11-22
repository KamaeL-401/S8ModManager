import json,struct,collections
d=json.load(open('evdump.json')); ops=json.load(open('ops.json'))
LEN={o[0]:o[1][0] for o in ops['cond'] if o[0] is not None and len(o[1])==1}
LEN.update({5:12,7:20})
ev={e['number']:bytes.fromhex(e['raw']) for e in d['events']}
def scripts(off,first):
    out={}; n=first-1; last=None
    for s in d['scripts']:
        if s['list']!=off: continue
        h=bytes.fromhex(s['head']); i=struct.unpack_from('<i',h,8)[0]; sub=struct.unpack_from('<i',h,0xc)[0]
        if i!=last: n+=1; last=i
        out.setdefault(n,[]).append((sub,bytes.fromhex(s['code'])))
    return out
S={}
for off,first in ((0x68,1),(0x50,501)): S.update(scripts(off,first))
def parse(c,pos,end,out,unk):
    while pos<end:
        op,neg=struct.unpack_from('<ii',c,pos*4)
        if op in (99998,99997):
            cnt,ln=struct.unpack_from('<ii',c,pos*4+8)
            kids=[]; parse(c,pos+4,pos+4+ln,kids,unk)
            out.append(('AND' if op==99998 else 'OR',neg,kids)); pos+=4+ln
        elif op in LEN:
            n=LEN[op]//4; out.append((op,neg,struct.unpack_from('<%di'%(n-2),c,pos*4+8))); pos+=n
        else:
            unk[op]+=1; out.append(('?',op)); return
if __name__=='__main__':
    unk=collections.Counter(); hist=collections.Counter(); n=0
    def walk(t):
        for x in t:
            if x[0] in('AND','OR'): walk(x[2])
            elif x[0]!='?': hist[x[0]]+=1
    for num,subs in sorted(S.items()):
        e=ev.get(num)
        if not e or not struct.unpack_from('<Q',e,0x10)[0]: continue
        n+=1
        c=subs[0][1]
        cnt,ln=struct.unpack_from('<ii',c,8)
        out=[]; parse(c,0,4+ln,out,unk); walk(out)
        if n<=12: print(num,[s[0] for s in subs],out)
    print(n,'unknown',unk.most_common()); print(sorted(hist.items(),key=lambda x:-x[1]))
