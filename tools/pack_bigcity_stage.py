"""대도시 지역 풍경(핀리도리 작)에서 여덟 도시와 북평의 전용 무대 자료를 만든다.

    python -I -X utf8 tools/pack_bigcity_stage.py <받은 묶음의 files 폴더> <게임 폴더> <출력 폴더>

게임은 도시 무대를 「무대 목록(6D011726) → 무대 꾸러미 → 장면 자료」로 읽는다. 익주 무대를 본뜬 꾸러미를 도시마다
하나씩 목록에 더한다. 북평만 북방 무대를 본뜬다. 그림은 게임이 스스로 싣는 새 그림이므로 실행 중에 덮어쓰지 않는다. 게임 폴더는 읽기만 한다.

출력:
  stage.data         도시 자료. 모드 폴더에 그대로 두고 본체(stage_data.cpp)가 게임에 열어 준다. 게임 자료와 같은 형식의 LZ4 라 푸는 일은 게임이 한다
  stage.append.lz4   고친 무대 목록. 게임은 도시와 상관없이 늘 이것을 읽으므로 게임 파일 뒤에 붙인다
  root.records, root.overrides, gamefiles.json(mod.json 의 gameFiles)

stage.data 는 게임의 작은 묶음 파일 하나를 앞에 그대로 담고 그 뒤에 도시 자료를 이은 것이다. 색인에는 그 묶음에 있는 것으로
적고, 게임이 그 묶음을 열 때 본체가 stage.data 를 대신 열어 준다.
"""
import json
import math
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bigcity_cover as cover
import pack_bigcity as pack
import lz4.block
from pack_bigcity import BIG, G1T_HEAD, MODEL_PACK, MODEL_SIZE, SMALL, md5, u32

CATALOG, SHU_STAGE, SHU_PACKAGE = 0x6D011726, 0xA0B6F0F3, 0x27592BCD
NORTH_STAGE, NORTH_PACKAGE, NORTH_OBJECT = 0x36C5D692, 0x2113EFA2, 0xF1C01AC2
SHU_OBJECT = 0xE7B80DA1  # 꾸러미 안에 있는 무대 본체 물체의 번호. 무대마다 다르고 목록에도 적혀 있다
FILE_ID = 74
# 도시 자료를 얹을 게임 묶음. 243바이트짜리라 통째로 stage.data 앞에 담는다.
DATA_FILE, DATA_FILE_ID = "0x2b96a30d.fdata", 218
CHUNK, PACKED = 0x4000, 0x00500000  # 압축 덩이의 푼 크기, 압축했다는 표시(자료 머리와 색인의 +0x2C)
# 덩이 검사값의 씨앗. 게임 실행 파일 24F0600 의 표이며 묶인 크기의 아래 5비트로 고른다.
SEEDS = (
    0x70FB8064E759C0BA, 0x90682E34CAF0414B, 0x58EFBC5E1DFE9E70, 0xC290795EF5054BF5,
    0x7C1ED3ABC211042D, 0xB45F0176E75CDA84, 0xCEAAFD81CF964C60, 0x8D1D60851F69D23D,
    0xA71E2C8D4C8CE6DB, 0x37CB08AE02E41539, 0xE6B16D36C5BD12CA, 0x0E56C8E4CD842CEA,
    0x424FE85DE34E4934, 0x1FA126D7FE832671, 0xD673974EBDD1FC36, 0x431B5CF3C0428DE7,
    0x4C4530406B4C9898, 0x2287C44A0905A3C7, 0x8B4918511B0BE8A7, 0xB76E54349B6D63DB,
    0x4BD8858CB9C69F71, 0x678DCA91B9FC3F41, 0xB7B539D1445DC19A, 0x33CC2940832CE29F,
    0x94123B7D8A691539, 0x4BA18FD6BF101AA2, 0x8CFBE2214C320F8B, 0x6370575954E6F488,
    0xFAFD5C10ECECACC7, 0xC9F17E6BD63F030B, 0xF73C14928DA9342E, 0x035659FAE1453774,
)
BASE, AUTUMN, SUMMER, WINTER = range(4)  # 장면 종류. 봄은 BASE 만 쓰고, 나머지는 BASE 위에 덮는다
TEXTURE, TEXTURE_KEY = 0xFF7DBFD4, 48  # 그림 기록의 종류와, 그 안에서 root.rdb 열쇠의 자리
MATERIAL, MATERIAL_LIST = 0xA8F14404, 0xF92C5190  # 재질 기록의 종류와, 그 안에서 그림 목록 기록 번호를 적은 칸
LIST, LIST_KEY = 0x3059B9C3, 48  # 그림 목록 기록의 종류와, 그 안에서 root.rdb 열쇠의 자리
SHARED = 0xD956E4A2  # 모든 무대가 함께 쓰는 물체. 재질의 그림 목록이 여기 있다
FIELD_SIZES = {0: 1, 1: 1, 2: 2, 3: 2, 4: 4, 5: 4, 8: 4, 10: 8, 11: 12, 12: 16, 13: 12}

