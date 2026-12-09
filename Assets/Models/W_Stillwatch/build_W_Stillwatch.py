import bpy, math, os, shutil, sys
from mathutils import Vector
R=os.path.dirname(os.path.abspath(__file__)); T=R+'/textures'; S=R+'/source'
os.makedirs(T,exist_ok=True);os.makedirs(S,exist_ok=True)
for name in ['Weapon_Mesh_SK.obj','Low_smooth_04_Scope_Gun_PBR_BaseColor.png','Low_smooth_04_Scope_Gun_PBR_Normal.png','Low_smooth_04_Scope_Gun_PBR_OcclusionRough.png']:
 src='/home/hiepcao/Downloads/3D game game/weapon-gun/'+('source/' if name.endswith('.obj') else 'textures/')+name
 shutil.copy2(src,S+'/'+name)
if os.path.exists(R+'/preview.png') and not os.path.exists(R+'/old_preview.png'): shutil.copy2(R+'/preview.png',R+'/old_preview.png')
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene;scene.unit_settings.system='METRIC';scene.render.engine='CYCLES';scene.cycles.samples=64;scene.cycles.use_denoising=True
parts=[]
def mat(name,col,metal=.5,rough=.52,em=False):
 m=bpy.data.materials.new(name);m.use_nodes=True;n=m.node_tree.nodes;l=m.node_tree.links;p=n.get('Principled BSDF');p.inputs['Base Color'].default_value=(*col,1);p.inputs['Metallic'].default_value=metal;p.inputs['Roughness'].default_value=rough
 tex=n.new('ShaderNodeTexNoise');tex.inputs['Scale'].default_value=180
 ramp=n.new('ShaderNodeValToRGB');ramp.color_ramp.elements[0].color=(*(v*.65 for v in col),1);ramp.color_ramp.elements[1].color=(*col,1);l.new(tex.outputs['Fac'],ramp.inputs[0]);l.new(ramp.outputs[0],p.inputs['Base Color'])
 if em:p.inputs['Emission Color'].default_value=(*col,1);p.inputs['Emission Strength'].default_value=3
 return m
h=mat('Paint_source',(.012,.023,.038));a=mat('Cyan_source',(.003,.6,1));steel=mat('Steel_source',(.26,.3,.34),1,.3);e=mat('Lens_source',(1,.102,.037),.3,.28,True);yellow=mat('Warning_source',(.9,.48,.015))
def finish(o,m,bevel=.004):
 o.data.materials.clear();o.data.materials.append(m)
 b=o.modifiers.new('Machined edges 4mm','BEVEL');b.width=bevel;b.segments=2;b.limit_method='ANGLE';b.angle_limit=math.radians(30)
 w=o.modifiers.new('Weighted normals','WEIGHTED_NORMAL');w.keep_sharp=True
 for p in o.data.polygons:p.use_smooth=True
 parts.append(o);return o
def box(name,loc,size,m=h,b=.004):
 bpy.ops.mesh.primitive_cube_add(size=1,location=loc);o=bpy.context.object;o.name=name;o.dimensions=size;bpy.ops.object.transform_apply(location=False,rotation=False,scale=True);return finish(o,m,b)
def cyl(name,loc,r,d,m=steel,n=32):
 bpy.ops.mesh.primitive_cylinder_add(vertices=n,radius=r,depth=d,location=loc,rotation=(0,math.pi/2,0));o=bpy.context.object;o.name=name;bpy.ops.object.transform_apply(location=False,rotation=True,scale=True);return finish(o,m,.003)
def cut(o,loc,size):
 tool=box('tool',loc,size);parts.remove(tool);bpy.context.view_layer.objects.active=o;mod=o.modifiers.new('Machined recess','BOOLEAN');mod.object=tool;mod.operation='DIFFERENCE';bpy.ops.object.modifier_apply(modifier=mod.name);bpy.data.objects.remove(tool,do_unlink=True)
