"""UE 5.4 Python commandlet: import Assets/UI/RobotCards/*.png (from render_robot_cards.py)
as UI textures /Game/UI/RobotCards/T_Card_<name>. Re-running replaces them."""
from pathlib import Path
import unreal

ROOT = Path(unreal.Paths.project_dir()).resolve()
SRC = ROOT / 'Assets/UI/RobotCards'
DEST = '/Game/UI/RobotCards'
tasks = []
for png in sorted(SRC.glob('*.png')):
    task = unreal.AssetImportTask()
    task.filename = str(png)
    task.destination_path = DEST
    task.destination_name = f'T_Card_{png.stem}'
    task.automated = True
    task.replace_existing = True
    task.save = False
    tasks.append(task)
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
# imported_object_paths stays empty with Interchange, so load by the known names.
for task in tasks:
    path = f'{DEST}/{task.destination_name}'
    tex = unreal.load_asset(path)
    if tex:
        tex.set_editor_property('compression_settings', unreal.TextureCompressionSettings.TC_EDITOR_ICON)
        tex.set_editor_property('mip_gen_settings', unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
        tex.set_editor_property('lod_group', unreal.TextureGroup.TEXTUREGROUP_UI)
        tex.set_editor_property('never_stream', True)
        tex.set_editor_property('srgb', True)
        unreal.EditorAssetLibrary.save_loaded_asset(tex, only_if_is_dirty=False)
        unreal.log_warning(f'IMPORTED_CARD {path}')
