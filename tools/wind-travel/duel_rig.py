"""단기접전 모델(G1M)의 뼈대·가중치와 동작(G2A)을 푼다.

행렬은 모두 열벡터 기준(세계 = 부모 @ 자식)이고 단위는 원본 그대로다.
"""
import struct

import numpy as np

FORMATS = {0: ("<f4", 1), 1: ("<f4", 2), 2: ("<f4", 3), 3: ("<f4", 4), 5: ("u1", 4), 7: ("<u2", 4),
           9: ("<u4", 4), 10: ("<f2", 2), 11: ("<f2", 4), 13: ("u1", 4)}
WEIGHT, JOINT, POSITION, NORMAL, PSIZE, UV, TANGENT, BINORMAL, COLOR, FOG = 1, 2, 0, 3, 4, 5, 6, 7, 10, 11
RIGID, CLOTH = 0, 1  # 메시 묶음 종류


def rotation(q):
    x, y, z, w = np.moveaxis(np.asarray(q, "f8"), -1, 0)
    m = np.zeros(x.shape + (3, 3))
    m[..., 0, 0], m[..., 0, 1], m[..., 0, 2] = 1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)
    m[..., 1, 0], m[..., 1, 1], m[..., 1, 2] = 2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)
    m[..., 2, 0], m[..., 2, 1], m[..., 2, 2] = 2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)

    return m


def compose(q, t, s):
    m = np.zeros(np.shape(q)[:-1] + (4, 4))
    m[..., :3, :3] = rotation(q) * np.asarray(s)[..., None, :]
    m[..., :3, 3] = t
    m[..., 3, 3] = 1

    return m


