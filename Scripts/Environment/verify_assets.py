"""Read-only Unreal asset checks for the Desert Relay environment."""
from pathlib import Path
import json
import unreal as u
ROOT=Path(u.Paths.project_dir()).resolve(); DEST='/Game/Environment/Desert'
report={'textures':[], 'materials':[], 'meshes':[], 'surface_texture_samples':{}}
for name in ['Sand','Concrete','Asphalt','Rock','Roof','Bark','Leaf']:
    tex=u.load_asset(DEST+'/T_'+name); assert isinstance(tex,u.Texture2D),name
    report['textures'].append(tex.get_path_name())
    for suffix,compression in [('_N',u.TextureCompressionSettings.TC_NORMALMAP),('_ORM',u.TextureCompressionSettings.TC_MASKS)]:
        detail=u.load_asset(DEST+'/T_'+name+suffix)
        assert isinstance(detail,u.Texture2D),(name,suffix)
        assert not detail.get_editor_property('srgb'),detail.get_path_name()
        assert detail.get_editor_property('compression_settings')==compression,detail.get_path_name()
        assert detail.blueprint_get_size_x()==512 and detail.blueprint_get_size_y()==512,detail.get_path_name()
        assert detail.get_editor_property('max_texture_size')==512,detail.get_path_name()
        report['textures'].append(detail.get_path_name())
for name in ['Sand','Concrete','Asphalt','Rock','Roof','Bark','Leaf','Glass','Sky']:
    mat=u.load_asset(DEST+'/M_'+name); assert isinstance(mat,u.Material),name
    assert mat.get_editor_property('used_with_instanced_static_meshes'),name
    if name in ['Leaf','Sky']:assert mat.get_editor_property('two_sided'),name
    if name not in ['Glass','Sky']:
        # Colour + normal + packed AO/roughness/metallic, exactly three samples.
        assert u.MaterialEditingLibrary.get_num_material_expressions(mat)>0,name
        normal=u.MaterialEditingLibrary.get_material_property_input_node(mat,u.MaterialProperty.MP_NORMAL)
        rough=u.MaterialEditingLibrary.get_material_property_input_node(mat,u.MaterialProperty.MP_ROUGHNESS)
        assert normal is not None and rough is not None,name
        # Traverse the serialized graph: GetUsedTextures depends on an RHI shader
        # resource and can be empty in a NullRHI commandlet.
        nodes=[normal,rough,u.MaterialEditingLibrary.get_material_property_input_node(mat,u.MaterialProperty.MP_BASE_COLOR)]
        seen=set();samples=[]
        while nodes:
            n=nodes.pop()
            if n is None or n.get_path_name() in seen:continue
            seen.add(n.get_path_name())
            if isinstance(n,u.MaterialExpressionTextureSample):samples.append(n)
            nodes.extend(u.MaterialEditingLibrary.get_inputs_for_material_expression(mat,n))
        assert len(samples)==3,(name,len(samples))
        paths={n.get_editor_property('texture').get_name() for n in samples}
        assert paths=={'T_'+name,'T_'+name+'_N','T_'+name+'_ORM'},(name,paths)
        report['surface_texture_samples'][name]=len(samples)
    report['materials'].append(mat.get_path_name())
for name in ['ChamferBlock','DesertRock','PalmTrunk','PalmCrown']:
    mesh=u.load_asset(DEST+'/SM_'+name);assert isinstance(mesh,u.StaticMesh),name
    b=mesh.get_bounds();s=b.box_extent*2
    if name=='PalmTrunk':assert abs(s.z-900)<1 and abs(b.origin.z-450)<1
    if name=='PalmCrown':assert b.origin.z>800
    if name=='ChamferBlock':assert all(abs(v-100)<1 for v in [s.x,s.y,s.z])
    assert mesh.get_num_sections(0)>0,name
    report['meshes'].append({'asset':mesh.get_path_name(),'size':[s.x,s.y,s.z]})
assert '+DirectoriesToAlwaysCook=(Path="/Game/Environment/Desert")' in (ROOT/'Config/DefaultGame.ini').read_text()
report['cook_directory_configured']=True
(ROOT/'docs/work/desert-polish/verification.json').write_text(json.dumps(report,indent=2))
(ROOT/'docs/work/mobile-graphics/verification.json').write_text(json.dumps(report,indent=2))
print('DESERT_VERIFY_OK',len(report['textures']),len(report['materials']),len(report['meshes']))