if '--resume' not in sys.argv:
 # Source receiver and sight retained; remove stock, grip, trigger and magazine by face crop.
 bpy.ops.wm.obj_import(filepath=S+'/Weapon_Mesh_SK.obj');src=bpy.context.object;bpy.ops.object.transform_apply(location=False,rotation=True,scale=True)
 import bmesh
 bm=bmesh.new();bm.from_mesh(src.data)
 bmesh.ops.delete(bm,geom=[v for v in bm.verts if v.co.x < -4.5 or v.co.x>3.8 or v.co.z<-.05 or v.co.z>2.8],context='VERTS');bm.to_mesh(src.data);bm.free()
 for v in src.data.vertices:v.co=Vector((.42-v.co.x*.065,(v.co.y+9.33)*.11,(v.co.z-.7)*.075))
 sourceuv=src.data.uv_layers.active;sourceuv.name='SourceUV'
 sourceMat=h.copy();sourceMat.name='Source_receiver_repaint';nt=sourceMat.node_tree;n=nt.nodes;l=nt.links;p=n.get('Principled BSDF');uv=n.new('ShaderNodeUVMap');uv.uv_map='SourceUV';im=n.new('ShaderNodeTexImage');im.image=bpy.data.images.load(S+'/Low_smooth_04_Scope_Gun_PBR_BaseColor.png');l.new(uv.outputs[0],im.inputs['Vector']);mix=n.new('ShaderNodeMixRGB');mix.blend_type='MULTIPLY';mix.inputs[0].default_value=.7;mix.inputs[2].default_value=(.035,.09,.16,1);l.new(im.outputs['Color'],mix.inputs[1]);l.new(mix.outputs[0],p.inputs['Base Color'])
 n=sourceMat.node_tree.nodes;l=sourceMat.node_tree.links;p=n.get('Principled BSDF')
 normal=n.new('ShaderNodeTexImage');normal.image=bpy.data.images.load(S+'/Low_smooth_04_Scope_Gun_PBR_Normal.png');normal.image.colorspace_settings.name='Non-Color';l.new(uv.outputs[0],normal.inputs[0]);nm=n.new('ShaderNodeNormalMap');nm.uv_map='SourceUV';l.new(normal.outputs[0],nm.inputs['Color']);l.new(nm.outputs[0],p.inputs['Normal'])
 rough=n.new('ShaderNodeTexImage');rough.image=bpy.data.images.load(S+'/Low_smooth_04_Scope_Gun_PBR_OcclusionRough.png');rough.image.colorspace_settings.name='Non-Color';l.new(uv.outputs[0],rough.inputs[0]);sep=n.new('ShaderNodeSeparateColor');l.new(rough.outputs[0],sep.inputs[0]);l.new(sep.outputs[1],p.inputs['Roughness'])
 finish(src,sourceMat,.003);src.name='Original_receiver_and_sight'
 box('Rear mounting flange',(.04,0,0),(.08,.29,.25),steel,.009)
 box('Armored mount',(.16,0,0),(.23,.24,.22),h,.012)
 # tapered cheek armor
 for y in [-.115,.115]:
  o=box('Tapered cheek',(.43,y,.015),(.42,.035,.18),h,.008)
  for v in o.data.vertices:
   if v.co.x>0:v.co.z*=.68
  for x in [.31,.4,.49]:cut(o,(x,y,.06),(.014,.07,.018))
  box('Cyan inlay',(.43,y*1.18,-.035),(.28,.007,.014),a,.003)
  for x in [.28,.58]:
   q=cyl('Fastener',(x,y*1.22,.06),.011,.009,steel,12);q.rotation_euler.z=math.pi/2
 cyl('Breech',(.67,0,0),.085,.16,h)
 cyl('Octagonal barrel',(1.06,0,0),.049,.72,steel,8)
 for x in [.77,.85,.93,1.01,1.09]:
  cyl('Heat collar',(x,0,0),.064,.025,h,32)
  for y in [-.052,.052]:box('Cooling inset',(x,y,.01),(.014,.008,.028),a,.003)
 brake=cyl('Three slot muzzle brake',(1.46,0,0),.075,.18,h,8)
 cut(brake,(1.53,0,0),(.19,.065,.065))
 for x in [1.405,1.45,1.495]:cut(brake,(x,0,.044),(.019,.20,.025))
 cyl('Muzzle rim',(1.545,0,0),.048,.01,steel,32)
 # bore through rim
 cut(parts[-1],(1.545,0,0),(.04,.055,.055))
 box('Sensor rail',(.43,0,.145),(.38,.085,.025),steel)
 cyl('Source sight sensor core',(.46,0,.205),.058,.28,h)
 cyl('Optical ring',(.61,0,.205),.06,.035,steel)
 cyl('Orange glass',(.63,0,.205),.045,.008,e)
 box('Sensor armored canopy',(.46,0,.267),(.34,.16,.018),h,.007)
 box('Sensor side plate',(.46,.072,.22),(.28,.018,.095),h,.006)
 box('Sensor cyan edge',(.46,-.072,.258),(.27,.008,.012),a)
 box('Under rail',(.49,0,-.105),(.48,.065,.035),steel)
 for y in [-.075,.075]:
  o=box('Folded bipod',(.68,y,-.135),(.3,.027,.034),h);o.rotation_euler.z=y*1.5
  cyl('Bipod pivot',(.54,y,-.12),.025,.025,steel,24)
  box('Folded foot',(.82,y,-.139),(.065,.05,.02),steel)
 # asymmetrical power line
 cu=bpy.data.curves.new('Power cable','CURVE');cu.dimensions='3D';cu.bevel_depth=.011;cu.bevel_resolution=3;sp=cu.splines.new('BEZIER');sp.bezier_points.add(3)
 for pt,co in zip(sp.bezier_points,[(.11,-.13,-.04),(.23,-.17,-.08),(.43,-.17,-.065),(.55,-.12,0)]):pt.co=co;pt.handle_left_type='AUTO';pt.handle_right_type='AUTO'
 o=bpy.data.objects.new('Armored cable',cu);scene.collection.objects.link(o);bpy.context.view_layer.objects.active=o;o.select_set(True);bpy.ops.object.convert(target='MESH');finish(o,steel)
 for x in [.1,.14,.18]:
  o=box('Warning slash',(x,-.124,.065),(.017,.008,.065),yellow,.003);o.rotation_euler.y=-.5
 # Apply individually, then join, clean and unwrap
 bpy.ops.object.select_all(action='DESELECT')
 for o in parts:
  bpy.context.view_layer.objects.active=o;o.select_set(True)
  for mod in list(o.modifiers):bpy.ops.object.modifier_apply(modifier=mod.name)
  o.select_set(False)
 for o in parts:o.select_set(True)
 bpy.context.view_layer.objects.active=src;bpy.ops.object.join();mesh=bpy.context.object;mesh.name='SM_W_Stillwatch'
 bpy.ops.object.transform_apply(location=True,rotation=True,scale=True)
 mesh.data.uv_layers.new(name='BakeUV');mesh.data.uv_layers.active_index=len(mesh.data.uv_layers)-1
 bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');bpy.ops.mesh.remove_doubles(threshold=.000001);bpy.ops.mesh.normals_make_consistent(inside=False);bpy.ops.uv.smart_project(angle_limit=1.15,island_margin=.006);bpy.ops.object.mode_set(mode='OBJECT')
 # Curvature edge wear and cavity grime baked into the atlas.
 for m in mesh.data.materials:
  nt=m.node_tree;n=nt.nodes;l=nt.links;p=n.get('Principled BSDF');original=p.inputs['Base Color'].links[0].from_socket
  geo=n.new('ShaderNodeNewGeometry');ramp=n.new('ShaderNodeValToRGB');ramp.color_ramp.elements[0].position=.49;ramp.color_ramp.elements[1].position=.57;l.new(geo.outputs['Pointiness'],ramp.inputs[0])
  wear=n.new('ShaderNodeMixRGB');weight=n.new('ShaderNodeMath');weight.operation='MULTIPLY';weight.inputs[1].default_value=.12;l.new(ramp.outputs[0],weight.inputs[0]);l.new(weight.outputs[0],wear.inputs[0]);l.new(original,wear.inputs[1]);wear.inputs[2].default_value=(.3,.34,.38,1)
  ao=n.new('ShaderNodeAmbientOcclusion');ao.samples=4;ao.inputs['Distance'].default_value=.025
  dirt=n.new('ShaderNodeMixRGB');dirt.blend_type='MULTIPLY';dirt.inputs[0].default_value=.3;l.new(wear.outputs[0],dirt.inputs[1]);l.new(ao.outputs['Color'],dirt.inputs[2]);l.new(dirt.outputs[0],p.inputs['Base Color'])
 # Bake real UV maps from the textured source and procedural painted surfaces.
 scene.cycles.samples=16;scene.render.bake.margin=12
 mats=list(mesh.data.materials);images={}
 for typ in ['BaseColor','Normal','ORM','Emissive']:
  im=bpy.data.images.new('T_W_Stillwatch_'+typ,2048,2048,alpha=False);images[typ]=im
  if typ!='BaseColor' and typ!='Emissive':im.colorspace_settings.name='Non-Color'
  for m in mats:
   n=m.node_tree.nodes.new('ShaderNodeTexImage');n.image=im;m.node_tree.nodes.active=n
  if typ=='Normal':bpy.ops.object.bake(type='NORMAL')
  else:
   for m in mats:
    nt=m.node_tree;p=nt.nodes.get('Principled BSDF');out=nt.nodes.get('Material Output');em=nt.nodes.new('ShaderNodeEmission')
    if typ=='BaseColor':
     if p.inputs['Base Color'].is_linked:nt.links.new(p.inputs['Base Color'].links[0].from_socket,em.inputs[0])
     else:em.inputs[0].default_value=p.inputs['Base Color'].default_value
    elif typ=='Emissive':em.inputs[0].default_value=p.inputs['Emission Color'].default_value if p.inputs['Emission Strength'].default_value>0 else (0,0,0,1)
    else:
     comb=nt.nodes.new('ShaderNodeCombineColor');ao=nt.nodes.new('ShaderNodeAmbientOcclusion');ao.samples=4;ao.inputs['Distance'].default_value=.055;nt.links.new(ao.outputs['AO'],comb.inputs[0]);comb.inputs[1].default_value=p.inputs['Roughness'].default_value;comb.inputs[2].default_value=p.inputs['Metallic'].default_value;nt.links.new(comb.outputs[0],em.inputs[0])
    nt.links.new(em.outputs[0],out.inputs['Surface'])
   bpy.ops.object.bake(type='EMIT')
   for m in mats:m.node_tree.links.new(m.node_tree.nodes.get('Principled BSDF').outputs[0],m.node_tree.nodes.get('Material Output').inputs['Surface'])
  im.filepath_raw=T+'/'+im.name+'.png';im.file_format='PNG';im.save()
