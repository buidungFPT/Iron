import bpy, math, os, json
from mathutils import Vector
ROOT=os.path.dirname(os.path.abspath(__file__))
bpy.ops.object.select_all(action='SELECT'); bpy.ops.object.delete(use_global=False)
parts=[]
def mat(name,color,metal,rough):
 m=bpy.data.materials.new(name); m.use_nodes=True; n=m.node_tree.nodes; l=m.node_tree.links; p=n.get('Principled BSDF'); p.inputs['Metallic'].default_value=metal
 tex=n.new('ShaderNodeTexNoise'); tex.inputs['Scale'].default_value=145; tex.inputs['Detail'].default_value=3
 ramp=n.new('ShaderNodeValToRGB'); ramp.color_ramp.elements[0].position=.2; ramp.color_ramp.elements[0].color=(*[x*.55 for x in color],1); ramp.color_ramp.elements[1].position=.82; ramp.color_ramp.elements[1].color=(*color,1); l.new(tex.outputs['Fac'],ramp.inputs[0]); l.new(ramp.outputs[0],p.inputs['Base Color'])
 mp=n.new('ShaderNodeMapRange'); mp.inputs['To Min'].default_value=rough-.05; mp.inputs['To Max'].default_value=rough+.05; l.new(tex.outputs['Fac'],mp.inputs[0]); l.new(mp.outputs[0],p.inputs['Roughness'])
 # Curvature-based exposed steel on edges, dark mottling in cavities.
 geo=n.new('ShaderNodeNewGeometry'); edge=n.new('ShaderNodeValToRGB'); edge.color_ramp.elements[0].position=.53; edge.color_ramp.elements[1].position=.59
 l.new(geo.outputs['Pointiness'],edge.inputs[0]); mix=n.new('ShaderNodeMixRGB'); fade=n.new('ShaderNodeMath'); fade.operation='MULTIPLY'; fade.inputs[1].default_value=.12; l.new(edge.outputs[0],fade.inputs[0]); l.new(fade.outputs[0],mix.inputs[0]); l.new(ramp.outputs[0],mix.inputs[1]); mix.inputs[2].default_value=(.24,.28,.30,1); l.new(mix.outputs[0],p.inputs['Base Color'])
 return m
hull=mat('Paint_source',(.035,.067,.105),.72,.53); steel=mat('Steel_source',(.22,.26,.29),1,.3); copper=mat('Copper_source',(.48,.20,.065),.85,.34); cyan=mat('Cyan_source',(.003,.6,.9),.65,.36); dark=mat('Recess_source',(.008,.013,.019),.8,.57); yellow=mat('Warning_source',(.8,.42,.025),.4,.48)
def finish(o,m,bev=.004):
 o.data.materials.clear(); o.data.materials.append(m); bpy.context.view_layer.objects.active=o
 bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
 if bev:
  b=o.modifiers.new('Machined edge 3mm','BEVEL'); b.width=bev; b.segments=2; b.limit_method='ANGLE'; b.angle_limit=math.radians(30); bpy.ops.object.modifier_apply(modifier=b.name)
 for f in o.data.polygons:f.use_smooth=True
 w=o.modifiers.new('Weighted corner normals','WEIGHTED_NORMAL'); w.keep_sharp=True; bpy.ops.object.modifier_apply(modifier=w.name)
 parts.append(o); return o
def box(name,loc,size,m,bev=.006):
 bpy.ops.mesh.primitive_cube_add(size=1,location=loc); o=bpy.context.object; o.name=name; o.scale=size; return finish(o,m,bev)
def cyl(name,loc,r,depth,m,axis='X',verts=32):
 bpy.ops.mesh.primitive_cylinder_add(vertices=verts,radius=r,depth=depth,location=loc,rotation=( (0,math.pi/2,0) if axis=='X' else (math.pi/2,0,0) if axis=='Y' else (0,0,0)))
 o=bpy.context.object;o.name=name;return finish(o,m,.003)
def ring(name,x,y,z,outer,inner,depth,m,axis='X',n=48):
 vs=[]
 for a,r in [(-depth/2,outer),(depth/2,outer),(-depth/2,inner),(depth/2,inner)]:
  for i in range(n):
   t=2*math.pi*i/n; p=(a,r*math.cos(t),r*math.sin(t));vs.append((x+p[0],y+p[1],z+p[2]) if axis=='X' else (x+p[1],y+p[0],z+p[2]))
 fs=[]
 for i in range(n):
  j=(i+1)%n
  fs.extend([(i,j,n+j,n+i),(2*n+j,2*n+i,3*n+i,3*n+j),(j,i,2*n+i,2*n+j),(n+i,n+j,3*n+j,3*n+i)])
 me=bpy.data.meshes.new(name);me.from_pydata(vs,[],fs);me.update();o=bpy.data.objects.new(name,me);bpy.context.collection.objects.link(o);return finish(o,m,.003)
