"""건업 시험판에 장안 시장의 쌍봉낙타와 직물 노점을 더한다."""
import argparse
import math
import struct
import subprocess
import tempfile
from pathlib import Path

import ispc_texcomp as bc
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

import bigcity_cover as cover
import pack_bigcity as pack
import pack_bigcity_stage as stage
import pack_jianye as harbor
from pack_jianye import components
from pack_bigcity_stage import name_key, u32


OUTER_WALL, GROUND = 0xDAACFE3E, 0x66923131
EXTENSION = 96
PALACES = (0x30211063,0x487F3A04,0x60DD63A5)
REAR_COURT = 52
SLATE, SCREEN, DOOR, LANTERN, COUNTER, RIDGE = range(22,28)
HOUSES, COURT = 0x3F899B5E, 0xDEFC1410
FUR, MANE, MUZZLE, INK, OAK, HIDE, ROPE, BRASS, MADDER, BLUE, FLAX, JADE, ROOF, BORDER, CLAY, EARTH = range(16)
INDIGO,SAND,GREEN,STONE,TILES,WATER=range(16,22)


# 왼쪽 위 네 칸을 팔각탑에 쓰고 기존 작은 재질은 오른쪽에 모은다.
SMALL = (OAK,COUNTER,HIDE,ROPE,FUR,MANE,MUZZLE,BRASS)


