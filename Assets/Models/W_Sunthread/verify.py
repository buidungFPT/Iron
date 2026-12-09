import bpy,os,json,math
from mathutils import Vector
R=os.path.dirname(os.path.abspath(__file__))
bpy.ops.wm.open_mainfile(filepath=R+'/W_Sunthread.blend')
m=bpy.data.objects['SM_W_Sunthread']; b=m.data.materials[0].node_tree.nodes.get('Principled BSDF'); nt=m.data.materials[0].node_tree
shader={s:bool(b.inputs[s].is_linked) for s in ['Base Color','Normal','Roughness','Metallic','Emission Color']}
normal_opengl=b.inputs['Normal'].links[0].from_node.type=='NORMAL_MAP'
orm_channels={s:b.inputs[s].links[0].from_socket.name for s in ['Roughness','Metallic']}
images={n.image.name:list(n.image.size) for n in nt.nodes if n.type=='TEX_IMAGE' and n.image}
meta=json.load(open(R+'/build_metadata.json'))
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=R+'/SM_W_Sunthread.fbx')
meshes=[o for o in bpy.context.scene.objects if o.type=='MESH'];m=meshes[0];m.data.calc_loop_triangles();verts=[m.matrix_world@v.co for v in m.data.vertices];lo=[min(v[i] for v in verts) for i in range(3)];hi=[max(v[i] for v in verts) for i in range(3)];dims=[hi[i]-lo[i] for i in range(3)];sock=bpy.data.objects.get('SOCKET_Muzzle');dist=abs(sock.matrix_world.translation.x-hi[0]) if sock else 999
checks={'single_uv_atlas':len(m.data.uv_layers)==1,'single_mesh':len(meshes)==1,'triangle_budget':6000<=len(m.data.loop_triangles)<=20000,'dimensions':1.3<=dims[0]<=1.7 and dims[1]<=.42 and dims[2]<=.48,'min_x':lo[0]>=-.005,'origin':m.matrix_world.translation.length<.005,'socket':bool(sock and sock.parent==m and dist<=.01),'slots':len(m.data.materials)<=3,'shader':all(shader.values()) and normal_opengl,'orm_channels':orm_channels=={'Roughness':'Green','Metallic':'Blue'},'atlas_2048':len(images)==4 and all(s==[2048,2048] for s in images.values()),'source_geometry':all(v>0 for v in meta['source_faces'].values()),'orm_channel_validation':max(meta['orm_channel_max_error'])<.001}
r={'uv_layers':[u.name for u in m.data.uv_layers],'checks':checks,'bbox':{'min':lo,'max':hi,'size_m':dims},'triangles':len(m.data.loop_triangles),'slots':len(m.data.materials),'texture_connected':shader,'texture_sizes':images,'normal_opengl':normal_opengl,'orm_channels':orm_channels,'socket_to_max_x':dist,'socket_parent':sock.parent.name if sock and sock.parent else None,'source':meta}
json.dump(r,open(R+'/verification.json','w'),indent=2);print(json.dumps(r),flush=True)
# Independently decode saved PNG channels, rather than trusting packing metadata.
import numpy as np
packed=bpy.data.images.load(R+'/textures/T_W_Sunthread_ORM.png',check_existing=False);packed.colorspace_settings.name='Non-Color';a=np.array(packed.pixels[:]).reshape(-1,4);errors=[]
for i,name in enumerate(['_AO','_Rough','_Metal']):
 im=bpy.data.images.load(R+'/textures/'+name+'.png',check_existing=False);im.colorspace_settings.name='Non-Color';ref=np.array(im.pixels[:]).reshape(-1,4);errors.append(float(np.max(np.abs(a[:,i]-ref[:,0]))))
r['orm_png_channel_max_error']=errors;checks['orm_png_channels']=max(errors)<.005
json.dump(r,open(R+'/verification.json','w'),indent=2)
code=0 if all(checks.values()) else 1
os._exit(code)
