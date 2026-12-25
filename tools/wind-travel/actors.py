import sys,mmap,struct
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0,'docs/research/city-facility')
from fdata import records,unpack
import rider

out=Path("out/wind-travel")

import csv

dest=out/'travel'
dest.mkdir(exist_ok=True)
game=Path('out/scheme-battle-test/game/0002')
ids=[952,147,656,596,521,179,987,663,379,124,769,271,442,586,565,440]
models={f'MP{i:03}':id for i,id in enumerate(ids,1)}
models['MH001']=0
models['MA101']=rider.SHIP
models.update(MG024=9001,MG027=9002) # 일기토 모델이 없는 장수: 남자, 여자


def wanted(name):return name[5:10] in models and name.endswith('_1' if name[5:10]=='MA101' else '_A')


def names(group):
    with (game/(group+'.fdata.info')).open(encoding='utf8') as file:
        return {int(r[1],16):r[2].encode('ascii','ignore').decode() for r in list(csv.reader(file))[1:]}


def material_hash(name):
    return sum(ord(c)*pow(31,i+1,2**32) for i,c in enumerate(name)) & 0xffffffff


# 색 그림마다 짝이 되는 굴곡(n)·반사색과 거칠기(r)·그늘(o) 그림을 함께 쓴다.
MAPS={'alb':'','nmh':'n','rfr':'r','occ':'o'}
# 짝이 없거나 피부처럼 꾸밈이 다른 그림을 대신하는 한 점짜리 그림
PLAIN={'n':(128,128,255,255),'r':(10,10,10,140),'o':(255,255,255,255)}


def save_textures(colours,material_names):
    """색 그림 번호 → <번호>.bc, <번호>n.bc, <번호>r.bc, <번호>o.bc"""
    by_name={n:k for k,n in material_names.items()}
    needed={}

    for key in colours:
        for kind,mark in MAPS.items():
            if mark:(dest/f'{key:08x}{mark}.bc').write_bytes(struct.pack('<4I',1,1,1,28)+bytes(PLAIN[mark]))
            found=by_name.get(material_names[key].replace('_kidsalb','_kids'+kind))
            if found:needed.setdefault(found,[]).append((key,mark))

    with (game/'0xe42da9bb.fdata').open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as mm:
        for rec in records(mm):
            uses=needed.pop(rec[5],None)
            if not uses:continue
            blob=unpack(mm,rec)
            off=struct.unpack_from('<I',blob,12)[0]
            off+=struct.unpack_from('<I',blob,off)[0]
            fmt,wh=blob[off+1:off+3]
            width,height=1<<(wh&15),1<<(wh>>4)
            mips=blob[off]>>4
            start=off+8+(struct.unpack_from('<I',blob,off+8)[0] if blob[off+7]&16 else 0)
            formats={0x59:(71,8),0x5b:(77,16),0x5c:(80,8),0x5f:(98,16),0x60:(98,16),1:(87,4),2:(28,4)}

            for key,mark in uses:
                if mark and (fmt not in formats or width<4 or mark=='r' and fmt==0x59):continue
                dxgi,block=formats[fmt]
                unit=1 if fmt in (1,2) else 4
                sizes=[max(1,((width>>i)+unit-1)//unit)*max(1,((height>>i)+unit-1)//unit)*block for i in range(mips)]
                skip=next((i for i in range(mips) if max(width,height)>>i<=1024),0) if mark else 0
                at,length=start+sum(sizes[:skip]),sum(sizes[skip:])
                assert mips and len(blob)-at>=length
                (dest/f'{key:08x}{mark}.bc').write_bytes(struct.pack('<4I',width>>skip,height>>skip,mips-skip,
                    dxgi)+blob[at:at+length])

    assert not any(not mark for uses in needed.values() for _,mark in uses)


def main():
    char_names=names('Chara')
    material_names=names('Chara_material')
    textures={}

    for key,name in material_names.items():
        if name.startswith('R_G1T') and name.endswith('_kidsalb'):
            textures[material_hash(name[5:-8])]=key

    material_tables={}
    with (game/'0xabfa3235.fdata').open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as mm:
        for rec in records(mm):
            name=char_names.get(rec[5],'')
            if not name.startswith('R_MTL') or not wanted(name):continue
            blob=unpack(mm,rec)
            count=struct.unpack_from('<I',blob)[0]
            slots=[struct.unpack_from('<I',blob,16+12*i)[0] for i in range(count)]
            material_tables[name[5:10]]=[0 if '_BLEND_' in material_names[textures[k]] else textures[k] for k in slots]

    save_textures({key for slots in material_tables.values() for key in slots if key},material_names)

    blobs,clips={},{}
    for group,file,found in (('Chara','0xabfa3235',blobs),('SystemDefaultG1a','0x34cdafe5',clips)):
        table=names(group)
        with (game/(file+'.fdata')).open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as mm:
            for rec in records(mm):
                name=table.get(rec[5],'')
                if name.startswith('R_G1M') and wanted(name):found[name[5:10]]=unpack(mm,rec)
                elif name.startswith('R_G1A') and '_DUEL_' in name and name.endswith(('_0000',
                    '_0010')):found[name[5:]]=unpack(mm,rec)

    with ProcessPoolExecutor(7) as pool:
        jobs=[pool.submit(rider.convert,dest/f'{id}.mesh',m,blobs[m],blobs['MH001'],clips,material_tables[m]) for m,
            id in models.items() if m!='MA101']
        for job in jobs:print(*job.result(),flush=True)

    print(*rider.ship(dest/f'{rider.SHIP}.mesh',blobs['MA101'],material_tables['MA101']))


if __name__=='__main__':main()
