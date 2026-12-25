"""Read-only Steam PK assets + bounded instruction tests. Requires pefile, unicorn."""
import hashlib, json, mmap, struct, sys
from pathlib import Path
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_64
from unicorn.x86_const import UC_X86_REG_RSP, UC_X86_REG_RDX, UC_X86_REG_RAX, UC_X86_REG_RBX, UC_X86_REG_RIP

root = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(root / 'docs/research' / x) for x in ('engi_20261128', 'city-facility')]
from scene_commands import scene_commands, load_members
from scene_messages import load_messages
from extract_catalog import msg
from fdata import records, unpack


def sha(data):
    return hashlib.sha256(data).hexdigest()


def test(game, image):
    pe = pefile.PE(str(image), fast_load=True)
    b = pe.get_memory_mapped_image()
    scene = game / 'RES_PK/res_0004.bin'
    messages = game / '0001_PK_KR/GameMsg.bin'
    g = load_messages(messages)
    r = dict(hashes={f.name:sha(f.read_bytes()) for f in [scene, messages, image, game/'SAN8RPK.exe']},
             messages={k:msg.plain(g[k//20000][k%20000]) for k in (200350,220052,240310)}, assets={})
    ids = {args[0] for ar,sc,bl,j,w,op,args,*_ in scene_commands(load_members(scene))
           if op==940 and list(args[1:])==[2,0] and 4021<=args[0]<=4030}
    assert len(ids)==10

    for f, keys in [('0x777527e9',[0x0c6db03b,0xefadd18f]),('0x8baaa1ce',[0x7604bfa8,0xfac8c8d4])]:
        info='SystemDefaultG1e' if f=='0x777527e9' else 'SystemDefault'
        names=(game/'0002'/(info+'.fdata.info')).read_text(encoding='utf8')
        with (game/'0002'/(f+'.fdata')).open('rb') as fp, mmap.mmap(fp.fileno(),0,access=mmap.ACCESS_READ) as mm:
            for rec in records(mm):
                if rec[5] not in keys:continue
                ix=197+keys.index(rec[5])
                address=struct.unpack_from('<Q',b,0x2005a70+8*ix)[0]-pe.OPTIONAL_HEADER.ImageBase
                name=b[address:b.index(b'\0',address)].decode()
                key=f'{rec[5]:08x}'
                assert any(','+key+',' in line and 'CE1_'+name+'］' in line for line in names.splitlines())
                data=unpack(mm,rec)
                assert len(data)==rec[3]
                r['assets'][key]=[ix,name,f,len(data),sha(data)]

    assert len(r['assets'])==4
    with (game/'0002/0x29e70b6a.fdata').open('rb') as fp, mmap.mmap(fp.fileno(),0,access=mmap.ACCESS_READ) as mm:
        layout=unpack(mm,next(v for v in records(mm) if v[5]==0xb11ddc73))
        assert all(s in layout for s in (b'in_spouse', b'out_spouse'))
        r['relation_layout']=['b11ddc73',len(layout),sha(layout)]

    for site,dest in [(0x1793db9,0x1b12dc0),(0x1b1259f,0x1b0e800),(0x1b0e8cf,0x1b0fc80)]:
        assert b[site]==0xe8 and site+5+struct.unpack_from('<i',b,site+1)[0]==dest
    assert struct.unpack_from('<Q',b,0x26c9148)[0]-pe.OPTIONAL_HEADER.ImageBase==0x1b11ff0
    assert b[0x209cca8:].startswith(b'170_02_00_eff_relation\0')
    assert b[0x1b8ea06:0x1b8ea0b]==b'\xba'+struct.pack('<I',200350)
    u=Uc(UC_ARCH_X86,UC_MODE_64)
    u.mem_map(0x1000,0x3000000)
    for a,z in [(0x1b97a00,0x1b97bb0),(0x1b60302,0x1b6039a)]:
        u.mem_write(a,b[a:z])

    def ptr(a,x):u.mem_write(a,struct.pack('<Q',x))

    def run(a,z):
        u.reg_write(UC_X86_REG_RSP,0x8000)
        u.emu_start(a,z,count=300)
        assert u.reg_read(UC_X86_REG_RIP)==z

    ptr(0x8000,0x9000)
    for i in sorted(ids|set(range(4034,4040))):
        u.mem_write(0x5000,struct.pack('<4I',940,i,2,0))
        u.reg_write(UC_X86_REG_RDX,0x5000)
        run(0x1b97a00,0x9000)
        assert u.reg_read(UC_X86_REG_RAX)&255==1

    r['940_warning_predicate_pass']=16
    u.mem_write(0x2115810,b[0x2115810:0x2115880])
    u.mem_write(0x51a0,b'\x02')
    r['type_2_animation_calls']=[]

    for a,z,label in [(0x1b1071e,0x1b10786,'in_spouse'),(0x1b10800,0x1b1085d,'out_spouse')]:
        u.mem_write(a,b[a:z])
        u.reg_write(UC_X86_REG_RBX,0x5000)
        run(a,z)
        address=u.reg_read(UC_X86_REG_RDX)-pe.OPTIONAL_HEADER.ImageBase
        assert b[address:b.index(b'\0',address)].decode()==label
        assert b[z]==0xe8 and z+5+struct.unpack_from('<i',b,z+1)[0]==0x1ed4880
        r['type_2_animation_calls'].append([hex(z),label])

    from unicorn.x86_const import UC_X86_REG_RDI, UC_X86_REG_R14, UC_X86_REG_R12

    lo,hi=0x1bb374b,0x1bb37b1
    u.mem_write(lo,b[lo:hi])
    ptr(0xa048,0xb000)
    u.mem_write(0xb000,b'\xb8\x01\x00\x00\x00\xc3')

    # Isolate ordinary path. Special-person predicate returns false.
    u.mem_write(0x17b7ca0,b'\x31\xc0\xc3')
    ptr(0x6010,0x6200)
    ptr(0x6200,0xa000)
    ptr(0x6300,0xa000)
    u.mem_write(0x6208,b'\x07')
    r['940_suppress_flag_by_partner_sex_and_rank']={}

    for sex in (0,1):
        u.mem_write(0x6130,bytes([sex]))
        for rank in (None,10,12,13,14):
            ptr(0x6110,0 if rank is None else 0x6300)
            u.mem_write(0x6308,bytes([rank or 0]))
            u.reg_write(UC_X86_REG_RDI,0x6100)
            u.reg_write(UC_X86_REG_R14,0x6000)
            run(lo,hi)
            flag=u.reg_read(UC_X86_REG_R12)&255
            assert flag==int(rank!=10)
            r['940_suppress_flag_by_partner_sex_and_rank'][f'{sex}/{rank}']=flag

    # 1120 after event-city resolution. Synthetic valid city objects and world.
    world=0x100000
    ptr(0x2e98bc8,world)
    ptr(world+0xe0,0x6000)
    ptr(0x6000,0xa000)
    ptr(0xa048,0xb000)
    u.mem_write(0xb000,b'\xb8\x01\x00\x00\x00\xc3')

    for i in range(1,66):
        ptr(world+0x546808+8*i,0xc000+16*i)
        ptr(0xc000+16*i,0xa000)

    ptr(0x6020,0xc010)
    # Isolate the two limit constants with a synthetic expanded table, not a running mod.
    for cap in (51,65):
        u.mem_write(0x1b6030e,bytes([cap-1]))
        u.mem_write(0x1b60318,bytes([cap+1]))
        u.ctl_remove_cache(0x1b60302,0x1b6039a)

        for first in range(1,66):
            for visit in (0,first,first%65+1):
                ptr(world+0xf0,0xc000+16*visit if visit else 0)
                u.reg_write(UC_X86_REG_RAX,first)
                u.reg_write(UC_X86_REG_RBX,0)
                run(0x1b60302,0x1b6039a)
                assert u.reg_read(UC_X86_REG_RBX)==int(first<=cap and (visit or 1)==first)

        r['city_comparisons_cap_'+str(cap)]=195

    r['live_render_or_month_transition_tested']=False
    return r


if __name__=='__main__':
    print(json.dumps(test(*map(Path,sys.argv[1:])),indent=2,ensure_ascii=False))
