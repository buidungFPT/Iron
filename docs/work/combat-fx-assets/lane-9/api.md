# CombatFX audio API

All assets live under `/Game/CombatFX/Audio/` and are generated from `Scripts/CombatFX/synth_sfx.py` as mono 44.1 kHz 16-bit PCM.

| Asset(s) | Group | Length | Loop | Routing |
|---|---|---:|:---:|---|
| SFX_Fire_Kinetic_01/02/03 | hitscan/projectile kinetic fire | 0.15/0.18/0.21s | no | ATT_Combat + SC_CombatShot |
| SFX_Fire_Rotary | rotary fire | 0.12s | no | ATT_Combat + SC_CombatShot |
| SFX_Fire_Energy, SFX_Fire_Plasma | beam/chain energy fire | 0.24/0.31s | no | ATT_Combat + SC_CombatShot |
| SFX_Fire_Rocket | guided/projectile rocket fire | 0.58s | no | ATT_Combat + SC_CombatShot |
| SFX_Fire_Artillery | artillery fire | 1.65s | no | ATT_CombatLarge + SC_CombatShot |
| SFX_Fire_Shotgun | multi-pellet kinetic fire | 0.36s | no | ATT_Combat + SC_CombatShot |
| SFX_Beam_Loop, SFX_Flame_Loop | sustained beam/flame beds | 1.35/1.60s | yes | ATT_Combat + SC_CombatShot |
| SFX_Impact_Metal_01/02/03 | robot/metal impacts | 0.20/0.24/0.18s | no | ATT_Combat + SC_CombatImpact |
| SFX_Impact_Ground | ground impact | 0.42s | no | ATT_Combat + SC_CombatImpact |
| SFX_Impact_Shield | shield impact | 0.30s | no | ATT_Combat + SC_CombatImpact |
| SFX_Explosion_Small/Large | explosive impacts | 0.90/2.40s | no | ATT_CombatLarge + SC_CombatImpact |
| SFX_Death_Robot | death: blast, collapse, debris | 2.35s | no | ATT_CombatLarge + SC_CombatImpact |
| SFX_Status_Burn/Freeze/EMP/Corrode | status onset stingers | 0.28s each | no | ATT_Combat + SC_CombatShot |

`ATT_Combat` is spatialized with approximately 300–5700 cm falloff; `ATT_CombatLarge` reaches approximately 6000 cm. `SC_CombatShot` allows 6 voices with StopFarthestThenOldest; `SC_CombatImpact` allows 8.

Suggested catalog mapping: `Hitscan` + Kinetic → Kinetic variants; `Projectile` → Kinetic or Rocket by explosive family; `Guided` → Rocket; `Artillery` → Artillery; `Beam` → Beam/Flame loop and Energy fire; `Chain` → Energy/Plasma. Damage kind `Explosive` selects Explosion/Impact Ground, `Energy` selects Shield, and robot/death events select Death Robot. Effects Burn/Freeze/EMP/Corrosion map to the matching Status asset.
