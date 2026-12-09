#!/usr/bin/env python3
"""Deterministic, original mech animation SFX generator (stdlib only)."""
import math, random, struct, wave
from pathlib import Path

SR = 44100
OUT = Path(__file__).parent / "Generated" / "Audio"
RNG = random.Random(61129)

def env(t, d, attack=0.002, release=0.04):
    return min(1.0, t / max(attack, 1e-6)) * min(1.0, max(0.0, (d-t) / max(release, 1e-6)))

def write(name, data):
    mean = sum(data) / max(1, len(data)); data = [x-mean for x in data]
    peak = max(abs(x) for x in data) or 1.0; scale = min(1.0, 10**(-1/20) / peak)
    vals = [max(-32767, min(32767, int(x*scale*32767))) for x in data]
    with wave.open(str(OUT/(name+'.wav')), 'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR)
        w.writeframes(b''.join(struct.pack('<h', v) for v in vals))

def step(d, base, weight, variant):
    n = int(d*SR); out=[]; phase=0.0
    for i in range(n):
        t=i/SR; p=i/max(1,n-1); phase += 2*math.pi*(base*(1-.45*p))/SR
        e=env(t,d,.0015,min(.09,d*.35))*math.exp(-2.8*p)
        transient=(math.sin(phase*3.7)+.35*math.sin(phase*7.1))*math.exp(-180*t)
        low=math.sin(phase)*.62 + math.sin(phase*.47)*.28
        metal=math.sin(phase*2.9 + variant*.8)*.18*math.exp(-5*p)
        grit=RNG.uniform(-1,1)*.12*math.exp(-18*t)
        out.append(e*(weight*(low+metal)+.30*transient+grit))
    return out

def servo(d=1.5):
    n=int(d*SR); out=[]
    for i in range(n):
        p=i/n; wob=.025*math.sin(2*math.pi*2.1*p); out.append((.42*math.sin(2*math.pi*118*i/SR+wob)+.18*math.sin(2*math.pi*236*i/SR)+.12*RNG.uniform(-1,1))*.7)
    k=min(1024,n//6); head=out[:k]; tail=out[-k:]
    for j in range(k):
        q=j/k; out[j]=head[j]*(1-q)+tail[j]*q; out[-k+j]=tail[j]*(1-q)+head[j]*q
    out[-1]=out[0]; return out

def short(d, f):
    n=int(d*SR); return [env(i/SR,d,.002,d*.5)*(math.sin(2*math.pi*f*i/SR)+.35*RNG.uniform(-1,1))*math.exp(-3*i/n) for i in range(n)]

def main():
    OUT.mkdir(parents=True, exist_ok=True)
    groups=[('Light',3,.19,145,.52),('Medium',3,.27,105,.68),('Heavy',3,.40,72,.86),('Titan',3,.62,48,1.08)]
    for label,count,d,f,w in groups:
        for i in range(1,count+1): write(f'SFX_Step_{label}_{i:02d}', step(d,f,w,i))
    write('SFX_Servo_Loop', servo()); write('SFX_Servo_Stop', short(.22,82))
    write('SFX_Land_Heavy', step(.78,42,1.2,4)); write('SFX_Collapse', step(1.55,55,1.0,7))
    print('STEP_SYNTH_OK', len(list(OUT.glob('*.wav'))))

if __name__ == '__main__': main()
