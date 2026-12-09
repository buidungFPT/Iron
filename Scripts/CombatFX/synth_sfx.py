#!/usr/bin/env python3
"""Deterministic original combat SFX synthesizer; stdlib only."""
import math, random, struct, wave
from pathlib import Path
SR=44100; OUT=Path(__file__).parent/'Generated'/'Audio'; RNG=random.Random(90417)

def clamp(x): return max(-0.98,min(0.98,x))
def env(t,d,attack=.004,release=.02):
    a=min(1.0,t/max(attack,1e-6)); r=min(1.0,max(0.0,(d-t)/max(release,1e-6)))
    return a*r
def noise(n, smooth=.12):
    x=0.0; out=[]
    for _ in range(n): x += smooth*(RNG.uniform(-1,1)-x); out.append(x)
    return out
def write(name, data):
    mean=sum(data)/max(1,len(data))
    data=[x-mean for x in data]
    peak=max(abs(x) for x in data) or 1
    scale=10**(-1/20)/peak if peak>10**(-1/20) else 1.0
    vals=[int(clamp(x*scale)*32767) for x in data]
    with wave.open(str(OUT/(name+'.wav')),'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes(b''.join(struct.pack('<h',v) for v in vals))
def tone(dur, f0, f1, body=.5, hiss=.2, tail=3.0):
    n=max(1,int(dur*SR)); ns=noise(n,.2); out=[]; ph=0
    for i in range(n):
        t=i/SR; p=i/max(1,n-1); f=f0+(f1-f0)*p; ph += 2*math.pi*f/SR
        e=env(t,dur,.003,min(.03,dur*.25))*math.exp(-tail*p)
        out.append(e*(body*(math.sin(ph)+.25*math.sin(2*ph)) + hiss*ns[i]))
    return out
def burst(dur, base, kind=0):
    n=int(dur*SR); ns=noise(n,.28); out=[]; ph=0
    for i in range(n):
        t=i/SR; p=i/max(1,n-1); ph += 2*math.pi*(base*(1+2.5*math.exp(-35*t)))/SR
        e=env(t,dur,.0015,min(.04,dur*.3))*math.exp(-3.4*p)
        click=math.sin(ph*3.1)*math.exp(-900*t)
        out.append(e*(.48*ns[i]+.40*math.sin(ph)+.12*click))
    return out
def impact(dur, base, metallic=False):
    a=tone(dur,base,base*.35,.42,.58,4.5); n=len(a)
    if metallic:
        for i in range(n): a[i]+=0.20*math.sin(2*math.pi*base*2.7*i/SR)*math.exp(-5*i/n)
    return a
def loop(dur, base, flame=False):
    n=int(dur*SR); out=[]
    for i in range(n):
        p=i/n; ph=2*math.pi*base*i/SR
        if flame: v=.48*math.sin(ph)+.3*math.sin(ph*1.71)+.35*RNG.uniform(-1,1)
        else: v=.5*math.sin(ph)+.18*math.sin(ph*.51)+.18*RNG.uniform(-1,1)
        out.append(v*.72)
    # periodic seam with a short equal-power crossfade
    k=min(512,n//8)
    head=out[:k]; tail=out[n-k:]
    for j in range(k):
        q=j/k; out[j]=head[j]*(1-q)+tail[j]*q; out[n-k+j]=tail[j]*(1-q)+head[j]*q
    out[-1]=out[0]
    return out

def main():
    OUT.mkdir(parents=True,exist_ok=True)
    fires={'SFX_Fire_Kinetic_01':(.15,150),'SFX_Fire_Kinetic_02':(.18,190),'SFX_Fire_Kinetic_03':(.21,125),'SFX_Fire_Rotary':(.12,260),'SFX_Fire_Energy':(.24,520),'SFX_Fire_Plasma':(.31,330),'SFX_Fire_Rocket':(.58,105),'SFX_Fire_Artillery':(1.65,72),'SFX_Fire_Shotgun':(.36,95)}
    for i,(name,(d,f)) in enumerate(fires.items()): write(name,burst(d,f,i))
    write('SFX_Beam_Loop',loop(1.35,180)); write('SFX_Flame_Loop',loop(1.6,92,True))
    for name,d,f,m in [('SFX_Impact_Metal_01',.20,820,1),('SFX_Impact_Metal_02',.24,1040,1),('SFX_Impact_Metal_03',.18,620,1),('SFX_Impact_Ground',.42,78,0),('SFX_Impact_Shield',.30,410,0)]: write(name,impact(d,f,m))
    write('SFX_Explosion_Small',tone(.9,110,42,.25,.75,2.8)); write('SFX_Explosion_Large',tone(2.4,72,28,.35,.72,1.8))
    death=tone(1.8,88,30,.3,.7,2.2); death += tone(.55,430,90,.5,.35,5.0); write('SFX_Death_Robot',death)
    for name,f in [('SFX_Status_Burn',680),('SFX_Status_Freeze',1200),('SFX_Status_EMP',940),('SFX_Status_Corrode',310)]: write(name,tone(.28,f,f*.45,.42,.28,5.5))
    print('SYNTH_OK',len(list(OUT.glob('*.wav'))))
if __name__=='__main__': main()
