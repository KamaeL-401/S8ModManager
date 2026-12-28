"""장안 판에 성도의 직조원과 남쪽 수로, 시장, 찻집을 추가한다."""
import math
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

import pack_changan as ca
from pack_changan import Bazaar, cover, pack, stage, name_key, u32, harbor

HOUSES = 0x1BCEE20B
# 민가 좌표계의 확대 중심과 시설 표지. 촉금 공방, 시장, 주점 순서.
SITES = ((-224, 4, 12, -206, 7, 8),
         (141, 3, 122, 137, 14, 117),
         (36, 4, 231, 45, 13, 222))
COURTS = ((145, 4, -15, 155, 15, -7), (109, 4, 216, 109, 14, 204), (94, 20, -275, 141, 35, -290))


def place(yard, part, x, z, angle):
    v = np.asarray(part.vertices, '<f4')
    s, c = math.sin(angle), math.cos(angle)
    for j in (0, 3, 8):
        v[:, [j, j+2]] = v[:, [j, j+2]] @ [[c, s], [-s, c]]
    v[:, :3] += (x, 0, z)
    yard.indices.extend(np.asarray(part.indices, '<u4') + len(yard.vertices))
    yard.vertices.extend(v)


WEST, EAST = 56, 76
DEPTH = 1.45
ARCH = .74
WALL = 0xD8A88AE9


def channel():
    path = np.array([(-251, 149), (-238, 149), (-210, 157), (-171, 177), (-138, 196),
                     (-94, 203), (-64, 201), (-28, 188), (-6, 183),
                     (21, 164), (44, 155), (75, 153), (112, 157),
                     (146, 181), (179, 211), (219, 230), (261, 235), (309, 230)], float)
    for _ in range(3):
        a, b = path[:-1], path[1:]
        path = np.vstack((path[0], np.stack((.75*a+.25*b, .25*a+.75*b), 1).reshape(-1, 2), path[-1]))
    return path


PATH = channel()


NORMAL = np.gradient(PATH, axis=0)[:, ::-1] * [-1, 1]
NORMAL /= np.linalg.norm(NORMAL, axis=1)[:, None]


def mooring(x):
    z = np.interp(x, *PATH.T)
    slope = np.diff(np.interp([x-2, x+2], *PATH.T))[0]/4
    return x, z, math.atan(slope)


def awning(boat, x0, x1, height, rise, width, dye):
    # 반원형 대나무 살대 사이에 천이 살짝 처지도록 한다.
    hoops = np.linspace(x0, x1, 5 if x1-x0>6 else 3)
    arc = np.linspace(0, math.pi, 21)
    first, face = len(boat.vertices), len(boat.indices)
    fabric = []
    for j, x in enumerate(np.linspace(x0, x1, (len(hoops)-1)*6+1)):
        sag = .105*math.sin(j*math.pi/6)**2
        fabric.append([(x, height+(rise-sag)*math.sin(t), (width-sag*.5)*math.cos(t)) for t in arc])
    boat.grid(fabric[::-1], ca.EARTH)
    boat.indices.extend(np.asarray(boat.indices[face:]).reshape(-1, 3)[:, ::-1].ravel())
    cloth = np.asarray(boat.vertices[first:])
    cloth[:, 7] = .75+(dye*.25+cloth[:, 7]-.75)/3
    boat.vertices[first:] = cloth.tolist()
    for x in hoops:
        bow = [(x, height+(rise+.025)*math.sin(t), (width+.025)*math.cos(t)) for t in arc]
        for a, b in zip(bow, bow[1:]):
            boat.pole(a, b, .047, ca.OAK)
        for side in (-1, 1):
            boat.pole((x, height-.14, side*width), (x, height+.17, side*width), .082, ca.ROPE)
    for side in (-1, 1):
        boat.pole((x0-.14, height, side*width), (x1+.14, height, side*width), .067, ca.OAK)


def canal(yard):
    yard.box(-249.1, 1.15, 132.76, .95, 2.3, 12.4, ca.STONE)
    path = PATH
    for j in range(len(path)-1):
        def bank(w, y):
            return [(x, y, z) for x, z in path[j:j+2] + NORMAL[j:j+2]*w]
        if j%5 == 0:
            yard.grid([[(x, -9.1, z) for x, z in p + np.linspace(-10, 10, 5)[:, None]*n]
                       for p, n in zip(path[j:j+6], NORMAL[j:j+6])], ca.STONE)
        for direction in (-1, 1):
            w = direction*9.95
            h = .01 if abs(path[j, 0]+26)<27 or abs(path[j, 0]-73)<11 else .56
            rows = [bank(w, -9.25), bank(w, h), bank(w+direction, h), bank(w+direction, -.4)]
            yard.grid(rows[::-direction], ca.STONE)
    for dye, (center, offset) in enumerate(((-165, 6), (-78, -6), (6, -6), (108, 6), (190, -6), (250, 6))):
        x, z, angle = mooring(center)
        boat = Bazaar()
        for side in (-1, 1):
            rim = []
            for y, w in ((.08, 1.13), (1.31, 1.88), (1.35, 1.66), (.62, 1.1)):
                rim.append([(t*8, y+1.2*t**4, side*w*(1-.93*t**4)) for t in np.linspace(-1, 1, 17)])
            boat.grid(rim[::side], ca.OAK)
        for j in range(-7, 8):
            boat.box(j, .58+1.2*(j/8)**4, 0, 1, .2, 2.48*(1-.93*(j/8)**4), ca.COUNTER)
        awning(boat, -4.5, 4.5, 1.18, 2.34, 1.86, dye % 3)
        boat.pole((3, 2.1, 1), (9, .36, 2.6), .12)
        boat.vertices = np.asarray(boat.vertices)
        boat.vertices[:, 1] -= DEPTH+.23
        place(yard, boat, x-offset*math.sin(angle), z+offset*math.cos(angle), angle)


def silk(yard):
    for row, (x, z) in enumerate(((-236, 1), (-218, 6), (-236, 22))):
        for a in (x-6, x+6):
            yard.box(a, .44, z, 1.2, .87, 1.2, ca.STONE)
            yard.pole((a, .8, z), (a, 6.54, z), .21)
            yard.pole((a, 3, z), (a, .1, z+1.7), .14)
        yard.pole((x-6.5, 6, z), (x+6.5, 6, z), .19)
        for k in range(5):
            cloth = (ca.MADDER, ca.INDIGO, ca.JADE, ca.SAND, ca.ROOF)[(row+k)%5]
            folds = [[(x-5.28+2.17*k+1.83*u, 6.21-t*(4.8+.49*math.sin(k)),
                       z+.26+.65*t*t+.16*math.sin(u*13+t)) for u in np.linspace(0, 1, 13)]
                     for t in np.linspace(0, 1, 10)]
            yard.grid(folds[::-1], cloth)
            yard.grid(folds, cloth)
    for x in (-222, -212):
        for a in (x-2.1, x+2.1):
            for z in (20, 25):
                yard.box(a, 1.8, z, .3, 3.6, .3, ca.OAK)
            yard.pole((a, 1.6, 19), (a, 1.6, 26), .18)
        for y, z in ((3.4, 20), (1.6, 25), (2.6, 22)):
            yard.pole((x-2.5, y, z), (x+2.5, y, z), .28)
        for a in np.linspace(x-1.8, x+1.8, 23):
            yard.pole((a, 3.6, 20), (a, 1.8, 25), .042, ca.FLAX, 4)
        yard.grid([[(x+dx, y, z) for dx in (-1.85, 1.85)]
                   for y, z in ((.71, 25.4), (1.95, 25), (2.63, 23))], ca.MADDER)


