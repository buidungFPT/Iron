# War Robots reference research — shared handoff

## Goal and completion criteria
User (Vietnamese) requests reliable War Robots documentation to reproduce gameplay feel, weapon/fire/explosion effects, and explicitly authorizes connecting the five existing IronDawn sessions and dividing work. This pass produces sourced research, a source-to-code gap assessment and implementation acceptance criteria. Do not silently claim full parity or implement an unbounded game rewrite. Each lane must finish its research and write its result in this directory; coordinator assembles it. Preserve each session's previous work and report unfinished work separately.

## Constraints and decisions
- Shared workspace /home/hiepcao/IronDawn, UE 5.4.4. No git commit/push, production actions, secrets, or destructive commands. Git metadata previously unusable; check before relying on diff.
- Research-only allocation for this request: no C++/config/assets edits, no builds or running editors from worker lanes. This prevents overlap with previous tasks. Only write each lane's named Markdown result. Do not spawn further agents.
- Prioritize official warrobots.com, publisher help/Steam announcements, official YouTube for visuals; community wiki is secondary and can be stale/uncertain. Browse current sources. Record URL, access date (2026-12-07), version/date where available, evidence vs inference vs proposed original design. Never invent video observations/timestamps or exact parameter values. Do not download copyrighted assets or present recoloring as originality.
- Current code evidence: original arsenal = 30 families x 5 mounts x 2 variants = 300 configurations, not all WR weapon behaviors. Catalog enums include 6 deliveries and 11 effect enum values (None + 10 effects); projectiles support swept impacts, homing and artillery; IDRobot has damage/status logic and MulticastShot still uses DrawDebugLine. Prototype art only. Separate sessions recently changed front-end, movement and map/rules, so verify current source for gaps. No visual gameplay verification yet.

## Source seeds read by coordinator
- https://warrobots.com/news/154 : official 2017 Game Modes article; Beacon Rush spawn/ownership, TDM scoring, custom games. Historical, not proof all present modes unchanged.
- https://warrobots.com/news/403-recap-recent-changes : official rolling recap incl specialization, pilots, leagues, intel, PvE Extermination, Push, rotating queue. Search metadata date conflicts with revised body; do not use metadata alone as recency proof.
- https://warrobots.com/news/1007-war-robots-12-6-update-notes : official search result, must open/verify before asserting parameters.
- https://warrobots.fandom.com/wiki/War_Robots_Wiki:Weapon_Mechanics : secondary mechanics incl Freeze/Blastcharge/Resonance; verify per current item.
- https://www.youtube.com/channel/UCUONs6Dma0w6iDbKUk5cvBg : official videos as visual references, text page access does not prove frame observations.

## Code map (read selectively; no whole-repo scan)
- Source/IronDawn/IDRobot.h/.cpp: movement/turret, weapon firing, ResolveWeaponImpact (~374), MulticastShot (~473), Tick (~544), abilities/status/replication. Names/lines can move.
- IDWeaponCatalog.h/.cpp: FIDWeaponDefinition, mount/effect/delivery types and 300 entries.
- IDWeaponProjectile.h/.cpp: projectile movement/visual mesh, impact, guidance and gravity.
- IDGameMode.h/.cpp, IDGameState*, IDMatchRules*: match modes, beacon rules, deployment/win logic.
- IDHUD.h/.cpp, IDPlayerController*, IDProgression*: UI/hangar/settings, aiming/input/progression (locate names with rg).
- IronDawn.Build.cs, Config/DefaultEngine.ini: engine modules/rendering, mobile constraints. Do not read .env or credentials.
- docs/work/original-arsenal/result.md: last arsenal verification/limitations, not proof latest changes still pass.

## Allocation: existing five sessions
1. Coordinator / robot-design session: source index, cross-lane consistency, final gap matrix and prioritized implementation sequence. Own context.md, index.md, result.md only.
2. Session 01a25032-27f8-7782-906a-cdcce6d8f0b0 (gameplay): combat, targeting, damage/shields/status, abilities/Titan, loadouts/support/progression. Output gameplay.md.
3. Session 01a25028-34e2-7c62-9308-ce075d15caa5 (run project): weapons visual/audio pipeline reference: muzzle, tracer/beam, impact, splash, burn/smoke, persistent statuses, robot destruction, UE5.4/mobile reproduction strategy. Output effects.md.
4. Session 01a25068-4d5f-7d53-9e6f-e075d790bbb6 (movement): movement/feet/turret/camera/aim/input feel, motion references and reproducible measurement checklist, acknowledge previous interrupted movement work. Output movement.md.
5. Session 01a25031-5239-7142-a57b-6ff63f9047c2 (map): modes, spawn/beacons/match lifecycle, tactical map scale/cover/LOS/objective layout, mobile and multiplayer validation. Output modes-maps.md.

## Required result format / verification
Vietnamese preferred. Each result: concise findings; per-claim URLs and date/version; current code evidence with file:line; confirmed gaps vs unknowns; P0/P1/P2 implementation slices with test/visual acceptance; list files edited and actual checks performed; remaining blockers. Prefer tables for comparisons. No huge excerpts. Reference links alone are not visual validation. Coordinator reads all four files and checks links/coverage before final report.

## Progress
2026-12-07: identified exactly five sessions with cwd /home/hiepcao/IronDawn. Four other sessions are notLoaded; they can be resumed by explicit user-authorized send_message_to_thread. Common sources and scoped code surveyed before allocation. No worker dispatched at handoff creation.

Dispatch result: all four existing-session messages FAILED with `thread/resume failed ... already has an active writer (code -32600)`. No task delivery is assumed. Fallback authorized parallel research in this thread: existing arsenal_catalog agent owns gameplay.md; existing arsenal_models agent owns effects.md; a fresh isolated movement_research agent owns movement.md. Coordinator additionally owns modes-maps.md plus index/result. Do not write other lanes' files. This thread supports four concurrent agents total, so do not claim five sessions were successfully connected.

Completed: all three fallback workers delivered their assigned reports; coordinator read each, corrected common handoff enum count, completed modes-maps.md and source index/result. Research only; no runtime changes or new gameplay test claims. Existing session coordination remains unavailable due to active-writer tool errors. Next implementation should start from the staged acceptance criteria in result.md and lane reports.
