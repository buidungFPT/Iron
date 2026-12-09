# Independent runtime review

Read-only review of IDRobot.h/.cpp, IDWeaponProjectile.h/.cpp, IDHUD.h/.cpp, IDArsenalTests.cpp and Config/DefaultGame.ini. No source edits, builds or test execution during parent's verification run. Findings below are from source inspection.

## P1 — Imported robot appearance hides the equipped original weapon

Location: Source/IronDawn/IDRobot.cpp:173–178 (OnRep_Appearance).

After loading the selected catalog mesh onto Weapon, ApplyImportedAppearance returns true when an imported robot is available. The code then explicitly hides Weapon and returns. Consequently every equipped original weapon is invisible on an imported robot on both server rendering and replicated clients, despite equipment ID and mesh-path tests passing. Combat still uses the hidden Weapon transform for its muzzle, so shots originate from a location with no visible gun.

Suggested fix: preserve imported hull handling but show the separate catalog Weapon and apply its material/accent setup without the early-return bypass. Coordinate the overlap with model-import work; do not remove imported hull assets. Add assertion that the weapon component is visible after equipping on an imported frame (or a real rendered check). This is an integration conflict with concurrent model work, not a request to undo that work.

## P2 — Splash cover offset can move the trace through the impact wall

Location: Source/IronDawn/IDRobot.cpp:388 (ResolveWeaponImpact).

Occlusion begins four centimeters from the impact point *toward each enemy*. For an enemy on the far side of a thin wall, that offset moves the origin through the wall before tracing. A projectile striking the near face of a <=4cm wall or a one-sided plane can therefore damage targets behind it. For thicker walls the origin may be inside collision, making results dependent on collision shape instead of enforcing cover consistently.

Suggested fix: carry the hit normal into impact resolution and offset toward the incoming/exposed side, then trace to each target. For impact positions without a surface normal use an unshifted/reliable origin. Add a thin-wall occlusion test with enemy inside blast radius on the protected side, paired with an exposed enemy.

## Validation notes, not additional bug findings

- Catalog ID and mount server validation is present; remote clients cannot submit arbitrary damage definitions through the current RPC surface.
- Projectile movement/impact executes on authority, movement and DefinitionId replicate, projectiles stop on visibility blockers, and lifespan/range are bounded.
- HUD input blocking is local and server match-end guards remain in CanAct.
- Cooking explicitly includes the dynamic arsenal asset directory.
- Asset tests now compare actual mesh object paths and cover both normal and Titan entries, addressing the earlier fallback-only test gap.
- Current combat tests exercise impact, EMP, freeze, corrosion, projectile contact, guided steering, artillery initial gravity and mount selection. They do not yet exercise chain traversal, blast cover, effect expiry or remote-client replication. These are validation gaps, not evidence those systems fail.
- Dead-shooter drain resurrection was considered but excluded as a reported bug: catalog Drain is Beam-only and synchronous, so there is no normal in-flight Drain path in this implementation.
