"""Run UE Python commandlet after generate.py. Only touches /Game/Weapons/Original."""
from pathlib import Path
import json, unreal
ROOT=Path(unreal.Paths.project_dir()).resolve();DEST='/Game/Weapons/Original'
tools=unreal.AssetToolsHelpers.get_asset_tools()
def save(a):
 assert unreal.EditorLoadingAndSavingUtils.save_packages([a.get_outer()],False),a.get_name()
def material(name,color,emissive=False):
 a=unreal.load_asset(DEST+'/'+name)
 if not a:a=tools.create_asset(name,DEST,unreal.Material,unreal.MaterialFactoryNew())
 e=unreal.MaterialEditingLibrary;e.delete_all_material_expressions(a)
 v=e.create_material_expression(a,unreal.MaterialExpressionConstant3Vector);v.constant=unreal.LinearColor(*color)
 e.connect_material_property(v,'',unreal.MaterialProperty.MP_BASE_COLOR)
 if emissive:e.connect_material_property(v,'',unreal.MaterialProperty.MP_EMISSIVE_COLOR)
 r=e.create_material_expression(a,unreal.MaterialExpressionConstant);r.r=.38;e.connect_material_property(r,'',unreal.MaterialProperty.MP_ROUGHNESS)
 e.recompile_material(a);save(a);return a
hull=material('M_OriginalHull',(.055,.09,.13,1));accent=material('M_OriginalAccent',(.035,.65,.95,1),True)
opts=unreal.FbxImportUI();opts.import_mesh=True;opts.import_materials=False;opts.import_textures=False;opts.import_as_skeletal=False;opts.mesh_type_to_import=unreal.FBXImportType.FBXIT_STATIC_MESH
s=opts.static_mesh_import_data;s.combine_meshes=True;s.auto_generate_collision=False;s.import_uniform_scale=1.0
report=[]
for i in range(300):
 name=f'SM_W{i:03}';task=unreal.AssetImportTask();task.filename=str(ROOT/'Scripts/Arsenal/Generated'/(name+'.fbx'));task.destination_path=DEST;task.destination_name=name;task.automated=True;task.replace_existing=True;task.save=False;task.options=opts;tools.import_asset_tasks([task])
 mesh=unreal.load_asset(DEST+'/'+name);assert isinstance(mesh,unreal.StaticMesh),name
 for slot,mat in enumerate(mesh.static_materials):mesh.set_material(slot,accent if 'Accent' in str(mat.material_slot_name) else hull)
 mesh.set_editor_property('has_navigation_data',False)
 body=mesh.get_editor_property('body_setup')
 if body:body.set_editor_property('collision_trace_flag',unreal.CollisionTraceFlag.CTF_USE_SIMPLE_AS_COMPLEX)
 save(mesh);report.append(mesh.get_path_name())
(ROOT/'docs/work/original-arsenal/models-import.json').write_text(json.dumps(report,indent=2));print('ARSENAL_IMPORT_OK',len(report))
