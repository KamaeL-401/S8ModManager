"""Build the local 49th-slot battle lighting fixture from its RenderDoc XML/ZIP and game data."""
import argparse
import hashlib
import mmap
from pathlib import Path
import struct
import subprocess
import sys
import xml.etree.ElementTree as ET
import zipfile
import zlib
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'docs/research/city-facility'))
from fdata import records


def system_payload(archive, record):
    start, size, stored, expected = record[:4]
    pos, end = start + size - stored, start + size
    if stored == expected:
        return bytes(archive[pos:end])
    result = bytearray()

    while len(result) < expected:
        length, = struct.unpack_from('<H', archive, pos)
        if not length or pos + 10 + length > end:
            raise ValueError("Invalid system texture block")
        block = zlib.decompress(archive[pos+10:pos+10+length])
        if len(block) != min(expected-len(result), 16384):
            raise ValueError("Wrong decompressed block size")
        result.extend(block)
        pos += 10 + length

    return result


def field(node, name):
    return node.findtext(f"*[@name='{name}']")


def prepare(xml, game, dest):
    # RenderDoc resource IDs and draw indices below belong exclusively to this frame.
    if hashlib.sha256(xml.read_bytes()).hexdigest() != '6c1339fe1a49ff7623f8a57897266e41850ac8ef14cf23ecdf4e5c48ce581fc4':
        raise ValueError("Expected slot 49, frame 4454 (D3D11 XML export)")
    chunks = ET.parse(xml).find('chunks')
    keys = {0x42ed52ed, 0xb9da942c, 0xb2e4126f, 0xc62b9142, 0x363c30ee}

    with (game / '0x38f972af.fdata').open('rb') as stream, mmap.mmap(stream.fileno(), 0,
        access=mmap.ACCESS_READ) as archive:
        resources = {r[5]: system_payload(archive, r) for r in records(archive) if r[5] in keys}

    def texture(key, index):
        data = resources[key]
        table, count = struct.unpack_from('<II', data, 12)
        starts = [table+n for n in struct.unpack_from(f'<{count}I', data, table)] + [len(data)]
        start = starts[index]
        extra = struct.unpack_from('<I', data, start+8)[0] if data[start+7] & 16 else 0

        return data[start+8+extra:starts[index+1]]

    with zipfile.ZipFile(xml.with_suffix('')) as blobs:
        def read(index):
            return blobs.read(f'{int(index):06}')

        def shader(resource):
            node = next(c for c in chunks if field(c, 'pShader') == resource and field(c, 'pShaderBytecode'))
            return read(field(node, 'pShaderBytecode'))

        def constants(resource, draw):
            node = next(c for c in reversed(chunks[:draw])
                if field(c, 'pResource') == resource and field(c,'MapWrittenData'))
            if int(field(node, 'Byte offset to start of written data')) != 0:
                raise ValueError("Partial constant buffer update")
            return read(field(node, 'MapWrittenData'))

        def subresources(resource):
            node = next(c for c in chunks if field(c, 'pTexture') == resource)
            return b''.join(read(v.text) for v in node.findall("buffer[@name='SubresourceContents']"))

        waves, noise = texture(0xc62b9142, 0), texture(0x363c30ee, 0)
        if waves != subresources('47688') or noise != subresources('47690'):
            raise ValueError("Installed wave textures differ from the captured battle")

        # This specific cloud variant integrates transmittance along the light ray.
        cloud = resources[0x42ed52ed]
        import re

        offset = list(re.finditer(b'DXBC', cloud))[10].start()
        program_size = struct.unpack_from('<I', cloud, offset+24)[0]
        blocks = [shader('14108'), shader('4518'), shader('4423'), cloud[offset:offset+program_size],
                  constants('14109', 5262), constants('4519', 5433), waves, noise, subresources('55249'),
                  texture(0xb9da942c, 0), texture(0xb9da942c, 1), texture(0xb9da942c, 2), texture(0xb2e4126f, 0),
                  shader('45919'), shader('5160'), constants('45920',3828), constants('5161',4934),
                  subresources('60761'), subresources('60720'), subresources('60626'),
                  shader('49473'), shader('49867'), shader('49879'), constants('50136',6695),
                  subresources('60395'), subresources('60246'),
                  # R32_FLOAT, 2x1. GPU readback of resource 49910 at event 5175;
                  # the exposure compute pass overwrites its capture-start contents.
                  xml.with_name('exposure-49910.raw').read_bytes()]
        if blocks[-1].hex() != '1803c23c8ee52842':
            raise ValueError('Unexpected slot 49 exposure at the color grading draw')

        # The capture's froxels include battle-local shadowing. Retain its optical
        # depth profile without projecting the captured battlefield onto the travel camera.
        def replay_data(resource, expected):
            data = xml.with_name(f'fog-{resource}.raw').read_bytes()
            if hashlib.sha256(data).hexdigest() != expected:
                raise ValueError(f'Unexpected replay readback for {resource}')
            return data

        volume = replay_data(50220,'960d859b92317fbde08b0378ebc909b74acad67cb0b6e0ab33602568f2b9c875')
        brdf = replay_data(46438,'c08ce6db282136ab9d5a128f22db4e6dd752aa9451b52e117a2b6f01a39a26ea')
        profile = np.frombuffer(volume,'<f2').reshape(64,90,160,4).mean(axis=(1,2),dtype=np.float64).astype('<f2')
        blocks += [constants('11170',5596), subresources('55198'), profile.tobytes(),
                   shader('42813'), constants('42814',6109), brdf]

    temp = dest.with_suffix('.tmp')
    with temp.open('wb') as out:
        out.write(b'S8ENV004')
        for block in blocks:
            out.write(struct.pack('<I', len(block)))
            out.write(block)

    temp.replace(dest)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('xml', 'game_data', 'output'):
        parser.add_argument(name, type=Path)
    parser.add_argument('--fxc', default='fxc', help='Windows SDK shader compiler')
    args = parser.parse_args()
    prepare(args.xml, args.game_data, args.output)
    source = Path(__file__).resolve().parents[2]/'src/scripting/managed/S8.Titles/assets/map-battle.hlsl'

    for entry in ('river','coast','cloud','foliage','leafTangents','leafComposite','composite','sceneRadiance',
        'downsampleRadiance','aerial','opaqueReciprocalDepth','postDepth','heightFog','waterPostDepth',
        'screenReflection'):
        profile = 'gs_5_0' if entry == 'leafTangents' else ('vs_5_0' if entry in ('river','coast','cloud','foliage')
            else 'ps_5_0')
        subprocess.run([args.fxc, '/nologo', '/WX', '/O3', '/T', profile, '/E', entry,
                        '/Fo', args.output.with_name(entry+'.cso'), source], check=True)