# 익주 장면이 쓰는 색 그림의 root.rdb 열쇠. 이름은 원래 모드의 것이다.
W04, W05, W05A, W06, W09 = 0x645682D2, 0x9E2124B1, 0x4DD99F8F, 0xD7EBC690, 0x854BAC2D
STAIRS, W07, EAVES = 0x2A8BE0F3, 0x11B6686F, 0x4B810A4E
TREE3, TREE4, NOOPA, ROOF = 0x54243EDC, 0x1710A83B, 0xB4913594, 0xAAD66B2A
FLOOR, FLOOR_AUTUMN, FLOOR_WINTER = 0xF2A62197, 0xFC434999, 0x9D655651
# 게임이 겨울 장면에 따로 가진 그림
S04, S05A, S06, S09 = 0x0F15B78C, 0x459E8DC9, 0x82AAFB4A, 0x300AE0E7
STAIRS_SNOW, S07, EAVES_SNOW, TREE3_SNOW = 0xD54B15AD, 0xBC759D29, 0xF6403F08, 0x5AB83319

# 북평의 성벽과 옮긴 건물들. 본체에 북방 장면 자료의 고칠 자리가 { 장면 순번, 자리, 원래 값, 새 값 } 으로 적혀 있다.
BEIPING, BEIPING_SCENES, BEIPING_EDITS, BEIPING_EDIT_COUNT = 2, 0x3A530, 0x3ED90, 424

# 받은 묶음의 model_tail 안에 있는 북방 그림 일곱 장(04 05 05a 06 09 나무03 나무04)의 자리. 게임 원본과 열쇠가 같다.
NORTH_PICTURES = (0x1CE1490, 0x1E36A70, 0x1F8C050, 0x20E1630, 0x2236C10, 0x238C1F0, 0x24E17D0)
NORTH_PICTURE_HEAD = 0x58 + G1T_HEAD

# 먼 배경(D5352090): 자리, 가로 회전(도), 크기 곱. 원래 본체가 실행 중에 넣던 지역값이다.
BACKDROP, BACKDROP_PLACE, BACKDROP_TURN, BACKDROP_SCALE = 0xD5352090, 0xB874, 0xB880, 0xB890
BACKDROPS = {
    1: ((-36870.398 - 22433, 3416.2 - 2910, -46172.199 - 28558), -7.662, 1.43),
    2: ((729.8 - 11511, 5242.5 - 3903, -7192.5 - 21674), -7.131, 1.79),
    3: ((-11369.6 - 12303, -4417.2 - 6735, -43979.5 - 29627), 10.682, 1.46),
}


# 하늘·빛 자료. 지역 -> 계절(봄 여름 가을 겨울) -> 받은 파일과 그 바탕이 된 게임 자료의 이름.
# 여기 없는 북방 봄·겨울, 중원 겨울, 강남 겨울은 받은 것이 게임 원본과 같아 게임 것을 그대로 쓴다.
SEASONS = ("SPRING", "SUMMER", "AUTMUN", "WINTER")  # AUTMUN 은 게임 자료의 철자다
SKIES = {
    1: {1: ("ENVT_1C22682F_a7", "CITY003"), 2: ("ENVB_3B78C438", "CITY003")},
    2: {0: ("ENVT_6ADF2092_p23", "CITY003"), 1: ("ENVT_0AA56EB0_s4", "CITY003"), 2: ("ENVT_29FBCAB9_s7", "CITY003")},
    3: {0: ("ENVT_59622713_p25", "CITY003"), 1: ("ENVB_F9287531", "CITY003"), 2: ("ENVT_187ED13A_e1", "CITY002")},
}
# 안개 값 넷. 원래 본체는 강남에서 실행 중에 (128000, 128000, -0.006, -0.003)으로 바꾼다.
# 강남 봄·여름·겨울 자료에는 이미 들어 있고 가을 자료에만 없다.
FOG, FOG_FIELDS = 0xE01606F4, (0xA2644CAD, 0xA616F2EB, 0x37B9F6AA, 0x3B6C9CE8)


