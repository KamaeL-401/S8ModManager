from sim import *

G={'원소 후계':(['원담','곽도','신평','신비'],['원상','심배','봉기']),
'오 이궁':(['손화','육손','제갈각','고담','주거','등윤','장휴'],
    ['손패','보즐','여대','전종','여거','양축','전기','손홍']),
'위 후사':(['조비','사마의','오질','진군','가후','주삭'],['조식','양수','정의','정이']),
'고평릉':(['조상','하안','정밀','등양','이승','필궤','환범','조희'],['사마의','사마사','사마소','장제','고유','왕관']),
'촉 말기':(['장완','비의','동윤','강유','제갈첨'],['황호','진지','염우']),
'헌제 조정':(['동승','왕자복','복완','길평','공융'],['조조','화흠','치려','동소'])}
O={}
for k in range(1,1001):
    r=P[k]
    o=O[k]=type('o',(),{})()
    o.id=k
    o.n=name[k]
    o.sang=r[34]
    o.per=r[41]
    o.greed=r[50]
    o.hob=r[51]
    o.val=r[62]
    o.fame=(800,800,0)
    o.dream=A[k]['꿈']
    o.good=int(A[k]['선악'])

by={}
for k in O: by.setdefault(O[k].n,k)
L,E=[],[]

for r in T[12]:
    a,b=U(r,1),U(r,3)
    if a in O and b in O: (E if r[0]==1 else L).append((a,b))

rd=random.Random(3)
rnd=[tuple(rd.sample(list(O),2)) for _ in range(20000)]
f=lambda q:[mut(O[a],O[b]) for a,b in q]
c=lambda q:[-sd(O[a],O[b]) for a,b in q]
print('상생',len(L),'상극',len(E))
print('영혼: 상생 %.0f 상극 %.0f 아무나 %.0f'%(st.mean(f(L)),st.mean(f(E)),st.mean(f(rnd))),
    '가림 상생>상극 %.2f 상생>아무나 %.2f 상극<아무나 %.2f'%(auc(f(L),f(E)),auc(f(L),f(rnd[:3000])),
        auc(f(rnd[:3000]),f(E))))
print('상성 가림 %.2f %.2f %.2f'%(auc(c(L),c(E)),auc(c(L),c(rnd[:3000])),auc(c(rnd[:3000]),c(E))))

for w in(.25,.5,.75):
    h=lambda q:[(1-w)*-sd(O[a],O[b])/75*100+w*mut(O[a],O[b]) for a,b in q]
    print('섞기',w,'%.2f %.2f %.2f'%(auc(h(L),h(E)),auc(h(L),h(rnd[:3000])),auc(h(rnd[:3000]),h(E))))

for k,(x,y) in G.items():
    X=[by[n] for n in x if n in by]
    Y=[by[n] for n in y if n in by]
    i=list(combinations(X,2))+list(combinations(Y,2))
    j=[(a,b) for a in X for b in Y]
    print(k,'같은 편 %.0f 다른 편 %.0f 영혼 가림 %.2f 상성 가림 %.2f'%(st.mean(f(i)),st.mean(f(j)),auc(f(i),f(j)),
        auc(c(i),c(j))),'없는 이름',[n for n in x+y if n not in by])
    print('   ',[(O[q].n,O[q].dream,O[q].good) for q in X],'|',[(O[q].n,O[q].dream,O[q].good) for q in Y])
