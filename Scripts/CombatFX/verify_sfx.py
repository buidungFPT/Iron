#!/usr/bin/env python3
import math, sys, wave, struct
from pathlib import Path
ROOT=Path(__file__).parent/'Generated'/'Audio'; errors=[]; rows=[]
for p in sorted(ROOT.glob('*.wav')):
    with wave.open(str(p),'rb') as w:
        ch,sw,sr,n=w.getnchannels(),w.getsampwidth(),w.getframerate(),w.getnframes(); raw=w.readframes(n)
    vals=struct.unpack('<'+'h'*(len(raw)//2),raw) if sw==2 else []
    peak=max((abs(v)/32768 for v in vals),default=0); mean=(sum(vals)/32768/len(vals)) if vals else 0; dur=n/sr if sr else 0
    ok=ch==1 and sw==2 and sr==44100 and peak<=10**(-1/20)+1e-4 and abs(mean)<.002 and 0.05<=dur<=3.0
    if p.stem.endswith('_Loop') and vals: ok=ok and abs(vals[0]-vals[-1])/32768 < .12
    if not ok: errors.append(p.name)
    rows.append((p.name,dur,peak,mean,'OK' if ok else 'FAIL'))
print('name                          seconds peak    dc        status')
for name,d,pk,dc,st in rows: print(f'{name:28} {d:7.3f} {pk:6.3f} {dc:+.5f} {st}')
if errors: print('SFX_FAIL',len(errors),*errors); sys.exit(1)
print(f'SFX_OK {len(rows)}')
