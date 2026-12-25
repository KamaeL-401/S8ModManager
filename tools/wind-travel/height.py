"""Read terrain underneath the existing road mask. Never save the Blender scene."""
import bpy,numpy as np
from pathlib import Path

base=Path('out/wind-travel')
data=np.load(base/'road-points.npz')
xyz,cost=data['xyz'],data['cost']
ground=list(bpy.data.collections['Campaign ground'].objects)

for r,c in zip(*np.nonzero(cost)):
 x,y,_=xyz[r,c]
 z=max((p.z for o in ground for ok,p,_,_ in [o.ray_cast((x,y,100),(0,0,-1))] if ok),default=-100)
 if z==-100 or abs(.8*(y-295)+.6*z)>83.7:cost[r,c]=0
 else:xyz[r,c,2]=z

np.savez(base/'roads.npz',xyz=xyz,cost=cost,gates=data['gates'])
