# Lane 4 — UI/controller integration (in progress)
Own IDFrontEnd.*, IDHUD.*, IDController.*, FrontEnd/Integration tests, README.
Plan: preserve Slate visual style; expose actual inventory hardpoints/upgrades/support, local mode selection, match-controlled roster/spawn/Titan deployment, per-hardpoint HUD/status, honest local rewards, persistent input settings. Validate with locked build + full automation after all three DONE markers, then rendered/multi-client checks where available.
Dependencies: lane 2 snapshot ownership/validation and equip signatures; lane 1 snapshot adapter; lane 3 request-deploy, mode choice, roster/spawn/charge replication. Initial UI can be built independently; no edits to lanes 1–3 before all DONE.
Git unavailable; originals stored in lane-4/before. No commit/push or extra agents. API contract must resolve server-owned builds; local saves only standalone. No online economy from client state.

## Implemented contract
- `AIDController::FrontEndMode`: only standalone opening menu; selected implemented mode configured after ResetRound and before next tick.
- `DeployFromFrontEnd`: validates five saved builds, ResetRound clears preview/old roster, registers stable robot instance GUIDs + match-local Titan GUID, requests selected slot. New pawn replaces preview; camera/input resume after success.
- `ServerRequestDeployment(SlotId, BeaconIndex=-1)`: own-controller RPC; no client chassis/stats/charge. Calls match validation, then standalone-only GetCombatBuild → ApplyCombatLoadout → ApplySupportBuild. Network deployment uses server starter roster/base stats; no client save sent or trusted. GUID/chassis must match registered roster for standalone.
- Match death timer preserves cooldown but only automatically restarts bots; human HUD explicitly chooses slot/spawn. No live switching or suicide-for-Titan button.
- Legacy ServerEquipWeapon refuses when controller has a match roster, closing cycle/equip bypass of inventory. Isolated weapon fixtures retain equipment APIs.
- Tick consumes ended non-custom standalone results with AwardMatchOnce(MatchId). HUD never grants rewards; online has no local economy reward.
- AddYawInput/AddPitchInput apply Config=Game AimSensitivity (.25..2), optional inverted vertical axis for both touch and mouse; SetAimSettings persists configuration.
- FrontEnd.Deployment regression covers snapshot stats/mounts, selected mode, live/invalid request rejection, legacy equip rejection, explicit redeploy after death, spent slot rejection.

All three READY/DONE read before cross-lane edits. Minimal cross-lane edits: IDGameMode.cpp bot-only death auto-redeploy; IDRobot.cpp match equipment guard. No art/arena/model edits. Evidence and limits in result.md/coverage.md.
