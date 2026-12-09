from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]; D=ROOT/'Scripts/CombatFX/Generated/Meshes'
EXPECTED=['SM_FX_MuzzleStar','SM_FX_MuzzleCone','SM_FX_Tracer','SM_FX_BeamCyl','SM_FX_Ring','SM_FX_ShieldShell','SM_FX_Debris_A','SM_FX_Debris_B','SM_FX_Debris_C','SM_FX_SmokePuff','SM_FX_RocketBody','SM_FX_Spark']
for n in EXPECTED:
 p=D/f'{n}.fbx'; t=p.read_text(); assert p.exists() and 'UV0' in t and 'Material::FX' in t
 v=int(re.search(r'Vertices: \*(\d+)',t).group(1))//3; pv=int(re.search(r'PolygonVertexIndex: \*(\d+)',t).group(1)); tris=pv//3; assert tris<=300
 print(f'{n:22} vertices={v:3} triangles={tris:3} UV0=OK')
print('FX_MESHES_VERIFY_OK',len(EXPECTED))
