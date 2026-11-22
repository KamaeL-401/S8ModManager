import struct, zlib, re
def load(path=r'C:\Program Files (x86)\Steam\steamapps\common\SAN8R\0001_PK_KR\GameMsg.bin'):
    b = open(path, 'rb').read()
    size, chunk, count = struct.unpack_from('<III', b, 4)
    out = bytearray(); pos = 0x800
    for i in range(count):
        stored = struct.unpack_from('<I', b, pos)[0]
        out += zlib.decompress(b[pos + 4:pos + 4 + stored])
        pos = (pos + 4 + stored + 0x7F) & ~0x7F
    groups = []
    n = struct.unpack_from('<I', out, 0)[0]
    for g in range(n):
        off, sz = struct.unpack_from('<II', out, 4 + 8 * g)
        grp = out[off:off + sz]
        cnt = struct.unpack_from('<I', grp, 0)[0] if sz >= 4 else 0
        offs = list(struct.unpack_from('<%dI' % cnt, grp, 4)) + [sz]
        groups.append([bytes(grp[offs[k]:offs[k + 1]]) for k in range(cnt)])
    return groups
def text(cell):
    s = cell.decode('utf-16-le', errors='replace') if len(cell) % 2 == 0 else cell[:-1].decode('utf-16-le', errors='replace')
    return re.sub(r'[\x00-\x08\u0700-\u07ff\u0500-\u05ff]', '', s)
def raw(cell):
    # strip control bytes 05/07 pairs then decode
    out = bytearray(); i = 0
    while i + 1 < len(cell):
        if cell[i] in (5, 7) and cell[i + 1] < 0x20 and False: i += 1; continue
        out += cell[i:i + 2]; i += 2
    return out.decode('utf-16-le', errors='replace')
G = None
def get(key):
    global G
    if G is None: G = load()
    g, i = divmod(key, 20000)
    if g < len(G) and i < len(G[g]): return G[g][i]
    return None
if __name__ == '__main__':
    import sys
    for k in sys.argv[1:]:
        c = get(int(k, 0)); print(k, c.hex()[:80] if c else None, repr(c.decode('utf-16-le', 'replace')) if c else '')
def plain(cell):
    if cell is None: return None
    out = ''; i = 0; intext = False
    while i < len(cell):
        if cell[i:i+3] == b'\x07\x07\x01': intext = True; i += 3
        elif cell[i:i+3] == b'\x07\x07\x02': intext = False; i += 3
        elif intext and i + 1 < len(cell): out += cell[i:i+2].decode('utf-16-le', 'replace'); i += 2
        elif cell[i] == 2 and i + 1 < len(cell): out += '{%d}' % (cell[i+1] - 0x3c); i += 2
        else: i += 1
    return out
