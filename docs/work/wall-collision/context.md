# Robot passing through desert buildings

User confirmed physical robot movement through walls, not HUD nameplate occlusion.

Root cause: collision instances were registered while imported static meshes were still compiling asynchronously. A fresh-process capsule sweep test failed against building faces. Preloading mesh BodySetup before arena creation made the same test pass. UStaticMesh::GetBodySetup waits for the async BodySetup property in UE 5.4.

Changes:
- Source/IronDawn/IDArena.cpp: obtain collision mesh BodySetup before registering each collidable instance group.
- Source/IronDawn/IDIntegrationTests.cpp: IronDawn.Integration.DesertWallCollision sweeps an 85/140 robot capsule into four faces of all 12 buildings.

Verification:
- Scripts/build.sh: passed (requires engine write access outside sandbox).
- Scripts/test.sh: exit 0, 79/79 automation tests passed; standalone match rules also passed.
- Separate fresh editor process, only DesertWallCollision: exit 0, passed.
- Logs: /tmp/irondawn-wall-build.log, /tmp/irondawn-wall-tests.log, /tmp/irondawn-wall-green.log.
- Reviewed diff against pre-edit snapshots in /tmp; only the two source files above changed by this task.

No manual Play-in-Editor verification. Restart editor to load rebuilt module and recreate arena. No commit/push. Git metadata is unavailable in this workspace (git status reports not a git repository).
