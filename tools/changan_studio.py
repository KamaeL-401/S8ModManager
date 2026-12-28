"""장안 수리청의 목공과 석축을 제작하고 게임용 삼각면과 편집 원본을 함께 저장한다."""
import math
import sys
from pathlib import Path

import bpy
import bmesh
import numpy as np
from mathutils import Matrix, Vector

tmp,out=map(Path,sys.argv[-2:])
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
material=bpy.data.materials.new('장안 목재와 기와')
material.use_nodes=True
nodes=material.node_tree.nodes
tex=nodes.new('ShaderNodeTexImage')
tex.image=bpy.data.images.load(str(tmp/'surface.png'))
tex.image.pack()
shader=nodes.get('Principled BSDF')
shader.inputs['Roughness'].default_value=.83
material.node_tree.links.new(tex.outputs[0],shader.inputs[0])


def model(name,v,i):
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(v[:,[0,2,1]]*[1,-1,1],[],i.reshape(-1,3).tolist())
    mesh.update()
    uv=mesh.uv_layers.new()
    for loop in mesh.loops:
        u,t=v[loop.vertex_index,6:8]
        uv.data[loop.index].uv=(u,1-t)
    mesh.materials.append(material)
    obj=bpy.data.objects.new(name,mesh)
    scene.collection.objects.link(obj)
    return obj


with np.load(tmp/'in.npz') as source:
    model('본청과 문루 및 수문',source['v'],source['i'])
    wheel=model('수차',source['w'],source['k'])
wheel.location=(-13,-4,6)
wheel.data.transform(Matrix.Translation(-wheel.location))
wheel.driver_add('rotation_euler',1).driver.expression='(frame-1)*2*pi/480'
scene.frame_end=480

oak,red,gold,stone,green=4,8,7,19,11
parts={}


def beam(group,tile,x,y,z,w,h,d,angle=0):
    key=(group,tile)
    if key not in parts:
        parts[key]=bmesh.new()
    transform=Matrix.Translation((x,-z,y)) @ Matrix.Rotation(angle,4,'Y') @ Matrix.Diagonal((w,d,h,1))
    bmesh.ops.create_cube(parts[key],size=1,matrix=transform)


# 수로와 주택 사이 필지 모양을 따라 두 갈래를 각각 문설주까지 연결한다.
posts=set()
for path in [
        [(-21,.85),(-21,-22),(39,-22),(39,-2),(26,-2),(26,22),(40,22),(40,38),(38.5,38)],
        [(-21,7.15),(-21,18),(-7,18),(-7,38),(21.5,38)]]:
    for (x,z),(a,b) in zip(path,path[1:]):
        length=abs(a-x)+abs(b-z)
        count=math.ceil(length/4.5)
        along=x!=a
        for j in range(count):
            t=(j+.5)/count
            px,pz=x+(a-x)*t,z+(b-z)*t
            for y,h,d,tile in [(.43,.92,.72,stone),(.93,.18,.84,oak),(1.26,.2,.29,red),(2.3,.25,.42,oak)]:
                w=length/count
                beam('외담',tile,px,y,pz,w if along else d,h,d if along else w)
            for k in (-.31,-.155,0,.155,.31):
                beam('살창',oak,px+(a-x)*k/count,1.7,pz+(b-z)*k/count,.13,1.2,.13)
            posts.add((x+(a-x)*j/count,z+(b-z)*j/count))
    posts.add(path[-1])
for x,z in posts:
    for y,w,h,tile in [(1.25,.58,2.62,stone),(2.59,.8,.2,oak),(2.8,.61,.23,stone),(2.97,.36,.14,stone)]:
        beam('담장 석주',tile,x,y,z,w,h,w)

