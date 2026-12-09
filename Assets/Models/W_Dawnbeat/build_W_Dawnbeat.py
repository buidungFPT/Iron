import bpy, math, os, json, shutil, base64, struct
from mathutils import Vector
OUT=os.path.dirname(os.path.abspath(__file__)); TEX=os.path.join(OUT,'textures'); os.makedirs(TEX,exist_ok=True)
import sys
if '--render-only' in sys.argv:
 exec(open(__file__).read().split('# RENDER_PHASE\n')[1])
 os._exit(0)
bpy.ops.object.select_all(action='SELECT'); bpy.ops.object.delete(use_global=False)
bpy.context.preferences.filepaths.save_version=0
src='/home/hiepcao/Downloads/3D game game/5cce0ad6a5694deaa1b56a2c64279736_Textured.gltf'
shutil.copy2(src,os.path.join(OUT,'source',os.path.basename(src)))
d=json.load(open(src)); missing=[]
for im in d.get('images',[]):
 p=os.path.join(os.path.dirname(src),im['uri'])
 if os.path.isfile(p): shutil.copy2(p,os.path.join(OUT,'source',im['uri']))
 else: missing.append(im['uri'])
json.dump({'missing_source_textures':missing,'source_material':'gun_2 (referenced by texture names; no materials array in glTF)'},open(os.path.join(OUT,'source','audit.json'),'w'),indent=2)
def acc(i):
 a=d['accessors'][i];v=d['bufferViews'][a['bufferView']];b=base64.b64decode(d['buffers'][v['buffer']]['uri'].split(',')[1]);n={'SCALAR':1,'VEC3':3}[a['type']]; f={5126:'f',5123:'H',5125:'I'}[a['componentType']]; size=struct.calcsize(f)*n;offset=v.get('byteOffset',0)+a.get('byteOffset',0);return [struct.unpack_from('<'+f*n,b,offset+j*v.get('byteStride',size)) for j in range(a['count'])]
parts=[]
def finish(o,name,mat,bevel=True):
 o.name=name;o.data.materials.clear();o.data.materials.append(mat);bpy.context.view_layer.objects.active=o
 bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
 if bevel:
  m=o.modifiers.new('Machined edges 3mm','BEVEL');m.width=.003;m.segments=2;m.limit_method='ANGLE';m.angle_limit=math.radians(30);bpy.ops.object.modifier_apply(modifier=m.name)
 for p in o.data.polygons:p.use_smooth=True
 o.data.set_sharp_from_angle(angle=math.radians(30));m=o.modifiers.new('Weighted surface normals','WEIGHTED_NORMAL');m.keep_sharp=True;bpy.ops.object.modifier_apply(modifier=m.name);parts.append(o);return o
def mat(name,color,metal,rough,glow=False):
 m=bpy.data.materials.new(name);m.use_nodes=True;n=m.node_tree.nodes;l=m.node_tree.links;bs=n.get('Principled BSDF');bs.inputs['Metallic'].default_value=metal;bs.inputs['Roughness'].default_value=rough
 noise=n.new('ShaderNodeTexNoise');noise.inputs['Scale'].default_value=180
 ramp=n.new('ShaderNodeValToRGB');ramp.color_ramp.elements[0].color=tuple(c*.65 for c in color)+(1,);ramp.color_ramp.elements[1].color=tuple(color)+(1,);l.new(noise.outputs['Fac'],ramp.inputs[0]);l.new(ramp.outputs[0],bs.inputs['Base Color'])
 if glow:bs.inputs['Emission Color'].default_value=(*color,1);bs.inputs['Emission Strength'].default_value=3
 return m
