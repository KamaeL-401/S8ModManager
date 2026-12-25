"""Build the local Blender studies, with no dependency on the active travel scene."""
import json
import math
import random
from pathlib import Path

import bpy
from mathutils import Vector

OUT = Path(__file__).resolve().parents[2] / 'out/next-landmarks'
parts = json.loads((OUT / 'parts.json').read_text(encoding='utf8'))
bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene
scene.render.engine = 'CYCLES'
scene.cycles.samples = 5
scene.cycles.use_denoising = True
scene.cycles.max_bounces = 3
scene.cycles.transparent_max_bounces = 2
scene.render.image_settings.file_format = 'PNG'
scene.render.film_transparent = True
scene.render.resolution_percentage = 100
scene.world = bpy.data.worlds.new('Overcast skylight')
scene.world.use_nodes = True
scene.world.node_tree.nodes['Background'].inputs[0].default_value = (.62, .72, .84, 1)
scene.world.node_tree.nodes['Background'].inputs[1].default_value = 1.1
scene.view_settings.view_transform = 'AgX'
scene.view_settings.look = 'AgX - Medium High Contrast'
scene.view_settings.exposure = .04
studio = bpy.data.collections.new('Studio')
scene.collection.children.link(studio)
sun = bpy.data.lights.new('Sun', 'SUN')
sun.energy = 3.7
sun.angle = .18
sun.color = (1, .88, .72)
light = bpy.data.objects.new('Sun', sun)
light.rotation_euler = Vector((.45, .5, -1)).to_track_quat('-Z', 'Y').to_euler()
studio.objects.link(light)
cam = bpy.data.cameras.new('Orthographic')
cam.type = 'ORTHO'
camera = bpy.data.objects.new('Camera', cam)
studio.objects.link(camera)
scene.camera = camera
mats = {}
meshes = {}
collection = studio
origin = Vector((0, 0, 0))


def material(name):
    if name in mats:
        return mats[name]
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    tree = mat.node_tree
    shader = tree.nodes.get('Principled BSDF')
    shader.inputs['Roughness'].default_value = .83
    tex, _, color = name.partition('|')

    if tex.endswith('.png'):
        node = tree.nodes.new('ShaderNodeTexImage')
        node.image = bpy.data.images.load(str(OUT / tex), check_existing=True)
        if color:
            tint = tree.nodes.new('ShaderNodeMixRGB')
            tint.blend_type = 'MULTIPLY'
            tint.inputs[0].default_value = 1
            tint.inputs[2].default_value = (*palette[color], 1)
            tree.links.new(node.outputs[0], tint.inputs[1])
            tree.links.new(tint.outputs[0], shader.inputs['Base Color'])
        else:
            tree.links.new(node.outputs[0], shader.inputs['Base Color'])
    elif name in ('pine','jade','grass','earth','saffron','brick'):
        noise = tree.nodes.new('ShaderNodeTexNoise')
        noise.inputs['Scale'].default_value = 7.0 if name in ('pine','jade','saffron') else 22.0
        noise.inputs['Detail'].default_value = 3.0
        ramp = tree.nodes.new('ShaderNodeValToRGB')

        for stop, factor, position in zip(ramp.color_ramp.elements, (.46, 1.23), (.26, .77)):
            stop.position = position
            stop.color = (*(v*factor for v in palette[name]), 1)

        tree.links.new(noise.outputs['Fac'], ramp.inputs[0])
        tree.links.new(ramp.outputs['Color'], shader.inputs['Base Color'])
    else:
        shader.inputs['Base Color'].default_value = (*palette[name], 1)

    mats[name] = mat
    return mat


def obj(name, mesh, x, y, z, angle=0):
    ob = bpy.data.objects.new(name, mesh)
    ob.location = origin + Vector((x, y, z))
    ob.rotation_euler.z = math.radians(angle)
    collection.objects.link(ob)

    return ob


