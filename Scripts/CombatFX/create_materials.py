"""Create mobile-safe combat VFX materials under /Game/CombatFX/Materials."""
import unreal

DEST = "/Game/CombatFX/Materials"
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
E = unreal.MaterialEditingLibrary


def _asset(name):
    path = DEST + "/" + name
    mat = unreal.load_asset(path)
    if mat is None:
        mat = TOOLS.create_asset(name, DEST, unreal.Material, unreal.MaterialFactoryNew())
    if mat is None:
        raise RuntimeError("Could not create " + path)
    E.delete_all_material_expressions(mat)
    return mat


def _scalar(mat, name, value, lo=0.0, hi=1.0):
    n = E.create_material_expression(mat, unreal.MaterialExpressionScalarParameter)
    n.parameter_name = name
    n.default_value = value
    n.slider_min = lo
    n.slider_max = hi
    return n


def _vector(mat, name, value):
    n = E.create_material_expression(mat, unreal.MaterialExpressionVectorParameter)
    n.parameter_name = name
    n.default_value = unreal.LinearColor(value[0], value[1], value[2], 1.0)
    return n


def _const(mat, value):
    n = E.create_material_expression(mat, unreal.MaterialExpressionConstant)
    n.r = value
    return n


def _op(mat, op, a, b=None):
    n = E.create_material_expression(mat, unreal.MaterialExpressionMultiply if op == "mul" else unreal.MaterialExpressionAdd)
    E.connect_material_expressions(n, "A", a, "")
    if b is not None:
        E.connect_material_expressions(n, "B", b, "")
    return n


def _one_minus(mat, a):
    n = E.create_material_expression(mat, unreal.MaterialExpressionOneMinus)
    E.connect_material_expressions(n, "Input", a, "")
    return n


def _saturate(mat, a):
    n = E.create_material_expression(mat, unreal.MaterialExpressionSaturate)
    E.connect_material_expressions(n, "Input", a, "")
    return n


def _texcoord(mat):
    return E.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate)


def _save(mat):
    E.recompile_material(mat)
    unreal.EditorLoadingAndSavingUtils.save_packages([mat.get_outer()], False)


def _base(mat, blend, unlit=True):
    mat.set_editor_property("blend_mode", blend)
    mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT if unlit else unreal.MaterialShadingModel.MSM_DEFAULT_LIT)
    mat.set_editor_property("two_sided", True)
    mat.set_editor_property("used_with_static_mesh", True)
    mat.set_editor_property("used_with_skeletal_mesh", False)


def make_additive():
    m = _asset("M_FX_Additive"); _base(m, unreal.BlendMode.BLEND_Additive)
    color = _vector(m, "Color", (1.0, .6, .2)); intensity = _scalar(m, "Intensity", 1.0); fade = _scalar(m, "Fade", 1.0)
    edge = _scalar(m, "EdgeSoftness", .5)
    uv = _texcoord(m); fres = E.create_material_expression(m, unreal.MaterialExpressionFresnel)
    E.connect_material_expressions(fres, "ExponentIn", edge, ""); fres.exponent = 2.0
    out = _op(m, "mul", _op(m, "mul", _op(m, "mul", color, intensity), fade), fres)
    E.connect_material_property(out, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR); _save(m)


def make_smoke():
    m = _asset("M_FX_Smoke"); _base(m, unreal.BlendMode.BLEND_Translucent)
    color = _vector(m, "Color", (.25, .23, .21)); opacity = _scalar(m, "Opacity", .6); fade = _scalar(m, "Fade", 1.0); breakup = _scalar(m, "Breakup", .25)
    uv = _texcoord(m); sub = E.create_material_expression(m, unreal.MaterialExpressionSubtract); E.connect_material_expressions(sub, "A", uv, ""); E.connect_material_expressions(sub, "B", _const(m, .5), "")
    dot = E.create_material_expression(m, unreal.MaterialExpressionDotProduct); E.connect_material_expressions(dot, "A", sub, ""); E.connect_material_expressions(dot, "B", sub, "")
    radial = _saturate(m, _one_minus(m, dot)); noise = E.create_material_expression(m, unreal.MaterialExpressionSine); E.connect_material_expressions(noise, "Input", _op(m, "mul", uv, _const(m, 18.0)), "")
    breakup_term = _op(m, "mul", breakup, noise); alpha = _saturate(m, _op(m, "mul", _op(m, "mul", opacity, fade), _op(m, "mul", radial, _op(m, "add", _const(m, 1.0), breakup_term))))
    E.connect_material_property(_op(m, "mul", color, alpha), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR); E.connect_material_property(alpha, "", unreal.MaterialProperty.MP_OPACITY); _save(m)


def make_shield():
    m = _asset("M_FX_Shield"); _base(m, unreal.BlendMode.BLEND_Additive)
    color = _vector(m, "Color", (.2, .6, 1.0)); fade = _scalar(m, "Fade", 1.0); power = _scalar(m, "FresnelPower", 3.0, 0.1, 8.0)
    fres = E.create_material_expression(m, unreal.MaterialExpressionFresnel); E.connect_material_expressions(fres, "ExponentIn", power, "")
    E.connect_material_property(_op(m, "mul", _op(m, "mul", color, fres), fade), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR); _save(m)


def make_tracer():
    m = _asset("M_FX_Tracer"); _base(m, unreal.BlendMode.BLEND_Additive)
    color = _vector(m, "Color", (1.0, .6, .2)); fade = _scalar(m, "Fade", 1.0); tail = _scalar(m, "TailLength", .5)
    uv = _texcoord(m); grad = E.create_material_expression(m, unreal.MaterialExpressionComponentMask); grad.r = True; E.connect_material_expressions(grad, "Input", uv, "")
    grad = _saturate(m, _op(m, "mul", _one_minus(m, grad), _op(m, "add", _const(m, 1.0), _op(m, "mul", tail, _const(m, -1.0)))))
    E.connect_material_property(_op(m, "mul", _op(m, "mul", color, grad), fade), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR); _save(m)


def make_hotmetal():
    m = _asset("M_FX_HotMetal"); _base(m, unreal.BlendMode.BLEND_Opaque, False)
    color = _vector(m, "Color", (.18, .12, .08)); glow = _scalar(m, "Glow", .5); fade = _scalar(m, "Fade", 1.0)
    E.connect_material_property(color, "", unreal.MaterialProperty.MP_BASE_COLOR)
    E.connect_material_property(_op(m, "mul", _op(m, "mul", _const(m, 1.0), glow), fade), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR); _save(m)


make_additive(); make_smoke(); make_shield(); make_tracer(); make_hotmetal()
print("FX_MATERIALS_CREATED 5")
