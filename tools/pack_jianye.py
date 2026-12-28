"""건업 전용 수변 무대. 원본 3판의 모드 묶음을 별도 폴더에 복제해 건업만 바꾼다.

python tools/pack_jianye.py <3판 files> <원본 게임> <기존 모드 폴더> <새 모드 폴더>
추가 의존성 ispc_texcomp. 좌표 한 칸은 원본 모형의 100단위다.
"""
import argparse
import math
import shutil
import struct
from pathlib import Path

import ispc_texcomp as bc
import numpy as np
from PIL import Image

import bigcity_cover as cover
import pack_bigcity as pack
import pack_bigcity_stage as stage
from pack_bigcity import u32
from pack_bigcity_stage import name_key

HOUSES, WALL = 0x03F9FEE2, 0xFD6EE861
HARBOR = name_key("jianye/shipyard")
# 기존 민가의 앞뜰 장식 두 장이 쓰는 독립 재질. 다른 도시에는 원래 목록을 남긴다.
COURT = 0xDEFC1410
WATER, OAK, PINE, IRON, STONE, CLOTH, RED, TILE = range(8)
SAIL, ROOF = 9, 10


def surfaces(template, winter):
    """강물과 자재에 같은 높이장을 써서 색, 반사, 법선, 가림 그림을 맞춘다."""
    rng = np.random.default_rng(44)
    y, x = np.mgrid[:512, :1024]
    waves = np.zeros(x.shape)
    for width, height, weight in [(8, 14, .6), (19, 80, .42), (52, 240, .24)]:
        noise = rng.normal(size=(height, width)).astype('f')
        waves += weight * np.asarray(Image.fromarray(noise).resize((1024, 512), Image.Resampling.BICUBIC))
    waves += .21 * np.sin(y * .58 + np.sin(x / 42) * 3 + waves)
    light = waves * 8 + np.maximum(waves - 1, 0)**2 * 14
    pixels = np.full((1024, 1024, 4), 255, np.uint8)
    pixels[:512, :, :3] = np.clip([49, 83, 85] + light[:, :, None], 0, 255)
    height = np.zeros((1024, 1024))
    height[:512] = waves * .76
    packed = np.zeros_like(pixels)
    packed[:, :, 3] = 191
    packed[:512, :, 3] = np.clip(110 - waves * 9, 80, 145)
    colors = [(64, 39, 25), (85, 63, 44), (36, 37, 41), (99, 94, 86),
              (145, 132, 105), (127, 34, 19), (34, 38, 50), (255, 192, 75)]
    for j, color in enumerate(colors):
        band = slice(512+j*64,576+j*64)
        grain = rng.normal(0, 4, (64, 1024)) + rng.normal(0, 6, (64, 1))
        if j in (0,1):
            v,u = np.mgrid[:64,:1024]
            bend = v+.84*np.sin(u*.041+v*.13)+2*np.sin(.013*u+v*.14)
            scars = np.zeros_like(bend)
            for cx,cy in ((80,24),(305,41),(612,29),(840,21)):
                radius = np.hypot((u-cx)*.33,v-cy)
                bend += (v-cy)*1.8*np.exp(-radius*.14)
                scars -= (32+14*np.cos(radius*2))*np.exp(-radius*.18)
            for _ in range(45):
                cx,cy = rng.uniform(0,1024),rng.uniform(9,54)
                scars -= 38*np.exp(-((bend-cy)/.69)**2-((u-cx)/rng.uniform(15,78))**2)
            grain = (6*np.sin(bend*1.39)+5*np.sin(bend*3.3+u*.02)
                     + scars + grain*.45 + 9*np.sin(.027*u+.38*bend))
            grain += 12*np.exp(-((v-15)/2)**2)-24*np.exp(-((v-50)/3)**2)
        if j in (4,5):
            v,u = np.mgrid[:64,:1024]
            grain = grain*.65+4*np.sin(u*1.2)+3*np.sin(v*2.5)+6*np.cos(.1*u+v*.32)
            grain -= 19*(u%91<3)+12*(v%22<2)
        if j == 3:
            grain = rng.normal(0, 9, grain.shape)
        if j == 6:
            grain = 10 * np.cos(np.arange(1024) * np.pi / 12)[None, :] + grain * .25
        pixels[band, :, :3] = np.clip(grain[:, :, None] + color, 0, 255)
        if j==7:
            colors_crew=[(26,21,26),(49,42,46),(233,175,122),(86,79,90),(222,204,162),
                         (56,153,128),(167,69,51),(109,44,42),(82,119,176),(51,67,113),
                         (124,152,117),(57,94,88)]
            for k,rgb in enumerate(colors_crew):
                pixels[band,k*64:(k+1)*64,:3]=rgb
            pixels[band,768:,:3]=(216,65,26)
        height[band] = grain * (.04 if j in (0,1,6) else .024)
        packed[band, :, 3] = np.clip((133 if j == 2 else 202) - grain, 0, 255)
    # 재료마다 왼쪽에 가려진 면, 오른쪽에 눈을 받는 면을 둔다.
    # 마지막 줄은 주민과 등롱 전용이라 축소하지 않는다.
    for layer in (pixels,packed,height):
        half=(layer[512:960,::2].astype(float)+layer[512:960,1::2])*.5
        layer[512:960,:512]=half
        layer[512:960,512:]=half
    if winter:
        pixels[:512,:,:3]=np.clip([39,58,76]+light[:,:,None]*.82,0,255)
        v,u=np.mgrid[:64,:512]
        for material in (OAK,PINE,STONE,CLOTH,RED,TILE):
            area=np.s_[512+(material-1)*64:512+material*64,512:]
            drift=np.zeros_like(u,dtype=float)
            for nx,ny,weight in [(9,4,.55),(41,13,.28),(125,41,.17)]:
                field=Image.fromarray(rng.normal(size=(ny,nx)).astype('f'))
                drift+=weight*np.array(field.resize((512,64),Image.Resampling.BICUBIC))
            # 길 한가운데도 잔설을 남기고 두 갈래로 밟힌 자국을 낸다.
            if material==OAK:
                # 갑판 전체를 한 장으로 칠한다. 뱃전과 양 끝에 흩날린 눈이 남는다.
                edge=abs(v-32)/25
                tip=abs(u-256)/247
                depth=.08+.72*edge**2+.45*tip**5+.27*drift
                depth-=.24*np.exp(-((u-193)/19)**2-((v-32)/10)**2)
            elif material==CLOTH:
                depth=.98-1.3*(abs(v-32)/24)**2+.23*drift
            elif material==PINE:
                cross=(u-256)/256
                track=cross+.055*np.sin(v*.1)+.04*drift
                wear=np.exp(-((track+.19)/.14)**2)+.85*np.exp(-((track-.16)/.18)**2)
                depth=.54+.58*abs(cross)**2-.39*wear+.38*drift
                depth+=.12*np.cos((v-8)*np.pi/3)+rng.normal(0,.047,u.shape)
            else:
                depth=.92+.32*drift-.29*(np.abs(v-32)/32)**3
            cover=np.clip(depth,0,1)
            tint=drift*9+height[area]*13+rng.normal(0,2,u.shape)
            snow=np.array([205,214,224])+tint[:,:,None]
            base=pixels[area][:,:,:3]
            base[:]=np.clip(base+(snow-base)*cover[:,:,None],0,255)
            height[area]=height[area]*(1-.74*cover)+cover*(.48+.13*drift)
            packed[area][:,:,3]=(1-cover)*packed[area][:,:,3]+cover*228
        # 화로 숯불은 쇠 재질의 오른쪽 절반에서만 켠다.
        pixels[640:704,512:,:3]=[245,88,22]
    # 돛과 기와는 각각 한 장으로 이어진 전용 영역을 쓴다.
    v,u=np.mgrid[:256,:512]
    s,t=(u-16)/480,(v-16)/224
    cloud=np.zeros_like(s)
    for nx,ny,gain in [(12,7,1),(43,21,.45),(128,64,.22)]:
        field=Image.fromarray(rng.normal(size=(ny,nx)).astype('f'))
        cloud+=gain*np.asarray(field.resize((512,256),Image.Resampling.BICUBIC))
    # 올 사이로 드러나는 염색 편차와 폭마다 겹쳐 꿰맨 솔기, 살대 밑 그늘.
    warp=u+.85*np.sin(t*15+s*6)+cloud*.16
    weave=np.sin(warp*2.5)+np.sin(v*2.76+.28*cloud)
    seam=(warp-16+40)%80-40
    stitch=np.exp(-(seam/1.3)**2)
    fold=np.sin(np.pi*((v-16)%28)/28)
    wrinkle=np.sin(57*s+3*np.sin(6*t)+cloud*.65)*(1-fold)**2
    hem=np.clip((abs(s-.5)-.477)*52,0,1)
    linen=(cloud*5+weave*3+wrinkle*9+16*fold-21*(1-fold)**4
           -stitch*22+10*np.exp(-((seam-2)/1.5)**2)-hem*32)
    # 살대와 밧줄 자리에는 때가 남고, 펼쳐진 폭의 가운데는 햇볕에 바랜다.
    worn=cloud+.38*np.sin(13*s+3*t)+.22*np.cos(29*t-11*s)
    tide=np.clip((.32-t+.053*worn)*4,0,1)
    cord=np.exp(-((abs(s-.5)-.30)/.012)**2)
    dirt=12*cord+14*(1-fold)**3+32*tide+16*np.maximum(-worn-.52,0)
    linen+=9*worn+11*fold*np.maximum(worn,0)-dirt
    # 두 군데에 색이 조금 다른 삼베를 덧대고 가장자리만 꿰맨다.
    for cx,cy,angle,shade in [(.31,.19,.11,-23),(.755,.56,-.08,17)]:
        dx,dy=s-cx,t-cy
        edge=np.maximum(abs(dx+angle*dy)-.059,abs(dy-angle*dx)-.05)+.002*cloud
        linen+=shade*(edge<0)-25*np.exp(-(edge/.004)**2)
    color=[152,130,96]+linen[:,:,None]-tide[:,:,None]*[3,9,14]
    pixels[:256,512:,:3]=np.clip(color,0,255)
    height[:256,512:]=.026*weave+.08*wrinkle+.12*stitch+.32*fold
    packed[:256,512:,3]=225
    # 청회색 기와. 한 폭에 수키와 24줄과 암키와의 겹친 턱을 맞춘다.
    ridge=(.5+.5*np.cos(2*np.pi*24*s))**3
    lap=(t*10+.018*cloud)%1
    lip=np.exp(-((lap-.93)/.055)**2)
    shadow=np.exp(-(lap/.12)**2)
    glaze=cloud*3+ridge*20+lip*14-shadow*17+5*lap
    ice=np.clip(.65+.22*cloud-.46*ridge-.3*t,0,1) if winter else np.zeros_like(s)
    tile=[40,50,65]+glaze[:,:,None]
    pixels[256:512,512:,:3]=np.clip(tile+([211,222,231]-tile)*ice[:,:,None],0,255)
    height[256:512,512:]=(.6*ridge+.14*lip-.12*shadow+.17*lap)*(1-.6*ice)
    packed[256:512,512:,3]=164+ice*62
    dy, dx = np.gradient(height)
    norm = np.stack((-dx, -dy, np.ones_like(dx)), axis=2)
    norm /= np.linalg.norm(norm, axis=2, keepdims=True)
    normal = np.full_like(pixels, 255)
    normal[:, :, :3] = np.rint((norm + 1) * 127.5)
    shade = np.clip(250 + 58 * np.minimum(height, 0), 175, 255)
    shade[:512] = 255
    ao = np.full_like(pixels, 255)
    ao[:, :, :3] = shade[:, :, None]
    for channel, image in enumerate((pixels, packed, normal, ao)):
        if channel==0:
            # 수면 쪽으로 사라지는 거품의 명암. 옆의 창병과 회랑 영역을 피한다.
            rng=np.random.default_rng(441)
            grain=np.zeros((64,64))
            for size,weight in ((6,.48),(16,.32),(40,.20)):
                grid=Image.fromarray(rng.standard_normal((size,size)).astype('f'))
                grain+=weight*np.asarray(grid.resize((64,64),Image.Resampling.BICUBIC))
            t=np.linspace(0,1,64)[None,:]
            crest=np.exp(-((t-.37+.10*grain)/.25)**2)
            bubbles=1-np.exp(-((grain-.12)/.18)**2)
            foam=np.clip((crest*(.95+.54*grain)+.34*bubbles*(1-t))*(1-t**3),0,1)
            image[960:,256:320,:3]=[53,78,97]+foam[:,:,None]*[202,177,158]
        else:
            image[960:,256:320]=[128,128,255,255] if channel==2 else image[960,256]
        # 누선 회랑의 판재. 밤에만 횃불 아래쪽을 밝히는 전용 구역이다.
        image[960:,320:704]=image[576:640,576:960]
        settings = bc.BC7EncSettings.from_profile("alpha_fast" if channel == 1 else "fast")
        img = Image.fromarray(image)
        data = bytearray(template[:pack.G1T_HEAD])
        for level in range(9):
            size = 1024 >> level
            mip = img.resize((size, size), Image.Resampling.LANCZOS)
            if channel == 2 and level:
                v = np.asarray(mip, dtype=float)[:, :, :3] - 127.5
                n = v / np.linalg.norm(v, axis=2, keepdims=True)
                mip = Image.fromarray(np.rint((n + 1) * 127.5).astype('uint8')).convert('RGBA')
            data.extend(bc.compress_blocks_bc7(bc.RGBASurface(mip.tobytes(), size, size), settings))
        if len(data) != len(template):
            raise ValueError("건업 재질의 축소 단계 크기가 원본과 다름")
        yield bytes(data)


