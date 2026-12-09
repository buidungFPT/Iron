# SDD ledger — plan: docs/superpowers/plans/2026-12-09-ronin-scout-animbp.md
Ruling: no git repo → no worktree/commits; ledger lives here — user rule forbids commits anyway — none.
Pre-flight: Task 2 consumes UIDRoninAnimInstance (Task 1); Task 3 consumes its class path /Script/IronDawn.IDRoninAnimInstance. No conflict.
Task 1: Ruling: pre-existing UHT error (BlueprintReadWrite on private IDRobot.h:153-154, source edited 14:24 after last good build 09:55) blocked any build — added meta AllowPrivateAccess="true", no behavior change — if wrong, those two props just stay Blueprint-visible as before.
Task 1: Ruling: user chose fix-build — IDRobot.cpp include order (IDRobot.h first), IDBotController.cpp deref FBasedPosition with * — minimal compile fixes, no behavior change.
Task 1: Ruling: build had ~10 more pre-existing compile errors (IDController bIsCameraMoveableWhenPaused→GetWorld()->, IDShop UObject-by-value→FIDShopData struct + public save fields, IDUINotice include→Widgets/SBoxPanel.h, IDRobot FMath::NormalizeAxis→FRotator::, IDUIAudio EIDUISSound typo, IDBotController FindPathToLocationSynchronously args/UNavigationPath, IDProgressionTests TestTrue(void Grant), TSharedRef::IsValid in two test files→TSharedPtr) — user chose option 1; each is the minimal compile fix — if owner intended otherwise, behavior of shop save/bot unstuck path may need review.
Task 1: complete (RED: IDRoninAnimInstance.h not found; GREEN: IronDawn.RoninAnim.* 2/2 Success)
Task 2: Ruling: added IronDawn.RoninAnim.ScoutWiring after wiring code (not watched RED) — plan only required build+suite; test still pins Scout mesh/anim class/hit/death — low.
Task 3: Ruling: unity blobs collided on per-file anonymous-namespace UI colors (IDLobbyPanels/IDUIShop/IDUITasks/IDUIMail/IDFrontEnd/IDHUD) — set bUseUnity=false in IronDawn.Build.cs instead of renaming in 6 files — cost: slower full rebuilds.
Task 3: Ruling: full suite crashed (Fatal: subsystem "created in Package instead of GameInstance") in pre-existing tests IDRewardsTests/IDShopTests/IDTasksTests — gave NewObject a transient UGameInstance outer; these tests use test-only save slots or none — low.
Task 3: Ruling: ImportedRobotAppearance expected "hawk" → changed to "ronin" (intended swap); RONIN bounds 272.6 cm vs 260 due to Interchange PhysicsAsset driving component bounds → unassigned PhysicsAsset on Robot_ronin_04 (robots use capsule collision only) — cost: none for gameplay; culling uses mesh bounds like Hawk did.
Task 2/3: full suite after RONIN: see Saved/TestReports/index.json
Final review: fresh reviewer (opus). No critical.
Final: fixed Hangar RONIN frozen while paused — IronDawn.Hangar.Display RED→GREEN (SetTickableWhenPaused), suite 65/68 (3 pre-existing).
Final: fixed guns hovering over dead RONIN — IronDawn.RoninAnim.DeathHidesGuns RED→GREEN (hide hardpoints on Scout death), suite 65/68.
Final: Ruling: guns still hover during SwordSlash dash (root drops) — attaching guns to hand socket is a design decision for the user (spec kept hardpoints out of scope) — cost: visible ~1.5 s per dash.
Final: minor (deferred): pose pop when switching mid-blend; Idle/Run flicker without hysteresis at 30 cm/s; one-frame proxy lag / possible bind-pose first frame; outgoing clip advances at rate 1; bHitHeadNext naming reads backwards; no assert for hit-not-restarted during automatic fire.
Follow-up (user approved): guns attached to RONIN hand bones (slot 0 hand_R, rest hand_L; absolute rotation/scale, turret aim) — IronDawn.RoninAnim.GunsInHands RED→GREEN, suite 73/73.
