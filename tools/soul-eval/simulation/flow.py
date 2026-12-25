from var import *

# 분기마다 장수와 대표 사이가 조금씩 흔들릴 때 소속이 얼마나 바뀌는가
f=V['상성·관계 섞음']


def flow(join,leave,swap,sd_=5,q=12):
    ch=tot=0
    un=[]
    alive=[]

    for n in('102','103','206'):
        for who,m in forces(load(n)):
            xs=[f(a,b) for a in m[:60] for b in m[:60] if a is not b]
            th=st.mean(xs)+.55*st.pstdev(xs)
            g,J,_=factions(m,f,th=th)
            L={k:v[0] for k,v in g.items()}
            cur={o.id:k for k,v in g.items() for o in v}
            r=random.Random(who+n)
            nz={}

            for t in range(q):
                new={}
                for o in J:
                    if o.id in L:
                        new[o.id]=o.id
                        continue

                    s={}
                    for k,l in L.items():
                        nz[o.id,k]=.8*nz.get((o.id,k),0)+r.gauss(0,sd_)
                        s[k]=.65*f(o,l)+.35*f(l,o)+nz[o.id,k]-NOJOIN.get(o.dream,0)

                    if not s:
                        new[o.id]=None
                        continue

                    b=max(s,key=s.get)
                    c=cur.get(o.id)
                    if c in s and s[c]>=th-leave and s[b]<s[c]+swap: new[o.id]=c
                    else: new[o.id]=b if s[b]>=th+join else None

                ch+=sum(new[o.id]!=cur.get(o.id) for o in J)
                tot+=len(J)
                cur=new

            un.append(sum(v is None for v in cur.values())/len(J))
            sz=Counter(v for v in cur.values() if v)
            alive.append(sum(v>=4 for v in sz.values())/max(1,len(L)))

    return ch/tot,st.mean(un),st.mean(alive)


if __name__=='__main__':
    print('\n=== 흐름')
    for a in((0,0,0),(5,5,8),(5,12,12),(5,20,18)): print('가입+%d 이탈-%d 옮김+%d'%a,
        '분기당 바뀜 %.1f%% 끝 무소속 %.0f%% 4명 이상 남은 파벌 %.0f%%'%tuple(100*x for x in flow(*a)))