def model(name, x, y, z, w, d, h, angle=0, tint=None, shape=None):
    repeat = round(w / h) if shape == 'terrace' else 1
    key = name, tint, shape, repeat
    if key not in meshes:
        source = parts[name]
        points, faces, texcoords, materials, slots = [], [], [], [], []
        for slot, group in enumerate(source['parts']):
            for face in group['faces']:
                faces.append([len(points) + i for i in face])
                for i in face:
                    u,v = group['uv'][i]
                    texcoords.append((u*repeat,v) if slot == 0 else (u,v))

                slots.append(slot)

            file = group['file']
            if 'roof' in file:
                file += '|' + (tint or 'slate')
            materials.append(material(file))
            points.extend(group['xyz'])

        # The working origin is the centre of the footprint at the lowest vertex.
        lo = [min(c) for c in zip(*points)]
        hi = [max(c) for c in zip(*points)]
        normalized = []

        for point in points:
            a, b, t = [(point[i] - lo[i]) / (hi[i] - lo[i]) for i in range(3)]
            a, b = a - .5, b - .5
            if shape == 'eaves':
                t += .11 * (4*a*b)**2 * (1-t)
            if shape == 'terrace':
                a, b = a*(1-.1*t), b*(1-.1*t)

            if shape == 'rock':
                a += .07 * math.sin(t*5)
                b -= .1*t

            normalized.append((a, b, t))

        mesh = bpy.data.meshes.new(name)
        mesh.from_pydata(normalized, [], faces)
        mesh.update()
        mesh.uv_layers.new().data.foreach_set('uv', [x for uv in texcoords for x in uv])
        for mat in materials:
            mesh.materials.append(mat)
        mesh.polygons.foreach_set('material_index', slots)
        mesh['source'] = source['key']
        meshes[key] = mesh

    ob = obj(name, meshes[key], x, y, z, angle)
    ob.scale = (w, d, h)
    return ob


def view(target, direction, width, name, res):
    scene.render.resolution_x, scene.render.resolution_y = res
    camera.location = Vector(target) + Vector(direction).normalized()*40
    camera.rotation_euler = (-Vector(direction)).to_track_quat('-Z', 'Y').to_euler()
    cam.ortho_scale = width
    scene.render.filepath = str(OUT / (name + '.png'))
    bpy.ops.render.render(write_still=True)


palette = {
    'slate': (.12, .32, .39), 'blue': (.12, .36, .57), 'copper': (.61, .34, .16),
    'tile': (.11, .17, .18), 'cedar': (.33, .053, .021), 'lacquer': (.12,.038,.018),
    'cream': (.76,.62,.4), 'gold': (.96,.53,.12), 'brick': (.51,.37,.24),
    'basalt': (.24,.23,.18), 'grass': (.17,.22,.073), 'earth': (.39,.285,.158),
    'pine': (.027,.102,.047), 'jade': (.069,.185,.094), 'saffron': (.58,.19,.035),
    'water': (.038,.248,.253), 'linen': (.81,.74,.53), 'scarlet': (.83,.08,.018),
}
rng = random.Random(361)


def block(x,y,z,w,d,h,color,angle=0,top=1,n=4):
    # Truncated bases, square posts, octagonal tiers, spires and raised trim.
    key = color,top,n
    if key not in meshes:
        points = []
        faces = []
        for level,scale in enumerate((1,top)):
            for i in range(n):
                theta = (2*i+1)*math.pi/n
                r = .5*scale/math.cos(math.pi/n)
                points.append((r*math.cos(theta),r*math.sin(theta),level))

        faces += [list(reversed(range(n))),list(range(n,n*2))]
        for i in range(n):
            j = (i+1)%n
            faces.append((i,j,j+n,i+n))

        mesh = bpy.data.meshes.new(color)
        mesh.from_pydata(points,[],faces)
        mesh.materials.append(material(color))
        mesh.update()
        meshes[key] = mesh

    ob = obj(color,meshes[key],x,y,z,angle)
    ob.scale = (w,d,h)
    return ob


