"""블렌더 장면을 게임 안 지도 렌더 시험용 파일(.s8map)로 뽑는다.

    blender -b 장면.blend --python export_map.py -- 출력.s8map

파일 구조(리틀 엔디언): 머리 → 텍스처(밉 포함 RGBA8) → 재질 → 그리기 → 정점 → 색인 → 인스턴스.
읽는 쪽은 src/scripting/native_map_view.inl.
"""
import os
import struct
import sys

import bpy
import numpy as np
from mathutils import Matrix, Vector

CAMERA = "Full campaign"
FOCUS = "3k_main_luoyang_capital"
MAX_ZOOM = 14.0
WIDTH, HEIGHT = 1920, 1080
BLENDS = {"MIX": 1, "MULTIPLY": 2, "OVERLAY": 3, "SOFT_LIGHT": 3, "COLOR": 4}


def srgb(color):
    c = np.clip(np.asarray(color[:3], "f8"), 0, 1)
    out = np.where(c <= 0.0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - 0.055)
    return [float(v) for v in out] + [1.0]


def image_of(socket):
    if not socket.is_linked:
        return None, None
    node = socket.links[0].from_node
    if node.type == "HUE_SAT":
        return image_of(node.inputs["Color"])

    return (node.image, node) if node.type == "TEX_IMAGE" else (None, None)


def parse_material(material):
    spec = dict(image=None, detail=None, alpha=False, blend=0, color=[0.8, 0.8, 0.8, 1.0],
                other=[1.0, 1.0, 1.0, 1.0], fac=0.0, scale=(1.0, 1.0))
    tree = material.node_tree if material else None
    bsdf = next((n for n in tree.nodes if n.type == "BSDF_PRINCIPLED"), None) if tree else None
    if not bsdf:
        return spec
    base = bsdf.inputs["Base Color"]
    spec["color"] = srgb(base.default_value)
    spec["alpha"] = bsdf.inputs["Alpha"].is_linked
    if not base.is_linked:
        return spec
    node = base.links[0].from_node

    if node.type in ("TEX_IMAGE","HUE_SAT"):
        spec["image"], _ = image_of(base)
    elif node.type == "MIX_RGB":
        first, second = node.inputs["Color1"], node.inputs["Color2"]
        spec["blend"] = BLENDS.get(node.blend_type, 1)
        spec["fac"] = float(node.inputs["Fac"].default_value)
        spec["image"], _ = image_of(first)
        if spec["image"] is None:
            spec["color"] = srgb(first.default_value)
        spec["detail"], detail_node = image_of(second)

        if spec["detail"] is None:
            spec["other"] = srgb(second.default_value)
        elif detail_node.inputs["Vector"].is_linked:
            math = detail_node.inputs["Vector"].links[0].from_node
            if math.type == "VECT_MATH":
                factor = math.inputs[3].default_value if math.operation == "SCALE" else math.inputs[1].default_value
                spec["scale"] = (float(factor), float(factor)) if math.operation == "SCALE" else (
                    float(factor[0]), float(factor[1]))

        print("MIX", material.name, node.blend_type, spec["fac"], spec["other"], spec["scale"])

    return spec


