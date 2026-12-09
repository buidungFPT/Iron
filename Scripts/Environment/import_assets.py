"""UE 5.4 editor commandlet: import only /Game/Environment/Desert assets."""
from pathlib import Path
import json
import unreal as u
ROOT=Path(u.Paths.project_dir()).resolve(); SRC=ROOT/'Assets/Environment/Desert'; DEST='/Game/Environment/Desert'
a=u.AssetToolsHelpers.get_asset_tools(); e=u.MaterialEditingLibrary

def save(obj):
    assert u.EditorLoadingAndSavingUtils.save_packages([obj.get_outer()],False),obj.get_name()

def node(mat,cls,**props):
    n=e.create_material_expression(mat,cls)
    for key,value in props.items():n.set_editor_property(key,value)
    return n

def link(src,out,dst,pin):
    assert e.connect_material_expressions(src,out,dst,'' if pin=='Input' else pin), (src.get_name(),dst.get_name(),pin)

for file in sorted(SRC.glob('*.png')):
    t=u.AssetImportTask();t.filename=str(file);t.destination_path=DEST;t.automated=True;t.replace_existing=True;t.save=True
    a.import_asset_tasks([t])
    texture=u.load_asset(DEST+'/'+file.stem)
    texture.set_editor_property('max_texture_size',512)
    if file.stem.endswith('_N'):
        texture.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_NORMALMAP)
        texture.set_editor_property('srgb',False)
    elif file.stem.endswith('_ORM'):
        texture.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_MASKS)
        texture.set_editor_property('srgb',False)
    else:
        texture.set_editor_property('srgb',True)
    save(texture)

