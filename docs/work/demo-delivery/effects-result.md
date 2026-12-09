# Combat visual lane — implementation handoff

Files written (only assigned scope):
- `/home/hiepcao/IronDawn/Source/IronDawn/IDCombatVisual.h`
- `/home/hiepcao/IronDawn/Source/IronDawn/IDCombatVisual.cpp`
- `/home/hiepcao/IronDawn/docs/work/demo-delivery/effects-result.md`

Local transient nonreplicated AIDCombatVisual with returned nullable actor pointer from:
`SpawnShot(UWorld*,int32,FVector,FVector,bool)`;
`SpawnImpact(UWorld*,int32,FVector,FVector,float,bool)`;
`SpawnDeath(UWorld*,FVector,float=1.f)`.

Original geometry-based effects, no DrawDebug/Niagara/audio dependency. Hard references to engine Sphere/Cube and M_Mech (BasicShapeMaterial fallback) are CDO UPROPERTY references for cooker dependency discovery. Uses BodyTint/Color material parameters; opaque geometry needs no HDR bloom. No collision/overlaps/navigation/shadows/physics or damage; dedicated server returns null. Per-world cap 80 live visual actors; per-actor cap 12 components, maximum lifespan 1.5s. New effects are dropped at cap; all registered component ownership/materials follow actor lifecycle.

Hooks for coordinator:
1. Fire multicast carries captured WeaponId and calls SpawnShot(...,false). Beam = full colored thin geometry and endpoint core; Chain = five zigzag segments; Hitscan = short kinetic tracer; Projectile/Guided/Artillery = muzzle only. Rocket families 14/15/16 never paint future trajectory.
2. Client projectile movement samples previous/current locations call SpawnShot(...,true) throttled (suggest 10–15 Hz per relevant projectile). This is a short previous->current colored trail; rockets/artillery add exhaust + rising smoke puff. Do not call with destination/end of remaining trajectory. Root integrates sampling so actor rate does not explode with frame rate.
3. Authoritative impact event carries captured WeaponId, point, hit normal, radius, shield flag. Call SpawnImpact client-side once. Direct impact has oriented burst + gravity-driven sparks; shield uses flattened expanding blue shell; splash has six outward orange lobes and rising smoke. Visual radius is intentionally artist-clamped, not a damage boundary indicator.
4. Death event calls SpawnDeath on clients once independently of dying pawn lifespan. Seven debris pieces + fire core + three rising smoke pieces; all cosmetic. Scale can distinguish Titan, clamped .5..3.

Validation performed: read current catalog API and checked assets M_Mech exists; manually reviewed source and static script asserted API signatures, absence of debug/damage/audio calls, dedicated-server guard, actor/component limits, lifespan and NoCollision. Fixed normal-parallel spark direction fallback and guarded absent mesh in shield path. No builds, editors, gameplay, mobile cooking/profiling or visual screenshots run by worker, per scope; coordinator owns meaningful runtime automation/build/render verification. No claim that static checks prove successful compilation or acceptable rendered quality.

Limits: primitive placeholder geometry rather than production flipbook particles; smoke opaque lobes expand then disappear, no translucency fade; repeated .1s beam pulses rather than persistent continuous component; no lingering burn/freeze/status meshes, decals, actual surface asset variants, muzzle socket authoring, audio or hit networking in this lane. Same shared M_Mech must preserve BodyTint parameter. Engine fallback preserves visible geometry if material absent but tint may fall back neutral depending material parameter support. Runtime actor cap can drop cosmetic fire/impact/death alike under heavy load; priority-aware pooling is future work after profiling.

## Follow-up: splash + shield

Fixed review finding in IDCombatVisual.cpp only: any positive Radius now enables blast regardless of shield. Shield still adds its ripple, then splash adds six outward lobes + smoke (9 components total, below cap12). Splash duration .85s takes precedence; direct shield Radius<=0 keeps original two components and .3s. Source reviewed; no build/runtime checks performed by worker. Coordinator authors regression for counts/lifetime.
