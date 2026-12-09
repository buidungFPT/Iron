import bpy, math, os
from mathutils import Vector
P=os.path.dirname(os.path.abspath(__file__))
os.makedirs(os.path.join(P,'textures'),exist_ok=True)
bpy.context.preferences.filepaths.save_version=0
bpy.ops.object.select_all(action='SELECT'); bpy.ops.object.delete(use_global=False)
bpy.context.scene.unit_settings.system='METRIC'
parts=[]
def mat(name,color,metal,rough,emit=False):
 m=bpy.data.materials.new(name); m.use_nodes=True; n=m.node_tree.nodes; l=m.node_tree.links; bs=n.get('Principled BSDF'); bs.inputs['Base Color'].default_value=(*color,1); bs.inputs['Metallic'].default_value=metal; bs.inputs['Roughness'].default_value=rough
 noise=n.new('ShaderNodeTexNoise'); noise.inputs['Scale'].default_value=180
 ramp=n.new('ShaderNodeValToRGB'); ramp.color_ramp.elements[0].position=.2; ramp.color_ramp.elements[0].color=(*(c*.5 for c in color),1); ramp.color_ramp.elements[1].position=.8; ramp.color_ramp.elements[1].color=(*color,1); l.new(noise.outputs['Fac'],ramp.inputs[0]); l.new(ramp.outputs[0],bs.inputs['Base Color'])
 # Curvature and cavity wear mask, baked into the atlas.
 geo=n.new('ShaderNodeNewGeometry'); wear=n.new('ShaderNodeValToRGB')
 wear.color_ramp.elements[0].position=.52; wear.color_ramp.elements[1].position=.60; wear.color_ramp.elements[1].color=(.05,.05,.05,1)
 l.new(geo.outputs['Pointiness'],wear.inputs[0])
 mix=n.new('ShaderNodeMixRGB'); mix.blend_type='MIX'; mix.inputs[2].default_value=(.32,.36,.39,1)
 l.new(wear.outputs[0],mix.inputs[0]); l.new(ramp.outputs[0],mix.inputs[1]); l.new(mix.outputs[0],bs.inputs['Base Color'])
 ao=n.new('ShaderNodeAmbientOcclusion'); ao.inputs['Distance'].default_value=.035
 dirt=n.new('ShaderNodeMixRGB'); dirt.blend_type='MULTIPLY'; dirt.inputs[0].default_value=.35
 l.new(mix.outputs[0],dirt.inputs[1]); l.new(ao.outputs['Color'],dirt.inputs[2]); l.new(dirt.outputs[0],bs.inputs['Base Color'])
 bump=n.new('ShaderNodeBump'); bump.inputs['Strength'].default_value=.16; bump.inputs['Distance'].default_value=.0005; l.new(noise.outputs['Fac'],bump.inputs['Height']); l.new(bump.outputs[0],bs.inputs['Normal'])
 if emit: bs.inputs['Emission Color'].default_value=(*color,1); bs.inputs['Emission Strength'].default_value=3
 return m
hull=mat('paint source',(.025,.045,.072),.65,.52); steel=mat('machined source',(.32,.37,.4),1,.3); dark=mat('recess source',(.008,.012,.018),.8,.6); cyan=mat('cyan source',(.003,.60,1),.5,.36); orange=mat('vent source',(1,.25,.023),.1,.4,True); yellow=mat('warning source',(1,.58,.025),.3,.48)
def finish(o,m,bev=.004):
 o.data.materials.append(m); bpy.context.view_layer.objects.active=o; bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
 if bev:
  b=o.modifiers.new('Machined edge radius','BEVEL'); b.width=bev; b.segments=3; b.limit_method='ANGLE'; b.angle_limit=math.radians(30); bpy.ops.object.modifier_apply(modifier=b.name)
 for p in o.data.polygons:p.use_smooth=True
 w=o.modifiers.new('Weighted corner normals','WEIGHTED_NORMAL'); w.keep_sharp=True; bpy.ops.object.modifier_apply(modifier=w.name); parts.append(o); return o
def box(name,loc,dim,m,bev=.005):
 bpy.ops.mesh.primitive_cube_add(size=1,location=loc); o=bpy.context.object; o.name=name; o.dimensions=dim; return finish(o,m,bev)