hull=mat('M_W_Dawnbeat_Hull',(.0103,.0194,.0331),.65,.52);accent=mat('M_W_Dawnbeat_Accent',(.003,.60,1),1,.3);emiss=mat('M_W_Dawnbeat_Emissive',(1,.195,.10),.35,.3,True)
# Decode the actual source triangles; remove lower human grip region, preserve upper silhouette.
print('MATERIALS OK',flush=True)
pr=d['meshes'][0]['primitives'][0];vs=acc(pr['attributes']['POSITION']);ind=[v[0] for v in acc(pr['indices'])];verts=[(.18+(v[2]+45.0665)/94.1688*.78,v[0]/8.82665*.135,(v[1]-7)/35*.28) for v in vs];raw=[(ind[i],ind[i+1],ind[i+2]) if i%2==0 else (ind[i+1],ind[i],ind[i+2]) for i in range(len(ind)-2)];faces=[f for f in raw if len(set(f))==3 and all(vs[k][1]>-3 for k in f)]
print('DECODE OK',len(verts),len(faces),flush=True)
me=bpy.data.meshes.new('Circle.006 gun_2 retained receiver');me.from_pydata(verts,[],faces);me.update();o=bpy.data.objects.new('Source receiver',me);bpy.context.collection.objects.link(o);bpy.context.view_layer.objects.active=o;o.select_set(True);bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');bpy.ops.mesh.remove_doubles(threshold=.0001);bpy.ops.mesh.dissolve_degenerate(threshold=.00001);bpy.ops.object.mode_set(mode='OBJECT');finish(o,o.name,hull);print('SOURCE FINISHED',flush=True);o['source']='Circle.006 / gun_2'
def box(name,loc,dim,mat=hull):
 bpy.ops.mesh.primitive_cube_add(size=1,location=loc);o=bpy.context.object;o.scale=dim;return finish(o,name,mat)
def cyl(name,loc,r,depth,mat=hull):
 bpy.ops.mesh.primitive_cylinder_add(vertices=32,radius=r,depth=depth,location=loc,rotation=(0,math.pi/2,0));return finish(bpy.context.object,name,mat)
def ring(name,x,r,minor,mat):
 bpy.ops.mesh.primitive_torus_add(major_segments=40,minor_segments=8,major_radius=r,minor_radius=minor,location=(x,0,0),rotation=(0,math.pi/2,0));return finish(bpy.context.object,name,mat,False)
box('Rear mech interface',(.065,0,0),(.13,.26,.27));box('Lock flange',(.15,0,0),(.035,.32,.32),accent)
# flattened spherical pulse chamber
bpy.ops.mesh.primitive_uv_sphere_add(segments=32,ring_count=16,location=(.67,0,.015));o=bpy.context.object;o.scale=(.19,.155,.17);finish(o,'Oblate pulse chamber',hull,False)
for y in (-.155,.155):
 box('Pulse window',(.67,y,.025),(.20,.013,.065),emiss)
 for i in range(5):box('Layered side cooling',(.32+i*.061,y,-.055),(.026,.038,.14),hull)
box('Asymmetric dorsal housing',(.43,.035,.16),(.36,.16,.065))
cyl('Barrel shroud',(1.12,0,0),.070,.67)
for i,x in enumerate((.94,1.105,1.27,1.435)):
 ring('Accelerator armor '+str(i),x,.133,.022,hull);ring('Inner energized liner '+str(i),x,.111,.007,emiss)
for y in (-.151,.151):box('Structural accelerator rail',(1.185,y,-.018),(.65,.022,.035),accent)
cyl('Muzzle crown',(1.51,0,0),.084,.08,accent);cyl('Dark bore',(1.552,0,0),.059,.005,hull)
for x in (.25,.4,.55):
 for y in (-.132,.132):
  cyl('Captive bolt',(x,y,.11),.009,.013,accent)
# Applied boolean maintenance recess in dorsal housing.
body=next(o for o in parts if o.name=='Asymmetric dorsal housing')
bpy.ops.mesh.primitive_cube_add(size=1,location=(.43,.035,.194));cut=bpy.context.object;cut.scale=(.20,.045,.025);bpy.ops.object.transform_apply(location=False,rotation=False,scale=True);bpy.context.view_layer.objects.active=body;m=body.modifiers.new('Service recess','BOOLEAN');m.object=cut;bpy.ops.object.modifier_apply(modifier=m.name);bpy.data.objects.remove(cut,do_unlink=True)
# Small warning markers, asymmetry on the service side.
for i in range(5):box('Warning stripe',(.36+i*.035,-.176,.085),(.015,.005,.037),emiss)
bpy.ops.object.select_all(action='DESELECT')
for o in parts:o.select_set(True)
bpy.context.view_layer.objects.active=parts[0];bpy.ops.object.join();mesh=bpy.context.object;mesh.name='SM_W_Dawnbeat';bpy.context.scene.cursor.location=(0,0,0);bpy.ops.object.origin_set(type='ORIGIN_CURSOR')
# Weld source duplicate seams, consistent outward normals, UV atlas.
bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');bpy.ops.mesh.remove_doubles(threshold=.00001);bpy.ops.mesh.normals_make_consistent(inside=False);bpy.ops.uv.smart_project(island_margin=.006);bpy.ops.object.mode_set(mode='OBJECT')
tri=sum(len(p.vertices)-2 for p in mesh.data.polygons)
if tri>19000:
 m=mesh.modifiers.new('Export triangle budget','DECIMATE');m.ratio=18500/tri;bpy.ops.object.modifier_apply(modifier=m.name)