def north(stairs: int):
    walls = {W04: "north0", W05: "north1", W05A: "north2", W06: "north3", W09: "north4", TREE3: "north5",
             TREE4: "north6", W07: "north_noopa1", EAVES: "eaves_pics0", STAIRS: f"carpet_pics{stairs}",
             NOOPA: "north_noopa0", FLOOR: "floor_pics0"}
    snow = {S04: "winter2_pics0", S05A: "winter2_pics2", S06: "winter2_pics3", S09: "winter2_pics4",
            S07: "winter2_pics5", STAIRS_SNOW: f"winter2_pics{6 + stairs}", EAVES_SNOW: "eaves_pics1",
            TREE3_SNOW: "north5", TREE4: "north_winter0001", NOOPA: "winter2_pics17", FLOOR_WINTER: "floor_pics1"}
    return 1, {BASE: walls, AUTUMN: {FLOOR_AUTUMN: "floor_pics0"}, WINTER: snow}


def central(roof: int):
    walls = {key: f"rakuyo_pics{i}" for i, key in enumerate((W04, W05, W05A, W06, W09, STAIRS, W07, EAVES))}
    snow = {S04: "winter2_pics8", S05A: "winter2_pics10", S06: "winter2_pics11", S09: "winter2_pics12",
            STAIRS_SNOW: "winter2_pics13", S07: "winter2_pics14", EAVES_SNOW: "winter2_pics15",
            ROOF: f"winter2_pics{18 + roof}", FLOOR_WINTER: "floor_pics3"}
    return 2, {BASE: walls | {ROOF: f"palace_roof{roof}", FLOOR: "floor_pics2"},
               AUTUMN: {FLOOR_AUTUMN: "floor_pics2"}, WINTER: snow}


def south(stairs: int):
    walls = {W04: "kanan_pics0", W05: "kanan_pics1", W05A: "kanan_pics2", W06: "kanan_pics3", W09: "kanan_pics4",
             W07: "kanan_pics5", STAIRS: f"carpet_pics{stairs}", FLOOR: "floor_pics4"}
    snow = {S04: "kanan_pics0", S05A: "kanan_pics2", S06: "kanan_pics3", S09: "kanan_pics4", S07: "kanan_pics5",
            STAIRS_SNOW: f"carpet_pics{stairs}", EAVES_SNOW: "winter2_pics16", FLOOR_WINTER: "floor_pics5"}
    return 3, {BASE: walls, AUTUMN: {FLOOR_AUTUMN: "floor_pics6"}, WINTER: snow}


# 도시 -> 장면을 가져올 지역(0 은 게임의 익주 장면 그대로), 장면 종류마다 바꿀 색 그림.
# 원래 본체의 고르기 함수 0x19FA0 이 도시와 계절마다 고르는 것과 같다. 무대 이름은 stage.cpp 의 표와 같아야 한다.
CITIES = {
    5: north(1),  # 업
    11: central(2),  # 하비
    15: central(1),  # 허창
    18: central(0),  # 낙양
    20: north(0),  # 장안
    27: (0, {BASE: {STAIRS: "carpet_pics2"}, WINTER: {STAIRS_SNOW: "carpet_pics4"}}),  # 성도
    34: south(7),  # 양양
    44: south(6),  # 건업
    # 대상이 아닌 익주 무대의 도시들. 융단 없는 돌 계단만 받는다. 다른 지역의 무대는 이 계단 그림을 쓰지 않는다.
    104: (0, {BASE: {STAIRS: "carpet_pics3"}, WINTER: {STAIRS_SNOW: "carpet_pics5"}}),
}


def name_key(name: str) -> int:
    return zlib.crc32(f"S8.BigCity/{name}".encode())


def scene_records(data: bytes):
    """장면 자료의 기록: (자리, 크기, 번호, 종류)"""
    at = u32(data, 8)
    while at + 24 <= len(data):
        if data[at:at + 8] != b"IDOK0000":
            raise ValueError(f"장면 기록이 아님: {at:#x}")
        size = u32(data, at + 8)
        yield at, size, u32(data, at + 12), u32(data, at + 16)
        at = (at + size + 3) & ~3


