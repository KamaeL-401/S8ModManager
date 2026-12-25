"""멀리서 쓸 가벼운 나무를 만들어 지도(판 3)에 덧붙인다(판 4).

    blender -b --factory-startup -P tools/map-view/far_trees.py -- 판3.s8map 판4.s8map

그리기마다 단계별 (인덱스 수, 인덱스 자리, 꼭짓점 자리)를 구역 범위 뒤에 붙인다. 나무가 아니면 원래 값이다.
단계를 고르는 배율은 native_map_view.inl 의 far_tree_pixels 다.
"""
import struct
import sys
from pathlib import Path

import bpy
import numpy as np
from mathutils.kdtree import KDTree

RATIOS = 0.40, 0.14  # 남기는 삼각형 비율
LEAF = 6


def lighter(corners, ratio):
    """corners: 삼각형 x 3 x (자리 3, 법선 3, UV 2)"""
    count = len(corners)
    flat = corners.reshape(-1, 8)
    points, inverse = np.unique(np.round(flat[:, :3], 5), axis=0, return_inverse=True)
    faces = inverse.reshape(-1, 3)
    solid = (faces[:, 0] != faces[:, 1]) & (faces[:, 1] != faces[:, 2]) & (faces[:, 0] != faces[:, 2])
    faces, kept = faces[solid], corners[solid]

    # 앞뒤로 겹친 면은 위를 보는 쪽만 남긴다(양면으로 그린다).
    up = np.argsort(-kept[:, :, 5].sum(1), kind="stable")
    _, first = np.unique(np.sort(faces[up], 1), axis=0, return_index=True)
    faces, kept = faces[up[first]], kept[up[first]]
    mesh = bpy.data.meshes.new("tree")
    mesh.from_pydata(points.tolist(), [], faces.tolist())
    layer = mesh.uv_layers.new()

    # from_pydata 는 면과 모서리 차례를 지킨다.
    layer.data.foreach_set("uv", kept[:, :, 6:].astype("f4").ravel())
    thing = bpy.data.objects.new("tree", mesh)
    bpy.context.scene.collection.objects.link(thing)
    change = thing.modifiers.new("light", "DECIMATE")
    change.ratio = min(1, ratio * count / len(faces))
    change.use_collapse_triangulate = True
    done = thing.evaluated_get(bpy.context.evaluated_depsgraph_get()).to_mesh()
    done.calc_loop_triangles()
    loops = np.array([t.loops[:] for t in done.loop_triangles], "i8").ravel()
    vertex = np.array([l.vertex_index for l in done.loops], "i8")[loops]
    place = np.array([v.co[:] for v in done.vertices], "f4")[vertex]
    uv = np.array([u.uv[:] for u in done.uv_layers[0].data], "f4")[loops]
    near = KDTree(len(flat))
    for i, p in enumerate(flat[:, :3]):
        near.insert(p, i)
    near.balance()
    normal = flat[[near.find(p)[1] for p in place], 3:6]
    thing.to_mesh_clear()
    bpy.data.objects.remove(thing)
    print(count, len(faces), "→", len(place) // 3)

    return np.concatenate([place, normal, uv], 1).astype("<f4")


def main(source, dest):
    data = np.memmap(source, "u1", "r")
    magic, version, nv, ni, nn, nd, nm, nt = struct.unpack("<4s7I", data[:32].tobytes())
    if magic != b"S8MP" or version != 3:
        raise ValueError("판 3 지도가 아니다")
    p = 128

    for _ in range(nt):
        w, h, m = struct.unpack("<3I", data[p:p + 12].tobytes())
        p += 12 + sum(max(w >> k, 1) * max(h >> k, 1) * 4 for k in range(m))

    blend = np.frombuffer(data[p:p + 64 * nm].tobytes(), "<i4").reshape(nm, 16)[:, 3]
    p += 64 * nm
    draws = np.frombuffer(data[p:p + 24 * nd].tobytes(), "<u4").reshape(nd, 6)
    table_end = p + 48 * nd
    vertices = np.frombuffer(data, "<f4", nv * 8, table_end).reshape(nv, 8)
    indices = np.frombuffer(data, "<u4", ni, table_end + 32 * nv)
    added, made, size = [], {}, 0
    levels = np.empty((nd, len(RATIOS), 3), "<u4")

    for row, (index, count, base, _, _, material) in enumerate(draws.tolist()):
        if blend[material] != LEAF:
            levels[row] = count, index, base
            continue

        for level, ratio in enumerate(RATIOS):
            key = index, count, base, level
            if key not in made:
                tree = lighter(vertices[base + indices[index:index + count].astype("i8")].reshape(-1, 3, 8), ratio)
                made[key] = len(tree), ni, nv + size
                added.append(tree)
                size += len(tree)

            levels[row, level] = made[key]

    # 새 나무는 꼭짓점을 나눠 쓰지 않으므로 0부터 세는 인덱스 하나를 함께 쓴다.
    order = np.arange(max(len(tree) for tree in added), dtype="<u4")
    with dest.open("wb") as file:
        file.write(struct.pack("<4s7I", magic, 4, nv + size, ni + len(order), nn, nd, nm, nt))
        data[32:table_end].tofile(file)
        levels.tofile(file)
        vertices.tofile(file)
        np.concatenate(added).tofile(file)
        indices.tofile(file)
        order.tofile(file)
        data[table_end + 32 * nv + 4 * ni:].tofile(file)


main(*map(Path, sys.argv[sys.argv.index("--") + 1:]))
