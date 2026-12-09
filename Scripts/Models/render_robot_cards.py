"""Render deploy-card portraits of the match robots.

blender -b -noaudio --factory-startup --python Scripts/Models/render_robot_cards.py [-- name ...]
Writes Assets/UI/RobotCards/<name>.png (transparent, 320x400).
"""
from pathlib import Path
import math
import sys

import bpy
from mathutils import Vector

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'MODEL 3D'
OUT = ROOT / 'Assets' / 'UI' / 'RobotCards'

# name -> (source file, texture folder for relinking, yaw in degrees so the robot faces the camera)
ROBOTS = {
    'scorpion': (SRC / 'Extracted/wr-scorpion/converted/scorpion_walking.fbx', SRC / 'Extracted/wr-scorpion', 0.0),
    'ronin': (SRC / 'forge-mecha/ronin-04.glb', None, 0.0),
    'fenrir': (SRC / 'Extracted/cryptic-fenrir-rig/source/CrypticFenrirRig/CrypticFenrirRigged.blend', SRC / 'Extracted/cryptic-fenrir-rig', 0.0),
    'titan': (SRC / 'Extracted/wr-titans-kid/source/[WR TITANS] Kid.fbx', SRC / 'Extracted/wr-titans-kid', 0.0),
}


def load(source: Path):
    if source.suffix == '.blend':
        bpy.ops.wm.open_mainfile(filepath=str(source), load_ui=False)
        for obj in list(bpy.data.objects):
            if obj.type in {'CAMERA', 'LIGHT'}:
                bpy.data.objects.remove(obj)
    else:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        if source.suffix == '.glb':
            bpy.ops.import_scene.gltf(filepath=str(source))
        else:
            bpy.ops.import_scene.fbx(filepath=str(source))


def relink(folder: Path | None):
    if not folder:
        return
    images = {p.name.lower(): p for p in folder.rglob('*') if p.suffix.lower() in {'.png', '.jpg', '.tga'}}
    for img in bpy.data.images:
        name = bpy.path.abspath(img.filepath).replace('\\', '/').split('/')[-1].lower()
        if name in images:
            img.filepath = str(images[name])
            img.reload()
    # Materials without a linked base-colour image get the folder's *_D diffuse map.
    diffuse = [p for n, p in images.items() if n.endswith('_d.png')]
    if not diffuse:
        return
    tex = bpy.data.images.load(str(diffuse[0]), check_existing=True)
    for mat in bpy.data.materials:
        if not mat.use_nodes:
            continue
        bsdf = next((n for n in mat.node_tree.nodes if n.type == 'BSDF_PRINCIPLED'), None)
        if bsdf and not bsdf.inputs['Base Color'].is_linked:
            node = mat.node_tree.nodes.new('ShaderNodeTexImage')
            node.image = tex
            mat.node_tree.links.new(node.outputs['Color'], bsdf.inputs['Base Color'])


def bounds():
    lo = Vector((1e9, 1e9, 1e9))
    hi = Vector((-1e9, -1e9, -1e9))
    deps = bpy.context.evaluated_depsgraph_get()
    for obj in bpy.context.scene.objects:
        if obj.type != 'MESH' or obj.hide_render:
            continue
        ev = obj.evaluated_get(deps)
        for corner in ev.bound_box:
            w = ev.matrix_world @ Vector(corner)
            lo = Vector(map(min, lo, w))
            hi = Vector(map(max, hi, w))
    return lo, hi


def render(name: str, source: Path, folder: Path | None, yaw: float):
    load(source)
    relink(folder)
    scene = bpy.context.scene
    lo, hi = bounds()
    center = (lo + hi) / 2
    size = hi - lo
    height = size.z
    radius = max(size.x, size.y, size.z)

    # Camera: 3/4 front view (robot front assumed -Y like Blender's front view), slightly above.
    cam_data = bpy.data.cameras.new('CardCam')
    cam_data.type = 'ORTHO'
    cam_data.ortho_scale = max(height * 1.3, radius * 1.1)
    cam = bpy.data.objects.new('CardCam', cam_data)
    scene.collection.objects.link(cam)
    angle = math.radians(-35 + yaw)
    dist = radius * 4
    cam.location = center + Vector((math.sin(angle) * dist, -math.cos(angle) * dist, height * 0.35 + dist * 0.15))
    cam.rotation_euler = (center - cam.location).to_track_quat('-Z', 'Y').to_euler()
    scene.camera = cam

    for loc, energy in (((1, -1, 1.5), 4.0), ((-1.5, -0.5, 0.8), 1.5), ((0, 1.5, 1.2), 2.5)):
        light = bpy.data.objects.new('Key', bpy.data.lights.new('Key', 'SUN'))
        light.data.energy = energy
        scene.collection.objects.link(light)
        light.rotation_euler = (center - (center + Vector(loc) * radius)).to_track_quat('-Z', 'Y').to_euler()
    if scene.world is None:
        scene.world = bpy.data.worlds.new('World')
    scene.world.use_nodes = True
    bg = scene.world.node_tree.nodes.get('Background')
    if bg:
        bg.inputs['Color'].default_value = (0.35, 0.4, 0.45, 1)
        bg.inputs['Strength'].default_value = 0.6

    scene.render.engine = 'CYCLES'
    scene.cycles.device = 'CPU'
    scene.cycles.samples = 48
    scene.cycles.use_denoising = True
    scene.render.film_transparent = True
    scene.render.resolution_x, scene.render.resolution_y = 320, 400
    scene.render.resolution_percentage = 100
    scene.render.image_settings.file_format = 'PNG'
    scene.render.image_settings.color_mode = 'RGBA'
    scene.view_settings.view_transform = 'Standard'
    OUT.mkdir(parents=True, exist_ok=True)
    scene.render.filepath = str(OUT / f'{name}.png')
    bpy.ops.render.render(write_still=True)
    print(f'RENDERED {name} size={tuple(round(v, 2) for v in size)}')


names = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else list(ROBOTS)
for n in names:
    src, folder, yaw = ROBOTS[n]
    render(n, src, folder, yaw)

import os; os._exit(0)
