# 꿈·선악 초안으로 궁합과 파벌을 계산한다.
# python sim.py 초안.csv 102,103,206 / python var.py 초안.csv / python flow.py 초안.csv
import csv,random,statistics as st
import soul as Z
from soul import *
from itertools import combinations

A={int(r['번호']):r for r in csv.DictReader(open(sys.argv[1],encoding='utf-8-sig'))}


def load(n,mix=None):
    M=people(n)
    ks=list(M)
    lab=[(A[k]['꿈'],int(A[k]['선악'])) for k in ks]
    if mix is not None: random.Random(mix).shuffle(lab)

    for k,(d,g) in zip(ks,lab):
        M[k].dream=d
        M[k].good=g

    return M


fname={}


def forces(M,k=6):
    g={}
    for o in M.values(): g.setdefault(o.f,[]).append(o)
    out=[]

    for f,m in g.items():
        l=[o for o in m if o.role==1]
        if l and len(m)>=20: out.append((l[0].n,m))

    return sorted(out,key=lambda x:-len(x[1]))[:k]


mut=lambda a,b:(soul(a,b)+soul(b,a))/2


def auc(p,q): return sum((x>y)+.5*(x==y) for x in p for y in q)/len(p)/len(q)


if __name__=='__main__':
    print('== 분포')
    H=[k for k in A]
    print('꿈',Counter(A[k]['꿈'] for k in H).most_common())
    v=[int(A[k]['선악']) for k in H]
    print('선악 평균',round(st.mean(v),1),'표준편차',round(st.pstdev(v),1),'0인 사람',v.count(0),'양',
        sum(x>0 for x in v),'음',sum(x<0 for x in v),'근거',Counter(A[k]['근거'] for k in H))
    print('== 시나리오별 세력')

    for n in sys.argv[2].split(','):
        M=load(n)
        print('시나리오',n,len(M))
        for who,m in forces(M):
            ps=list(combinations(m,2))
            a=[mut(x,y) for x,y in ps]
            d=[sd(x,y) for x,y in ps]
            r=st.correlation(a,d) if len(set(d))>1 else 0
            g,J,_=factions(m,soul)
            j=sum(len(x) for x in g.values())
            big=max([len(x) for x in g.values()] or [0])
            R=[]

            for s in range(5):
                mm={o.id:o for o in load(n,s).values()}
                gg,JJ,_=factions([mm[o.id] for o in m],soul)
                R.append(len(gg))

            print(f' {who} {len(m)}명 상성10이하 {sum(x<=10 for x in d)/len(d):.0%} 궁합평균 {st.mean(a):.0f} 퍼짐 {st.pstdev(a):.0f} 상관 {r:.2f} 파벌 {len(g)} 최대 {big/len(J):.0%} 무소속 {1-j/len(J):.0%} 뒤섞음파벌 {st.mean(R):.1f}')
            for k,x in g.items(): print('    ',x[0].n,x[0].dream,x[0].good,len(x),
                Counter(o.dream for o in x).most_common(3),round(st.mean(o.good for o in x)),
                [o.n for o in sorted(x[1:],key=infl,reverse=True)][:7])
