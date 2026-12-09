# Fenrir walking review

Reviewed assigned implementation, walking automation and appearance integration. Read-only review; no implementation changes. Existing build/test success is reported by the parent task, not independently rerun here.

## Findings

1. **P2: stance foot orientation changes while planted.** `Source/IronDawn/IDWalkingMesh.cpp:107-121` retains the foot rotation from the freshly reconstructed current pose; that pose already includes the new pelvis `LegRotation` at lines 183-190. Consequently the visible sole rotates with `LegYaw` on every turning frame even while `Feet[Side].Position` remains stationary and `bSwing` is false. An idle turn therefore twists the support foot continuously before its repositioning step. Store a world rotation with the foot contact and retain it through stance; move toward the desired yaw during swing. Validate the rendered L4/L5 world rotation during an idle 90-degree turn, asserting support rotation stays fixed until lift.

2. **P2: planted-foot assertions do not verify the rendered contact, hiding unreachable-target slip.** `Source/IronDawn/IDWalkingMesh.cpp:95` silently shortens any requested contact outside 98% of leg reach; the solver then renders that shortened target without updating `Feet[Side].Position`. `Source/IronDawn/IDWalkingTests.cpp:23-47` checks only this stored position and bone lengths, so it passes even if the visible ankle drifts away from the supposed planted point. Current movement coverage uses only 180 units/s. The gait uses a minimum 0.14-second swing and permits only one swinging leg, so at higher speeds the support target can become unreachable before support changes. Measure `GetComponentTransform().TransformPosition(Pose[LegBones[Side][3]].GetLocation())` against the stored world contact during stance at the actual Fenrir maximum speed, low frame rates, stopping and turns. If the reach bound is exceeded, trigger/schedule steps from available reach or adapt body/stride motion instead of silently claiming a planted contact. Exact maximum-speed error is unmeasured in this review; parent requested to validate it.

## Other observations

Pose hierarchy rebuilding and three-segment rotation application are internally consistent on source inspection. Appearance switching resets the rig, and the new renderer is scoped to Frame 2. Tests exercise target alternation, lift, segment lengths, torso rotation, stopping and appearance reset. Ground-contact height, airborne/death/teleport reset, real component tick ordering and network movement are not exercised by the new test (it invokes UpdateWalking directly in an empty world).

## Follow-up review — resolution status

Both original P2 findings are **resolved in the reviewed source**:

- **Support rotation:** `IDWalkingMesh.h` now stores world-space contact, start and target quaternions. `IDWalkingMesh.cpp:123` converts the retained world quaternion back into component space for the rendered foot. Lines 178 and 196 capture and interpolate rotation only during swing. Ground contact initialization also accounts for the traced surface normal. The added automation compares the actual rendered support-foot world quaternion before and after an idle aim turn.
- **Rendered ankle reach:** Swing duration now scales with rig reach and current speed (`IDWalkingMesh.cpp:138-141,181`), and an already-running idle recovery step shortens when acceleration requires it (`:189-192`). Automation measures actual world-space ankle positions against contact targets through acceleration from an idle turn at full Heavy speed and subsequent 15 FPS motion. Parent reports the original 4.589 cm error reproduced before this fix and maximum error of 0.001 cm after it at both 60 and 15 FPS. These numerical results are parent-run evidence, not an independent test run by this reviewer.

The enlarged automation also covers backpedal orientation, falling release, landing/reset after relocation, raised-floor tracing, death release and loadout changes. A real-world-tick scenario has been added to exercise CharacterMovement-to-renderer ordering rather than only direct UpdateWalking calls; the parent is still validating that scenario and the final mandatory suite.

**No remaining important correctness findings in the assigned source scope.** Existing 98% reach clamping remains a defensive fallback, so the new bounded contact-error regression should remain in place. Multiplayer motion and visual fidelity to the user reference still require environment/visual verification; source inspection and the reported automation do not establish those claims.
