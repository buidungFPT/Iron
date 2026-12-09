import bpy, math, os, shutil, zipfile, bmesh
from mathutils import Vector
O=os.path.dirname(os.path.abspath(__file__)); T=os.path.join(O,'textures');os.makedirs(T,exist_ok=True)
bpy.context.preferences.filepaths.save_version=0
if os.path.exists(O+'/preview.png') and not os.path.exists(O+'/old_preview.png'): shutil.copy2(O+'/preview.png',O+'/old_preview.png')
with zipfile.ZipFile('/home/hiepcao/Downloads/3D game game/gun-leonel/source/model.zip') as z:z.extractall(O+'/source')
bpy.ops.wm.read_factory_settings(use_empty=True)
parts=[]; mats=[]
def mat(n,c,metal=0,rough=.5,em=None):
 m=bpy.data.materials.new(n);m.use_nodes=True;ns=m.node_tree.nodes;ls=m.node_tree.links;p=ns.get('Principled BSDF');p.inputs['Base Color'].default_value=(*c,1);p.inputs['Metallic'].default_value=metal;p.inputs['Roughness'].default_value=rough
 noise=ns.new('ShaderNodeTexNoise');noise.inputs['Scale'].default_value=180
 ramp=ns.new('ShaderNodeValToRGB');ramp.color_ramp.elements[0].color=(*(v*.65 for v in c),1);ramp.color_ramp.elements[1].color=(*c,1);ls.new(noise.outputs['Fac'],ramp.inputs[0]);ls.new(ramp.outputs[0],p.inputs['Base Color'])
 if em:p.inputs['Emission Color'].default_value=(*em,1);p.inputs['Emission Strength'].default_value=3
 mats.append(m);return m
h=mat('Paint',(.010,.020,.033),.65,.52);cu=mat('Copper',(.55,.22,.065),1,.29);steel=mat('Steel',(.32,.39,.43),1,.3);cer=mat('Ceramic',(.8,.75,.60),0,.27);cyan=mat('Cyan',(.003,.60,1),.5,.33);glow=mat('Arc',(.195,.147,1),.2,.3,(.195,.147,1));black=mat('Rubber',(.009,.012,.014),0,.6);yellow=mat('Warning',(.95,.55,.018),.2,.5)
def finish(o,m,w=.004):
 o.data.materials.clear();o.data.materials.append(m);bpy.context.view_layer.objects.active=o
 if w:
  mod=o.modifiers.new('Machined bevel','BEVEL');mod.width=w;mod.segments=2;mod.limit_method='ANGLE';mod.angle_limit=math.radians(30);bpy.ops.object.modifier_apply(modifier=mod.name)
 for p in o.data.polygons:p.use_smooth=True
 o.data.set_sharp_from_angle(angle=math.radians(30));mod=o.modifiers.new('Weighted Normal','WEIGHTED_NORMAL');mod.keep_sharp=True;bpy.ops.object.modifier_apply(modifier=mod.name);parts.append(o);return o
def box(n,p,s,m,w=.004):
 bpy.ops.mesh.primitive_cube_add(size=1,location=p);o=bpy.context.object;o.name=n;o.scale=s;bpy.ops.object.transform_apply(location=False,rotation=False,scale=True);return finish(o,m,w)
def cyl(n,p,r,d,m,v=32):
 bpy.ops.mesh.primitive_cylinder_add(vertices=v,radius=r,depth=d,location=p,rotation=(0,math.pi/2,0));o=bpy.context.object;o.name=n;return finish(o,m,.003)
def tube(n,ps,r,m):
 c=bpy.data.curves.new(n,'CURVE');c.dimensions='3D';c.resolution_u=8;c.bevel_depth=r;c.bevel_resolution=1;s=c.splines.new('POLY');s.points.add(len(ps)-1)
 for b,p in zip(s.points,ps):b.co=(*p,1)
 o=bpy.data.objects.new(n,c);bpy.context.collection.objects.link(o);bpy.ops.object.select_all(action='DESELECT');o.select_set(True);bpy.context.view_layer.objects.active=o;bpy.ops.object.convert(target='MESH');return finish(o,m,0)
# Mandatory donor receiver, remove stock/handgrip in donor coordinates.
bpy.ops.wm.collada_import(filepath=O+'/source/model/model.dae');donor=bpy.data.objects.get('Cube')
for o in list(bpy.context.scene.objects):
 if o!=donor:bpy.data.objects.remove(o,do_unlink=True)
