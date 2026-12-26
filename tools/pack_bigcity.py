"""대도시 지역 풍경 모드(핀리도리 작)의 자료를 매니저용 꾸러미로 바꾼다.

    python -I -X utf8 tools/pack_bigcity.py build  <받은 묶음의 files 폴더> <게임 폴더> <출력 폴더>
    python -I -X utf8 tools/pack_bigcity.py verify <받은 묶음의 files 폴더> <게임 폴더> <출력 폴더>

게임 폴더는 읽기만 한다. 이 모드가 들어 있지 않아야 한다. verify 는 꾸러미를 처음부터 다시 풀어 받은 파일과 한 바이트씩 견준다.

출력(모드 폴더의 files 에 들어갈 것):
  models.append.lz4  모델 꾸러미 0x0eb7920a.fdata 뒤에 붙일 내용
  root.records       root.rdb 에 더할 기록
  root.overrides     root.rdb 에서 바꿀 기록
  pictures.pack      실행 중 바꿔 쓰는 그림. 배포 설정에서 안 쓰이는 12장은 뺀다
  environments.pack  하늘·빛 자료. 열쇠 = 바깥 지역의 환경 번호
  scenes.pack        지역판 장면 자료. 열쇠 = 지역 << 8 | 종류

.pack 형식(리틀 엔디언): "S8BC0001", 항목 수 u32, 0 u32, 항목 72바이트씩, 이어서 내용.
  항목: 열쇠, 방식, 바탕 종류, 바탕, 바탕에서 건너뛸 바이트, 푼 크기, 내용의 푼 크기, 내용의 크기 (u32 여덟 개),
        내용 위치 u64, 푼 결과의 MD5, 바탕(건너뛴 뒤)의 MD5
  방식:      0 통째  1 조각표  2 베끼기  3 바탕 그대로
  바탕 종류: 0 없음  1 root.rdb 열쇠  2 같은 꾸러미의 항목 순번(그 항목의 바탕은 항목이 아니다)
  조각표:    16바이트 조각마다 한 비트(높은 비트부터, 1 = 바탕과 같음), 이어서 다른 조각들
  베끼기:    { 넣을 길이 u32, 넣을 바이트, 바탕 위치 u32, 베낄 길이 u32 } 를 푼 크기가 찰 때까지
  내용은 { 묶인 길이 u32, LZ4 조각 } 의 반복이고 조각 하나는 풀면 8메비바이트(마지막은 나머지)다.
"""
import hashlib
import struct
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.append(__import__("site").getusersitepackages())
import lz4.block
import numpy as np

BLOCK = 8 << 20
BIG, SMALL = 0x1555550, 0x155550  # BC7 4096, 1024 그림과 모든 축소 단계
G1T_HEAD = 56
G1T_KIND, SCENE_KIND = 0xAFBEC60C, 0x20A6A0BB
MODEL_PACK, MODEL_SIZE = "0x0eb7920a.fdata", 12610726
BEIPING_PACK, BEIPING_SIZE = "0x500979c7.fdata", 8778980
ENTRY = struct.Struct("<8IQ16s16s")
FULL, TILES, COPIES, SAME = range(4)

# 이름, 묶음 번호, 그림 크기들, 쓰이지 않아 뺄 순번. 그림 열쇠 = 묶음 번호 << 8 | 순번
PICTURES = [
    ("rakuyo_pics", 1, [SMALL] * 8, ()),
    ("kanan_pics", 2, [SMALL] * 6, ()),
    ("carpet_pics", 3, [SMALL] * 8, ()),
    ("winter2_pics", 4, [SMALL] * 17 + [BIG] * 4, ()),
    ("floor_pics", 5, [BIG] * 7, ()),
    ("eaves_pics", 6, [SMALL] * 2, ()),
    ("palace_roof", 7, [BIG] * 3, ()),
    ("north_winter000", 8, [BIG, SMALL], ()),
    ("north_noopa", 9, [BIG, SMALL, SMALL], (2,)),
    ("winter_pics", 10, [SMALL] * 11, range(11)),
]

# 셋째 판의 본체 안 위치. 판이 바뀌면 함께 바뀐다.
# 궁성을 쓰는 등록 자료: 지역 -> (위치, 크기, 고칠 자리 -> 넣을 모델 열쇠). 첫째는 민가, 둘째는 성벽과 성문 누각이다.
PALACE = {
    1: (0x85590, 0x1B158, {0x94B4: 0x3F899B5E, 0xD448: 0xDAACFE3E}),
    2: (0xBD370, 0x1BF34, {0x94C4: 0xB2EEFD91, 0xD458: 0x473F0012}),
    3: (0xA0780, 0x1CB44, {0x94C4: 0x03F9FEE2, 0xD458: 0xFD6EE861}),
}
SCENE_TABLE, SCENE_ROWS, IMAGE_BASE = 0xD92E0, 28, 0x10000000