# Bake UV atlas maps with actual procedural color and curvature edge wear.
scene=bpy.context.scene;scene.render.engine='CYCLES';scene.cycles.samples=8;scene.render.bake.margin=12
mats=[hull,accent,emiss];targets={}
for m in mats:
 n=m.node_tree.nodes;l=m.node_tree.links;bs=n.get('Principled BSDF');geo=n.new('ShaderNodeNewGeometry');r=n.new('ShaderNodeValToRGB');r.color_ramp.elements[0].position=.515;r.color_ramp.elements[1].position=.56;l.new(geo.outputs['Pointiness'],r.inputs[0]);mix=n.new('ShaderNodeMixRGB');wear=n.new('ShaderNodeMath');wear.operation='MULTIPLY';wear.inputs[1].default_value=.035;l.new(r.outputs[0],wear.inputs[0]);l.new(wear.outputs[0],mix.inputs[0]);l.new(bs.inputs['Base Color'].links[0].from_socket,mix.inputs[1]);mix.inputs[2].default_value=(.24,.28,.31,1);l.new(mix.outputs[0],bs.inputs['Base Color']);targets[m]=n.new('ShaderNodeTexImage')
def bake(name,kind):
 cached=os.path.join(TEX,'T_W_Dawnbeat_'+name+'.png')
 if os.environ.get('DAWNBEAT_REUSE_BAKES')=='1' and os.path.exists(cached):
  im=bpy.data.images.load(cached,check_existing=True)
  if tuple(im.size)==(2048,2048):
   im.colorspace_settings.name='sRGB' if name in ('BaseColor','Emissive') else 'Non-Color'
   return im
 im=bpy.data.images.new('T_W_Dawnbeat_'+name,2048,2048,alpha=False);im.colorspace_settings.name='sRGB' if name in ('BaseColor','Emissive') else 'Non-Color'
 saved=[]
 for m in mats:
  n=m.node_tree.nodes;l=m.node_tree.links;bs=n.get('Principled BSDF');out=n.get('Material Output');t=targets[m];t.image=im;n.active=t
  if kind!='NORMAL':
   e=n.new('ShaderNodeEmission');saved.append((m,e))
   if name=='BaseColor':l.new(bs.inputs['Base Color'].links[0].from_socket,e.inputs[0])
   elif name=='Emissive':e.inputs[0].default_value=(1,.195,.10,1) if m==emiss else (0,0,0,1)
   else:
    ao=n.new('ShaderNodeAmbientOcclusion');ao.inputs['Distance'].default_value=.12;combine=n.new('ShaderNodeCombineColor');l.new(ao.outputs['AO'],combine.inputs[0]);combine.inputs[1].default_value=.52 if m==hull else .30;combine.inputs[2].default_value=.65 if m==hull else 1;l.new(combine.outputs[0],e.inputs[0])
   l.new(e.outputs[0],out.inputs['Surface'])
 bpy.ops.object.bake(type=kind)
 im.filepath_raw=os.path.join(TEX,im.name+'.png');im.file_format='PNG';im.save()
 for m,e in saved:
  m.node_tree.links.new(m.node_tree.nodes.get('Principled BSDF').outputs[0],m.node_tree.nodes.get('Material Output').inputs[0]);m.node_tree.nodes.remove(e)
 return im
