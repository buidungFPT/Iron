"""Launch IronDawn as listen server (skips the front end), screenshot the combat HUD and the deploy panel (H key via XTest).
Run: python3 docs/work/hud-polish/shoot.py  (needs the X display; keep the game window focused, do not touch keyboard)."""
import ctypes, os, struct, subprocess, sys, time
from PIL import Image

OUT = '/home/hiepcao/IronDawn/docs/work/hud-polish/shots'
os.makedirs(OUT, exist_ok=True)
ROOT = '/home/hiepcao/IronDawn'
UE = '/home/hiepcao/Applications/Unreal_Engine_5.4.4/Engine/Binaries/Linux/UnrealEditor'
log = open(f'{OUT}/game.log', 'w')
game = subprocess.Popen([UE, f'{ROOT}/IronDawn.uproject', '/Game/Maps/Arena?listen', '-game', '-windowed',
                         '-ResX=2160', '-ResY=1000', '-WinX=0', '-WinY=0', '-useeventloop=false',
                         '-ddc=IronDawnLocalDDC', '-NoZenAutoLaunch', '-nosound', '-vulkan', '-FeatureLevelES31',
                         '-ExecCmds=stat none'], stdout=log, stderr=subprocess.STDOUT)

x11 = ctypes.cdll.LoadLibrary('libX11.so.6')
xtst = ctypes.cdll.LoadLibrary('libXtst.so.6')
x11.XOpenDisplay.restype = ctypes.c_void_p
dpy = ctypes.c_void_p(x11.XOpenDisplay(None))


def key(sym):
    code = x11.XKeysymToKeycode(dpy, x11.XStringToKeysym(sym.encode()))
    xtst.XTestFakeKeyEvent(dpy, code, True, 0); x11.XFlush(dpy); time.sleep(.08)
    xtst.XTestFakeKeyEvent(dpy, code, False, 0); x11.XFlush(dpy)


class XImage(ctypes.Structure):
    _fields_ = [('width', ctypes.c_int), ('height', ctypes.c_int), ('xoffset', ctypes.c_int), ('format', ctypes.c_int),
                ('data', ctypes.c_void_p), ('byte_order', ctypes.c_int), ('bitmap_unit', ctypes.c_int),
                ('bitmap_bit_order', ctypes.c_int), ('bitmap_pad', ctypes.c_int), ('depth', ctypes.c_int),
                ('bytes_per_line', ctypes.c_int), ('bits_per_pixel', ctypes.c_int)]


x11.XDefaultRootWindow.restype = ctypes.c_ulong
x11.XGetImage.restype = ctypes.POINTER(XImage)
x11.XGetImage.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_int, ctypes.c_int, ctypes.c_uint, ctypes.c_uint, ctypes.c_ulong, ctypes.c_int]


def shot(name, w=2400, h=1080):
    root = x11.XDefaultRootWindow(dpy)
    img = x11.XGetImage(dpy, root, 0, 0, w, h, 0xFFFFFFFF, 2).contents
    buf = ctypes.string_at(img.data, img.bytes_per_line * img.height)
    full = Image.frombuffer('RGB', (img.width, img.height), buf, 'raw', 'BGRX', img.bytes_per_line, 1)
    # Keep only the game window (window at 0,0 with a 36 px title bar, client capped at 1600x900); never save the rest of the desktop.
    full.crop((0, 36, 1600, 936)).save(f'{OUT}/{name}.png')
    print('SHOT', name, img.width, img.height, img.bits_per_pixel, flush=True)


try:
    time.sleep(45)  # load map + deploy
    shot('combat_1')
    time.sleep(6)
    shot('combat_2')
    key('h'); time.sleep(2)
    shot('deploy')
    key('h'); time.sleep(1)
finally:
    game.terminate()
    try:
        game.wait(20)
    except subprocess.TimeoutExpired:
        game.kill()
print('exit', game.returncode)