def cyl(name,loc,r,depth,m,verts=32):
 bpy.ops.mesh.primitive_cylinder_add(vertices=verts,radius=r,depth=depth,location=loc,rotation=(0,math.pi/2,0)); o=bpy.context.object; o.name=name; return finish(o,m,.003)
def tube(name,x1,x2,r1,r2,inner,m):
 v=[]; N=48
 for x,r in [(x1,r1),(x2,r2),(x1,inner),(x2,inner)]:
  v.extend((x,math.cos(i*2*math.pi/N)*r,math.sin(i*2*math.pi/N)*r) for i in range(N))
 f=[]
 for i in range(N):
  j=(i+1)%N
  f.extend([(i,j,N+j,N+i),(2*N+j,2*N+i,3*N+i,3*N+j),(j,i,2*N+i,2*N+j),(N+i,N+j,3*N+j,3*N+i)])
 me=bpy.data.meshes.new(name); me.from_pydata(v,[],f); me.update(); o=bpy.data.objects.new(name,me); bpy.context.collection.objects.link(o); return finish(o,m,.003)
box('Rear mounting shoe',(.055,0,0),(.11,.27,.29),steel,.008)
box('Mount isolator',(.12,0,0),(.09,.22,.24),dark)
for y in [-.105,.105]:
 box('Mount rail',(.18,y,-.09),(.25,.045,.065),steel)
box('Breech core',(.405,0,0),(.51,.225,.235),dark,.012)
# Apply actual recessed service grooves to the core.
core=parts[-1]
for x in [.30,.42,.54]:
 bpy.ops.mesh.primitive_cube_add(size=1,location=(x,0,.116)); cutter=bpy.context.object; cutter.dimensions=(.008,.26,.022)
 bpy.context.view_layer.objects.active=cutter; bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
 bpy.context.view_layer.objects.active=core; mod=core.modifiers.new('Recessed service seam','BOOLEAN'); mod.object=cutter; mod.operation='DIFFERENCE'; bpy.ops.object.modifier_apply(modifier=mod.name); bpy.data.objects.remove(cutter,do_unlink=True)
# sloping layered armour plates
for i in range(3):
 o=box('Overlapping dorsal armour',(.27+i*.12,0,.105),(.185,.255-i*.015,.085),hull,.012); o.rotation_euler[1]=-.12
for y in [-1,1]:
 for i in range(3):
  o=box('Cheek armour',(.27+i*.12,y*.123,.005),(.15,.036,.18),hull,.009); o.rotation_euler[0]=y*.16
  box('Cyan inlay',(.29+i*.12,y*.145,.04),(.084,.006,.012),cyan,.003)
 for x in [.24,.48]:
  cyl('Armour fastener',(x,y*.148,-.052),.012,.014,steel,12).rotation_euler=(math.pi/2,0,0)
# 50 percent barrel
cyl('Breech collar',(.66,0,0),.115,.10,steel)
tube('Tapered main barrel',.67,1.36,.087,.058,.041,hull)
for x,r in [(.73,.09),(.83,.085),(1.22,.068)]: tube('Reinforcement band',x,x+.036,r,r,.05,steel)
for y in [-.108,.108]:
 cyl('Recoil housing',(.69,y,-.025),.032,.34,hull)
 cyl('Exposed recoil piston',(.96,y,-.025),.019,.31,steel)
 box('Piston forward clevis',(1.13,y,-.025),(.06,.058,.067),hull)
# Asymmetric ammunition feed
box('Feed neck',(.38,-.16,-.015),(.21,.10,.14),steel)
box('Side ammunition cassette',(.38,-.215,-.005),(.30,.135,.21),hull,.012)
box('Cassette lid',(.38,-.219,.11),(.32,.145,.027),steel)
for x in [.28,.47]:
 cyl('Lid hinge',(x,-.16,.112),.015,.055,steel,16)
box('Lid latch',(.39,-.294,.06),(.065,.014,.045),yellow)
for i in range(5): box('Feed stamped rib',(.27+i*.052,-.287,-.015),(.012,.009,.11),steel,.003)
# Orange recessed vents
for i in range(6):
 x=.24+i*.053
 box('Vent pocket',(x,.015,.155),(.026,.13,.012),dark,.003)
 box('Hot cooling slot',(x,.015,.162),(.010,.095,.006),orange,.003)