def swap_words(data: bytes, words: dict[int, int]) -> bytes:
    for old, new in words.items():
        data = data.replace(struct.pack("<I", old), struct.pack("<I", new))
    return data


def texture_places(data: bytes) -> dict[int, int]:
    """그림 물체 번호 -> root.rdb 열쇠가 적힌 자리"""
    return {number: at + TEXTURE_KEY for at, size, number, kind in scene_records(data)
            if kind == TEXTURE and size > TEXTURE_KEY}


def fields(data: bytes, at: int):
    """기록의 칸: (자리, 종류, 개수, 이름)"""
    count = u32(data, at + 20)
    value = at + 24 + 12 * count
    for i in range(count):
        kind, length, name = struct.unpack_from("<3I", data, at + 24 + 12 * i)
        yield value, kind, length, name
        value += FIELD_SIZES[kind] * length


def materials(data: bytes) -> dict[int, int]:
    """재질 물체 번호 -> 그림 목록 기록의 번호가 적힌 자리"""
    return {number: place for at, _, number, kind in scene_records(data) if kind == MATERIAL
            for place, _, length, name in fields(data, at) if name == MATERIAL_LIST and length == 1}


def patched(record: bytes, words: dict[int, int]) -> bytes:
    out = bytearray(record)
    for at, value in words.items():
        struct.pack_into("<I", out, at, value)
    return bytes(out)


def add_records(scene: bytes, records: list[bytes]) -> bytes:
    out = bytearray(scene) + bytes(-len(scene) % 4)
    for record in records:
        out += record + bytes(-len(record) % 4)
    struct.pack_into("<I", out, 16, u32(scene, 16) + len(records))
    struct.pack_into("<I", out, 24, len(out))
    return bytes(out)


class TextureLists:
    """재질이 쓰는 그림 목록. 공용 물체의 목록은 다른 도시도 쓰므로 고치지 않고 도시 것을 새로 만든다."""

    def __init__(self, game, append):
        self.game, self.append = game, append
        shared = game.load(SHARED)
        self.keys = {number: u32(shared, at + LIST_KEY) for at, _, number, kind in scene_records(shared) if kind == LIST}
        self.records = {number: shared[at:at + size] for at, size, number, kind in scene_records(shared) if kind == LIST}
        self.textures = {number: u32(shared, at) for number, at in texture_places(shared).items()}
        self.texture_record = next(shared[at:at + size] for at, size, number, kind in scene_records(shared)
                                   if kind == TEXTURE and self.textures.get(number) == W04)

    def pictures(self, number: int) -> list[int]:
        """목록이 가리키는 그림 물체 번호들. 첫째가 색 그림이다."""
        words = struct.iter_unpack("<2I", self.game.load(self.keys[number]))
        return [picture for _, picture in words]

    def color(self, number: int) -> int | None:
        return self.textures.get(self.pictures(number)[0]) if number in self.keys else None

    def recolor(self, scene: bytes, base: bytes, name: str, pictures: dict[int, int]) -> bytes:
        """pictures: 원래 색 그림의 열쇠 -> 새 그림의 열쇠. 요철 같은 나머지 그림은 원래 것을 그대로 쓴다.

        장면에 원래 있던 그림 기록은 계절 장면이 게임에 없는 열쇠로 덮기도 하므로 쓰지 않고, 그림 기록도 새로 만든다.
        """
        out, places, added = bytearray(scene), materials(scene), []
        # 계절 장면에 없는 재질은 낮 장면 것이 그대로 쓰인다. 바꿔야 하면 기록을 가져와 덮는다.
        for at, size, number, kind in scene_records(base):
            if kind == MATERIAL and number not in places and self.color(u32(base, materials(base)[number])) in pictures:
                added.append(base[at:at + size])
        out = bytearray(add_records(bytes(out), added))

        added, left = [], set(pictures)
        for material, place in materials(bytes(out)).items():
            old = u32(out, place)
            color = self.color(old)
            if color not in pictures:
                continue
            left.discard(color)
            texture, number = (name_key(f"{name}/{kind}{material:08X}") for kind in ("texture", "list"))
            key = name_key(f"pictures{old:08X}/{name}")
            content = struct.pack("<2I", 0, texture) + b"".join(
                struct.pack("<2I", i, value) for i, value in enumerate(self.pictures(old)[1:], 1))
            if key not in self.append.contents:  # 같은 목록을 쓰던 재질끼리는 색 그림도 같아 하나면 된다
                self.append.put(key, content, self.keys[old])
            added.append(patched(self.texture_record, {12: texture, TEXTURE_KEY: pictures[color]}))
            added.append(patched(self.records[old], {12: number, LIST_KEY: key}))
            struct.pack_into("<I", out, place, number)
        if left:
            raise ValueError(f"{name}: 장면이 쓰지 않는 그림 {[f'{key:08X}' for key in left]}")
        return add_records(bytes(out), added)


