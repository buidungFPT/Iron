# Combat demo implementation plan

**Goal:** integrate persistent target selection, visible weapon/impact/death cosmetics and original procedural audio into existing playable IronDawn without overwriting walking/map work. War Robots 100% parity is not established and cannot be certified by these changes.
**Spec:** context.md, prior docs/work/warrobots-reference reports.
**Architecture:** three isolated additions (targeting component, local cosmetic actor, audio utility); coordinator integrates captured weapon IDs and hit normals via robot multicasts, projectile movement trail, HUD/input. Damage remains authoritative; cosmetics never collide. UE5.4.4 and project runtime only. No commit/push or external assets. Only coordinator builds/tests.

## Tasks / ownership
- [x] Targeting worker: IDTargetingComponent.h/.cpp + IDTargetingTests.cpp, gameplay-result.md. Validate invalid/friendly/dead/range/FOV/LOS and deterministic persistent selection.
- [x] Visual worker: IDCombatVisual.h/.cpp, effects-result.md. Local bounded primitive effects, nullable spawned actor APIs, separate muzzle/flight/impact/death. Hard references, no debug-draw effects, no dedicated server spawn.
- [x] Audio worker: IDCombatAudio.h/.cpp, audio-result.md. Original procedural PCM, cache and bounded concurrency/attenuation; no dedicated sound.
- [x] Coordinator integration: IDRobot.h/.cpp + IDWeaponProjectile.h/.cpp + IDHUD.cpp. Add default targeting component, target-cycle PC/touch and target panel; use selected target for player guided/beam aim after validation, preserve bot behavior. Capture ID on shot/impact; pass impact normal; projectile trail local sampling; death Health OnRep guarded against duplication. Preserve damage/LOS and imported/walking hooks.
- [x] Coordinator integration tests: IDDemoTests.cpp verifies default component, real fire changes ammo and spawns cosmetic, no damage from standalone cosmetic, no collision/nav, hard cap/cleanup and death once. Worker targeting fixtures cover candidate rejection and cycling.
- [x] Serial build/automation and scope review; collect actual results and limitations in result.md. Review worker code and requested API contract before completion. Do not call NullRHI proof of visual/audio quality or network correctness.

## Review risks
- Shot snapshot must not use current equipped ID at delayed impact.
- Impact normals must preserve thin-wall splash LOS regression; cosine/beam cannot bypass muzzle obstruction.
- Target lock must not select teammates/dead/occluded actors or retain out-of-range targets.
- Projectile initial replication should not leave giant trail from origin; exclude teleport jumps and clamp emission frequency.
- Death presentation must not repeat from server+OnRep; visual/audio component counts bounded and auto-cleaned.
- Keep shared walking/map files untouched; inspect latest shared Robot contents before patching and preserve external constructor/appearance edits.

## Progress / rulings
Four external-session dispatch attempts again failed active-writer (-32600). Fallback three existing isolated agents accepted implementation tasks. No successful five-session connection claimed. Git unavailable; before-images under /tmp/irondawn-demo-before. User has authorized implementation; proceeding with reversible scoped changes and no permission pause.

## Integration follow-up
Initial full run: 16 tests, 14 passed (3 with warnings), 2 failed. Targeting failures diagnosed as fixture LOS obstruction; test setup corrected without relaxing target validation. Movement.FenrirWalking failed at 60 FPS with 4.589 cm ankle error; external movement scope preserved. Added shield+splash regression, effect lifespan cleanup check, captured NEXT TARGET touches for entire finger press. Final serial rebuild/test pending. Concurrent front-end aim-settings edits were observed and preserved; coordinator only renamed colliding unity identifiers there.

## Final verified snapshot
Editor build + full Scripts/test.sh exit 0; 19 tests passed (15 success + 4 with warnings), zero failures/not-run. Source/Tests hash unchanged for entire final run. Independent report Saved/DemoDeliveryReports/index.json; machine evidence docs/work/demo-delivery/verification.json. Imported appearance/Titan assertions were updated by UI lane; hardpoint spawn init by combat lane; walking now passes. Root preserved all. Render/audio/network/mobile/cook and 100% parity remain unverified.
