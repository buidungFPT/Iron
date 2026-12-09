"""UE 5.4 Python commandlet: import downloaded models under /Game/Models.
Run after prepare_models.py and convert_models.py. Existing healthy meshes are preserved; generated materials are rebuilt.
"""
from pathlib import Path
import json
import re
import traceback
import unreal

ROOT = Path(unreal.Paths.project_dir()).resolve()
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
LIB = unreal.EditorAssetLibrary
REPORT = []

def save(asset):
    # Commandlets must save packages directly: checkout-based EditorAssetLibrary
    # saves can fail in a workspace whose revision-control metadata is unavailable.
    assert unreal.EditorLoadingAndSavingUtils.save_packages([asset.get_outer()], False), asset.get_path_name()


def clean(name):
    return re.sub(r'[^A-Za-z0-9_]', '_', name)

def task_for(filename, dest, name=None, options=None, replace=False):
    task = unreal.AssetImportTask()
    task.filename = str(filename)
    task.destination_path = dest
    if name:
        task.destination_name = name
    task.automated = True
    task.save = True
    task.replace_existing = replace
    if options:
        task.options = options
    TOOLS.import_asset_tasks([task])
    return [unreal.load_asset(p) for p in task.imported_object_paths]

def make_material(dest, prefix, maps, color=None):
    name = 'M_' + clean(prefix)
    path = dest + '/Materials/' + name
    mat = (unreal.load_asset(path) if LIB.does_asset_exist(path) else
           TOOLS.create_asset(name, dest + '/Materials', unreal.Material, unreal.MaterialFactoryNew()))
    edit = unreal.MaterialEditingLibrary
    edit.delete_all_material_expressions(mat)
    edit.set_material_usage(mat, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    for suffix, prop in [('D', unreal.MaterialProperty.MP_BASE_COLOR),
                         ('N', unreal.MaterialProperty.MP_NORMAL),
                         ('E', unreal.MaterialProperty.MP_EMISSIVE_COLOR)]:
        tex = maps.get(suffix)
        if not tex:
            continue
        node = edit.create_material_expression(mat, unreal.MaterialExpressionTextureSample)
        node.texture = tex
        node.sampler_type = (unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL if suffix == 'N'
                             else unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
        edit.connect_material_property(node, 'RGB', prop)
    if 'D' not in maps and color:
        node = edit.create_material_expression(mat, unreal.MaterialExpressionConstant3Vector)
        node.set_editor_property('constant', unreal.LinearColor(*color))
        edit.connect_material_property(node, '', unreal.MaterialProperty.MP_BASE_COLOR)
    # Source _S and _MNAO packing is not documented: preserve those textures,
    # use a neutral roughness instead of guessing channel interpretation.
    node = edit.create_material_expression(mat, unreal.MaterialExpressionConstant)
    node.set_editor_property('r', 0.65)
    edit.connect_material_property(node, '', unreal.MaterialProperty.MP_ROUGHNESS)
    edit.recompile_material(mat)
    save(mat)
    return mat

for folder in sorted((ROOT / 'MODEL 3D' / 'Extracted').iterdir()):
    row = {'package': folder.name, 'meshes': [], 'textures': [], 'materials': [], 'warnings': []}
    REPORT.append(row)
    try:
        dest = '/Game/Models/' + clean(folder.name)
        # Prefer the standalone textures supplied by the author; nested variants remain available in source.
        textures = sorted((folder / 'textures').glob('*.png'))
        if not textures:
            textures = sorted(folder.rglob('*.png'))
        groups = {}
        for source in textures:
            name = 'T_' + clean(source.stem)
            path = dest + '/Textures/' + name
            assets = [unreal.load_asset(path)] if LIB.does_asset_exist(path) else task_for(source, dest + '/Textures', name)
            tex = next((a for a in assets if isinstance(a, unreal.Texture2D)), None)
            if not tex:
                row['warnings'].append('Texture failed: ' + source.name)
                continue
            row['textures'].append(tex.get_path_name())
            match = re.match(r'(.+)_([DENS])$', source.stem, re.I)
            if match:
                prefix, suffix = match.groups()
                suffix = suffix.upper()
                if suffix == 'N':
                    tex.set_editor_property('compression_settings', unreal.TextureCompressionSettings.TC_NORMALMAP)
                    tex.set_editor_property('srgb', False)
                    save(tex)
                elif suffix == 'S':
                    tex.set_editor_property('srgb', False)
                    save(tex)
                groups.setdefault(prefix.lower(), {})[suffix] = tex
        materials = {p: make_material(dest, p, maps) for p, maps in groups.items() if 'D' in maps}
        # Converted files retain a manifest of Blender/glTF material-to-image links.
        bindings = {}
        for manifest in (folder / 'converted').glob('*.materials.json'):
            for slot_name, binding in json.loads(manifest.read_text()).items():
                maps = {}
                for channel, filename in binding['textures'].items():
                    if channel == 'N' and 'MNAO' in filename.upper():
                        row['warnings'].append('Packed normal map retained without shader decoding: ' + Path(filename).name)
                        continue
                    name = 'T_' + clean(Path(filename).stem)
                    path = dest + '/Textures/' + name
                    assets = [unreal.load_asset(path)] if LIB.does_asset_exist(path) else task_for(filename, dest + '/Textures', name)
                    tex = next((a for a in assets if isinstance(a, unreal.Texture2D)), None)
                    if tex:
                        if channel == 'N':
                            tex.set_editor_property('compression_settings', unreal.TextureCompressionSettings.TC_NORMALMAP)
                            tex.set_editor_property('srgb', False)
                            save(tex)
                        maps[channel] = tex
                        if tex.get_path_name() not in row['textures']:
                            row['textures'].append(tex.get_path_name())
                bindings[clean(slot_name).lower()] = make_material(dest, 'Source_' + slot_name, maps, binding['color'])
        row['materials'] = [m.get_path_name() for m in list(materials.values()) + list(bindings.values())]
        sources = list((folder / 'converted').glob('*.fbx')) or list(folder.rglob('*.fbx'))
        if not sources:
            raise RuntimeError('No converted FBX available')
        for source in sources:
            # Let the FBX factory determine whether the source has a skeleton.
            existing = [unreal.load_asset(p) for p in LIB.list_assets(dest, recursive=False)
                        if isinstance(unreal.load_asset(p), (unreal.StaticMesh, unreal.SkeletalMesh))]
            missing_skeleton = any(isinstance(a, unreal.SkeletalMesh) and a.get_editor_property('skeleton') is None for a in existing)
            if existing and not missing_skeleton:
                assets = existing
            else:
                options = unreal.FbxImportUI()
                options.set_editor_property('automated_import_should_detect_type', True)
                options.import_mesh = True
                options.import_materials = False
                options.import_textures = False
                options.import_animations = False
                options.create_physics_asset = False
                options.static_mesh_import_data.set_editor_property('combine_meshes', True)
                assets = task_for(source, dest, 'Robot_' + clean(folder.name), options, replace=missing_skeleton)
            meshes = [a for a in assets if isinstance(a, (unreal.StaticMesh, unreal.SkeletalMesh))]
            if not meshes:
                raise RuntimeError('FBX produced no mesh: ' + str(source))
            for mesh in meshes:
                if isinstance(mesh, unreal.SkeletalMesh):
                    skeleton = mesh.get_editor_property('skeleton')
                    assert skeleton is not None, 'Import did not create skeleton'
                    save(skeleton)
                slots = list(mesh.get_editor_property('materials' if isinstance(mesh, unreal.SkeletalMesh) else 'static_materials'))
                for slot in slots:
                    slot_name = str(slot.get_editor_property('material_slot_name')).lower()
                    matches = [(key, mat) for key, mat in materials.items() if re.sub(r'[^a-z0-9]', '', key) in re.sub(r'[^a-z0-9]', '', slot_name) or re.sub(r'[^a-z0-9]', '', slot_name) in re.sub(r'[^a-z0-9]', '', key)]
                    chosen = bindings.get(clean(slot_name).lower())
                    if not chosen:
                        chosen = max(matches, key=lambda item: len(item[0]))[1] if matches else None
                    if not chosen and len(materials) == 1:
                        chosen = next(iter(materials.values()))
                    if chosen:
                        slot.set_editor_property('material_interface', chosen)
                    else:
                        row['warnings'].append('Unmatched material slot: ' + slot_name)
                mesh.set_editor_property('materials' if isinstance(mesh, unreal.SkeletalMesh) else 'static_materials', slots)
                actual_slots = mesh.get_editor_property('materials' if isinstance(mesh, unreal.SkeletalMesh) else 'static_materials')
                assert all(s.get_editor_property('material_interface') is not None and s.get_editor_property('material_interface').get_path_name().startswith(dest) for s in actual_slots), 'Material assignment not applied: ' + mesh.get_path_name()
                save(mesh)
                row['meshes'].append({'path': mesh.get_path_name(), 'type': mesh.get_class().get_name(), 'slots': len(slots)})
        unreal.log('IRONDAWN_IMPORTED ' + json.dumps(row))
    except Exception:
        row['error'] = traceback.format_exc()
        unreal.log_error(row['error'])
    report_path = ROOT / 'docs/work/model-import/result.json'
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(REPORT, indent=2, ensure_ascii=False))
if any('error' in row for row in REPORT):
    raise RuntimeError('Some model imports failed; see docs/work/model-import/result.json')