def place_backdrop(data: bytes, region: int) -> bytes:
    place, turn, scale = BACKDROPS[region]
    out, half = bytearray(data), math.radians(turn) / 2
    struct.pack_into("<3f", out, BACKDROP_PLACE, *place)
    struct.pack_into("<4f", out, BACKDROP_TURN, 0, math.sin(half), 0, math.cos(half))
    struct.pack_into("<3f", out, BACKDROP_SCALE,
                     *(value * scale for value in struct.unpack_from("<3f", data, BACKDROP_SCALE)))
    return bytes(out)


def game_hash(name: str) -> int:
    """게임이 자료 이름으로 번호를 만드는 식"""
    value, factor = 0, 31
    for byte in name.encode():
        value += (byte - 256 if byte > 127 else byte) * factor
        factor *= 31
    return value & 0xFFFFFFFF


def fog_like_spring(autumn: bytes, spring: bytes) -> bytes:
    """강남 가을의 안개를 봄처럼 만든다. 물체 이름은 계절 낱말만 달라 번호의 차이가 늘 같다."""
    prefix = "KIDSGlobalLight［Env_CITY002_"
    gap = game_hash(prefix + "AUTMUN") - game_hash(prefix + "SPRING")
    spots = {number: at for at, _, number, kind in scene_records(autumn) if kind == FOG}
    out = bytearray(autumn)
    for at, _, number, kind in scene_records(spring):
        if kind != FOG:
            continue
        values = {name: spring[place:place + 4] for place, _, _, name in fields(spring, at) if name in FOG_FIELDS}
        for place, _, _, name in fields(autumn, spots[(number + gap) & 0xFFFFFFFF]):
            if name in values:
                out[place:place + 4] = values[name]
    return bytes(out)


