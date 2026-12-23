"""Blender 4.3. Local source assets in DUST_ART. Coordinates in metres."""
import bpy as b, os, math, random, sys
from mathutils import Vector
from math import sin,cos,pi
from pathlib import Path
art=Path(os.environ['DUST_ART'])
out=Path(__file__).resolve().parents[1]/'Content/Loft'
b.ops.wm.read_factory_settings(use_empty=True)
random.seed(90)
scene=b.context.scene
def mat(name,color,r=.62,metal=0,tex=None,emit=0):
 m=b.data.materials.new(name);m.use_nodes=True
 p=m.node_tree.nodes.get('Principled BSDF')
 rgb=tuple((i/255)**2.2 for i in bytes.fromhex(color))+(1,)
 p.inputs['Base Color'].default_value=rgb
 p.inputs['Roughness'].default_value=r
 p.inputs['Metallic'].default_value=metal
 if tex:
  im=m.node_tree.nodes.new('ShaderNodeTexImage');im.image=b.data.images.load(str(art/(tex+'.jpg')),check_existing=True)
  m.node_tree.links.new(im.outputs[0],p.inputs[0])
 if emit:
  p.inputs['Emission Color'].default_value=rgb;p.inputs['Emission Strength'].default_value=emit
 return m
walnut=mat('Walnut','433126',.4);oak=mat('Oak','ffffff',.44,0,'wooden_floor_02')
plaster=mat('Limewash','ffffff',.8,0,'plastered_wall_02')
iron=mat('Iron','272726',.36,.56);brass=mat('Antique brass','b48a51',.34,.66)
linen=mat('Linen','e1d6c4');olive=mat('Olive','465047');clay=mat('Clay','934323');wool=mat('Wool','886c5c')
light=mat('Opal','ffce88',emit=3);sky=mat('Dawn','ffebcf',emit=2.8)
def finish(p,d,m,bevel=0):
 o=b.context.object;o.location=p;o.dimensions=d
 b.ops.object.transform_apply(location=False,rotation=False,scale=True)
 o.data.materials.append(m)
 if bevel:
  mod=o.modifiers.new('Hem','BEVEL');mod.width=bevel;mod.segments=3;mod.harden_normals=True
  b.ops.object.modifier_apply(modifier=mod.name)
 return o
def box(p,d,m,r=0):
 b.ops.mesh.primitive_cube_add();return finish(p,d,m,r)
def orb(p,d,m):
 b.ops.mesh.primitive_uv_sphere_add(segments=18,ring_count=10);b.ops.object.shade_smooth();return finish(p,d,m)
def cyl(p,d,m):
 b.ops.mesh.primitive_cylinder_add(vertices=24);return finish(p,d,m)
def tiled(p,d,m,scale):
 o=box(p,d,m)
 for f in o.data.polygons:
  a=sorted(range(3),key=lambda i:abs(f.normal[i]))[:2]
  for i in f.loop_indices:
   v=o.data.vertices[o.data.loops[i].vertex_index].co;o.data.uv_layers.active.data[i].uv=[v[k]/scale for k in a]
def model(n,x,y,z,sz=1,rot=0):
 b.ops.import_scene.gltf(filepath=str(art/(n+'.gltf')))
 for o in b.context.selected_objects:
  from mathutils import Matrix
  if o.type=="MESH" and len(o.data.polygons)>3500:
   b.context.view_layer.objects.active=o
   mod=o.modifiers.new("Mobile","DECIMATE");mod.ratio=3500/len(o.data.polygons)
   b.ops.object.modifier_apply(modifier=mod.name)
  o.matrix_world=Matrix.Translation((x,y,z))@Matrix.Rotation(rot,4,'Z')@Matrix.Scale(sz,4)@o.matrix_world
  if o.type=='MESH':o['decor']='Room_'+n+'_'+str(int(100*x))+'_'+str(int(100*y))
def merge(name,decor=None):
 obs=[o for o in scene.objects if o.type=='MESH' and o.get('done') is None and o.get('decor')==decor]
 b.ops.object.select_all(action='DESELECT')
 for o in obs:o.select_set(True)
 b.context.view_layer.objects.active=obs[0]
 if len(obs)>1:b.ops.object.join()
 o=b.context.object;b.ops.object.transform_apply(location=True,rotation=True,scale=True)
 o.name=name;o['done']=1
 return o
tiled((0,0,-.05),(16,12,.1),oak,2.35)
for x,y,w,h in [(-8,0,.14,12),(8,0,.14,12),(0,-6,16,.14),(1.9,4.55,.16,2.9),(1.9,-2.6,.16,6.8),(6.1,0,3.8,.18)]:
 tiled((x,y,1.7),(w,h,3.4),plaster,2.2);box((x,y,.065),(w+.04,h+.04,.13),walnut,.008)
box((0,0,3.48),(16,12,.16),linen)
# Panoramic 3-D cylindrical backdrop with an inward-facing surface.
view=mat('Roof','ffffff',tex='view')
p=view.node_tree.nodes.get('Principled BSDF')
view.node_tree.links.new(p.inputs[0].links[0].from_socket,p.inputs['Emission Color'])
p.inputs['Emission Strength'].default_value=1.55
verts=[];fs=[]
for i in range(65):
 a=(i/64-.5)*pi
 for z in [-9,13]:verts.append((22*sin(a),22*cos(a),z))
 if i:fs.append((i*2-2,i*2,i*2+1,i*2-1))