def texture_bytes(image, cutout=False, linear=False):
    width, height = image.size
    pixels = np.empty(width * height * 4, "f4")
    image.pixels.foreach_get(pixels)

    if image.name == "water-slopes-albedo.png":
        mask = bpy.data.images.load(os.path.abspath("out/wind-travel/water-roads-albedo.png"), check_existing=True)
        mask.colorspace_settings.name = "Non-Color"
        if tuple(mask.size) != tuple(image.size):
            raise ValueError("Road mask and water atlas dimensions differ")
        road = np.empty_like(pixels)
        mask.pixels.foreach_get(road)
        pixels[3::4] = road[::4]
        del road

    # 게임 전장 바위(kidsalb)는 선형 색으로 담겨 있어 Non-Color 로 묶였다. 이것도 바꿔야 검게 나오지 않는다.
    # 명산 그림(mount*)은 이미 화면용 색이라 그대로 둔다.
    if not image.name.startswith("mount") and (linear or image.colorspace_settings.name == "sRGB"):
        # Limit temporaries for the two full-country atlases.
        for rgb in np.array_split(pixels.reshape(-1,4)[:,:3], 128):
            rgb[:]=np.where(rgb<.0031308,rgb*12.92,1.055*np.maximum(rgb,0)**(1/2.4)-.055)

    level = np.clip(pixels.reshape(height, width, 4)[::-1] * 255.0 + 0.5, 0, 255).astype("f4")
    coverage = np.mean(level[..., 3] >= 90) if cutout else 0.0
    chain = []

    while True:
        encoded = level.astype("u1")
        if cutout and chain and 0 < coverage < 1 and min(level.shape[:2]) >= 4:
            threshold = np.quantile(level[..., 3], 1.0 - coverage)
            if threshold > 0:
                encoded[..., 3] = np.minimum(level[..., 3] * (90.0 / threshold), 255).astype("u1")

        chain.append(encoded.tobytes())
        h, w = level.shape[:2]
        if h == 1 and w == 1:
            break
        nh, nw = max(h // 2, 1), max(w // 2, 1)
        rows = level[: nh * 2] if h > 1 else np.concatenate([level, level])
        both = rows[:, : nw * 2] if w > 1 else np.concatenate([rows, rows], axis=1)
        samples = both.reshape(nh, 2, nw, 2, 4)

        if cutout:
            alpha = samples[..., 3:4]
            rgb = (samples[..., :3] * alpha).sum(axis=(1, 3)) / np.maximum(alpha.sum(axis=(1, 3)), 1e-8)
            level = np.concatenate((rgb, alpha.mean(axis=(1, 3))), axis=2)
        else:
            level = samples.mean(axis=(1, 3))

    return struct.pack("<3I", width, height, len(chain)) + b"".join(chain)


def mesh_arrays(mesh):
    """(정점 N×8, 재질 번호별 색인 배열) — 같은 정점·같은 UV 모서리는 하나로 합친다."""
    mesh.calc_loop_triangles()
    triangles = len(mesh.loop_triangles)
    corners = np.empty(triangles * 3, "i4")
    mesh.loop_triangles.foreach_get("loops", corners)
    slots = np.empty(triangles, "i4")
    mesh.loop_triangles.foreach_get("material_index", slots)
    loop_vertex = np.empty(len(mesh.loops), "i4")
    mesh.loops.foreach_get("vertex_index", loop_vertex)
    position = np.empty(len(mesh.vertices) * 3, "f4")
    mesh.vertices.foreach_get("co", position)
    normal = np.empty(len(mesh.loops) * 3, "f4")
    mesh.corner_normals.foreach_get("vector", normal)
    normal = normal.reshape(-1, 3)
    uv = np.zeros(len(mesh.loops) * 2, "f4")
    if mesh.uv_layers.active:
        mesh.uv_layers.active.data.foreach_get("uv", uv)
    uv = uv.reshape(-1, 2)

    keys = np.empty(len(mesh.loops), dtype=[("v", "i4"), ("s", "f4"), ("t", "f4"), ("n", "f4", 3)])
    keys["v"], keys["s"], keys["t"] = loop_vertex, uv[:, 0], uv[:, 1]
    keys["n"] = normal
    unique, inverse = np.unique(keys, return_inverse=True)
    vertices = np.empty((len(unique), 8), "f4")
    vertices[:, 0:3] = position.reshape(-1, 3)[unique["v"]]
    vertices[:, 3:6] = unique["n"]
    vertices[:, 6] = unique["s"]
    vertices[:, 7] = 1.0 - unique["t"]
    indices = inverse.astype("u4")[corners].reshape(-1, 3)

    return vertices, {int(slot): indices[slots == slot].ravel() for slot in np.unique(slots)}


def main():
    output = sys.argv[sys.argv.index("--") + 1]
    scene = bpy.context.scene
    scene.render.resolution_x, scene.render.resolution_y = WIDTH, HEIGHT

    # 원래 1080×800 으로 찍던 직교 카메라다. 16:9 에서도 같은 높이가 다 보이게 폭을 넓힌다(저장하지 않는다).
    scene.camera.data.ortho_scale *= (800 / 1080) * (WIDTH / HEIGHT)
    depsgraph = bpy.context.evaluated_depsgraph_get()

    textures, materials, texture_index, material_index = [], [], {}, {}

    def texture(image, cutout=False, linear=False):
        if image is None or not image.size[0]:
            return -1
        key = (image.name, cutout)
        if key not in texture_index:
            texture_index[key] = len(textures)
            textures.append(texture_bytes(image, cutout, linear))

        return texture_index[key]

    def atlas(name):
        if name == "Guandu battlefield terrain and campaign roads":
            return "ground"
        if name.startswith(("Pass slopes /", "Inland water", "Wu river", "campaign_navigable_")):
            return "water-slopes"
        return None

    def material(item):
        name = item.name if item else ""
        if name not in material_index:
            spec = parse_material(item)
            # These original castle atlases contain both masonry and cutout foliage.
            # Their packed RGBA is intact even when Blender only connects the Color socket.
            if name in {f"RTK8 / city_{style}_wall_06_rk" for style in ("cen","nor","sou","wst")}:
                spec["alpha"] = True
            if "tree_" in name and spec["alpha"]:
                bsdf = next(n for n in item.node_tree.nodes if n.type == "BSDF_PRINCIPLED")
                hue = next((n for n in item.node_tree.nodes if n.type == "HUE_SAT"), None)
                if hue:
                    spec["scale"] = tuple(hue.inputs[k].default_value for k in ("Saturation", "Value"))
                normal = bsdf.inputs["Normal"]
                if normal.is_linked and normal.links[0].from_node.type == "NORMAL_MAP":
                    spec["detail"], _ = image_of(normal.links[0].from_node.inputs["Color"])
                spec["blend"] = 6

            layer = atlas(name)
            if layer:
                path = os.path.abspath(f"out/wind-travel/{layer}-albedo.png")
                spec.update(image=bpy.data.images.load(path, check_existing=True),detail=None,blend=5,fac=0,alpha=False)
                if name.startswith(("Inland water", "Wu river", "campaign_navigable_")):
                    spec["blend"] = 7

            material_index[name] = len(materials)
            materials.append(struct.pack("<4i12f", texture(spec["image"], spec["alpha"], not spec["alpha"]),
                texture(spec["detail"]),
                                         int(spec["alpha"]), spec["blend"], *spec["color"], *spec["other"],
                                         spec["fac"], *spec["scale"], 0.0))

        return material_index[name]

    # 인스턴스 물체는 반복이 지나가면 못 쓴다. 메시는 처음 만났을 때 바로 뽑고 행렬만 모은다.
    groups = {}  # 평가된 메시 주소 → (정점, [(색인, 재질)], 행렬들)
    for instance in depsgraph.object_instances:
        obj = instance.object
        if obj.type != "MESH" or not len(obj.data.polygons):
            continue
        key = obj.data.as_pointer(), tuple(s.material.name if s.material else None for s in obj.material_slots)

        if key not in groups:
            mesh = obj.data
            vertices, by_slot = mesh_arrays(mesh)
            parts = []

            for slot, indices in by_slot.items():
                item = mesh.materials[slot] if slot < len(mesh.materials) else None
                if slot < len(obj.material_slots) and obj.material_slots[slot].material:
                    item = obj.material_slots[slot].material
                parts.append((indices, material(item)))

                if obj.name == "Main campaign" and item and atlas(item.name) == "ground":
                    # The authored heightfield paints sea_colour.dds where its source
                    # height <= 3084. Retain those existing faces beneath a water pass.
                    sea_level = -2.4518621
                    positions = vertices[:, :3]
                    transform = np.asarray(instance.matrix_world, dtype="f4")[2]
                    heights = positions @ transform[:3] + transform[3]
                    triangles = indices.reshape(-1, 3)
                    submerged = triangles[(heights[triangles] <= sea_level + 0.000002).any(axis=1)]

                    if submerged.size:
                        ocean_material = len(materials)
                        materials.append(struct.pack("<4i12f", -1,-1,0,8, *([0.0]*12)))
                        parts.append((submerged.ravel(), ocean_material))

            groups[key] = (vertices, parts, [])

        groups[key][2].append(np.array(instance.matrix_world, "f4")[:3].copy())

    vertex_parts, index_parts, instance_parts, draws = [], [], [], []
    vertex_count = index_count = instance_count = 0
    for vertices, parts, matrices in groups.values():
        for indices, number in parts:
            draws.append(struct.pack("<6I", index_count, len(indices), vertex_count, instance_count,
                                     len(matrices), number))
            index_parts.append(indices)
            index_count += len(indices)

        vertex_parts.append(vertices)
        vertex_count += len(vertices)
        instance_parts.append(np.stack(matrices))
        instance_count += len(matrices)

    camera = scene.camera.evaluated_get(depsgraph)
    depth = Matrix.Identity(4)
    depth[2][2], depth[2][3] = 0.5, 0.5
    view_projection = depth @ camera.calc_matrix_camera(depsgraph, x=WIDTH, y=HEIGHT) @ camera.matrix_world.inverted()
    sun = next(o for o in bpy.data.objects if o.type == "LIGHT" and o.data.type == "SUN")
    to_sun = (sun.matrix_world.to_3x3() @ Vector((0, 0, 1))).normalized()
    target = view_projection @ Vector((287,371,1,1))

    with open(output, "wb") as file:
        file.write(struct.pack("<4s7I", b"S8MP", 2, vertex_count, index_count, instance_count, len(draws),
                               len(materials), len(textures)))
        file.write(np.array(view_projection, "f4").tobytes())
        file.write(struct.pack("<8f", *to_sun, 0.0, target.x, target.y, MAX_ZOOM, 0.0))
        for data in textures:
            file.write(data)
        for data in materials + draws:
            file.write(data)
        for part in vertex_parts:
            file.write(part.tobytes())
        for part in index_parts:
            file.write(part.astype("u4").tobytes())
        for part in instance_parts:
            file.write(part.astype("f4").tobytes())

    print("EXPORT", output, "vertices", vertex_count, "triangles", index_count // 3, "instances", instance_count,
          "draws", len(draws), "materials", len(materials), "textures", len(textures))


if __name__ == "__main__":
    main()

