import bpy,sys,json,os
p=sys.argv[-1]
try:
 if p.lower().endswith('.blend'): bpy.ops.wm.open_mainfile(filepath=p,load_ui=False)
 elif p.lower().endswith('.fbx'): bpy.ops.import_scene.fbx(filepath=p,use_anim=True)
 elif p.lower().endswith(('.gltf','.glb')): bpy.ops.import_scene.gltf(filepath=p)
 out={'file':p,'objects':[],'actions':[a.name for a in bpy.data.actions]}
 for o in bpy.context.scene.objects:
  if o.type in {'ARMATURE','MESH'}:
   x={'name':o.name,'type':o.type}
   if o.type=='ARMATURE':
    x['bones']=[{'name':b.name,'parent':b.parent.name if b.parent else None} for b in o.data.bones]
   else:
    x['verts']=len(o.data.vertices); x['tris']=sum(len(poly.vertices)-2 for poly in o.data.polygons); x['armature_modifiers']=[m.object.name for m in o.modifiers if m.type=='ARMATURE' and m.object]
   out['objects'].append(x)
 print(json.dumps(out))
except Exception as e: print(json.dumps({'file':p,'error':repr(e)}))