mesh=b.data.meshes.new('Horizon');mesh.from_pydata(verts,[],fs);mesh.materials.append(view)
uv=mesh.uv_layers.new()
for l in mesh.loops:
 i=l.vertex_index;uv.data[l.index].uv=(.15+i//2/128,.37+.30*(i%2))
ob=b.data.objects.new('Backdrop',mesh);scene.collection.objects.link(ob);ob['decor']='Room_Horizon'
for i in range(-8,9):box((i,6,1.7),(.042,.13,3.4),iron)
for z in [.16,2.66,3.36]:box((0,6,z),(16,.13,.075),iron)
for x in [-7.92,-6.4,-.6,1.36,7.7]:
 verts=[];faces=[]
 for j in range(10):
  for k in range(65):
   verts.append((x+.011*k+.002*j*sin(k),5.73+.074*cos(k*.55+j*.032),.045+.37*j+.018*sin(k*.55)))
   a=len(verts)-1
   if j*k:faces.append((a-66,a-65,a,a-1))
 mesh=b.data.meshes.new('Pleats');mesh.from_pydata(verts,[],faces);mesh.materials.append(linen)
 for f in mesh.polygons:f.use_smooth=True
 ob=b.data.objects.new('Sheer',mesh);scene.collection.objects.link(ob)
model('sofa_02',-3.6,4.25,.01,1.66)
model('throw_pillows_01',-4.4,4.07,.73,1.1)
model('modern_coffee_table_01',-3.6,1.9,.028,1.38,pi/2)
model('modern_wooden_cabinet',-7.55,.65,0,1.1,pi/2)
for x,y in [(-7,5),(.85,5),(7.2,-5),(-7,-4)]:model('potted_plant_02',x,y,0,1.55)
for x,y,w,d in [(-3.4,2.1,5.4,4.4),(5,-3.5,5,4)]:
 box((x,y,.011),(w,d,.019),wool,.009)
 for i in range(4):
  for side in [-1,1]:
   h=.07+i*.034
   box((x,y+side*(d/2-h),.022),(w-2*h,.014,.002),linen)
   box((x+side*(w/2-h),y,.022),(.014,d-2*h,.002),linen)
for i,m in enumerate([iron,linen,clay]):box((-3.94,1.87,.59+i*.042),(.36,.26,.041),m,.005).rotation_euler.z=i*.17
for x,y,z in [(-3.29,2,.57),(4.32,2.65,1.04),(5.64,5.42,.97)]:
 cyl((x,y,z+.059),(.104,.104,.115),linen);cyl((x,y,z+.117),(.096,.096,.002),walnut)
 b.ops.mesh.primitive_torus_add(major_radius=.032,minor_radius=.007,major_segments=20,minor_segments=8,location=(x+.054,y,z+.062),rotation=(pi/2,0,0));b.context.object.data.materials.append(linen)
for x,y,z in [(-6.4,3.77,1.76),(7.45,-1,1.36)]:
 cyl((x,y,.04),(.42,.42,.08),iron);cyl((x,y,z/2),(.033,.033,z),brass)
 b.ops.mesh.primitive_cone_add(vertices=48,radius1=.33,radius2=.221,depth=.39,location=(x,y,z));b.context.object.data.materials.append(light)
for x,y,w,z in [(5,5.41,6,.94),(5,2.65,3,1.01)]:
 box((x,y,z/2),(w-.04,1,z),walnut,.014);box((x,y,z),(w,1.12,.069),linen,.018)
 for i in range(int(w*2)):
  X=x-w/2+.25+i*.5
  for j in range(3):
   Z=.22+j*.278;box((X,y-.51,Z),(.489,.04,.268),olive,.008);box((X,y-.55,Z+.06),(.21,.033,.015),brass,.006)
for x in [4,5,6]:model('hanging_industrial_lamp',x,2.65,3.4,.82)
box((5,5.35,.98),(.85,.45,.023),iron,.019)
for x in [4.68,5.32]:cyl((x,5.53,1.16),(.036,.036,.36),brass)
cyl((5,5.53,1.34),(.034,.034,.68),brass).rotation_euler.y=pi/2
box((5.7,-1.92,.25),(2.6,3.4,.48),walnut,.048)
box((5.7,-.29,.77),(2.69,.14,1.51),olive,.06)
box((5.7,-1.92,.58),(2.56,3.36,.31),linen,.13)
for x in [5.12,6.28]:box((x,-.85,.844),(1.09,.7,.24),linen,.116).rotation_euler.x=.18
o=box((5.7,-2.5,.8),(2.66,2.33,.24),olive,.117)
b.ops.object.mode_set(mode='EDIT');b.ops.mesh.select_all(action='SELECT');b.ops.mesh.subdivide(number_cuts=2);b.ops.object.mode_set(mode='OBJECT')
for v in o.data.vertices:
 x,y,z=v.co;v.co.z+=.021*cos(x*19+y*3)*sin(y*4)+.009*sin(x*42+y*3)
for f in o.data.polygons:f.use_smooth=True
for x,y in [(-3.7,-5.89),(5.7,-.112)]:
 box((x,y,2.12),(1.87,.067,1.34),walnut,.018);box((x,y+.04,2.12),(1.79,.02,1.26),linen)
 for i,m in enumerate([clay,olive,iron]):orb((x-.43+.43*i,y+.064,2.14+.09*sin(i*4)),(.52,.024,.84),m).rotation_euler.y=i*.34
for decor in sorted(set(o['decor'] for o in scene.objects if o.get('decor'))):merge(decor,decor)
merge('Loft')
exec((Path(__file__).parent/'cast.py').read_text())
for im in b.data.images:
 if im.name=='view.jpg':im.scale(4096,2048)
 elif im.size[0]>512 and 'floor' not in im.name:im.scale(512,512)
b.ops.export_scene.gltf(filepath=str(out/'Shift.glb'),export_format='GLB',export_yup=True,export_image_format='JPEG',export_jpeg_quality=84,export_animations=False)
exec((Path(__file__).parent/'mist.py').read_text())
