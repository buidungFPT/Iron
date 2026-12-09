# Original arsenal meshes — completed

Created all 300 original StaticMesh assets in `/home/hiepcao/IronDawn/Content/Weapons/Original`, exact catalog IDs `/Game/Weapons/Original/SM_W000.SM_W000` through `SM_W299.SM_W299`. Two authored materials `M_OriginalHull` and `M_OriginalAccent`. No third-party artwork/downloads, no existing Models content touched.

30 family silhouettes (barrels, coils, rail forks, multi-tube pods, tank-fed projectors, dish emitters) × five mount scales (.7,1,1.3,1.5,1.85) × Standard/Overdrive. Overdrive adds paired armored power banks and top capacitor; Heavy adds mount outriggers; Beta/Alpha adds mounting base. Low-poly source geometry 72–632 vertices. Forward +X; rear mount pivot zero. Nominal medium length ~150 cm; family muzzle maxX spans 111.1–163.1 cm; per-ID `muzzle_x` metadata in `Scripts/Arsenal/Generated/geometry.json`. Medium Cannon verified UE extent [74.55,16.2,21.1], length 149.1 cm. Collision hull generation disabled and mesh navigation disabled; runtime components must keep NoCollision.

Files:
- `/home/hiepcao/IronDawn/Scripts/Arsenal/generate.py`: reproducible Blender generator.
- `/home/hiepcao/IronDawn/Scripts/Arsenal/Generated`: 300 FBXs, source gallery .blend, geometry report.
- `/home/hiepcao/IronDawn/Scripts/Arsenal/import_assets.py`: import/material creation.
- `/home/hiepcao/IronDawn/Scripts/Arsenal/verify_assets.py`: fresh commandlet verification.
- `/home/hiepcao/IronDawn/docs/work/original-arsenal/models-contact-sheet.png`: Blender render visually inspected for 30 silhouettes.
- `/home/hiepcao/IronDawn/docs/work/original-arsenal/models-import.json`: all imported object paths.
- `/home/hiepcao/IronDawn/docs/work/original-arsenal/models-verified.json`: 300 fresh-loaded paths/extents.

Verification:
1. `/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender --background --python Scripts/Arsenal/generate.py` completed, `ARSENAL_GEOMETRY_OK 300`; log `/tmp/irondawn-arsenal-blender.log`.
2. `python3 -m py_compile Scripts/Arsenal/generate.py Scripts/Arsenal/import_assets.py Scripts/Arsenal/verify_assets.py` passed.
3. UE 5.4.4 `UnrealEditor-Cmd IronDawn.uproject -run=pythonscript -script=<absolute script> -unattended -NullRHI -ddc=IronDawnLocalDDC -NoZenAutoLaunch -useeventloop=false`, first importer then fresh verifier, both exit 0. Console logs `/tmp/irondawn-arsenal-import-console.log` and `/tmp/irondawn-arsenal-verify-console.log`. JSON verifier report proves all 300 loaded as StaticMesh, positive physical bounds, exactly two slots, navigation disabled. Shell count confirms 300 mesh .uasset files.

Limitations: intentionally simple original prototype art; no animated barrels, reload rigs, authored UV texture maps, weapon-specific muzzle sockets, or LOD chain. Gallery is Blender source geometry, not a claim of live-game rendering. Static collision disabled on import, runtime NoCollision remains parent responsibility. UE emitted expected sandbox settings-write and revision control checkout warnings; direct package saves succeeded and fresh-load verifier passed. No build/commit/push performed by this worker.