def oak(x,y,z,h,autumn=False):
    block(x,y,z,.13*h,.13*h,.82*h,'lacquer',top=.54,n=6)
    for i in range(4):
        a = i*2.39
        r = (.27 if i < 3 else .32)*rng.uniform(.87,1.12)
        dx,dy = (.18*math.cos(a),.18*math.sin(a)) if i < 3 else (0,0)

        if i < 3:
            branch = block(x,y,z+.29*h,.065*h,.065*h,.35*h,'lacquer',top=.7)
            branch.rotation_euler = Vector((dx,dy,.27)).to_track_quat('Z','Y').to_euler()

        color = 'saffron' if autumn else ('pine' if i%2 else 'jade')
        z0 = z+(.48+i*.08)*h
        x0,y0=x+dx*h,y+dy*h
        block(x0,y0,z0,r*h,r*h,.16*h,color,angle=i*35,top=1.47,n=7)
        block(x0,y0,z0+.16*h,r*1.47*h,r*1.47*h,.205*h,color,angle=i*35,top=.19,n=7)

        if i < 3:
            shade = 'saffron' if autumn else ('jade' if i%2 else 'pine')
            block(x0+dx*.42*h,y0+dy*.42*h,z0+.03*h,.30*h,.23*h,.24*h,
                  shade,angle=i*35+11,top=.23,n=7)


def garden(z,positions,autumn=False):
    for i,(x,y,h) in enumerate(positions):
        oak(x,y,z,h,autumn and i%3==0)
        for sign in (-1,1):
            model('stone_forest_pillar_1',x+sign*.22,y-.12,z-.02,
                  .48,.36,rng.uniform(.24,.51),rng.randrange(360),shape='rock')


def yard(w,d):
    block(0,0,0,w,d,.23,'basalt',top=.963)
    block(0,0,.23,w*.963,d*.963,.092,'grass',top=.978)
    for i in range(33):
        x=rng.uniform(-.419,.419)*w
        y=rng.uniform(-.39,.39)*d
        if i%2:
            x=(-1 if i%4==1 else 1)*w*.446
        else:
            y=(-1 if i%4==0 else 1)*d*.442

        if abs(x)<1.9:
            continue
        block(x,y,.317,.21,.13,rng.uniform(.067,.16),'grass',angle=i*11,top=.24,n=5)

    return .322


def terrace(x,y,z,w,d,h):
    model('platform_tiered_1',x,y,z,w,d,h,shape='terrace')
    block(x,y,z+h-.03,w*.948,d*.948,.055,'brick')
    return z+h+.025


def hall(x,y,z,w,d,h,roof='slate'):
    block(x,y,z,w,d,.1,'basalt')
    block(x,y,z+.095,.78*w,.68*d,.7*h,'cream')
    for side in (-1,1):
        for i in (-.42,-.135,.135,.42):
            block(x+i*w,y+side*.369*d,z+.08,.053*w,.053*w,h*.76,'cedar',n=8)
            block(x+i*w,y+side*.369*d,z+.09,.068*w,.068*w,.089*h,'brick',n=8)

        block(x,y+side*.345*d,z+.13,.19*w,.045*d,.54*h,'lacquer')
        block(x,y+side*.37*d,z+.13,.009*w,.013*d,.54*h,'cedar')
        for k in (-1,1):
            block(x+.022*k*w,y+side*.38*d,z+.33*h,.014*w,.016*d,.036*h,'gold')
            block(x+.323*k*w,y+side*.472*d,z+.565*h,.052*w,.052*w,.125*h,'scarlet',n=8)
            block(x+.323*k*w,y+side*.472*d,z+.685*h,.044*w,.044*w,.137*h,'gold',n=8)

        for i in (-1,1):
            block(x+i*.26*w,y+side*.345*d,z+h*.26,.174*w,.045*d,.31*h,'lacquer')
            for j in range(-2,3):
                block(x+i*.26*w+j*.035*w,y+side*.378*d,z+.26*h,.008*w,.025*d,.31*h,'gold')

        block(x+side*.4*w,y,z+.11,.032*w,.22*d,h*.51,'cedar')

    block(x,y,z+.70*h,1.03*w,.92*d,.14*h,'lacquer')
    block(x,y,z+.77*h,1.04*w,.93*d,.027*h,'gold')
    model('palaceroof_1_level3',x,y,z+.80*h,w*1.24,d*1.27,.52*h,tint=roof,shape='eaves')
    for k in (-1,1):
        block(x+k*w*.323,y-.472*d,z+.55*h,.041*w,.041*w,.027*h,'gold',n=8)


