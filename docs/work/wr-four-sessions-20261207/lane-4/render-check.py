"""Capture an isolated Xvfb game window; never touch another editor."""
import os, subprocess, time
from pathlib import Path
from PIL import ImageGrab
root=Path('/home/hiepcao/IronDawn'); out=root/'docs/work/wr-four-sessions-20261207/lane-4'
x=subprocess.Popen(['Xvfb',':94','-screen','0','1280x720x24','-nolisten','tcp'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
game=None
try:
    time.sleep(1)
    if x.poll() is not None: raise RuntimeError('Isolated X display unavailable')
    env=os.environ.copy(); env['DISPLAY']=':94'
    with (out/'render.stdout.log').open('w') as log:
        game=subprocess.Popen(['/home/hiepcao/Applications/Unreal_Engine_5.4.4/Engine/Binaries/Linux/UnrealEditor',str(root/'IronDawn.uproject'),'/Game/Maps/Arena','-game','-windowed','-ResX=1280','-ResY=720','-unattended','-nosound','-nop4','-useeventloop=false','-ddc=IronDawnLocalDDC','-NoZenAutoLaunch','-abslog='+str(out/'render.log')],env=env,stdout=log,stderr=subprocess.STDOUT)
        time.sleep(25)
        print('game alive before capture:',game.poll() is None)
        ImageGrab.grab(xdisplay=':94').save(out/'startup-render.png')
finally:
    for p in [game,x]:
        if p and p.poll() is None:
            p.terminate()
            try: p.wait(timeout=8)
            except subprocess.TimeoutExpired: p.kill(); p.wait()
