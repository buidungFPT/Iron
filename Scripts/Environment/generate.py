"""Original deterministic desert scenery; Python + Pillow, no downloaded assets."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFilter, ImageChops
import math, random, json
ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'Assets/Environment/Desert'
OUT.mkdir(parents=True, exist_ok=True)
rng = random.Random(714)
N = 512

def texture(name, color, grit, style):
    # Periodic broad mottling plus fine aggregate; edges wrap for seamless tiling.
    pixels = []
    grid = [[rng.uniform(-1,1) for _ in range(8)] for _ in range(8)]
    for y in range(N):
        for x in range(N):
            gx,gy=x/64,y/64; ix,iy=int(gx),int(gy)
            fx,fy=gx-ix,gy-iy; fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy)
            broad=((grid[iy][ix]*(1-fx)+grid[iy][(ix+1)%8]*fx)*(1-fy)+(grid[(iy+1)%8][ix]*(1-fx)+grid[(iy+1)%8][(ix+1)%8]*fx)*fy)*8
            ripple = math.sin(y*math.tau/32 + math.sin(x*math.tau/N)*2)*4 if style=='sand' else 0
            v = rng.gauss(0,grit)+broad+ripple
            pixels.append(tuple(max(0,min(255,int(c+v))) for c in color))
    im = Image.new('RGB',(N,N)); im.putdata(pixels)
    d=ImageDraw.Draw(im)
    if style in ('asphalt','concrete','rock'):
        for _ in range(2400):
            x,y=rng.randrange(N),rng.randrange(N); r=rng.choice([1,1,2,3]); v=rng.randint(-25,22)
            d.ellipse((x,y,x+r,y+r), fill=tuple(max(0,min(255,c+v)) for c in color))
        for _ in range(5):
            x,y=rng.randrange(N),rng.randrange(N); pts=[(x,y)]
            for j in range(9):
                x+=rng.randrange(-14,20); y+=rng.randrange(5,18); pts.append((x,y))
            d.line(pts,fill=tuple(int(c*.65) for c in color),width=1)
    if style=='bark':
        for y in range(8,N,32):
            d.line([(0,y),(N,y)],fill=(65,49,31),width=4)
            d.line([(0,y+4),(N,y+4)],fill=(134,103,65),width=2)
    if style=='leaf':
        for y in range(0,N,32):
            d.line([(0,y),(N,y+100)],fill=(63,91,38),width=3)
    # Periodic detail avoids the uniform spray-noise look at gameplay distances.
    height = Image.new('L', (N,N))
    hp=[]
    for y in range(N):
        for x in range(N):
            wave=math.sin(math.tau*y/64+1.8*math.sin(math.tau*x/N))
            layers=math.sin(math.tau*(y*5+x)/N)+.45*math.sin(math.tau*y/32)
            v=128 + (18*wave if style=='sand' else 14*layers if style=='rock' else 0)
            hp.append(int(max(0,min(255,v+rng.gauss(0,2 if style=='sand' else 5)))))
    height.putdata(hp)
    hd=ImageDraw.Draw(height)
    if style in ('concrete','rock','asphalt'):
        for _ in range(900):
            x,y=rng.randrange(N),rng.randrange(N);r=rng.choice([1,1,2])
            hd.ellipse((x,y,x+r,y+r),fill=rng.randrange(90,155))
    if name=='T_Roof':
        for y in range(0,N,64):
            hd.line([(0,y),(N,y)],fill=80,width=3)
            d.line([(0,y),(N,y)],fill=(43,51,53),width=3)
            for x in range(16,N,64):
                d.ellipse((x,y+7,x+3,y+10),fill=(139,132,107))
                hd.ellipse((x,y+7,x+3,y+10),fill=170)
    elif style=='concrete':
        # Broad mineral stains read at distance, pores read close to the camera.
        stain=Image.new('RGB',(N,N),(255,255,255));sd=ImageDraw.Draw(stain)
        for _ in range(45):
            x,y=rng.randrange(N),rng.randrange(N);r=rng.randrange(6,25)
            sd.ellipse((x-r,y-r,x+r,y+r),fill=(225,223,218))
        im=ImageChops.multiply(im,stain.filter(ImageFilter.GaussianBlur(8)))
        d=ImageDraw.Draw(im)
    # Smooth wrapped derivatives make tangent normals without embossed colour noise.
    height=height.filter(ImageFilter.GaussianBlur(.65))
    h=height.load(); norms=[];orm=[]
    base_rough={'sand':235,'concrete':208,'asphalt':226,'rock':220,'bark':215,'leaf':190}[style]
    for y in range(N):
        for x in range(N):
            dx=(h[(x+1)%N,y]-h[(x-1)%N,y])/255*2.5
            dy=(h[x,(y+1)%N]-h[x,(y-1)%N])/255*2.5
            inv=1/math.sqrt(dx*dx+dy*dy+1)
            # DirectX normal-map convention for Unreal.
            norms.append((round((-dx*inv*.5+.5)*255),round((dy*inv*.5+.5)*255),round((inv*.5+.5)*255)))
            depression=max(0,128-h[x,y])
            ao=max(170,255-int(depression*.65))
            rough=max(110,min(250,base_rough+int((h[x,y]-128)*.5)))
            metal=0
            if name=='T_Roof':rough=max(90,rough-65);metal=160
            orm.append((ao,rough,metal))
    im.save(OUT/(name+'.png'))
    normal=Image.new('RGB',(N,N));normal.putdata(norms);normal.save(OUT/(name+'_N.png'))
    packed=Image.new('RGB',(N,N));packed.putdata(orm);packed.save(OUT/(name+'_ORM.png'))

for args in [
 ('T_Sand',(168,139,94),5,'sand'),('T_Concrete',(163,153,129),6,'concrete'),
 ('T_Asphalt',(54,57,56),8,'asphalt'),('T_Rock',(148,110,77),6,'rock'),
 ('T_Roof',(83,91,90),5,'concrete'),('T_Bark',(99,77,47),5,'bark'),
 ('T_Leaf',(57,80,33),5,'leaf')]: texture(*args)

class Mesh:
    def __init__(self): self.vertices=[];self.faces=[]
    def vertex(self,p): self.vertices.append(p); return len(self.vertices)
    def tri(self,a,b,c): self.faces.append((a,b,c))
    def quad(self,a,b,c,d): self.tri(a,b,c);self.tri(a,c,d)
    def save(self,name):
        lines=['# Original IronDawn environment mesh; units cm']
        lines += ['v %.5f %.5f %.5f'%p for p in self.vertices]
        # Per-face planar UVs; materials use world-space mapping except leaves/bark.
        for face in self.faces:
            for j in range(3): lines.append('vt %s %s'%((0,1,0)[j],(0,0,1)[j]))
        # Hard face normals prevent smoothed triangles shading across entire walls.
        for f in self.faces:
            a,b,c=[self.vertices[v-1] for v in f]
            u=[b[i]-a[i] for i in range(3)];v=[c[i]-a[i] for i in range(3)]
            n=[u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]]
            length=math.sqrt(sum(t*t for t in n));assert length>0
            lines.append('vn %.7f %.7f %.7f'%tuple(t/length for t in n))
        lines.append('s off')
        for i,f in enumerate(self.faces): lines.append('f '+' '.join(f'{v}/{i*3+j+1}/{i+1}' for j,v in enumerate(f)))
        (OUT/(name+'.obj')).write_text('\n'.join(lines)+'\n')

# Chamfered unit building: same 100 cm footprint as engine cube, centered.
m=Mesh(); ring=[(-44,-50),(44,-50),(50,-44),(50,44),(44,50),(-44,50),(-50,44),(-50,-44)]
for z in [-50,50]:
    for x,y in ring:m.vertex((x,y,z))
for i in range(8):j=(i+1)%8;m.quad(i+1,j+1,j+9,i+9)
for i in range(1,7):m.tri(1,i+2,i+1);m.tri(9,i+9,i+10)
m.save('SM_ChamferBlock')

# Bent tapered palm trunk, base at zero, height 900cm.
m=Mesh(); rings=13;sides=9
for k in range(rings):
    t=k/(rings-1);cx=55*t*t;cy=22*math.sin(t*2);rad=26*(1-t*.65)
    for j in range(sides):
        a=j*math.tau/sides;m.vertex((cx+rad*math.cos(a),cy+rad*math.sin(a),900*t))
for k in range(rings-1):
    for j in range(sides):
        a=k*sides+j+1;b=k*sides+(j+1)%sides+1;m.quad(a,b,b+sides,a+sides)
for j in range(1,sides-1):m.tri(1,j+2,j+1);m.tri((rings-1)*sides+1,(rings-1)*sides+j+1,(rings-1)*sides+j+2)
m.save('SM_PalmTrunk')

# Individually tapered palm leaflets along curved fronds; no transparent cards.
m=Mesh()
for frond in range(13):
    a=frond*math.tau/13; length=310+(frond%3)*40
    def center(t):return (55+math.cos(a)*length*t,20+math.sin(a)*length*t,900+150*math.sin(t*math.pi*.85)-130*t*t)
    for k in range(13):
        t=.08+k*.067; p=center(t);q=center(min(1,t+.09))
        width=65*math.sin(t*math.pi)**.6
        for side in [-1,1]:
            tip=(p[0]+math.cos(a+.95*side)*width,p[1]+math.sin(a+.95*side)*width,p[2]-15)
            va=m.vertex(p);vb=m.vertex(tip);vc=m.vertex(q);m.tri(va,vb,vc)
            # Opposite winding is supplied through two-sided foliage material.
m.save('SM_PalmCrown')

# Angular sedimentary formation, deliberately irregular rather than scaled spheres.
m=Mesh();sides=11
for k,(z,radius) in enumerate([(0,1),(.18,1.08),(.55,.9),(.85,.78),(1,.5)]):
    for j in range(sides):
        a=j*math.tau/sides;r=radius*(1+.13*math.sin(j*8.3+k))
        m.vertex((math.cos(a)*r*50,math.sin(a)*r*50,z*100))
for k in range(4):
    for j in range(sides):
        a=k*sides+j+1;b=k*sides+(j+1)%sides+1;m.quad(a,b,b+sides,a+sides)
for j in range(1,sides-1):m.tri(45,45+j,46+j)
m.save('SM_DesertRock')
(OUT/'ORIGIN.txt').write_text('Original IronDawn procedural environment artwork. Generated by Scripts/Environment/generate.py. No third-party model or texture sources. Seed 714. Rebuild with Python 3 and Pillow.\n')
(OUT/'manifest.json').write_text(json.dumps({'textures':sorted(p.name for p in OUT.glob('*.png')),'meshes':sorted(p.name for p in OUT.glob('*.obj'))},indent=2))
print('Generated',len(list(OUT.glob('*.png'))),'textures and',len(list(OUT.glob('*.obj'))),'meshes',OUT)