for name,tex,world in [
 ('M_Sand','T_Sand',True),('M_Concrete','T_Concrete',True),
 ('M_Asphalt','T_Asphalt',True),('M_Rock','T_Rock',True),
 ('M_Roof','T_Roof',True),('M_Bark','T_Bark',True),('M_Leaf','T_Leaf',False)]:
    mat=u.load_asset(DEST+'/'+name) or a.create_asset(name,DEST,u.Material,u.MaterialFactoryNew())
    e.delete_all_material_expressions(mat)
    mat.set_editor_property('used_with_instanced_static_meshes',True)
    mat.set_editor_property('float_precision_mode',next(getattr(u.MaterialFloatPrecisionMode,n) for n in dir(u.MaterialFloatPrecisionMode) if n.endswith('FULL_MATERIAL_EXPRESSION_ONLY')))
    mat.set_editor_property('two_sided',name=='M_Leaf')
    tint=node(mat,u.MaterialExpressionVectorParameter,parameter_name='BodyTint',default_value=u.LinearColor(1,1,1,1))
    texture=u.load_asset(DEST+'/'+tex)
    normal_texture=u.load_asset(DEST+'/'+tex+'_N')
    packed_texture=u.load_asset(DEST+'/'+tex+'_ORM')
    if world:
        # One projection selected by the dominant face axis: 3 texture fetches,
        # including colour, normal and ORM, instead of 9 for blended triplanar.
        mat.set_editor_property('tangent_space_normal',False)
        pos=node(mat,u.MaterialExpressionWorldPosition)
        tiling={'M_Sand':.0016,'M_Rock':.0018,'M_Concrete':.003,'M_Asphalt':.003,'M_Roof':.006,'M_Bark':.02}[name]
        scale=node(mat,u.MaterialExpressionMultiply,const_b=tiling);link(pos,'',scale,'A')
        normal=node(mat,u.MaterialExpressionVertexNormalWS)
        absolute=node(mat,u.MaterialExpressionAbs);link(normal,'',absolute,'Input')
        def mask(src,channels):
            m=node(mat,u.MaterialExpressionComponentMask,r='R' in channels,g='G' in channels,b='B' in channels)
            link(src,'',m,'Input');return m
        def mul(a,b):
            m=node(mat,u.MaterialExpressionMultiply);link(a,'',m,'A');link(b,'',m,'B');return m
        def add(a,b):
            n=node(mat,u.MaterialExpressionAdd);link(a,'',n,'A');link(b,'',n,'B');return n
        def ge(a,b):
            n=node(mat,u.MaterialExpressionIf)
            link(a,'',n,'A');link(b,'',n,'B')
            one=node(mat,u.MaterialExpressionConstant,r=1);zero=node(mat,u.MaterialExpressionConstant,r=0)
            link(one,'',n,'A > B');link(one,'',n,'A == B');link(zero,'',n,'A < B');return n
        ax,ay,az=[mask(absolute,c) for c in ['R','G','B']]
        wz=mul(ge(az,ax),ge(az,ay))
        notz=node(mat,u.MaterialExpressionOneMinus);link(wz,'',notz,'Input')
        wy=mul(notz,ge(ay,ax))
        wx=node(mat,u.MaterialExpressionSubtract,const_a=1);link(add(wz,wy),'',wx,'B')
        weights=[wx,wy,wz]
        uv=add(add(mul(mask(scale,'GB'),wx),mul(mask(scale,'RB'),wy)),mul(mask(scale,'RG'),wz))
        result=node(mat,u.MaterialExpressionTextureSample,texture=texture);link(uv,'',result,'UVs')
        ntex=node(mat,u.MaterialExpressionTextureSample,texture=normal_texture,sampler_type=u.MaterialSamplerType.SAMPLERTYPE_NORMAL);link(uv,'',ntex,'UVs')
        orm=node(mat,u.MaterialExpressionTextureSample,texture=packed_texture,sampler_type=u.MaterialSamplerType.SAMPLERTYPE_MASKS);link(uv,'',orm,'UVs')
        # Convert each selected tangent frame to world space. Flat normals reproduce
        # the face normal, including the negative sides of buildings and trunks.
        signs=node(mat,u.MaterialExpressionSign);link(normal,'',signs,'Input')
        def append(a,b):
            n=node(mat,u.MaterialExpressionAppendVector);link(a,'',n,'A');link(b,'',n,'B');return n
        nx,ny,nz=[mask(ntex,c) for c in ['R','G','B']]
        # Perturb the actual geometric normal instead of flattening sloped rock
        # faces to the selected projection axis when the sampled normal is flat.
        nz_delta=node(mat,u.MaterialExpressionSubtract,const_b=1);link(nz,'',nz_delta,'A')
        nz=nz_delta
        frames=[append(append(mul(nz,mask(signs,'R')),nx),ny),
                append(append(nx,mul(nz,mask(signs,'G'))),ny),
                append(append(nx,ny),mul(nz,mask(signs,'B')))]
        combined=add(add(mul(frames[0],wx),mul(frames[1],wy)),mul(frames[2],wz))
        normalize=node(mat,u.MaterialExpressionNormalize);link(add(normal,combined),'',normalize,'Input')
        e.connect_material_property(normalize,'',u.MaterialProperty.MP_NORMAL)
    else:
        mat.set_editor_property('tangent_space_normal',True)
        result=node(mat,u.MaterialExpressionTextureSample,texture=texture)
        ntex=node(mat,u.MaterialExpressionTextureSample,texture=normal_texture,sampler_type=u.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        orm=node(mat,u.MaterialExpressionTextureSample,texture=packed_texture,sampler_type=u.MaterialSamplerType.SAMPLERTYPE_MASKS)
        e.connect_material_property(ntex,'RGB',u.MaterialProperty.MP_NORMAL)
    color=node(mat,u.MaterialExpressionMultiply);link(result,'RGB',color,'A');link(tint,'',color,'B')
    e.connect_material_property(color,'',u.MaterialProperty.MP_BASE_COLOR)
    for channel,prop in [('R',u.MaterialProperty.MP_AMBIENT_OCCLUSION),('G',u.MaterialProperty.MP_ROUGHNESS),('B',u.MaterialProperty.MP_METALLIC)]:
        e.connect_material_property(orm,channel,prop)
    e.recompile_material(mat);save(mat)

# Windows receive a subtle fill, not an overpowering neon surface.
mat=u.load_asset(DEST+'/M_Glass') or a.create_asset('M_Glass',DEST,u.Material,u.MaterialFactoryNew())
e.delete_all_material_expressions(mat)
mat.set_editor_property('used_with_instanced_static_meshes',True)
v=node(mat,u.MaterialExpressionConstant3Vector,constant=u.LinearColor(.055,.14,.18,1))
e.connect_material_property(v,'',u.MaterialProperty.MP_BASE_COLOR)
v=node(mat,u.MaterialExpressionConstant3Vector,constant=u.LinearColor(.015,.035,.04,1))
e.connect_material_property(v,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
r=node(mat,u.MaterialExpressionConstant,r=.25);e.connect_material_property(r,'',u.MaterialProperty.MP_ROUGHNESS)
e.recompile_material(mat);save(mat)

# A cheap sky dome keeps a stable background on mobile without volumetric clouds.
mat=u.load_asset(DEST+'/M_Sky') or a.create_asset('M_Sky',DEST,u.Material,u.MaterialFactoryNew())
e.delete_all_material_expressions(mat)
mat.set_editor_property('used_with_instanced_static_meshes',True)
mat.set_editor_property('two_sided',True)
mat.set_editor_property('shading_model',u.MaterialShadingModel.MSM_UNLIT)
mat.set_editor_property('is_sky',True)
pos=node(mat,u.MaterialExpressionWorldPosition)
z=node(mat,u.MaterialExpressionComponentMask,r=False,g=False,b=True);link(pos,'',z,'Input')
scale=node(mat,u.MaterialExpressionMultiply,const_b=.00002);link(z,'',scale,'A')
blend=node(mat,u.MaterialExpressionClamp,min_default=0.0,max_default=1.0);link(scale,'',blend,'Input')
horizon=node(mat,u.MaterialExpressionConstant3Vector,constant=u.LinearColor(.52,.65,.72,1))
zenith=node(mat,u.MaterialExpressionConstant3Vector,constant=u.LinearColor(.09,.29,.53,1))
lerp=node(mat,u.MaterialExpressionLinearInterpolate);link(horizon,'',lerp,'A');link(zenith,'',lerp,'B');link(blend,'',lerp,'Alpha')
e.connect_material_property(lerp,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
e.recompile_material(mat);save(mat)

report=[]
for file in sorted(SRC.glob('*.obj')):
    opts=u.FbxImportUI();opts.import_mesh=True;opts.import_materials=False;opts.import_textures=False;opts.import_as_skeletal=False
    opts.mesh_type_to_import=u.FBXImportType.FBXIT_STATIC_MESH
    data=opts.static_mesh_import_data;data.combine_meshes=True;data.auto_generate_collision=True
    data.set_editor_property('normal_import_method',u.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS)
    # Source OBJ coordinates are Z-up; Unreal OBJ factory assumes Y-up.
    data.set_editor_property('convert_scene',False)
    t=u.AssetImportTask();t.filename=str(file);t.destination_path=DEST;t.destination_name=file.stem;t.automated=True;t.replace_existing=True;t.save=False;t.options=opts
    a.import_asset_tasks([t]);mesh=u.load_asset(DEST+'/'+file.stem);assert isinstance(mesh,u.StaticMesh),file
    matname={'SM_PalmTrunk':'M_Bark','SM_PalmCrown':'M_Leaf','SM_DesertRock':'M_Rock','SM_ChamferBlock':'M_Concrete'}[file.stem]
    mesh.set_material(0,u.load_asset(DEST+'/'+matname));save(mesh)
    b=mesh.get_bounds();size=b.box_extent*2
    assert size.z>0 and size.x>0 and size.y>0,file
    if file.stem=='SM_PalmTrunk': assert abs(size.z-900)<1 and abs(b.origin.z-450)<1
    if file.stem=='SM_ChamferBlock': assert all(abs(v-100)<1 for v in [size.x,size.y,size.z])
    report.append({'asset':mesh.get_path_name(),'size':[size.x,size.y,size.z], 'origin':[b.origin.x,b.origin.y,b.origin.z]})
(ROOT/'docs/work/desert-polish/import-report.json').write_text(json.dumps(report,indent=2))
print('DESERT_IMPORT_OK',len(report))