bm=bmesh.new();bm.from_mesh(donor.data);bmesh.ops.delete(bm,geom=[v for v in bm.verts if v.co.y < -1.30 or v.co.z < -.38],context='VERTS');bm.to_mesh(donor.data);bm.free()
coords=[v.co.copy() for v in donor.data.vertices];mn=[min(v[i] for v in coords) for i in range(3)];mx=[max(v[i] for v in coords) for i in range(3)]
donor.matrix_world.identity()
for v in donor.data.vertices:
 a=v.co.copy();v.co=(.22+(a.y-mn[1])/(mx[1]-mn[1])*.86,(a.x-(mn[0]+mx[0])/2)/(mx[0]-mn[0])*.22,(a.z-(mn[2]+mx[2])/2)/(mx[2]-mn[2])*.25)
finish(donor,h,.004)
# Donor albedo/AO contribute to finish; curvature exposes metal at edges.
p=h.node_tree.nodes.get('Principled BSDF');ns=h.node_tree.nodes;ls=h.node_tree.links
tex=ns.new('ShaderNodeTexImage');tex.image=bpy.data.images.load(O+'/source/model/textures/Material_001_albedo.jpg');mix=ns.new('ShaderNodeMixRGB');mix.blend_type='MULTIPLY';mix.inputs[0].default_value=.3;ls.new(p.inputs['Base Color'].links[0].from_socket,mix.inputs[1]);ls.new(tex.outputs[0],mix.inputs[2]);ls.new(mix.outputs[0],p.inputs['Base Color'])
# Curvature wear and AO grime, modulated with second mandatory donor texture family.
tex2=ns.new('ShaderNodeTexImage');tex2.image=bpy.data.images.load(O+'/source/model/textures/Material_002_albedo.jpg')
layer=ns.new('ShaderNodeMixRGB');layer.blend_type='MULTIPLY';layer.inputs[0].default_value=.16;ls.new(mix.outputs[0],layer.inputs[1]);ls.new(tex2.outputs[0],layer.inputs[2])
geo=ns.new('ShaderNodeNewGeometry');wear=ns.new('ShaderNodeValToRGB');wear.color_ramp.elements[0].position=.53;wear.color_ramp.elements[1].position=.65;ls.new(geo.outputs['Pointiness'],wear.inputs[0])
w=ns.new('ShaderNodeMixRGB');ls.new(wear.outputs[0],w.inputs[0]);ls.new(layer.outputs[0],w.inputs[1]);w.inputs[2].default_value=(.26,.30,.34,1)
ao=ns.new('ShaderNodeAmbientOcclusion');ao.inputs['Distance'].default_value=.045;grime=ns.new('ShaderNodeMixRGB');grime.blend_type='MULTIPLY';grime.inputs[0].default_value=.35;ls.new(w.outputs[0],grime.inputs[1]);ls.new(ao.outputs['Color'],grime.inputs[2]);ls.new(grime.outputs[0],p.inputs['Base Color'])
# Structural rear socket and tapered armor receiver
box('Mech backplate',(.035,0,0),(.07,.30,.34),steel);box('Clamp',(.13,0,0),(.20,.26,.28),h)
for y in [-.115,.115]:
 for z in [-.125,.125]:cyl('Recess bolt',(.075,y,z),.014,.012,black,12);cyl('Bolt head',(.085,y,z),.008,.012,steel,12)
box('Upper armor',(.65,0,.105),(.82,.24,.12),h,.010);box('Lower spine',(.66,0,-.105),(.9,.18,.09),h,.008)
for i in range(7):box('Vent recess',(.40+i*.065,-.123,.09),(.035,.006,.036),black,.003)
box('Cyan rail',(.65,-.129,.132),(.65,.009,.012),cyan)
cyl('Coil core',(1.13,0,0),.092,.33,black)
for x in [.98,1.10,1.22,1.34]:cyl('Porcelain disc',(x,0,0),.126,.020,cer)
ps=[]
for i in range(361):
 a=i/360*math.tau*9;ps.append((.98+.35*i/360,.107*math.cos(a),.107*math.sin(a)))
tube('Real copper winding',ps,.008,cu)
cyl('Arc chamber',(1.155,0,0),.098,.35,glow)
for y,offset in [(-.153,0),(.153,.055)]:
 cyl('Capacitor',(.70+offset,y,0),.047,.54,h)
 for x in [.43+offset,.97+offset]:cyl('Metal end cap',(x,y,0),.052,.035,steel)
 for i in range(9):box('Gauge tick',(.52+i*.032+offset,y-.046,.018),(.012,.006,.014 if i%3 else .03),cyan,.003)
 for i in range(4):box('Hazard stripe',(.48+i*.025+offset,y,-.046),(.012,.065,.006),yellow,.003)
