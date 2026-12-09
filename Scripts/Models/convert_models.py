"""Run with Blender --background --python. Preserve rigs, export rest pose + materials."""
from pathlib import Path
import bpy
import json
import sys

ROOT = Path(__file__).resolve().parents[2]
for folder in sorted((ROOT / 'MODEL 3D' / 'Extracted').iterdir()):
    sources = list(folder.rglob('*.blend')) + list(folder.rglob('*.glb'))
    for source in sources:
        out = folder / 'converted' / (folder.name.replace('-', '_') + '.fbx')
        if out.exists() and '--refresh' not in sys.argv:
            continue
        if source.suffix == '.blend':
            bpy.ops.wm.open_mainfile(filepath=str(source), load_ui=False)
        else:
            bpy.ops.wm.read_factory_settings(use_empty=True)
            bpy.ops.import_scene.gltf(filepath=str(source))
        # Relink portable downloaded images, without executing embedded scripts.
        images = {p.name.lower(): p for p in folder.rglob('*.png')}
        for img in bpy.data.images:
            name = bpy.path.abspath(img.filepath).replace('\\', '/').split('/')[-1].lower()
            if name in images:
                img.filepath = str(images[name])
        # UE skeletal import requires exactly one root bone.
        bpy.ops.object.mode_set(mode='OBJECT') if bpy.context.object and bpy.context.object.mode != 'OBJECT' else None
        for rig in [o for o in bpy.data.objects if o.type == 'ARMATURE']:
            roots = [b.name for b in rig.data.bones if not b.parent]
            if len(roots) > 1:
                bpy.ops.object.select_all(action='DESELECT')
                rig.select_set(True)
                bpy.context.view_layer.objects.active = rig
                bpy.ops.object.mode_set(mode='EDIT')
                root = rig.data.edit_bones.new('IronDawn_Root')
                root.head = (0, 0, 0)
                root.tail = (0, 0, 0.1)
                for name in roots:
                    rig.data.edit_bones[name].parent = root
                bpy.ops.object.mode_set(mode='OBJECT')
        out.parent.mkdir(parents=True, exist_ok=True)
        bindings = {}
        for mat in bpy.data.materials:
            binding = {'color': list(mat.diffuse_color), 'textures': {}}
            if mat.use_nodes:
                bsdf = next((n for n in mat.node_tree.nodes if n.type == 'BSDF_PRINCIPLED'), None)
                if bsdf:
                    def find_image(socket, visited=None):
                        visited = set() if visited is None else visited
                        for link in socket.links:
                            node = link.from_node
                            if node in visited:
                                continue
                            visited.add(node)
                            if node.type == 'TEX_IMAGE' and node.image:
                                return node.image
                            for inp in node.inputs:
                                found = find_image(inp, visited)
                                if found:
                                    return found
                    for channel, socket_name in [('D', 'Base Color'), ('N', 'Normal'), ('E', 'Emission Color')]:
                        socket = bsdf.inputs.get(socket_name)
                        image = find_image(socket) if socket else None
                        if image:
                            basename = image.filepath.replace('\\', '/').split('/')[-1]
                            image_path = images.get(basename.lower())
                            if image_path is None and image.packed_file:
                                image_path = out.parent / 'Textures' / (image.name.replace('/', '_') + '.png')
                                image_path.parent.mkdir(parents=True, exist_ok=True)
                                image.filepath_raw = str(image_path)
                                image.file_format = 'PNG'
                                image.save()
                            if image_path:
                                binding['textures'][channel] = str(image_path)
            bindings[mat.name] = binding
        out.with_suffix('.materials.json').write_text(json.dumps(bindings, indent=2))
        bpy.ops.export_scene.fbx(filepath=str(out), use_selection=False,
            object_types={'MESH', 'ARMATURE'}, add_leaf_bones=False,
            bake_anim=False, path_mode='COPY', embed_textures=False)
        print('IRONDAWN_CONVERTED', source, out, flush=True)