pool = ThreadPoolExecutor(8)


def md5(data) -> bytes:
    return hashlib.md5(data).digest()


def u32(data, at) -> int:
    return struct.unpack_from("<I", data, at)[0]


def records(data, at):
    """IDRK 기록들. 묶인 기록은 4바이트로 맞춰져 있다."""
    while at + 48 <= len(data):
        size = struct.unpack_from("<Q", data, at + 8)[0]
        if data[at:at + 8] != b"IDRK0000" or size < 48 or at + size > len(data):
            raise ValueError(f"기록이 아님: {at:#x}")
        yield data[at:at + size]
        at = (at + size + 3) & ~3


class Game:
    """게임 자료. 모드가 더할 모델 꾸러미와 색인까지 얹은 모습으로 읽는다."""

    def __init__(self, folder: Path, tails: dict[str, tuple[int, bytes]], changes: list[bytes]):
        """tails: 꾸러미 이름 -> (원래 크기, 그 뒤에 붙일 내용)"""
        self.folder, self.tails = folder / "0002", tails
        rdx = (self.folder / "root.rdx").read_bytes()
        self.packs = {struct.unpack_from("<H", rdx, i)[0]: f"0x{u32(rdx, i + 4):08x}.fdata"
                      for i in range(0, len(rdx) - 7, 8)}
        self.root = (self.folder / "root.rdb").read_bytes()
        self.index = {u32(r, 0x24): r for r in records(self.root, u32(self.root, 8))}
        self.index.update({u32(r, 0x24): r for r in changes})

    def place(self, key):
        record = self.index[key]
        stored, unpacked = struct.unpack_from("<QQ", record, 16)
        if stored != 13 or record[-13] != 1 or record[-12] != 4:
            return None
        pack = self.packs.get(struct.unpack_from("<H", record, len(record) - 3)[0] | record[-1] << 16)
        return pack, u32(record, len(record) - 11), unpacked

    def slice(self, pack, at, size):
        start, tail = self.tails.get(pack, (0, b""))
        if tail and at >= start:
            return tail[at - start:at - start + size]
        with (self.folder / pack).open("rb") as file:
            file.seek(at)
            return file.read(size)

    def load(self, key, limit=None):
        pack, at, unpacked = self.place(key)
        whole, stored, size = struct.unpack_from("<QQQ", self.slice(pack, at, 48), 8)
        data = self.slice(pack, at + whole - stored, stored if limit is None else min(stored, limit))
        if stored == size:
            return data
        out, p, left = [], 0, size
        while left and (limit is None or not out):
            n = struct.unpack_from("<H", data, p)[0]
            out.append(lz4.block.decompress(data[p + 10:p + 10 + n], uncompressed_size=min(0x4000, left)))
            left -= len(out[-1])
            p += 10 + n
        return b"".join(out)

    def keys(self, kind, sizes=None):
        for key, record in self.index.items():
            place = self.place(key)
            if u32(record, 0x28) == kind and place and place[0] and (self.folder / place[0]).exists() \
                    and (sizes is None or place[2] in sizes):
                yield key

    def scenes(self) -> dict[int, int]:
        """장면 자료의 머리 번호 -> root.rdb 열쇠."""
        keys = list(self.keys(SCENE_KIND))
        heads = pool.map(lambda key: self.load(key, 20000)[:32], keys)
        return {u32(head, 20): key for key, head in zip(keys, heads) if head[:4] == b"_DOK"}


def index_changes(data):
    """index_add.bin: 새 기록들, 그리고 (원래, 바뀐 뒤) 짝들."""
    if data[:4] != b"SBC1":
        raise ValueError("index_add.bin 이 아님")
    added, changed, at, out = u32(data, 4), u32(data, 8), 12, []
    for _ in range(added + 2 * changed):
        size = u32(data, at)
        out.append(data[at + 4:at + 4 + size])
        at += 4 + size
    if at != len(data):
        raise ValueError("index_add.bin 끝에 모르는 내용이 있음")
    return out[:added], out[added::2], out[added + 1::2]


def join_records(items):
    return b"".join(r + bytes(-len(r) % 4) for r in sorted(items, key=lambda r: u32(r, 0x24)))


