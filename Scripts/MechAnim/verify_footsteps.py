#!/usr/bin/env python3
import math, struct, sys, wave
from pathlib import Path
ROOT=Path(__file__).parent/'Generated'/'Audio'; errors=[]; rows=[]
for p in sorted(ROOT.glob('*.wav')):
    with wave.open(str(p),'rb') as w: ch,sw,sr,n=w.getnchannels(),w.getsampwidth(),w.getframerate(),w.getnframes(); raw=w.readframes(n)
    vals=struct.unpack('<'+'h'*(len(raw)//2),raw) if sw==2 else []
    peak=max((abs(v)/32768 for v in vals),default=0); dc=sum(vals)/32768/max(1,len(vals)); dur=n/sr if sr else 0
    ok=ch==1 and sw==2 and sr==44100 and peak<=10**(-1/20)+1e-4 and abs(dc)<.002 and .05<=dur<=3
    if p.stem.endswith('_Loop') and vals: ok &= abs(vals[0]-vals[-1])/32768 < .12
    rows.append((p.name,dur,peak,dc)); errors += [] if ok else [p.name]
for name,d,pk,dc in rows: print(f'{name:26} {d:5.3f}s peak={pk:.3f} dc={dc:+.5f}')
if len(rows)!=16 or errors: print('STEP_SFX_FAIL',len(errors),*errors); sys.exit(1)
print('STEP_SFX_OK',len(rows))