else:
 bpy.ops.import_scene.fbx(filepath=R+'/SM_W_Stillwatch.fbx');mesh=next(o for o in scene.objects if o.type=='MESH');images={k:bpy.data.images.load(T+'/T_W_Stillwatch_'+k+'.png',check_existing=False) for k in ['BaseColor','Normal','ORM','Emissive']}
 for k in ['Normal','ORM']:images[k].colorspace_settings.name='Non-Color'
 for o in list(scene.objects):
  if o.type=='EMPTY':bpy.data.objects.remove(o,do_unlink=True)
previous=bpy.data.materials.get('M_W_Stillwatch_Hull')
if previous:previous.name='Previous_import_material'
final=bpy.data.materials.new('M_W_Stillwatch_Hull');final.use_nodes=True;n=final.node_tree.nodes;l=final.node_tree.links;p=n.get('Principled BSDF')
for typ,im in images.items():
 node=n.new('ShaderNodeTexImage');node.image=im;uv=n.new('ShaderNodeUVMap');uv.uv_map='BakeUV';l.new(uv.outputs[0],node.inputs['Vector'])
 if typ=='BaseColor':l.new(node.outputs[0],p.inputs['Base Color'])
 elif typ=='Normal':nm=n.new('ShaderNodeNormalMap');l.new(node.outputs[0],nm.inputs[1]);l.new(nm.outputs[0],p.inputs['Normal'])
 elif typ=='ORM':
  sep=n.new('ShaderNodeSeparateColor');l.new(node.outputs[0],sep.inputs[0]);l.new(sep.outputs[1],p.inputs['Roughness']);l.new(sep.outputs[2],p.inputs['Metallic'])
 else:l.new(node.outputs[0],p.inputs['Emission Color']);p.inputs['Emission Strength'].default_value=3