# two chambers with actual lateral openings, connected top / bottom rails
for x in [1.35,1.45,1.55]: tube('Muzzle brake baffle',x,x+.032,.085,.085,.043,steel)
for z in [-.064,.064]:box('Brake bridge',(1.465,0,z),(.23,.085,.031),hull)
# muzzle soot lip
tube('Soot darkened muzzle lip',1.577,1.592,.081,.079,.043,dark)
for i in range(5):
 o=box('Hazard stripe',(1.252+i*.016,0,.068),(.008,.060,.006),yellow,.003); o.rotation_euler[2]=-.45
# join and pack a unique atlas
bpy.ops.object.select_all(action='DESELECT')
for o in parts:o.select_set(True)
bpy.context.view_layer.objects.active=parts[0]; bpy.ops.object.join(); gun=bpy.context.object; gun.name='SM_W_Bastion'
# Keep the final asset inside the specified game geometry budget.
tri=sum(len(p.vertices)-2 for p in gun.data.polygons)
if tri>19000:
 d=gun.modifiers.new('Game mesh budget','DECIMATE'); d.ratio=18500/tri; bpy.ops.object.modifier_apply(modifier=d.name)
bpy.context.scene.cursor.location=(0,0,0); bpy.ops.object.origin_set(type='ORIGIN_CURSOR')
bpy.ops.object.mode_set(mode='EDIT'); bpy.ops.mesh.select_all(action='SELECT'); bpy.ops.mesh.normals_make_consistent(inside=False); bpy.ops.uv.smart_project(angle_limit=1.15,island_margin=.006); bpy.ops.object.mode_set(mode='OBJECT')
scene=bpy.context.scene; scene.render.engine='CYCLES'; scene.cycles.samples=16; scene.cycles.bake_type='EMIT'; scene.render.threads_mode='FIXED'; scene.render.threads=8; scene.render.bake.use_clear=True; scene.render.bake.margin=12
sources=list(gun.data.materials); images={}
# Bake all channels through emission, preserving procedural colour and surface grain
for channel in ['BaseColor','ORM','Emissive','Normal']:
 im=bpy.data.images.new('T_W_Bastion_'+channel,width=2048,height=2048,alpha=False); images[channel]=im
 if channel!='BaseColor': im.colorspace_settings.name='Non-Color'
 saved=[]
 for m in sources:
  n=m.node_tree.nodes; l=m.node_tree.links; out=n.get('Material Output'); bs=n.get('Principled BSDF'); old=out.inputs['Surface'].links[0].from_socket
  target=n.new('ShaderNodeTexImage'); target.image=im; n.active=target
  if channel!='Normal':
   e=n.new('ShaderNodeEmission'); e.inputs['Strength'].default_value=1
   if channel=='BaseColor':l.new(bs.inputs['Base Color'].links[0].from_socket,e.inputs['Color'])
   elif channel=='Emissive':e.inputs['Color'].default_value=bs.inputs['Emission Color'].default_value if m==orange else (0,0,0,1)
   else:
    combine=n.new('ShaderNodeCombineColor'); combine.inputs[0].default_value=1; combine.inputs[1].default_value=bs.inputs['Roughness'].default_value; combine.inputs[2].default_value=bs.inputs['Metallic'].default_value
    ao=n.new('ShaderNodeAmbientOcclusion'); ao.inputs['Distance'].default_value=.08; l.new(ao.outputs['AO'],combine.inputs[0]); l.new(combine.outputs[0],e.inputs['Color'])
   l.new(e.outputs[0],out.inputs['Surface']); saved.append((m,old))
 bpy.ops.object.bake(type='NORMAL' if channel=='Normal' else 'EMIT')
 for m,s in saved:m.node_tree.links.new(s,m.node_tree.nodes.get('Material Output').inputs['Surface'])
 im.filepath_raw=os.path.join(P,'textures',im.name+'.png'); im.file_format='PNG'; im.save()
