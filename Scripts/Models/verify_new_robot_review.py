"""Verify the three saved meshes, PBR materials, textures and review map in a fresh UE process."""
from pathlib import Path
import json
import unreal
root = Path(unreal.Paths.project_dir()).resolve()
out = root / 'docs/work/new-robot-review'
rows = json.loads((out / 'result.json').read_text())
assert len(rows) == 3
result = {'models': [], 'errors': []}
for row in rows:
    try:
        assert len(row['meshes']) == 1
        mesh = unreal.load_asset(row['meshes'][0]['path'])
        assert isinstance(mesh,(unreal.StaticMesh,unreal.SkeletalMesh))
        skeletal = isinstance(mesh,unreal.SkeletalMesh)
        if skeletal:
            assert mesh.get_editor_property('skeleton') is not None
        slots = mesh.get_editor_property('materials' if skeletal else 'static_materials')
        assert slots
        for slot in slots:
            mat = slot.get_editor_property('material_interface')
            assert mat and mat.get_path_name() in row['materials']
            assert unreal.MaterialEditingLibrary.get_material_property_input_node(mat,unreal.MaterialProperty.MP_BASE_COLOR)
        dims = []
        for path in row['textures']:
            tex = unreal.load_asset(path)
            assert isinstance(tex,unreal.Texture2D)
            dims.append([tex.blueprint_get_size_x(),tex.blueprint_get_size_y()])
        result['models'].append({'name':row['label'],'type':mesh.get_class().get_name(),
            'slots':len(slots),'textures':len(dims),'largest_texture':max(dims),
            'animation_imported':False})
    except Exception as e:
        result['errors'].append(row['label']+': '+str(e))
assert unreal.EditorLevelLibrary.load_level('/Game/Maps/NewRobotReview')
actors = unreal.EditorLevelLibrary.get_all_level_actors()
labels = [a.get_actor_label() for a in actors]
for row in rows:
    assert row['label'] in labels
result['cameras'] = sum(isinstance(a,unreal.CameraActor) for a in actors)
assert result['cameras'] == 9
world = unreal.EditorLevelLibrary.get_editor_world()
assert world.get_world_settings().get_editor_property('default_game_mode') == unreal.GameModeBase.static_class()
result['map'] = '/Game/Maps/NewRobotReview'
(out / 'verification.json').write_text(json.dumps(result,indent=2))
unreal.log('NEW_ROBOT_VERIFIED '+json.dumps(result))
assert not result['errors'],str(result['errors'])