def pictures(files: Path):
    for name, group, sizes, unused in PICTURES:
        data, at = (files / f"{name}.bin").read_bytes(), 0
        for i, size in enumerate(sizes):
            if i not in unused:
                yield group << 8 | i, data[at:at + size]
            at += size
        if at != len(data):
            raise ValueError(f"{name}.bin 의 크기가 다름")


def environments(files: Path):
    for path in sorted([*files.glob("ENV*.dok"), *(files / "envdump").glob("ENV_*.dok")]):
        yield int(path.stem.split("_")[1], 16), path.read_bytes()


def body_image(files: Path) -> bytes:
    """winmm.dll 의 .rdata 를 올라간 자리대로 읽는다. 실행하지 않는다."""
    data = (files / "winmm.dll").read_bytes()
    pe = u32(data, 0x3C)
    count, optional = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
    image = bytearray()
    for i in range(count):
        size, address, raw, at = struct.unpack_from("<4I", data, pe + 24 + optional + i * 40 + 8)
        end = address + min(size, raw)
        image.extend(bytes(max(0, end - len(image))))
        image[address:end] = data[at:at + end - address]
    return bytes(image)


def scenes(files: Path, added: list[bytes]):
    """도시가 있는 세 지역(북방·중원·강남)의 장면 자료. 원래 본체가 바꾸지 않는 종류 6은 뺀다."""
    image, models = body_image(files), {u32(record, 0x24) for record in added}
    for i in range(SCENE_ROWS):
        region, kind, pointer, size = struct.unpack_from("<iiQI", image, SCENE_TABLE + 24 * i)
        if region not in PALACE or kind == 6:
            continue
        data = image[pointer - IMAGE_BASE:pointer - IMAGE_BASE + size]
        if kind == 0:
            at, size, patches = PALACE[region]
            data = bytearray(image[at:at + size])
            for patch, model in patches.items():
                if model not in models:
                    raise ValueError(f"지역 {region}: 받은 색인에 {model:08X} 이 없음")
                struct.pack_into("<I", data, patch, model)
            data = bytes(data)
        if data[:8] != b"_DOK0000":
            raise ValueError(f"장면 자료가 아님: {region}, {kind}")
        yield region << 8 | kind, data


def compress(data: bytes) -> bytes:
    def one(at):
        packed = lz4.block.compress(data[at:at + BLOCK], mode="high_compression", compression=9, store_size=False)
        return struct.pack("<I", len(packed)) + packed
    return b"".join(one(at) for at in range(0, len(data), BLOCK))


def decompress(data: bytes, size: int) -> bytes:
    out, at = [], 0
    while size:
        packed, part = u32(data, at), min(size, BLOCK)
        out.append(lz4.block.decompress(data[at + 4:at + 4 + packed], uncompressed_size=part))
        at += 4 + packed
        size -= part
    if at != len(data):
        raise ValueError("내용 끝이 맞지 않음")
    return b"".join(out)


def tiles(data: bytes):
    return np.frombuffer(data, "<u8").reshape(-1, 2)


def tile_delta(data: bytes, base: bytes) -> bytes:
    target = tiles(data)
    same = (target == tiles(base)).all(1)
    return np.packbits(same).tobytes() + target[~same].tobytes()


def copy_delta(data: bytes, base: bytes) -> bytes:
    """기록 단위로 같은 곳을 찾아 앞뒤로 늘린다."""
    step, out, at, start = 32, [], 0, 0
    places = {}
    for i in range(0, len(base) - step + 1, 4):
        places.setdefault(base[i:i + step], i)
    shift = 0  # 바로 앞에서 베낀 자리와의 차이. 같은 내용이 여럿이면 이어지는 쪽이 길다
    while at < len(data):
        piece = data[at:at + step]
        source = at + shift if len(piece) == step and base[at + shift:at + shift + step] == piece else places.get(piece)
        if source is None:
            at += 4
            continue
        length = step
        while at + length < len(data) and source + length < len(base) and data[at + length] == base[source + length]:
            length += 1
        out.append(struct.pack("<I", at - start) + data[start:at] + struct.pack("<II", source, length))
        shift = source - at
        at += length
        start = at
        at = (at + 3) & ~3
    if start < len(data):
        out.append(struct.pack("<I", len(data) - start) + data[start:] + struct.pack("<II", 0, 0))
    return b"".join(out)