def pagoda(yard, x, z):
    # 장안 탑의 층고와 처마 폭을 기준으로 팔각의 각 면을 한 번씩 만든다.
    angle = math.pi/8
    for floor, (base, top, core, radius) in enumerate(((1.65,12.6,7.8,12), (15,23.4,7.3,11.25),
                                                        (26,33.6,6.9,10.65), (35,39.2,7,8.1))):
        yard.loft([(x,base-.1,z,core,core),(x,top+1.8,z,core,core)],ca.OAK,sides=8)
        if floor < 3:
            deck = 18 if floor == 0 else radius+.68
            yard.loft([(x,base,z,deck,deck),(x,base+.64,z,deck,deck)], ca.STONE, sides=8)
        for j in range(8):
            part = Bazaar()
            half = core*math.sin(angle)
            front = core*math.cos(angle)
            height = top-base
            part.box(0, base+height/2, front-.28, half*2+.18, height+.45, .65, ca.COUNTER)
            if floor < 3:
                for u in (-.49,.49):
                    part.box(half*u, base+height*.54, front+.08, half*.88, height*.53, .15, ca.SCREEN)
                if not floor and j == 0:
                    part.box(0,base+3.8,front+.21,4.45,6.5,.28,ca.DOOR)
                d = deck*math.cos(angle)-.4
                w = d*math.tan(angle)
                for k in range(4):
                    if floor == 0 and j%2 == 0 and k in (1,2):
                        continue
                    a = w*(k-1.5)/2
                    for dy, h in ((.81,.48),(1.86,.23),(2.13,.17)):
                        part.box(a,base+dy,d,w*.5+.04,h,.34,ca.STONE)
                    for offset in (-.14,0,.14):
                        part.box(a+offset*w,base+1.39,d,.14,.75,.19,ca.STONE)
                for k in range(4):
                    if floor == 0 and j%2 == 0 and k == 2:
                        continue
                    a = w*(k-2)/2
                    part.box(a,base+1.48,d,.42,1.95,.42,ca.STONE)
                    part.box(a,base+2.5,d,.52,.24,.52,ca.STONE)
            for level in (base+.75, top-1.1, top-.5):
                part.box(0,level,front,half*2+.35,.25,.36,ca.OAK)
            r = radius*math.cos(angle)
            corner = radius*math.sin(angle)
            part.pole((corner,base,r),(corner,top,r),.39,ca.OAK,10)
            for h, width in ((1.28,1.14),(.91,1.85),(.55,2.55)):
                part.box(corner,top-h,r,width,.38,width*.65,ca.OAK)
            part.box(0,top-.28,r,2*corner+.23,.57,.55,ca.OAK)
            place(yard, part, x, z, (2*j+1)*angle)
    # 8면에 공통인 처마 끝, 기왓골, 내림마루를 같은 곡선에서 계산한다.
    for base, outside, inside, rise in ((12.4,18.2,7.4,3.55),(23.1,16.8,7,3.68),
                                       (33.4,16,7,3.7),(39,13.5,.38,9.45)):
        for j in range(8):
            part = Bazaar()
            def roof(t, u):
                r = outside+(inside-outside)*t
                y = base+rise*(.27*t+.73*t*t)+1.41*u**4*(1-t)**2
                return (r*math.sin(angle)*u, y, r*math.cos(angle))
            rows = np.linspace(0,1,14)
            section = np.array([[roof(t,u) for u in np.linspace(-1,1,81)] for t in rows])
            section[:,:,1] += .105*np.cos(np.arange(81)*math.pi/2)[None,:]
            part.grid(section, ca.SLATE)
            lower = section - (0,.41,0)
            part.grid(lower[::-1], ca.OAK)
            part.grid([lower[0],section[0]], ca.OAK)
            part.grid([section[-1],lower[-1]], ca.OAK)
            for a,b in zip(section[:-1,0],section[1:,0]):
                part.pole(a,b,.24,ca.SLATE)
            for a in section[0,::4]:
                part.loft([(*a,.14,.14),(*(a+[0,0,.19]),.13,.13)],ca.SLATE,2,8)
            tip = section[0,0]
            part.pole(tip,tip+[-.28,.79,.35],.22,ca.SLATE)
            place(yard, part, x, z, (2*j+1)*angle)
    yard.loft([(x,h,z,r,r) for h,r in ((47,.72),(48.8,.81),(49,.45),(49.7,.92),
                                      (50.3,.45),(51,.67),(52.4,.03))],ca.SLATE,sides=12)