# Clamp the asymmetric feed envelope to the mech hardpoint clearance.
gun.scale.y=.89; bpy.context.view_layer.objects.active=gun; bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
# Final material uses the baked atlas only
m=bpy.data.materials.new('M_W_Bastion_Hull'); m.use_nodes=True; n=m.node_tree.nodes; l=m.node_tree.links; bs=n.get('Principled BSDF')
for channel,im in images.items():
 t=n.new('ShaderNodeTexImage'); t.image=im; t.label=channel
 if channel=='BaseColor':l.new(t.outputs['Color'],bs.inputs['Base Color'])
 elif channel=='Normal':
  nm=n.new('ShaderNodeNormalMap'); l.new(t.outputs['Color'],nm.inputs['Color']); l.new(nm.outputs[0],bs.inputs['Normal'])
 elif channel=='ORM':
  sep=n.new('ShaderNodeSeparateColor'); l.new(t.outputs[0],sep.inputs[0]); l.new(sep.outputs[1],bs.inputs['Roughness']); l.new(sep.outputs[2],bs.inputs['Metallic'])
 else:l.new(t.outputs[0],bs.inputs['Emission Color']); bs.inputs['Emission Strength'].default_value=3
for p in gun.data.polygons:p.material_index=0
gun.data.materials.clear(); gun.data.materials.append(m)
bpy.ops.object.empty_add(type='PLAIN_AXES',location=(1.592,0,0)); socket=bpy.context.object; socket.name='SOCKET_Muzzle'; socket.parent=gun
bpy.ops.object.select_all(action='DESELECT'); gun.select_set(True); socket.select_set(True); bpy.context.view_layer.objects.active=gun
bpy.ops.export_scene.fbx(filepath=os.path.join(P,'SM_W_Bastion.fbx'),use_selection=True,object_types={'MESH','EMPTY'},apply_unit_scale=True,global_scale=1,axis_forward='X',axis_up='Z',add_leaf_bones=False,mesh_smooth_type='FACE',path_mode='COPY',embed_textures=False)
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(P,'W_Bastion.blend'))
# Studio gradient world
world=bpy.data.worlds.new('Charcoal gradient studio'); scene.world=world; world.use_nodes=True; n=world.node_tree.nodes; l=world.node_tree.links
tex=n.new('ShaderNodeTexCoord'); sep=n.new('ShaderNodeSeparateXYZ'); ramp=n.new('ShaderNodeValToRGB'); ramp.color_ramp.elements[0].color=(.015,.020,.028,1); ramp.color_ramp.elements[1].color=(.15,.18,.22,1); l.new(tex.outputs['Normal'],sep.inputs[0]); l.new(sep.outputs['Z'],ramp.inputs[0]); l.new(ramp.outputs[0],n.get('Background').inputs[0]); n.get('Background').inputs[1].default_value=.4
for name,loc,power,size in [('Key',(1,-2,3),420,3),('Fill',(.2,2,1),300,2),('Rim',(-1,0,2),500,2)]:
 bpy.ops.object.light_add(type='AREA',location=loc); o=bpy.context.object; o.name=name; o.data.energy=power; o.data.shape='DISK'; o.data.size=size; o.rotation_euler=(Vector((.8,0,0))-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.camera_add(); cam=bpy.context.object; scene.camera=cam; cam.data.type='ORTHO'; cam.data.ortho_scale=1.95; scene.render.resolution_x=1600; scene.render.resolution_y=1000; scene.render.resolution_percentage=100; scene.cycles.samples=64; scene.cycles.use_denoising=True
scene.view_settings.view_transform='AgX'
for filename,loc in [('preview.png',(2.5,-2.7,1.65)),('preview_side.png',(.8,-3,.35)),('preview_back.png',(-1.4,-2,1.6))]:
 cam.location=loc; cam.rotation_euler=(Vector((.8,-.025,0))-cam.location).to_track_quat('-Z','Y').to_euler(); scene.render.filepath=os.path.join(P,filename); bpy.ops.render.render(write_still=True)
scene.render.resolution_x=512; scene.render.resolution_y=512; scene.render.filepath=os.path.join(P,'preview_512.png'); bpy.ops.render.render(write_still=True)
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(P,'W_Bastion.blend'))
import os; os._exit(0)
