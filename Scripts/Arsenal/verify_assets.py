from pathlib import Path
import unreal,json
root=Path(unreal.Paths.project_dir()).resolve();rows=[]
for i in range(300):
 a=unreal.load_asset(f'/Game/Weapons/Original/SM_W{i:03}');assert isinstance(a,unreal.StaticMesh),i
 b=a.get_bounds();extent=b.box_extent;assert extent.x>20 and extent.y>5 and extent.z>5,(i,extent)
 assert len(a.static_materials)==2,(i,len(a.static_materials))
 assert not a.get_editor_property('has_navigation_data'),i
 rows.append(dict(id=i,path=a.get_path_name(),extent=[extent.x,extent.y,extent.z]))
(root/'docs/work/original-arsenal/models-verified.json').write_text(json.dumps(rows,indent=2));print('ARSENAL_VERIFY_OK',len(rows))