mesh.data.materials.clear();mesh.data.materials.append(final)
# Remove SourceUV after baking so exported map uses the same new atlas.
for uv in list(mesh.data.uv_layers):
 if uv.name!='BakeUV':mesh.data.uv_layers.remove(uv)
import bmesh
bm=bmesh.new();bm.from_mesh(mesh.data);bmesh.ops.delete(bm,geom=[v for v in bm.verts if not v.link_faces],context='VERTS');bm.to_mesh(mesh.data);bm.free()
mesh.data.set_sharp_from_angle(angle=math.radians(30))
bpy.ops.object.empty_add(location=(1.55,0,0));sock=bpy.context.object;sock.name='SOCKET_Muzzle';sock.parent=mesh
bpy.ops.object.select_all(action='DESELECT');mesh.select_set(True);sock.select_set(True);bpy.context.view_layer.objects.active=mesh
bpy.ops.export_scene.fbx(filepath=R+'/SM_W_Stillwatch.fbx',use_selection=True,object_types={'MESH','EMPTY'},apply_unit_scale=True,global_scale=1.,axis_forward='X',axis_up='Z',add_leaf_bones=False,mesh_smooth_type='FACE',path_mode='COPY',embed_textures=False)
# Studio gradient floor and three softboxes.
scene.world=bpy.data.worlds.new('Studio world');scene.world.color=(.18,.18,.18)
bpy.ops.mesh.primitive_plane_add(size=200,location=(0,0,-.21));floor=bpy.context.object;floor.name='Studio';floor.data.materials.append(mat('Studio graphite',(.055,.065,.08),0,.8))
def aim(o,p):o.rotation_euler=(Vector(p)-o.location).to_track_quat('-Z','Y').to_euler()
for pos,power,size in [((.4,-1.2,2),110,2),((1,1,1),80,2),((-.5,.5,1.3),160,1.5)]:
 bpy.ops.object.light_add(type='AREA',location=pos);o=bpy.context.object;o.data.energy=power;o.data.shape='DISK';o.data.size=size;aim(o,(.75,0,0))
