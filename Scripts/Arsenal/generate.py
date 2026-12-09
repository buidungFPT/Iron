"""Original procedural hard-surface arsenal. Blender background; no external assets."""
import bpy, math, json
from pathlib import Path
from mathutils import Vector
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Scripts/Arsenal/Generated'; OUT.mkdir(exist_ok=True)
DOC=ROOT/'docs/work/original-arsenal'
NAMES='Cannon Laser Scatter Rotary Autocannon Rail Sniper Pulse Plasma Arc Chain Flame Cryo Acid Rockets Guided Mortar Flak Sonic EMP Suppressor Snare Shieldbreaker Siphon Harpoon Thermal Gravity Shrapnel Disruptor Accelerator'.split()
bpy.ops.wm.read_factory_settings(use_empty=True)
hull=bpy.data.materials.new('Hull'); hull.diffuse_color=(.065,.105,.14,1)
accent=bpy.data.materials.new('Accent'); accent.diffuse_color=(.04,.8,1,1)
parts=[]
def box(x,y,z,l,w,h,a=False):
 bpy.ops.mesh.primitive_cube_add(size=1,location=(x,y,z)); o=bpy.context.object;o.dimensions=(l,w,h);finish(o,a)
def cyl(x,y,z,l,r,a=False,axis='X',n=12):
 bpy.ops.mesh.primitive_cylinder_add(vertices=n,radius=r,depth=l,location=(x,y,z),rotation=(0,math.pi/2,0) if axis=='X' else (0,0,0));finish(bpy.context.object,a)
def ring(x,y,z,r,t,a=True):
 bpy.ops.mesh.primitive_torus_add(major_radius=r,minor_radius=t,major_segments=16,minor_segments=6,location=(x,y,z),rotation=(0,math.pi/2,0));finish(bpy.context.object,a)
def finish(o,a):
 bpy.ops.object.transform_apply(location=False,rotation=False,scale=True);o.data.materials.append(accent if a else hull);parts.append(o)
def barrel(y=0,z=8,start=65,end=148,r=6):
 cyl((start+end)/2,y,z,end-start,r);cyl(end-1,y,z,3,r*1.35);cyl(end+.6,y,z,1,r*.7,True)
def model(f,over,mount):
 global parts
 parts=[];box(30,0,4,55,28,23);cyl(12,0,-12,12,12,False,'Z');box(30,0,19,24,19,5,True)
 if f==0: barrel(r=12);box(78,0,8,25,32,30)
 elif f==1:
  box(93,0,8,110,18,18);ring(143,0,8,13,3);box(92,0,20,72,8,4,True)
 elif f==2:
  for y in [-15,0,15]:barrel(y,8,55,130,7)
  box(70,0,5,25,56,29)
 elif f==3:
  for i in range(6):barrel(math.cos(i*math.tau/6)*13,8+math.sin(i*math.tau/6)*13,56,150,4)
  ring(110,0,8,19,3,False)
 elif f==4:
  for y in [-12,12]:barrel(y,8,50,145,6)
  box(48,25,1,33,23,27)
 elif f==5:
  for y in [-13,13]:box(98,y,9,105,8,14);box(99,y,19,90,4,3,True)
 elif f==6:
  barrel(0,9,50,162,5);cyl(53,0,29,42,5);box(30,-22,4,35,12,17)
 elif f==7:
  barrel(r=8)
  for x in [60,80,100,120]:ring(x,0,8,14,3)
 elif f==8:
  cyl(93,0,8,94,18);ring(143,0,8,20,4)
  for y in [-23,23]:box(90,y,8,65,5,20)
 elif f==9:
  for y in [-20,20]:box(93,y,8,90,6,10);cyl(140,y,8,12,6,True)
 elif f==10:
  for i in range(3):cyl(82+i*23,0,9,17,18,True)
  barrel(0,9,116,150,5)
 elif f==11:
  barrel(r=11);cyl(45,24,5,45,13);barrel(0,-6,90,154,3)
 elif f==12:
  barrel(r=9)
  for x in [65,80,95,110]:box(x,0,8,4,40,40,True)
 elif f==13:
  for y in [-20,20]:cyl(57,y,8,58,12,True)
  barrel(0,8,70,149,7)
 elif f==14:
  box(88,0,12,95,65,47)
  for y in [-22,0,22]:
   for z in [-1,23]:cyl(138,y,z,4,8,True)
 elif f==15:
  for y in [-22,22]:box(90,y,13,95,24,30);cyl(140,y,13,5,8,True)
  box(40,0,40,26,36,6)
 elif f==16:
  for y in [-14,14]:barrel(y,23,35,110,12)
  box(65,0,-2,85,52,12)
 elif f==17:
  for y,z in [(-14,0),(14,0),(-14,24),(14,24)]:barrel(y,z,56,125,7)
 elif f==18:
  for x,r in [(65,12),(85,20),(105,29),(130,38)]:ring(x,0,8,r,4)
  barrel(0,8,55,130,4)
 elif f==19:
  cyl(95,0,8,15,42,False);ring(104,0,8,33,4);cyl(110,0,8,20,10,True)
 elif f==20:
  box(85,0,8,95,46,20)
  for y in [-17,0,17]:box(140,y,8,16,8,6,True)
 elif f==21:
  for y in [-24,24]:barrel(y,8,60,140,5)
  ring(90,0,8,30,3);box(110,0,8,25,10,10,True)
 elif f==22:
  for y in [-25,25]:box(95,y,8,104,8,28)
  box(95,0,8,75,14,14,True);box(144,0,8,7,62,10)
 elif f==23:
  for y in [-17,17]:ring(100,y,8,18,5);barrel(y,8,50,145,5)
 elif f==24:
  barrel(0,8,45,150,4)
  for y in [-20,20]:box(104,y,8,70,6,7);box(135,y/2,8,8,26,7,True)
 elif f==25:
  barrel(r=13)
  for i in range(8):
   a=i*math.tau/8;box(87,math.cos(a)*20,8+math.sin(a)*20,65,6,6,True)
 elif f==26:
  for x,r in [(65,20),(95,30),(125,23)]:ring(x,0,8,r,5)
  cyl(95,0,8,50,6,True)
 elif f==27:
  box(92,0,8,90,58,36)
  for y in [-21,-7,7,21]:barrel(y,8,110,142,4)
 elif f==28:
  for y,z in [(-22,8),(22,8),(0,32)]:box(99,y,z,95,7,8,True)
  ring(95,0,8,30,3,False)
 elif f==29:
  barrel(r=5)
  for x in [65,92,119,146]:ring(x,0,8,17,3);box(x,0,-10,9,40,5)
 if over:
  for y in [-1,1]:box(48,y*28,9,38,9,34);box(46,y*34,9,22,4,24,True)
  box(68,0,37,35,10,14,True)
 if mount>=2:
  for y in [-1,1]:box(26,y*22,-7,36,7,13)
 if mount>=3:box(10,0,-23,30,46,9)
 bpy.ops.object.select_all(action='DESELECT')
 for o in parts:o.select_set(True)
 bpy.context.view_layer.objects.active=parts[0];bpy.ops.object.join();o=bpy.context.object
 bpy.context.scene.cursor.location=(0,0,0);bpy.ops.object.origin_set(type='ORIGIN_CURSOR')
 s=[.7,1,1.3,1.5,1.85][mount];o.scale=(s,s,s);bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
 return o
