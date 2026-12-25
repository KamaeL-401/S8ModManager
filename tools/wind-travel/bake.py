"""Bake the fixed isometric view and world positions from Wind65-Travel.blend."""
import bpy, math, os
from mathutils import Vector

s = bpy.context.scene
s.render.engine = 'CYCLES'
prefs = bpy.context.preferences.addons['cycles'].preferences
prefs.compute_device_type = 'CUDA'
prefs.refresh_devices()
for d in prefs.devices:
    d.use = d.type == 'CUDA'
s.cycles.device = 'GPU'
s.cycles.samples = 5
s.cycles.use_denoising = False
s.render.resolution_x = 12288
s.render.resolution_y = 8192
s.render.resolution_percentage = 100
s.camera.data.type = 'ORTHO'
s.camera.data.ortho_scale = 252
s.camera.data.clip_end = 400
s.camera.location = (214, 295-120, 160)
s.camera.rotation_euler = (math.atan2(3,4),0,0)
layer = bpy.context.view_layer
layer.use_pass_position = True
layer.use_pass_object_index = True

for ob in bpy.data.objects:
    if ob.type=='MESH':
        ob.pass_index = 1 if ob.data.name.startswith('Full campaign height') else 2

s.render.image_settings.media_type='MULTI_LAYER_IMAGE'
s.render.image_settings.color_depth='32'
s.render.image_settings.exr_codec='NONE'
s.render.filepath=os.path.abspath('out/wind-travel/southwest.exr')
bpy.ops.render.render(write_still=True)
s.render.image_settings.media_type='IMAGE'
s.render.image_settings.file_format='PNG'
s.render.image_settings.color_depth='8'
bpy.data.images['Render Result'].save_render(os.path.abspath('out/wind-travel/southwest.png'),scene=s)
