"""Run once in Unreal Editor Python to create the packaged startup level."""
import unreal
path = '/Game/Maps/Arena'
if not unreal.EditorAssetLibrary.does_asset_exist(path):
    unreal.EditorLevelLibrary.new_level(path)
    unreal.EditorLevelLibrary.save_current_level()
    unreal.log('IronDawn: created /Game/Maps/Arena')
else:
    unreal.log('IronDawn: arena exists, preserving it')

# Original simple mobile materials, kept as cooked project assets.
for name, color in [('M_Mech', (0.1,0.55,0.8,1.0)), ('M_Arena', (0.045,0.065,0.09,1.0))]:
    asset_path = '/Game/Materials/' + name
    if not unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        material = unreal.AssetToolsHelpers.get_asset_tools().create_asset(name, '/Game/Materials', unreal.Material, unreal.MaterialFactoryNew())
        tint = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionVectorParameter)
        tint.set_editor_property('parameter_name', 'BodyTint')
        tint.set_editor_property('default_value', unreal.LinearColor(*color))
        unreal.MaterialEditingLibrary.connect_material_property(tint, '', unreal.MaterialProperty.MP_BASE_COLOR)
        rough = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionConstant)
        rough.set_editor_property('r', 0.65)
        unreal.MaterialEditingLibrary.connect_material_property(rough, '', unreal.MaterialProperty.MP_ROUGHNESS)
        unreal.MaterialEditingLibrary.recompile_material(material)
        unreal.EditorAssetLibrary.save_asset(asset_path)
