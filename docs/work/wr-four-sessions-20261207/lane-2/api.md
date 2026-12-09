# Lane 2 API / implementation plan
Local prototype only; never authorize network rewards/builds from client saves.
Preserve existing progression methods and v1 save slot. Add reflected inventory/loadout records, version 2 migration; GUIDs identify instances, weapon definition IDs remain catalog IDs.
Chassis hardpoints agreed with lane 1: 0 Medium/Medium, 1 Light/Light, 2 Heavy/Heavy. Five stable slot IDs. No Titan inventory in this lane.
`GetCombatBuild(Slot, Out)` returns validated FIDLoadoutSnapshot: robot instance/slot ID, chassis/level, weapon definitions/levels/damage scales, health/speed/damage multipliers and support IDs/effects. Lane 4 must resolve this on authority and pass values to lane 1; no controller changes here.
`GetInventory`, `GetLoadout`, `EquipWeapon`, `UpgradeWeapon`, `EquipSupport`, `UpgradeSupport`, `TrainPilotSkill`, `UpgradeSpecialization`, `SelectSpecialization`, `AwardMatchOnce`, `ProduceComponents`, `CraftWeapon` planned below.
Verification: locked Unreal build/full automation; migration, compatibility, double equip, insufficient credits, support stats, persistence, duplicate rewards. Snapshot originals in before/ because Git is unavailable.
Economy constants and support content are IronDawn design, not live WR balance. No shop/payment/backend. No source outside lane 2 ownership.

## Implemented (headers are authoritative)
Include `IDProgression.h`, `IDInventoryCatalog.h`. New records in `IDInventoryTypes.h`; implementation in `IDProgressionInventory.cpp`.
```
FIDLoadoutSnapshot Build;
if (Progress->GetCombatBuild(Slot, Build)) {
    // authority: Robot->ApplyCombatLoadout(Build.Archetype, Build.WeaponIds);
    // lane 1/4 adapter applies HealthScale, DamageScale, SpeedScale,
    // per-hardpoint WeaponDamageScales and support fields below.
}
FIDLoadoutRecord Record;
Progress->GetLoadout(Slot, Record);
Progress->UpgradeWeapon(Record.Weapons[0]);
Progress->TrainPilotSkill(Record.Pilot, 1);
Progress->AwardMatchOnce(AuthoritativeStableMatchId, bWon, Kills);
```
GetCombatBuild leaves Out untouched on failure. It checks inventory ownership, exact mounts, duplicate instances across five builds. Support IDs INDEX_NONE mean absent. `GetInventory()` is read-only; equip requires owned, unassigned instance (same target is a no-op). `RecruitSupport(Kind, DefinitionId)` is local credit-based recruitment, not monetization. Catalog `IDInventoryCatalog::Supports()` enumerates IDs 0/1 per support kind. Starter support kind 0 is granted once during v1 migration for every slot. PilotName remains profile display name, not equipped pilot identity.
Pilot skill 1 damage, 2 durability, 3 speed; one selectable skill, train/retrain costs 100. Support level max 12, upgrade costs 150*level. Pilot bonus .01*level for trained stat. Drone 0 repair .001*level maximum-health fraction/sec; drone 1 adds .01*level damage. Mothership 0/1 orbital repair .15+.01*level; turret 0/1 adds .01*level orbital repair. These representative entries share behavior where stated; not full WR parity.
Basic specialization 4 sequential cells, then attack/defense 5 cells each; upgrades cost 200*(next cell). Basic always active; unlocked branch permanent bonuses survive deselection; selected branch adds passive bonus. ActiveModule INDEX_NONE until base complete, then 0 repair (RepairFraction=.2), 1 damage boost (runtime must implement activation). Module cooldown/charge remains combat-owned. No legacy passive-module inventory.
Robot level health +5% per level above 1; weapon damage +6%; all multipliers additive within a stat and weapon damage scale combines with DamageScale at runtime. Units: fractions/dimensionless; existing weapon ranges remain UE cm.
Workshop produces 10 components for 100 local credits immediately; crafting consumes 100 components for owned catalog weapon; no real-time queue/backend. Local task: complete 3 unique matches, claim 300 credits once. No online rating/intel fabrication.
Legacy AwardMatch remains non-idempotent for API compatibility; integrations MUST call AwardMatchOnce with persistent authoritative match ID. Local ledger never pruned (prevents replay after restart); local save is neither trusted nor transactional server storage. Save failures log warnings, APIs report accepted in-memory transactions; no online durability guarantee.
Legacy EquipRobot retains level by slot and changes chassis, reusing unequipped starter weapons or granting missing starter weapons. This preserves existing prototype free-chassis selection; it is not a paid robot acquisition economy. Stable RobotId identifies the existing slot robot across chassis customization.

## Shared build blocker observed
Locked build on this lane compiled progression but failed linking `IDGameMode.cpp` references to `FUniqueNetIdWrapper::ToString() const`. Lane 4 owns Build.cs; please verify the required engine module dependency (CoreOnline) against UE5.4, then rerun locked build/test. Lane 2 does not change shared build dependencies or match code.
Second locked build compiled all lane-2 files successfully, but concurrent lane-1 `IDRobot.cpp:249` failed: `auto* Part = HardpointMeshes[I]` cannot deduce pointer from TObjectPtr. Owner should use `.Get()` or an explicit pointer type. No lane-2 source changes required.