class Catalog:
    """무대와 하늘의 목록이 든 기록. 나란한 배열마다 한 칸씩 더한다."""

    def __init__(self, data: bytes):
        self.data = data
        self.at, self.size = next((at, size) for at, size, _, _ in scene_records(data)
                                  if struct.pack("<I", SHU_STAGE) in data[at:at + size])
        columns = list(fields(data, self.at))
        self.heads = [(kind, name) for _, kind, _, name in columns]
        self.values = [data[place:place + FIELD_SIZES[kind] * length] for place, kind, length, _ in columns]

    def add(self, first: int, names: int, row: dict[int, int], name: str):
        """first 열과 개수가 같은 숫자 열에 row 의 원래 값이 있는 줄을 본떠 넣는다. names 는 이름 열."""
        size = len(self.values[first])
        words = [struct.unpack(f"<{size // 4}I", value) if head[0] == 5 and len(value) == size else None
                 for head, value in zip(self.heads, self.values)]
        like = words[first].index(next(iter(row)))
        for i, column in enumerate(words):
            if column:
                self.values[i] += struct.pack("<I", row[column[like]])
        self.values[names] += name.encode() + b"\0"

    def build(self) -> bytes:
        body = b"".join(struct.pack("<3I", kind, len(value) // FIELD_SIZES[kind], name)
                        for (kind, name), value in zip(self.heads, self.values)) + b"".join(self.values)
        record = self.data[self.at:self.at + 24] + body
        record = record[:8] + struct.pack("<I", len(record)) + record[12:]
        tail = self.data[(self.at + self.size + 3) & ~3:]
        out = self.data[:self.at] + record + (bytes(-len(record) % 4) if tail else b"") + tail
        return out[:24] + struct.pack("<I", len(out)) + out[28:]


def checksum(block: bytes) -> int:
    """덩이마다 적는 검사값. 게임의 B2AC00 과 같다. 다르면 게임이 그 자료를 버린다."""
    length = len(block)
    seed, size = SEEDS[length & 31], length
    if length >= 16:
        size = min(length, (struct.unpack_from("<Q", block, 8)[0] ^ seed) & 31)
    size &= ~7
    at = (struct.unpack_from("<Q", block)[0] ^ seed) % length if length >= 8 else length ^ seed
    at &= 0xFFFFFFF8
    if at + size > length:
        at = 0
    return (seed + sum(struct.unpack_from(f"<{size // 8}Q", block, at))) & 0xFFFFFFFFFFFFFFFF


def packed(data: bytes) -> bytes:
    """게임의 압축 형식: { 길이 u16, 검사값 u64, LZ4 덩이 } 의 반복과 길이 0"""
    def one(at: int) -> bytes:
        block = lz4.block.compress(data[at:at + CHUNK], mode="high_compression", compression=12, store_size=False)
        return struct.pack("<HQ", len(block), checksum(block)) + block
    return b"".join(pack.pool.map(one, range(0, len(data), CHUNK))) + bytes(2)


class Append:
    """더할 자료와 그 색인 기록."""

    def __init__(self, game):
        self.game, self.contents, self.catalog = game, {}, b""
        self.data = bytearray((game.folder / DATA_FILE).read_bytes())
        self.added, self.changed = [], []

    def load(self, key: int) -> bytes:
        return self.contents[key][0] if key in self.contents else self.game.load(key)

    def put(self, key: int, data: bytes, like: int):
        """like 의 머리를 본떠 data 를 key 로 넣는다."""
        if key in self.contents or (key != like and key in self.game.index):
            raise ValueError(f"이미 있는 열쇠: {key:08X}")
        self.contents[key] = data, like

    def record(self, key: int, data: bytes, like: int) -> tuple[bytes, bytearray]:
        """자료 하나와 색인 기록. 기록의 자리는 비워 둔다."""
        source, at, _ = self.game.place(like)
        whole, stored = struct.unpack_from("<QQ", self.game.slice(source, at, 24), 8)
        head = bytearray(self.game.slice(source, at, whole - stored))
        if head[:8] != b"IDRK0000":
            raise ValueError(f"자료 머리가 다름: {like:08X}")
        body = packed(data)
        struct.pack_into("<3Q", head, 8, len(head) + len(body), len(body), len(data))
        struct.pack_into("<I", head, 0x24, key)
        struct.pack_into("<I", head, 0x2C, u32(head, 0x2C) | PACKED)
        if key != like:
            struct.pack_into("<I", head, 0x30, name_key(f"{key:08X}"))
        record = bytearray(self.game.index[like])
        struct.pack_into("<Q", record, 24, len(data))
        struct.pack_into("<I", record, 0x24, key)
        struct.pack_into("<I", record, 0x2C, u32(record, 0x2C) | PACKED)
        return bytes(head) + body, record

    def build(self):
        for key, (data, like) in self.contents.items():
            body, record = self.record(key, data, like)
            self.data += bytes(-len(self.data) % 16)
            struct.pack_into("<BBIIHB", record, len(record) - 13, 1, 4, len(self.data), len(body),
                             DATA_FILE_ID, 0)
            self.data += body
            self.added.append(bytes(record))

    def replace(self, key: int, data: bytes):
        """게임에 있는 자료를 바꾼다. 게임 파일 뒤에 붙일 것이다."""
        body, record = self.record(key, data, key)
        self.catalog = bytes(-MODEL_SIZE % 16) + body
        struct.pack_into("<BBIIHB", record, len(record) - 13, 1, 4, MODEL_SIZE + -MODEL_SIZE % 16, len(body), FILE_ID, 0)
        self.changed.append(bytes(record))


def beiping_scenes(files: Path, game, numbers: dict[int, int]) -> dict[int, bytes]:
    """게임의 북방 장면 자료 열쇠 -> 북평에 맞게 고친 내용"""
    image = pack.body_image(files)
    keys = [numbers[u32(image, BEIPING_SCENES + 16 * i)] for i in range(5)]
    out = {key: bytearray(game.load(key)) for key in keys}
    for i in range(BEIPING_EDIT_COUNT):
        scene, at, old, new = struct.unpack_from("<B3x3I", image, BEIPING_EDITS + 16 * i)
        if u32(out[keys[scene]], at) != old:
            raise ValueError(f"북방 장면 {scene} 의 {at:#x} 이 받은 것이 만들어진 원본과 다름")
        struct.pack_into("<I", out[keys[scene]], at, new)
    return {key: bytes(data) for key, data in out.items()}


def picture_source(files: Path, tail: bytes):
    """그림 이름(묶음 이름 + 순번) -> 내용"""
    sizes = {name: size for name, _, size, _ in pack.PICTURES}

    def read(name: str) -> bytes:
        if name[:-1] == "north":
            at = NORTH_PICTURES[int(name[-1])] - MODEL_SIZE + NORTH_PICTURE_HEAD
            return tail[at:at + SMALL]
        group = next(group for group in sizes if name.startswith(group))
        i = int(name[len(group):])
        with (files / f"{group}.bin").open("rb") as file:
            file.seek(sum(sizes[group][:i]))
            return file.read(sizes[group][i])
    return read


def build(files: Path, folder: Path, out: Path):
    tail, added, _, _, full = pack.source(files, folder)
    game = pack.Game(folder, {}, [])
    numbers = game.scenes()
    regions = {}
    for key, data in pack.scenes(files, added):
        regions.setdefault(key >> 8, {})[key & 0xFF] = data
    regions[0] = {kind: game.load(numbers[u32(data, 20)]) for kind, data in regions[1].items()}

    append, read, written = Append(full), picture_source(files, tail), {}
    lists = TextureLists(game, append)

    def picture(name: str, like: int) -> int:
        if name not in written:
            written[name] = name_key(f"picture/{name}")
            append.put(written[name], game.load(like)[:G1T_HEAD] + read(name), like)
        return written[name]

    catalog = Catalog(game.load(CATALOG))

    def add_stage(city: int, like: tuple[int, int, int], renamed: dict[int, int]):
        """like: 본뜰 무대의 이름, 꾸러미, 무대 본체 물체. renamed: 게임의 장면 자료 열쇠 -> 도시 것"""
        stage, original, body = like
        contents, package = game.load(original), name_key(f"package{city}")
        # 꾸러미의 기록 번호는 무대마다 다르다. 겹치면 도시를 옮길 때 서로 뒤바뀔 수 있다.
        objects = {number: name_key(f"object{city}/{number:08X}") for _, _, number, _ in scene_records(contents)}
        append.put(package, swap_words(contents, renamed | objects), original)
        catalog.add(0, 3, {stage: name_key(f"stage{city}"), original: package, body: objects[body]},
                    f"city{city:03d}_bigcity")
        print(f"도시 {city}: 무대 0x{name_key(f'stage{city}'):08X}, 꾸러미 0x{package:08X}")

    for city, (region, changes) in CITIES.items():
        keys = {kind: name_key(f"scene{city}/{kind}") for kind in regions[region]}
        renamed = {numbers[u32(data, 20)]: keys[kind] for kind, data in regions[region].items()}
        for kind, data in sorted(regions[region].items()):
            like = numbers[u32(data, 20)]
            if region and u32(data, 20) == BACKDROP:
                data = place_backdrop(data, region)
            if kind in changes:
                pictures = {key: picture(name, key) for key, name in changes[kind].items()}
                data = lists.recolor(data, regions[region][BASE], f"{city}/{kind}", pictures)
            append.put(keys[kind], swap_words(data, renamed), like)
        add_stage(city, (SHU_STAGE, SHU_PACKAGE, SHU_OBJECT), renamed)

    beiping = beiping_scenes(files, game, numbers)
    renamed = {key: name_key(f"scene{BEIPING}/{key:08X}") for key in beiping}
    for key, data in beiping.items():
        append.put(renamed[key], swap_words(data, renamed), key)
    add_stage(BEIPING, (NORTH_STAGE, NORTH_PACKAGE, NORTH_OBJECT), renamed)

    def sky(name: str) -> int:
        return numbers[game_hash(f"Envs_{name}.motor.kidsscndb.name")]

    for region, seasons in SKIES.items():
        for season, (file, like) in seasons.items():
            content = (files / f"{file}.dok").read_bytes()
            if (region, season) == (3, 2):
                content = fog_like_spring(content, game.load(sky("CITY002_SPRING")))
            original = f"{like}_{SEASONS[season]}"
            name = f"BIGCITY{region}_{SEASONS[season]}"
            append.put(name_key(f"sky/{name}"), content, sky(original))
            catalog.add(4, 6, {game_hash(original): game_hash(name), sky(original): name_key(f"sky/{name}")}, name)
            print(f"하늘 {name}: 0x{game_hash(name):08X}")
    append.replace(CATALOG, catalog.build())

    # 지역 궁성의 모델과 재질. 장면이 가리키는 것만 받은 묶음에서 옮긴다.
    used = [data for scenes in (*regions.values(), beiping) for data in scenes.values()]
    needed = {u32(data, i) for data in used for i in range(len(data) - 3)}
    for record in added:
        key = u32(record, 0x24)
        if key in needed:
            append.put(key, full.load(key), key)
    empty_unused(append, lists, written)
    append.build()
    write(append, out)


def picture_uses(scenes: dict[int, bytes], lists: TextureLists, load, new: dict[int, int]):
    """도시 하나의 물체들(모델 열쇠, 물체가 적은 색 그림들)과, 원래 그림 열쇠 -> 계절마다 그 자리에 쓰는 새 그림들.

    new: 낮 장면에서 바꾼 새 그림 열쇠 -> 원래 열쇠. 물체의 그림 목록은 공용이라 원래 열쇠를 적고 있다.
    """
    def pictures(scene: bytes, number: int) -> list[int | None]:
        records = {n: u32(scene, at + LIST_KEY) for at, _, n, kind in scene_records(scene) if kind == LIST}
        textures = lists.textures | {n: u32(scene, at) for n, at in texture_places(scene).items()}
        key = (lists.keys | records).get(number)
        return [textures.get(picture) for _, picture in struct.iter_unpack("<2I", load(key))] if key else []

    def colors(scene: bytes) -> dict[int, int | None]:
        return {number: next(iter(pictures(scene, u32(scene, at))), None) for number, at in materials(scene).items()}

    base, swaps = scenes[BASE], {}
    first = colors(base)
    for scene in scenes.values():
        for material, picture in colors(scene).items():
            swaps.setdefault(new.get(first[material], first[material]), set()).add(picture)
    objects = []
    for at, _, _, kind in scene_records(base):
        if kind == cover.OBJECT:
            places = {name: place for place, _, _, name in fields(base, at)}
            objects.append((u32(base, places[cover.OBJECT_MODEL]),
                            pictures(base, u32(base, places[cover.OBJECT_PICTURES]))))
    return objects, swaps


def empty_unused(append: Append, lists: TextureLists, written: dict[str, int]):
    """그림마다 어떤 모델도 쓰지 않는 칸을 비워 압축되게 한다."""
    used, names = {}, {key: name for name, key in written.items()}
    for city, (region, changes) in CITIES.items():
        scenes = {kind: append.contents[key][0] for kind in (BASE, AUTUMN, SUMMER, WINTER)
                  if (key := name_key(f"scene{city}/{kind}")) in append.contents}
        new = {written[name]: key for key, name in changes[BASE].items()}
        objects, swaps = picture_uses(scenes, lists, append.load, new)
        swaps = {old: {key for key in keys if key in names} for old, keys in swaps.items()}
        for key, grid in cover.used_tiles(objects, swaps, append.load).items():
            used[key] = used[key] | grid if key in used else grid
    for key, name in names.items():
        if key not in used:
            raise ValueError(f"어떤 모델도 쓰지 않는 그림: {name}")
        data, like = append.contents[key]
        append.contents[key] = cover.blank(data, used[key]), like


def write(append: Append, out: Path):
    data = append.catalog
    out.mkdir(parents=True, exist_ok=True)
    (out / "stage.data").write_bytes(append.data)
    (out / "stage.append.lz4").write_bytes(pack.legacy_lz4(data))
    (out / "root.records").write_bytes(pack.join_records(append.added))
    (out / "root.overrides").write_bytes(pack.join_records(append.changed))
    changes = [{"target": f"0002/{MODEL_PACK}", "appendLz4": "files/stage.append.lz4", "size": MODEL_SIZE,
                "unpackedSize": len(data), "md5": md5(data).hex(), "sharedFileId": FILE_ID},
               {"target": "0002/root.rdb", "records": "files/root.records"},
               {"target": "0002/root.rdb", "overrides": "files/root.overrides"}]
    (out / "gamefiles.json").write_text(json.dumps(changes, indent=2), encoding="utf-8")
    print(f"새 자료 {len(append.added)}개, 바꾼 기록 {len(append.changed)}개, "
          f"자료 {len(append.data)}바이트, 게임 파일에 붙일 것 {len(data)}바이트")


if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    build(*map(Path, sys.argv[1:]))
