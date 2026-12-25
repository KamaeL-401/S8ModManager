"""Reopen the saved scene, check assets and render a single map-scale comparison."""
import json
import math
from pathlib import Path

import bpy
from mathutils import Vector

out = Path(__file__).resolve().parents[2] / 'out/next-landmarks'
bpy.ops.wm.open_mainfile(filepath=str(out / 'Landmarks.blend'), load_ui=False, use_scripts=False)
scene = bpy.context.scene
sites = json.loads((out / 'sites.json').read_text(encoding='utf8'))
sources = json.loads((out / 'sources.json').read_text(encoding='utf8'))
assert {s['key'] for s in sites} == {'baima', 'ganlu', 'congtai', 'langya'} and len(sites) == 4
images = [im for im in bpy.data.images if im.source == 'FILE']
assert len(images) > 0 and all(image.packed_file for image in images)
checked = set()

for site in sites:
    coll = bpy.data.collections[site['title']]
    assert coll.asset_data and coll['site'] == site['key']
    assert coll['guide_city'] == site['guide_city']
    models = {obj.data['source'] for obj in coll.objects if 'source' in obj.data}
    assert models == set(site['sources']) and models <= set(sources)
    assert any('/area_of_interest/' in name for name in models)
    assert any('/settlements/' in name for name in models)
    assert not any('mount' in name for name in models)
    assert sum(len(obj.data.loop_triangles) for obj in coll.objects) == site['triangles']
    offsets = [obj.matrix_world @ Vector(v) - coll.instance_offset
               for obj in coll.objects for v in obj.bound_box]
    assert all(math.isfinite(coord) for point in offsets for coord in point)
    assert abs(min(point.z for point in offsets)) < 1e-5

    for obj in coll.objects:
        mesh = obj.data
        if mesh in checked:
            continue
        assert mesh.materials and len(mesh.vertices) and not mesh.validate()
        if 'source' in mesh:
            assert mesh.uv_layers.active
        checked.add(mesh)

    print('PASS',site['key'],site['triangles'],'triangles')

print('PASS',len(checked),'meshes,',len(images),'packed images')

# This arrangement is only for the verification render. Never save these transforms.
for i,site in enumerate(sites):
    coll = bpy.data.collections[site['title']]
    target = Vector(((i%2-.5)*10.25,(.5-i//2)*12.75,0))
    for obj in coll.objects:
        obj.location = target + obj.location - coll.instance_offset

camera = scene.camera
camera.location = Vector((0,-30,23.8))
camera.rotation_euler = (Vector((0,0,1.3))-camera.location).to_track_quat('-Z','Y').to_euler()
camera.data.ortho_scale = 20.8
scene.render.resolution_x = 1600
scene.render.resolution_y = 1230
scene.render.filepath = str(out/'Landmarks.png')
bpy.ops.render.render(write_still=True)
