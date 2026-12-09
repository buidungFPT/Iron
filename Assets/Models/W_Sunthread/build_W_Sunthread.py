import bpy, math, os, json, sys, xml.etree.ElementTree as ET
from mathutils import Vector
ROOT=os.path.dirname(os.path.abspath(__file__)); TEX=ROOT+'/textures'; os.makedirs(TEX,exist_ok=True)
bpy.context.preferences.filepaths.save_version=0
if '--finalize-uv' in sys.argv:
 bpy.ops.wm.open_mainfile(filepath=ROOT+'/W_Sunthread.blend');bpy.context.preferences.filepaths.save_version=0
 obj=bpy.data.objects['SM_W_Sunthread'];sock=bpy.data.objects['SOCKET_Muzzle']
 for name in [u.name for u in obj.data.uv_layers if u.name!='Atlas']:obj.data.uv_layers.remove(obj.data.uv_layers[name])
 obj.data.uv_layers.active_index=0;obj.data.uv_layers[0].active_render=True
 bpy.ops.object.select_all(action='DESELECT');obj.select_set(True);sock.select_set(True);bpy.context.view_layer.objects.active=obj
 bpy.ops.export_scene.fbx(filepath=ROOT+'/SM_W_Sunthread.fbx',use_selection=True,object_types={'MESH','EMPTY'},apply_unit_scale=True,global_scale=1.,axis_forward='X',axis_up='Z',add_leaf_bones=False,mesh_smooth_type='FACE',path_mode='COPY',embed_textures=False)
 bpy.ops.wm.save_as_mainfile(filepath=ROOT+'/W_Sunthread.blend');print('BUILD FINALIZE UV COMPLETE',flush=True);os._exit(0)

bpy.ops.object.select_all(action='SELECT'); bpy.ops.object.delete(use_global=False)
scene=bpy.context.scene; scene.render.engine='CYCLES'; scene.cycles.samples=16; scene.cycles.use_denoising=True
parts=[]; provenance={}
def mat(name,col,metal=.7,rough=.52,em=False):
 m=bpy.data.materials.new(name); m.use_nodes=True; nt=m.node_tree; b=nt.nodes.get('Principled BSDF'); b.inputs['Base Color'].default_value=(*col,1); b.inputs['Metallic'].default_value=metal; b.inputs['Roughness'].default_value=rough
 if em: b.inputs['Emission Color'].default_value=(*col,1); b.inputs['Emission Strength'].default_value=3
 # Fine paint variation, curvature wear and recess dirt, baked below.
 noise=nt.nodes.new('ShaderNodeTexNoise'); noise.inputs['Scale'].default_value=180
 ramp=nt.nodes.new('ShaderNodeValToRGB'); ramp.color_ramp.elements[0].color=(rough-.08,)*3+(1,); ramp.color_ramp.elements[1].color=(rough+.08,)*3+(1,); nt.links.new(noise.outputs['Fac'],ramp.inputs[0]); nt.links.new(ramp.outputs[0],b.inputs['Roughness'])
 geo=nt.nodes.new('ShaderNodeNewGeometry'); wear=nt.nodes.new('ShaderNodeValToRGB'); wear.color_ramp.elements[0].position=.48; wear.color_ramp.elements[0].color=(*col,1); wear.color_ramp.elements[1].position=.55; wear.color_ramp.elements[1].color=(.18,.22,.25,1)
 if not em:
  nt.links.new(geo.outputs['Pointiness'],wear.inputs[0]); nt.links.new(wear.outputs[0],b.inputs['Base Color'])
 return m
hull=mat('Paint',(0.0103,.0194,.0331)); metal=mat('Steel',(.22,.27,.30),1,.3); cyan=mat('Cyan',(.003,.60,1),.55,.4); gold=mat('Golden photon',(1,.578,.068),.15,.4,True); dark=mat('Recess',(.005,.008,.012),.6,.55)
def finish(o,m,bevel=True):
 o.data.materials.append(m); bpy.context.view_layer.objects.active=o
 if bevel:
  b=o.modifiers.new('3mm machined edges','BEVEL'); b.width=.003; b.segments=2; b.limit_method='ANGLE'; b.angle_limit=math.radians(30)
  bpy.ops.object.modifier_apply(modifier=b.name)
 for p in o.data.polygons:p.use_smooth=True
 o.data.set_sharp_from_angle(angle=math.radians(30))
 w=o.modifiers.new('Weighted corner normals','WEIGHTED_NORMAL'); w.keep_sharp=True
 bpy.ops.object.modifier_apply(modifier=w.name); parts.append(o); return o
