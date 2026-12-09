"""UE 5.4 Python commandlet: prepare RONIN for gameplay and create ABP_Ronin (parent UIDRoninAnimInstance, RONIN skeleton).
The mesh's auto-generated PhysicsAsset is unassigned: robots never use mesh collision, and its bodies
would otherwise drive component bounds (taller than the mesh), breaking the capsule fit check.
Logic lives in C++ (UE 5.4 cannot author anim graphs from Python); the asset is editable in the Editor.
Existing asset is kept to preserve manual edits; delete it to recreate.
"""
import unreal

PATH = '/Game/Models/forge_mecha/ronin_04'
NAME = 'ABP_Ronin'
LIB = unreal.EditorAssetLibrary
parent = unreal.load_class(None, '/Script/IronDawn.IDRoninAnimInstance')
skeleton = unreal.load_asset(PATH + '/ronin_04_Skeleton')
assert parent and skeleton, 'Build C++ and import FORGE mecha first'
mesh = unreal.load_asset(PATH + '/Robot_ronin_04')
if mesh.get_editor_property('physics_asset'):
    mesh.set_editor_property('physics_asset', None)
    assert unreal.EditorLoadingAndSavingUtils.save_packages([mesh.get_outer()], False)
if not LIB.does_asset_exist(PATH + '/' + NAME):
    factory = unreal.AnimBlueprintFactory()
    factory.set_editor_property('target_skeleton', skeleton)
    factory.set_editor_property('parent_class', parent)
    abp = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NAME, PATH, unreal.AnimBlueprint, factory)
    assert abp, 'create failed'
    unreal.BlueprintEditorLibrary.compile_blueprint(abp)
    assert unreal.EditorLoadingAndSavingUtils.save_packages([abp.get_outer()], False)
abp = unreal.load_asset(PATH + '/' + NAME)
gen = unreal.load_class(None, PATH + '/' + NAME + '.' + NAME + '_C')
assert gen and unreal.MathLibrary.class_is_child_of(gen, parent), 'ABP_Ronin parent is not UIDRoninAnimInstance'
assert abp.get_editor_property('target_skeleton') == skeleton, 'ABP_Ronin skeleton mismatch'
assert not unreal.load_asset(PATH + '/Robot_ronin_04').get_editor_property('physics_asset'), 'RONIN still has a PhysicsAsset'
unreal.log_warning('RONIN_ABP_OK ' + gen.get_path_name())