def cloth_sheet(winter_tower=None, *, chengdu=False):
    colors = [(172,118,73),(101,64,45),(203,158,106),(40,30,28),
              (103,69,51),(128,69,40),(191,146,92),(212,154,69),
              (149,52,43),(49,70,103),(211,182,135),(46,106,103),
              (165,72,48),(48,91,96),(150,85,58),(99,103,68)]
    rng = np.random.default_rng(20)
    sheet = np.full((1024,1024,4),255,np.uint8)
    y,x = np.mgrid[:256,:256]
    for tile,color in enumerate(colors):
        grain = rng.normal(0,5,x.shape)
        fibers = Image.fromarray(rng.normal(size=(18,55)).astype('f'))
        nap = np.asarray(fibers.resize((256,256),Image.Resampling.BICUBIC))
        rgb = color+(grain+8*nap)[:,:,None]
        if tile in (OAK,HIDE):
            rgb += (11*np.sin(y*.54+2*nap+x*.04))[:,:,None]
        if MADDER <= tile <= BORDER:
            rgb += (5*np.cos(x*2.6)+4*np.sin(y*2.8)+6*np.cos(x*.24))[:,:,None]
            if tile in (BORDER,MADDER,BLUE,JADE):
                d = abs((x+16)%32-16)+abs((y+16)%32-16)
                rgb[(d>=12)&(d<=14)] += [46,37,18]
                rgb[(y%64<4)|(d<4)] = [185,139,77]
            if tile==ROOF:
                rgb[:128,128:]+=[-93,23,72]
                rgb[128:,:128]+=[30,83,60]
                rgb[128:,128:]+=[-85,49,58]
                rgb[(x%128-8)%28<6] += [48,55,49]
                rgb[(x%128-8)%28<2] *= .68
                rgb += (13*np.cos((x%128-8)*math.tau/28))[:,:,None]
                if winter_tower is not None:
                    # 천막의 가운데 낮은 곳에 눈이 모이고 가장자리에는 줄무늬가 남는다.
                    across=(x%128-64)/56
                    along=np.where(y<128,(y-64)/56,(y-160)/24)
                    fold=np.cos((x%128-8)*math.tau/28)
                    melt=np.clip((np.abs(along)-.7+.11*nap)*3,0,1)
                    snow=np.clip(.78-.36*across**2-.42*melt+.19*nap-.13*fold+.009*grain,0,.92)
                    rgb += ([219,223,227]-rgb)*snow[:,:,None]
        if tile==INK:
            # 오른쪽 위는 창호지, 왼쪽 아래는 쌍여닫이문, 오른쪽 아래는 등롱.
            u,v=x%128,y%128
            lattice=(x>=128)&(y<128)
            rim=(u<16)|(u>=112)|(v<16)|(v>=112)
            bars=((u-16)%12<3)|((v-16)%24<3)|(abs(u-64)<4)|(abs(v-64)<3)
            rgb[lattice]=[99,56,30]
            paper=lattice&~rim&~bars
            rgb[paper]=[200,172,124]
            rgb[lattice&rim&((u==13)|(v==13)|(u==114)|(v==114))]=[185,125,65]
            door=(x<128)&(y>=128)
            rgb[door]=[106,50,30]
            rgb[door&(rim|(abs(u-64)<3)|(v%42<4)|(u%16<2))]=[55,30,18]
            rgb[door&((abs(u-64)-10)**2+(v-60)**2<19)]=[213,164,72]
            lamp=(x>=128)&(y>=128)
            rgb[lamp]=[213,66,23]
            rgb[lamp&((v%24<3)|(v<15)|(v>112))]=[123,45,18]
            rgb+=(grain*.8+nap*5)[:,:,None]
        if tile==CLAY:
            stone=x>=128
            rgb[stone]+=[-30,26,39]
            rgb[stone&((y%12==0)|((x+14*(y//12))%28==0))]*=.65
            roof=y>=128
            rib=np.cos((x-8)*math.tau/5.6)
            tilelight=grain+nap*7+26*rib+8*np.sin((y-8)*math.tau/11)-31*((y-8)%11<2)
            rgb[roof]=np.array([124,94,73])+tilelight[roof,None]
            slate=(x>=128)&(y>=192)
            rgb[slate]=np.array([70,68,67])+tilelight[slate,None]
            if winter_tower is not None:
                # 기와를 따라 녹은 자국과 눈이 남은 골을 분리한다.
                runoff=np.sin(.32*x+np.sin(.13*y))+np.sin(.91*x+.07*y)
                depth=.82+.20*nap-.15*rib-.22*((y-8)%11<2)+.066*runoff
                depth-=.56*np.clip((y-220+9*nap+6*runoff)/26,0,1)*(x<128)
                snow=np.clip(depth,.07,.98)
                frost=([227,228,230]+(.74*grain+8*rib+6*nap)[:,:,None])
                rgb[roof]+=(frost-rgb)[roof]*snow[roof,None]
        if tile==EARTH:
            if winter_tower is not None:
                snow=np.clip(.55+.24*nap+.01*grain,.08,.96)
                rgb+=([202,196,188]-rgb)*snow[:,:,None]
            edge=np.minimum.reduce([x,y,255-x,255-y])
            sheet[768:,768:,3]=np.clip((edge+nap*10-25)*6,0,255)
        row,col=divmod(tile,4)
        sheet[row*256:(row+1)*256,col*256:(col+1)*256,:3]=np.clip(rgb,0,255)
    sheet[896:960,640:768,:3]=np.clip([52,108,117]+(grain[:64,:128]+nap[:64,:128]*13)[:,:,None],0,255)
    # 주민 세 자리 옆의 남는 칸은 용마루 전용이다.
    ridge=sheet[768:832,640:704,:3].astype(float)
    if winter_tower is not None:
        ridge+=([222,222,221]-ridge)*np.clip(.78+.14*nap[:64,:64,None],.4,.96)
    sheet[960:,192:256,:3]=ridge
    surface=Image.fromarray(sheet)
    for i,tile in enumerate(SMALL):
        cell=OAK if tile==COUNTER else tile
        x,y=cell%4*256,cell//4*256
        patch=Image.fromarray(sheet[y:y+256,x:x+256])
        patch=patch.resize((128,128),Image.Resampling.LANCZOS)
        if tile==COUNTER:
            # 아홉 장의 세로 널. 판재 사이에는 홈과 밝은 모서리를 남긴다.
            plank=np.array(patch.transpose(Image.Transpose.TRANSPOSE))
            col=np.arange(128)-8
            shade=np.array([.9,1.04,.93,1,.88,.97,1.05,.92,1])[np.clip(col//12,0,8)]
            shade[col%12==0]=.45
            shade[col%12==1]=1.19
            plank[:,:,:3]=np.clip(plank[:,:,:3]*shade[None,:,None],0,255)
            patch=Image.fromarray(plank)
        surface.paste(patch,(512+i%4*128,256+i//4*128))
    if chengdu:
        return surface.resize((4096,4096),Image.Resampling.LANCZOS)
    with Image.open(Path.home()/'Downloads/source/textures/BaotaHLL.1001.jpg') as tower:
        scale=1
        tower.draft('RGB',(1024,1024))
        # 황색 기와와 회백색 석재를 나눠 장안 민가의 기와와 목재 명도에 맞춘다.
        extent=(504*scale,504*scale)
        photo=tower.convert('RGB').resize(extent,Image.Resampling.LANCZOS)
        base=np.asarray(photo,dtype=np.float32)
        red,green,blue=base.transpose(2,0,1)
        light=.30*red+.58*green+.12*blue
        tile=np.clip((green-blue-9)/24,0,1)*np.clip((red-blue-32)/38,0,1)
        stone=np.clip((light-100)/46,0,1)*(1-tile)
        # 목재 결, 처마 밑 음영과 기왓골의 대비는 원본에서 가져온다.
        timber=base*[.74,.56,.45]
        fired=[105,79,61]+(light[:,:,None]-122)*.77
        masonry=[103,95,82]+(light[:,:,None]-161)*.56
        tone=timber*(1-tile-stone)[:,:,None]+fired*tile[:,:,None]+masonry*stone[:,:,None]
        if winter_tower is not None:
            # 팔각탑의 실제 지붕 윗면을 재질 좌표에 투영한다. 같은 색의 기둥과 처마 밑은 제외한다.
            with np.load(winter_tower) as model:
                faces=model['v'][model['i'].reshape(-1,3)]
            slope=faces[:,:,4].mean(1)
            mask=Image.new('L',(1008*scale,1008*scale))
            draw=ImageDraw.Draw(mask)
            for face in faces[(slope>.32)&(faces[:,:,1].mean(1)>4.6)]:
                draw.polygon(((face[:,6:8]*1024-4)*2*scale).ravel().tolist(),fill=255)
            cover=np.asarray(mask.resize(extent,Image.Resampling.BOX).filter(ImageFilter.GaussianBlur(.55*scale)))/255
            # 기왓골의 어두운 틈과 처마 끝의 노출된 유약을 남긴다.
            groove=np.clip((light-72)/61,0,1)
            snow=cover*np.clip((red-blue-21)/46,0,1)*(.26+.65*groove)
            tone+=([223,224,226]-tone)*snow[:,:,None]
        # 작은 크기로 그릴 때에도 가장자리에 주변 재질이 번지지 않게 한다.
        margin=(4*scale,4*scale)
        surface.paste(Image.fromarray(np.pad(np.clip(tone,0,255).astype('uint8'),(margin,margin,(0,0)),mode='edge')),(0,0))
    return surface


class Bazaar:
    def __init__(self):
        self.vertices=[]
        self.indices=[]

    def grid(self,points,tile):
        p=np.asarray(points,float)
        h,w,_=p.shape
        dv,du=np.gradient(p,axis=(0,1))
        normal=np.cross(du,dv)
        for field in (du,normal):
            field/=np.linalg.norm(field,axis=2,keepdims=True)
            if np.allclose(p[:,0],p[:,-1]):
                seam=field[:,0]+field[:,-1]
                field[:,0]=field[:,-1]=seam/np.linalg.norm(seam,axis=1,keepdims=True)
        start=len(self.vertices)
        cell,dx,dy,size={

            INK:(INK,0,0,128),SCREEN:(INK,128,0,128),DOOR:(INK,0,128,128),LANTERN:(INK,128,128,128),
            RIDGE:(ROOF,192,192,64),ROOF:(ROOF,0,0,128),INDIGO:(ROOF,128,0,128),SAND:(ROOF,0,128,128),
            GREEN:(ROOF,128,128,128),CLAY:(CLAY,0,0,128),STONE:(CLAY,128,0,128),
            TILES:(CLAY,0,128,128),WATER:(CLAY,128,128,128),SLATE:(CLAY,128,192,128)
        }.get(tile,(tile,0,0,256))
        if tile in SMALL:
            slot=SMALL.index(tile)
            cell,dx,dy,size=ROPE+slot%4//2,slot%2*128,slot//4*128,128
        for j,row in enumerate(p):
            for i,q in enumerate(row):
                u=(256*(cell%4)+dx+8+(size-16)*i/(w-1))/1024
                # 아래 64줄은 실행 중 원작 주민 세 명을 복사하는 자리다.
                height=64 if tile in (WATER,SLATE,SAND,GREEN) else size
                v=(256*(cell//4)+dy+8+(height-16)*j/(h-1))/1024
                self.vertices.append((*q,*normal[j,i],u,v,*du[j,i],1))
                if i and j:
                    k=start+j*w+i
                    self.indices.extend((k-w-1,k-w,k,k-w-1,k,k-1))

    def loft(self,rows,tile,axis=1,sides=10):
        # 각 단면은 중심 세 좌표와 타원의 두 반지름이다.
        ring=[]
        for x,y,z,a,b in rows:
            band=[]
            for i in range(sides+1):
                t=math.tau*i/sides
                s,c=a*math.cos(t),b*math.sin(t)
                band.append(((x,y+s,z+c),(x+s,y,z-c),(x+s,y+c,z))[axis])
            ring.append(band)
        self.grid(ring,tile)
        for j,sign in ((0,-1),(-1,1)):
            center=np.array(rows[j][:3])
            fan=np.array(ring[j])
            if sign<0:
                fan=fan[::-1]
            self.grid([fan,center+(fan-center)*.001],tile)

    def pole(self,a,b,r,tile=OAK,sides=6):
        vec=np.subtract(b,a)
        unit=vec/np.linalg.norm(vec)
        u=np.cross(unit,(0,1,0) if abs(unit[1])<.9 else (0,0,1))
        u/=np.linalg.norm(u)
        v=np.cross(unit,u)
        circle=[r*(math.cos(t)*u+math.sin(t)*v) for t in np.linspace(0,math.tau,sides+1)]
        self.grid([np.add(a,circle),np.add(b,circle)],tile)

    def box(self,x,y,z,w,h,d,tile):
        a,b=x-w/2,x+w/2
        c,e=y-h/2,y+h/2
        f,g=z-d/2,z+d/2
        bottom=[(a,c,f),(a,c,g),(b,c,g),(b,c,f)]
        top=[(i,e,k) for i,_,k in bottom]
        for i in range(4):
            self.grid([[bottom[i-1],bottom[i]],[top[i-1],top[i]]],tile)
        self.grid([[top[0],top[1]],[top[3],top[2]]],tile)
        self.grid([[bottom[1],bottom[0]],[bottom[2],bottom[3]]],tile)

    def camel(self):
        # 두 혹을 몸통 단면에 이어 등과 배가 하나의 곡면을 이룬다.
        profile=[(-2.18,3.56,3.02,.32),(-1.92,4.1,2.62,.64),(-1.61,4.35,2.38,.84),
                 (-1.27,4.86,2.36,.92),(-1.01,5.38,2.34,.9),(-.73,5.55,2.31,.91),
                 (-.46,5.23,2.27,.94),(-.12,4.61,2.24,.98),(.17,4.38,2.22,.99),
                 (.47,4.73,2.26,.99),(.79,5.32,2.3,.94),(1.04,5.48,2.34,.89),
                 (1.3,5.09,2.37,.85),(1.53,4.38,2.4,.81),(1.86,3.94,2.57,.65),(2.06,3.5,3,.28)]
        angles=np.linspace(0,math.tau,17)
        self.grid([[(x,low+(high-low)*(.5+.5*math.cos(t)),w*math.sin(t)*(1-.35*math.cos(t)))
                    for t in angles] for x,high,low,w in profile],FUR)
        self.loft([(-1.74,2.68,0,.38,.48),(-2.18,3.17,0,.65,.56),(-2.62,3.67,0,.53,.48),
                   (-2.85,4.25,0,.39,.37),(-2.94,4.9,0,.32,.32),(-3.15,5.4,0,.33,.34),
                   (-3.24,5.68,0,.35,.32)],FUR)
        self.loft([(-4.32,5.29,0,.16,.19),(-4.11,5.32,0,.26,.28),(-3.8,5.45,0,.23,.25),
                   (-3.48,5.63,0,.39,.33),(-3.19,5.68,0,.39,.36),(-2.98,5.65,0,.23,.24)],MUZZLE,0)
        for side in (-1,1):
            self.loft([(-3.18,5.88,.21*side,.14,.09),(-3.09,6.17,.31*side,.105,.085),
                       (-3.05,6.26,.32*side,.023,.017)],MANE,sides=6)
            for x,y,z,r in ((-3.54,5.74,.319,.073),(-4.18,5.4,.245,.051)):
                self.loft([(x,y-r,z*side,r*.45,.02),(x,y,z*side,r,r*.55),
                           (x,y+r,z*side,r*.45,.02)],INK,sides=6)
            self.pole((-4.31,5.25,.18*side),(-3.9,5.27,.25*side),.022,INK)
            self.pole((-4.01,5.31,.28*side),(-3.1,5.79,.36*side),.039,HIDE)
            self.pole((-3.13,5.82,.33*side),(-3.33,5.25,.33*side),.05,MADDER)
            for leg in (-1,1):
                x=leg*1.39
                z=side*.52
                shift=side*leg*.21
                foot=x+shift-.12
                self.loft([(foot,.15,z,.14,.115),(foot+.08,.48,z,.11,.105),
                           (x+shift+.23*leg,1.25,z,.175,.15),(x+shift+.25*leg,1.46,z,.19,.17),
                           (x-.13*leg,2.19,z,.245,.20),(x,2.74,z,.41,.325),(x,3.47,z,.45,.33)],FUR,sides=8)
                self.loft([(foot-.11,0,z,.29,.18),(foot-.1,.13,z,.31,.19),(foot,.28,z,.14,.12)],MANE,sides=8)
            self.box(.08,3.21,side*.97,1.75,1.62,.18,MADDER)
            self.box(.08,2.55,side*1.08,1.8,.18,.09,BRASS)
            self.loft([(.06,2.94,side*1.17,.59,.18),(.06,3.22,side*1.22,.76,.31),
                       (.06,3.89,side*1.19,.73,.29),(.06,4.03,side*1.17,.56,.23)],HIDE,sides=8)
            for x in (-.36,.46):
                self.pole((x,2.98,side*1.4),(x,3.9,side*1.48),.048,ROPE)
                self.pole((x,3.9,side*1.48),(x,4.38,side*.48),.048,ROPE)
            for x in np.linspace(-.66,.82,7):
                self.loft([(x,2.23,side*1.12,.065,.045),(x,2.45,side*1.1,.033,.03)],MADDER,sides=5)
        self.loft([(-4.07,5.33,0,.272,.288),(-3.98,5.36,0,.269,.285)],HIDE,0)
        self.loft([(-2.29,3.51,0,.24,.27),(-2.49,4.1,0,.22,.29),
                   (-2.58,4.78,0,.14,.23),(-2.86,5.76,0,.105,.18)],MANE)
        self.loft([(-3.65,4.72,0,.02,.02),(-3.53,5.23,0,.16,.14),
                   (-3.5,5.42,0,.12,.14)],MANE)
        lead=[(-4.01,5.1,0),(-4.36,4.41,0),(-4.67,4.1,-.035),(-5,4.02,-.1)]
        for a,b in zip(lead,lead[1:]):
            self.pole(a,b,.033,ROPE)
        self.pole((1.8,3.84,0),(2.38,2.45,.16),.071,MANE)
        self.loft([(2.49,1.88,.17,.05,.04),(2.43,2.24,.17,.15,.14),(2.38,2.5,.16,.06,.05)],MANE,sides=6)
        self.loft([(1.93,2.77,0,.16,.28),(1.88,3.27,0,.31,.52),(1.77,3.87,0,.15,.32)],FUR)

    def stall(self):
        for x in (-5,5):
            for z in (-2.4,2.4):
                self.pole((x,0,z),(x,5.86,z),.135)
                self.loft([(x,5.53,z,.17,.17),(x,5.83,z,.17,.17)],ROPE,sides=6)
                self.pole((x,4.3,z),(x,5.68,0),.09)
            self.pole((x,5.68,-2.65),(x,5.68,2.65),.12)
        for z in (-2.4,2.4):
            self.pole((-5.35,5.38,z),(5.35,5.38,z),.106)
        roof=[]
        for z in np.linspace(2.85,-2.85,13):
            band=[]
            for x in np.linspace(-5.46,5.46,33):
                y=5.96+.78*(1-(z/2.85)**2)-.49*(1-(x/5.46)**2)+.07*math.sin(x*5.2)
                band.append((x,y,z))
            roof.append(band)
        self.grid(roof,ROOF)
        self.grid([row[::-1] for row in roof],FLAX)
        for i in range(8):
            edge=roof[0][i*4:i*4+5]
            hem=[(x,y-.49-.17*math.sin(math.pi*j/4),z+.08) for j,(x,y,z) in enumerate(edge)]
            self.grid([hem,edge],BORDER)
            self.pole(hem[0],np.add(hem[0],[0,-.32,0]),.045,BRASS)
        for x in (-4.25,4.25):
            for z in (1,2.27):
                self.box(x,1,z,.19,2,.19,OAK)
        self.box(0,1.12,2.18,8.5,1.62,.16,OAK)
        self.box(0,2,1.64,9.05,.24,2,OAK)
        for x,tile in [(-2.82,BLUE),(-.97,MADDER),(.88,JADE)]:
            self.grid([[(x-.9,2.15,.75),(x+.9,2.15,.75)],
                       [(x-.9,2.14,2.68),(x+.9,2.14,2.68)],
                       [(x-.9,.75,2.78),(x+.9,.75,2.78)]][::-1],tile)
        for i,tile in enumerate((FLAX,MADDER,BLUE,JADE,FLAX,MADDER)):
            y=2.43+.52*(i//3)
            z=1.03+.58*(i%3)+.18*(i//3)
            self.loft([(-3.98,y,z,.275,.275),(-1.45,y,z,.275,.275)],tile,0)
            self.loft([(-2.1,y,z,.29,.29),(-1.98,y,z,.29,.29)],ROPE,0)
        for x,y,z,r,tile in [(2.3,2.12,1.4,.56,CLAY),(3.6,2.12,1.8,.46,JADE),
                            (3.7,0,3.6,.85,CLAY),(2.3,0,3.87,.54,CLAY),(-.35,2.12,1.75,.49,BRASS)]:
            self.loft([(x,y+r*k,z,r*w,r*w) for k,w in ((0,.68),(.91,1),(1.35,.85),
                        (1.72,.51),(1.93,.49),(2,.62),(2.11,.6))],tile)
            self.loft([(x,y+2.11*r,z,.48*r,.48*r),(x,y+2.12*r,z,.45*r,.45*r)],INK)
        for x,tile in ((-3.5,JADE),(-1.3,BLUE),(.9,MADDER)):
            self.box(x,3.08,-2.22,2.1,4.64,.09,tile)
        self.pole((-4.9,5.42,-2.22),(4.9,5.42,-2.22),.1)

    def tiled_roof(self,rows):
        # 한 재질 폭의 수키와 스무 줄에 실제 굴곡을 맞춘다.
        surface=np.asarray(rows,dtype=float)
        edge=surface[-1,-1]-surface[-1,0]
        spans=max(1,round(np.linalg.norm(edge)/16))
        u=np.linspace(0,len(rows[0])-1,80*spans+1)
        left=np.minimum(u.astype(int),len(rows[0])-2)
        profile=(u-left)[None,:,None]
        roof=surface[:,left]*(1-profile)+surface[:,left+1]*profile
        ridge=np.resize([1,.22,0,.22],len(u))
        roof[:,:,1]+=.16*ridge
        # 막새가 처마 널 앞으로 나오도록 끝단을 내밀고 아래쪽을 둥글게 닫는다.
        out=np.cross(edge,[0,-1,0])
        out/=np.linalg.norm(out)
        lip=roof[-1].copy()+out*(.13+.09*ridge[:,None])
        lip[:,1]-=.025
        lower=lip.copy()
        lower[:,1]-=.115+.22*ridge
        for start in range(0,80*spans,80):
            strip=slice(start,start+81)
            self.grid(np.concatenate((roof[:,strip],lip[None,strip])),TILES)
        self.grid([lip,lower],CLAY)
        self.grid([lower,lower-out*.25],HIDE)

    def workshop(self):
        # 두 채의 작업장과 앞마당. 수로 쪽 바퀴는 가로 축으로 작업장과 잇는다.
        for x,z,w,d,h in [(1,-12,30,12,10.5),(29,-12,13,11,7.5),
                          (1,-12,22,9,21),(30,34,17,8,7.6),(16,21,12,7,5.8),
                          (-15,32,8,7,4.8),(1,51,13,8,5.5)]:
            floor=14.9 if h==21 else 0
            gate=z==34
            if not floor:
                self.box(x,.5,z,w+1,1,d+1,STONE)
            if not gate:
                self.box(x,(h+floor)/2,z-1.7,w-.5,h-floor,d-3.4,HIDE)
            else:
                for side in (-1,1):
                    self.box(x+side*6.36,3.8,z,4.3,7.4,1.6,HIDE)
                    for k in range(3):
                        self.box(x+side*6.36,2+k*2,z+.85,4.25,.23,.19,BRASS)
            self.box(x,h-.29,z,w+.56,.72,d+.54,OAK)
            self.box(x,h-.8,z+d/2,w+1,.44,.61,HIDE)
            for u in np.linspace(-1,1,41 if w>15 else 21):
                edge=x+u*(w/2+2.45)
                self.pole((edge,h+1.45*u**6,z+d/2+1.92),
                          (edge,h+1.45*u**6,z+d/2+2.37),.17,STONE)
            for i in range(5):
                if gate and i==2:
                    continue
                a=x+w*(i/4-.5)
                for b in (z+d/2,z-d/2):
                    self.box(a,(h+floor)/2,b,.66,h-floor,.66,HIDE)
                    self.box(a,floor+1,b,.95,.8,.95,STONE)
                    self.box(a,h-1,b,1.3,.49,1.1,OAK)
                if i<4 and not gate:
                    a+=w/8
                    mid=floor+(h-floor)*.51
                    self.box(a,mid,z+d/2-3.33,w*.19,(h-floor)*.65,.16,SCREEN)
                    for j in range(-2,3):
                        self.box(a+j*w*.031,mid,z+d/2-3.18,.105,(h-floor)*.65,.15,OAK)
                    for k in (-1,0,1):
                        self.box(a,mid+k*1.65,z+d/2-3.12,w*.2,.17,.18,HIDE)
            for side in (-1,1):
                self.box(x,h-.25,z+side*d/2,w+1,.65,.68,OAK)
                rows=[]
                for t in np.linspace(0,1,8):
                    rows.append([(x+u*(w/2-2.55+5*t),h+5*(1-t)**1.55+1.45*t*u**6,
                                  z+side*t*(d/2+2)) for u in np.linspace(side,-side,25)])
                self.tiled_roof(rows)
                self.grid([[(a,b-.16,c) for a,b,c in reversed(r)] for r in rows],OAK)
                for end in (0,-1):
                    for a,b in zip(rows,rows[1:]):
                        self.pole(a[end],b[end],.235,RIDGE)
                hip=[[(x+side*(w/2-2.55+5*t),h+5*(1-t)**1.55+1.45*t*abs(u)**6,
                       z+u*t*(d/2+2)) for u in np.linspace(-side,side,13)]
                     for t in np.linspace(.005,1,8)]
                self.tiled_roof(hip)
                self.grid([[(a,b-.16,c) for a,b,c in reversed(r)] for r in hip],OAK)
                # 앞뒤와 양 측면 처마 끝을 천장까지 닫고 모서리를 같은 높이로 잇는다.
                for edge in (rows[-1],hip[-1]):
                    base=[(a,h-.24,b) for a,_,b in edge]
                    self.grid([edge,base],OAK)
                    self.grid([base,[(x+(a-x)*.72,h-.24,z+(b-z)*.63) for a,_,b in base]],HIDE)
                for a,b in zip(hip[-1],hip[-1][1:]):
                    self.pole(a,b,.21,RIDGE)
                end=x+side*(w/2-2.55)
                self.pole((end,h+5,z),(end+side*1.14,h+5.92,z),.29,RIDGE)
                for a,b in zip(rows[-1],rows[-1][1:]):
                    self.pole(a,b,.21,RIDGE)
            self.pole((x-w/2+2.55,h+5,z),(x+w/2-2.55,h+5,z),.41,RIDGE)
            if floor or z in (32,51):
                continue
            for side in (-1,1):
                for a in np.arange(4.5,w/2+.1,2.45):
                    self.box(x+side*a,floor+1.95,z+d/2+.51,.3,2,.31,STONE)
                for y in (1.5,2.55):
                    self.box(x+side*(w/4+2),floor+y,z+d/2+.51,w/2-4,.21,.26,STONE)
        self.box(1,13.3,-12,22.75,3.54,9.7,HIDE)
        for y in (12.42,13.97):
            self.box(1,y,-12,23.1,.23,10,OAK)
        for a in range(-10,13,2):
            self.box(a,13.2,-7.09,.24,2.6,.23,OAK)
        self.box(1,14.88,-12,25,.83,11.6,OAK)
        for a in range(-11,14,2):
            self.box(a,16.15,-6.35,.28,2,.28,HIDE)
        for y in (15.7,16.95):
            self.box(1,y,-6.35,24.4,.24,.3,HIDE)
        # 수문에서 들어온 물은 돌로 쌓은 물길을 따라 바퀴 아랫날을 민다.
        self.box(-15,.29,4,16,.42,5.8,WATER)
        for z in (.85,7.15):
            self.box(-15,.49,z,16,1,.62,STONE)
            self.box(-15,1.03,z,16,.18,.74,FLAX)
            self.box(-21,3.4,z,.62,6.8,.62,OAK)
            self.box(-21,6.54,z,.92,.54,.92,HIDE)
        self.box(-21,6.92,4,.7,.52,8,OAK)
        for i in range(5):
            self.box(-21,2.2+i*.57,4,.45,.53,5.8,OAK)
        for z in (2,6):
            self.pole((-21,4.6,z),(-21,7.2,z),.1,ROPE)
        for z in (1,7):
            for x in (-17,-9):
                self.pole((x,1,z),(-13,6.53,z),.35)
                self.box(x,1.4,z,1.15,.6,1.12,STONE)
            self.box(-13,6.5,z,2,.76,.84,HIDE)
        self.pole((-13,6,8),(-13,6,-7),.4,INK)
        for i in range(4):
            self.box(0,1-.27*i,-5.55+.81*i,7.5,.31,.88,STONE)
        for x in (-4,4):
            self.pole((x,2.5,-5.55),(x,1.65,-3.1),.17,STONE)
            for i in range(3):
                self.box(x,1.7-.43*i,-5.55+1.22*i,.38,1.76,.38,STONE)
        for x in (-14,-6.5,1,8.5,16):
            for k in range(3):
                self.box(x,9.38+.37*k,-6,1.1+k*.85,.35,1+.56*k,HIDE if k!=1 else BRASS)
        for x in (-9,10):
            self.pole((x,10.9,-4.85),(x,6.65,-4.85),.07,INK)
            self.loft([(x,y,-4.85,r,r) for y,r in ((4.8,.38),(5.25,.76),(6,.76),(6.55,.42))],LANTERN)
            for y in (4.75,6.58):
                self.loft([(x,y,-4.85,.44,.44),(x,y+.14,-4.85,.44,.44)],BRASS)
            self.pole((x,4.76,-4.85),(x,4,-4.85),.13,BRASS)
        for x in (-2.7,1.4):
            self.box(x,1.36,6,3.9,.25,2.36,OAK)
            for a in (-1.62,1.62):
                for b in (5.15,6.85):
                    self.box(x+a,.68,b,.29,1.36,.29,OAK)
            for j in range(3):
                self.box(x+.17*j,1.64+j*.31,6,2.5,.28,1.64,FLAX if j==2 else HIDE)
        for i in range(6):
            self.pole((-6,.46+.72*(i//3),12+i%3),(4,.46+.72*(i//3),12+i%3),.42,OAK)
        # 수리청 바깥마당의 낮은 석축과 돌난간, 대문 앞 계단
        for i in range(12):
            for j in range(5):
                self.box(-5+i*3.87,.11,20+j*3.9,3.83,.26,3.86,STONE)
        # 앞뜰의 목재 보관대와 계측용 돌 수조
        for a in (-3,4):
            self.box(a,.6,24,.65,.75,4.2,OAK)
        for k in range(5):
            self.pole((-4,1.21+.6*(k//3),23+k%3),(5,1.21+.6*(k//3),23+k%3),.39,HIDE)
        self.box(.5,.74,32,9,1,4,STONE)
        self.box(.5,1.26,32,8.5,.1,3.5,WATER)
        for z in (30,34):
            self.box(.5,1.39,z,9.4,.44,.45,STONE)
        for x in (-4,5):
            self.box(x,1.39,32,.45,.44,4,STONE)
        for j in range(4):
            self.box(30,.86-j*.23,38.87+j*.85,12,.29,.9,STONE)
        for x in (23.5,36.5):
            self.box(x,1.3,40,1.5,2.6,1.5,STONE)
            self.box(x,2.7,40,1.9,.32,1.9,OAK)
            self.loft([(x,3,40,.6,.6),(x,4,40,.82,.82),(x,4.5,40,.35,.35)],MADDER)
            self.box(x,4.62,40,1.4,.18,1.4,OAK)
        # 열린 목재 작업대와 차양.
        for x in (12,17,22):
            self.box(x,.44,8,4.3,.85,5,STONE)
            for j in range(6):
                self.pole((x-1.5+j*.6,.94,6),(x-1.5+j*.6,.94,10),.21,OAK)
            for j in range(3):
                self.box(x,1.34+j*.45,8,3.7,.41,2.48,HIDE if j%2 else OAK)
        for x in (12,24):
            for z in (4,12):
                self.box(x,3.1,z,.42,6.2,.42,OAK)
            self.box(x,6,8,.48,.45,9,OAK)
        for z in (4,12):
            self.box(18,6,z,13,.46,.5,HIDE)
        for x in range(12,25,2):
            self.box(x,6.43,8,.22,.22,9,OAK)
        for x in (10,16,22):
            self.grid([[(x+i,6.82-.36*math.sin(i*math.pi/6),z) for i in range(7)]
                       for z in (12.6,3.4)],SAND)

    def wheel(self):
        for z in (2.2,5.8):
            for i in range(24):
                a,b=math.tau*i/24,math.tau*(i+1)/24
                def rim(t,r):
                    return (-13+r*math.cos(t),6+r*math.sin(t),z)
                if i%2==0:
                    self.pole((-13,6,z),rim(a,5.34),.155,OAK)
                for r in (4.65,5.36):
                    self.pole(rim(a,r),rim(b,r),.22,HIDE)
                self.pole(rim(a,4.53),rim(a,5.51),.13,OAK)
                if z==2.2:
                    self.grid([[(x,y,t) for t in (2.15,5.85)] for x,y,_ in (rim(a,4.6),rim(a,5.89))],OAK)
                    self.grid([[(x,y,t) for t in (5.85,2.15)] for x,y,_ in (rim(a,4.6),rim(a,5.89))],OAK)
                    self.pole(rim(a,5.74),(*rim(a,5.74)[:2],5.8),.127,ROPE)
            self.loft([(-13,6,z-.4,1,1),(-13,6,z+.4,1,1)],HIDE,axis=2,sides=12)

    def stall_lights(self,offset,front):
        for x in (-offset,offset):
            self.pole((x,4.88,front),(x,5.65,front),.045,HIDE)
            self.loft([(x,y,front,r,r) for y,r in
                       ((3.68,.23),(3.93,.47),(4.56,.47),(4.83,.23))],LANTERN,sides=8)
            for y in (3.65,4.86):
                self.loft([(x,y+h,front,.26,.26) for h in (-.06,.06)],BRASS,sides=8)
            self.pole((x,3.28,front),(x,3.61,front),.065,MADDER)

    def booth(self,kind,cloth):
        self.stall_lights(3.37,2.13)
        for x in (-4,4):
            for z in (-2,2):
                self.pole((x,0,z),(x,5.7,z),.12)
            self.pole((x,5.45,-2),(x,5.45,2),.12)
        roof=[[(x,5.5+.54*(x/4.5)**2+.48*(1-(z/2.55)**2)+.052*math.cos(x*4),z)
               for x in np.linspace(-4.5,4.5,13)] for z in np.linspace(2.55,-2.55,7)]
        self.grid(roof,cloth)
        self.grid([[(a,b-.04,c) for a,b,c in reversed(r)] for r in roof],FLAX)
        self.grid([[(x,y-.5-.13*(i%2),z) for i,(x,y,z) in enumerate(roof[0])],roof[0]],BORDER)
        self.box(0,1,1.1,7.5,1.75,1.9,COUNTER)
        self.box(0,1.95,1.1,7.9,.21,2.2,OAK)
        for h in (.23,1.73):
            self.box(0,h,1.1,7.64,.18,2,HIDE)
        for x in (-3.7,3.7):
            self.box(x,.98,2.07,.18,1.8,.15,HIDE)
        for j in range(3):
            x=(j-1)*2.44
            tile=(BLUE,JADE,MADDER)[(kind+j)%3]
            if kind==0:
                for k in range(3):
                    self.loft([(x-1.1,2.36+.52*(k//2),.65+k%2*.68,.3,.3),
                               (x+1.1,2.36+.52*(k//2),.65+k%2*.68,.3,.3)],tile,0,6)
                self.box(x,3.25,-1.93,2.15,4.42,.08,tile)
            elif kind==1:
                for k in (-1,1):
                    r=.47+.06*(j+k)
                    self.loft([(x+.53*k,2.06+r*y,1.1,r*s,r*s) for y,s in
                               ((0,.7),(1,1),(1.65,.43),(2,.51))],(CLAY,JADE,BRASS)[j],sides=7)
            else:
                self.box(x,2.26,1,2.28,.4,1.73,OAK)
                self.loft([(x,2.45,1,1,.76),(x,2.76,1,.74,.53),(x,3,1,.14,.13)],
                          (BRASS,MADDER,FLAX)[j],sides=8)

    def caravan(self):
        # 주점 앞 두 동 사이를 비우고 짐수레와 비단 꾸러미, 목상자를 둔다.
        self.box(32,1.53,211,5.8,.32,3.3,OAK)
        self.pole((32,1.35,208.7),(32,1.35,213.3),.18,INK)
        for side in (-1,1):
            z=211+side*1.94
            self.pole((24,.24,211+side),(31,1.46,211+side),.13,HIDE)
            for j in range(16):
                a=j*math.tau/16
                def rim(t):
                    return (32+1.29*math.cos(t),1.35+1.29*math.sin(t),z)
                self.pole(rim(a),rim(a+math.tau/16),.13,OAK)
                if j%2==0:
                    self.pole((32,1.35,z),rim(a),.073,HIDE)
            self.loft([(32,1.35,z-.26,.29,.29),(32,1.35,z+.26,.29,.29)],BRASS,2)
            for j in range(3):
                self.box(32,1.83+.31*j,211+side*1.55,5.7,.25,.13,HIDE)
            for x in (29.3,32,34.7):
                self.box(x,2.14,211+side*1.64,.16,1.38,.16,OAK)
        for x,y,z in [(30.4,1.7,211),(32.5,1.7,211),(36,0,216),(38.1,0,216),
                      (37,1.65,216),(36,0,218),(22,0,206),(22,0,208),(24.1,0,206)]:
            self.box(x,y+.8,z,1.94,1.6,1.85,HIDE)
            for side in (-1,1):
                self.box(x+side*.71,y+.82,z,.16,1.64,1.98,ROPE)
                self.box(x,y+.81+side*.66,z,2,.16,1.91,OAK)
            self.pole((x-.68,y+.18,z+.96),(x+.68,y+1.44,z+.96),.095,OAK)
        for j,tile in enumerate((MADDER,BLUE,JADE)):
            self.loft([(33.8,2.25+j*.56,211,.38,1.16),(34.7,2.25+j*.56,211,.38,1.16)],tile,0)

    def annex(self,x,z):
        # 넓은 기단과 돌계단. 위층은 아래층보다 한 칸 안쪽에 둔다.
        self.box(x,.55,z,41,1.7,25,STONE)
        self.box(x,1.53,z,41.6,.42,25.6,HIDE)
        for step in range(5):
            self.box(x,1.65-.37*step,z+13.1+.66*step,9,.42,.75,STONE)
        for side in (-1,1):
            for h in (2,3.55):
                self.box(x+side*12.5,h,z+12,15.8,.3,.32,OAK)
            for j in range(7):
                self.box(x+side*(4.8+2.55*j),2.65,z+12,.38,2,.38,STONE)
        for level,(floor,top,a,d) in enumerate(((1.74,10,16,8),(12,19.5,14.7,7.25))):
            self.box(x,(floor+top)/2,z,2*a,top-floor,2*d,OAK)
            if level:
                self.box(x,floor-.9,z,a*2,2,d*2,OAK)
            for side in (-1,1):
                face=z+side*(d+.1)
                for j in range(-3,4):
                    mid=x+j*a*2/7
                    door=(not level and j==0) or abs(j)==3
                    bottom=floor if door else floor+1.65
                    head=top-1.75
                    self.grid([[(mid+u*a*.122,y,face) for u in (-side,side)]
                               for y in (bottom,head)],DOOR if door else SCREEN)
                    self.box(mid,head+.55,face,2*a/7-.18,.96,.21,JADE)
                    for k in (-1,1):
                        self.box(mid+k*a*.12,(bottom+head)/2,face,.21,head-bottom,.3,HIDE)
                    if not door:
                        self.box(mid,bottom,face,a*.25,.25,.36,HIDE)
                        self.box(mid,(bottom+head)/2,face,.17,head-bottom,.24,OAK)
                for j in range(8):
                    px=x+a*(2*j/7-1)
                    self.box(px,(floor+top)/2,face,.42,top-floor,.58,HIDE)
                    self.box(px,top-1,face+side*.25,.6,.5,.36,BRASS)
                for j in (-1,0,1):
                    self.grid([[(x+side*(a+.12),y,z+d*(j*.61-u*.22)) for u in (-side,side)]
                               for y in (floor+1.7,top-1.8)],SCREEN)
                for j in (-1,-.34,.34,1):
                    px=x+j*(a+1.25)
                    pz=z+side*(d+2.15)
                    self.box(px,(top+floor)/2,pz,.65,top-floor,.65,HIDE)
                    self.box(px,floor+.39,pz,.99,.8,.99,STONE)
                    for k,material in enumerate((OAK,BRASS,JADE)):
                        self.box(px,top-1.08+k*.37,pz,1.1+.64*k,.38,.9+.36*k,material)
                self.box(x,top-.36,z+side*(d+2.1),2*a+4,.56,.62,OAK)
            # 사방 처마와 위로 휘는 내림마루.
            for side in (-1,1):
                for along in (True,False):
                    rows=[]
                    for t in (0,.25,.55,.8,1):
                        w=a-.55+4.6*t
                        depth=d-.4+4.55*t
                        rows.append([(x+u*w if along else x+side*w,
                                      top+2.4*(1-t)**1.5+1.38*t*u**6,
                                      z+side*depth if along else z-u*depth)
                                     for u in np.linspace(side,-side,13)])
                    self.tiled_roof(rows)
                    self.grid([rows[-1],[(px,y-.4,pz) for px,y,pz in rows[-1]]],HIDE)
                    for r,s in zip(rows,rows[1:]):
                        self.pole(r[0],s[0],.22,RIDGE)
            if level:
                for side in (-1,1):
                    rows=[[(x+u*(a-1.2),top+2.25+5.8*(1-t)**1.45+1.4*u**8,z+side*t*d)
                           for u in np.linspace(side,-side,17)] for t in np.linspace(0,1,7)]
                    self.tiled_roof(rows)
                    for col in (0,-1):
                        edge=[row[col] for row in rows]
                        self.grid([edge,[(px,top+1.95,pz) for px,_,pz in edge]],HIDE)
                        for r,s in zip(edge,edge[1:]):
                            self.pole(r,s,.24,RIDGE)
                    self.pole((x,top+8.1,z),(x+side*10,top+8.2,z),.38,RIDGE)
                    self.pole((x+side*10,top+8.2,z),(x+side*13.6,top+9.5,z),.38,RIDGE)
                    self.pole((x+side*13.6,top+9.5,z),(x+side*14,top+10.6,z),.31,BRASS)

    def build(self,studio,crew):
        self.stall()
        self.stall_lights(4.3,2.45)
        verts=np.asarray(self.vertices,'<f4')
        verts[:,:3]+=(117,0,165)
        groups=[verts]
        faces=[np.asarray(self.indices,'<u4')]
        total=len(verts)
        # 시장 안쪽, 동쪽 광장, 남쪽 골목, 남동쪽 마당 순서다.
        sites=[(137,180,0),(126,182,0),(140,168,0),
               (157,163,0),(168,163,0),(179,163,0),(190,163,0),
               (156,176,0),(167,176,0),(180,176,0),(191,176,0),
               (131,201,1),(135,212,1),(133,223,1),(131,234,1),
               (154,201,0),(165,201,0),(176,201,0),(154,214,1),
               (154,225,1),(168,221,0),(179,221,0)]
        # 건업과 동일하게 게임이 불러온 주민 재질을 사용한다.
        crowd=[]
        for j,(x,z,turn) in enumerate(sites+[(117,165,0)]):
            for k,(a,b) in enumerate([((j%3-1)*1.47,-.76),((1.6,-1.3,.4,-2.1)[j%4],3.7+j%3*.43),
                                       ((-1 if j%2==0 else 1)*2.75,4.9)]):
                if k==2 and j%3==1:
                    continue
                dx,dz=(b,-a) if turn else (a,b)
                angle=turn*math.pi/2+(math.pi if k else 0)+(j%5-2)*.16
                crowd.append((x+dx,z+dz,angle,j+5*k))
        crowd.extend([(141,193,1,1),(151,187,-1,5),(165,191,2,4),(142,207,1,7),
                      (147,217,2,8),(178,192,-2,9),(-220,-72,3,4),(-206,-67,1,7),
                      (-211,-48,2,6),(-195,-54,3,8)])
        crowd.extend([(27,208,0,0),(30,214,3,1),(35,207,0,2),(23,214,0,2)])
        people=harbor.Wharf(crew)
        for x,z,angle,j in crowd:
            people.person(x,0,z,(harbor.RED,harbor.TILE,harbor.CLOTH)[j%3],math.cos(angle)<0)
        block=np.asarray(people.vertices,'<f4')
        block[:,:3]/=100
        groups.append(block)
        faces.append(np.asarray(people.indices,'<u4')+total)
        total+=len(block)
        yard=Bazaar()
        yard.caravan()
        x=165
        # 북문 동쪽 팔각탑과 남쪽 계단
        z=-439
        yard.box(x,.62,z,47,1.6,47,STONE)
        yard.box(x,1.52,z,48,.38,48,SLATE)
        for step in range(5):
            yard.box(x,.15*(5-step),z+24.5+step,10,.3*(5-step),1.1,STONE)
        with np.load(studio[1]/'baota.npz') as tower:
            block=tower['v']
            block[:,:3]=block[:,:3]*2.12+(x,1.66,z)
            yard.indices.extend(tower['i']+len(yard.vertices))
            yard.vertices.extend(block)
        for x in (-68,16):
            yard.annex(x,-99)
        # 북문 큰길을 비우고 양옆 돌받침 위에 등롱을 단다.
        for x in (-46,-7):
            for z in (-476,-444):
                yard.box(x,.72,z,2.7,1.6,2.7,STONE)
                yard.box(x,4,z,.58,7,.58,OAK)
                yard.box(x,7.5,z,2.5,.38,2.5,HIDE)
                yard.loft([(x,y,z,r,r) for y,r in ((7.7,.86),(8.5,1.25),(10,1.25),(10.7,.86))],LANTERN)
                yard.box(x,10.95,z,3,.48,3,SLATE)
        groups.append(np.asarray(yard.vertices,'<f4'))
        faces.append(np.asarray(yard.indices,'<u4')+total)
        total+=len(yard.vertices)
        for j,(x,z,turn) in enumerate(sites+[(-222,-82,0)]):
            piece=Bazaar()
            if j==len(sites):
                piece.workshop()
                with tempfile.TemporaryDirectory() as folder:
                    tmp=Path(folder)
                    cloth_sheet().save(tmp/'surface.png')
                    wheel=Bazaar()
                    wheel.wheel()
                    np.savez(tmp/'in.npz',v=piece.vertices,i=piece.indices,w=wheel.vertices,k=wheel.indices)
                    subprocess.run([studio[0],'-b','--factory-startup','--python-exit-code','1',
                                    '-P',Path(__file__).with_name('changan_studio.py'),'--',
                                    tmp,studio[1]],check=True)
                    with np.load(tmp/'out.npz') as detail:
                        piece.indices.extend(detail['i']+len(piece.vertices))
                        piece.vertices.extend(detail['v'])
            else:
                piece.booth((j+j//4)%3,(ROOF,INDIGO,SAND,GREEN,SAND)[j%5])
            block=np.asarray(piece.vertices,'<f4')
            if turn:
                for a in (0,3,8):
                    block[:,a],block[:,a+2]=block[:,a+2].copy(),-block[:,a].copy()
            block[:,:3]+=(x,0,z)
            groups.append(block)
            faces.append(np.asarray(piece.indices,'<u4')+total)
            total+=len(block)
        camel=Bazaar()
        camel.camel()
        herd=[(127,167.5,1),(148,173,.94),(156,188,1),(163,186,.88),(143,229,.96),
              (30,204,1.06),(28,217,.98)]
        for x,z,scale in herd:
            animal=np.asarray(camel.vertices,'<f4')
            animal[:,:3]=animal[:,:3]*scale+(x,0,z)
            groups.append(np.array([[x,0,z,0,1,0,0,0,1,0,0,scale]],'<f4'))
            groups.append(animal)
            faces.append(np.asarray(camel.indices,'<u4')+total+1)
            total+=len(animal)+1
        wheel=Bazaar()
        wheel.wheel()
        rim=np.asarray(wheel.vertices,'<f4')
        rim[:,:3]+=(-222,0,-82)
        groups.append(rim)
        faces.append(np.asarray(wheel.indices,'<u4')+total)
        # 면이 참조하지 않는 마지막 정점에 회전축과 회전 부분의 길이를 기록한다.
        groups.append(np.array([[-235,6,-78,0,1,0,len(herd),len(animal),1,0,0,len(rim)]],'<f4'))
        verts=np.concatenate(groups)
        verts[:,1]+=.15
        verts[:,:3]*=100
        return verts,np.concatenate(faces)


def housing_blocks():
    # 원본 장안 민가의 용마루, 지붕, 기단, 벽체와 덧처마를 한 채로 옮긴다.
    cottage=(2125,2126,2132,2137)
    narrow=(149,155,158,163)
    terrace=(271,272,274,275)
    upper=(2158,2161,2173,2177)
    gallery=(2242,2243,2249,2253,2255,2256)
    broad=(425,427,429,431)
    court=(2213,2218,2223,2230)
    for j,z in enumerate(range(-337,-106,23)):
        yield (cottage,gallery,narrow)[j%3],217+(j%3)*1.5,z,(0,-1,0)[j%3],(.99,.91,.81)[j%3]
    for j,(x,z) in enumerate([(176,-303),(195,-298),(179,-231),(200,-214),(180,-190),(197,-167)]):
        yield (cottage,gallery)[j%2],x,z,0,.88
    for j,x in enumerate((-405,-340,-277,-210,-146,-84,30,100,165,222)):
        if x==165:
            continue
        if j in (5,6):
            side=1 if j==5 else -1
            yield gallery,x+side*13,-418,side,1.14
            yield upper if side==1 else broad,x-side*9,-450,0,1
            yield narrow,x+side*13,-459,side,1
            yield cottage,x-side*10,-428,0,1
        elif j%3==1:
            yield terrace,x,-463,0,1
            yield gallery,x-17,-433,1,1
            yield upper,x+17,-426,-1,1.08
            yield narrow,x-5,-403,2,1
        elif j%3==2:
            yield broad,x-15,-458,1,1
            yield cottage,x+12,-451,0,1
            yield court,x+15,-423,0,.94
            yield upper,x-12,-409,2,1
        else:
            yield terrace,x-16,-451,1,.95
            yield upper,x+9,-467,0,1
            yield gallery,x+13,-437,-1,1.06
            yield narrow,x-5,-406,2,1.08


def add_market(model,bazaar,studio,crew):
    sec=cover.sections(model)
    va,ia,pa=[sec[k][0] for k in (cover.VERTICES,cover.INDICES,cover.PARTS)]
    vp,stride,n=cover.buffers(model,*sec[cover.VERTICES],16,lambda _,s,n:(s,n),1)[0]
    ip,width,count=cover.buffers(model,*sec[cover.INDICES],12,lambda n,b,_:(b//8,n),4)[0]
    part=pa+7*56
    if (stride,n,width,count,struct.unpack_from('<4I',model,part+40))!=(48,141348,4,259293,(141340,8,259275,18)):
        raise ValueError('장안 민가의 마지막 장식면 배치가 다름')
    v,i=bazaar.build(studio,crew)
    assert np.isfinite(v).all() and i.max()<len(v)
    data=bytearray(model)
    # 장안 수로변과 시장 남동쪽의 민가만 연결된 부재 단위로 비운다.
    xyz=np.ndarray((n,3),'<f4',model,vp,(stride,4))
    faces=np.frombuffer(data,'<u4',count,ip).reshape(-1,3)
    labels,lo,hi=components(xyz,faces)
    x,_,z=((lo+hi)*.5).T
    removed=((x>-245)&(x<-200)&(z>-108)&(z<-57))|((x>147)&(x<183)&(z>196)&(z<227))
    removed|=(x>-220)&(x<-175)&(z>-57)&(z<-15)
    # 수로 쪽 끝집의 벽체, 지붕, 용마루를 같은 비율로 줄여 둑 안에 맞춘다.
    end_house=(x>-175)&(x<-155)&(z>-39)&(z<-29)
    end_house|=(x>-175)&(x<-155)&(z>-26)&(z<-16)
    edge=end_house[labels]
    moved=np.ndarray((n,3),'<f4',data,vp,(stride,4))
    moved[edge,0]=-17500+(moved[edge,0]+17500)*.55
    del moved
    # 외곽 난간은 민가의 두 번째 정점 묶음에 있다.
    rail_at,rail_stride,rail_n=cover.buffers(model,*sec[cover.VERTICES],16,lambda _,s,n:(s,n),1)[1]
    rail=np.ndarray((rail_n,3),'<f4',data,rail_at,(rail_stride,4))
    rail[(rail[:,2]<-17700)&(rail[:,2]>-18500)&(rail[:,0]>-16500)&(rail[:,0]<10200),2]-=REAR_COURT*100
    del rail
    removed|=(x>20)&(x<40)&(z>199)&(z<224)
    # 확장한 해자와 접하는 기존 뒷골목 한 구획을 비운다.
    removed|=(x>-160)&(x<103)&(z>-257)&(z<-181)
    drop=removed[labels[faces[:,0]]]
    faces[drop]=faces[drop,:1]
    del faces
    # 원래 뜰의 여섯 면은 마지막 흙 무늬 칸에 남긴다.
    uv=np.ndarray((8,2),'<f4',data,vp+(n-8)*stride+24,(stride,4))
    uv[:]=.75+.25*uv
    del uv
    bounds=model.index(b'GM1G')+28
    struct.pack_into('<f',data,bounds,float(v[:,2].min()))
    return append_buildings(model,data,labels,lo,hi,v,i,housing_blocks())


def append_buildings(model,data,labels,lo,hi,v,i,blocks):
    sec=cover.sections(model)
    va,ia,pa=[sec[k][0] for k in (cover.VERTICES,cover.INDICES,cover.PARTS)]
    vp,stride,n=cover.buffers(model,*sec[cover.VERTICES],16,lambda _,s,n:(s,n),1)[0]
    ip,width,count=cover.buffers(model,*sec[cover.INDICES],12,lambda n,b,_:(b//8,n),4)[0]
    # 원래 재질별로 새 부재를 붙여 계절별 기와와 야간 창호를 그대로 사용한다.
    source=np.ndarray((n,12),'<f4',model,vp)
    original=np.frombuffer(model,'<u4',count,ip).reshape(-1,3)
    part_table=np.ndarray((8,14),'<u4',data,pa)
    groups=[[] for _ in part_table]
    face_labels=labels[original[:,0]]
    owners=np.searchsorted(part_table[:,12]+part_table[:,13],np.arange(len(original))*3,side='right')
    for pieces,cx,cz,turn,scale in blocks:
        center=(lo[list(pieces)].min(0)+hi[list(pieces)].max(0))*50
        center[1]=0
        for label in pieces:
            selected=np.flatnonzero(face_labels==label)
            ids,local=np.unique(original[selected],return_inverse=True)
            block=source[ids].copy()
            block[:,:3]=(block[:,:3]-center)*scale
            angle = turn * np.pi / 2
            c, s = np.cos(angle), np.sin(angle)
            for k in (0,3,8):
                block[:,[k,k+2]] = block[:,[k,k+2]] @ [[c,-s],[s,c]]
            block[:,:3]+=(cx*100,0,cz*100)
            groups[owners[selected[0]]].append((block,local.ravel().astype('<u4')))
    groups[7].append((v,i))
    vertices=[]
    indices=[]
    nv=ni=0
    for row,extras in zip(part_table,groups):
        start,length,first,num=map(int,row[10:14])
        vertices.append(bytes(data[vp+start*stride:vp+(start+length)*stride]))
        base=np.frombuffer(data,'<u4',num,ip+first*width)
        indices.append((base+(nv-start)).tobytes())
        del base
        row[10:14]=nv,length,ni,num
        nv+=length
        ni+=num
        for block,local in extras:
            vertices.append(block.tobytes())
            indices.append((local+nv).tobytes())
            row[11]+=len(block)
            row[13]+=len(local)
            nv+=len(block)
            ni+=len(local)
    del part_table,row
    vb,ib=b''.join(vertices),b''.join(indices)
    dv,di=(nv-n)*stride,(ni-count)*width
    for at,extra in ((8,dv+di),(model.index(b'GM1G')+8,dv+di),
                     (va-8,dv),(va+8,nv-n),(ia-8,di),(ia,ni-count)):
        struct.pack_into('<I',data,at,u32(data,at)+extra)
    data[ip:ip+count*width]=ib
    data[vp:vp+n*stride]=vb
    print("민가 포함 정점 수",nv)
    return bytes(data)


def build(files,folder,original,output,blender):
    if original.resolve()==output.resolve():
        raise ValueError('건업 원본과 다른 출력 폴더를 지정하세요')
    game=pack.source(files,folder)[-1]
    records={u32(r,36):r for r in pack.records((original/'root.records').read_bytes(),0)}
    game.index.update(records)
    append=stage.Append(game)
    append.data=bytearray((original/'stage.data').read_bytes())
    if append.data[-8:]!=b'JYQUAY03':
        raise ValueError('건업 부두가 포함된 시험판이 필요합니다')
    footer=append.data[-104:]
    del append.data[-104:]
    game.tails[stage.DATA_FILE]=(0,append.data)
    lists=stage.TextureLists(game,append)
    model=name_key('changan/bazaar')
    bazaar=Bazaar()
    output.parent.mkdir(parents=True,exist_ok=True)
    subprocess.run([blender,'-b','--factory-startup','--python-exit-code','1',
                    '-P',Path(__file__).with_name('changan_baota.py'),'--',
                    Path.home()/'Downloads/source',output.parent.resolve()],check=True)
    crew=[]
    for key in (0x46290F54,0x4D8E4473,0xF7C343F0):
        data=game.load(key)
        alpha=Image.frombytes("RGBA",(256,128),data[pack.G1T_HEAD:],"bcn",7).getchannel("A")
        crew.append(np.asarray(alpha)[:64,:64]>=128)
    append.put(model,add_market(game.load(HOUSES),bazaar,(blender,output.parent.resolve()),crew),HOUSES)
    placement=name_key('scene20/5')
    # 북문 옆 깃발과 경비 인원은 외성과 별도의 배치 기록이다.
    posts=bytearray(game.load(placement))
    at=u32(posts,8)
    moved=[]
    for _ in range(u32(posts,16)):
        kind=u32(posts,at+20)
        if kind in (0x3FEB1C01,0xB7BADC22) and u32(posts,at+36)==0x27D889E5:
            pos=at+28+12*u32(posts,at+24)
            x,_,z=struct.unpack_from('<3f',posts,pos)
            if 1800<x<2500 and -53500<z<-53000:
                struct.pack_into('<f',posts,pos+8,z-EXTENSION*100)
                moved.append(kind)
        at+=(u32(posts,at+8)+3)&~3
    if sorted(moved)!=[0x3FEB1C01,0xB7BADC22]:
        raise ValueError('장안 북문 경비 위치가 다름')
    append.put(placement,bytes(posts),placement)
    # 장안 전용 모형으로 분리해 다른 도시의 외성과 지면을 보존한다.
    expanded={HOUSES:model}
    for key,name in ((OUTER_WALL,'wall'),(GROUND,'ground'),*((k,f'palace/{k:08x}') for k in PALACES)):
        body=bytearray(game.load(key))
        sec=cover.sections(body)
        for offset,stride,count in cover.buffers(body,*sec[cover.VERTICES],16,lambda _,s,n:(s,n),1):
            coords=np.ndarray((count,3),'<f4',body,offset,(stride,4))
            # 북문과 모서리 누각을 통째로 옮기고 양옆 직선 구간에서 이어 붙인다.
            z=coords[:,2]
            if key==OUTER_WALL:
                z[z<-33000]-=EXTENSION*100
            elif key==GROUND:
                z[z<-42000]-=EXTENSION*100
                moat=(coords[:,0]>=-16400)&(coords[:,0]<=11100)&(z<-17500)&(z>-19000)
                z[moat]-=REAR_COURT*100
                z[(coords[:,0]>11000)&(coords[:,0]<11100)&(z<-20300)&(z>-20600)]-=REAR_COURT*70
            else:
                # 정전 뒤 회랑의 직선부를 늘리고 후전과 뒤쪽 성벽은 함께 옮긴다.
                flank=(coords[:,0]<-8900)|(coords[:,0]>3800)
                shift=np.where(flank,np.clip((-z-4400)/3900,0,1),z<-7400)
                z-=REAR_COURT*100*shift
        bounds=body.index(b'GM1G')+28
        struct.pack_into('<f',body,bounds,struct.unpack_from('<f',body,bounds)[0]-(REAR_COURT if key in PALACES else EXTENSION)*100)
        expanded[key]=name_key('changan/'+name)
        append.put(expanded[key],bytes(body),key)
    template=game.load(stage.W07)
    for season in (stage.BASE,stage.WINTER):
        scene=name_key(f'scene20/{season}')
        data=game.load(scene)
        if season==stage.BASE:
            changes={pos:expanded[u32(data,pos)] for at,_,_,kind in stage.scene_records(data)
                     if kind==cover.OBJECT for pos,_,_,field in stage.fields(data,at)
                     if field==cover.OBJECT_MODEL and u32(data,pos) in expanded}
            assert set(changes.values())==set(expanded.values())
            data=stage.patched(data,changes)
        name=f'changan/textiles/{season}'
        sheet=cloth_sheet(output.parent/'baota.npz' if season==stage.WINTER else None)
        picture=bytearray(template[:pack.G1T_HEAD])
        settings=bc.BC7EncSettings.from_profile('alpha_fast')
        for level in range(9):
            size=1024>>level
            mip=sheet.resize((size,size),Image.Resampling.LANCZOS)
            picture.extend(bc.compress_blocks_bc7(bc.RGBASurface(mip.tobytes(),size,size),settings))
        append.put(name_key(name),bytes(picture),stage.W07)
        original_color=lists.color(u32(data,stage.materials(data)[COURT]))
        append.put(scene,lists.recolor(data,data,name,{original_color:name_key(name)}),scene)
    append.build()
    records.update({u32(r,36):r for r in append.added})
    game.index.update(records)
    for key,(contents,_) in append.contents.items():
        if game.load(key)!=contents:
            raise ValueError(f'장안 재검사 실패 {key:08X}')
    output.mkdir(parents=True,exist_ok=True)
    # 장안 무대의 민가 원점은 (2600,0,-15500)이다.
    append.data.extend(struct.pack('<6f8s',-19600,280,-23400,-12900,60,-20200,b'CAWORK01'))
    append.data.extend(footer)
    (output/'stage.data').write_bytes(append.data)
    (output/'root.records').write_bytes(pack.join_records(records.values()))
    print('장안 기록',len(append.added),'추가 용량',len(append.data)-(original/'stage.data').stat().st_size)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for arg in ('files','folder','original','output'):
        parser.add_argument(arg,type=Path)
    parser.add_argument("--blender",default="C:/Program Files/Blender Foundation/Blender 5.1/blender.exe")
    build(**vars(parser.parse_args()))
