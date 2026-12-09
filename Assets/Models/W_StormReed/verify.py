import bpy, os, json, math
from mathutils import Vector
O=os.path.dirname(os.path.abspath(__file__))
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=O+'/SM_W_StormReed.fbx',use_anim=False)
meshes=[o for o in bpy.context.scene.objects if o.type=='MESH'];mesh=meshes[0];sock=bpy.data.objects.get('SOCKET_Muzzle');bpy.context.view_layer.update()
vs=[mesh.matrix_world@v.co for v in mesh.data.vertices];mn=[min(v[i] for v in vs) for i in range(3)];mx=[max(v[i] for v in vs) for i in range(3)];dims=[mx[i]-mn[i] for i in range(3)];tri=sum(len(p.vertices)-2 for p in mesh.data.polygons)
connections={}
for m in mesh.data.materials:
 if not m or not m.use_nodes:continue
 for n in m.node_tree.nodes:
  if n.type=='TEX_IMAGE' and n.image:connections[n.image.name]={'connected':any(s.is_linked for s in n.outputs),'exists':os.path.isfile(bpy.path.abspath(n.image.filepath)),'size':list(n.image.size)}
fbx_connections=dict(connections)
with bpy.data.libraries.load(O+'/W_StormReed.blend',link=False) as (src,dst):dst.materials=[n for n in src.materials if n=='M_W_StormReed_Hull']
for m in dst.materials:
 for n in m.node_tree.nodes:
  if n.type=='TEX_IMAGE' and n.image:connections[n.image.name.split('.')[0]]={'connected':any(s.is_linked for s in n.outputs),'exists':os.path.isfile(bpy.path.abspath(n.image.filepath)),'size':list(n.image.size)}
checks={'one_mesh':len(meshes)==1,'min_x':mn[0]>=-.005,'dimensions':1.3<=dims[0]<=1.7 and dims[1]<=.42 and dims[2]<=.48,'triangles':6000<=tri<=20000,'slots':1<=len(mesh.data.materials)<=3,'socket':sock is not None and sock.parent==mesh and abs(sock.matrix_world.translation.x-mx[0])<=.01,'textures':all(any(ch in n and v['connected'] and v['exists'] and v['size']==[2048,2048] for n,v in connections.items()) for ch in ['BaseColor','Normal','ORM','Emissive'])}
r={'blender_version':bpy.app.version_string,'bbox_min':mn,'bbox_max':mx,'dimensions_m':dims,'triangles':tri,'material_slots':len(mesh.data.materials),'socket_to_max_x':abs(sock.matrix_world.translation.x-mx[0]) if sock else None,'fbx_texture_connections':fbx_connections,'texture_connections_in_blend':connections,'fbx_orm_auto_connection':False,'checks':checks,'pass':all(checks.values())}
with open(O+'/verification.json','w') as f:json.dump(r,f,indent=2)
print(json.dumps(r),flush=True)
if not r['pass']:raise SystemExit(1)
import os; os._exit(0)
