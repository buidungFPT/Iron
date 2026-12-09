# Fix visible sliding on the default Scorpion

User reports sliding in gameplay after Fenrir-only work; screenshot appears to show Scorpion (Assault, 2 medium weapons). Source confirms Frame 0 remains a rigid static mesh while only Frame 2 has procedural walking. Do not solve by changing the player's chosen chassis or stats.

Plan: regression-test the same locomotion contract on both Scorpion and Fenrir; create an additive Scorpion skeletal asset from the existing FBX's named rigid parts and original hinge pivots; bind it to the existing three-segment planted-foot solver; build and run movement and required project tests. Original source/static asset/materials stay intact. Scope excludes UI, combat, other chassis. No Git repository/commit. Existing running Editors must be restarted to load changed native code.

Source: IDRobot constructor/ApplyImportedAppearance; IDWalkingMesh.{h,cpp}; IDWalkingTests.cpp. Asset source MODEL 3D/Extracted/wr-scorpion/source/[WR] Scorpion.fbx has a parented hierarchy of thigh -> upper leg -> lower leg -> foot on each side; original pivots provide all four joints. Root Scorpion and tower become B and Head; rigid meshes receive 100% weights to their own bone. Preserve hierarchy for tail and doors. Export additive FBX under wr-scorpion/converted and import to /Game/Models/wr_scorpion/Walking.

Acceptance: default Scorpion renderer has a valid rig and skin; actual ankle motion follows planted contacts, alternate lifted steps, full speed/low FPS, backpedal/aim separation and actual component ticks pass for BOTH chassis. Verify materials and weighted vertices. Exact visual match to War Robots is not established by numeric tests; report limitations honestly.