bpy.ops.object.camera_add();cam=bpy.context.object;cam.data.type='ORTHO';scene.camera=cam
scene.cycles.samples=64;scene.cycles.use_adaptive_sampling=True;scene.cycles.adaptive_threshold=.1;scene.cycles.adaptive_min_samples=8;scene.render.resolution_x=1600;scene.render.resolution_y=1000;scene.render.resolution_percentage=100;scene.render.image_settings.file_format='PNG'
for name,pos in [('preview',(2.1,-2,1.15)),('preview_side',(.78,-3,.2)),('preview_back',(-1,2,1.4))]:
 if '--no-render' in sys.argv:continue
 cam.location=pos;aim(cam,(.775,0,.04));cam.data.ortho_scale=1.85;scene.render.filepath=R+'/'+name+'.png';bpy.ops.render.render(write_still=True)
bpy.ops.wm.save_as_mainfile(filepath=R+'/W_Stillwatch.blend')
if os.path.exists(R+'/W_Stillwatch.blend1'):os.remove(R+'/W_Stillwatch.blend1')
import numpy as np
panels=[]
for fn in ['old_preview.png','preview.png']:
 img=bpy.data.images.load(R+'/'+fn,check_existing=False);img.scale(800,500);panels.append(np.array(img.pixels[:],dtype=np.float32).reshape(500,800,4))
comp=bpy.data.images.new('Before and after',1600,500);comp.pixels.foreach_set(np.concatenate(panels,axis=1).ravel());comp.filepath_raw=R+'/preview_compare.png';comp.file_format='PNG';comp.save()
print('BUILD_OK',flush=True)
import os; os._exit(0)
