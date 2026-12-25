from hist import *

REL={}
for r in T[12]:
    a,b=U(r,1),U(r,3)
    if a and b: REL[a,b]=REL[b,a]={1:-1,2:1}[r[0]]


def kin(a,b):
    p,q=P[a],P[b]
    f=lambda r:{U(r,25),U(r,27)}-{0}
    if b in f(p) or a in f(q): return 1.5
    if f(p)&f(q): return 1.2

    return .6 if U(p,23) and U(p,23)==U(q,23) else 0


def vec(d,d2): return tuple(.65*x+.35*y for x,y in zip(DV[d],DV[d2])) if d2 in DV else DV[d]


VC={k:vec(A[k]['꿈'],A[k]['보조꿈']) for k in A}


def maker(wd,wg,ws,wr,aux):
    c={}

    def f(a,b):
        k=(a.id,b.id)
        if k not in c:
            d,g,v,p,m,h=parts(a,b)
            if aux: d=cos(VC[a.id],VC[b.id])
            c[k]=wd*d+wg*g+14*v+12*p+9*m+9*h+ws*(1-min(sd(a,b),40)/20)+wr*(REL.get(k,0)+kin(*k))

        return c[k]

    return f


V={'처음 방식':maker(32,24,0,0,0),'보조 꿈까지':maker(32,24,0,0,1),'꿈 낮춤':maker(18,24,0,0,1),
    '상성 섞음':maker(18,24,20,0,1),'상성·관계 섞음':maker(18,24,20,30,1)}


def run(f,n,seed=None):
    M=load(n,seed)
    R=[]
    for who,m in forces(M):
        xs=[f(a,b) for a in m[:60] for b in m[:60] if a is not b]
        th=st.mean(xs)+.55*st.pstdev(xs)
        g,J,_=factions(m,f,th=th)
        R.append((who,m,g,J))

    return R


if __name__=='__main__':
    print('\n=== 방식 비교')
    for nm,f in V.items():
        rs=[x for n in('102','103','206','001') for x in run(f,n)]
        pur=[Counter(o.dream for o in q).most_common(1)[0][1]/len(q) for _,m,g,J in rs for q in g.values()]
        w=[len(q) for _,m,g,J in rs for q in g.values()]
        nf=[len(g) for _,m,g,J in rs]
        big=[max([len(q) for q in g.values()] or [0])/len(J) for _,m,g,J in rs]
        un=[1-sum(map(len,g.values()))/len(J) for _,m,g,J in rs]
        h=[]

        for k,(x,y) in G.items():
            X=[by[q] for q in x if q in by]
            Y=[by[q] for q in y if q in by]
            mm=lambda q:[(f(O[a],O[b])+f(O[b],O[a]))/2 for a,b in q]
            h.append(auc(mm(list(combinations(X,2))+list(combinations(Y,2))),mm([(a,b) for a in X for b in Y])))

        print(nm,'| 파벌 %.1f 최대 %.0f%% 무소속 %.0f%% 한 꿈 비중 %.0f%%'%(st.mean(nf),100*st.mean(big),
            100*st.mean(un),100*sum(a*b for a,b in zip(pur,w))/sum(w)),'| 편 가름',' '.join('%.2f'%v for v in h),
            '평균 %.2f'%st.mean(h))

    f=V['상성·관계 섞음']
    for n in('102','103','206'):
        print('시나리오',n)
        for who,m,g,J in run(f,n):
            print(' ',who,len(m),'무소속',len(J)-sum(map(len,g.values())))
            for x in g.values(): print('    ',x[0].n,len(x),Counter(o.dream for o in x).most_common(3),'선악',
                round(st.mean(o.good for o in x)),[o.n for o in sorted(x[1:],key=infl,reverse=True)][:7])

    print('\n=== 상성에 섞었을 때')
    import bisect

    ids=list(O)
    rs=sorted(mut(O[a],O[b]) for a,b in rnd)
    ss=sorted(sd(O[a],O[b]) for a,b in rnd)
    qd=lambda x,y: ss[min(len(ss)-1,int((1-bisect.bisect(rs,mut(x,y))/len(rs))*len(ss)))]

    for n in('102','206'):
        M=load(n)
        F=forces(M)
        for who,m in F[:3]:
            L=[o for o in m if o.role==1][0]
            m=[o for o in m if o is not L]
            base=[sd(L,o) for o in m]
            mu=st.mean(mut(L,o) for o in m)
            line=[]
            for w in(.25,.5): line.append('대체%d%% %.1f'%(w*100,st.mean((1-w)*sd(L,o)+w*qd(L,o) for o in m)))

            for k in(10,20):
                z=[max(0,min(75,sd(L,o)-k*max(-1,min(1,(mut(L,o)-20)/40)))) for o in m]
                line.append('가감%d 평균 %.1f 범위 %d~%d 10이하 %.0f%%'%(k,st.mean(z),min(z),max(z),
                    100*sum(v<=10 for v in z)/len(z)))

            print(n,who,'원래 평균 %.1f 10이하 %.0f%%'%(st.mean(base),100*sum(v<=10 for v in base)/len(base)),'|',
                ' | '.join(line))