def streets(game):
    yard = Bazaar()
    canal(yard)
    loom = Bazaar()
    silk(loom)
    points = np.asarray(loom.vertices)
    points[:, :3] = (points[:, :3]+(222,0,-12))*[1.31,1.25,1.44]-(219,0,-14)
    yard.indices.extend(np.asarray(loom.indices)+len(yard.vertices))
    yard.vertices.extend(points)
    # 자택 뜰의 기존 돌무늬 안에 낮은 석축과 수련을 둔다.
    px, pz = 111.4, 226.2
    rim = np.linspace(0, math.tau, 33)
    def shore(t, r, y):
        r *= 1 + .055*math.sin(3*t+.3) + .035*math.cos(5*t)
        return px+4.55*r*math.cos(t), y, pz+5.1*r*math.sin(t)
    for j, (a, b) in enumerate(zip(rim, rim[1:])):
        h = .56+.045*math.sin(5*a)
        yard.grid([[shore(t, r, y) for t in (b, a)]
                   for r, y in ((1.09,.02),(1.09,h-.08),(1.05,h),(.94,h),(.91,.28))], ca.STONE)
    yard.grid([[shore(t, r, .37) for t in rim] for r in (.001, .47, .95)], ca.WATER)
    for dx, dz, radius in [(-2,2,.55),(-1.2,2.6,.36),(-2.7,1.45,.31),(2,-2.8,.47),(1.35,-3,.32)]:
        yard.loft([(px+dx,.38,pz+dz,radius,radius), (px+dx,.43,pz+dz,radius*.93,radius*.9)], ca.GREEN, sides=10)
    # 북문 동쪽 팔각탑과 돌기단, 남쪽 참배 계단.
    x, z = 94, -280
    yard.box(x, .62, z, 47, 1.6, 47, ca.STONE)
    for u in range(6):
        for w in range(6):
            yard.box(x-20+8*u, 1.52, z-20+8*w, 7.99, .38, 7.99, ca.STONE)
    for step in range(5):
        yard.box(x, .15*(5-step), z+24.5+step, 10, .3*(5-step), 1.1, ca.STONE)
    pagoda(yard, x, z)
    for a in (x-8, x+8):
        yard.box(a, 2.1, z+22, 1.9, 1, 1.9, ca.STONE)
        yard.pole((a, 2.6, z+22), (a, 5.4, z+22), .31, ca.STONE)
        yard.box(a, 6, z+22, 1.5, 1.4, 1.5, ca.LANTERN)
        yard.loft([(a, 6.7, z+22, 2, 2), (a, 7.7, z+22, .3, .3)], ca.SLATE, sides=4)
    bank = PATH - NORMAL*11.15
    for j, (x, z) in enumerate(bank[:-1]):
        if -6 < x < 60:
            yard.grid([[(u, .065, v) for u, v in bank[j:j+2]-NORMAL[j:j+2]*w]
                       for w in (0, 4.4)], ca.STONE)
    crew = []
    for key in (0x46290F54, 0x4D8E4473, 0xF7C343F0):
        alpha = Image.frombytes("RGBA", (256, 128), game.load(key)[pack.G1T_HEAD:], "bcn", 7).getchannel("A")
        crew.append(np.asarray(alpha)[:64, :64] >= 128)
    people = harbor.Wharf(crew)
    # 본채 앞마당과 강변 골목에 마주 보는 노점을 놓고 가운데 통로를 비운다.
    stalls = ((129, 112, -.08), (154, 115, .12), (168, 122, 1.45),
              (121, 143, 3.24), (134, 145, 3.32),
              (155, 139, -1.47), (155, 151, -1.63),
              (175, 141, 1.55), (176, 155, 1.44),
              (188, 167, .09), (200, 169, .22), (207, 183, 1.33),
              (-196, 12, 1.52), (-196, 25, 1.58), (-195, 38, 1.49))
    for j, (x, z, angle) in enumerate(stalls):
        stall = Bazaar()
        stall.booth(j%3 if x > 0 else 1, (ca.GREEN, ca.SAND, ca.INDIGO, ca.ROOF, ca.SAND)[j%5])
        place(yard, stall, x, z, angle)
        people.person(x, 0, z, (harbor.RED, harbor.TILE, harbor.CLOTH)[j%3], j%2 == 1)
        if j%3:
            people.person(x-1.3*math.cos(angle)-4*math.sin(angle), 0, z-1.3*math.sin(angle)+4*math.cos(angle), harbor.CLOTH, False)
    for j, (x, z) in enumerate(((-225, 8), (-240, 15), (-206, 37), (-219, 37), (4, 250),
                                (23, 255), (49, 254), (36, 191), (147, 126), (166, 149), (190, 177), (91, -248))):
        people.person(x, 0, z, (harbor.RED, harbor.TILE, harbor.CLOTH)[j%3], j%2 == 0)
    for x, z in ((21, 188), (29, 193), (39, 189), (54, 184), (143, 146), (146, 155), (184, 158)):
        yard.pole((x, 0, z), (x, 4.6, z), .11)
        yard.loft([(x, 4, z, 3.4, 3.4), (x, 4.6, z, 2.6, 2.6), (x, 5.32, z, .16, .16)], ca.SAND, sides=12)
        yard.box(x, 1.36, z, 4.2, .19, 2.26, ca.COUNTER)
        for side in (-1, 1):
            yard.box(x+1.5*side, .65, z, .32, 1.3, 1.69, ca.OAK)
            yard.box(x, .69, z+side*1.7, 3.5, .16, .67, ca.OAK)
            for a in (-1.3, 1.3):
                yard.box(x+a, .32, z+side*1.7, .24, .64, .51, ca.HIDE)
            yard.loft([(x+side, 1.46, z, .13, .13), (x+side, 1.81, z, .22, .22)], ca.JADE)
    # 양쪽 돌다리 사이의 남안 나루. 잔교의 끝과 선체 옆면 사이에는 완충 간격을 둔다.
    x, z, angle = mooring(24)
    pier = Bazaar()
    for j in range(15):
        pier.box(0, .04, 7.4+j*.59, 12, .36, .56, ca.OAK)
    for side in (-1, 1):
        for w in (7.7, 11, 15):
            pier.pole((side*5.6, -3.4, w), (side*5.6, 1.48, w), .32)
            pier.box(side*5.6, 1.51, w, .82, .18, .82, ca.COUNTER)
        pier.pole((side*5.6, 1.18, 7.7), (side*5.6, 1.18, 15), .14)
    place(yard, pier, x, z, angle)
    # 둔영 서쪽 길과 궁성 동문을 잇는 석교와 돌길.
    for j in range(39):
        for lane in range(4):
            yard.box(36+j*2, .07, -15.5+lane*3, 1.98, .17, 2.98, ca.STONE)
    yard.box(96.6, -.52, -11, 13.5, 1.3, 13.6, ca.STONE)
    for side in (-1, 1):
        for j in range(4):
            x = 93+3*j
            z = -11+side*6.35
            yard.box(x, 1.15, z, .82, 2.3, .82, ca.STONE)
            yard.box(x, 2.36, z, 1, .27, 1, ca.SLATE)
            if j<3:
                for h in (.75, 1.83):
                    yard.box(x+1.5, h, z, 3, .29, .38, ca.STONE)
    # 왕복선은 마지막에 따로 붙여 정박선과 나루가 움직이지 않게 한다.
    ferry = Bazaar()
    for side in (-1, 1):
        hull = []
        for h, width in ((-.57, .86), (.93, 1.74), (1.03, 1.51), (.46, 1.32)):
            hull.append([(t*7, h+.96*t**4, side*width*(1-.95*t**4)) for t in np.linspace(-1, 1, 19)])
        ferry.grid(hull[::side], ca.OAK)
        for x in (-1, 3):
            ferry.pole((x, .45, side*1.31), (x, 3.23, side*1.31), .1)
    for x in range(-6, 7):
        ferry.box(x, .5+.96*(x/7)**4, 0, .98, .17, 2.74*(1-.89*(x/7)**4), ca.COUNTER)
    awning(ferry, -1.35, 3.35, 3.04, .86, 1.65, 0)
    person = len(ferry.vertices)
    sailor = harbor.Wharf(crew)
    sailor.person(-3.7, .67, 0, harbor.TILE)
    man = np.asarray(sailor.vertices)
    man[:, :3] /= 100
    ferry.vertices.extend(man)
    ferry.indices.extend(np.asarray(sailor.indices)+person)
    oar = len(ferry.vertices)
    ferry.pole((-3.7, 2.65, -.25), (-3.7, -.24, 4.4), .1)
    ferry.pole((-3.7, .48, 3.25), (-3.7, -.31, 4.52), .23)
    route = np.zeros((64, 12))
    # 서쪽 원래 수로를 지나 두 돌다리와 나루를 거쳐 동쪽 하류까지 잇는다.
    way = np.vstack(([[-268, 84], [-268, 120], [-267, 133], [-262, 143]], PATH))
    distances = np.r_[0, np.cumsum(np.linalg.norm(np.diff(way, axis=0), axis=1))]
    stop = np.interp(24, way[:, 0], distances)
    reach = np.r_[np.linspace(0, stop, 35), np.linspace(stop, distances[-1]-17, 29)[1:]]
    for j, length in enumerate(reach):
        x, z = (np.interp(length, distances, a) for a in way.T)
        dx, dz = (np.diff(np.interp([length-6, length+6], distances, a))[0] for a in way.T)
        angle = math.atan2(dz, dx)
        offset = 5.02*math.exp(-((length-stop)/14)**2)
        route[j, :4] = (100*(x-offset*math.sin(angle)), 0, 100*(z+offset*math.cos(angle)), angle)
    route[-1, :9] = (2400, -145, 16200, 0, 1, 0, person, oar, len(ferry.vertices))
    route[-1, 11] = 27163
    moving = np.asarray(ferry.vertices)
    moving[:, 1] -= DEPTH
    moving[:, :3] *= 100
    vertices = np.asarray(yard.vertices, '<f4')
    # 윗면이 독립된 석판과 난간만 별도 겨울 재질로 보낸다.
    u, v = vertices[:, 6:8].T * 1024
    exposed = (u >= 648) & (u <= 760) & (v >= 776) & (v <= 888) & (vertices[:, 4] > .999) & (vertices[:, 1] > 0)
    triangles = np.asarray(yard.indices).reshape(-1, 3)
    mixed = exposed[triangles].sum(axis=1)
    exposed[triangles[(mixed > 0) & (mixed < 3)]] = False
    vertices[exposed, 6:8] -= (640/1024, 768/1024)
    vertices[:, :3] *= 100
    vertices = np.vstack((vertices, np.asarray(people.vertices, '<f4')))
    vertices[:, 1] += 15
    indices = np.concatenate((np.asarray(yard.indices, '<u4'), np.asarray(people.indices, '<u4')+len(yard.vertices)))
    indices = np.concatenate((indices, np.asarray(ferry.indices, '<u4')+len(vertices)))
    vertices = np.vstack((vertices, moving, route)).astype('<f4')
    assert np.isfinite(vertices).all() and indices.max() < len(vertices)
    return vertices, indices


