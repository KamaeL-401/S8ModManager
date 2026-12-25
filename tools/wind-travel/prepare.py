"""Prepare local travel bindings; no assets or game state are written to the installation."""
import csv
import json
import mmap
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root / 'docs/research/city-facility'))
from fdata import records, unpack


def prepare(coords, data, destination):
    mod = root / 'src/mods/S8.Pungun.Cities'
    cities = json.loads((mod/'map/cities-map.json').read_text(encoding='utf8'))['cities']
    config = json.loads((mod/'cities.json').read_text(encoding='utf8'))
    extra = config['cities']
    anchors = {}

    with coords.open(encoding='utf-8-sig') as f:
        for row in list(csv.reader(f))[1:]:
            key, name = row[:2]
            assert key not in anchors and cities[key]['name'] == name
            anchors[key] = {'name':name, 'xyz':list(map(float,row[4:7]))}

    # The Blender export is the retained 65-city base. expand67.py owns
    # both added castle instances and the twenty new road centre lines.
    assert set(anchors) == {str(i) for i in range(1,66)}
    overlay = {tuple(map(int,k.split('-'))) for k in
               json.loads(Path(__file__).with_name('roads67.json').read_text('utf8'))}
    links = set()

    for i,c in enumerate(extra[:14],52):
        assert anchors[str(i)]['name'] == c['name']
        for dest in c['neighbours']:
            if tuple(sorted([i,dest])) in overlay: continue
            assert str(dest) in anchors
            links.add(tuple(sorted([i,dest])))

    bindings = {}
    for label, archive, pattern, magic in (
        ('Chara','0xabfa3235',r'R_G1M［(?:MH001_HORSE_A|M[PG]\d+_.*)］', b'_M1G'),
        ('SystemDefaultG1a','0x34cdafe5',r'R_G1A［(?:50[1-4]_DUEL_|\d+_DUEL_F_GENERAL_).*］', b'_A2G'),
    ):
        with (data/(label+'.fdata.info')).open(encoding='utf8') as f:
            keys = {int(row[1],16):row[2] for row in csv.reader(f) if re.fullmatch(pattern,row[2])}
        assert keys
        with (data/(archive+'.fdata')).open('rb') as f, mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as mm:
            for rec in records(mm):
                key = rec[5]
                if key not in keys:
                    continue
                blob = unpack(mm,rec)
                assert blob[:4] == magic and len(blob) == rec[3], (keys[key],blob[:8])
                bindings[keys.pop(key)] = [archive, f'{key:08x}',len(blob)]
                if not keys:
                    break

        assert not keys, keys

    manifest = dict(anchors=anchors, addedEdges=sorted(links), duelCandidates=bindings)
    destination.write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf8')
    print(len(anchors),len(links),len(bindings))


if __name__ == '__main__':
    prepare(*map(Path,sys.argv[1:]))
