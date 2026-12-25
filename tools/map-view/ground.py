"""Render only ground materials to a separate texture. Never save the scene."""
import bpy,os,re,sys

s=bpy.context.scene
water_mask_only = '--water-mask' in sys.argv

# The battle terrain PS reads its albedo array through a BC7_UNORM_SRGB view.
# These PNGs contain the original encoded BC7 colors. The authoring scene tags
# them as data, which would encode them a second time on output.
for image in bpy.data.images:
 if re.fullmatch(r'(?:land\d+|st_btl\d+-\d+)\.png', bpy.path.basename(image.filepath)):
  image.colorspace_settings.name='sRGB'

# Evaluate the authored node graphs as albedo. Lighting is applied once at runtime.
mask_sources=[]
for mat in bpy.data.materials:
 if not mat.node_tree: continue
 tree=mat.node_tree
 surface=next((n for n in tree.nodes if n.type=='BSDF_PRINCIPLED'),None)
 output=next((n for n in tree.nodes if n.type=='OUTPUT_MATERIAL' and n.is_active_output),None)
 if not surface or not output: continue
 base=surface.inputs['Base Color']
 emission=tree.nodes.new('ShaderNodeEmission')
 source=None

 if mat.name.startswith(('Inland water','Wu river','campaign_navigable_')) and base.is_linked:
  node=base.links[0].from_node
  if node.type=='MIX_RGB' and node.inputs['Fac'].is_linked:
   source=node.inputs['Fac'].links[0].from_socket

 mask_sources.append((tree,emission.inputs[0],source))
 if base.is_linked: tree.links.new(base.links[0].from_socket,emission.inputs[0])
 else: emission.inputs[0].default_value=base.default_value
 tree.links.new(emission.outputs[0],output.inputs['Surface'])

s.view_settings.view_transform='Raw' if water_mask_only else 'Standard'
s.view_settings.look='None'
s.view_settings.exposure=0
s.view_settings.gamma=1
s.render.film_transparent=True
s.camera.data.type='ORTHO'
s.camera.data.ortho_scale=600
s.camera.data.clip_end=600
s.camera.location=(300,270,200)
s.camera.rotation_euler=(0,0,0)
s.render.resolution_x=s.render.resolution_y=8192
s.render.resolution_percentage=100
s.render.engine='CYCLES'
p=bpy.context.preferences.addons['cycles'].preferences
p.compute_device_type='CUDA'
p.refresh_devices()
for d in p.devices:d.use=d.type=='CUDA'
s.cycles.device='GPU'
s.cycles.samples=3
s.cycles.use_denoising=False
s.render.image_settings.file_format='PNG'
s.render.image_settings.color_depth='8'

for name in (('water-roads',) if water_mask_only else ('ground','water-slopes','water-roads')):
 if name=='water-roads':
  s.view_settings.view_transform='Raw'
  for tree,socket,source in mask_sources:
   for link in list(socket.links): tree.links.remove(link)
   socket.default_value=(0,0,0,1)
   if source: tree.links.new(source,socket)

 for obj in s.objects:
  if obj.type in ('CAMERA','LIGHT'): continue
  mats=[slot.material.name for slot in obj.material_slots if slot.material]
  matches=any(m.startswith(('Pass slopes /','Inland water','Wu river','campaign_navigable_')) for m in mats)
  obj.hide_render=not (obj.name in bpy.data.collections['Campaign ground'].objects if name=='ground' else matches)

 s.render.filepath=os.path.abspath('out/wind-travel/'+name+'-albedo.png')
 bpy.ops.render.render(write_still=True)
