from sc import *
import random,math,time

DN=['왕좌','대의','재간','패권','정복','출세','할거','유지','안전','의협','은둔']
# 꿈의 네 축: 질서(옛 질서+ 새 질서-), 공익, 확장, 권력욕
DV={'왕좌':(1,.6,.1,-.2),'대의':(.3,1,0,-.5),'재간':(0,.1,.2,.2),'패권':(-1,-.1,.7,.8),'정복':(-.4,-.4,1,.5),
    '출세':(0,-.6,.2,1),
'할거':(-.5,-.2,-.2,.7),'유지':(.5,.3,-.8,0),'안전':(.2,0,-1,-.5),'의협':(.1,.8,.2,-.7),'은둔':(0,.2,-.7,-1)}


def cos(a,b):
    n=math.sqrt(sum(x*x for x in a)*sum(x*x for x in b))
    return sum(x*y for x,y in zip(a,b))/n


DS={(a,b):cos(DV[a],DV[b]) for a in DN for b in DN}
# 성격 어울림(대담1 저돌2 온화3 침착4 나약5)
PS=[[0]*6,[0,.6,.5,0,.2,-.6],[0,.5,.5,-.3,-.5,-.6],[0,0,-.3,.6,.5,.3],[0,.2,-.5,.5,.6,0],[0,-.6,-.6,.3,0,.4]]


class O: pass


def people(n,mode='규칙',seed=1):
    t,_=scen(n)
    out={}
    for x in t[8]:
        i=U(x,0)
        if i not in P or not any(P[i][18:23]) or x[7] in(0,11,12,13) or i>1000: continue
        r=P[i]
        o=O()
        o.id=i
        o.n=name[i]
        o.f=x[5]
        o.role=x[7]
        o.sang=r[34]
        o.per=r[41]
        o.greed=r[50]
        o.hob=r[51]
        o.val=r[62]
        o.st=r[18:23]
        o.strat=r[37]
        o.fame=(U(x,10),U(x,12),U(x,14))
        rnd=random.Random(i*7+seed)

        # 선악 임시값: 물욕·사욕 성향·중시 악명·악명에서 유도한 시험값
        o.good=max(-100,min(100,(2-o.greed)*30-(35 if o.strat==5 else 0)-(30 if o.val==4 else 0)-o.fame[2]/25+(15
            if o.per==3 else 0)+rnd.gauss(8,12)))
        L,W,I_,Pp,C=o.st
        w={'왕좌':(o.val==2)*2+(o.greed==1)*1.5+(Pp>75),'대의':(o.good>30)*2+(C>75)*1.5,'재간':(max(o.st)>85)*1.5+1,
            '패권':(o.strat in(3,4))+(L>80)+(o.val==5),
        '정복':(o.strat==4)*2+(L>75)+(o.per==2),'출세':(o.greed==3)*3+1,'할거':(o.strat==5)*2+(o.greed==3),
        '유지':(o.strat==1)*1.5+(o.per==3),'안전':(o.per==5)*3+(o.strat==1)*.5,
        '의협':(W>75)*1.5+(o.good>25)+(o.per in(1,2))*.7,'은둔':(o.greed==1)*.8+(o.strat==1)*.4}
        o.dream=rnd.choices(DN,[v+.1 for v in w.values()])[0] if mode=='규칙' else rnd.choice(DN)
        out[i]=o

    return out


def parts(a,b):
    d=DS[a.dream,b.dream]
    g=1-abs(a.good-b.good)/60
    if a.val==5: v=0
    else:
        k={1:b.fame[0],2:b.fame[1],4:b.fame[2]}.get(a.val,max(b.fame[0],b.fame[1]))
        v=min(1,k/2500)*1.4-.4
        if a.val!=4: v-=min(1,b.fame[2]/2500)*.6

    p=PS[a.per][b.per]
    m=1-abs(a.greed-b.greed)
    c=bin(a.hob&b.hob).count('1')
    u=bin(a.hob|b.hob).count('1')
    h=2*c/u-1 if u else 0

    return d,max(-1,g),v,p,m,h


WT=(32,24,14,12,9,9)


def soul(a,b): return sum(w*x for w,x in zip(WT,parts(a,b)))


def sd(a,b):
    x=abs(a.sang-b.sang)
    return min(x,150-x)


def infl(o): return {1:0,2:4,3:3,4:3,5:3,6:3}.get(o.role,1)+max(o.st)/50+sum(o.fame)/2500


NOJOIN={'은둔':45,'안전':15}


def factions(ms,score,th=28,minsize=4,maxk=6):
    M=[o for o in ms if o.role!=1]
    S={(a.id,b.id):score(a,b) for a in M for b in M if a is not b}
    mut=lambda a,b:.65*S[a.id,b.id]+.35*S[b.id,a.id]
    cand=sorted(M,key=infl,reverse=True)[:24]
    best={}
    lead=[]

    while len(lead)<maxk:
        top=None
        for l in cand:
            if l in lead or l.dream=='은둔' or best.get(l.id,(0,0))[0]>55: continue
            gain=sum(infl(o)*max(0,mut(o,l)-NOJOIN.get(o.dream,0)-max(th,best.get(o.id,(th,0))[0]+6)) for o in M
                if o is not l)*(1+infl(l)/8)
            if not top or gain>top[0]: top=(gain,l)

        if not top or top[0]<=0: break
        l=top[1]
        new=[o for o in M if o is not l and mut(o,l)-NOJOIN.get(o.dream,0)>max(th,best.get(o.id,(th,0))[0]+6)]

        if len(new)+1<minsize:
            cand=[c for c in cand if c is not l]
            continue

        lead.append(l)
        best[l.id]=(99,l.id)
        for o in new:
            if o not in lead: best[o.id]=(mut(o,l),l.id)

    g={l.id:[l]+[o for o in M if o is not l and best.get(o.id,(0,0))[1]==l.id] for l in lead}
    return {k:v for k,v in g.items() if len(v)>=minsize},M,S
