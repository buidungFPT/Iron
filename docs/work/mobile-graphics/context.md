# Mobile graphics pass

User requests better graphics and confirms mobile is the only current platform. Continue original industrial desert direction already established. Improve original surface art, lighting and antialiasing without changing combat, layouts/collisions, robot imports or UI. No commits. No usable Git metadata. Preserve other running editors and concurrent work.

Plan: generate deterministic 512px base colour/normal/packed occlusion-roughness-metallic surfaces; replace expensive blended world projection with dominant-axis projection (three samples total per opaque material). Keep source/import pipeline reproducible. Enable mobile HDR with FXAA for filmic tonemapping, modest grading and no costly GI/reflections/volumetrics. Tune warm directional/cool sky lighting and limit cascaded shadows to two. Original sources only.

Files: Scripts/Environment/generate.py, import_assets.py, verify_assets.py; Assets/Environment/Desert; Content/Environment/Desert; Source/IronDawn/IDArena.cpp; renderer settings only in Config/DefaultEngine.ini. Backups in /tmp/irondawn-mobile-graphics-before (no config backup containing unrelated sensitive sections).

Verify: Python compile, generate and check texture channels; Unreal import and fresh reload verification; build via installed UBT XML cache; relevant arena automation and required suite; attempt ES3.1 render using private Xvfb + lavapipe if GPU occupied. Desktop/NullRHI do not prove real mobile FPS. Existing project test issues may be unrelated; report observed results honestly.

Current baseline: LDR mobile, no AA explicitly selected, 7 colour-only 512px surfaces, uniform roughness, 3 basecolour samples for world projection, 3 shadow cascades across 140m. GTX1650 4GB; several other Unreal processes must be preserved. No device supplied for actual Android/iOS measurement.

Completed: 21 generated/imported textures, three sample nodes per material verified by serialized graph (GetUsedTextures is unreliable under NullRHI), HDR/FXAA + lighting/shadow pass and broader low ridges. Fresh UBT build passed; 19 tests Success (4 with warnings); fresh asset verification exit0. ES3.1 aerial screenshot captured and inspected after final art corrections. Second angle screenshot also captured successfully in own Xvfb and inspected; it is another overview, not a close-up. See result.md for exact limitations and shell shutdown143 after import/test success. Generator base noise was concurrently changed from sine sum to smooth grid; that change was preserved rather than reverted. No robot/gameplay/UI modifications or commits.
