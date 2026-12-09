"""UE Python commandlet. Import only the additive Scorpion walking skin."""
from pathlib import Path
import json
import unreal

root = Path(unreal.Paths.project_dir()).resolve()
path = '/Game/Models/wr_scorpion/Walking/Robot_ScorpionWalking'
options = unreal.FbxImportUI()
options.automated_import_should_detect_type = False
options.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
options.import_as_skeletal = True
options.import_mesh = True
options.import_materials = False
options.import_textures = False
options.import_animations = False
options.create_physics_asset = False
task = unreal.AssetImportTask()
task.filename = str(root / 'MODEL 3D/Extracted/wr-scorpion/converted/scorpion_walking.fbx')
task.destination_path = '/Game/Models/wr_scorpion/Walking'
task.destination_name = 'Robot_ScorpionWalking'
task.automated = True
task.replace_existing = True
task.save = True
task.options = options
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
mesh = unreal.load_asset(path)
assert isinstance(mesh, unreal.SkeletalMesh), 'Walking skin import failed'
material = unreal.load_asset('/Game/Models/wr_scorpion/Materials/M_standard59')
assert material is not None
slots = list(mesh.get_editor_property('materials'))
for slot in slots:
    slot.set_editor_property('material_interface', material)
mesh.set_editor_property('materials', slots)
assert unreal.EditorLoadingAndSavingUtils.save_packages([mesh.get_outer(), mesh.skeleton.get_outer()], False)
component = unreal.PoseableMeshComponent()
component.set_skinned_asset_and_update(mesh)
bones = [str(component.get_bone_name(i)) for i in range(component.get_num_bones())]
for name in ['B', 'Head'] + [f'L{i}-{side}' for side in ['L', 'R'] for i in range(1, 5)]:
    assert name in bones, (name, bones)
(root / 'docs/work/scorpion-walking/import.json').write_text(json.dumps({
    'mesh': mesh.get_path_name(), 'bones': bones,
    'materials': [s.material_interface.get_path_name() for s in slots]}, indent=2))