def east_gate(model):
    # 정문과 같은 재질 단위로 문루를 돌려 놓고 동벽을 양쪽으로 절단한다.
    body = bytearray(model)
    sec = cover.sections(model)
    vp, stride, n = cover.buffers(model, *sec[cover.VERTICES], 16, lambda _, s, n: (s, n), 1)[0]
    ip, width, count = cover.buffers(model, *sec[cover.INDICES], 12, lambda n, b, _: (b//8, n), 4)[0]
    assert stride == 48 and width == 2
    v = np.ndarray((n, 12), '<f4', model, vp)
    faces = np.frombuffer(model, '<u2', count, ip).reshape(-1, 3)
    ids, lo, hi = harbor.components(v[:, :3], faces)
    gate = (lo[:, 0] > -46) & (hi[:, 0] < -5) & (lo[:, 2] > 79) & (hi[:, 2] < 106)
    table = np.ndarray((6, 14), '<u4', body, sec[cover.PARTS][0])
    vertices, indices = [], []
    for row in table[:5]:
        start, length, first, num = map(int, row[10:14])
        base, pos = len(vertices), len(indices)
        vertices.extend(v[start:start+length])
        group = faces[first//3:(first+num)//3].astype(int)
        corners = v[group, :3]
        cut = ((corners[:, :, 0].min(1) > 7800) & (corners[:, :, 1].max(1) > 0)
               & (corners[:, :, 2].min(1) < 0) & (corners[:, :, 2].max(1) > -2200))
        indices.extend((group[~cut]+base-start).ravel())
        for tri in group[cut]:
            for side, edge in ((-1, -2200), (1, 0)):
                poly = []
                a = v[tri[-1]]
                for b in v[tri]:
                    if (a[2] < edge) != (b[2] < edge):
                        poly.append(a+(b-a)*((edge-a[2])/(b[2]-a[2])))
                    if side*(b[2]-edge) >= 0:
                        poly.append(b)
                    a = b
                for j in range(2, len(poly)):
                    indices.extend((len(vertices), len(vertices)+j-1, len(vertices)+j))
                vertices.extend(poly)
        use, local = np.unique(group[gate[ids[group[:, 0]]]], return_inverse=True)
        block = v[use].copy()
        block[:, 0] += 2535
        block[:, 2] -= 9250
        for k in (0, 3, 8):
            block[:, k], block[:, k+2] = block[:, k+2], -block[:, k].copy()
        block[:, 0] += 8360
        block[:, 2] -= 1100
        indices.extend(local.ravel()+len(vertices))
        vertices.extend(block)
        row[10:14] = base, len(vertices)-base, pos, len(indices)-pos
    if (len(indices)-count)%2:
        indices.extend([indices[-1]]*3)
        table[4, 13] += 3
    del table, row
    assert len(vertices)<65536 and min(indices)>=0 and max(indices)<len(vertices)
    dv, di = (len(vertices)-n)*stride, (len(indices)-count)*width
    for at, change in ((8, dv+di), (body.index(b'GM1G')+8, dv+di), (vp-24, dv), (vp-8, dv//stride),
                       (ip-20, di), (ip-12, di//2)):
        struct.pack_into('<I', body, at, u32(body, at)+change)
    body[ip:ip+count*2] = np.asarray(indices, '<u2').tobytes()
    body[vp:vp+n*stride] = np.asarray(vertices, '<f4').tobytes()
    return bytes(body)


def houses(game):
    model = game.load(HOUSES)
    data = bytearray(model)
    sec = cover.sections(model)
    vp, stride, n = cover.buffers(model, *sec[cover.VERTICES], 16, lambda _, s, n: (s, n), 1)[0]
    ip, width, count = cover.buffers(model, *sec[cover.INDICES], 12, lambda n, b, _: (b//8, n), 4)[0]
    assert (stride, n, width, count) == (48, 114902, 4, 241362)
    xyz = np.ndarray((n, 3), '<f4', model, vp, (stride, 4))
    faces = np.frombuffer(data, '<u4', count, ip).reshape(-1, 3)
    labels, lo, hi = harbor.components(xyz, faces)
    # 민가 마당의 담과 대문은 두 번째 묶음에도 있어 같은 중심으로 옮긴다.
    for buf, (at, step, length) in enumerate(cover.buffers(model, *sec[cover.VERTICES], 16, lambda _, s, n: (s, n), 1)):
        points = np.ndarray((length, step//4), '<f4', data, at, (step, 4))
        if buf:
            off, unit, total = cover.buffers(model, *sec[cover.INDICES], 12, lambda n, b, _: (b//8, n), 4)[buf]
            triangles = np.frombuffer(data, '<u'+str(unit), total, off).reshape(-1, 3)
            ids, low, high = harbor.components(points[:, :3], triangles)
        else:
            triangles, ids, low, high = faces, labels, lo, hi
        if buf == 1:
            # 강과 서쪽 수로가 만나는 지점의 긴 난간을 줄이고 북쪽 끝에 짧은 돌담을 잇는다.
            rail = (ids == 8) & (points[:, 2] < 13000)
            points[rail, 6] -= (15950-points[rail, 2])*4.15351/21941
            points[rail, 2] = 15950
        x, _, z = ((low+high)*.5).T
        moat = (low[:, 1] < -4) & (low[:, 0] > -170) & (high[:, 0] < 104) & (high[:, 2] < 116)
        camp = (x > 98) & (x < 188) & (z > -18) & (z < 72)
        camp |= (x > 148) & (x < 187) & (z >= -27) & (z <= -18)
        camp &= ~moat
        mask = camp[ids]
        points[mask, 0] -= 14200
        points[mask, 2] -= 2200
        for col in (0, 3, 8):
            if col+2 < points.shape[1]:
                points[mask, col], points[mask, col+2] = -points[mask, col+2], points[mask, col].copy()
        points[mask, 0] += 15600
        points[mask, 2] -= 1100
        inn = (x > -7) & (x < 72) & (z > 119) & (z < 180)
        market = (x > 75) & (x < 148) & (z > 119) & (z < 188)
        points[inn[ids], 2] += 7800
        points[market[ids], 0] += 2600
        points[market[ids], 2] -= 4600
        home = (x > 73) & (x < 132) & (z > 189) & (z < 257)
        points[home[ids], 0] += 900
        points[home[ids], 2] -= 400
        clear = ((x > -248) & (x < -155) & (z > -172) & (z < 53))
        clear |= (x > -250) & (x < -151) & (z > 130) & (z < 190)
        clear |= (x > -247) & (x < 63) & (z > 190) & (z < 252)
        clear |= (x > 130) & (z > 89) & (z < 256)
        clear |= (x > -247) & (x < -48) & (z < -191) & (z > -389)
        clear |= (x > 0) & (x < 102) & (z < -191) & (z > -389)
        clear |= (x > 99) & (x < 208) & (z > -67) & (z < 119)
        clear |= (low[:, 0] < 120) & (high[:, 0] > 68) & (low[:, 2] < -246) & (high[:, 2] > -306)
        clear &= ~(camp | inn | market | moat | home)
        drop = clear[ids[triangles[:, 0]]]
        triangles[drop] = triangles[drop, :1]
        if buf == 1:
            # 해자 동쪽 난간을 둘로 나눠 석교 폭만큼 연다. 비워 둔 남쪽 구획의 면을 쓴다.
            free = np.flatnonzero(drop & (triangles[:, 0]>=521))
            dest = np.unique(triangles[free, 0])[:4]
            points[dest] = points[[552, 554, 555, 556]]
            triangles[free[:2]] = dest[[[0, 2, 3], [0, 1, 2]]]
            for pair, edge in ((dest[[0, 3]], -1780), ([554, 555], -420)):
                points[pair, 6] += (points[pair, 2]-edge)*5.5907/29533
                points[pair, 2] = edge
        del triangles, points
    del faces
    struct.pack_into('<f', data, model.index(b'GM1G')+32, 31600)
    uv = np.ndarray((8, 2), '<f4', data, vp+(n-8)*stride+24, (stride, 4))
    uv[:] = .75+.25*uv
    del uv
    # 직조원은 큰 작업동과 옆채, 남안은 덧처마가 달린 점포와 낮은 뒷채로 구성한다.
    gallery = (2242, 2243, 2249, 2253, 2255, 2256)
    broad = (425, 427, 429, 431)
    upper = (2158, 2161, 2173, 2177)
    terrace = (271, 272, 274, 275)
    cottage = (2125, 2126, 2132, 2137)
    narrow = (149, 155, 158, 163)
    blocks = [(broad, -232, -17, 0, 1.32), (gallery, -202, -15, 0, 1.24),
              (upper, -231, 46, 2, 1.23), (narrow, -180, 5, 3, 1.25),
              (upper, -213, -53, 0, 1), (gallery, -196, -73, 1, 1),
              (terrace, -235, -91, 1, 1), (broad, -210, -122, 0, 1),
              (narrow, -224, -148, 0, 1), (gallery, -199, -152, 3, 1),
              (upper, -225, 194, 0, 1), (narrow, -209, 212, 1, 1),
              (terrace, -176, 233, 0, 1), (cottage, -143, 246, 0, 1),
              (gallery, -239, -37, .11, .94), (upper, -177, -46, 1.01, .85),
              (narrow, -238, -66, 1.06, .86), (cottage, -201, -105, .08, .94),
              (gallery, 184, 104, 0, 1), (upper, 185, 126, 1, .96),
              (gallery, 202, 150, 2, .95), (cottage, 219, 175, 1, .98),
              (terrace, 232, 198, 0, 1), (gallery, 258, 190, 1, 1)]
    # 북쪽 큰길 좌우에는 마당을 사이에 둔 ㄱ자, ㄷ자 집채를 엇갈려 놓는다.
    for row, cz in enumerate((-364, -302, -238)):
        for col, cx in enumerate((-220, -151, -80, 31)):
            j = (row+col)%3
            x0 = cx + (6, -4, 1)[j]
            z0 = cz + (-6, 9, -2, 5)[(row*2+col)%4]
            blocks.extend([((broad, terrace, upper)[j], x0, z0-10, (.04, -.08, 0)[j], .96),
                           (narrow, x0+(-21 if j else 21), z0+9, 1 if j else 3, .93),
                           ((gallery, cottage, narrow)[j], x0+(-7, 5, 3)[j], z0+16, (2.04, 1.94, 2)[j], .86)])
    for row, cz in enumerate(range(-356, 90, 52)):
        for cx in (232, -484):
            cx += (3, -8, 7, -3)[row%4]
            blocks.extend([((broad, upper, gallery)[row%3], cx, cz, row%2*2+(.07, -.05, .02)[row%3], .93),
                           (narrow, cx+22, cz+4, 1, .9),
                           (cottage, cx-7, cz+18, (1.98, 2.09, 2)[row%3], .91)])
    blocks.extend([(gallery, 120, 57, 0, .86), (narrow, 146, 55, 0, .9),
                   (broad, 178, 53, 0, .9), (upper, 205, 94, 1, 1),
                   (upper, 235, 112, 0, 1), (gallery, 248, 140, 1, 1),
                   (gallery, 10, 194, .22, .86), (narrow, 54, 171, 0, .77)])
    # 남쪽 강변은 배를 대는 마당과 골목을 사이에 두고 규모가 다른 집채를 묶는다.
    blocks.extend([
        (gallery, -239, 217, 1, .95), (terrace, -220, 243, 2, .91),
        (cottage, -192, 237, 1, .96), (upper, -185, 214, 2, 1),
        (narrow, -163, 224, 1, .92), (broad, -143, 224, 2, .92),
        (gallery, -120, 239, 3, .88), (terrace, -94, 226, 2, .9),
        (cottage, -101, 245, 0, 1), (upper, -78, 245, 0, .92),
        (narrow, -57, 233, 1, 1), (gallery, -61, 212, 2, .83),
        (upper, -180, -112, 1, .84), (cottage, -234, -132, 1.1, .87),
        (terrace, -179, -80, 1, .82), (cottage, 108, 180, 2, .86),
         (broad, 151, 219, 2, .94),
        (narrow, 177, 239, 2, .88), (upper, 209, 251, 0, .92)])
    # 바깥 성벽과 안쪽 민가 사이에는 서로 마주 보는 작은 안뜰과 샛길을 남긴다.
    for side, edge in ((1, 281), (-1, -509)):
        for j, z in enumerate((-348, -279, -217, -133, -63, 15, 89, 162)):
            x = edge - side*(2, 10, 4, 0, 7)[j%5]
            blocks.extend([((upper, gallery, terrace)[j%3], x, z, (1.04, 2, .06)[j%3], .88),
                           ((cottage, narrow)[j%2], x+side*5, z+23, (2.1, 3, 1.92)[j%3], .82)])
    blocks.extend([(gallery, 278, -178, .08, .87), (upper, 281, 135, 1, .9),
                   (narrow, 278, -25, 2, .84), (terrace, -482, 142, 1, .9),
                   (cottage, -465, 166, .09, .91), (gallery, -490, 205, 2, .97)])
    # 촉금 공방에서 북문으로 이어지는 뒷골목. 긴 집은 길을 따라, 낮은 부속채는 마당을 향한다.
    import shapely
    from shapely.affinity import rotate

    def footprint(pieces, cx, cz, turn, scale):
        extents = (hi[list(pieces)].max(0)-lo[list(pieces)].min(0))*scale*.5
        a, b = extents[0], extents[2]
        return rotate(shapely.box(cx-a, cz-b, cx+a, cz+b), -90*turn)

    occupied = [footprint(*block) for block in blocks if block[1]<65 and block[2]<0]
    lanes = shapely.union_all([shapely.box(-249,-207,-53,-194),
                               shapely.box(-169,-390,-160,-185),
                               shapely.box(-123,-390,-115,-200),
                               shapely.box(-248,-276,60,-268),
                               shapely.box(-61,-390,5,-186)])
    lots = shapely.union_all([shapely.box(-247,-170,-158,-27),
                              shapely.box(-247,-388,60,-190)]).difference(lanes)
    added = 0
    for j, (cx, cz) in enumerate(((-198,-42),(-218,-89),(-186,-135),(-235,-161),(-184,-159),
                                  (-206,-223),(-139,-229),(-93,-213),(-228,-252),(-183,-244),
                                  (-187,-311),(-143,-256),(-98,-288),(-234,-327),(-172,-345),
                                  (-85,-339),(-141,-324),(-205,-375),(37,-336),(32,-215))):
        for k, (dx,dz) in enumerate(((0,0),(18,3),(-17,-4),(4,18),(-6,-17))):
            piece = (upper, gallery, cottage, narrow, cottage)[(j+k)%5]
            block = (piece, cx+dx, cz+dz, (0,1,3,2,0)[k]+(.07,-.04,.02)[j%3], (.86,.78,.91)[(j+k)%3])
            plot = footprint(*block)
            if lots.contains(plot) and all(plot.distance(other)>2.2 for other in occupied):
                occupied.append(plot)
                blocks.append(block)
                added += 1
    print('촉금 공방과 북문 뒷골목 추가 민가', added)
    # 둔영 앞쪽 기와담과 같은 부재로 과녁 뒤와 북쪽의 빈 구간을 잇는다.
    fence = (2609, 2612, 2624)
    blocks.extend([(fence, 201, z, 0, .85) for z in (-39, -11, 17)])
    blocks.extend([(fence, 186, 30, 1, .92),
                   (fence, 188, -52, 1, .8), (fence, 162, -52, 1, .8)])
    v, i = streets(game)
    struct.pack_into("<f", data, model.index(b"GM1G")+20, -52000)
    return bridges(ca.append_buildings(model, data, labels, lo, hi, v, i, blocks))


def bridges(model):
    # 서쪽 돌다리의 본체와 난간은 각각 다른 정점 묶음에 있다.
    data = bytearray(model)
    for buf in (1, 0):
        sec = cover.sections(data)
        vp, stride, n = cover.buffers(data, *sec[cover.VERTICES], 16, lambda _, s, n: (s, n), 1)[buf]
        ip, width, count = cover.buffers(data, *sec[cover.INDICES], 12, lambda n, b, _: (b//8, n), 4)[buf]
        table = np.ndarray((10, 14), '<u4', data, sec[cover.PARTS][0])
        row = 9 if buf else 0
        base, length, first, num = map(int, table[row, 10:14])
        length += base
        num += first
        vertices = np.ndarray((n, 12), '<f4', data, vp)
        indices = np.frombuffer(data, '<u'+str(width), count, ip).reshape(-1, 3)
        use = np.arange(count//3) < num//3
        if buf:
            p = vertices[indices[:, 0]]
            use &= (p[:, 0] < -25000) & (p[:, 0] > -28640) & ((abs(p[:, 2]-11156)<2) | (abs(p[:, 2]-12660)<2))
        ids, local = np.unique(indices[use], return_inverse=True)
        original = vertices[ids].copy()
        local = local.ravel()
        assert ids.max() < length and len(ids) == (28 if buf else 169)
        extra = []
        for cx, scale in ((-26, 2.05), (73, 1.12)):
            block = original.copy()
            block[:, 0] += 26827
            block[:, 2] -= 11912
            block[:, 1] *= ARCH
            block[:, 2] *= scale
            block[:, 3:6] /= (1, ARCH, scale)
            block[:, 8:11] *= (1, ARCH, scale)
            for col in (3, 8):
                vec = block[:, col:col+3]
                vec /= np.maximum(np.linalg.norm(vec, axis=1, keepdims=True), 1e-6)
            for k in (0, 3, 8):
                block[:, k], block[:, k+2] = block[:, k+2].copy(), -block[:, k].copy()
            block[:, 0] += cx*100
            block[:, 2] += mooring(cx)[1]*100
            extra.append(block)
        added = [local+length, local+length+len(ids)]
        if buf:
            # 궁성 해자 난간의 윗단과 아랫단을 양쪽 강둑에 맞춰 잇는다.
            template = vertices[[552, 556]].copy()
            for side in (-1, 1):
                bank = PATH + NORMAL*(side*10.45)
                distance = np.r_[0, np.cumsum(np.linalg.norm(np.diff(bank, axis=0), axis=1))]
                post = np.repeat(template[None, :, :], len(bank), axis=0)
                post[:, :, 0] = bank[:, :1]*100
                post[:, :, 2] = bank[:, 1:]*100
                post[:, :, 1] = template[:, 1]*.69+32
                post[:, :, 6] = template[:, 6]+distance[:, None]*.019
                post[:, :, 3] = NORMAL[:, :1]*side
                post[:, :, 5] = NORMAL[:, 1:]*side
                post[:, :, 8] = NORMAL[:, 1:]
                post[:, :, 10] = -NORMAL[:, :1]
                start = length+sum(map(len, extra))
                for j, (a, b) in enumerate(zip(bank, bank[1:])):
                    if a[0] < -241 or b[0] > 302:
                        continue
                    if a[0] < -10 and b[0] > -42 or a[0] < 82 and b[0] > 64:
                        continue
                    if side == 1 and a[0] < 35 and b[0] > 22:
                        continue
                    added.append(start+2*j+np.array([0,1,3,0,3,2,0,3,1,0,2,3]))
                extra.append(post.reshape(-1, 12))
        nv, ni = sum(map(len, extra)), sum(map(len, added))
        table[row, 11] += nv
        table[row, 13] += ni
        table[row+1:10 if buf else 8, 10] += nv
        table[row+1:10 if buf else 8, 12] += ni
        indices[num//3:] += nv
        del vertices, indices, table
        dv, di = nv*stride, ni*width
        for at, change in ((8, dv+di), (data.index(b'GM1G')+8, dv+di),
                           (sec[cover.VERTICES][0]-8, dv), (vp-8, nv),
                           (sec[cover.INDICES][0]-8, di), (ip-12, ni)):
            struct.pack_into('<I', data, at, u32(data, at)+change)
        data[ip+num*width:ip+num*width] = np.concatenate(added).astype('<u'+str(width)).tobytes()
        data[vp+length*stride:vp+length*stride] = np.vstack(extra).tobytes()
    return bytes(data)


def terrain(game):
    import shapely
    body = bytearray(game.load(ca.GROUND))
    sec = cover.sections(body)
    vp, stride, n = cover.buffers(body, *sec[cover.VERTICES], 16, lambda _, s, n: (s, n), 1)[0]
    ip, width, count = cover.buffers(body, *sec[cover.INDICES], 12, lambda n, b, _: (b//8, n), 4)[0]
    vertices = np.ndarray((n, 12), '<f4', body, vp)
    x, _, z = vertices[:, :3].T
    x[x < -44000] -= WEST*100
    x[x > 24000] += EAST*100

    # 서쪽 수로의 기존 벽 경계와 지면을 합류부 양쪽에 맞춘다.
    edge = abs(x+25067)<2
    z[edge & (abs(z-13029)<2)] = 13900
    z[edge & (abs(z-16076)<2)] = 15900
    # 수로의 양쪽 윤곽을 지면에서 뺀 뒤 원래 삼각형의 무늬 좌표를 보간한다.
    cut = shapely.LineString(PATH).buffer(9.93, cap_style="flat")
    assert cut.is_valid
    triangles = np.frombuffer(body, '<u2', count, ip).reshape(-1, 3)
    extra, indices = [], []
    for tri in triangles[38:]:
        if edge[tri].all() and z[tri].min()==13900 and z[tri].max()==15900:
            continue
        corners = vertices[tri].astype(float)
        xz = corners[:, [0, 2]]/100
        poly = shapely.Polygon(xz)
        if xz[:, 1].max() < 123 or poly.area < .0001 or not poly.intersects(cut):
            indices.extend(tri)
            continue
        inverse = np.linalg.inv(np.column_stack((xz, np.ones(3))))
        for piece in shapely.constrained_delaunay_triangles(poly.difference(cut)).geoms:
            coords = np.array(piece.exterior.coords)[:3]
            if piece.exterior.is_ccw != poly.exterior.is_ccw:
                coords = coords[::-1]
            indices.extend(range(n+len(extra), n+len(extra)+3))
            extra.extend(np.column_stack((coords, np.ones(3))) @ inverse @ corners)
    # 성벽 안쪽의 늘어난 띠에도 기존 지면의 계절별 풀밭과 흙길을 반복한다.
    for left, right in ((-530,-450),(207,306)):
        for a in np.arange(left, right, 38):
            for b in np.arange(-410, 212, 48):
                patch = shapely.box(a,b,min(a+38,right),min(b+48,212)).difference(cut)
                for piece in shapely.constrained_delaunay_triangles(patch).geoms:
                    coords = np.array(piece.exterior.coords)[:3]
                    if piece.exterior.is_ccw:
                        coords = coords[::-1]
                    band = np.tile(vertices[50],(3,1))
                    band[:,0] = coords[:,0]*100
                    band[:,1] = 18
                    band[:,2] = coords[:,1]*100
                    band[:,3:6] = (0,1,0)
                    u = abs((coords[:,0]-left)%76-38)
                    v = abs((coords[:,1]+410)%96-48)
                    band[:,6] = .735+u/810
                    band[:,7] = .484+v/770
                    indices.extend(range(n+len(extra),n+len(extra)+3))
                    extra.extend(band)
    del triangles, vertices, x, z, tri, _
    pa = sec[cover.PARTS][0]+56
    # 16비트 꼭짓점 번호 뒤의 다음 구역을 4바이트 경계에 맞춘다.
    if len(indices) % 2:
        indices.extend([indices[-1]]*3)
    dv, di = len(extra)*stride, (len(indices)+114-count)*width
    for at, change in ((8, dv+di), (body.index(b'GM1G')+8, dv+di), (vp-24, dv), (vp-8, len(extra)),
                       (ip-20, di), (ip-12, di//2), (pa+44, len(extra)), (pa+52, di//2)):
        struct.pack_into('<I', body, at, u32(body, at)+change)
    body[ip+228:ip+count*2] = np.array(indices, '<u2').tobytes()
    body[vp+n*stride:vp+n*stride] = np.asarray(extra, '<f4').tobytes()
    return body


# 장면 27에만 새 동작 목록을 연결한다. 다른 도시가 공유하는 원본은 그대로 둔다.
def pedestrians(game, append, package):
    source = 0x3C0A50F8
    motions = bytearray(game.load(source))
    east = 0x87BA3CB1
    keys = (0x493DFDAA, 0x0F735BCB, 0x1B65634B, 0xC804EC94, 0x62A5AF15,
            0xA7D01F8D, 0x6E057DAE, 0x622F4916, 0x2C775E15, 0xEBFF298B, 0x2140AE8D, east)
    for key in keys:
        original = game.load(key)
        data = bytearray(original)
        bones = u32(data, 48) & 65535
        base = (52+8*bones+15) & ~15
        if data[:8] != b'_A1G2400' or len(data) != 16*u32(data, 8) or base+64*(bones-1) != 16*u32(data, 20):
            raise ValueError(f'성도 동작 표 형식 확인 필요 {key:08X}')
        center = mooring(73 if key == east else -26)[1]*100
        for bone in range(1, bones-1):
            # 일곱 곡선 중 마지막 세 개가 이동 좌표다. 시각은 각 구간의 끝을 나타낸다.
            row = base+64*bone
            count, offset = struct.unpack_from('<II', original, row+52)
            start = row+16*offset
            z = np.frombuffer(original, '<f4', 4*count, start).reshape(-1, 4)
            times = np.frombuffer(original, '<f4', count, start+16*count)
            # 옛 장터를 동서로 통과하던 행렬은 남문에서 중앙교를 건너 서쪽 원본 다리로 이어진다.
            if key in (0xEBFF298B, 0x2140AE8D):
                curves = []
                for col in (36, 44, 52):
                    n, off = struct.unpack_from('<II', original, row+col)
                    pos = row+16*off
                    f = np.frombuffer(original, '<f4', 4*n, pos).reshape(-1, 4)
                    t = np.frombuffer(original, '<f4', n, pos+16*n)
                    curves.append((np.r_[0., t], np.r_[f[:, 3], f[-1].sum()]))
                times = np.linspace(0, 200, 2001, dtype='<f4')
                x, y, depth = [np.interp(times, t, f) for t, f in curves]
                lane = -3200+180*bone
                # 남문 큰길에서 궁성 앞을 지나 서쪽 길에 합류한다.
                distance = np.hypot(np.diff(x), np.diff(depth))
                remaining = np.r_[np.cumsum(distance[::-1])[::-1], 0.]
                join = np.flatnonzero(x <= -7500)[0]
                length = remaining[:join]-remaining[join]
                x[:join] = np.interp(length, [0, 3250, 4050, 4500], [x[join], lane-700, lane-150, lane])
                depth[:join] = np.interp(length, [0, 3250, 4050, 4500, 60000],
                                         [depth[join], 12000, 12450, 12900, 68400])
                count = len(times)-1
                for col, values in ((36, x), (52, depth)):
                    line = np.zeros((count, 4), '<f4')
                    line[:, 3] = values[:-1]
                    line[:, 2] = np.diff(values)
                    struct.pack_into('<II', data, row+col, count, (len(data)-row)//16)
                    data.extend(line.tobytes())
                    data.extend(times[1:].tobytes())
                times = times[1:]
                depth = depth[:-1]
            else:
                depth = z[:, 3]
            if key == east:
                # 둔영 동쪽 담을 돌아가는 길에서만 가로 좌표를 보정한다.
                n, off = struct.unpack_from('<II', original, row+36)
                pos = row+16*off
                xs = np.frombuffer(data, '<f4', n*4, pos).reshape(-1, 4)
                xt = np.frombuffer(original, '<f4', n, pos+16*n)
                delta = np.interp(np.r_[0, xt], np.r_[0, times[:-1]], depth)
                delta = np.interp(delta, [-10500, -6500, 4500, 7400], [0, 1250, 1250, 0])
                xs[:, 3] += delta[:-1]
                xs[:, 2] += np.diff(delta)
                del xs
            heights = np.interp(abs(depth-center), [0, 503, 909, 1211, 1816, 1860],
                                [648, 573, 410, 248, 22, 0])*ARCH
            if not heights.any():
                continue
            if key in (0xEBFF298B, 0x2140AE8D):
                heights += y[:-1]
            elif u32(original, row+44) != 1:
                raise ValueError('기존 높이 동작 확인 필요')
            # 원래 보폭과 속도를 유지하고 교량 위에서만 새 높이를 선형 보간한다.
            turn = np.flatnonzero(np.r_[True, np.diff(heights) != 0] | np.r_[np.diff(heights) != 0, True])
            turn = np.r_[turn[turn > 0], count]
            heights = np.r_[heights, 0.]
            frames = np.zeros((len(turn), 4), '<f4')
            frames[:, 3] = heights[turn-1]
            frames[:, 2] = heights[turn]-heights[turn-1]
            struct.pack_into('<II', data, row+44, len(turn), (len(data)-row)//16)
            data.extend(frames.tobytes())
            data.extend(times[turn-1].tobytes())
            data.extend(bytes(-len(data)%16))
        struct.pack_into('<I', data, 8, len(data)//16)
        new = name_key(f'chengdu/walk/{key:08x}')
        append.put(new, bytes(data), key)
        struct.pack_into('<I', motions, motions.index(struct.pack('<I', key)), new)
    table = name_key('chengdu/walk')
    append.put(table, bytes(motions), source)
    struct.pack_into('<I', package, package.index(struct.pack('<I', source)), table)


def river(game, append):
    key = name_key('package27')
    package = bytearray(game.load(key))
    old, new = 0x4B95D887, name_key('chengdu/river')
    struct.pack_into('<I', package, package.index(struct.pack('<I', old)), new)
    water = bytearray(game.load(old))
    start = u32(water, 8)
    length = u32(water, start+8)
    flow = water[start:start+length]
    p = 28+12*u32(flow, 24)
    west = bytearray(flow)
    struct.pack_into('<I', west, 12, name_key('chengdu/west'))
    struct.pack_into('<f', west, p+4, -100*DEPTH)
    struct.pack_into('<3f', flow, p, 5200, -100*DEPTH, 10800)
    struct.pack_into('<4f', flow, p+56, .36, .52, .46, .62)
    struct.pack_into('<2f', flow, p+100, 9400, 11200)
    struct.pack_into('<8f', flow, p+108, 0, 0, 0, 62200, 0, 0, -14900, 62200)
    struct.pack_into('<8f', flow, p+148, .41, .12, .31, .024, .28, -.13, .38, .019)
    water[start:start+length] = flow
    water.extend(west)
    struct.pack_into('<I', water, 16, 3)
    struct.pack_into('<I', water, 24, len(water))
    append.put(new, bytes(water), old)
    # 자택은 원래 조명 묶음 8을 유지하고 사당만 별도의 묶음으로 켠다.
    lights = 0xBF263E68
    local = name_key('chengdu/lights')
    struct.pack_into('<I', package, package.index(struct.pack('<I', lights)), local)
    lamps = bytearray(game.load(lights))
    lamp = None
    at = u32(lamps, 8)
    for _ in range(u32(lamps, 16)):
        size = u32(lamps, at+8)
        ident = u32(lamps, at+12)
        pos = 28+12*u32(lamps, at+24)
        # 시장과 주점의 강조광을 건물과 같은 거리만큼 옮긴다.
        if ident in (0x075F39FA, 0x953D79EB):
            x, y, z = struct.unpack_from('<3f', lamps, at+pos)
            dx, dz = (2600, -4600) if ident == 0x075F39FA else (0, 7800)
            struct.pack_into('<3f', lamps, at+pos, x+dx, y, z+dz)
        elif ident == 0xAF890CDD:
            lamp = lamps[at:at+size]
            struct.pack_into('<I', lamp, 12, name_key('chengdu/shrine'))
            struct.pack_into('<I', lamp, size-4, 30)
            struct.pack_into('<3f', lamp, pos, 6750, 8100, -36400)
            struct.pack_into('<3f', lamp, pos+28, 4.4, 3.72, 3.08)
            struct.pack_into('<3f', lamps, at+pos, 8606, 5211, 13242)
        at += (size+3)&~3
    if lamp is None:
        raise ValueError('성도 자택 조명이 없습니다')
    lamps.extend(lamp)
    struct.pack_into('<I', lamps, 16, u32(lamps, 16)+1)
    struct.pack_into('<I', lamps, 24, len(lamps))
    append.put(local, bytes(lamps), lights)
    pedestrians(game, append, package)
    append.put(key, bytes(package), key)


def layout(game):
    a = bytearray(game.load(name_key('scene27/5')))
    at = u32(a, 8)
    out = a[:at]
    count = 0
    # 남쪽 두 둑을 횡단하던 보행 무리. 궁문에서 남문으로 걷는 무리는 중앙 돌다리 위로 통과한다.
    routes = {0xB035D400, 0x79BFA79A, 0xE81488BC, 0x97FB40C0,
              0x4CB189B8, 0x5D24B1FD, 0xF64BF23C, 0xFED40081, 0x3CD5FF01, 0xB38A4979}
    plants = {0x352E6BF2, 0xA96DA451, 0x2D40B2C7, 0xA17FEB26}
    villagers = {0xB7BADC22, 0x9993E224, 0x6417BB1E, 0x74783ADC, 0xE30706DE, 0xDBE77B3F,
                 0xBC4324A5, 0x1BBC2623, 0xC762766E, 0x15BF2385}
    for _ in range(u32(a, 16)):
        end = at+((u32(a, at+8)+3) & ~3)
        kind = u32(a, at+20)
        if kind in routes:
            at = end
            continue
        pos = at+28+12*u32(a, at+24)
        px, y, pz = struct.unpack_from('<3f', a, pos)
        x, z = px/100-26, pz/100+146
        if kind in (0x0580501C, 0x8B11F2B9, 0xC825895A):
            pz = -14600
        elif kind == 0xC9762A02:
            px -= 1450
        # 원본 시장의 일곱 무리를 새 장터로 옮긴다.
        elif kind in (0x4C2C18A3, 0x64A0FB88, 0x7B225A76, 0x83A7D534, 0xA652C389, 0xBB78E817, 0xD21F3F88):
            px += 1900
            pz -= 5700
        elif kind in (0x53D02078, 0xC81B5BE0, 0xF27D83D9):
            px, pz = (156-(z-22)+26)*100, (-11+(x-142)-146)*100
        elif (kind in plants | villagers or kind == 0xA57E5C47) and 73 < x < 132 and 189 < z < 257:
            px += 900
            pz -= 400
        elif kind in plants | villagers:
            if kind in plants and abs(x-94)<27 and abs(z+280)<27:
                px += 3100 if x>94 else -3100
            if -8 < x < 70 and 118 < z < 184:
                pz += 7800
            elif 74 < x < 153 and 113 < z < 191:
                px += 2600
                pz -= 4600
                if kind in plants and px > 19200 and pz > -1600:
                    px += 1650
            elif 100 < x < 209 and -67 < z < 74:
                px += 10800
            elif -190 < x < -151 and -175 < z < 55:
                px -= 3600
            if np.min(np.linalg.norm(PATH-[px/100-26, pz/100+146], axis=1)) < 15:
                at = end
                continue
        struct.pack_into('<3f', a, pos, px, y, pz)
        out.extend(a[at:end])
        count += 1
        at = end
    struct.pack_into('<I', out, 16, count)
    struct.pack_into('<I', out, 24, len(out))
    return bytes(out)


def build(files, folder, original, output):
    game = pack.source(files, folder)[-1]
    records = {u32(r, 36): r for r in pack.records((original/'root.records').read_bytes(), 0)}
    game.index.update(records)
    append = stage.Append(game)
    append.data = bytearray((original/'stage.data').read_bytes())
    footer = append.data[-136:]
    if footer[24:32] != b'CAWORK01' or footer[-8:] != b'JYQUAY03' or original.resolve() == output.resolve():
        raise ValueError('장안과 건업이 포함된 원본과 별도의 출력 폴더가 필요합니다')
    del append.data[-136:]
    game.tails[stage.DATA_FILE] = (0, append.data)
    lists = stage.TextureLists(game, append)
    models = {HOUSES: name_key('chengdu/streets')}
    append.put(models[HOUSES], houses(game), HOUSES)
    # 사계절이 공유하는 궁성 세 종류를 모두 열어 둔다.
    for key in (0x66D190B4, 0xAD5A0315, 0xF3E27576):
        models[key] = name_key(f'chengdu/{key:08x}')
        append.put(models[key], east_gate(game.load(key)), key)
    wall = bytearray(game.load(WALL))
    sec = cover.sections(wall)
    for at, stride, n in cover.buffers(wall, *sec[cover.VERTICES], 16, lambda _, s, n: (s, n), 1):
        x = np.ndarray((n,), '<f4', wall, at, (stride,))
        x[x < -25500] -= WEST*100
        x[x > 15500] += EAST*100
    for key, body in ((WALL, wall), (ca.GROUND, terrain(game))):
        for offset, shift in ((20, -WEST), (32, EAST)):
            at = body.index(b'GM1G')+offset
            struct.pack_into('<f', body, at, struct.unpack_from('<f', body, at)[0]+shift*100)
        models[key] = name_key(f'chengdu/{key:08x}')
        append.put(models[key], bytes(body), key)
    placement = name_key('scene27/5')
    append.put(placement, layout(game), placement)
    river(game, append)
    for season in (stage.BASE, stage.WINTER):
        scene = name_key(f'scene27/{season}')
        data = game.load(scene)
        if season == stage.BASE:
            changes = {pos: models[u32(data, pos)] for at, _, _, kind in stage.scene_records(data)
                       if kind == cover.OBJECT for pos, _, _, field in stage.fields(data, at)
                       if field == cover.OBJECT_MODEL and u32(data, pos) in models}
            assert set(changes.values()) == set(models.values())
            data = stage.patched(data, changes)
        color = lists.color(u32(data, stage.materials(data)[ca.COURT]))
        cloth = name_key(f'chengdu/textiles/{season}')
        picture = bytearray(game.load(name_key(f'changan/textiles/{season}'))[:pack.G1T_HEAD])
        sheet = ca.cloth_sheet(True if season == stage.WINTER else None, chengdu=True)
        paving = sheet.crop((2560,3072,3072,3584))
        if season == stage.WINTER:
            snow = np.random.default_rng(713)
            y, x = np.mgrid[:512,:512]
            drift = np.asarray(Image.fromarray(snow.normal(size=(11,11)).astype('f')).resize(
                (512,512), Image.Resampling.BICUBIC))
            wear = np.maximum(abs(x-256),abs(y-256))/224
            snow_cover = (.19+.43*wear**2+.13*drift+snow.normal(0,.04,x.shape)).clip(0,.86)
            rock = np.asarray(paving.convert('RGB'),float)
            rock += ([218,224,226]-rock)*snow_cover[:,:,None]
            paving = Image.fromarray(rock.astype('uint8'))
        sheet.paste(paving, (0,0))
        # 청회색 기왓골의 밝은 등과 어두운 이음매를 입체 기와 간격에 맞춘다.
        y, x = np.mgrid[:256,:512]
        ridge = np.cos((x-32)*math.tau/22.4)
        seam = (y-32)%24
        shade = 14*ridge-17*(seam<3)+7*(seam==4)+3*np.sin(.21*x+.1*y)
        tile = [68,77,83]+shade[:,:,None]
        if season == stage.WINTER:
            snow_cover = .62-.18*ridge+.12*drift[:256]-.18*(seam<3)-.24*(y/256)**4
            tile += ([218,224,227]-tile)*snow_cover.clip(.04,.92)[:,:,None]
        sheet.paste(Image.fromarray(tile.clip(0,255).astype('uint8')), (2560,3840))
        # 배 전용 삼베. 경사와 위사, 염색한 덧단과 박음질을 서로 다른 크기로 넣는다.
        rng = np.random.default_rng(27)
        y, x = np.mgrid[:1024, :1024]
        seam = (y*3)%1024
        fold = np.cos(.069*x+.8*np.sin(.017*y)) + .36*np.sin(.15*x+.033*y)
        warp = 7*np.sin(x*1.55)+6*np.cos(y*2.05)+3*np.sin((x+y)*.8)
        shade = warp + rng.normal(0, 5, x.shape) + 9*fold - 36*(abs(x-512)/512)**4
        shade += 7*np.sin(.024*y+.3*np.cos(.019*x))
        rgb = np.array([[186,154,109],[119,141,143],[166,117,86]])[(y*3)//1024]+shade[:, :, None]
        edge = np.minimum(abs(x-32), abs(x-992))
        rgb[edge<34] *= [.39,.46,.49]
        rgb[(edge>21)&(edge<25)] += [93,75,45]
        rgb[(edge<13)&(x%4<2)&(y%11<6)] += 48
        rgb[(seam<51)|(seam>973)] *= .62
        rgb[(abs(seam-65)<4)|(abs(seam-959)<4)] *= .55
        if season == stage.WINTER:
            rgb += (np.array([222,229,231])-rgb)*(.65*np.sin(np.pi*x/1024)**3)[:, :, None]
        sheet.paste(Image.fromarray(np.clip(rgb,0,255).astype('uint8')), (3072,3072))
        for index, key in enumerate((0x46290F54, 0x4D8E4473, 0xF7C343F0)):
            sprite = Image.frombytes("RGBA", (256, 128), game.load(key)[pack.G1T_HEAD:], "bcn", 7)
            sheet.paste(sprite.crop((0,0,64,64)).resize((256,256), Image.Resampling.NEAREST), (256*index,3840))
        settings = ca.bc.BC7EncSettings.from_profile('alpha_fast')
        picture[36], picture[38] = 0xB0, 0xCC
        for level in range(11):
            size = 4096 >> level
            mip = sheet.resize((size, size), Image.Resampling.LANCZOS)
            picture.extend(ca.bc.compress_blocks_bc7(ca.bc.RGBASurface(mip.tobytes(), size, size), settings))
        struct.pack_into("<I", picture, 8, len(picture))
        append.put(cloth, bytes(picture), stage.W07)
        append.put(scene, lists.recolor(data, data, f'chengdu/textiles/{season}', {color: cloth}), scene)
    append.build()
    records.update({u32(r, 36): r for r in append.added})
    game.index.update(records)
    for key, (contents, _) in append.contents.items():
        if game.load(key) != contents:
            raise ValueError(f'성도 재검사 실패 {key:08X}')
    for site in COURTS:
        coords = np.asarray(site).reshape(2, 3) + (26, 0, -146)
        append.data.extend((coords*100).astype('<f4').tobytes())
    append.data.extend(b'CDYARD01')
    for site in SITES:
        coords = np.asarray(site).reshape(2, 3) + (26, 0, -146)
        append.data.extend((coords*100).astype('<f4').tobytes())
    append.data.extend(b'CDLOOM01'+footer)
    output.mkdir(parents=True, exist_ok=True)
    (output/'stage.data').write_bytes(append.data)
    (output/'root.records').write_bytes(pack.join_records(records.values()))
    print('성도 추가 용량', len(append.data)-(original/'stage.data').stat().st_size)


if __name__ == '__main__':
    build(*map(Path, sys.argv[1:]))
