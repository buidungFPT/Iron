import bpy,os,json,sys,math
R=os.path.dirname(os.path.abspath(__file__))
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=R+'/SM_W_Stillwatch.fbx')
meshes=[o for o in bpy.context.scene.objects if o.type=='MESH'];o=meshes[0];bpy.context.view_layer.update();v=[o.matrix_world@x.co for x in o.data.vertices];lo=[min(x[i] for x in v) for i in range(3)];hi=[max(x[i] for x in v) for i in range(3)];dims=[hi[i]-lo[i] for i in range(3)];tris=sum(len(p.vertices)-2 for p in o.data.polygons);sock=bpy.data.objects.get('SOCKET_Muzzle');dist=abs(sock.matrix_world.translation.x-hi[0]) if sock else 999
checks={'one_mesh':len(meshes)==1,'min_x':lo[0]>=-.005,'length':1.3<=dims[0]<=1.7,'width':dims[1]<=.42,'height':dims[2]<=.48,'triangles':6000<=tris<=20000,'slots':len(o.data.materials)<=3,'socket':dist<=.01,'origin':o.matrix_world.translation.length<=.005}
used={v for p in o.data.polygons for v in p.vertices};loose=len(o.data.vertices)-len(used);keys=[tuple(sorted(p.vertices)) for p in o.data.polygons];duplicates=len(keys)-len(set(keys));checks['no_loose_vertices']=loose==0;checks['no_duplicate_faces']=duplicates==0
out={'loose_vertices':loose,'duplicate_faces':duplicates,'bbox':{'min':lo,'max':hi},'dimensions':dims,'triangles':tris,'material_slots':len(o.data.materials),'socket_to_max_x':dist,'checks':checks}
# FBX does not serialize custom ORM graph; check authored blend graph separately.
bpy.ops.wm.open_mainfile(filepath=R+'/W_Stillwatch.blend');o=bpy.data.objects['SM_W_Stillwatch'];connections={}
for m in o.data.materials:
 for n in m.node_tree.nodes:
  if n.type=='TEX_IMAGE' and n.image:connections[os.path.splitext(os.path.basename(n.image.filepath))[0]]={'linked':any(s.is_linked for s in n.outputs),'size':list(n.image.size)}
out['blend_texture_connections']=connections;checks['textures']=all(connections.get('T_W_Stillwatch_'+k,{}).get('linked',False) and connections['T_W_Stillwatch_'+k]['size']==[2048,2048] for k in ['BaseColor','Normal','ORM','Emissive'])
with open(R+'/verification.json','w') as f:json.dump(out,f,indent=2)
print(json.dumps(out),flush=True)
code=0 if all(checks.values()) else 1
os._exit(code)
