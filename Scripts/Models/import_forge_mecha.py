"""UE 5.4 Python commandlet: import the seven FORGE mecha GLBs (CC0) with their baked animations.
Source: MODEL 3D/forge-mecha/*.glb (copied from the atlas-09 repo, commit in SOURCE_COMMIT.txt).
Each GLB goes through Interchange glTF into /Game/Models/forge_mecha/<slug>:
SkeletalMesh + Skeleton + one AnimSequence per clip + materials/textures.
Existing folders are skipped so manual edits are preserved; delete a folder to reimport it.
"""
from pathlib import Path
import json
import re
import unreal

ROOT = Path(unreal.Paths.project_dir()).resolve()
SRC = ROOT / 'MODEL 3D/forge-mecha'
OUT = ROOT / 'docs/work/forge-mecha-import'
OUT.mkdir(parents=True, exist_ok=True)
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
LIB = unreal.EditorAssetLibrary
REG = unreal.AssetRegistryHelpers.get_asset_registry()


def assets_under(path):
    found = {}
    for data in REG.get_assets_by_path(path, recursive=True):
        found.setdefault(str(data.asset_class_path.asset_name), []).append(str(data.package_name))
    return found


report = []
for glb in sorted(SRC.glob('*.glb')):
    slug = glb.stem.replace('-', '_')
    dest = '/Game/Models/forge_mecha/' + slug
    row = {'source': str(glb), 'dest': dest}
    if not LIB.does_directory_exist(dest) or not LIB.list_assets(dest, recursive=True):
        task = unreal.AssetImportTask()
        task.filename = str(glb)
        task.destination_path = dest
        task.automated = True
        task.save = True
        task.replace_existing = False
        TOOLS.import_asset_tasks([task])
        row['imported'] = [str(p) for p in task.imported_object_paths]
    else:
        row['skipped_existing'] = True
    REG.scan_paths_synchronous([dest], True)
    # Project naming: mesh as Robot_<slug>; ASCII-only names (source materials contain em dashes).
    renames = []
    for cls, paths in assets_under(dest).items():
        for path in paths:
            name = path.rsplit('/', 1)[1]
            new = 'Robot_' + slug if cls == 'SkeletalMesh' else re.sub(r'_+', '_', re.sub(r'[^A-Za-z0-9_]', '_', name)).strip('_')
            if new != name:
                renames.append(unreal.AssetRenameData(unreal.load_asset(path), dest, new))
    if renames:
        assert TOOLS.rename_assets(renames), slug + ': rename failed'
        REG.scan_paths_synchronous([dest], True)
        redirectors = [unreal.load_asset(p) for p in assets_under(dest).get('ObjectRedirector', [])]
        if redirectors:
            TOOLS.fixup_referencers(redirectors)
    REG.scan_paths_synchronous([dest], True)
    row['assets'] = {k: v for k, v in assets_under(dest).items() if k != 'ObjectRedirector'}
    assert not assets_under(dest).get('ObjectRedirector'), slug + ': redirectors left'
    unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
    report.append(row)
    (OUT / 'result.json').write_text(json.dumps(report, indent=2))
    unreal.log('FORGE_IMPORTED ' + slug + ' ' + json.dumps({k: len(v) for k, v in row['assets'].items()}))