# Mandatory donor: discard stock, grip, trigger and magazine; preserve upper central receiver/handguard only.
bpy.ops.wm.obj_import(filepath=ROOT+'/source/gun.obj'); donor=bpy.context.object
import bmesh
bm=bmesh.new();bm.from_mesh(donor.data)
kill=[v for v in bm.verts if not(-3.8<v.co.x<6.0 and -.35<v.co.y<1.8)]
bmesh.ops.delete(bm,geom=kill,context='VERTS');bm.to_mesh(donor.data);bm.free()
bpy.context.view_layer.objects.active=donor
before=sum(len(p.vertices)-2 for p in donor.data.polygons)
d=donor.modifiers.new('Controlled donor reduction','DECIMATE'); d.ratio=min(1,1600/max(before,1));bpy.ops.object.modifier_apply(modifier=d.name)
after=sum(len(p.vertices)-2 for p in donor.data.polygons)
coords=[v.co.copy() for v in donor.data.vertices]; mn=[min(v[i] for v in coords) for i in range(3)]; mx=[max(v[i] for v in coords) for i in range(3)]
for v in donor.data.vertices:
 v.co=Vector((.20+(v.co.x-mn[0])/(mx[0]-mn[0])*.51,(v.co.z-(mx[2]+mn[2])/2)/(mx[2]-mn[2])*.12,(v.co.y-mn[1])/(mx[1]-mn[1])*.13-.065))
s=donor.modifiers.new('Thick receiver','SOLIDIFY');s.thickness=.008;bpy.ops.object.modifier_apply(modifier=s.name);donor.name='Reworked donor receiver';finish(donor,hull,.003)
box('Mech mounting shoe',(.035,0,0),(.07,.18,.21),steel)
box('Rear drive housing',(.18,0,0),(.22,.23,.25),hull,.012)
cyl('Rear motor',(.12,0,0),.093,.15,steel)
ring('Motor rim',.079,0,0,.103,.078,.025,copper)
for i in range(12):
 t=i*math.tau/12;o=box('Fan blade',(.075,.052*math.cos(t),.052*math.sin(t)),(.015,.051,.013),dark,.003);o.rotation_euler.x=t
box('Tapered main armor',(.49,.015,.035),(.55,.22,.25),hull,.012)
# sloped upper shroud
p=box('Dorsal armor',(.50,.01,.181),(.62,.25,.045),hull,.009);p.rotation_euler.y=-.045
for y in [-.12,.14]:box('Cyan dorsal rail',(.50,y,.191),(.47,.012,.012),cyan,.003)
cyl('Rotor root',(.77,0,0),.133,.14,hull)
for i in range(6):
 t=math.tau*i/6; y=.085*math.cos(t);z=.085*math.sin(t)
 ring('Barrel hollow',1.115,y,z,.028,.018,.70,steel,n=32)
 ring('Muzzle lip',1.474,y,z,.032,.018,.026,steel,n=32)
for x in [.85,1.12,1.39]:ring('Copper barrel clamp',x,0,0,.135,.113,.045,copper)
ring('Vented muzzle shroud',1.455,0,0,.142,.117,.06,hull)
for i in range(12):
 t=math.tau*i/12; o=box('Shroud vent inset',(1.458,.138*math.cos(t),.138*math.sin(t)),(.035,.008,.015),dark,.003);o.rotation_euler.x=t
# left ammunition drum stays inside 42cm width
cyl('90 round ammunition drum',(.43,-.128,-.035),.145,.14,hull,'Y',48)
ring('Drum copper rim',.43,-.20,-.035,.142,.118,.018,copper,'Y')
cyl('Drum face',(.43,-.207,-.035),.112,.012,steel,'Y',48)
cyl('Drum hub',(.43,-.22,-.035),.044,.025,hull,'Y')
for i in range(10):
 t=math.tau*i/10;o=box('Drum rib',(.43+.128*math.cos(t),-.17,-.035+.128*math.sin(t)),(.044,.06,.012),hull,.003);o.rotation_euler.y=-t
# articulated curved feeder
for i in range(9):
 t=i/8; x=.53+.23*t; y=-.18+.10*t;z=-.11-.045*math.sin(t*math.pi)
 o=box('Curved ammunition chute',(x,y,z),(.033,.075,.053),steel,.004);o.rotation_euler.z=.38
