# Combat FX material API

All assets are under `/Game/CombatFX/Materials/`, use Static Mesh, and are authored for UE 5.4 mobile forward with Mobile HDR disabled. Values are kept in the 0–1 range; no bloom, distortion, scene texture, refraction, or world position offset is required.

| Asset path | Blend / shading | Estimated material instructions | Parameters (type, default, meaning, range) |
|---|---|---|
| `/Game/CombatFX/Materials/M_FX_Additive` | Additive / Unlit, two-sided | ~6 | `Color` vector `(1,.6,.2)`, tint, 0–1; `Intensity` scalar `1`, brightness multiplier, 0–1; `Fade` scalar `1`, lifetime multiplier, 0–1; `EdgeSoftness` scalar `.5`, Fresnel edge control, 0–1 |
| `/Game/CombatFX/Materials/M_FX_Smoke` | Translucent / Unlit, two-sided | ~14 | `Color` vector `(.25,.23,.21)`, smoke tint, 0–1; `Opacity` scalar `.6`, alpha amount, 0–1; `Fade` scalar `1`, lifetime multiplier, 0–1; `Breakup` scalar `.25`, cheap procedural sine breakup amount, 0–1 |
| `/Game/CombatFX/Materials/M_FX_Shield` | Additive / Unlit, two-sided | ~5 | `Color` vector `(.2,.6,1)`, shield tint, 0–1; `Fade` scalar `1`, lifetime multiplier, 0–1; `FresnelPower` scalar `3`, rim concentration, 0.1–8 |
| `/Game/CombatFX/Materials/M_FX_Tracer` | Additive / Unlit | ~8 | `Color` vector `(1,.6,.2)`, tracer tint, 0–1; `Fade` scalar `1`, lifetime multiplier, 0–1; `TailLength` scalar `.5`, U-gradient tail control, 0–1 |
| `/Game/CombatFX/Materials/M_FX_HotMetal` | Opaque / Default Lit | ~3 | `Color` vector `(.18,.12,.08)`, base fragment color, 0–1; `Glow` scalar `.5`, orange emissive amount, 0–1; `Fade` scalar `1`, glow lifetime multiplier, 0–1; `Glow` does not change opaque opacity |

Use `M_FX_Additive` for shot muzzle flashes and impact sparks, `M_FX_Tracer` for projectile streaks, `M_FX_Shield` for shield hits and barriers, `M_FX_Smoke` for impact/debris clouds, and `M_FX_HotMetal` for burning wreckage or hot fragments. Gameplay should create a MID and set only the named parameters above.