# Three distinct curved converging electrodes with tips in front plane
for k in range(3):
 a=math.tau*k/3;ps=[]
 for i in range(25):
  t=i/24;r=.125*(1-t)+.023*t+.025*math.sin(math.pi*t);ps.append((1.30+.29*t,r*math.cos(a),r*math.sin(a)))
 tube('Curved electrode',ps,.015,steel);cyl('Ion tip',(1.594,.023*math.cos(a),.023*math.sin(a)),.017,.022,glow,16)
tube('Energy feed',[(.14+i*.035,-.12-.045*math.sin(i/15*math.pi),-.12-.04*math.sin(i/15*math.pi)) for i in range(16)],.015,black)
for x in [.22,.63]:cyl('Cable coupling',(x,-.125,-.12),.022,.035,cu,16)
# Actual machined bolt bores cut into rear plate.
plate=next(o for o in parts if o.name=='Mech backplate')
for yy in [-.112,.112]:
 for zz in [-.13,.13]:
  bpy.ops.mesh.primitive_cylinder_add(vertices=16,radius=.009,depth=.12,location=(.03,yy,zz),rotation=(0,math.pi/2,0));cut=bpy.context.object;bpy.context.view_layer.objects.active=plate;mod=plate.modifiers.new('Bored mounting hole','BOOLEAN');mod.operation='DIFFERENCE';mod.object=cut;bpy.ops.object.modifier_apply(modifier=mod.name);bpy.data.objects.remove(cut,do_unlink=True)
# Join clean mesh, budget geometry and UV atlas.
bpy.ops.object.select_all(action='DESELECT')
for o in parts:o.select_set(True)
bpy.context.view_layer.objects.active=donor;bpy.ops.object.join();mesh=donor;mesh.name='SM_W_StormReed';bpy.context.scene.cursor.location=(0,0,0);bpy.ops.object.origin_set(type='ORIGIN_CURSOR')
tri=sum(len(p.vertices)-2 for p in mesh.data.polygons)
if tri>19500:
 d=mesh.modifiers.new('Triangle budget','DECIMATE');d.ratio=19000/tri;bpy.ops.object.modifier_apply(modifier=d.name)
bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');bpy.ops.mesh.normals_make_consistent(inside=False);bpy.ops.uv.smart_project(angle_limit=1.15,island_margin=.004);bpy.ops.object.mode_set(mode='OBJECT')
sc=bpy.context.scene;sc.render.engine='CYCLES';sc.cycles.samples=16;sc.cycles.bake_type='EMIT';sc.render.bake.margin=8
# Bake shader channels by routing them into emission, retaining original maps/material variations.
original=list(mesh.data.materials); saved={}
for m in original:
 p=m.node_tree.nodes.get('Principled BSDF');saved[m.name]=[(inp.name,inp.default_value[:] if hasattr(inp.default_value,'__len__') else inp.default_value,inp.links[0].from_socket if inp.is_linked else None) for inp in [p.inputs['Base Color'],p.inputs['Roughness'],p.inputs['Metallic'],p.inputs['Emission Color']]]
images={}
for channel in ['BaseColor','ORM','Emissive','Normal']:
 im=bpy.data.images.new('T_W_StormReed_'+channel,width=2048,height=2048);im.colorspace_settings.name='sRGB' if channel=='BaseColor' else 'Non-Color';images[channel]=im
 for m in original:
  ns=m.node_tree.nodes;ls=m.node_tree.links;p=ns.get('Principled BSDF');out=ns.get('Material Output');target=ns.new('ShaderNodeTexImage');target.image=im;ns.active=target
  if channel=='Normal':ls.new(p.outputs[0],out.inputs['Surface']);continue
  e=ns.new('ShaderNodeEmission');ls.new(e.outputs[0],out.inputs['Surface'])
  if channel=='ORM':
   comb=ns.new('ShaderNodeCombineColor');comb.inputs[0].default_value=1;ao=ns.new('ShaderNodeAmbientOcclusion');ao.inputs['Distance'].default_value=.05;ls.new(ao.outputs['AO'],comb.inputs[0]);comb.inputs[1].default_value=p.inputs['Roughness'].default_value;comb.inputs[2].default_value=p.inputs['Metallic'].default_value;ls.new(comb.outputs[0],e.inputs[0])
  else:
   inp=p.inputs['Base Color' if channel=='BaseColor' else 'Emission Color'];e.inputs[0].default_value=inp.default_value
   if channel=='Emissive' and p.inputs['Emission Strength'].default_value==0:e.inputs[0].default_value=(0,0,0,1)
   if inp.is_linked:ls.new(inp.links[0].from_socket,e.inputs[0])
 bpy.ops.object.bake(type='NORMAL' if channel=='Normal' else 'EMIT');im.filepath_raw=T+'/T_W_StormReed_'+channel+'.png';im.file_format='PNG';im.save()
