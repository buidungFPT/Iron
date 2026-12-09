# Scorpion sliding fix

## Root cause and scope
The previous implementation only enabled procedural walking for Frame 2 (Fenrir). Frame 0 (Scorpion, the default Assault chassis appearing in the user's screenshot) still rendered the combined rigid static mesh. Movement tests that only selected Fenrir missed this deployment gap. Already-running native Editor/game processes also predate the rebuilt component and must be restarted.

Implemented an additive Scorpion skeletal skin from the downloaded FBX's original part hierarchy and hinge pivots, using 100% rigid weights per armor/leg part and the same single M_standard59 material. Frame 0 now selects it and enables the same planted-foot solver as Fenrir. The original static asset/source FBX are preserved. No chassis selection, combat stats or other chassis changed. No commit/push.

## Changes
- Scripts/Models/rig_scorpion.py: reproducible Blender conversion, authored pivots/hierarchy, normalized B/Head/L1–L4 names, additive generated FBX.
- Scripts/Models/import_scorpion_walking.py: import/reimport only /Game/Models/wr_scorpion/Walking/Robot_ScorpionWalking, preserve original material, validate bone names and write import report.
- Content/Models/wr_scorpion/Walking/: generated mesh and skeleton.
- Source/IronDawn/IDRobot.cpp: use skeletal Scorpion, retain static fallback; enable walking for Frame 0 as well as 2. IDWalkingMesh.h comment broadened; solver unchanged.
- Source/IronDawn/IDWalkingTests.cpp: run locomotion contract on BOTH chassis; verify actual skin weights and skinned sole vertices remain stationary during stance, not only abstract ankle/contact transforms. Optional -WalkingCapture renders a short actual World/CharacterMovement preview.
- README/model-import notes updated to accurate chassis coverage.

## Validation
- Regression red: FenrirWalking passed; ScorpionWalking failed because selected chassis had no initialized walking rig (/tmp/irondawn-scorpion-red.log).
- Blender export and Unreal import/reimport succeeded. 20 bones, one original M_standard59 material; import.json and rig.json capture asset details. Importer reimport issue found by review and fixed. Original source FBX has no smoothing-group metadata; import logs contain that warning, no import errors.
- Editor build succeeded (/tmp/irondawn-scorpion-build-render.log).
- Required bash Scripts/test.sh: standalone C++ match check and all 20 Unreal tests passed, exit 0 (/tmp/irondawn-scorpion-final-tests.log; tests.json). This includes previously failing unrelated tests after concurrent work fixed them; this task did not modify those systems.
- Both movement tests: actual weighted sole contact, alternating swing, yaw/aim separation, maximum chassis speed at 60/15 FPS, airborne/landing/death/teleport, raised ground, switching chassis, real CharacterMovement/component ticks passed. Maximum ankle error <=0.001 cm in tested maximum-speed scenarios.
- Reviewer found no remaining important findings; review.md.

## Render evidence and remaining limits
Opt-in captures run with a real Vulkan renderer and transient test world. Early captures were too dark; the base-color capture mode triggered a VulkanRHI assertion, so it was replaced with normal final-color capture, explicit lights/manual exposure and waiting for material compilation. This renderer/debug issue does not occur in the passing NullRHI locomotion suite. Final normal-color Vulkan render passed BOTH locomotion tests, exit 0 (/tmp/irondawn-scorpion-render.log), producing 60 frames per chassis. Inspected several Scorpion frames: leg/foot articulation changes across steps; the fixture lighting/material appearance remains dark/grayscale and does not establish final arena shading. The GIF/MP4 preview applies gamma correction only (no geometry/motion edits), from the real captured frames. Files: docs/work/scorpion-walking/scorpion-walking.{gif,mp4}.

Exact War Robots animation fidelity, multiplayer smoothing, and Hawk/Kid walking are not verified/implemented. Preview scene is an automated renderer fixture, not a screen recording of the arena HUD. To load the fix, close existing game windows and restart Unreal Editor before Play; simply Stop/Play in a process that loaded the old module is insufficient.

Final full-suite rerun also exit 0, 20/20 Success, zero failed (report timestamp 2026.12.07-20.10.08). stdout ends before the last test due to buffering; the matching engine log and report include SelectionLifecycle. Copied per-test states to tests.json to avoid later shared-report overwrites.
