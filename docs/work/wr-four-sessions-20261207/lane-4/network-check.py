"""Local smoke check only; owns and stops only processes it starts."""
import subprocess, time
from pathlib import Path
root=Path('/home/hiepcao/IronDawn')
out=root/'docs/work/wr-four-sessions-20261207/lane-4'
exe='/home/hiepcao/Applications/Unreal_Engine_5.4.4/Engine/Binaries/Linux/UnrealEditor-Cmd'
common=[exe,str(root/'IronDawn.uproject'),'-unattended','-NullRHI','-nosound','-nop4','-useeventloop=false','-ddc=IronDawnLocalDDC','-NoZenAutoLaunch','-NoAsyncLoadingThread']
processes=[]; files=[]
def start(name,args):
    f=(out/(name+'.stdout.log')).open('w'); files.append(f)
    p=subprocess.Popen(common+args+['-abslog='+str(out/(name+'.log'))],stdout=f,stderr=subprocess.STDOUT)
    processes.append(p); return p
try:
    server=start('network-server',['/Game/Maps/Arena','-server','-port=17877'])
    for _ in range(40):
        time.sleep(.5)
        p=out/'network-server.log'
        if p.exists() and 'listening on port' in p.read_text(errors='replace'): break
        if server.poll() is not None: break
    clients=[start('network-client-'+str(i),['127.0.0.1:17877?Name=Lane4Client'+str(i),'-game']) for i in range(2)]
    time.sleep(22)
    print('alive before stop:',[p.poll() is None for p in processes])
finally:
    for p in processes:
        if p.poll() is None: p.terminate()
    for p in processes:
        try: p.wait(timeout=8)
        except subprocess.TimeoutExpired: p.kill(); p.wait()
    for f in files: f.close()