class Wharf:
    def __init__(self, crew):
        self.crew = crew
        self.vertices = []
        self.indices = []
        self.ferry = False
        self.foam=[]

    def waterline(self,rows,kind=0):
        # 뱃전의 실제 단면을 수면에서 잘라 양현의 윤곽을 따라 거품을 띄운다.
        for side in (1,-1):
            line=[]
            for row in rows:
                half=row[::side][:len(row)//2]
                for a,b in zip(half,half[1:]):
                    if a[1]>=-1.1>=b[1]:
                        line.append(a+(-1.1-a[1])/(b[1]-a[1])*(b-a))
                        break
            mid=(rows[0][0]+rows[0][-1]+rows[-1][0]+rows[-1][-1])*.25
            normals=np.cross(np.gradient(line,axis=0),(0,1,0))
            normals/=np.linalg.norm(normals,axis=1,keepdims=True)
            if np.dot(line[len(line)//2]-mid,normals[len(line)//2])<0:
                normals=-normals
            ribs=[]
            for j in range(4*(len(line)-1)+1):
                k=min(j//4,len(line)-2)
                t=j*.25-k
                p=line[k]*(1-t)+line[k+1]*t
                n=normals[k]*(1-t)+normals[k+1]*t
                taper=min(1,j/5,(4*(len(line)-1)-j)/5)
                ribs.append((p+n*.46,p+n*(.46+1.85*taper)))
            self.crest_strip(ribs,kind)

    def crest_strip(self,ribs,kind):
        # 첫 점은 띠 식별자, 둘째 점은 길이 방향 무늬의 시작 칸이다.
        for j,(a,b) in enumerate(zip(ribs,ribs[1:])):
            for p,u in ((a[0],302),(a[1],260+j%12),(b[1],314),(b[0],260)):
                self.foam.append((p[0]*100,-104.,p[2]*100,0,1,0,u/1024,(970+12*kind)/1024,1,0,0,1))

    def face(self, points, color, both=False, snow=False, sheet=None):
        p = np.array(points, float)
        along, across = p[1]-p[0], p[-1]-p[0]
        normal = np.cross(along, across)
        normal /= np.linalg.norm(normal)
        tangent = along / np.linalg.norm(along)
        lo, hi = ((0.012, 0.488) if color == WATER else
                  (0.5 + (color-0.8)/16, 0.5 + (color-0.2)/16))
        start = len(self.vertices)
        right = .99 if color == WATER else min(.99,.01+np.linalg.norm(along)/26)
        left = .01 if color == WATER else .01+(1-right)*((start*.61803399)%1)
        right += left-.01
        if color==WATER:
            right=.488
        elif color in (SAIL,ROOF):
            a,b,c,d=sheet
            left,right=(528+480*a)/1024,(528+480*b)/1024
            row=16 if color==SAIL else 272
            lo,hi=(row+224*c)/1024,(row+224*d)/1024
        elif color==8:
            left,right=.81,.96
        elif color!=WATER:
            if sheet is not None:
                a,b,c,d=sheet
                left,right=.02+.96*a,.02+.96*b
                lo,hi=((512+(color-1)*64+8+48*q)/1024 for q in (c,d))
            elif isinstance(snow,tuple):
                left,right,row=snow
                # 여러 판에 걸쳐 눈무늬를 이어 붙인다. 진행 방향을 번갈아 경계가 맞게 한다.
                row=-row if along[0] else row
                strip=row%16
                strip=min(strip,15-strip)
                lo=(576+8+6*strip)/1024
                hi=lo+6/1024
                if row%16>=8:
                    lo,hi=hi,lo
                shift=.08*math.sin(row*.28)+.045*math.sin(row*.83)
                scale=.84+.08*math.cos(row*.41)
                left,right=(.5+(t-.5)*scale+shift*.55 for t in (left,right))
                if (row//8)%2:
                    left,right=1-left,1-right
            elif snow and color==OAK:
                lo,hi=520/1024,527/1024
            offset=.5 if snow else 0
            left,right=offset+.5*left,offset+.5*right
        for pos, uv in zip(p, [(left,lo), (right,lo), (right,hi), (left,hi)]):
            self.vertices.append((* (pos * 100), *normal, *uv, *tangent, 1))
        for j in range(1, len(p)-1):
            self.indices.extend((start, start+j, start+j+1))
            if both:
                self.indices.extend((start, start+j+1, start+j))

    def beam(self, a, b, width, height, color, snow=False, caps=(True,True)):
        axis = np.subtract(b, a, dtype=float)
        axis /= np.linalg.norm(axis)
        side = np.cross(axis, (0, 1, 0) if abs(axis[1]) < .99 else (0, 0, 1))
        side /= np.linalg.norm(side)
        up = np.cross(side, axis) * (height / 2)
        side *= width / 2
        corners = [-side-up, side-up, side+up, up-side]
        for i, u in enumerate(corners):
            v = corners[(i+1) % 4]
            corners_face = [a+u, b+u, b+v, a+v]
            if a[1] == b[1] == -.21 and a[0] == b[0] and i!=2:
                corners_face = corners_face[1:] + corners_face[:1]
            self.face(corners_face,color,snow=snow if i==2 and abs(axis[1])<.98 else False)
        if caps[0] or self.ferry:
            self.face([a+v for v in corners], color)
        if caps[1] or self.ferry:
            self.face([b+v for v in reversed(corners)],color,snow=snow if axis[1]>.98 else False)

    def person(self,x,y,z,coat,lift=False):
        # 원작 주민의 첫 자세에서 불투명한 구간만 그린다. 색은 실행 중 주민 재질에서 온다.
        slot = {RED:0,TILE:1,CLOTH:2,IRON:3}[coat]
        mask = self.crew[slot]
        foot = np.where(mask)[0].max()+1
        scale=.057 if slot==3 else .074
        spans={}
        for row,line in enumerate(mask):
            edges = np.flatnonzero(np.diff(np.r_[False,line,False]))
            for left,right in edges.reshape(-1,2):
                # 윗줄과 같은 폭인 구간은 아랫변만 연장한다.
                last,index=spans.get((left,right),(-2,0))
                if not self.ferry and last==row-1:
                    for i in (index,index+1):
                        v=self.vertices[i]
                        self.vertices[i]=(*v[:1],(y+(foot-row-1)*scale)*100,*v[2:7],(961+row)/1024,*v[8:])
                    spans[left,right]=row,index
                    continue
                start=len(self.vertices)
                spans[left,right]=row,start
                for u,v in ((left,row+1),(right,row+1),(right,row),(left,row)):
                    d=(u-32)*(-scale if lift else scale)
                    self.vertices.append(((x+.87*d)*100,(y+(foot-v)*scale)*100,(z-.493*d)*100,
                                          .493,0,.87,(slot*64+u)/1024,(960+v)/1024,.87,0,-.493,1))
                self.indices.extend(start+i for i in (0,1,2,0,2,3,2,1,0,3,2,0))

    def lantern(self,x,y,z):
        rings=[(-.93,.045,PINE),(-.65,.09,8),(-.56,.145,OAK),(-.49,.2,RED),
               (-.37,.32,RED),(-.19,.4,8),(.19,.4,8),(.37,.32,RED),
               (.49,.2,RED),(.57,.18,OAK),(.62,.08,OAK)]
        if not self.ferry:
            # 등롱의 둘레를 공유하되 종이와 나무의 경계는 분리한다.
            prev=None
            for low,high in zip(rings,rings[1:]):
                for ring in (low,high):
                    if prev==(ring,low[2]):
                        continue
                    prev=ring,low[2]
                    for j in range(13):
                        a=j*math.pi/6
                        c,s=math.cos(a),math.sin(a)
                        u=.81+.15*j/12 if low[2]==8 else .12+.05*j/12
                        v=.5+(low[2]-.5+.26*ring[0])/16
                        self.vertices.append(((x+ring[1]*c)*100,(y+ring[0])*100,(z+ring[1]*s)*100,
                                              c,0,s,u,v,-s,0,c,1))
                for i in range(len(self.vertices)-26,len(self.vertices)-14):
                    self.indices.extend(i+j for j in (0,13,14,0,14,1,14,13,0,1,14,0))
            return
        for i in range(12):
            def edge(r,j):
                angle=math.pi*j/6
                return x+r[1]*math.cos(angle), y+r[0], z+r[1]*math.sin(angle)
            for low,high in zip(rings,rings[1:]):
                self.face([edge(low,i),edge(high,i),edge(high,i+1),edge(low,i+1)],low[2],True)

    def oar(self, origin, direction, reach=1):
        # 원형 자루에서 납작한 물갈퀴까지 타원 단면을 잇는다.
        axis=np.asarray(direction,float)
        axis/=np.linalg.norm(axis)
        across=np.cross((0,1,0),axis)
        across/=np.linalg.norm(across)
        normal=np.cross(axis,across)
        rings=[]
        for d,w,h in [(0,.06,.06),(.08,.11,.11),(3.3,.085,.085),(3.55,.12,.085),
                      (3.92,.265,.08),(4.55,.32,.07),(5.13,.31,.055),
                      (5.36,.24,.045),(5.48,.14,.035),(5.53,.012,.012)]:
            rings.append([origin+axis*d*reach+across*w*math.cos(i*math.pi/4)+normal*h*math.sin(i*math.pi/4)
                          for i in range(8)])
        for j,(a,b) in enumerate(zip(rings,rings[1:])):
            for i in range(8):
                self.face([a[i-1],b[i-1],b[i],a[i]],PINE if j>=3 else OAK,True)
        for ring,color in ((rings[0],OAK),(rings[-1],PINE)):
            for i in (1,3,5):
                self.face([ring[0],ring[i],ring[i+1],ring[i+2]],color,True)

    def lamp_post(self,x,y,z,side):
        self.beam((x,y,z),(x,y+3.85,z),.21,.21,OAK)
        self.beam((x,y+3.62,z-.22*side),(x,y+3.62,z+1.25*side),.17,.18,PINE)
        self.beam((x,y+2.95,z),(x,y+3.62,z+.62*side),.11,.11,OAK)
        self.beam((x,y+3.62,z+side),(x,y+3.33,z+side),.05,.05,IRON)
        self.lantern(x,y+2.73,z+side)

    def tower_ship(self,x,z):
        """선체 길이 56, 폭 16.8. 수면을 기준으로 누각과 돛도 함께 키운다."""
        first=len(self.vertices)
        beam=self.beam
        def point(s,y,w=0):
            return (x+w,y,z-s)
        # 넓은 선미에서 선수로 좁아지는 외판과 갑판
        rows=[]
        for s,w,h,depth in [(-17,4.7,3.6,.42),(-13,5.1,3.1,3.6),(-9,5.7,2.8,5.8),
                            (-5,6,2.8,6.4),(0,6,2.8,6.4),(4,5.9,2.8,6.3),
                            (8,5.55,3.35,5.9),(12,4.85,4.25,4.8),(16,3.3,4.85,1.6),(18,2,5,.42)]:
            row=[point(s,h-depth*d,w*u) for u,d in
                 ((-1,0),(-.96,.44),(-.76,.8),(-.46,1),(.46,1),(.76,.8),(.96,.44),(1,0))]
            if not rows or s==18:
                for k in range(3):
                    self.face([row[k],row[k+1],row[-2-k],row[-1-k]],OAK,True)
            if rows:
                prev=rows[-1]
                for k in range(7):
                    self.face([prev[k],row[k],row[k+1],prev[k+1]],OAK,True)
                for k in (0,7):
                    for i in range(5):
                        a,b=divmod(i,3)
                        m=k+a*(1 if k==0 else -1)
                        n=m+(1 if k==0 else -1)
                        p,q=[np.add(r[m],np.subtract(r[n],r[m])*b/3) for r in (prev,row)]
                        # 금속 띠 오른쪽 절반은 겨울 야간 조명 전용이다.
                        beam(p,q,.19 if i==0 else .085,.24 if i==0 else .075,IRON if i==0 else PINE)
                for i in range(16):
                    strip=[np.add(r[0],np.subtract(r[-1],r[0])*u/16)
                           for r,u in ((prev,i+.99),(row,i+.99),(row,i),(prev,i))]
                    self.face(strip,PINE,True,snow=True,sheet=(len(rows)/10-.1,len(rows)/10,i/16,(i+1)/16))
            rows.append(row)
        # 양측의 낮은 방패판, 접어 세운 현문과 노
        for side in (-1,1):
            k=0 if side<0 else -1
            for j in (1,2,5,6,7):
                a,b=rows[j][k],rows[j+1][k]
                beam(np.add(a,(0,.27,0)),np.add(b,(0,.27,0)),.23,.54,OAK)
                for i in (0,.5):
                    p=np.add(a,(0,.78,0))+np.subtract(b,a)*i
                    beam(p,p+np.subtract(b,a)*.33,.25,.5,OAK,snow=True)
            for i in range(6):
                s=1.6+i*.47
                beam(point(s,-1,side*6),point(s,2.91,side*6),.44,.23,PINE)
            for s in (1.3,4.22):
                beam(point(s,-.8,side*6.1),point(s,3.26,side*6.1),.32,.34,IRON)
            for i in range(4):
                self.oar(point(5.15+i*1.26,1.1,side*4.85),(side,-.29,.45),reach=1.15)
            for s in (-9.2,-4,1):
                beam(point(s,2.8,side*4.45),point(s,5.35,side*4.45),.26,.26,PINE)
        # 아래층 통로를 가운데 남기고 이층 총안과 옥상 여장을 둘러친다.
        for s in (-7.6,-.55):
            beam(point(s-1.42,4),point(s+1.42,4),8.8,2.4,OAK)
        for base,half,width in ((5.4,5.65,5.25),(9,3.65,3.25)):
            beam(point(-4-half,base-.19),point(-4+half,base-.19),2*width,.36,OAK)
            for i in range(10):
                w=width*((i+.5)/5-1)
                beam(point(-4-half,base,w),point(-4+half,base,w),width*.199,.14,PINE,snow=True)
                for j,(u,v) in enumerate(((0,i),(1,i),(1,i+1),(0,i+1))):
                    index=len(self.vertices)-16+j
                    vert=self.vertices[index]
                    self.vertices[index]=(*vert[:6],(328+368*u)/1024,(964+5.6*v)/1024,*vert[8:])
            for side in (-1,1):
                for a,b in ((point(-4-half,base,side*width),point(-4+half,base,side*width)),
                            (point(-4+side*half,base,-width),point(-4+side*half,base,width))):
                    step=np.subtract(b,a)/7
                    beam(np.add(a,(0,-.23,0)),np.add(b,(0,-.23,0)),.29,.26,IRON)
                    height=.6 if base<8 else .27
                    beam(np.add(a,(0,height/2,0)),np.add(b,(0,height/2,0)),.22,height,OAK)
                    for i in range(7):
                        p=a+step*(i+.15)+(0,height*1.5,0)
                        beam(p,p+step*.7,.24,height,PINE,snow=True)
        for y,h in ((6.24,1.56),(8.22,.88)):
            beam(point(-7.4,y),point(-.6,y),6,h,OAK)
        for i in range(5):
            s=-7.07+i*1.535
            beam(point(s,7.4,3),point(s,7.4,-3),.66,.76,OAK)
            w=-2.72+i*1.36
            beam(point(-7.4,7.4,w),point(-.6,7.4,w),.56,.76,OAK)

        # 기울어진 앞돛대와 본돛대, 걷어 묶은 돛과 줄사다리
        beam(point(-11,3),point(-14.5,15),.24,.24,PINE)
        beam(point(3,2.8),point(3,25),.24,.24,PINE)
        beam(point(-13.8,12.6),point(3,23),.064,.064,OAK)
        for s,y,w,drop in ((-13.8,12.6,4.5,3.8),(3,14,5.2,5.6),(3,20,4,3.8)):
            beam(point(s,y,-w),point(s,y,w),.32,.27,PINE,snow=True)
            def cloth(u,t):
                fold=math.sin(math.pi*4*t)**2
                sag=(1-u*u)*(.23+.48*t)
                return point(s-.15-.23*fold-.76*(1-u*u)*math.sin(math.pi*t),
                             y-.05-drop*t-sag*t,w*u*(1-.09*t))
            for j in range(16):
                a,b=j/16,(j+1)/16
                for i in range(12):
                    l,r=i/6-1,(i+1)/6-1
                    self.face([cloth(l,a),cloth(r,a),cloth(r,b),cloth(l,b)],SAIL,True,
                              sheet=(i/12,(i+1)/12,a,b))
                    if j%4==3:
                        beam(cloth(l,b),cloth(r,b),.079,.079,OAK,caps=(i==0,i==11))
                for side in (-1,1):
                    beam(cloth(side,a),cloth(side,b),.062,.062,OAK,caps=(j==0,j==15))
            for side in (-1,1):
                beam(point(s,y,side*w),point(s if s>0 else -14.25,y+1.4),.069,.069,OAK)
                beam(point(s,y,side*w),point(4 if s>0 else -12,3.16,side*5),.055,.055,IRON)
        for side in (-1,1):
            a=point(3,19.8)
            for w in (3.55,5.2):
                beam(a,point(7,3.25,side*w),.065,.065,OAK)
            for i in range(1,10):
                t=i/10
                beam(point(3+4*t,19.8-16.55*t,side*3.55*t),
                     point(3+4*t,19.8-16.55*t,side*5.2*t),.075,.075,PINE)
        for i in range(3):
            r=.52+.14*i
            beam(point(3,21+i*.18),point(3,21.18+i*.18),r,r,OAK,snow=i==2)

        # 선미가 화면 왼쪽으로 잘리지 않도록 잔교 쪽으로 살짝 돌린다.
        c,s=math.cos(.24),math.sin(.24)
        transform=np.array([[c,0,s],[0,1,0],[-s,0,c]]) @ np.diag([1.4,1.4,1.6])
        pivot=np.array([x,-1.1,z])*100
        mesh=np.array(self.vertices[first:])
        mesh[:,:3]=(mesh[:,:3]-pivot) @ transform.T+pivot
        for vectors,matrix in ((mesh[:,3:6],np.linalg.inv(transform)),(mesh[:,8:11],transform.T)):
            vectors[:]=vectors @ matrix
            vectors/=np.linalg.norm(vectors,axis=1,keepdims=True)
        self.vertices[first:]=mesh.tolist()
        self.waterline((np.asarray(rows)-pivot/100) @ transform.T+pivot/100)
        # 병사는 다른 주민과 같은 크기로, 배를 돌린 뒤에도 화면을 향하게 놓는다.
        for side in (-1,1):
            for s,h,w,torch in (
                (-13,3.1,2.6,True),(-10.5,2.93,3.55,False),
                (6,3.08,3.35,False),(9,3.58,3,True),(12,4.25,2.4,False),
                (-8,5.47,4.28,True),(-4,5.47,4.28,False),(0,5.47,4.28,True),
                (-6.35,9.07,2.1,True),(-4,9.07,2.1,False),(-1.65,9.07,2.1,True)):
                px,py,pz=(transform @ np.array([side*w,h+1.1,-s]))+[x,-1.1,z]
                self.person(px,py,pz,IRON,side<0)
                if torch:
                    tx,tz=px+side*.17+.08,pz-side*.095+.14
                    beam((tx,py+1.53,tz),(tx,py+2.63,tz),.092,.092,OAK)
                    beam((tx,py+2.45,tz),(tx,py+2.72,tz),.21,.21,IRON)
                    for axis in ((.19,0),(0,.19)):
                        dx,dz=axis
                        self.face([(tx-dx,py+2.67,tz-dz),(tx+dx,py+2.67,tz+dz),
                                   (tx+.12+dx*.1,py+3.36,tz+.1*dz),(tx+.12-dx*.1,py+3.36,tz-.1*dz)],8,True)

    def ship(self, x, z, length, width, y, frame, rowing=False, hull_scale=1):
        """양 끝을 올린 용골과 늑골, 층별 외판."""
        rows = []
        for j in range(17):
            u = j / 8 - 1
            w = width * (1 - .91 * abs(u)**2.8) / 2
            h = y + 2.5*u**4
            row = [(x+u*length/2, h+dy, z+w*dz) for dz, dy in
                   [(-1, 4.6), (-.87, 2), (-.46, 0), (.46, 0), (.87, 2), (1, 4.6)]]
            for a, b in zip(row, row[1:]):
                self.beam(a, b, .36, .36, PINE if frame else OAK)
            if rows:
                last = rows[-1]
                for k in range(5):
                    if not frame or k in (1, 2, 3):
                        self.face([last[k], row[k], row[k+1], last[k+1]], OAK if k != 2 else PINE, True)
                for k in (0, 1, 4, 5):
                    self.beam(last[k], row[k], .39, .4, PINE if k in (0, 5) else OAK,snow=k in (0,5))
                if not frame:
                    self.face([last[0], row[0], row[5], last[5]], IRON, True)
                    # 각 늑골의 높이와 폭에 맞춰 양 끝까지 판재를 올린다.
                    n = 17 if width>10 else 15
                    def board(section,t):
                        left,right=section[0],section[5]
                        return (left[0],left[1]+.21,left[2]+(right[2]-left[2])*t/n)
                    for k in range(n):
                        lo,hi=k+.028,k+.972
                        self.face([board(last,hi),board(row,hi),board(row,lo),board(last,lo)],
                                  OAK,True,snow=True,sheet=((j-1)/16,j/16,hi/n,lo/n))
            rows.append(row)
        for row in (rows[0], rows[-1]):
            self.face([row[0], row[2], row[3], row[5]], OAK, True)
        if frame:
            for j in range(2, 16, 3):
                self.beam(rows[j][0], rows[j][-1], .34, .36, PINE)
        else:
            beam = self.beam
            sections=np.asarray(rows)
            sections[:,:,0]=x+(sections[:,:,0]-x)*hull_scale
            self.waterline(sections,int(rowing))
            high = length > 35
            mast=x-6.7 if high else x-4
            deck = y+4.65
            for side in (-1, 1):
                k = 0 if side < 0 else 5
                for j in range(16):
                    a, b = rows[j][k], rows[j+1][k]
                    for lift in (.53,1.16):
                        beam(np.add(a,(0,lift,0)),np.add(b,(0,lift,0)),.14,.14,OAK)
                    beam(a,np.add(a,(0,1.3,0)),.18,.18,PINE)
                    for dy in (1,2,3):
                        offset = (0,-dy,-side*.18*dy)
                        beam(np.add(a,offset),np.add(b,offset),.2,.17,OAK)
                # 돛대 버팀줄은 돛 뒤로, 양 끝의 줄은 윗살대 끝에서 뱃전으로 내린다.
                beam((mast,y+24,z),np.add(rows[(5 if high else 6)+2*side][0],(0,1,0)),.084,.084,IRON)
                tip=(mast+.6+side*(5.95 if high else 5),
                     y+(22 if high else 21)+side*1.25,z+side*(1.1 if high else 3.7))
                post=(2 if side<0 else 8) if high else (3 if side<0 else 9)
                beam(tip,np.add(rows[post][k],(0,1,0)),.09,.09,OAK)
                if not rowing:
                    for h in (.38,.68):
                        self.oar((x-6,deck+h,z+side*(width*.5+.14)),(1,0,0),reach=2)
                for j in (2,14):
                    px,py,pz=rows[j][k]
                    self.lamp_post(px,py+.12,pz,side)
            self.person(mast-3,deck+.17,z+2,TILE,True)
            self.person(x+1,deck+.17,z-2,RED)
            beam((mast,deck+2.35,z),(mast,deck+2.35,z+3),.19,.2,OAK)
            beam((mast,deck+1.95,z+2.7),(mast,deck+2.35,z+2.7),.06,.06,OAK)
            self.lantern(mast,deck+1.37,z+2.7)
            # 고물의 선실과 마루, 계단, 살창.
            for j in range(11):
                beam((x+3,deck+.33,z+(j-5)*.6),(x+11,deck+.33,z+(j-5)*.6),.58,.35,PINE)
            if high:
                for i in range(6):
                    beam((x+i*.55,deck+.36+i*.45,z-1.35),(x+i*.55,deck+.36+i*.45,z+1.35),.57,.42,PINE)
                beam((x+3,deck+1.58,z),(x+11,deck+1.58,z),5.6,2.25,OAK)
                beam((x+2,deck+2.8,z),(x+12,deck+2.8,z),7.5,.28,PINE)
                self.roof(x+7,z,deck+2.9,7,5,3.3)
                for side in (-1,1):
                    edge=z+side*3.6
                    for j in range(11):
                        beam((x+2+j,deck+2.8,edge),(x+2+j,deck+4,edge),.17,.16,OAK)
                    for h in (3.25,3.92):
                        beam((x+2,deck+h,edge),(x+12,deck+h,edge),.15,.15,PINE)
                    beam((x+3.5,deck+4.5,z+side*2.5),(x+10.5,deck+4.5,z+side*2.5),.2,3,IRON)
                    for j in range(15):
                        beam((x+3.5+j*.5,deck+3,z+side*2.66),(x+3.5+j*.5,deck+6,z+side*2.66),.13,.14,PINE)
                    for j in range(8):
                        beam((x+3+j,deck+1.6,z+side*2.82),(x+3.9+j,deck+1.6,z+side*2.82),.16,1.95,PINE)
            else:
                for j in range(14):
                    a, b = j*math.pi/14,(j+1)*math.pi/14
                    def arch(t, i):
                        return (x+i,deck+.45+3.2*math.sin(t),z+3.2*math.cos(t))
                    self.face([arch(a,3),arch(a,11),arch(b,11),arch(b,3)],CLOTH,True,
                              snow=True,sheet=(.22,.56,j/14,(j+1)/14))
                    for i in (3,5,7,9,11):
                        beam(arch(a,i),arch(b,i),.19,.19,OAK)
                for j in range(10):
                    beam((x+3,deck+.5,z-2.7+.6*j),(x+3,deck+1+.32*min(j,9-j),z-2.7+.6*j),.54,.15,PINE)
            beam((x+length*.48,y+6,z),(x+length*.56,y+1,z),.45,1.1,OAK)
            for i in range(6):
                beam((mast-7,deck+.31,z-1.5+i*.55),(mast-4,deck+.31,z-1.5+i*.55),.51,.29,PINE)
            for i in (mast-6.6,mast-4.4):
                beam((i,deck+.48,z-1.9),(i,deck+.48,z+1.6),.18,.12,IRON)
            for i in range(4):
                beam((mast-1+i*.6,deck+.46,z-1.26),(mast-1+i*.6,deck+.46,z+1.26),.56,.64,OAK)
            beam((mast,deck,z),(mast,y+26,z),.45,.46,OAK)
            for j in range(5):
                beam((mast,y+5.5+j*.17,z),(mast,y+5.61+j*.17,z),.65,.65,CLOTH)
            self.rig(mast,z,y+7,high,1,rowing)
            if not high:
                beam((x-10,deck,z),(x-10,y+7+18*.52,z),.28,.3,OAK)
                self.rig(x-10,z,y+7,False,.52,rowing)

    def rig(self, x, z, y, high, scale=1, rowing=False):
        beam = self.beam
        peak = (x,y+18*scale,z)
        def panel(t,u):
            # 펼친 돛과 걷은 돛은 살대 간격과 주름의 깊이를 달리한다.
            h = 1+14*t if high else 9+t*5
            fold = math.sin(math.pi*(t*8 % 1))
            span = (7.05-1.1*t) if high else 5
            belly = (1-u*u)*(1.6 if high else .72)+(.31 if high else .22)*fold*(1-.55*u*u)
            belly += .045*fold*math.sin(12*u+5*t)
            if rowing:
                # 윗살대는 고정하고 아래 살대를 내릴 수 있게 높이를 일정하게 나눈다.
                return (x+scale*(5*u+.6),y+scale*(10.4+3.6*t+1.25*u),z+scale*(belly+3.7*u))
            return (x+scale*(span*u+.6*t),y+scale*(h+u*1.25-.54*(1-u*u)),z+scale*(belly+u*(1.1 if high else 3.7)))
        # 이웃한 천 조각이 같은 정점에서 동일한 빛을 받도록 곡면의 접선을 구한다.
        grid=np.array([[panel(j/32,i/5-1) for i in range(11)] for j in range(33)])
        down,along=np.gradient(grid,axis=(0,1))
        normal=np.cross(along,down)
        normal/=np.linalg.norm(normal,axis=2,keepdims=True)
        along/=np.linalg.norm(along,axis=2,keepdims=True)
        for j in range(32):
            a,b=j/32,(j+1)/32
            for i in range(10):
                l,r=i/5-1,(i+1)/5-1
                self.face([grid[j,i],grid[j,i+1],grid[j+1,i+1],grid[j+1,i]],SAIL,True,
                          sheet=(i/10,(i+1)/10,a,b))
                for index,(row,col) in enumerate(((j,i),(j,i+1),(j+1,i+1),(j+1,i)),-4):
                    v=self.vertices[index]
                    self.vertices[index]=(*v[:3],*normal[row,col],*v[6:8],*along[row,col],1)
                if j%4==0 or j==31:
                    t = 1 if j==31 else a
                    beam(panel(t,l),panel(t,r),.116,.12,OAK,caps=(i==0,i==9))
            for u in (-1,-.6,.6,1):
                offset=(0,0,.065*scale)
                beam(np.add(panel(a,u),offset),np.add(panel(b,u),offset),.06,.06,OAK,caps=(j==0,j==31))
        for u in (-1,-.6,.6,1):
            beam(peak,panel(1,u),.08,.08,IRON)
        center=panel(1,0)
        beam((x,center[1],z),center,.27*scale,.29*scale,OAK)

    def roof(self, x, z, y, length, width, h):
        beam = self.beam
        span=length+4
        def roof_point(q,r,side):
            dx=q-span/2
            curl=max(0,abs(dx)-length/2)**2*(.11+.16*r)
            crown=.09*(.5+.5*math.cos(6*math.pi*q))**3
            return (x+dx,y+h+width*.38*(1-r)**2+curl+crown,z+side*r*(width/2+1))
        for side in (-1,1):
            for end in (-1,1):
                t = x+end*length/2
                e = z+side*width/2
                beam((t,y,e),(t,y+h,e),.38,.38,OAK)
                beam((t,y+h-1.5,e),(t-end*1.4,y+h,e),.27,.27,PINE)
                beam((t,y+h,e),(t,y+h+width*.32,z),.32,.32,RED)
            beam((x-length/2-1,y+h,z+side*width/2),(x+length/2+1,y+h,z+side*width/2),.4,.4,RED)
            for j in range(span):
                for i in range(12):
                    q=j+i/12
                    a=(j%8+i/12)/8
                    for k in range(6):
                        r,s=k/6,(k+1)/6
                        points=[roof_point(q,r,side),roof_point(q+1/12,r,side),
                                roof_point(q+1/12,s,side),roof_point(q,s,side)]
                        if side>0:
                            points=points[::-1]
                            r,s=s,r
                        self.face(points,ROOF,True,sheet=(a,a+1/96,r,s))
                beam(np.subtract(roof_point(j,1,side),(0,.21,0)),
                     np.subtract(roof_point(j+1,1,side),(0,.21,0)),.21,.26,OAK)
            for q in (0,span):
                for k in range(6):
                    beam(roof_point(q,k/6,side),roof_point(q,(k+1)/6,side),.28,.28,TILE,snow=True)
        for j in range(span):
            beam(roof_point(j,0,1),roof_point(j+1,0,1),.46,.46,TILE,snow=True)

    def pottery(self,x,y,z,size,color,bowl=False):
        # 옹기는 어깨를 넓히고 주둥이에 테를 두른다.
        profile = ([(0,.22),(.08,.24),(.34,.51),(.39,.51),(.39,.43),(.14,.19)]
                   if bowl else [(0,.35),(.15,.48),(.75,.58),(1.04,.45),
                                 (1.15,.25),(1.23,.32),(1.29,.32),(1.29,0.02)])
        for j, (a,b) in enumerate(zip(profile,profile[1:])):
            def edge(r,i):
                t=i*math.pi/5
                return (x+r[1]*size*math.cos(t),y+r[0]*size,z+r[1]*size*math.sin(t))
            for i in range(10):
                self.face([edge(a,i),edge(b,i),edge(b,i+1),edge(a,i+1)],
                          color if bowl or j<4 else RED,True)

    def riverside(self):
        beam=self.beam
        # 주점 바깥 술상과 긴 걸상. 둑과 건조장으로 이어지는 길은 비운다.
        for i,(x,z) in enumerate([(4,177),(14,179),(23,176),(61,174),(71,177)]):
            for dz,h,w in [(0,1.42,2.5),(-2,.71,.82),(2,.71,.82)]:
                for dx in (-1.87,1.87):
                    beam((x+dx,0,z+dz),(x+dx,h,z+dz),.26,w*.78,OAK)
                for j in range(3 if dz==0 else 1):
                    t=z+dz+(.82*(j-1) if dz==0 else 0)
                    beam((x-2.4,h,t),(x+2.4,h,t),.79,.18,PINE,snow=dz!=0)
            self.pottery(x+.6,1.51,z,.72,TILE)
            for dx,dz in [(-1.45,.49),(-.15,-.59),(1.6,.46)]:
                self.pottery(x+dx,1.51,z+dz,.69,CLOTH,True)
            self.person(x-3.1,0,z,(RED,CLOTH,TILE)[i%3],i%2)
            if i%2==0:
                self.person(x+2.97,0,z-.8,TILE,True)
            self.lamp_post(x+2.6,0,z+2.8,1)
        for x,z in [(8,174),(26,180),(65,171)]:
            for dx,dz,size in [(0,0,1.74),(1.92,.27,1.46),(.83,1.55,1.13)]:
                self.pottery(x+dx,0,z+dz,size,OAK)

        # 처진 포목 차양과 장식 띠, 매대와 품목별 상품.
        for i,(x,z) in enumerate([(101,179),(112,180),(124,178),(136,179),(151,168),(151,180)]):
            fabric=(RED,TILE,CLOTH,TILE,RED,CLOTH)[i]
            for dx in (-4,4):
                for dz in (-2.5,2.5):
                    beam((x+dx,0,z+dz),(x+dx,5.9,z+dz),.18,.18,OAK)
                beam((x+dx,5.6,z-2.8),(x+dx,5.6,z+2.8),.15,.17,PINE)
            for dz in (-2.5,2.5):
                beam((x-4.4,5.65,z+dz),(x+4.4,5.65,z+dz),.16,.19,OAK)
            for j in range(8):
                def corner(k,r):
                    u=k/4-1
                    return (x+4.45*u,5.8-.64*(1-u*u)+1.14*(1-abs(r)),z+3*r)
                for r in (-1,-.5,0,.5):
                    self.face([corner(j,r),corner(j+1,r),corner(j+1,r+.5),corner(j,r+.5)],
                              fabric,True,snow=True)
                a,b=corner(j,1),corner(j+1,1)
                self.face([a,b,np.add(b,(0,-.62,0)),np.add(a,(0,-.62,0))],
                          CLOTH if j in (0,7) else fabric,True)
            self.lantern(x-4,4.73,z+2.82)
            for dx in (-3,3):
                beam((x+dx,0,z+1.56),(x+dx,1.37,z+1.56),.24,1.6,OAK)
            beam((x-3.65,1.34,z+1.56),(x+3.65,1.34,z+1.56),2,.2,PINE)
            beam((x-3.6,.77,z+2.43),(x+3.6,.77,z+2.43),.13,.97,fabric)
            for j in range(5):
                cx=x+(j-2)*1.34
                if i%3==0:
                    self.pottery(cx,1.44,z+1.5,1-.17*(j%2),TILE if j%2 else OAK)
                elif i%3==1:
                    for k in range(2+j%2):
                        beam((cx,1.55+.23*k,z+.82),(cx,1.55+.23*k,z+2.36),
                             1.12,.21,(CLOTH,RED,TILE)[(j+k)%3])
                else:
                    self.pottery(cx,1.44,z+1.5,1.18,PINE,True)
                    for k in range(3):
                        self.pottery(cx+.29*math.cos(2.1*k),1.69,z+1.5+.29*math.sin(2.1*k),
                                     .38,RED if j%2 else CLOTH)
            self.person(x+.66,0,z-.24,(CLOTH,RED,TILE)[i%3])
            self.person(x-1.68,0,z+3.88,(TILE,CLOTH,RED)[i%3],True)

    def build(self):
        beam = self.beam
        self.face([(-500,-32,186),(-500,-32,425),(270,-32,425),(270,-32,186)], WATER)
        # 주민 보행면 y=0에 둑 마감과 잔교 윗면을 맞춘다.
        beam((-300,-9.55,187),(230,-9.55,187),1.9,19,STONE)
        for x in range(-300, 200, 5):
            beam((x,-.7,186.8),(x+4.98,-.7,186.8),2.4,1.4,STONE,snow=True)
            if -40 <= x < 0:
                beam((x,-.15,188.4),(x+4.98,-.15,188.4),.8,.38,OAK,snow=True)
        # 궁성 앞길 중심에서 조선소 쪽으로 이어지는 보행로는 노면과 같은 높이로 잇는다.
        for x, width, end in [(-21, 36, 355), (23, 52, 213), (52, 6, 240), (95, 7, 230), (-110, 12, 227), (135, 9, 222), (171, 9, 214)]:
            begin = 188
            for z in range(begin, end):
                count = math.ceil(width/10)
                for j in range(count):
                    start = x-width/2+j*width/count
                    beam((start+.02,-.21,z+.5),(start+width/count-.03,-.21,z+.5),
                         .92,.42,PINE,snow=(j/count,(j+1)/count,z+x))
            for sign in (-1,1):
                edge = x+sign*width/2
                beam((edge,-.45,begin), (edge,-.45,end), .65, .72, OAK)
                for z in range(189, end+1, 6):
                    if edge==-3 and z<213:
                        continue
                    beam((edge,-3,z), (edge,1.25,z), .83, .83, OAK,snow=True)
                    beam((edge,.7,z), (edge,1,z), .95, .95, IRON)
        # 두 잔교가 맞물리는 자리의 기둥 대신 낮은 이음목과 받침을 둔다.
        for z in range(188,212,6):
            beam((-3,-.16,z),(-3,-.16,z+5.98),.62,.38,OAK,snow=True)
            beam((-5,-.67,z+3),(-1,-.67,z+3),.55,.48,OAK)
        # 잔교 바깥 기둥에서 물 쪽으로 내민 등롱.
        for edge,side,ends in [(-39,-1,(195,219,243,267,291,315,339)),
                               (-3,1,(219,243,267,291,315,339)),
                               (-116,-1,(195,219)),(-104,1,(207,225)),
                               (49,-1,(219,237)),(55,1,(207,231)),
                               (91.5,-1,(195,219)),(98.5,1,(213,225)),
                               (130.5,-1,(201,219)),(175.5,1,(195,213))]:
            for z in ends:
                self.lamp_post(edge,1,z,side)
        for x in (-99,-81,-63,-45):
            self.lamp_post(x,.7,204,1)
        # 시장 앞 보행선이 잔교 옆으로 꺾이는 구간까지 판자 두 장씩 이어 깐다.
        for left,right,rows in ((98.5,130.5,16),(139.5,166.5,14)):
            for j in range(rows):
                z=188+j+.5
                middle=(left+right)*.5+(-1 if j%2 else 1)
                for start,end in ((left,middle),(middle,right)):
                    beam((start+.02,-.21,z),(end-.02,-.21,z),.93,.42,PINE,
                         snow=((start-left)/(right-left),(end-left)/(right-left),j))
            edge=188+rows
            beam((left,-.45,edge),(right,-.45,edge),.65,.72,OAK)
            for j in range(4,int(right-left),6 if rows==16 else 8):
                beam((left+j,-3,edge),(left+j,.9,edge),.83,.83,OAK,snow=True)
        # 공방 앞 작은 잔교와 큰길 사이를 둑을 따라 연결한다.
        for x in range(-104,-39):
            for z in (188,196):
                beam((x+.5,-.21,z),(x+.5,-.21,z+7.97),.94,.42,PINE,snow=((z-188)/16,(z-180)/16,x))
        beam((-104,-.45,204),(-39,-.45,204),.65,.72,OAK)
        for x in range(-101,-39,6):
            beam((x,-3,204),(x,1.25,204),.83,.83,OAK,snow=True)
        for x in range(3,46,4):
            beam((x,.41,194), (x,.41,210), .9, .8, OAK)
            for side in (-1,1):
                beam((x,.55,202+side*7), (x,3.75,202+side*4.8), .56,.6,PINE)
        self.ship(24,202,44,12,.85,True)
        self.ship(22,237,39,11,-2.32,False)
        self.ship(73,215,31,9,-2.32,False)
        self.ship(-79,219,31,9,-2.32,False)
        for x,z,coat,raised in [(10,211,RED,True),(26,211,CLOTH,False),(46,202,TILE,True)]:
            self.person(x,0,z,coat,raised)
        self.person(37,0,185,RED)
        # 건조대 양 끝의 목재 인양틀
        for x in (4, 43):
            for z in (194,210):
                beam((x,0,z),(x,15,z),.72,.72,OAK)
                beam((x,10,z),(x,14,202+(z-202)*.58),.45,.45,PINE)
            beam((x,14.5,192),(x,14.5,212),.9,.9,OAK,snow=True)
            for z in (200,204):
                beam((x,14,z),(x,8,z),.13,.13,IRON)
        beam((1,15,202),(46,15,202),.75,.8,OAK,snow=True)
        self.roof(37,179,.15,17,7,6)
        for i in range(5):
            for j in range(5-i):
                z=179+j*.95+i*.475
                beam((30,.58+i*.9,z),(45,.58+i*.9,z),.9,.9,OAK,snow=True)
        self.riverside()
        # 주점과 시장 통로 바깥의 세발 화로. 겨울에만 숯이 붉게 빛난다.
        for x,z in [(19,181),(67,179),(106,181),(143,179)]:
            for i in range(3):
                angle=2*math.pi*i/3
                dx,dz=math.cos(angle),math.sin(angle)
                beam((x+.79*dx,0,z+.79*dz),(x+.48*dx,1,z+.48*dz),.13,.13,IRON)
            for i in range(10):
                def rim(j,r,h):
                    a=math.pi*j/5
                    return (x+r*math.cos(a),h,z+r*math.sin(a))
                profile=[(.48,.81),(.84,1.32),(.86,1.43),(.72,1.43),(.65,1.34),(.02,1.48)]
                for j,((r,h),(r2,h2)) in enumerate(zip(profile,profile[1:])):
                    self.face([rim(i,r,h),rim(i,r2,h2),rim(i+1,r2,h2),rim(i+1,r,h)],
                              IRON,True,snow=j==4)
        # 등주와 접안 지점을 비워 두고 잔교 가장자리에 짐을 모은다.
        for x,z,stack,net in [(-93,201,True,False),(-62,201,False,True),
                              (-36,209,True,True),(-10,229,False,False),
                              (-35,249,False,True),(-11,278,True,False),
                              (108,201,True,False),(151,199,False,True)]:
            crates=[(x,z,0,1.65),(x+3.3,z-.42,0,1.27)]
            if stack:
                crates.append((x-.16,z,3.3,1.16))
            for cx,cz,y,r in crates:
                h=y+r
                beam((cx-r,h,cz),(cx+r,h,cz),2*r,2*r,PINE,snow=True)
                for d in (-r,r):
                    for e in (-r,r):
                        beam((cx+d,y,cz+e),(cx+d,y+2*r,cz+e),.21,.21,OAK)
                    for level in (y+.13,y+2*r-.13):
                        beam((cx-r,level,cz+d),(cx+r,level,cz+d),.19,.26,OAK)
                        beam((cx+d,level,cz-r),(cx+d,level,cz+r),.19,.26,OAK)
                    beam((cx-r,y+.22,cz+d),(cx+r,y+2*r-.22,cz+d),.14,.23,OAK)
            if net:
                # 마름모 그물의 매듭을 뚜껑 모서리에서 이어 앞면으로 늘어뜨린다.
                cx,cz,y,r=crates[-1]
                for front in (False,True):
                    def knot(t,v):
                        sag=.19*(1-t*t)*v
                        if front:
                            return (cx+t*r,y+2*r+.05-1.8*r*v-sag,cz+r+.16)
                        return (cx+t*r,y+2*r+.05,cz+r+.16-1.8*r*v)
                    for direction in (-1,1):
                        for i in range(-4,5):
                            a,b=max(-1,i*.4-1),min(1,i*.4+1)
                            beam(knot(direction*a,(a-i*.4+1)*.5),
                                 knot(direction*b,(b-i*.4+1)*.5),.056,.056,CLOTH)
        self.tower_ship(-131,232)
        self.tower_ship(-165,219)
        # 시장 앞 두 선석의 폭에 맞춰 선체 길이만 줄인다.
        for x,z,scale in ((114,210,.86),(152,208,.74)):
            first=len(self.vertices)
            self.ship(x,z,31,9,-2.32,False,hull_scale=scale)
            boat=np.array(self.vertices[first:])
            boat[:,0]=x*100+(boat[:,0]-x*100)*scale
            boat[:,3]/=scale
            boat[:,8]*=scale
            for vectors in (boat[:,3:6],boat[:,8:11]):
                vectors/=np.linalg.norm(vectors,axis=1,keepdims=True)
            self.vertices[first:]=boat.tolist()
        # 같은 위치라도 법선, 재질 좌표, 접선이 다른 꼭짓점은 유지한다.
        fixed,remap=np.unique(np.asarray(self.vertices,'<f4'),axis=0,return_inverse=True)
        fixed_indices=remap.ravel()[self.indices].astype('<u4')
        self.vertices.clear()
        self.indices.clear()
        self.ferry=True
        self.ship(53,252,31,9,-2.32,False,True)
        oars = len(self.vertices)
        for side in (-1,1):
            for x in range(47,60,4):
                self.oar((x,1.44,252+side*3.3),(0,-.48,side))
        if (oars,len(self.vertices)-oars) != (28888,2496):
            raise ValueError("왕복선 정점 배치가 jianye_ferry.inl과 다릅니다")
        # 진입과 출항 때 각각 진행 방향 뒤의 두 갈래만 수면 위로 올린다.
        for end in (-1,1):
            for side in (-1,1):
                ribs=[]
                for j in range(37):
                    t=j/36
                    x=53+end*(11+15*t)
                    z=252+side*(2.45+4.5*t)
                    ribs.append(((x,0,z),(x,0,z+side*(1.4+2.1*t))))
                self.crest_strip(ribs,2 if end>0 else 3)
        begin=len(fixed)+len(self.foam)
        strips=np.arange(len(fixed),begin,4,dtype='<u4')[:,None]+np.array([0,1,2,0,2,3,2,1,0,3,2,0],'<u4')
        verts=np.concatenate((fixed,np.asarray(self.foam,'<f4'),np.asarray(self.vertices,'<f4')))
        indices=np.concatenate((fixed_indices,strips.ravel(),np.asarray(self.indices,'<u4')+begin))
        print("부두",len(indices),len(verts),begin,begin+oars)
        return verts,indices


def components(points, indices):
    # 같은 꼭짓점을 공유하는 모든 면을 한 번에 묶는다.
    _, groups = np.unique(np.round(points,1),axis=0,return_inverse=True)
    groups = groups.ravel()
    face_groups = groups[indices.reshape(-1,3)]
    root = np.arange(groups.max()+1)
    while True:
        parent = root[face_groups]
        low = parent.min(1)
        if (low==parent.max(1)).all():
            break
        np.minimum.at(root,parent,low[:,None])
        root = root[root]
    _,labels = np.unique(root[groups],return_inverse=True)
    low = np.full((labels.max()+1,3),np.inf)
    high = -low
    np.minimum.at(low,labels,points)
    np.maximum.at(high,labels,points)
    return labels, low/100, high/100


def waterfront(model, houses, crew):
    """강 쪽 두 줄을 비우고 민가의 마지막 불투명 부분에 건조장과 수면을 넣는다."""
    data = bytearray(model)
    sections = cover.sections(model)
    va, ia, pa = [sections[k][0] for k in (cover.VERTICES, cover.INDICES, cover.PARTS)]
    vertices = cover.buffers(model, *sections[cover.VERTICES], 16, lambda _, s, n: (s,n), 1)
    indices = cover.buffers(model, *sections[cover.INDICES], 12, lambda n, bits, _: (bits//8,n), 4)
    if (vertices[0][1:], indices[0][1:]) != (((48,137604),(4,272268)) if houses else ((48,13027),(2,18516))):
        raise ValueError("대도시 3판 건업 모형과 정점 또는 면 개수가 다름")
    for buffer_id,(pos,stride,n) in enumerate(vertices):
        xyz = np.ndarray((n,3),'<f4',model,pos,(stride,4))
        target = np.ndarray((n,3),'<f4',data,pos,(stride,4))
        chunks = []
        for j in range(sections[cover.PARTS][1]):
            part = struct.unpack_from('<14I',model,pa+j*56)
            if part[1] != buffer_id:
                continue
            start, size, _ = indices[part[7]]
            chunks.append(np.frombuffer(data,f'<u{size}',part[13],start+size*part[12]).reshape(-1,3))
        if not chunks:
            del target
            continue
        faces = np.concatenate(chunks)
        labels,lo,hi = components(xyz,faces)
        x,_,z = ((lo+hi)*.5).T
        if houses:
            home = (x>68)&(x<139)&(z>190)&(z<252)
            rear = (x>98)&(x<166)&(z>-166)&(z<-105)
            back = (x>98)&(x<156)&(z>-104)&(z<-30)
            # 망루 서쪽 안뜰을 자택과 교환하고, 앞채는 둔영 쪽으로 물려 대문 앞 길을 비운다.
            for selection, offset in ((home,(31,0,-362)),(rear,(0,0,79)),(back,(118,0,126))):
                moved = selection[labels]
                target[moved] = xyz[moved] + np.multiply(offset,100)
            hidden = (z>190)&(x>-300)&(x<210)&~home
        else:
            hidden = (z>305)&(x>-300)&(x<200)
        for idx in chunks:
            drop = hidden[labels[idx[:,0]]]
            idx[drop] = idx[drop,:1]
            # 남은 면의 세 꼭짓점은 이동 전과 같은 변을 가져야 한다.
            delta = (target-xyz)[idx[~drop]]
            if np.max(np.abs(delta-delta[:,:1]),initial=0)>.01:
                raise ValueError("건물을 옮기는 중 면의 형태가 달라졌습니다")
        del idx, chunks, target
    if not houses:
        return bytes(data)

    verts, tris = Wharf(crew).build()
    # 둑과 선대, 잔교, 선박을 강 쪽으로 여덟 칸 함께 내민다.
    verts[:,2] += 800
    vb = verts.tobytes()
    ib = (tris+vertices[0][2]).tobytes()
    at = pa + 7*56
    # 앞뜰 장식의 여섯 면은 위에서 비웠다. 새 면만 그리도록 해당 부분을 옮긴다.
    struct.pack_into('<4I', data, at+40, vertices[0][2], len(verts), indices[0][2], len(tris))
    geom = model.index(b'GM1G')
    bounds = np.frombuffer(data, '<f4', 6, geom+20).reshape(2,3)
    bounds[0] = np.minimum(bounds[0],verts[:,:3].min(0))
    bounds[1] = np.maximum(bounds[1],verts[:,:3].max(0))
    del bounds
    for offset, extra in [(8,len(vb)+len(ib)), (geom+8,len(vb)+len(ib)),
                          (va-8,len(vb)), (va+8,len(verts)), (ia-8,len(ib)), (ia,len(tris))]:
        struct.pack_into('<I',data,offset,u32(data,offset)+extra)
    at = indices[0][0]+indices[0][2]*4
    data[at:at] = ib
    at = vertices[0][0]+vertices[0][2]*48
    data[at:at] = vb
    return bytes(data)


def clear_quay(data):
    """강 자리에 있던 나무와 길가 행인만 건업 배치에서 제외한다."""
    out = bytearray(data)
    plants = {0x352E6BF2, 0xA96DA451, 0x2D40B2C7, 0xA17FEB26}
    walkers = {0xB7BADC22, 0x9993E224, 0x6417BB1E, 0x74783ADC,
               0xE30706DE, 0xDBE77B3F, 0xBC4324A5}
    # scene44/4의 범위가 둑과 큰길 잔교 밖의 강까지 뻗는 묶음만 제외한다.
    routes = {0x312280FF,0xF64BF23C,0x1A63093A,0x0A877E83,
              0x7DE75382,0x4CB189B8,0x170E93C1,0xB035D400,
              0xC825895A,0xFED40081,0x8B11F2B9,0x5D24B1FD}
    at = u32(data, 8)
    keep = bytearray(data[:at])
    count = 0
    for _ in range(u32(data, 16)):
        kind = u32(data, at+20)
        end = at + ((u32(data, at+8)+3) & ~3)
        if kind in routes:
            at = end
            continue
        if kind in plants | walkers and u32(data, at+36) == 0x27D889E5:
            pos = at+28+12*u32(data, at+24)
            x, _, z = struct.unpack_from('<3f', data, pos)
            if -27400 < x < 22600 and (z > 3000 or (9000 < x < 18200 and z > 1000)):
                struct.pack_into('<f', out, pos+4, -8000)
        keep.extend(out[at:end])
        count += 1
        at = end
    struct.pack_into("<I",keep,16,count)
    struct.pack_into("<I",keep,24,len(keep))
    return bytes(keep)


def river_stage(game, append):
    """건업의 물과 조명은 무대 꾸러미에서만 갈아낀다."""
    package = name_key("package44")
    data = bytearray(game.load(package))
    river, lights, effects = 0x4B95D887, 0xBF263E68, 0x4E3CD258
    lamp_key = name_key("jianye/lantern/0")
    for old in (river,lights,effects):
        key = name_key(f"jianye/environment/{old:08X}")
        slot = data.index(struct.pack('<I',old))
        struct.pack_into('<I',data,slot,key)
        v = bytearray(game.load(old))
        a = u32(v,8)
        for i in range(u32(v,16)):
            p = a+28+12*u32(v,a+24)
            size = u32(v,a+8)
            ident = u32(v,a+12)
            if old == river and i == 0:
                # 첫 물길은 기존 진행 방향을 유지한 채 부두 전폭으로 넓힌다.
                # 원래 서쪽 해자는 별도 기록으로 보존한다.
                flow = v[a:a+size]
                struct.pack_into('<I',flow,12,name_key("jianye/west"))
                struct.pack_into('<3f',v,p,-9300,-110,31500)
                # 강의 색과 불투명도만 조정하고 반사율과 해자 원본은 유지한다.
                struct.pack_into('<4f',v,p+56,.39,.56,.56,.76)
                # 넓어진 물길에는 짧은 주기의 두 흐름을 겹친다.
                struct.pack_into('<2f',v,p+100,10800,14700)
                struct.pack_into('<8f',v,p+148,.12,.52,.4,.032,-.08,.43,.36,.026)
                struct.pack_into('<8f',v,p+108,0,0,0,83000,-200,0,-27600,83000)
            if old == lights and ident == 0x953D79EB:
                lamp = v[a:a+size]
                position = p-a
            if old == effects and ident == 0x42A7E178:
                plume = v[a:a+size]
                origin = p-a
            if ident in (0xAF890CDD,0x6F8B5DF8,0x143CF2C6,0xFB3BA127,0x075F39FA,0x3BDD3337):
                x,y,z = struct.unpack_from('<3f',v,p)
                struct.pack_into('<3f',v,p,x+(3100 if ident in (0xAF890CDD,0x6F8B5DF8) else 0),y,z-(36200 if ident in (0xAF890CDD,0x6F8B5DF8) else 0))
            a += (size+3)&~3
        if old == river:
            v.extend(flow)
            struct.pack_into("<I",v,16,3)
            struct.pack_into("<I",v,24,len(v))
        if old == lights:
            struct.pack_into('<I',lamp,12,lamp_key)
            struct.pack_into('<3f',lamp,position,7040,6050,14350)
            struct.pack_into('<I',lamp,len(lamp)-4,30)
            v.extend(lamp)
            struct.pack_into('<I',v,16,9)
            struct.pack_into('<I',v,24,len(v))
        if old == effects:
            # 부두 바깥 수면에 낮고 길게 퍼지는 연무를 둔다.
            for j,(x,z,w) in enumerate([(-12300,24800,4.2),(-5400,27500,3.2),(10400,25900,3.7)]):
                struct.pack_into('<I',plume,12,name_key(f"jianye/mist/{j}"))
                struct.pack_into('<3f',plume,origin,x,-105,z)
                struct.pack_into('<3fI',plume,origin+28,w,.16,1.45,9)
                v.extend(plume)
            struct.pack_into("<I",v,16,u32(v,16)+3)
            struct.pack_into("<I",v,24,len(v))
        append.put(key,bytes(v),old)
    record, = [a for a,_,_,t in stage.scene_records(data) if t==0x1CA58BA0]
    slot, = [p for p,_,_,field in stage.fields(data,record) if field==0xE21FF09F]
    if slot!=196 or u32(data,record+40)!=31:
        raise ValueError("무대의 조명 목록이 달라졌습니다")
    struct.pack_into('<I',data,record+40,32)
    struct.pack_into('<I',data,record+8,u32(data,record+8)+4)
    data[320:320] = struct.pack('<I',lamp_key)
    struct.pack_into('<I',data,24,len(data))
    append.put(package,bytes(data),package)


def build(files, folder, original, output):
    if output.resolve() == original.resolve():
        raise ValueError("시험판은 원본과 다른 폴더에 만들어야 합니다")
    game = pack.source(files, folder)[-1]
    source = original / 'files'
    records = {u32(r,36):r for r in pack.records((source/'root.records').read_bytes(),0)}
    game.index.update(records)
    append = stage.Append(game)
    append.data = bytearray((source/'stage.data').read_bytes())
    game.tails[stage.DATA_FILE] = (0,append.data)
    river_stage(game,append)
    lists = stage.TextureLists(game,append)
    scene = name_key("scene44/0")
    snow = name_key("scene44/3")
    base = game.load(scene)
    replacements = {HOUSES:HARBOR, WALL:name_key("jianye/wall")}
    # 원본 지면에는 둑을 가로지르는 큰 삼각형이 있다. 둑 정점부터 강바닥까지 낮춘다.
    terrain = 0x66923131
    bed = bytearray(game.load(terrain))
    pos, stride, count = cover.buffers(bed,*cover.sections(bed)[cover.VERTICES],16,
                                       lambda _,s,n:(s,n),1)[0]
    xyz = np.ndarray((count,3),'<f4',bed,pos,(stride,4))
    wet = xyz[:,2]>18500
    xyz[wet,1] -= 4800
    xyz[wet & (xyz[:,2]<25000),2] = 19700
    xyz[~wet & (xyz[:,2]>18000),2] = 19500
    geom = bed.index(b'GM1G')
    struct.pack_into('<f',bed,geom+24,float(xyz[:,1].min()))
    replacements[terrain] = name_key("jianye/bed")
    pedestrians = (0xBFFF78E0, 0x88447A69, 0xC0EC44DE,
                   0x5FDCF126, 0x22CF4100, 0xBFCEA7E7, 0xAFBC581F, 0x0CDD1063,
                   0xC0BB73E5, 0x5EF02528, 0x5F668B27)
    replacements.update({key:name_key(f"jianye/path/{key:08X}") for key in pedestrians})
    placement = name_key("scene44/5")
    append.put(placement,clear_quay(game.load(placement)),placement)
    places = {}
    for at, _, _, kind in stage.scene_records(base):
        if kind == cover.OBJECT:
            slot, = [p for p,_,_,field in stage.fields(base,at) if field == cover.OBJECT_MODEL]
            key = u32(base,slot)
            if key in replacements:
                places[slot] = replacements[key]
    if set(places.values()) != set(replacements.values()):
        raise ValueError("건업의 시가지와 문루를 찾지 못했습니다")
    crew = []
    for key in (0x46290F54,0x4D8E4473,0xF7C343F0):
        resident = game.load(key)
        alpha = Image.frombytes("RGBA",(256,128),resident[pack.G1T_HEAD:],"bcn",7).getchannel("A")
        crew.append(np.asarray(alpha)[:64,:64] >= 128)
    soldier=game.load(0xE8F8D9B2)
    alpha=Image.frombytes("RGBA",(512,256),soldier[pack.G1T_HEAD:],"bcn",7).getchannel("A")
    crew.append(np.asarray(alpha)[52:116,16:80]>=128)
    for old,new in replacements.items():
        model = game.load(old)
        if old == terrain:
            changed = bytes(bed)
        else:
            if old in pedestrians:
                # 보행 동작이 위치를 다시 쓰더라도 물 위에 주민과 그림자가 나타나지 않도록
                # 건업에서 강을 건너던 묶음의 모든 삼각형을 퇴화시킨다.
                masked = bytearray(model)
                section = cover.sections(model)[cover.INDICES]
                for pos, width, count in cover.buffers(model, *section, 12, lambda n,bits,_:(bits//8,n), 4):
                    masked[pos:pos+width*count] = bytes(width*count)
                changed = bytes(masked)
            else:
                changed = waterfront(model,old==HOUSES,crew)
        append.put(new,changed,old)
    # 기존 도시 모드의 강남 겨울 목록에서만 원작의 설경 그림을 참조한다.
    for city in (34,44):
        key=name_key(f"scene{city}/3")
        data=game.load(key)
        winter={name_key("picture/"+name):original
                for original,name in stage.CITIES[city][1][stage.WINTER].items()}
        changes={at:winter[u32(data,at)] for at in stage.texture_places(data).values()
                 if u32(data,at) in winter}
        if set(changes.values())!=set(winter.values()):
            raise ValueError(f"도시 {city} 겨울 재질 목록 불일치")
        cold=stage.patched(data,changes)
        if city==34:
            append.put(key,cold,key)
        else:
            winter_scene=cold
    for key in (scene,snow):
        prefix="jianye/winter/" if key==snow else "jianye/"
        maps = [name_key(prefix+kind) for kind in ("quay","packed","normal","ao")]
        for image,pixels in zip(maps,surfaces(game.load(stage.W07),key==snow)):
            append.put(image,pixels,stage.W07)
        data = stage.patched(base,places) if key==scene else winter_scene
        old = u32(data,stage.materials(data)[COURT])
        name = f"jianye/{key:08X}"
        data = lists.recolor(data,data,name,{lists.color(old):maps[0]})
        listing = name_key(f"pictures{old:08X}/{name}")
        content, like = append.contents[listing]
        refs, extra = {}, []
        for i, image in enumerate(maps[1:],1):
            ref = name_key(f"{name}/map{i}")
            refs[8*i+4] = ref
            extra.append(stage.patched(lists.texture_record,{12:ref,stage.TEXTURE_KEY:image}))
        append.contents[listing] = stage.patched(content,refs),like
        append.put(key,stage.add_records(data,extra),key)
    append.build()
    records.update({u32(r,36):r for r in append.added})
    game.index.update(records)
    for key,(expected,_) in append.contents.items():
        if game.load(key)!=expected:
            raise ValueError(f"건업 재검사 실패 {key:08X}")
    target = output/'files'
    target.mkdir(parents=True,exist_ok=True)
    for filename in ('stage.append.lz4','root.overrides'):
        shutil.copyfile(source/filename,target/filename)
    for filename in ('mod.json','S8.BigCity.dll'):
        shutil.copyfile(original/filename,output/filename)
    sites = [(5000,540,6400, 5500,1500,6400),
             (15800,560,-28200, 17500,1700,-28700),
             (15800,560,-28200, 15500,1700,-28700),
             (13500,370,600, 13200,1980,550)]
    for site in sites:
        append.data.extend(struct.pack('<6f',*site))
    append.data.extend(b'JYQUAY03')
    (target/'stage.data').write_bytes(append.data)
    (target/'root.records').write_bytes(pack.join_records(records.values()))
    print(f"건업 시험판 {len(append.added)}개 기록 확인. {output}")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ('files','folder','original','output'):
        parser.add_argument(arg,type=Path)
    build(**vars(parser.parse_args()))
