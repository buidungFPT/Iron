# RONIN Scout + Animation Blueprint Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** RONIN replaces Hawk as frame 1 (Scout) visual in match and Hangar, animated by `ABP_Ronin`.

**Architecture:** Pure state function `IDRoninAnim::SelectState` (tested) → `UIDRoninAnimInstance` (C++; proxy samples/blends AnimSequences, bypassing the empty graph) → `ABP_Ronin` asset (parent = that class) created by Python commandlet → `AIDRobot` frame 1 uses RONIN mesh + ABP class.

**Tech Stack:** UE 5.4.4 C++, Unreal Automation tests, UE Python commandlet.

**Spec:** `docs/superpowers/specs/2026-12-09-ronin-scout-animbp-design.md`

## Global Constraints
- Do not change Scout stats, weapons, mounts, save, roster, or other frames' behavior.
- Only replicated data drives animation (velocity, Health, AbilityActiveRemaining).
- Mesh `/Game/Models/forge_mecha/ronin_04/Robot_ronin_04`; clips in same folder: Sentinel, Run, SwordSlash, HitChest, HitHead, Knockback.
- No git commit (user rule). Glb orientation already verified: `FitModel` yaw -90 faces +X, no extra yaw.

## Review Focus
- Death while dashing/hit → must end in Knockback held (priority test).
- Continuous damage (automatic fire) → hit clip must not restart every bullet (test: hit not re-triggered while playing).
- Bot/remote robot (no local controller) → state from replicated velocity only (logic takes plain inputs).
- Respawn/new pawn → fresh anim instance starts at Sentinel (default state Idle).
- Dedicated server (NullRHI) → no crash when ABP asset missing (fallback to C++ class).

---

### Task 1: State selection + AnimInstance
**Files:** Create `Source/IronDawn/IDRoninAnimInstance.h/.cpp`, `Source/IronDawn/IDRoninAnimTests.cpp`.
**Produces:** `enum class EIDRoninAnimState : uint8 { Idle, Run, Dash, Hit, Dead }`; `IDRoninAnim::SelectState(float Speed, bool bDashing, bool bHitPlaying, bool bDead) -> EIDRoninAnimState` (Run when Speed > 30); `IDRoninAnim::RunRate(float Speed, float MaxSpeed) -> float` clamp [0.5,1.5]; `UIDRoninAnimInstance` with `UPROPERTY(EditDefaultsOnly)` sequences, blend 0.2 s.
- [ ] Test `IronDawn.RoninAnim.StatePriority`: dead beats all; dash beats hit/run; hit beats run; speed 10 → Idle, 200 → Run; RunRate(1300,650)=1.5, (100,650)=0.5.
- [ ] Build + run test → fails before implementation, passes after.

### Task 2: Robot + Hangar wiring
**Files:** Modify `Source/IronDawn/IDRobot.cpp` (frame 1 mesh, set anim class in `ApplyImportedAppearance`), `Source/IronDawn/IDHangarDisplay.cpp` (frame 1 path, loop Sentinel).
- [ ] Frame 1 skeletal = RONIN; anim class = `ABP_Ronin_C` if loadable else `UIDRoninAnimInstance`; other frames clear anim class (`SetAnimInstanceClass(nullptr)`).
- [ ] Build passes; full `bash Scripts/test.sh` passes.

### Task 3: ABP asset + docs
**Files:** Create `Scripts/Models/create_ronin_abp.py`; update `docs/work/model-import/README.md`, `README.md`.
- [ ] Commandlet creates `/Game/Models/forge_mecha/ronin_04/ABP_Ronin` (parent UIDRoninAnimInstance, skeleton ronin_04_Skeleton), reload in fresh process verifies parent + skeleton.
