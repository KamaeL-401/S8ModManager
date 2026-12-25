"""Blender 5.1. Run on the original Wind65 scene, with a new output directory after --."""
from pathlib import Path
import sys
import bpy

out = Path(sys.argv[sys.argv.index('--') + 1]).resolve()
out.mkdir(exist_ok=True, parents=True)
dest = out / 'Wind65-Travel.blend'
if dest.exists() or '풍운 전국도 · 52–65' not in bpy.data.collections:
    raise ValueError("Expected a new output and the 65-city scene")
scene = bpy.context.scene

# Lift blue sky fill on shaded walls without bleaching sunlit terrain.
sky = scene.world.node_tree.nodes.get('Background')
sky.inputs[0].default_value = (0.54, 0.65, 0.88, 1)
sky.inputs[1].default_value = 0.90
count = 0

for mat in bpy.data.materials:
    name = mat.name.lower()
    if name.startswith('rtk8 /') or name == 'architectural stone':
        gain = (1.10, 1.35, 1.58) if 'roof' not in name else (1.08, 1.15, 1.28)
    elif 'tree' in name:
        gain = (1.17, 1.26, 0.99)
    elif name.startswith(('battle cliff', 'didao mountain')):
        gain = (0.75, 0.84, 0.96)
    elif name.startswith(('guandu battlefield terrain','pass slopes')):
        gain = (0.94, 0.97, 0.88)
    else:
        continue

    nt = mat.node_tree
    if not nt:
        continue
    for shader in list(nt.nodes):
        if shader.type != 'BSDF_PRINCIPLED':
            continue
        base = shader.inputs['Base Color']
        tint = nt.nodes.new('ShaderNodeVectorMath')
        tint.operation = 'MULTIPLY'
        tint.label = 'Travel daylight · linear RGB'
        tint.location = (shader.location.x-205, shader.location.y+210)
        tint.inputs[1].default_value = gain

        if base.is_linked:
            nt.links.new(base.links[0].from_socket, tint.inputs[0])
        else:
            tint.inputs[0].default_value = base.default_value[:3]

        nt.links.new(tint.outputs[0], base)
        count += 1

assert count and all(i.packed_file for i in bpy.data.images if i.source == 'FILE')
print('graded', count, flush=True)
bpy.ops.wm.save_as_mainfile(filepath=str(dest),compress=True)