def pagoda(x,y,z,w,levels):
    block(x,y,z,w*.92,w*.92,w*.16,'basalt',top=.85,n=8)
    z += w*.16
    for i in range(levels):
        r=w*(1-i*.09)
        block(x,y,z,.57*r,.57*r,.42*r,'cedar',n=8)
        for j in range(8):
            a=math.pi*j/4
            block(x+.287*r*math.cos(a),y+.287*r*math.sin(a),z+.02*r,.082*r,.17*r,.22*r,'lacquer',angle=j*45)

        block(x,y,z+.23*r,.73*r,.73*r,.044*r,'gold',n=8)
        model('roof_temple_1_level3',x,y,z+.25*r,r,r,.232*r,tint='blue',shape='eaves')
        z += .422*r

    block(x,y,z-.05*w,.46*w,.46*w,.21*w,'tile',top=.12,n=8)
    block(x,y,z+.15*w,.059*w,.059*w,.28*w,'gold',top=.22,n=8)
    for j in range(3):
        size=(.16-j*.026)*w
        block(x,y,z+(.17+.056*j)*w,size,size,.036*w,'gold',top=.71,n=8)


def rail(x,y,z,length,count,rot=False):
    for i in range(count):
        shift=(i+.5)*length/count-length/2
        model('fence_1_level2',x+(0 if rot else shift),y+(shift if rot else 0),
              z,length/count,.11,.36,90 if rot else 0)

    block(x+(0 if rot else length/2),y+(length/2 if rot else 0),z,.102,.102,.36,'cream')


def standard(x,y,z):
    block(x,y,z,.055,.055,1.64,'lacquer',n=6)
    block(x,y,z+1.54,.13,.13,.20,'gold',top=.09,n=6)
    block(x+.20,y,z+.80,.39,.035,.70,'scarlet')
    for h in (.86,1.40):
        block(x+.20,y,z+h,.4,.04,.046,'gold')


def baima():
    z=yard(7.6,6.4)
    block(0,0,z,5.42,5.87,.018,'earth')
    block(0,-1.29,z+.018,1.1,3.16,.014,'cream')
    q=terrace(0,1.60,z+.018,4.40,2.23,.34)
    hall(0,1.6,q,3.36,1.88,1.62,'slate')
    model('stairs_1',0,.23,z+.023,1.36,.727,.38)

    for side in (-1,1):
        x = side*2.16
        pagoda(x,-.74,z+.018,1.52,4)
        model('statue_1',side*1.14,-2.38,z+.018,.37,.73,.88,-side*16)
        rail(side*1.93,-2.77,z+.018,1.17,2)

    model('prop_archway_2',0,-2.34,z+.03,2.00,.69,1.52)
    garden(z,[(-3.09,1.42,1.83),(-3.1,2.24,1.48),(3.07,2.26,1.73),(3.10,.81,1.21),
              (3.02,-2.1,.84),(-3.1,-1.95,1.19)])


def ganlu():
    z=yard(7.3,6.6)
    block(0,-1.67,z,6.52,2.07,.032,'water')
    model('canal_dujiangyan_main',-1.4,-1.68,z+.006,1.60,3.05,.131,90)
    q=terrace(0,1.04,z,5.76,3.44,.6)
    hall(-.86,1.36,q,2.92,1.95,1.60,'copper')
    pagoda(1.7,1.5,q,1.63,5)
    rail(-1.68,-.52,q,1.70,3)
    rail(1.68,-.52,q,1.70,3)
    model('bridge_decorative_1',0,-1.59,z-.01,2.81,1.15,.74,90)
    model('stairs_1',0,-.82,z+.04,1.31,.824,.60)
    model('shrine_4',1.38,-.175,q,.84,.33,.82)

    for i in range(9):
        x=rng.uniform(.93,2.80)
        y=rng.uniform(-2.53,-1.04)
        size=rng.uniform(.12,.26)
        block(x,y,z+.032,size,size,.012,'jade',angle=i*37,n=7)
        if i%3==0:
            block(x,y,z+.044,.078,.078,.06,'linen',top=1.37,n=6)

    model('shrine_3',-1.9,-.162,q,.31,.33,.81)
    garden(z,[(-3.02,-2.09,1.59),(2.94,-1.78,1.30),(-3.07,1.43,2.08),(3.03,1.35,1.82)],True)