for i in range(8):box('Cooling slit',(.25+i*.045,.128,.07),(.021,.009,.075),dark,.003)
for x in [.27,.65]:
 for y in [-.087,.095]:cyl('Armor bolt',(x,y,.214),.009,.007,steel,'Z',12)
for i in range(5):
 o=box('Warning chevron',(.32+i*.037,.006,.209),(.016,.09,.004),yellow,.003);o.rotation_euler.z=-.45
# join mesh, normalize normals and deliver one mesh
bpy.ops.object.select_all(action='DESELECT')
for o in parts:o.select_set(True)
bpy.context.view_layer.objects.active=parts[0];bpy.ops.object.join();o=bpy.context.object;o.name='SM_W_Copperstorm'
bpy.context.scene.cursor.location=(0,0,0);bpy.ops.object.origin_set(type='ORIGIN_CURSOR')
tri_before=sum(len(p.vertices)-2 for p in o.data.polygons)
if tri_before>19500:
 d=o.modifiers.new('Final budget','DECIMATE');d.ratio=19000/tri_before;bpy.ops.object.modifier_apply(modifier=d.name)
bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');bpy.ops.mesh.normals_make_consistent(inside=False);bpy.ops.uv.smart_project(island_margin=.004);bpy.ops.object.mode_set(mode='OBJECT')
scene=bpy.context.scene;scene.render.engine='CYCLES';scene.cycles.samples=8;scene.cycles.use_denoising=True
# Bake shader properties into new unique UV atlas; then connect only final texture material.
images={}
for kind in ['BaseColor','Normal','ORM']:
 im=bpy.data.images.new('T_W_Copperstorm_'+kind,2048,2048); im.filepath_raw=ROOT+'/textures/'+im.name+'.png';im.file_format='PNG';images[kind]=im
 if kind!='BaseColor':im.colorspace_settings.name='Non-Color'
mats=list(o.data.materials)
def targets(im):
 for m in mats:
  n=m.node_tree.nodes.new('ShaderNodeTexImage');n.image=im;m.node_tree.nodes.active=n
# Color emitted through unlit output preserves procedural paint.
for m in mats:
 n=m.node_tree.nodes;l=m.node_tree.links;p=n.get('Principled BSDF');out=n.get('Material Output');e=n.new('ShaderNodeEmission');l.new(p.inputs['Base Color'].links[0].from_socket,e.inputs[0]);l.new(e.outputs[0],out.inputs['Surface'])
targets(images['BaseColor']);bpy.ops.object.bake(type='EMIT',margin=12);images['BaseColor'].save()
for m in mats:
 n=m.node_tree.nodes;l=m.node_tree.links;p=n.get('Principled BSDF');l.new(p.outputs[0],n.get('Material Output').inputs['Surface'])
targets(images['Normal']);bpy.ops.object.bake(type='NORMAL',margin=12);images['Normal'].save()
# ORM: bake AO, roughness and metalness independently and pack actual channels.
ao=bpy.data.images.new('AO_temp',2048,2048);targets(ao);scene.world.color=(.15,.15,.15);bpy.ops.object.bake(type='AO',margin=12)
import numpy as np
packed=np.ones((2048*2048,4),dtype=np.float32);buf=np.empty(2048*2048*4,dtype=np.float32);ao.pixels.foreach_get(buf);packed[:,0]=buf.reshape(-1,4)[:,0]
for idx,prop in [(1,'Roughness'),(2,'Metallic')]:
 tmp=bpy.data.images.new('channel_temp'+str(idx),2048,2048)
 for m in mats:
  n=m.node_tree.nodes;l=m.node_tree.links;p=n.get('Principled BSDF');e=n.new('ShaderNodeEmission');inp=p.inputs[prop]
  if inp.is_linked:l.new(inp.links[0].from_socket,e.inputs[0])
  else:e.inputs[0].default_value=(inp.default_value,)*3+(1,)
  l.new(e.outputs[0],n.get('Material Output').inputs['Surface'])
 targets(tmp);bpy.ops.object.bake(type='EMIT',margin=12);tmp.pixels.foreach_get(buf);packed[:,idx]=buf.reshape(-1,4)[:,0]
