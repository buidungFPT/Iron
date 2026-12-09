import bpy, os, json, math
from mathutils import Vector
P=os.path.dirname(os.path.abspath(__file__))
bpy.ops.wm.open_mainfile(filepath=os.path.join(P,'W_Bastion.blend'))
gun=bpy.data.objects['SM_W_Bastion']
textures={}
for m in gun.data.materials:
 for n in m.node_tree.nodes:
  if n.type=='TEX_IMAGE' and n.image:
   textures[n.image.name]={'connected':bool(n.outputs[0].links), 'size':list(n.image.size), 'exists':os.path.isfile(bpy.path.abspath(n.image.filepath))}
uv=gun.data.uv_layers.active is not None
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=os.path.join(P,'SM_W_Bastion.fbx'))
meshes=[o for o in bpy.context.scene.objects if o.type=='MESH']; g=meshes[0]
v=[g.matrix_world@Vector(c) for c in g.bound_box]; lo=[min(c[i] for c in v) for i in range(3)]; hi=[max(c[i] for c in v) for i in range(3)]; dims=[hi[i]-lo[i] for i in range(3)]
g.data.calc_loop_triangles(); tri=len(g.data.loop_triangles)
s=bpy.data.objects.get('SOCKET_Muzzle'); gap=abs(s.matrix_world.translation.x-hi[0]) if s else None
checks={'single_mesh':len(meshes)==1,'name':g.name=='SM_W_Bastion','bbox':1.3<=dims[0]<=1.7 and dims[1]<=.42 and dims[2]<=.48,'min_x':lo[0]>=-.005,'triangles':6000<=tri<=20000,'slots':1<=len(g.data.materials)<=3,'textures':len(textures)==4 and all(t['connected'] and t['exists'] and t['size']==[2048,2048] for t in textures.values()),'socket':s is not None and s.parent==g and gap<=.01,'uv':uv}
r={'blender_version':bpy.app.version_string,'bbox':{'min':lo,'max':hi,'dimensions_m':dims},'triangles':tri,'slots':len(g.data.materials),'textures_connected_in_blend':textures,'socket_distance_to_max_x_m':gap,'checks':checks,'passed':all(checks.values()),'note':'FBX exporter does not encode packed ORM shader wiring; authoritative shader wiring checked in saved blend.'}
with open(os.path.join(P,'verification.json'),'w') as f:json.dump(r,f,indent=2)
print(json.dumps(r,indent=2),flush=True)
import os; os._exit(0 if r['passed'] else 1)