rows=[]
for idx in range(300):
 bpy.ops.object.select_all(action='SELECT');bpy.ops.object.delete(use_global=False)
 f=idx%30;m=(idx%150)//30;over=idx>=150;o=model(f,over,m);o.name=f'SM_W{idx:03}'
 bpy.ops.export_scene.fbx(filepath=str(OUT/(o.name+'.fbx')),use_selection=True,object_types={'MESH'},apply_unit_scale=True,global_scale=.01,axis_forward='X',axis_up='Z',add_leaf_bones=False)
 rows.append(dict(id=idx,family=NAMES[f],mount=m,overdrive=over,vertices=len(o.data.vertices),polygons=len(o.data.polygons),muzzle_x=max(v.co.x for v in o.data.vertices)))
(OUT/'geometry.json').write_text(json.dumps(rows,indent=2))
# 30 families, gallery seen from above/front. Full size source remains reproducible.
bpy.ops.object.select_all(action='SELECT');bpy.ops.object.delete(use_global=False)
for f in range(30):
 o=model(f,False,1);o.location=((f%6)*225,(f//6)*185,0)
 bpy.ops.object.text_add(location=((f%6)*225-10,(f//6)*185-63,0));t=bpy.context.object;t.data.body=f'{f:02} {NAMES[f]}';t.data.size=13;t.data.materials.append(accent)
bpy.ops.object.light_add(type='AREA',location=(550,350,1000));bpy.context.object.data.energy=65000;bpy.context.object.data.shape='DISK';bpy.context.object.data.size=1400
bpy.ops.object.camera_add(location=(950,-950,1550));cam=bpy.context.object;cam.rotation_euler=(Vector((600,350,0))-cam.location).to_track_quat('-Z','Y').to_euler();cam.data.clip_end=10000;cam.data.type='ORTHO';cam.data.ortho_scale=1550
scene=bpy.context.scene;scene.camera=cam;scene.render.engine='BLENDER_WORKBENCH';scene.display.shading.light='STUDIO';scene.display.shading.color_type='MATERIAL';scene.display.shading.show_shadows=True;scene.display.shading.show_cavity=True;scene.world=bpy.data.worlds.new('Gallery');scene.world.color=(.045,.045,.045);scene.render.resolution_x=2200;scene.render.resolution_y=1600;scene.render.resolution_percentage=100;scene.render.filepath=str(DOC/'models-contact-sheet.png');bpy.ops.wm.save_as_mainfile(filepath=str(OUT/'arsenal-gallery.blend'));bpy.ops.render.render(write_still=True)
print('ARSENAL_GEOMETRY_OK',len(rows))
