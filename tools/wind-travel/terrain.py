"""Sample visible ground and obstacles from the authored scene, without saving the scene."""
import bpy
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree
from pathlib import Path

out = Path("out/wind-travel")
atlas = Path("../S8ModManager/out/tw-blender/regional/check-hydro")
rows, cols = np.load(atlas / "dry-distance.npy", mmap_mode="r").shape
shape = (rows // 2, cols // 2)
height = np.full(shape, -100, "f4")
obstacle = np.full(shape, -100, "f4")
lake = np.zeros(shape, bool)
cache = {}

for inst in bpy.context.evaluated_depsgraph_get().object_instances:
    obj = inst.object
    if obj.type != "MESH":
        continue
    groups = {c.name for c in obj.original.users_collection}
    ground = "Campaign ground" in groups
    water = bool(groups & {"Inland lake surfaces", "Wu river mouth"})
    solid = bool(groups & {"Battlefield cliff landmarks", "Battlefield rock outcrops - mountain flanks",
                           "Liangzhou - Didao mountain meshes", "Landmarks - native placements",
                           "관문 능선과 강둑"})
    if not (ground or water or solid):
        continue
    mesh = obj.data
    key = mesh.as_pointer()
    if key not in cache:
        cache[key] = BVHTree.FromObject(obj, bpy.context.evaluated_depsgraph_get())
    tree = cache[key]
    matrix = inst.matrix_world
    inv = matrix.inverted_safe()
    down = inv.to_3x3() @ Vector((0, 0, -1))
    bounds = np.array([matrix @ Vector(corner) for corner in obj.bound_box])[:, :2] * 3
    low = np.maximum(0, np.floor(bounds.min(axis=0)).astype(int))
    high = np.minimum(shape[::-1], np.ceil(bounds.max(axis=0)).astype(int) + 1)

    for row in range(low[1], high[1]):
        for col in range(low[0], high[0]):
            hit = tree.ray_cast(inv @ Vector((col/3, row/3, 150)), down)[0]
            if hit is None:
                continue
            if water:
                lake[row, col] = True
            else:
                target = height if ground else obstacle
                target[row, col] = max(target[row, col], (matrix @ hit).z)

assert np.count_nonzero(height > -100) > 1_000_000 and lake.any() and (obstacle > -100).any()
np.savez(out / "terrain.npz", height=height, obstacle=obstacle, lake=lake)

