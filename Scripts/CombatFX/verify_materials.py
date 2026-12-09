"""Verify combat FX material contracts in the editor."""
import unreal

EXPECTED = {
    "M_FX_Additive": (unreal.BlendMode.BLEND_Additive, unreal.MaterialShadingModel.MSM_UNLIT, {"Color": "vector", "Intensity": "scalar", "Fade": "scalar", "EdgeSoftness": "scalar"}),
    "M_FX_Smoke": (unreal.BlendMode.BLEND_Translucent, unreal.MaterialShadingModel.MSM_UNLIT, {"Color": "vector", "Opacity": "scalar", "Fade": "scalar", "Breakup": "scalar"}),
    "M_FX_Shield": (unreal.BlendMode.BLEND_Additive, unreal.MaterialShadingModel.MSM_UNLIT, {"Color": "vector", "Fade": "scalar", "FresnelPower": "scalar"}),
    "M_FX_Tracer": (unreal.BlendMode.BLEND_Additive, unreal.MaterialShadingModel.MSM_UNLIT, {"Color": "vector", "Fade": "scalar", "TailLength": "scalar"}),
    "M_FX_HotMetal": (unreal.BlendMode.BLEND_Opaque, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, {"Color": "vector", "Glow": "scalar", "Fade": "scalar"}),
}

for name, (blend, shading, params) in EXPECTED.items():
    mat = unreal.load_asset("/Game/CombatFX/Materials/" + name)
    if mat is None:
        raise RuntimeError("Missing material " + name)
    if mat.get_editor_property("blend_mode") != blend or mat.get_editor_property("shading_model") != shading:
        raise AssertionError("Wrong mode for " + name)
    scalars = set(unreal.MaterialEditingLibrary.get_scalar_parameter_names(mat))
    vectors = set(unreal.MaterialEditingLibrary.get_vector_parameter_names(mat))
    for p, kind in params.items():
        if p not in (scalars if kind == "scalar" else vectors):
            raise AssertionError("Missing %s parameter %s" % (kind, p))
print("FX_MATERIALS_OK %d" % len(EXPECTED))
