"""Reads the event script lists of the running game and saves each script's bytes."""
import json, struct, sys
sys.path.insert(0, r'C:\Users\lance\source\S8ModManager\docs\research\battle-ai\tools')
from live import *

base = [m for m in modules() if m[2].lower().endswith('san8rpk.exe')][0][0]
interp = q(base + 0x2E9C960)
world = q(base + 0x2E98BC8)
out = {'scripts': [], 'events': [], 'romances': []}
for off in (0x68, 0x50):
    head = q(interp + off)
    node = q(head)
    count = 0
    while node and node != head and count < 3000:
        value = q(node + 0x10)
        raw = rd(value, 0x40) or b''
        code = int.from_bytes(raw[0x28:0x30], 'little') if len(raw) >= 0x30 else 0
        out['scripts'].append({'list': off, 'index': count, 'head': raw.hex(),
                               'code': (rd(code, 0x600) or b'').hex() if code else ''})
        node = q(node)
        count += 1
    print(hex(off), count)
for number in range(0x4B1):
    event = q(world + 0x554E08 + number * 8)
    if event:
        out['events'].append({'number': number, 'address': event, 'raw': (rd(event, 0x110) or b'').hex()})
for number in range(301):
    romance = q(world + 0x583038 + number * 8)
    if romance:
        out['romances'].append({'number': number, 'address': romance, 'raw': (rd(romance, 0xC8) or b'').hex()})
json.dump(out, open(sys.argv[1], 'w'))
print(len(out['events']), len(out['romances']))
