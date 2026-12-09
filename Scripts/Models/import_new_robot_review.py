"""Import only the three new downloads and create a separate inspection level.
Run in UE Python commandlet. Originals and previously imported models stay untouched.
"""
from pathlib import Path
import json
import re
import unreal

ROOT = Path(unreal.Paths.project_dir()).resolve()
OUT = ROOT / 'docs/work/new-robot-review'
OUT.mkdir(parents=True, exist_ok=True)
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
LIB = unreal.EditorAssetLibrary
PACKS = [('catfish-mech-low-poly-animated', 'Catfish Mech'),
         ('le-pink-mech-by-jungle-jim', 'Le Pink Mech'),
         ('yellow-heavy-robot-8k-downloadable', 'Yellow Heavy Robot')]
PROPS = {'BaseColor': unreal.MaterialProperty.MP_BASE_COLOR,
         'Normal': unreal.MaterialProperty.MP_NORMAL,
         'Metallic': unreal.MaterialProperty.MP_METALLIC,
         'Roughness': unreal.MaterialProperty.MP_ROUGHNESS,
         'AO': unreal.MaterialProperty.MP_AMBIENT_OCCLUSION,
         'Emissive': unreal.MaterialProperty.MP_EMISSIVE_COLOR}

def clean(s):
    return re.sub(r'[^A-Za-z0-9_]', '_', s)

def save(a):
    assert unreal.EditorLoadingAndSavingUtils.save_packages([a.get_outer()], False), a.get_path_name()

def import_file(source, dest, name, options=None):
    t = unreal.AssetImportTask()
    t.filename = str(source)
    t.destination_path = dest
    t.destination_name = name
    t.automated = True
    t.save = False
    t.replace_existing = False
    if options:
        t.options = options
    TOOLS.import_asset_tasks([t])
    return [unreal.load_asset(p) for p in t.imported_object_paths]

