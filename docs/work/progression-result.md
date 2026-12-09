# Local progression implementation

Implemented Source/IronDawn/IDProgression.h, IDProgression.cpp, IDProgressionTests.cpp.

- Exact agreed UGameInstanceSubsystem API with Blueprint access; SaveGame state retained by UPROPERTY.
- Five hangar slots, default archetypes assault/scout/heavy/assault/scout, selected slot 0, level 1, 2500 credits.
- Robot upgrades belong to the slot, cost 250 * current level, capped at level 12. Equipping another archetype keeps that slot's upgrades.
- Match reward 500 credits for win / 250 otherwise + 75 per kill; XP 200/100 + 10 per kill. Kill contribution clamped 0..100, credits capped at 1 billion, XP at 99000 (account level 100). No integer overflow from untrusted kills.
- Save slot IronDawnProgression_v1, user 0; load at subsystem initialization, save after mutations and on deinitialize. Missing/unrecognized saves create defaults; loaded negative/oversized values and short arrays normalized.
- Local-only prototype economy. Does not authenticate match awards, protect against save editing, provide cloud sync, or feed upgrade stats into replicated combat. Root owns combat/HUD integration. Three archetypes only; Titan combat charge is separate.

## Verification
Automation tests authored before implementation: IronDawn.Progression.Rules and IronDawn.Progression.Persistence. Cover invalid slots/archetypes, upgrade cost/affordability/cap, bounds on rewards, persistence, malformed save normalization and credit saturation. Test saves use GUID-based independent names and delete their own saves; player save never modified by tests.

Engine compilation and automation execution delegated to root's integrated build. RED/GREEN execution was not available independently before shared module creation; tests are not claimed passing. Source inspected for UE5 APIs and bounded integer operations. Save failures emit a warning; API Save is void as contracted, memory state remains usable.
