"""Blender --background --disable-autoexec --python Scripts/Models/rig_scorpion.py.
Build an additive rigid skin from Scorpion's authored part hierarchy and pivots.
Never modifies the downloaded source FBX or the original Unreal static mesh.
"""
from pathlib import Path
import json
import bpy
from mathutils import Vector

ROOT = Path(__file__).resolve().parents[2]
FOLDER = ROOT / 'MODEL 3D/Extracted/wr-scorpion'
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=str(FOLDER / 'source/[WR] Scorpion.fbx'))
parts = list(bpy.data.objects)
names = {'Scorpion': 'B', 'scorpion.tower': 'Head'}
for side, suffix in [('left', 'L'), ('right', 'R')]:
    for joint, part in enumerate(['thigh', 'upper leg', 'lower leg', 'foot'], 1):
        names[f'scorpion.{side} {part}'] = f'L{joint}-{suffix}'
for part in parts:
    names.setdefault(part.name, part.name.replace('.', '_').replace(' ', '_'))
world = {o.name: o.matrix_world.copy() for o in parts}
parents = {o.name: o.parent.name if o.parent else None for o in parts}
armature = bpy.data.armatures.new('ScorpionWalkingRig')
rig = bpy.data.objects.new('ScorpionWalkingRig', armature)
bpy.context.collection.objects.link(rig)
bpy.context.view_layer.objects.active = rig
rig.select_set(True)
bpy.ops.object.mode_set(mode='EDIT')
for part in parts:
    bone = armature.edit_bones.new(names[part.name])
    # The source hull origin is at the floor, not the hip. Use the midpoint
    # of the authored thigh hinges as the pelvis pivot.
    if part.name == 'Scorpion':
        bone.head = (world['scorpion.left thigh'].translation + world['scorpion.right thigh'].translation) * .5
    else:
        bone.head = world[part.name].translation
    bone.tail = bone.head + Vector((0, 0, .25))
for part in parts:
    if parents[part.name]:
        armature.edit_bones[names[part.name]].parent = armature.edit_bones[names[parents[part.name]]]
bpy.ops.object.mode_set(mode='OBJECT')
for part in parts:
    assert part.type == 'MESH'
    matrix = world[part.name]
    part.parent = None
    part.matrix_world = matrix
    bpy.context.view_layer.objects.active = part
    bpy.ops.object.select_all(action='DESELECT')
    part.select_set(True)
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    group = part.vertex_groups.new(name=names[part.name])
    group.add(list(range(len(part.data.vertices))), 1., 'REPLACE')
    modifier = part.modifiers.new('RigidSkin', 'ARMATURE')
    modifier.object = rig
    part.parent = rig
# Preserve exact rigid armor geometry and UVs; export only additive outputs.
out = FOLDER / 'converted/scorpion_walking.fbx'
out.parent.mkdir(parents=True, exist_ok=True)
bpy.ops.export_scene.fbx(filepath=str(out), object_types={'MESH', 'ARMATURE'},
    add_leaf_bones=False, bake_anim=False, path_mode='STRIP', use_mesh_modifiers=True)
report = {'source': str(FOLDER / 'source/[WR] Scorpion.fbx'), 'output': str(out),
          'parts': [{'part': p.name, 'bone': names[p.name], 'vertices': len(p.data.vertices),
                     'pivot': list(armature.bones[names[p.name]].head_local)} for p in parts]}
(ROOT / 'docs/work/scorpion-walking/rig.json').write_text(json.dumps(report, indent=2))
