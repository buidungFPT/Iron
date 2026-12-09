# Mech feel result

Initial SHA-256 (before changes):

0e9d64bedf133f70c5fcdf199418735369d0a26956978b368a991537663402c2  Source/IronDawn/IDRobot.h
da4a12b9b904bc696bdae36261c77c0ee1e9ed7138ff2a406831336a9b6fa017  Source/IronDawn/IDRobot.cpp

Implementation and playtest notes will be appended after the code change.

Defaults by chassis (loadout 0/1/2/3): acceleration 2100/2600/1500/1100 cm/s²; braking 1700/2200/1050/800 cm/s²; hull turn 135/170/95/75 deg/s; turret turn 280/320/220/180 deg/s; turret limits 55/65/45/35 degrees. `bMoveRelativeToHull` defaults true.

Changes: controller yaw no longer directly rotates the actor; hull and turret yaw are rate limited, hardpoints follow turret yaw, movement can be compared against hull-relative mode, movement acceleration/braking are profile-driven, spring-arm lag/collision are enabled, and procedural shot/hit/step offsets are applied in Tick.

Playtest checklist: verify heavy chassis visibly accelerates and brakes more slowly; hold forward while rotating camera; verify turret remains bounded and muzzle traces follow it; test wall camera collision; compare low scalability settings; test shot recoil, damage shake and walking bob; verify bot SetControlRotation still tracks targets.
Camera shake is scaled by editable `CameraShakeIntensity` (default 1.0), allowing low-quality presets or playtest tuning to set it to 0.

Verification: TDD automation source was added before production changes. Unreal build/editor was intentionally not run per task instruction; compile and automation execution remain for the test/build lane.
