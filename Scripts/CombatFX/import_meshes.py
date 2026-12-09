from pathlib import Path
import json, unreal
ROOT=Path(unreal.Paths.project_dir()).resolve(); DEST='/Game/CombatFX/Meshes'; tools=unreal.AssetToolsHelpers.get_asset_tools(); report=[]
for p in sorted((ROOT/'Scripts/CombatFX/Generated/Meshes').glob('*.fbx')):
 o=unreal.FbxImportUI(); o.import_mesh=True; o.import_materials=False; o.import_textures=False; o.import_as_skeletal=False; o.mesh_type_to_import=unreal.FBXImportType.FBXIT_STATIC_MESH; o.static_mesh_import_data.combine_meshes=True; o.static_mesh_import_data.auto_generate_collision=False
 task=unreal.AssetImportTask(); task.filename=str(p); task.destination_path=DEST; task.destination_name=p.stem; task.automated=True; task.replace_existing=True; task.options=o; task.save=True; tools.import_asset_tasks([task])
 mesh=unreal.load_asset(f'{DEST}/{p.stem}'); mesh.set_editor_property('has_navigation_data',False); mesh.set_editor_property('nanite_settings',unreal.NaniteSettings())
 body=mesh.get_editor_property('body_setup')
 if body: body.set_editor_property('agg_geom',unreal.KAggregateGeom())
 unreal.EditorLoadingAndSavingUtils.save_packages([mesh.get_outer()],False); report.append(mesh.get_path_name())
(ROOT/'docs/work/combat-fx-assets/lane-8/meshes-import.json').write_text(json.dumps(report,indent=2))
print('FX_MESHES_OK',len(report))
