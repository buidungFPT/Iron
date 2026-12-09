"""Reload imported assets in a fresh UE process and verify all meshes/material slots."""
from pathlib import Path
import json
import unreal

root = Path(unreal.Paths.project_dir()).resolve()
report = json.loads((root / 'docs/work/model-import/result.json').read_text())
assert len(report) == 16, f'Expected 16 model packages, got {len(report)}'
summary = {'packages': len(report), 'static_meshes': 0, 'skeletal_meshes': 0,
           'textures': 0, 'materials': 0, 'material_slots': 0, 'errors': []}
for row in report:
    try:
        assert not row.get('error'), row.get('error')
        assert row['meshes'], f"No meshes: {row['package']}"
        for item in row['meshes']:
            mesh = unreal.load_asset(item['path'])
            assert isinstance(mesh, (unreal.StaticMesh, unreal.SkeletalMesh)), item['path']
            skeletal = isinstance(mesh, unreal.SkeletalMesh)
            summary['skeletal_meshes' if skeletal else 'static_meshes'] += 1
            if skeletal:
                assert mesh.get_editor_property('skeleton') is not None, 'Missing skeleton: ' + item['path']
            slots = mesh.get_editor_property('materials' if skeletal else 'static_materials')
            assert slots, 'No material slots: ' + item['path']
            for slot in slots:
                mat = slot.get_editor_property('material_interface')
                assert mat is not None and mat.get_path_name().startswith('/Game/Models/'), 'Missing project material: ' + item['path']
                summary['material_slots'] += 1
            package_file = root / 'Content' / (item['path'].split('.')[0].removeprefix('/Game/') + '.uasset')
            assert package_file.is_file() and package_file.stat().st_size > 0, str(package_file)
        for path in row['textures']:
            assert isinstance(unreal.load_asset(path), unreal.Texture2D), path
            summary['textures'] += 1
        for path in row['materials']:
            material = unreal.load_asset(path)
            assert isinstance(material, unreal.Material), path
            assert unreal.MaterialEditingLibrary.get_num_material_expressions(material) > 0, 'Empty shader: ' + path
            assert unreal.MaterialEditingLibrary.get_material_property_input_node(material, unreal.MaterialProperty.MP_BASE_COLOR) is not None, 'Missing base color: ' + path
            summary['materials'] += 1
    except Exception as exc:
        summary['errors'].append(row['package'] + ': ' + str(exc))
(root / 'docs/work/model-import/verification.json').write_text(json.dumps(summary, indent=2))
unreal.log('IRONDAWN_MODEL_VERIFICATION ' + json.dumps(summary))
assert not summary['errors'], str(summary['errors'])