# 문루와 본청의 공포, 단청 띠와 처마 아래 받침.
for x,z,w,d,h in [(1,-12,30,12,10.5),(29,-12,13,11,7.5),(1,-12,22,9,21),(30,34,17,8,7.6),(16,21,12,7,5.8)]:
    for side in (-1,1):
        front=z+side*d/2
        for dy,width,tile in [(-.86,.34,green),(-1.1,.11,gold),(-1.36,.38,red)]:
            beam('도리',tile,x,h+dy,front+side*.36,w+.4,width,.29)
        for j in range(5):
            if z==34 and j==2:
                continue
            a=x+w*(j/4-.5)
            for s in (-1,1):
                beam('공포',oak,a+s*.58,h-1.26,front+.13*side,1.86,.23,.51,-s*.58)
            for k in range(3):
                beam('공포',red if k!=1 else green,a,h-1.25+k*.43,front+side*(.31+.26*k),
                     .58+.54*k,.37,.8+.34*k)
            beam('공포',gold,a,h-1.27,front+side*.74,.35,.35,.13,math.pi/4)
        for j in range(round(w/1.15)+1):
            a=x+w*(j/round(w/1.15)-.5)
            beam('서까래',oak,a,h-.31,front+.95*side,.15,.19,1.98)
# 문루 양쪽 세로 살과 황동 문정
for x in (23.64,36.36):
    for j in range(-2,3):
        beam('대문',red,x+.78*j,3.67,34.84,.74,6.67,.12)
        for y in (2,4,6):
            beam('대문',gold,x+.78*j,y,35,.17,.17,.2,math.pi/4)

first=0
vertices=[]
indices=[]
for (group,tile),bm in parts.items():
    if group=='담장 석주':
        bmesh.ops.bevel(bm,geom=list(bm.edges),offset=.048,segments=1,affect='EDGES')
    bm.normal_update()
    origin=len(vertices)
    for face in bm.faces:
        n=face.normal
        axis=Vector((0,0,1)) if abs(n.z)<.95 else Vector((0,1,0))
        tangent=axis.cross(n).normalized()
        bitangent=n.cross(tangent)
        uv0,size={stone:((648,776),112),oak:((520,264),112),gold:((904,392),112)}.get(
            tile,((tile%4*256+8,tile//4*256+8),240))
        start=len(vertices)-origin
        points=[v.co for v in face.verts]
        uv=np.array([(p.dot(tangent),p.dot(bitangent)) for p in points])
        uv=(uv0+size*(uv-uv.min(0))/np.maximum(np.ptp(uv,axis=0),1))/1024
        for p,(u,v) in zip(points,uv):
            vertices.append((p.x,p.z,-p.y,n.x,n.z,-n.y,u,v,tangent.x,tangent.z,-tangent.y,1))
        for j in range(2,len(points)):
            indices.extend((origin+start,origin+start+j-1,origin+start+j))
    bm.free()
    model(group,np.asarray(vertices[origin:]),np.asarray(indices[first:])-origin)
    first=len(indices)
np.savez(tmp/'out.npz',v=np.asarray(vertices,'<f4'),i=np.asarray(indices,'<u4'))

bpy.ops.mesh.primitive_plane_add(size=400,location=(0,0,-.08))
ground=bpy.context.object
ground.name='미리보기 바닥'
sand=bpy.data.materials.new('다진 흙')
sand.diffuse_color=(.48,.37,.235,1)
ground.data.materials.append(sand)
scene.world=bpy.data.worlds.new('하늘')
scene.world.color=(.64,.72,.85)
bpy.ops.object.light_add(type='SUN',location=(-35,-60,65))
sun=bpy.context.object
sun.rotation_euler=(-sun.location).to_track_quat('-Z','Y').to_euler()
sun.data.energy=3.5
sun.data.angle=.16
bpy.ops.object.camera_add(location=(54,-111,60))
cam=bpy.context.object
scene.camera=cam
cam.rotation_euler=(Vector((7,-8,7))-cam.location).to_track_quat('-Z','Y').to_euler()
cam.data.type='ORTHO'
cam.data.ortho_scale=94
scene.render.engine='CYCLES'
scene.cycles.samples=5
scene.cycles.max_bounces=3
scene.render.resolution_x=1240
scene.render.resolution_y=880
scene.render.resolution_percentage=100
scene.render.filepath=str(out/'수리청.png')
for area in bpy.context.screen.areas:
    if area.type=='VIEW_3D':
        area.spaces.active.region_3d.view_perspective='CAMERA'
        area.spaces.active.shading.color_type='TEXTURE'
        area.spaces.active.overlay.show_overlays=False
bpy.ops.wm.save_as_mainfile(filepath=str(out/'관중수리청.blend'))
bpy.ops.render.render(write_still=True)