class Model:
    def __init__(self, blob):
        self.chunks = {}
        offset = struct.unpack_from("<I", blob, 12)[0]
        while offset + 12 <= len(blob):
            tag, _, size = struct.unpack_from("<4s4sI", blob, offset)
            self.chunks[tag] = blob[offset:offset + size]
            offset += size

        self.read_skeleton(self.chunks[b"SM1G"])
        self.read_geometry(self.chunks[b"GM1G"])

    def read_skeleton(self, d):
        start, _, count, slots = struct.unpack_from("<IIHH", d, 12)
        ids = struct.unpack_from(f"<{slots}H", d, 28)
        self.local_of = {track: local for track, local in enumerate(ids) if local != 0xFFFF}
        joint = np.frombuffer(d, np.dtype([("s", "<f4", 3), ("parent", "<i4"), ("q", "<f4", 4), ("t", "<f4", 4)]),
            count, start)
        self.parent = joint["parent"].copy()
        self.q, self.t, self.s = joint["q"].copy(), joint["t"][:, :3].copy(), joint["s"].copy()
        self.bind = self.world(compose(self.q, self.t, self.s))

    def world(self, local):
        out = np.empty_like(local)
        for i, parent in enumerate(self.parent):
            out[..., i, :, :] = local[..., i, :, :] if parent < 0 else out[..., parent, :, :] @ local[..., i, :, :]
        return out

    def read_geometry(self, d):
        self.geometry = d
        sections, p = {}, 48
        for _ in range(struct.unpack_from("<I", d, 44)[0]):
            tag, size, count = struct.unpack_from("<III", d, p)
            sections[tag & 255] = (p + 12, count)
            p += size

        self.buffers = []
        p, count = sections[4]
        for _ in range(count):
            _, stride, n, _ = struct.unpack_from("<4I", d, p)
            self.buffers.append(np.frombuffer(d, "u1", stride * n, p + 16).reshape(n, stride))
            p += 16 + stride * n

        self.layouts = []
        p, count = sections[5]
        for _ in range(count):
            n = struct.unpack_from("<I", d, p)[0]
            streams = struct.unpack_from(f"<{n}I", d, p + 4)
            p += 4 + 4 * n
            attributes = {}
            n = struct.unpack_from("<I", d, p)[0]

            for i in range(n):
                buffer, offset, kind, _, semantic, layer = struct.unpack_from("<HHBBBB", d, p + 4 + 8 * i)
                attributes[semantic, layer] = (streams[buffer], offset, kind)

            p += 4 + 8 * n
            self.layouts.append(attributes)

        self.palettes = []
        p, count = sections[6]
        for _ in range(count):
            n = struct.unpack_from("<I", d, p)[0]
            self.palettes.append(np.frombuffer(d, "<u4", 3 * n, p + 4).reshape(n, 3))
            p += 4 + 12 * n

        self.indices = []
        p, count = sections[7]
        for _ in range(count):
            n, bits, _ = struct.unpack_from("<III", d, p)
            self.indices.append(np.frombuffer(d, f"<u{bits // 8}", n, p + 12))
            p = (p + 12 + n * (bits // 8) + 3) & ~3

        p, count = sections[8]
        self.submeshes = [struct.unpack_from("<14I", d, p + 56 * i) for i in range(count)]
        self.groups = []
        p, count = sections[9]

        for _ in range(count):
            lod, group, _, first, second = struct.unpack_from("<5I", d, p)
            p += 36
            for _ in range(first + second):
                name = d[p:p + 16].split(b"\0")[0].decode("ascii", "replace")
                kind, _, external, n = struct.unpack_from("<HHII", d, p + 16)
                members = struct.unpack_from(f"<{n}I", d, p + 28)
                p += 28 + 4 * max(n, 1)
                self.groups.append((lod, group, name, kind, external, members))

    def attribute(self, layout, semantic, layer=0):
        entry = self.layouts[layout].get((semantic, layer))
        if entry is None:
            return None
        buffer, offset, kind = entry
        dtype, n = FORMATS[kind]
        size = np.dtype(dtype).itemsize * n
        raw = self.buffers[buffer][:, offset:offset + size]
        value = raw.copy().view(dtype).reshape(len(raw), n)

        return value / 255.0 if kind == 13 else value


def motion(blob, model, additive=None):
    """동작을 (프레임, 뼈, 4, 4) 지역 행렬로 푼다. 자취가 없는 뼈는 기본 자세(또는 additive 의 값)를 쓴다."""
    magic, version, size, fps, packed, timing, _ = struct.unpack_from("<4s4sIfIII", blob)
    if magic != b"_A2G" or version != b"0400":
        raise ValueError("지원하지 않는 G2A")
    tracks, length = packed >> 20, packed & 0x3FFF
    frames = np.arange(length, dtype="f8")
    q, t, s = (np.repeat(v[None].astype("f8"), length, 0) for v in (model.q, model.t, model.s))
    table = 32 + 4 * tracks
    used = set()

    for joint, offset in struct.iter_unpack("<HH", blob[32:table]):
        p = table + 4 * offset
        local = model.local_of.get(joint >> 4)
        for _ in range(joint & 15):
            channel, keys, first = struct.unpack_from("<HHI", blob, p)
            times = np.frombuffer(blob, "<u2", keys, p + 8).astype("i8")
            p += 8 + 4 * ((keys + 1) // 2)
            if local is None:
                continue
            used.add(local)
            data = np.frombuffer(blob, "<u8", 4 * keys, table + timing + 32 * first).reshape(keys, 4)

            # 한 줄(64비트) = 4비트 지수 + 20비트 정수 셋. 줄 순서는 상수·1차·2차·3차 계수다.
            scale = (((data >> 37) & 0x7800000) + 0x32000000).astype("<u4").view("<f4").astype("f8")
            axes = [((data >> shift) & 0xFFFFF000).astype("<u4").view("<i4") for shift in (28, 8)]
            axes.append(((data << np.uint64(12)) & 0xFFFFFFFF).astype("<u4").view("<i4"))
            coefficients = np.stack(axes, -1) * scale[..., None]  # (열쇠, 차수, 축)
            k = np.clip(np.searchsorted(times, frames, "right") - 1, 0, keys - 1)
            end = np.append(times[1:], max(length, times[-1] + 1))
            u = np.clip((frames - times[k]) / np.maximum(end[k] - times[k], 1), 0, 1) if keys > 1 else np.zeros(length)
            value = sum(coefficients[k, order] * u[:, None] ** order for order in range(4))

            if channel == 0:
                angle = np.linalg.norm(value, axis=1, keepdims=True)
                half = np.where(angle > 1e-6, np.sin(angle / 2) / np.maximum(angle, 1e-9), 0.5)
                q[:, local] = np.concatenate([value * half, np.cos(angle / 2)], 1)
            elif channel == 1:
                t[:, local] = value
            elif channel == 2:
                s[:, local] = value

    return dict(fps=fps, length=length, local=compose(q, t, s), used=used)


class Net:
    """천 묶음 하나의 조종점: 부모 뼈, 부모 공간 자리, 이웃(왼·오른·위·아래), 고정 여부."""

    def __init__(self, model, parent, local, links):
        self.joint = model.local_of[parent & 0x7FFFFFFF]
        self.local = local.astype("f8")
        self.links = links[:, :4].astype("i8")
        self.pinned = links[:, 4] != 0
        if not self.pinned.any():
            self.pinned = self.links[:, 2] < 0
        m = model.bind[self.joint]
        self.rest = self.local @ m[:3, :3].T + m[:3, 3]
        pairs = set()

        for i, (left, right, up, down) in enumerate(self.links):
            for j in (right, down):
                if j >= 0:
                    pairs.add((i, j))
                    if self.links[j, 1 if j == right else 3] >= 0:  # 굽힘
                        pairs.add((i, self.links[j, 1 if j == right else 3]))

            if right >= 0 and self.links[right, 3] >= 0:  # 비틀림
                pairs.add((i, self.links[right, 3]))
                if down >= 0:
                    pairs.add((right, down))

        self.pairs = np.array([p for p in pairs if min(p) >= 0 and p[0] != p[1]], "i8").reshape(-1, 2)
        self.lengths = np.linalg.norm(self.rest[self.pairs[:, 0]] - self.rest[self.pairs[:, 1]], axis=1)

    def frames(self, points):
        """조종점마다 이웃으로 세운 좌표축과 자리(4x4)."""
        own = np.arange(len(self.links))
        near = np.where(self.links < 0, own[:, None], self.links)
        x = points[..., near[:, 1], :] - points[..., near[:, 0], :]
        y = points[..., near[:, 3], :] - points[..., near[:, 2], :]
        lone = np.linalg.norm(x, axis=-1, keepdims=True) < 1e-6
        x = np.where(lone, np.cross(y, [0.0, 0.0, 1.0]) + [1e-6, 0, 0], x)
        x /= np.linalg.norm(x, axis=-1, keepdims=True)
        z = np.cross(x, y)
        z /= np.maximum(np.linalg.norm(z, axis=-1, keepdims=True), 1e-9)
        m = np.zeros(points.shape[:-1] + (4, 4))
        m[..., :3, 0], m[..., :3, 1], m[..., :3, 2], m[..., :3, 3], m[..., 3, 3] = x, np.cross(z, x), z, points, 1

        return m


def nets(model):
    d = model.chunks.get(b"ONUN")
    found = []
    if not d:
        return found
    magic, size, count = struct.unpack_from("<III", d, 16)
    if magic != 0x00030001:
        raise ValueError("지원하지 않는 천 자료")
    p = 28

    for _ in range(count):
        parent, points, shapes, a, b, c = struct.unpack_from("<6I", d, p)
        p += 24 + 0x5C
        local = np.frombuffer(d, "<f4", 4 * points, p).reshape(points, 4)[:, :3]
        links = np.frombuffer(d, "<i4", 6 * points, p + 16 * points).reshape(points, 6).copy()
        links[:, 4] = links[:, 2] < 0  # 0x30001 에는 고정 표시가 실수로 적혀 있어 아래에서 다시 채운다
        p += 40 * points + 48 * shapes + 4 * (a + b + c)
        found.append([parent, local, links])

    # 고정 표시는 0x30005 의 같은 묶음에 정수로 적혀 있다.
    p = 16
    while p + 12 <= len(d):
        magic, size, count = struct.unpack_from("<III", d, p)
        if magic == 0x00030005:
            q = p + 16
            for entry in range(count):
                lods = struct.unpack_from("<I", d, q + 8)[0]
                q += 0x24
                for lod in range(lods):
                    head = struct.unpack_from("<12I", d, q)
                    extra = struct.unpack_from("<2I", d, q + 48) if head[11] else (0, 0)
                    q += 48 + (8 if head[11] else 0)
                    q += struct.unpack_from("<I", d, q)[0]

                    if lod == 0 and head[0] == len(found[entry][1]):
                        rows = np.frombuffer(d, "<i4", 11 * head[0], q).reshape(-1, 11)
                        found[entry][2][:, :5] = rows[:, 6:11]

                    q += head[0] * (44 + 32 * bool(head[1] & 1) + 24 * bool(head[1] & 2) + 4 * bool(head[1] & 4))
                    q += sum(n * k for n, k in zip(head[2:10], (4, 12, 16, 12, 8, 48, 72, 32)))
                    for _ in range(head[10]):
                        q += 16 + 4 * struct.unpack_from("<I", d, q)[0]
                    q += extra[0] * extra[1]

        p += size

    return [Net(model, *entry) for entry in found]


def unique_index(model, number):
    sub = model.submeshes[number]
    index = model.indices[sub[7]][sub[12]:sub[12] + sub[13]].astype("i8")
    used, index = np.unique(index, return_inverse=True)

    return sub[1], used, index


def influences(model, number, used):
    """꼭짓점마다 뼈 8개와 가중치. 마지막 가중치는 1에서 나머지를 뺀 값이다."""
    layout, palette = model.submeshes[number][1], model.palettes[model.submeshes[number][2]]
    slots = [model.attribute(layout, JOINT, i) for i in range(2)]
    weights = [model.attribute(layout, WEIGHT, i) for i in range(2)]
    slots = np.concatenate([s[used] for s in slots if s is not None], 1).astype("i8")
    weights = np.concatenate([w[used] for w in weights if w is not None], 1).astype("f8")

    if weights.shape[1] < slots.shape[1]:
        rest = np.clip(1 - weights.sum(1, keepdims=True), 0, 1)
        weights = np.concatenate([weights, rest], 1)
        weights = np.pad(weights, ((0, 0), (0, slots.shape[1] - weights.shape[1])))

    bones = (palette[np.clip(slots // 3, 0, len(palette) - 1), 2] & 0x7FFFFFFF).astype("i8")
    return bones, weights[:, :slots.shape[1]]


def top(bones, weights, keep=4):
    order = np.argsort(-weights, axis=1)[:, :keep]
    bones, weights = (np.take_along_axis(v, order, 1) for v in (bones, np.clip(weights, 0, None)))
    total = weights.sum(1, keepdims=True)
    weights = np.where(total > 1e-6, weights / np.maximum(total, 1e-6), [1.0] + [0.0] * (keep - 1))

    return bones, weights


def parts(model, cloth):
    """가장 자세한 단계의 부분 메시: (재질, 자리, 법선, UV, 뼈 4개, 가중치 4개, 색인).

    천의 조종점은 뼈대 뒤에 이어지는 뼈로 센다.
    """
    result = []
    first = np.cumsum([len(model.parent)] + [len(net.rest) for net in cloth])

    for lod, group, _, kind, external, members in model.groups:
        if lod or group:
            continue
        for n in members:
            layout, used, index = unique_index(model, n)
            get = lambda semantic, layer=0: model.attribute(layout, semantic, layer)[used].astype("f8")
            if kind != CLOTH:
                position, normal = get(POSITION)[:, :3], get(NORMAL)[:, :3]
                bones, weights = top(*influences(model, n, used))
            else:
                net = cloth[external % 10000]
                points = net.rest
                across, across2, along, along2, detail = get(POSITION), get(BINORMAL), get(WEIGHT), get(COLOR,
                    1), get(NORMAL)
                rows = [np.minimum(get(*key).astype("i8"), len(points) - 1)
                    for key in ((JOINT, 0), (PSIZE, 0), (FOG, 0), (UV, 5))]
                u = np.stack([np.einsum("nk,nkj->nj", across, points[r]) for r in rows], 1)
                v = np.stack([np.einsum("nk,nkj->nj", across2, points[r]) for r in rows], 1)
                a, b, c = (np.einsum("nk,nkj->nj", k, m) for k, m in ((along, u), (along2, u), (along, v)))
                d = np.cross(b, c)
                d /= np.maximum(np.linalg.norm(d, axis=1, keepdims=True), 1e-9)
                normal = b * detail[:, 1:2] + c * detail[:, 0:1] + d * detail[:, 2:3]
                position = a + d * detail[:, 3:4]
                bones = np.concatenate(rows, 1) + first[external % 10000]
                weights = np.concatenate([along[:, i:i + 1] * across for i in range(4)], 1)
                fixed = np.linalg.norm(c, axis=1) < 1e-9

                if fixed.any():  # 몸에 꿰맨 부분은 부모 뼈 공간의 보통 꼭짓점이다.
                    m = model.bind[net.joint]
                    position[fixed] = across[fixed, :3] @ m[:3, :3].T + m[:3, 3]
                    normal[fixed] = detail[fixed, :3] @ m[:3, :3].T
                    own, own_weight = influences(model, n, used)
                    bones[fixed], weights[fixed] = net.joint, 0
                    bones[fixed, :4], weights[fixed, :4] = own[fixed, :4], own_weight[fixed, :4]

                bones, weights = merge(bones, weights)
                bones, weights = top(bones, weights)

            normal = normal / np.maximum(np.linalg.norm(normal, axis=1, keepdims=True), 1e-9)
            result.append((model.submeshes[n][5], position, normal, get(UV)[:, :2], bones, weights, index))

    return result


def merge(bones, weights):
    """같은 뼈가 여러 번 적힌 가중치를 앞쪽으로 모은다."""
    order = np.argsort(bones, axis=1, kind="stable")
    bones, weights = (np.take_along_axis(v, order, 1).copy() for v in (bones, weights))

    for i in range(bones.shape[1] - 1, 0, -1):
        same = bones[:, i] == bones[:, i - 1]
        weights[same, i - 1] += weights[same, i]
        weights[same, i] = 0

    return bones, weights


def simulate(cloth, pose, fps, wind, bodies, rounds=3, substeps=3, iterations=14):
    """조종점을 중력·맞바람·몸통 충돌로 늘어뜨린다. pose: (프레임, 뼈, 4, 4) 세계 행렬, 되풀이되는 동작.

    bodies: [(시작점, 끝점, 반지름)] — 점은 (프레임, 3).
    """
    length = len(pose)
    result = []
    dt = 1 / (fps * substeps)

    for net in cloth:
        anchor = np.einsum("fij,pj->fpi", pose[:, net.joint, :3, :3], net.local) + pose[:, net.joint, None, :3, 3]
        # 모두 늘어뜨리면 쉬는 자세가 사라지므로 처음은 쉬는 자세에서 시작한다.
        x = anchor[0].copy()
        before = x.copy()
        i, j = net.pairs.T
        move = np.where(net.pinned, 0.0, 1.0)
        total = np.maximum(move[i] + move[j], 1e-9)
        share = np.zeros(len(x))
        np.add.at(share, i, 1)
        np.add.at(share, j, 1)
        share = 1.6 / np.maximum(share, 1)
        history = np.empty((rounds * length, len(x), 3))

        for frame in range(rounds * length):
            f, g = frame % length, (frame + 1) % length
            for step in range(substeps):
                s = (step + 1) / substeps
                velocity = (x - before) / dt
                force = np.array([0.0, -980.0, 0.0]) + (np.asarray(wind) - velocity) * 2.2
                before, x = x, x + velocity * dt * 0.995 + force * dt * dt
                target = anchor[f] * (1 - s) + anchor[g] * s
                x[net.pinned] = target[net.pinned]
                capsules = [(a[f] * (1 - s) + a[g] * s, b[f] * (1 - s) + b[g] * s, r) for a, b, r in bodies]

                for _ in range(iterations):
                    d = x[j] - x[i]
                    l = np.maximum(np.linalg.norm(d, axis=1), 1e-9)
                    push = d * ((l - net.lengths) / (l * total))[:, None]
                    shift = np.zeros_like(x)
                    np.add.at(shift, i, push * move[i][:, None])
                    np.add.at(shift, j, -push * move[j][:, None])
                    x = x + shift * share[:, None]

                for a, b, r in capsules:
                    ab = b - a
                    u = np.clip((x - a) @ ab / max(ab @ ab, 1e-9), 0, 1)
                    d = x - (a + u[:, None] * ab)
                    l = np.maximum(np.linalg.norm(d, axis=1), 1e-9)
                    inside = (l < r) & ~net.pinned
                    x[inside] += (d * ((r - l) / l)[:, None])[inside]

            history[frame] = x

        # 끝이 처음으로 이어지게 남은 차이를 마지막 0.4초에 나눠 넣는다.
        last = history[-length:].copy()
        blend = min(length // 3, int(fps * 0.4))
        last[-blend:] += (last[0] - last[-1]) * np.linspace(0, 1, blend)[:, None, None]
        result.append(last)

    return result