"""Fresh-process check of the FORGE mecha import: mesh, skeleton, materials and every clip bound to the mesh skeleton."""
from pathlib import Path
import json
import unreal

ROOT = Path(unreal.Paths.project_dir()).resolve()
OUT = ROOT / 'docs/work/forge-mecha-import'
rows = json.loads((OUT / 'result.json').read_text())
EXPECTED = {'aether_02': 11, 'atlas_09': 10, 'ronin_04': 12, 'scorpio_05': 6,
            'seraph_03': 9, 'titan_06': 6, 'vanguard_07': 7}
result = {'models': [], 'errors': []}
assert len(rows) == len(EXPECTED)
for row in rows:
    slug = row['dest'].rsplit('/', 1)[1]
    try:
        mesh = unreal.load_asset(row['dest'] + '/Robot_' + slug)
        assert isinstance(mesh, unreal.SkeletalMesh), 'missing Robot_' + slug
        skel = mesh.get_editor_property('skeleton')
        assert skel
        slots = mesh.get_editor_property('materials')
        assert slots and all(s.get_editor_property('material_interface') for s in slots), 'empty material slot'
        anims = [unreal.load_asset(p) for p in row['assets']['AnimSequence']]
        assert len(anims) == EXPECTED[slug], f'{len(anims)} clips, expected {EXPECTED[slug]}'
        clips = {}
        for a in anims:
            assert a.get_editor_property('skeleton') == skel, a.get_name() + ' bound to another skeleton'
            length = a.get_play_length()
            assert length > 0, a.get_name() + ' has zero length'
            clips[a.get_name()] = round(length, 3)
        box = mesh.get_bounds().box_extent
        names = [p.rsplit('/', 1)[1] for ps in row['assets'].values() for p in ps]
        assert all(n.isascii() for n in names), 'non-ASCII asset names'
        result['models'].append({'mesh': mesh.get_path_name(), 'skeleton': skel.get_path_name(),
                                 'height_cm': round(box.z * 2, 1), 'slots': len(slots), 'clips': clips})
    except Exception as e:
        result['errors'].append(slug + ': ' + str(e))
(OUT / 'verification.json').write_text(json.dumps(result, indent=2))
unreal.log('FORGE_VERIFIED ' + json.dumps({'models': len(result['models']), 'errors': result['errors']}))
assert not result['errors'], str(result['errors'])
