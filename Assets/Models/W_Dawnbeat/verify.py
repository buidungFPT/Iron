import bpy,os,json,sys
from mathutils import Vector
OUT=os.path.dirname(os.path.abspath(__file__))
bpy.ops.object.select_all(action='SELECT');bpy.ops.object.delete(use_global=False)
bpy.ops.import_scene.fbx(filepath=os.path.join(OUT,'SM_W_Dawnbeat.fbx'))
meshes=[o for o in bpy.context.scene.objects if o.type=='MESH'];m=meshes[0];pts=[m.matrix_world@v.co for v in m.data.vertices];lo=[min(v[i] for v in pts) for i in range(3)];hi=[max(v[i] for v in pts) for i in range(3)];dim=[hi[i]-lo[i] for i in range(3)];tri=sum(len(p.vertices)-2 for p in m.data.polygons);sock=bpy.data.objects.get('SOCKET_Muzzle');distance=abs(sock.matrix_world.translation.x-hi[0]) if sock else 999
links={}
for mat in m.data.materials:
 links[mat.name]=[{'image':n.image.name,'linked':any(o.is_linked for o in n.outputs),'size':list(n.image.size)} for n in mat.node_tree.nodes if n.type=='TEX_IMAGE' and n.image]
checks={'one_mesh':len(meshes)==1,'min_x':lo[0]>=-.005,'dimensions':1.3<=dim[0]<=1.7 and dim[1]<=.42 and dim[2]<=.48,'triangle_budget':6000<=tri<=20000,'slots':len(m.data.materials)<=3,'socket':distance<=.01 and sock.parent==m,'textures_linked':all(any(t['linked'] for t in ts) for ts in links.values())}
# FBX supports a subset of shader graphs; validate all four maps in saved native material too.
bpy.ops.wm.open_mainfile(filepath=os.path.join(OUT,'W_Dawnbeat.blend'))
native={mat.name:[n.image.name for n in mat.node_tree.nodes if n.type=='TEX_IMAGE' and n.image and any(o.is_linked for o in n.outputs)] for mat in bpy.data.objects['SM_W_Dawnbeat'].data.materials}
checks['native_four_maps']=all(len(ts)==4 for ts in native.values())
r={'bbox':{'min':lo,'max':hi,'dimensions':dim},'triangles':tri,'slot_count':len(links),'texture_connections_fbx':links,'texture_connections_blend':native,'socket_distance_to_max_x':distance,'checks':checks,'passed':all(checks.values()),'blender':bpy.app.version_string}
json.dump(r,open(os.path.join(OUT,'verification.json'),'w'),indent=2);print(json.dumps(r),flush=True)
import os; os._exit(0 if r['passed'] else 1)