images['ORM'].pixels.foreach_set(packed.ravel());images['ORM'].save()
final=bpy.data.materials.new('M_W_Copperstorm_Hull');final.use_nodes=True;n=final.node_tree.nodes;l=final.node_tree.links;p=n.get('Principled BSDF')
for kind,im in images.items():
 t=n.new('ShaderNodeTexImage');t.image=im
 if kind=='BaseColor':l.new(t.outputs['Color'],p.inputs['Base Color'])
 elif kind=='Normal':q=n.new('ShaderNodeNormalMap');l.new(t.outputs['Color'],q.inputs['Color']);l.new(q.outputs[0],p.inputs['Normal'])
 else:
  q=n.new('ShaderNodeSeparateColor');l.new(t.outputs[0],q.inputs[0]);l.new(q.outputs[1],p.inputs['Roughness']);l.new(q.outputs[2],p.inputs['Metallic'])
  # AO carried in ORM red, multiply into base color.
  mix=n.new('ShaderNodeMixRGB');mix.blend_type='MULTIPLY';mix.inputs[0].default_value=1
  base=p.inputs['Base Color'].links[0].from_socket;l.new(base,mix.inputs[1]);l.new(q.outputs[0],mix.inputs[2]);l.new(mix.outputs[0],p.inputs['Base Color'])
o.data.materials.clear();o.data.materials.append(final)
for f in o.data.polygons:f.material_index=0
bpy.ops.object.empty_add(location=(1.487,0,0));sock=bpy.context.object;sock.name='SOCKET_Muzzle';sock.parent=o
bpy.ops.object.select_all(action='DESELECT');o.select_set(True);sock.select_set(True);bpy.context.view_layer.objects.active=o
bpy.ops.export_scene.fbx(filepath=ROOT+'/SM_W_Copperstorm.fbx',use_selection=True,object_types={'MESH','EMPTY'},apply_unit_scale=True,global_scale=1.0,axis_forward='X',axis_up='Z',add_leaf_bones=False,mesh_smooth_type='FACE',path_mode='COPY',embed_textures=False)
json.dump({'donor_triangles_before_decimate':before,'donor_triangles_after_decimate':after,'assembly_triangles_before_decimate':tri_before,'assembly_triangles_after_decimate':sum(len(p.vertices)-2 for p in o.data.polygons),'blender':bpy.app.version_string},open(ROOT+'/build_stats.json','w'),indent=2)
# studio
scene.render.engine='CYCLES';scene.cycles.samples=64;scene.cycles.use_denoising=True
world=bpy.data.worlds.new('Charcoal gradient');scene.world=world;world.use_nodes=True;n=world.node_tree.nodes;l=world.node_tree.links;tc=n.new('ShaderNodeTexCoord');sep=n.new('ShaderNodeSeparateXYZ');r=n.new('ShaderNodeValToRGB');r.color_ramp.elements[0].color=(.012,.017,.025,1);r.color_ramp.elements[1].color=(.11,.13,.16,1);l.new(tc.outputs['Normal'],sep.inputs[0]);l.new(sep.outputs['Z'],r.inputs[0]);l.new(r.outputs[0],n.get('Background').inputs[0])
def aim(obj,pt):obj.rotation_euler=(Vector(pt)-obj.location).to_track_quat('-Z','Y').to_euler()
for name,loc,power,size,col in [('Key',(1,-2,3),260,3,(.8,.9,1)),('Fill',(0,2,1),180,2,(.4,.7,1)),('Rim',(-1,-.3,2),320,2,(1,.65,.32))]:
 bpy.ops.object.light_add(type='AREA',location=loc);a=bpy.context.object;a.name=name;a.data.energy=power;a.data.shape='DISK';a.data.size=size;a.data.color=col;aim(a,(.7,0,0))
bpy.ops.object.camera_add();cam=bpy.context.object;scene.camera=cam;cam.data.type='ORTHO';cam.data.ortho_scale=1.85;scene.render.resolution_x=1600;scene.render.resolution_y=1000;scene.render.resolution_percentage=100
for name,loc in [('preview',(2.3,-2,1.15)),('preview_side',(.75,-3,.65)),('preview_back',(-1.5,-1.9,1.5))]:
 cam.location=loc;aim(cam,(.75,-.025,.015));scene.render.filepath=ROOT+'/'+name+'.png';bpy.ops.render.render(write_still=True)
scene.render.resolution_x=512;scene.render.resolution_y=512;cam.location=(2.3,-2,1.15);aim(cam,(.75,-.025,.015));scene.render.filepath=ROOT+'/preview_512.png';bpy.ops.render.render(write_still=True)
for im in images.values():im.filepath='//textures/'+im.name+'.png'
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=ROOT+'/W_Copperstorm.blend')
import os; os._exit(0)