def box(n,loc,dim,m=hull,rot=0):
 bpy.ops.mesh.primitive_cube_add(size=1,location=loc); o=bpy.context.object; o.name=n; o.dimensions=dim; bpy.ops.object.transform_apply(location=False,rotation=False,scale=True); o.rotation_euler.y=rot; return finish(o,m)
def cyl(n,x,y,z,r,d,m=metal):
 bpy.ops.mesh.primitive_cylinder_add(vertices=48 if r>.05 else 16,radius=r,depth=d,location=(x,y,z),rotation=(0,math.pi/2,0)); return finish(bpy.context.object,m)
# Read original indexed Collada geometry and source UVs directly (no importer dependency).
ns={'c':'http://www.collada.org/2005/11/COLLADASchema'}; root=ET.parse(ROOT+'/source/model/model.dae')
for g,label in zip(root.findall('.//c:geometry',ns),['Rear','Mid','Front']):
 mesh=g.find('c:mesh',ns); sources={s.attrib['id']:list(map(float,s.find('c:float_array',ns).text.split())) for s in mesh.findall('c:source',ns)}
 pos=next(v for k,v in sources.items() if 'positions' in k); vertices=[pos[i:i+3] for i in range(0,len(pos),3)]; faces=[]; uvs=[]
 for poly in list(mesh.findall('c:polylist',ns))+list(mesh.findall('c:triangles',ns)):
  ins=poly.findall('c:input',ns); stride=max(int(i.attrib['offset']) for i in ins)+1; vi=int(next(i for i in ins if i.attrib['semantic']=='VERTEX').attrib['offset']); ti=next((i for i in ins if i.attrib['semantic']=='TEXCOORD'),None); uv=sources[ti.attrib['source'][1:]] if ti is not None else []
  arr=list(map(int,poly.find('c:p',ns).text.split())); counts=list(map(int,poly.find('c:vcount',ns).text.split())) if poly.tag.endswith('polylist') else [3]*(len(arr)//stride//3); cursor=0
  for count in counts:
   inds=[arr[cursor+j*stride+vi] for j in range(count)]; coords=[vertices[i] for i in inds]
   # Remove stock and handgun furniture, retain receiver, shroud and barrel.
   if min(v[1] for v in coords)>-.045 and max(v[2] for v in coords)<.47:
    faces.append(inds); uvs.append([uv[arr[cursor+j*stride+int(ti.attrib['offset'])]*2:][:2] for j in range(count)] if ti is not None else [(0,0)]*count)
   cursor+=count*stride
 me=bpy.data.meshes.new(label); me.from_pydata([((.47-v[2])*.94+.12,v[0]*1.3,v[1]*.66-.03) for v in vertices],[],faces); me.update(); o=bpy.data.objects.new('Source_'+label,me); scene.collection.objects.link(o)
 layer=me.uv_layers.new(name='SourceUV')
 for p,uvface in zip(me.polygons,uvs):
  for li,uvco in zip(p.loop_indices,uvface):layer.data[li].uv=uvco
 m=mat('Source_'+label,(.02,.03,.04)); nt=m.node_tree; b=nt.nodes.get('Principled BSDF')
 for suffix,socket in [('albedo','Base Color'),('roughness','Roughness'),('metallic','Metallic'),('emissive','Emission Color'),('normal','Normal')]:
  path=ROOT+'/source/model/textures/'+label+'_'+suffix+('.png' if suffix=='normal' else '.jpg')
  if not os.path.exists(path):continue
  t=nt.nodes.new('ShaderNodeTexImage'); t.image=bpy.data.images.load(path,check_existing=True); uvnode=nt.nodes.new('ShaderNodeUVMap'); uvnode.uv_map='SourceUV'; nt.links.new(uvnode.outputs[0],t.inputs['Vector'])
  if suffix!='albedo':t.image.colorspace_settings.name='Non-Color'
  if suffix=='normal':
   normal=nt.nodes.new('ShaderNodeNormalMap'); normal.uv_map='SourceUV'; nt.links.new(t.outputs[0],normal.inputs['Color']); nt.links.new(normal.outputs[0],b.inputs[socket])
  elif suffix=='albedo':
   mix=nt.nodes.new('ShaderNodeMixRGB'); mix.blend_type='MULTIPLY'; mix.inputs[0].default_value=.85; mix.inputs[2].default_value=(.025,.055,.09,1); nt.links.new(t.outputs[0],mix.inputs[1]); ao_tex=nt.nodes.new('ShaderNodeTexImage');ao_tex.image=bpy.data.images.load(ROOT+'/source/model/textures/'+label+'_AO.jpg',check_existing=True);ao_tex.image.colorspace_settings.name='Non-Color';nt.links.new(uvnode.outputs[0],ao_tex.inputs[0]); dirt=nt.nodes.new('ShaderNodeMixRGB');dirt.blend_type='MULTIPLY';dirt.inputs[0].default_value=.3;nt.links.new(mix.outputs[0],dirt.inputs[1]);nt.links.new(ao_tex.outputs[0],dirt.inputs[2]);nt.links.new(dirt.outputs[0],b.inputs[socket])
  else: nt.links.new(t.outputs[0],b.inputs[socket])
 provenance[label]=len(faces); finish(o,m)
box('Rear mounting flange',(.025,0,0),(.05,.30,.30),metal)
box('Mount receiver',(.115,0,0),(.15,.25,.26))
for x in [.23,.28,.33,.38,.43]:box('Stacked heat exchanger',(x,0,.11),(.018,.31,.13),metal)
# Open emitter ring and three separate armored petals.
bpy.ops.mesh.primitive_torus_add(major_segments=64,minor_segments=10,location=(1.49,0,.025),rotation=(0,math.pi/2,0),major_radius=.143,minor_radius=.018); finish(bpy.context.object,metal)
cyl('Large focusing lens',1.505,0,.025,.115,.025,gold)
for a in [0,2.094,4.189]:
 y=math.sin(a)*.15; z=.025+math.cos(a)*.15
 p=box('Emitter armor petal',(1.425,y,z),(.19,.095,.065)); p.rotation_euler.x=-a
 box('Cyan front edge',(1.49,y,z+.025),(.035,.075,.009),cyan)
for y in [-.155,.155]:
 cu=bpy.data.curves.new('Swept energy conduit','CURVE'); cu.dimensions='3D'; cu.bevel_depth=.014; cu.bevel_resolution=3; sp=cu.splines.new('BEZIER'); sp.bezier_points.add(4)
 for p,co in zip(sp.bezier_points,[(.40,y,.04),(.57,y*1.17,.11),(.85,y*1.17,.10),(1.12,y,.07),(1.29,y,.015)]):p.co=co;p.handle_left_type='AUTO';p.handle_right_type='AUTO'
 o=bpy.data.objects.new('Curved power feed',cu); scene.collection.objects.link(o); bpy.context.view_layer.objects.active=o;o.select_set(True); bpy.ops.object.convert(target='MESH'); finish(bpy.context.object,metal)
 for x in [.56,.72,.88,1.04]:box('Recessed photon slit',(x,y*.78,.145),(.12,.027,.009),gold)
box('Asymmetric service armor',(.75,-.12,.035),(.42,.055,.14))
panel=parts[-1]
for xx in [.59,.90]:
 cutter=box('Panel seam cutter',(xx,-.15,.035),(.007,.018,.12),dark);parts.remove(cutter);bpy.context.view_layer.objects.active=panel
 mod=panel.modifiers.new('Applied recessed seam','BOOLEAN');mod.object=cutter;mod.operation='DIFFERENCE';bpy.ops.object.modifier_apply(modifier=mod.name);bpy.data.objects.remove(cutter,do_unlink=True)
for x in [.60,.69,.78,.87]:box('Caution stripe',(x,-.151,.045),(.035,.008,.085),gold,rot=.45)
# Join and clean, bake from original UV to a single unique UV atlas.
bpy.ops.object.select_all(action='DESELECT')
for o in parts:o.select_set(True)
bpy.context.view_layer.objects.active=parts[0]; bpy.ops.object.join(); obj=bpy.context.object;obj.name='SM_W_Sunthread'
bpy.context.scene.cursor.location=(0,0,0); bpy.ops.object.origin_set(type='ORIGIN_CURSOR')
bpy.ops.object.mode_set(mode='EDIT'); bpy.ops.mesh.select_all(action='SELECT'); bpy.ops.mesh.remove_doubles(threshold=.00001); bpy.ops.mesh.delete_loose(); bpy.ops.mesh.normals_make_consistent(inside=False); bpy.ops.object.mode_set(mode='OBJECT')
obj.data.calc_loop_triangles()
if len(obj.data.loop_triangles)>19500:
 mod=obj.modifiers.new('Production budget','DECIMATE');mod.ratio=19000/len(obj.data.loop_triangles);bpy.ops.object.modifier_apply(modifier=mod.name)
obj.data.uv_layers.new(name='Atlas'); obj.data.uv_layers.active=obj.data.uv_layers['Atlas']
bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');bpy.ops.uv.smart_project(angle_limit=math.radians(66),island_margin=.004);bpy.ops.object.mode_set(mode='OBJECT'); obj.data.uv_layers['Atlas'].active_render=True
scene.render.bake.margin=8; scene.cycles.bake_type='DIFFUSE'
materials=list(obj.data.materials); original={m.name:[] for m in materials}
for m in materials:
 b=m.node_tree.nodes.get('Principled BSDF')
 for socket in ['Base Color','Roughness','Metallic','Emission Color']:
  s=b.inputs[socket]
  if socket=='Emission Color' and b.inputs['Emission Strength'].default_value==0:
   original[m.name].append((socket,None,(0,0,0,1)));continue
  original[m.name].append((socket,s.links[0].from_socket if s.is_linked else None,tuple(s.default_value) if socket in ['Base Color','Emission Color'] else s.default_value))
def bake(name,kind,channel=None):
 if '--repair-emission' in sys.argv and not name.endswith('Emissive'):
  im=bpy.data.images.load(TEX+'/'+name+'.png',check_existing=False);im.colorspace_settings.name='sRGB' if name.endswith('BaseColor') else 'Non-Color';return im
 im=bpy.data.images.new(name,2048,2048,alpha=False);im.colorspace_settings.name='sRGB' if name.endswith(('BaseColor','Emissive')) else 'Non-Color'
 for m in materials:
  nt=m.node_tree;n=nt.nodes.new('ShaderNodeTexImage');n.image=im;nt.nodes.active=n
  if channel:
   out=nt.nodes.get('Material Output'); e=nt.nodes.new('ShaderNodeEmission'); src=next(v for v in original[m.name] if v[0]==channel)
   if src[1]:nt.links.new(src[1],e.inputs[0])
   else:e.inputs[0].default_value=src[2] if isinstance(src[2],tuple) else (src[2],)*3+(1,)
   nt.links.new(e.outputs[0],out.inputs['Surface'])
 bpy.ops.object.bake(type=kind);im.filepath_raw=TEX+'/'+name+'.png';im.file_format='PNG';im.save()
 for m in materials:
  nt=m.node_tree;nt.links.new(nt.nodes.get('Principled BSDF').outputs[0],nt.nodes.get('Material Output').inputs['Surface'])
 return im
bc=bake('T_W_Sunthread_BaseColor','EMIT','Base Color'); no=bake('T_W_Sunthread_Normal','NORMAL'); ao=bake('_AO','AO'); rough=bake('_Rough','EMIT','Roughness'); met=bake('_Metal','EMIT','Metallic'); em=bake('T_W_Sunthread_Emissive','EMIT','Emission Color')
import numpy as np
arrays=[np.array(im.pixels[:],dtype=np.float32).reshape(-1,4) for im in [ao,rough,met]]; packed=np.ones_like(arrays[0])
for i,a in enumerate(arrays):packed[:,i]=a[:,0]
orm=bpy.data.images.new('T_W_Sunthread_ORM',2048,2048,alpha=False);orm.colorspace_settings.name='Non-Color';orm.pixels.foreach_set(packed.ravel());orm.filepath_raw=TEX+'/T_W_Sunthread_ORM.png';orm.file_format='PNG';orm.save()
channel_error=[float(np.max(np.abs(packed[:,i]-arrays[i][:,0]))) for i in range(3)]
final=mat('M_W_Sunthread_Hull',(.02,.03,.04));nt=final.node_tree;b=nt.nodes.get('Principled BSDF')
for im,socket in [(bc,'Base Color'),(no,'Normal'),(orm,None),(em,'Emission Color')]:
 n=nt.nodes.new('ShaderNodeTexImage');n.image=im;n.name=im.name
 if im==no:
  normal=nt.nodes.new('ShaderNodeNormalMap');nt.links.new(n.outputs[0],normal.inputs[1]);nt.links.new(normal.outputs[0],b.inputs['Normal'])
 elif im==orm:
  sep=nt.nodes.new('ShaderNodeSeparateColor');nt.links.new(n.outputs[0],sep.inputs[0]);nt.links.new(sep.outputs[1],b.inputs['Roughness']);nt.links.new(sep.outputs[2],b.inputs['Metallic'])
 else:nt.links.new(n.outputs[0],b.inputs[socket])
b.inputs['Emission Strength'].default_value=2.5
obj.data.materials.clear();obj.data.materials.append(final)
for p in obj.data.polygons:p.material_index=0
# Atlas must be first UV for FBX/Unreal.
for name in [u.name for u in obj.data.uv_layers if u.name!='Atlas']:
 obj.data.uv_layers.remove(obj.data.uv_layers[name])
obj.data.uv_layers.active_index=0
bpy.ops.object.empty_add(type='PLAIN_AXES',location=(1.5175,0,.025));sock=bpy.context.object;sock.name='SOCKET_Muzzle';sock.parent=obj
bpy.ops.object.select_all(action='DESELECT');obj.select_set(True);sock.select_set(True);bpy.context.view_layer.objects.active=obj
bpy.ops.export_scene.fbx(filepath=ROOT+'/SM_W_Sunthread.fbx',use_selection=True,object_types={'MESH','EMPTY'},apply_unit_scale=True,global_scale=1.,axis_forward='X',axis_up='Z',add_leaf_bones=False,mesh_smooth_type='FACE',path_mode='COPY',embed_textures=False)
json.dump({'source_faces':provenance,'orm_channel_max_error':channel_error,'blender':bpy.app.version_string},open(ROOT+'/build_metadata.json','w'),indent=2)
def track(o):o.rotation_euler=(Vector((.77,0,.015))-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.camera_add(location=(2.6,-2.7,1.65));cam=bpy.context.object;scene.camera=cam;cam.data.type='ORTHO';cam.data.ortho_scale=1.85;track(cam)
for loc,power,size in [((1,-2,3),220,3),((0,2,1),170,2),((2,1,2),300,2)]:
 bpy.ops.object.light_add(type='AREA',location=loc);o=bpy.context.object;o.data.energy=power;o.data.shape='DISK';o.data.size=size;track(o)
scene.world.use_nodes=True;wn=scene.world.node_tree; bg=wn.nodes.get('Background');bg.inputs[0].default_value=(.045,.055,.075,1);bg.inputs[1].default_value=.4
texcoord=wn.nodes.new('ShaderNodeTexCoord'); sepw=wn.nodes.new('ShaderNodeSeparateXYZ'); rampw=wn.nodes.new('ShaderNodeValToRGB'); rampw.color_ramp.elements[0].color=(.012,.017,.025,1); rampw.color_ramp.elements[1].color=(.13,.15,.18,1); wn.links.new(texcoord.outputs['Normal'],sepw.inputs[0]);wn.links.new(sepw.outputs['Z'],rampw.inputs[0]);wn.links.new(rampw.outputs[0],bg.inputs[0])
scene.render.engine='CYCLES';scene.cycles.samples=64;scene.render.resolution_x=1600;scene.render.resolution_y=1000;scene.render.resolution_percentage=100;scene.render.image_settings.file_format='PNG'
if os.path.exists(ROOT+'/preview.png') and not os.path.exists(ROOT+'/old_preview.png'):os.replace(ROOT+'/preview.png',ROOT+'/old_preview.png')
for filename,loc in [('preview.png',(2.6,-2.7,1.65)),('preview_side.png',(.77,-3,0.15)),('preview_back.png',(-1.4,-2,1.7))]:
 cam.location=loc;track(cam);scene.render.filepath=ROOT+'/'+filename;bpy.ops.render.render(write_still=True)
# Comparison generated directly from the preserved old render and current render.
comparison=np.zeros((1000,1600,4),dtype=np.float32);comparison[:,:,:3]=.025;comparison[:,:,3]=1
for start,path in [(0,'old_preview.png'),(800,'preview.png')]:
 image=bpy.data.images.load(ROOT+'/'+path,check_existing=False);image.scale(800,500);comparison[250:750,start:start+800,:]=np.array(image.pixels[:]).reshape(500,800,4)
out=bpy.data.images.new('Comparison',1600,1000);out.pixels.foreach_set(comparison.ravel());out.filepath_raw=ROOT+'/preview_compare.png';out.file_format='PNG';out.save()
bpy.ops.wm.save_as_mainfile(filepath=ROOT+'/W_Sunthread.blend')
print('BUILD COMPLETE',flush=True)
import os; os._exit(0)