report = []
for slug, label in PACKS:
    folder = ROOT / 'MODEL 3D/Extracted' / slug
    dest = '/Game/Models/' + clean(slug)
    row = {'package': slug, 'label': label, 'textures': [], 'materials': [], 'meshes': []}
    report.append(row)
    # Only import meaningful PBR textures; original source files keep all channels.
    textures = {}
    for source in sorted((folder / 'textures').iterdir()):
        if source.suffix.lower() not in ('.png', '.jpg', '.jpeg'):
            continue
        stem = source.stem
        suffix = stem.rsplit('_', 1)[-1].lower()
        channel = {'diffuse': 'BaseColor', 'basecolor': 'BaseColor', 'normal': 'Normal',
                   'metallic': 'Metallic', 'roughness': 'Roughness', 'ao': 'AO',
                   'occlusion': 'AO', 'emissive': 'Emissive'}.get(suffix)
        if not channel:
            continue
        name = 'T_' + clean(stem)
        path = dest + '/Textures/' + name
        tex = unreal.load_asset(path) if LIB.does_asset_exist(path) else next(
            (a for a in import_file(source, dest + '/Textures', name) if isinstance(a, unreal.Texture2D)), None)
        assert tex, str(source)
        tex.set_editor_property('srgb', channel in ('BaseColor', 'Emissive'))
        tex.set_editor_property('compression_settings',
            unreal.TextureCompressionSettings.TC_NORMALMAP if channel == 'Normal' else
            unreal.TextureCompressionSettings.TC_DEFAULT if channel in ('BaseColor', 'Emissive') else
            unreal.TextureCompressionSettings.TC_MASKS)
        save(tex)
        textures[(stem.rsplit('_', 1)[0].lower(), channel)] = tex
        row['textures'].append(tex.get_path_name())
    source = next((folder / 'source').glob('*.fbx'))
    path = dest + '/Robot_' + clean(slug)
    mesh = unreal.load_asset(path) if LIB.does_asset_exist(path) else None
    if not mesh:
        options = unreal.FbxImportUI()
        options.set_editor_property('automated_import_should_detect_type', True)
        options.import_mesh = True
        options.import_materials = False
        options.import_textures = False
        options.import_animations = False
        options.create_physics_asset = False
        options.static_mesh_import_data.set_editor_property('combine_meshes', True)
        meshes = [a for a in import_file(source, dest, 'Robot_' + clean(slug), options)
                  if isinstance(a, (unreal.StaticMesh, unreal.SkeletalMesh))]
        assert len(meshes) == 1, f'{slug}: expected one combined mesh, got {len(meshes)}'
        mesh = meshes[0]
    skeletal = isinstance(mesh, unreal.SkeletalMesh)
    slots_prop = 'materials' if skeletal else 'static_materials'
    slots = list(mesh.get_editor_property(slots_prop))
    bindings = []
    for slot in slots:
        slot_name = str(slot.get_editor_property('material_slot_name'))
        if slug.startswith('catfish'):
            prefix_for = lambda ch: slot_name.lower()
        elif slug.startswith('le-pink'):
            prefix_for = lambda ch: 'mech red by jj_gameasset'
        else:
            prefix_for = lambda ch: ('lp_' if ch in ('BaseColor', 'Normal') else 'lp_non_p_') + slot_name.lower()
        mat_path = dest + '/Materials/M_' + clean(slot_name)
        mat = unreal.load_asset(mat_path) if LIB.does_asset_exist(mat_path) else TOOLS.create_asset(
            'M_' + clean(slot_name), dest + '/Materials', unreal.Material, unreal.MaterialFactoryNew())
        edit = unreal.MaterialEditingLibrary
        edit.delete_all_material_expressions(mat)
        if skeletal:
            edit.set_material_usage(mat, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
        connected = []
        for channel, prop in PROPS.items():
            tex = textures.get((prefix_for(channel), channel))
            if not tex:
                continue
            node = edit.create_material_expression(mat, unreal.MaterialExpressionTextureSample)
            node.texture = tex
            node.sampler_type = (unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL if channel == 'Normal' else
                unreal.MaterialSamplerType.SAMPLERTYPE_COLOR if channel in ('BaseColor', 'Emissive') else
                unreal.MaterialSamplerType.SAMPLERTYPE_MASKS)
            edit.connect_material_property(node, 'RGB' if channel in ('BaseColor','Normal','Emissive') else 'R', prop)
            connected.append(channel)
        if 'BaseColor' not in connected:
            # Catfish includes an untextured generic slot in the source.
            assert slug.startswith('catfish') and slot_name.lower() == 'material', (slug, slot_name, 'missing base color')
            node = edit.create_material_expression(mat, unreal.MaterialExpressionConstant3Vector)
            node.set_editor_property('constant', unreal.LinearColor(.16,.18,.14))
            edit.connect_material_property(node, '', unreal.MaterialProperty.MP_BASE_COLOR)
        if 'Roughness' not in connected:
            node = edit.create_material_expression(mat, unreal.MaterialExpressionConstant)
            node.set_editor_property('r', .55)
            edit.connect_material_property(node, '', unreal.MaterialProperty.MP_ROUGHNESS)
        edit.recompile_material(mat)
        save(mat)
        slot.set_editor_property('material_interface', mat)
        row['materials'].append(mat.get_path_name())
        bindings.append({'slot': slot_name, 'channels': connected})
    mesh.set_editor_property(slots_prop, slots)
    if skeletal:
        assert mesh.get_editor_property('skeleton'), 'Missing skeleton'
        save(mesh.get_editor_property('skeleton'))
    save(mesh)
    row['meshes'].append({'path': mesh.get_path_name(), 'type': mesh.get_class().get_name(), 'bindings': bindings})
    (OUT / 'result.json').write_text(json.dumps(report, indent=2))
    unreal.log('NEW_ROBOT_IMPORTED ' + slug)

# Separate level: intentionally does not modify Arena or the startup configuration.
level_path = '/Game/Maps/NewRobotReview'
assert not LIB.does_asset_exist(level_path), 'Review level already exists; preserve manual edits. Import report saved.'
assert unreal.EditorLevelLibrary.new_level(level_path)
world = unreal.EditorLevelLibrary.get_editor_world()
world.get_world_settings().set_editor_property('default_game_mode', unreal.GameModeBase)

def spawn(cls, p, r=unreal.Rotator()):
    return unreal.EditorLevelLibrary.spawn_actor_from_class(cls, unreal.Vector(*p), r)

cube = unreal.load_asset('/Engine/BasicShapes/Cube.Cube')
paint = unreal.load_asset('/Game/Materials/M_Arena.M_Arena')
floor = spawn(unreal.StaticMeshActor, (0,0,-30))
floor.static_mesh_component.set_static_mesh(cube)
floor.set_actor_scale3d(unreal.Vector(60,60,.6))
floor.static_mesh_component.set_material(0, paint)
floor.set_actor_label('Review Floor')
for i, row in enumerate(report):
    y = (i-1)*1500
    base = spawn(unreal.StaticMeshActor,(0,y,20))
    base.static_mesh_component.set_static_mesh(cube)
    base.set_actor_scale3d(unreal.Vector(11,11,.4))
    base.set_actor_label(row['label'] + ' Platform')
    mesh = unreal.load_asset(row['meshes'][0]['path'])
    skeletal = isinstance(mesh, unreal.SkeletalMesh)
    actor = spawn(unreal.SkeletalMeshActor if skeletal else unreal.StaticMeshActor,(0,y,50))
    component = actor.skeletal_mesh_component if skeletal else actor.static_mesh_component
    if skeletal:
        component.set_skeletal_mesh_asset(mesh)
    else:
        component.set_static_mesh(mesh)
    component.set_collision_enabled(unreal.CollisionEnabled.NO_COLLISION)
    origin, extent = actor.get_actor_bounds(False)
    assert extent.z > 0, row['label'] + ' has empty bounds'
    scale = min(700/(2*extent.z), 950/(2*max(extent.x,extent.y)))
    actor.set_actor_scale3d(unreal.Vector(scale,scale,scale))
    origin, extent = actor.get_actor_bounds(False)
    actor.set_actor_location(unreal.Vector(-origin.x, y-origin.y, 42-(origin.z-extent.z)),False,False)
    actor.set_actor_label(row['label'])
    row['review_actor'] = actor.get_actor_label()
    text = spawn(unreal.TextRenderActor,(-580,y,70),unreal.Rotator(0,180,0))
    text.text_render.set_text(row['label'])
    text.text_render.set_world_size(45)
    text.set_actor_label(row['label'] + ' Label')
    target = unreal.Vector(0,y,390)
    for name, p in [('Front',(-1250,y,600)),('Back',(1250,y,600)),('Detail',(-650,y-350,550))]:
        cam = spawn(unreal.CameraActor,p,unreal.MathLibrary.find_look_at_rotation(unreal.Vector(*p),target))
        cam.set_actor_label(row['label'] + ' - ' + name)
        cam.camera_component.set_field_of_view(55)
light = spawn(unreal.DirectionalLight,(0,0,1500),unreal.Rotator(-45,-35,0))
light.light_component.set_mobility(unreal.ComponentMobility.MOVABLE)
light.light_component.set_intensity(4)
sky = spawn(unreal.SkyLight,(0,0,1000))
sky.light_component.set_mobility(unreal.ComponentMobility.MOVABLE)
sky.light_component.set_editor_property('intensity',1.5)
sky.light_component.set_editor_property('lower_hemisphere_is_black',False)
spawn(unreal.SkyAtmosphere,(0,0,0))
for y in (-1500,0,1500):
    fill = spawn(unreal.PointLight,(-800,y,1000))
    fill.light_component.set_mobility(unreal.ComponentMobility.MOVABLE)
    fill.light_component.set_intensity(15000)
    fill.light_component.set_editor_property('attenuation_radius',2200)
start = spawn(unreal.PlayerStart,(-2000,0,650))
start.set_actor_label('Review Start - Fly with WASD and mouse')
unreal.EditorLevelLibrary.set_level_viewport_camera_info(unreal.Vector(-2900,0,1500),unreal.Rotator(-20,0,0))
assert unreal.EditorLevelLibrary.save_current_level()
(OUT / 'result.json').write_text(json.dumps(report, indent=2))
unreal.log('NEW_ROBOT_REVIEW_SAVED ' + level_path)
