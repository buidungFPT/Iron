# Robot geometry redesign

Goal: replace the shared box robot with original industrial geometry, using only Unreal basic shapes and the existing project paint material. No War Robots assets or reference geometry were imported.

Implemented in Source/IronDawn/IDRobot.cpp and IDRobot.h:
- Frame 0: asymmetric shield and counterweight, offset cannon.
- Frame 1: narrow inclined hull and paired cooling fins.
- Frame 2: broad forge hull with side mantles and rear reactor.
- Frame 3: crown frame with paired rear towers and vents.
- Separate feet, shin, knee, thigh, hip, spine and sensor components.
- Shared two-color dynamic paint per robot; hull color varies by frame and accent by team.
- Appearance selection follows replicated loadout/Titan/team properties. Decorative geometry has no collision; existing capsule remains the gameplay collider.

Verification:
- Scripts/build.sh initially blocked by read-only engine chmod. Built successfully via bundled dotnet and UnrealBuildTool using a temporary copy of the existing XML config cache.
- Direct build exit 0; compiled IDRobot.cpp and linked libUnrealEditor-IronDawn.so.
- Scripts/test.sh exit 0 (native match rules and Unreal automation).
- Reviewed source diff against pre-edit backups in /tmp/robot-before.cpp and /tmp/robot-before.h. No gameplay stats/RPC logic changed.

Logs: /tmp/irondawn-robot-build-direct.log and /tmp/irondawn-robot-tests.log.

Limits: these are assembled static low-poly models, not sculpted/skinned production meshes. No gait animation was added. Visual appearance has not been inspected in a rendered game session. No claim of legal clearance is made. No commit or push. Git status unavailable: the provided .git directory is not a valid repository.
