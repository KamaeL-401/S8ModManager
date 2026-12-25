"""말 탄 장수의 굽기 자료를 만든다: 장수 동작을 안장에 얹고 천을 늘어뜨린다."""
import struct

import numpy as np
import duel_rig as rig

SEAT = 58  # 말의 안장 뼈
FREE = {1, 23, 24}  # 동작의 자리 값을 쓰는 뼈(골반·무기). 나머지는 장수마다 다른 뼈 길이를 지킨다.
GALLOP, IDLE = ("0010", 2, (0, 0, -420)), ("0000", 4, (0, 0, -40))  # 동작, 몇 프레임마다 한 장, 맞바람
RIDERS = {"501_DUEL_NMAN": (1, 4, 5, 6, 8, 9, 10, 16), "502_DUEL_MMAN": (2, 3, 7, 11, 12, 13, 14),
    "503_DUEL_NFEMALE": (15,)}
HORSE = "504_DUEL_HORSE"
SHIP = 9999  # 강을 건널 때 타는 배(주가)의 파일 번호
SHIP_SCALE = .42  # 원본 배는 장수보다 훨씬 커서 지도에 맞춰 줄인다.


def capsule(pose, model, a, b, radius):
    a, b = (pose[:, model.local_of[i], :3, 3] for i in (a, b))
    return a, b, radius


def horse_body(model, pose):
    m = pose[:, 1]
    at = lambda *p: np.einsum("fij,j->fi", m[:, :3, :3], np.array(p, "f8") - [0, 166, 0]) + m[:, :3, 3]
    return [(at(0, 150, 62), at(0, 152, -70), 34), capsule(pose, model, 4, 6, 20)]


def body(model, pose):
    return [capsule(pose, model, *v) for v in ((2, 5, 13), (5, 6, 9), (7, 9, 9), (8, 10, 9), (9, 11, 7), (10, 12, 7),
                                              (17, 19, 6), (18, 20, 6), (19, 21, 5), (20, 22, 5))]


def bake(model, blob, horse, horse_blob, wind, step):
    """step 프레임마다 한 장. (행렬[장, 뼈, 3, 4], 초당 장수)"""
    seat = None
    if model is not horse:
        h = horse.world(rig.motion(horse_blob, horse)["local"])[:-1]
        seat = h[:, horse.local_of[SEAT]]

    clip = rig.motion(blob, model)
    local = clip["local"]
    if seat is not None:
        for track, joint in model.local_of.items():
            if track not in FREE:
                local[:, joint, :3, 3] = model.t[joint]

    pose = model.world(local)[:-1]
    if seat is not None:
        pose = np.einsum("fij,fbjk->fbik", seat, pose)
        bodies = body(model, pose) + horse_body(horse, h)
    else:
        bodies = horse_body(model, pose)

    cloth = rig.nets(model)
    points = rig.simulate(cloth, pose, clip["fps"], wind, bodies)
    matrices = [pose @ np.linalg.inv(model.bind)]
    for net, p in zip(cloth, points):
        matrices.append(net.frames(p) @ np.linalg.inv(net.frames(net.rest)))

    return np.concatenate(matrices, 1)[::step, :, :3].astype("f4"), clip["fps"] / step


def clip_name(code):
    """모델 이름(MP001 등)이 쓰는 동작 묶음."""
    if code[:2] == "MG":
        return "503_DUEL_NFEMALE" if code == "MG027" else "501_DUEL_NMAN"
    return HORSE if code == "MH001" else next(k for k, v in RIDERS.items() if int(code[2:]) in v)


def convert(path, code, blob, horse_blob, clips, textures):
    """S8A3: 머리 → 그리기 목록 → 꼭짓점(32바이트) → 색인 → 꼭짓점마다 뼈·가중치(u16 넷씩) → 달리기·서 있기 행렬."""
    horse = rig.Model(horse_blob)
    model = horse if code == "MH001" else rig.Model(blob)
    vertices, faces, skin, draws, count, first = [], [], [], [], 0, 0

    for material, position, normal, uv, bones, weights, index in rig.parts(model, rig.nets(model)):
        if not textures[material]:  # 눈 위에 옅게 덮는 그늘은 그리지 않는다.
            continue
        draws.append((first, len(index), textures[material]))
        vertices.append(np.column_stack([position, normal, uv]))
        faces.append(index + count)
        skin.append(np.column_stack([bones, np.round(weights * 65535)]))
        first += len(index)
        count += len(position)

    group = clip_name(code)
    poses = [bake(model, clips[f"{group}_{name}"], horse, clips[f"{HORSE}_{name}"], wind, step)[0]
             for name, step, wind in (GALLOP, IDLE)]
    vertices, faces = np.concatenate(vertices).astype("<f4"), np.concatenate(faces).astype("<u4")
    if not np.isfinite(vertices).all() or not all(np.isfinite(p).all() for p in poses):
        raise ValueError(f"{code}: 잘못된 값")

    with path.open("wb") as f:
        f.write(struct.pack("<4s6I", b"S8A3", count, first, len(draws), poses[0].shape[1], len(poses[0]),
            len(poses[1])))
        np.asarray(draws, "<u4").tofile(f)
        vertices.tofile(f)
        faces.tofile(f)
        np.concatenate(skin).astype("<u2").tofile(f)
        for p in poses:
            p.astype("<f4").tofile(f)

    return code, count, poses[0].shape


def ship(path, blob, textures):
    """움직이지 않는 배를 장수와 같은 S8A3 로 쓴다(뼈 하나, 동작 한 장)."""
    model = rig.Model(blob)
    vertices, faces, draws, count, first = [], [], [], 0, 0

    for lod, group, _, _, _, members in model.groups:
        if lod or group:
            continue
        for n in members:
            layout, used, index = rig.unique_index(model, n)
            get = lambda semantic: model.attribute(layout, semantic)[used].astype("f8")
            material = textures[model.submeshes[n][5]]
            if not material:
                continue

            # 뼈가 적힌 부분(노 따위)은 이미 모델 공간에 있고, 나머지만 뼈 공간에서 옮긴다.
            rigid = model.attribute(layout, rig.JOINT) is None
            bind = model.bind[model.palettes[model.submeshes[n][2]][0, 2] & 0x7FFFFFFF] if rigid else np.eye(4)
            vertices.append(np.column_stack([(get(rig.POSITION)[:, :3] @ bind[:3, :3].T + bind[:3, 3]) * SHIP_SCALE,
                                             get(rig.NORMAL)[:, :3] @ bind[:3, :3].T, get(rig.UV)[:, :2]]))
            faces.append(index + count)
            draws.append((first, len(index), material))
            first += len(index)
            count += len(used)

    vertices = np.concatenate(vertices).astype("<f4")
    with path.open("wb") as f:
        f.write(struct.pack("<4s6I", b"S8A3", count, first, len(draws), 1, 1, 1))
        np.asarray(draws, "<u4").tofile(f)
        vertices.tofile(f)
        np.concatenate(faces).astype("<u4").tofile(f)
        np.tile(np.array([0, 0, 0, 0, 65535, 0, 0, 0], "<u2"), (count, 1)).tofile(f)
        np.tile(np.eye(4, dtype="<f4")[:3], (2, 1, 1)).tofile(f)

    return "MA101", count, first // 3, vertices[:, :3].min(0).round(), vertices[:, :3].max(0).round()
