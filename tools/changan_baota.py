import bpy,numpy as np
from pathlib import Path
import sys
source,out=map(Path,sys.argv[-2:])
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.wm.obj_import(filepath=str(source/'BaotaS.obj'),use_split_groups=True)
obj=bpy.data.objects['BaotaHLL_Mesh']
bpy.context.view_layer.objects.active=obj
close_up='--close-up' in sys.argv
if close_up:
    import bmesh
    bm=bmesh.new()
    bm.from_mesh(obj.data)
    before=len(bm.verts)
    bmesh.ops.remove_doubles(bm,verts=list(bm.verts),dist=.00015)
    bmesh.ops.dissolve_degenerate(bm,edges=list(bm.edges),dist=.00005)
    print('겹친 꼭짓점 정리',before,len(bm.verts))
    bm.to_mesh(obj.data)
    bm.free()
mod=obj.modifiers.new("팔각탑",'DECIMATE')
mod.ratio=.42 if close_up else .055
bpy.ops.object.modifier_apply(modifier=mod.name)
mesh=obj.data
if close_up:
    mesh.set_sharp_from_angle(angle=np.deg2rad(42))
    for face in mesh.polygons:
        face.use_smooth=True
    mesh.update()
mesh.calc_loop_triangles()
mesh.calc_tangents()
tri=np.empty((len(mesh.loop_triangles),3),'i')
mesh.loop_triangles.foreach_get("loops",tri.ravel())
v=np.empty((len(mesh.loops),12),'f')
for i,loop in enumerate(mesh.loops):
    u,t=mesh.uv_layers.active.data[i].uv
    v[i]=(*mesh.vertices[loop.vertex_index].co,*loop.normal,(4+504*u)/1024,(508-504*t)/1024,*loop.tangent,1)
verts,indices=np.unique(v[tri.ravel()],axis=0,return_inverse=True)
print(len(verts),len(tri))
np.savez(out/'baota.npz',v=verts,i=indices.ravel())