maps={name:bake(name,'NORMAL' if name=='Normal' else 'EMIT') for name in ('BaseColor','Normal','ORM','Emissive')}
for m in mats:
 n=m.node_tree.nodes;l=m.node_tree.links;n.clear();out=n.new('ShaderNodeOutputMaterial');bs=n.new('ShaderNodeBsdfPrincipled');l.new(bs.outputs[0],out.inputs[0]);tex={}
 for key,im in maps.items():t=n.new('ShaderNodeTexImage');t.image=im;tex[key]=t
 l.new(tex['BaseColor'].outputs[0],bs.inputs['Base Color']);normal=n.new('ShaderNodeNormalMap');l.new(tex['Normal'].outputs[0],normal.inputs[1]);l.new(normal.outputs[0],bs.inputs['Normal']);sep=n.new('ShaderNodeSeparateColor');l.new(tex['ORM'].outputs[0],sep.inputs[0]);l.new(sep.outputs[1],bs.inputs['Roughness']);l.new(sep.outputs[2],bs.inputs['Metallic']);l.new(tex['Emissive'].outputs[0],bs.inputs['Emission Color']);bs.inputs['Emission Strength'].default_value=3
mesh['Weapon']='07 Pulse / Disrupt / Range 7000 / Magazine 18'
bpy.ops.object.empty_add(type='PLAIN_AXES',location=(1.5545,0,0));sock=bpy.context.object;sock.name='SOCKET_Muzzle';sock.parent=mesh
bpy.ops.object.select_all(action='DESELECT');mesh.select_set(True);sock.select_set(True);bpy.context.view_layer.objects.active=mesh
bpy.ops.export_scene.fbx(filepath=os.path.join(OUT,'SM_W_Dawnbeat.fbx'),use_selection=True,object_types={'MESH','EMPTY'},apply_unit_scale=True,global_scale=1.0,axis_forward='X',axis_up='Z',add_leaf_bones=False,mesh_smooth_type='FACE',path_mode='COPY',embed_textures=False)
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(OUT,'W_Dawnbeat.blend'))
os.execv(bpy.app.binary_path,[bpy.app.binary_path,'-b',os.path.join(OUT,'W_Dawnbeat.blend'),'-t','16','--python',os.path.abspath(__file__),'--','--render-only'])
# RENDER_PHASE
scene=bpy.context.scene
scene.render.threads_mode='FIXED';scene.render.threads=16;scene.render.engine='CYCLES';scene.cycles.samples=64;scene.cycles.use_denoising=True;scene.render.resolution_x=1600;scene.render.resolution_y=1000;scene.render.resolution_percentage=100;scene.world.color=(.055,.055,.055)
def track(o):o.rotation_euler=(Vector((.78,0,0))-o.location).to_track_quat('-Z','Y').to_euler()
for loc,en,size in [((1,-2,3),220,3),((.4,2,1),160,2),((0,1,2),300,2)]:
 bpy.ops.object.light_add(type='AREA',location=loc);o=bpy.context.object;o.data.energy=en;o.data.shape='DISK';o.data.size=size;track(o)
# Neutral floor provides a dark studio gradient and contact shadow.
bpy.ops.mesh.primitive_plane_add(size=200,location=(0,0,-.25));floor=bpy.context.object;floor.name='STUDIO_ONLY';studio=bpy.data.materials.new('Studio');studio.diffuse_color=(.023,.025,.029,1);floor.data.materials.append(studio)
bpy.ops.object.camera_add();cam=bpy.context.object;cam.data.type='ORTHO';cam.data.ortho_scale=1.92;scene.camera=cam
for name,loc in [('preview.png',(2.65,-3,1.7)),('preview_side.png',(.78,-4,.45)),('preview_back.png',(-1.5,3,1.9))]:
 cam.location=loc;track(cam);scene.render.filepath=os.path.join(OUT,name);bpy.ops.render.render(write_still=True)
# Also supply the requested square thumbnail without sacrificing full-resolution views.
scene.render.resolution_x=512;scene.render.resolution_y=512;cam.data.ortho_scale=1.85;cam.location=(2.65,-3,1.7);track(cam);scene.render.filepath=os.path.join(OUT,'preview_512.png');bpy.ops.render.render(write_still=True)
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(OUT,'W_Dawnbeat.blend'))
for f in os.listdir(OUT):
 if f.endswith('.blend1'):os.remove(os.path.join(OUT,f))
import os; os._exit(0)
