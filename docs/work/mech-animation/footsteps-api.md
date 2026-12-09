# Mech animation footstep audio API

Assets import to `/Game/MechAnim/Audio/` as mono 44.1 kHz, 16-bit PCM SoundWave assets. Step variants are `SFX_Step_Light_01..03`, `SFX_Step_Medium_01..03`, `SFX_Step_Heavy_01..03`, and `SFX_Step_Titan_01..03`; generated durations are approximately 0.19s, 0.27s, 0.40s, and 0.62s respectively. Heavier classes use lower fundamentals, longer bodies, and stronger sub-bass.

Additional assets are `SFX_Servo_Loop` (1.50s seamless joint-motor loop), `SFX_Servo_Stop` (0.22s vent/stop), `SFX_Land_Heavy` (0.78s), and `SFX_Collapse` (1.55s, under 3s). `ATT_Footstep` is spatialized with approximately 200–4000cm falloff; Titan steps use `ATT_FootstepTitan` to approximately 6000cm. `SC_Footstep` permits 8 voices and resolves with `StopFarthestThenOldest`.

Gameplay should select a random variant without repeating the immediately previous variant, apply pitch variation within ±3%, and scale volume with mech speed. Looping is enabled only for `SFX_Servo_Loop`.
