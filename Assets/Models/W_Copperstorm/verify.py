import bpy, os, json, math
from mathutils import Vector
ROOT=os.path.dirname(os.path.abspath(__file__))
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=ROOT+'/SM_W_Copperstorm.fbx',use_custom_normals=True)
meshes=[o for o in bpy.context.scene.objects if o.type=='MESH'];o=meshes[0]
v=[o.matrix_world@x.co for x in o.data.vertices];mn=[min(x[i] for x in v) for i in range(3)];mx=[max(x[i] for x in v) for i in range(3)];dim=[mx[i]-mn[i] for i in range(3)]
socket=bpy.data.objects.get('SOCKET_Muzzle');gap=abs(socket.matrix_world.translation.x-mx[0]) if socket else 999
stats=json.load(open(ROOT+'/build_stats.json'));tri=sum(len(p.vertices)-2 for p in o.data.polygons)
# FBX cannot convey Blender node chains fully: verify the saved authoring scene too.
fbx_textures=[n.image.name for m in o.data.materials if m and m.use_nodes for n in m.node_tree.nodes if n.type=='TEX_IMAGE' and n.image]
fbx_result={'mesh_count':len(meshes),'bbox_min':mn,'bbox_max':mx,'dimensions_m':dim,'triangles':tri,'material_slots':len(o.data.materials),'socket_distance_to_max_x_m':gap,'socket_parent':socket.parent.name if socket and socket.parent else None,'texture_images':fbx_textures}
bpy.ops.wm.open_mainfile(filepath=ROOT+'/W_Copperstorm.blend')
o=bpy.data.objects['SM_W_Copperstorm'];m=o.data.materials[0];n=m.node_tree.nodes;p=n.get('Principled BSDF')
textures={t.image.name:{'exists':os.path.isfile(bpy.path.abspath(t.image.filepath)),'linked':any(s.is_linked for s in t.outputs),'size':list(t.image.size)} for t in n if t.type=='TEX_IMAGE' and t.image}
checks={'one_mesh':fbx_result['mesh_count']==1,'min_x':mn[0]>=-.005,'length':1.3<=dim[0]<=1.7,'width':dim[1]<=.42,'height':dim[2]<=.48,'triangle_budget':6000<=tri<=20000,'slots':fbx_result['material_slots']<=3,'socket':gap<=.01 and fbx_result['socket_parent']=='SM_W_Copperstorm','textures':len(textures)==3 and all(t['exists'] and t['linked'] and t['size']==[2048,2048] for t in textures.values()),'shader_connections':all(p.inputs[k].is_linked for k in ['Base Color','Normal','Roughness','Metallic']),'renders':all(os.path.isfile(ROOT+'/'+s+'.png') for s in ['preview','preview_side','preview_back','preview_512'])}
result={'status':'PASS' if all(checks.values()) else 'CHƯA ĐẠT','checks':checks,'fbx_import':fbx_result,'build_stats':stats,'authoring_textures':textures,'normal_convention':'OpenGL +Y','uv_margin':.004}
json.dump(result,open(ROOT+'/verification.json','w'),indent=2,ensure_ascii=False)
print(json.dumps(result,ensure_ascii=False),flush=True)
import os; os._exit(0 if all(checks.values()) else 1)