# One final material, four atlas textures connected.
final=bpy.data.materials.new('M_W_StormReed_Hull');final.use_nodes=True;ns=final.node_tree.nodes;ls=final.node_tree.links;p=ns.get('Principled BSDF')
for ch,im in images.items():
 n=ns.new('ShaderNodeTexImage');n.image=im
 if ch=='BaseColor':ls.new(n.outputs[0],p.inputs['Base Color'])
 elif ch=='Emissive':ls.new(n.outputs[0],p.inputs['Emission Color']);p.inputs['Emission Strength'].default_value=3
 elif ch=='Normal':b=ns.new('ShaderNodeNormalMap');ls.new(n.outputs[0],b.inputs['Color']);ls.new(b.outputs[0],p.inputs['Normal'])
 else:
  s=ns.new('ShaderNodeSeparateColor');ls.new(n.outputs[0],s.inputs[0]);ls.new(s.outputs[1],p.inputs['Roughness']);ls.new(s.outputs[2],p.inputs['Metallic'])
mesh.data.materials.clear();mesh.data.materials.append(final)
for face in mesh.data.polygons:face.material_index=0
bpy.ops.object.empty_add(location=(1.605,0,0));sock=bpy.context.object;sock.name='SOCKET_Muzzle';sock.parent=mesh
bpy.ops.object.select_all(action='DESELECT');mesh.select_set(True);sock.select_set(True);bpy.context.view_layer.objects.active=mesh
bpy.ops.export_scene.fbx(filepath=O+'/SM_W_StormReed.fbx',use_selection=True,object_types={'MESH','EMPTY'},apply_unit_scale=True,global_scale=1.0,axis_forward='X',axis_up='Z',add_leaf_bones=False,mesh_smooth_type='FACE',path_mode='COPY',embed_textures=False)
def aim(o):o.rotation_euler=(Vector((.80,0,0))-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.camera_add();cam=bpy.context.object;sc.camera=cam;cam.data.type='ORTHO';cam.data.ortho_scale=1.92
for loc,power,size in [((1,-2,3),150,3),((1,2,1),100,2),((-.5,0,2),200,2)]:
 bpy.ops.object.light_add(type='AREA',location=loc);l=bpy.context.object;l.data.energy=power;l.data.shape='DISK';l.data.size=size;aim(l)
sc.world=bpy.data.worlds.new('Graphite gradient');sc.world.use_nodes=True;ns=sc.world.node_tree.nodes;ls=sc.world.node_tree.links;noise=ns.new('ShaderNodeTexNoise');noise.inputs['Scale'].default_value=.7;ramp=ns.new('ShaderNodeValToRGB');ramp.color_ramp.elements[0].color=(.009,.012,.018,1);ramp.color_ramp.elements[1].color=(.065,.075,.09,1);ls.new(noise.outputs['Fac'],ramp.inputs[0]);ls.new(ramp.outputs[0],ns.get('Background').inputs['Color'])
sc.cycles.samples=64;sc.cycles.use_denoising=True;sc.render.resolution_x=1600;sc.render.resolution_y=1000;sc.render.resolution_percentage=100
for name,loc in [('preview',(2.7,-2.7,1.7)),('preview_side',(.8,-3,.45)),('preview_back',(-1.9,-2.3,2))]:
 cam.location=loc;aim(cam);sc.render.filepath=O+'/'+name+'.png';bpy.ops.render.render(write_still=True)
old=bpy.data.images.load(O+'/old_preview.png',check_existing=False);new=bpy.data.images.load(O+'/preview.png',check_existing=False)
old.scale(800,1000);new.scale(800,1000)
import numpy as np
canvas=np.concatenate((np.array(old.pixels[:]).reshape(1000,800,4),np.array(new.pixels[:]).reshape(1000,800,4)),axis=1)
comp=bpy.data.images.new('Comparison',width=1600,height=1000);comp.pixels.foreach_set(canvas.astype(np.float32).ravel());comp.filepath_raw=O+'/preview_compare.png';comp.file_format='PNG';comp.save()
bpy.ops.wm.save_as_mainfile(filepath=O+'/W_StormReed.blend')
print('BUILD COMPLETE',flush=True)
import os; os._exit(0)