def rebuild(mode: int, size: int, payload: bytes, base: bytes) -> bytes:
    if mode == FULL:
        return payload
    if mode == SAME:
        return base
    if mode == TILES:
        count = size // 16
        same = np.unpackbits(np.frombuffer(payload, "u1", (count + 7) // 8), count=count).astype(bool)
        out = tiles(base).copy()
        out[~same] = np.frombuffer(payload, "<u8", offset=(count + 7) // 8).reshape(-1, 2)
        return out.tobytes()
    out, at = bytearray(), 0
    while len(out) < size:
        n = u32(payload, at)
        out += payload[at + 4:at + 4 + n]
        source, length = struct.unpack_from("<II", payload, at + 4 + n)
        out += base[source:source + length]
        at += 12 + n
    if at != len(payload):
        raise ValueError("베끼기 내용이 남음")
    return bytes(out)


def write_pack(path: Path, items):
    """items: (열쇠, 방식, 바탕 종류, 바탕, 건너뛸 바이트, 결과, 내용, 바탕 내용)"""
    packed = list(pool.map(lambda item: compress(item[6]), items))
    at, table = 16 + ENTRY.size * len(items), []
    for (key, mode, base_kind, base, skip, data, payload, base_data), body in zip(items, packed):
        table.append(ENTRY.pack(key, mode, base_kind, base, skip, len(data), len(payload), len(body), at,
                                md5(data), md5(base_data) if base_kind else bytes(16)))
        at += len(body)
    path.write_bytes(struct.pack("<8sII", b"S8BC0001", len(items), 0) + b"".join(table) + b"".join(packed))


def pick_bases(items, game: Game):
    """그림마다 가장 많이 같은 바탕을 고른다. 꾸러미 안의 바탕은 한 번만 거친다."""
    keys = list(game.keys(G1T_KIND, (BIG + G1T_HEAD, SMALL + G1T_HEAD)))
    originals = {key: data for key, data in zip(keys, pool.map(lambda k: game.load(k)[G1T_HEAD:], keys))}

    def score(data, base):
        if len(data) != len(base):
            return 0.0
        a, b = tiles(data), tiles(base)
        if (a[::97] == b[::97]).all(1).mean() < .03:
            return 0.0
        return (a == b).all(1).mean()

    def best_original(item):
        return max(((score(item[1], data), key) for key, data in originals.items()), default=(0.0, 0))

    first = list(pool.map(best_original, items))
    roots = [i for i, (same, _) in enumerate(first) if same < .5]

    out = []
    anchors: list[int] = []
    for i in roots:  # 원본과 많이 다른 그림끼리 비슷하면 앞의 것을 바탕으로 삼는다
        same, j = max(((score(items[i][1], items[j][1]), j) for j in anchors), default=(0.0, 0))
        if same <= first[i][0] + .05:
            anchors.append(i)
    for i, (key, data) in enumerate(items):
        same, base, kind = first[i][0], first[i][1], 1
        if i not in anchors:
            near, j = max(((score(data, items[j][1]), j) for j in anchors), default=(0.0, 0))
            if near > same + .02:
                same, base, kind = near, j, 2
        base_data = (originals[base] if kind == 1 else items[base][1]) if same else b""
        if same == 1.0:
            out.append((key, SAME, kind, base, G1T_HEAD if kind == 1 else 0, data, b"", base_data))
        elif same >= .05:
            out.append((key, TILES, kind, base, G1T_HEAD if kind == 1 else 0, data,
                        tile_delta(data, base_data), base_data))
        else:
            out.append((key, FULL, 0, 0, 0, data, data, b""))
    return out


def scene_items(items, game: Game, numbers: dict[int, int], guess):
    def one(item):
        key, data = item
        choices = []
        for number in guess(key, data):
            base = game.load(numbers[number])
            if base == data:
                return key, SAME, 1, numbers[number], 0, data, b"", base
            choices.append((len(delta := copy_delta(data, base)), number, delta, base))
        _, number, delta, base = min(choices, key=lambda c: c[0])
        return key, COPIES, 1, numbers[number], 0, data, delta, base
    return list(pool.map(one, items))


def legacy_lz4(data: bytes) -> bytes:
    def one(at):
        body = lz4.block.compress(data[at:at + BLOCK], mode="high_compression", store_size=False)
        return struct.pack("<I", len(body)) + body
    return struct.pack("<I", 0x184C2102) + b"".join(pool.map(one, range(0, len(data), BLOCK)))


def source(files: Path, folder: Path):
    tail = (files / "model_tail.bin").read_bytes()
    added, before, after = index_changes((files / "index_add.bin").read_bytes())
    tails = {MODEL_PACK: (MODEL_SIZE, tail), BEIPING_PACK: (BEIPING_SIZE, (files / "beiping_tail.bin").read_bytes())}
    return tail, added, before, after, Game(folder, tails, added + after)


def build(files: Path, folder: Path, out: Path):
    tail, added, before, after, game = source(files, folder)
    if (folder / "0002" / MODEL_PACK).stat().st_size != MODEL_SIZE:
        raise SystemExit(f"{MODEL_PACK} 이 게임 원본이 아닙니다.")
    current = {u32(r, 0x24): r for r in records(game.root, u32(game.root, 8))}
    if any(u32(r, 0x24) in current for r in added) or any(current.get(u32(r, 0x24)) != r for r in before):
        raise SystemExit("root.rdb 가 이 모드를 넣기 전의 모습이 아닙니다.")

    out.mkdir(parents=True, exist_ok=True)
    (out / "models.append.lz4").write_bytes(legacy_lz4(tail))
    (out / "root.records").write_bytes(join_records(added))
    (out / "root.overrides").write_bytes(join_records(after))

    numbers = game.scenes()
    write_pack(out / "scenes.pack", scene_items(list(scenes(files, added)), game, numbers,
                                                lambda key, data: [u32(data, 20)]))
    write_pack(out / "environments.pack", scene_items(list(environments(files)), game, numbers,
                                                      lambda key, data: {key, u32(data, 20)}))
    write_pack(out / "pictures.pack", pick_bases(list(pictures(files)), game))
    for path in sorted(out.iterdir()):
        print(f"{path.name}: {path.stat().st_size}바이트")
    print(f"모델 꾸러미: 푼 크기 {len(tail)}, MD5 {md5(tail).hex()}")


def read_pack(path: Path, game: Game):
    data = path.read_bytes()
    magic, count, zero = struct.unpack_from("<8sII", data)
    if magic != b"S8BC0001" or zero:
        raise ValueError(f"{path.name}: 머리가 다름")
    table = [ENTRY.unpack_from(data, 16 + ENTRY.size * i) for i in range(count)]

    def one(i):
        key, mode, base_kind, base, skip, size, unpacked, packed, at, digest, base_digest = table[i]
        base_data = b""
        if base_kind == 1:
            base_data = game.load(base)[skip:]
        elif base_kind == 2:
            if table[base][2] == 2:
                raise ValueError("바탕을 두 번 거침")
            base_data = one(base)[1]
        if base_kind and md5(base_data) != base_digest:
            raise ValueError(f"{path.name} {key:X}: 바탕이 다름")
        result = rebuild(mode, size, decompress(data[at:at + packed], unpacked), base_data)
        if len(result) != size or md5(result) != digest:
            raise ValueError(f"{path.name} {key:X}: 푼 결과가 다름")
        return key, result

    if len(data) != table[-1][8] + table[-1][7]:
        raise ValueError(f"{path.name}: 끝이 다름")
    return table, list(pool.map(one, range(count)))


def verify(files: Path, folder: Path, out: Path):
    tail, added, _, after, game = source(files, folder)
    stream, at, left, parts = (out / "models.append.lz4").read_bytes(), 4, len(tail), []
    while left:
        size, part = u32(stream, at), min(left, BLOCK)
        parts.append(lz4.block.decompress(stream[at + 4:at + 4 + size], uncompressed_size=part))
        at += 4 + size
        left -= part
    if u32(stream, 0) != 0x184C2102 or at != len(stream) or b"".join(parts) != tail:
        raise SystemExit("모델 꾸러미가 다릅니다.")
    for name, wanted in (("root.records", added), ("root.overrides", after)):
        if {u32(r, 0x24): r for r in records((out / name).read_bytes(), 0)} != {u32(r, 0x24): r for r in wanted}:
            raise SystemExit(f"{name} 이 다릅니다.")
    print(f"모델 꾸러미 {len(tail)}바이트, 새 기록 {len(added)}개, 바꿀 기록 {len(after)}개: 같음")

    for name, wanted in (("scenes.pack", scenes(files, added)), ("environments.pack", environments(files)),
                         ("pictures.pack", pictures(files))):
        table, result = read_pack(out / name, game)
        if result != list(wanted):
            raise SystemExit(f"{name}: 받은 내용과 다릅니다.")
        modes = [entry[1] for entry in table]
        print(f"{name}: {len(result)}개, 푼 크기 {sum(len(d) for _, d in result)}바이트: 모두 같음 "
              f"(통째 {modes.count(FULL)}, 조각표 {modes.count(TILES)}, 베끼기 {modes.count(COPIES)}, "
              f"게임 원본 그대로 {modes.count(SAME)})")


if __name__ == "__main__":
    if len(sys.argv) != 5 or sys.argv[1] not in ("build", "verify"):
        raise SystemExit(__doc__)
    {"build": build, "verify": verify}[sys.argv[1]](*map(Path, sys.argv[2:]))