def congtai():
    z=yard(7.6,6.2)
    q=terrace(0,.42,z,5.95,4.13,.88)
    model('stairs_1',0,-2.04,z,1.74,1.37,.92)
    r=terrace(0,.87,q,3.28,2.74,.71)
    model('stairs_1',0,-.92,q,1.12,1.04,.75)
    hall(0,.87,r,2.46,1.74,1.44,'blue')

    for side in (-1,1):
        x=side*2.17
        model('great_wall_tower_1',x,.31,q,1.14,1.14,1.02,shape='terrace')
        for offset in (-.31,.31):
            for width in (-.31,.31):
                block(x+offset,.31+width,q+.87,.09,.09,.85,'cedar')

        model('roof_tower_level3',x,.31,q+1.64,1.52,1.52,.69,tint='blue',shape='eaves')
        rail(x,-1.37,q,1.26,2)
        standard(side*1.33-.2,-1.24,q)
        model('statue_3',side*1.23,-2.306,z,.44,.80,.81)

    garden(z,[(-3.1,1.65,1.73),(3.1,1.9,1.49),(-2.88,-2.08,.87),(2.92,-2.03,.97)],True)


def langya():
    z=yard(7.68,6.3)
    q=terrace(0,.18,z,5.62,4.15,.64)
    model('stairs_1',0,-2.22,z,1.74,1.20,.68)
    r=terrace(0,.64,q,4.33,2.72,.50)
    model('stairs_1',0,-1.05,q,1.21,.92,.54)
    model('great_wall_broken_tower_1',-.52,.78,r,1.69,1.84,1.25,shape='terrace')
    model('great_wall_broken_straight',1.30,1.22,r,1.30,.71,.68,11)
    for i in range(3):
        block(-.52,.78,r+1.15+.085*i,1.35-i*.136,1.35-i*.136,.1,'brick')
    block(-.52,.78,r+1.41,.54,.34,1.16,'basalt',top=.94)
    block(-.52,.78,r+2.56,.582,.39,.163,'brick',top=.74)

    for j in range(5):
        for i in range(3):
            block(-.52+.088*(i-1),.605,r+1.60+j*.143,.025,.032,rng.uniform(.038,.104),'gold')

    model('shrine_2',1.184,.21,r,.97,.42,1.50)
    for side in (-1,1):
        model('statue_2',side*1.56,-1.31,q,.38,.4,.97,side*-19)
        model('stone_forest_pillar_1',side*2.93,-.69,z-.04,1.39,.96,1.28,side*30,shape='rock')

    garden(z,[(-3.1,1.54,1.56),(3.05,1.73,1.94),(2.85,-2.11,.86),(-2.82,-2.08,1.14)],True)


entries = [('baima','백마사',18,baima),('ganlu','감로사',45,ganlu),
           ('congtai','한단 총대',5,congtai),('langya','낭야대',56,langya)]
sites=[]
for index,(key,title,city,build) in enumerate(entries):
    collection = bpy.data.collections.new(title)
    scene.collection.children.link(collection)
    origin = Vector(((index%2-.5)*12, (.5-index//2)*11,0))
    build()
    collection.instance_offset = origin
    collection['site'] = key
    collection['guide_city'] = city
    collection.asset_mark()
    sources = sorted({ob.data['source'] for ob in collection.objects if 'source' in ob.data})
    sites.append(dict(key=key,title=title,guide_city=city,
                      triangles=sum(len(ob.data.loop_triangles) for ob in collection.objects),
                      meshes=len(collection.objects), sources=sources))
    print(title,len(collection.objects),sites[-1]['triangles'])

bpy.context.preferences.filepaths.save_version=0
bpy.ops.file.pack_all()
camera.location=(4,-29,28)
camera.rotation_euler=(-camera.location).to_track_quat('-Z','Y').to_euler()
cam.ortho_scale=25
scene.render.resolution_x=1600
scene.render.resolution_y=1440
scene.render.filepath='//landmarks.png'
bpy.ops.wm.save_as_mainfile(filepath=str(OUT / 'Landmarks.blend'),compress=True)
(OUT/'sites.json').write_text(json.dumps(sites,ensure_ascii=False,indent=2),encoding='utf8')

for key,title,city,build in entries:
    collection = bpy.data.collections[title]
    for c in scene.collection.children:
        c.hide_render = c != studio and c != collection
    view(collection.instance_offset+Vector((0,0,1.31)),(.45,-1,.80),10.15,key,(960,760))
