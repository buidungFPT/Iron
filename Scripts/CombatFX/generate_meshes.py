from pathlib import Path
import math, random

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Scripts/CombatFX/Generated/Meshes'; OUT.mkdir(parents=True,exist_ok=True)
SEED=18427

def write_fbx(name, verts, faces):
    tris=[]
    for f in faces:
        for i in range(1,len(f)-1): tris.append((f[0],f[i],f[i+1]))
    normals=[]; uvs=[]
    xmin=min(x for x,y,z in verts); xmax=max(x for x,y,z in verts); span=max(xmax-xmin,1)
    for a,b,c in tris:
        p,q,r=verts[a],verts[b],verts[c]; u=[q[i]-p[i] for i in range(3)]; v=[r[i]-p[i] for i in range(3)]
        n=[u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]]; l=math.sqrt(sum(x*x for x in n)) or 1; normals.append([x/l for x in n])
        for idx in (a,b,c):
            x,y,z=verts[idx]; uvs.append(((x-xmin)/span, math.atan2(z,y)/(2*math.pi)+.5))
    flat=lambda xs: ','.join(str(round(x,6)) for x in xs)
    inds=[]
    for t in tris: inds += [t[0],t[1],-t[2]-1]
    txt=f'; FBX 7.4 ASCII\nFBXHeaderExtension: {{ FBXHeaderVersion: 1003, FBXVersion: 7400 }}\nObjects: {{ Geometry: 1, "Geometry::{name}", "Mesh" {{ Vertices: *{len(verts)*3} {{ a: {flat([x for p in verts for x in p])} }} PolygonVertexIndex: *{len(inds)} {{ a: {flat(inds)} }} LayerElementNormal: 0 {{ MappingInformationType: "ByPolygon", ReferenceInformationType: "Direct", Normals: *{len(normals)*3} {{ a: {flat([x for n in normals for x in n])} }} }} LayerElementUV: 0 {{ Name: "UV0", MappingInformationType: "ByPolygonVertex", ReferenceInformationType: "Direct", UV: *{len(uvs)*2} {{ a: {flat([x for uv in uvs for x in uv])} }}, UVIndex: *{len(uvs)} {{ a: {flat(range(len(uvs)))} }} }} LayerElementMaterial: 0 {{ MappingInformationType: "AllSame", ReferenceInformationType: "IndexToDirect", Materials: *1 {{ a: 0 }} }} }} Material: 2, "Material::FX", "" {{ ShadingModel: "Unlit" }} }} Connections: {{ C: "OO",1,0 C: "OO",2,0 }}\n'
    (OUT/f'{name}.fbx').write_text(txt)
    return len(tris)

def prism(length,r,n=8,x0=0):
    v=[(x,r*math.cos(2*math.pi*i/n),r*math.sin(2*math.pi*i/n)) for x in (x0,x0+length) for i in range(n)]
    return v,[(i,(i+1)%n,n+(i+1)%n,n+i) for i in range(n)]

def main():
    S={}; S['SM_FX_MuzzleCone']=prism(100,30,6,-100); S['SM_FX_BeamCyl']=prism(100,1,8)
    v=[];f=[]
    for k in range(6):
        a=k*math.pi/3; dy,dz=45*math.cos(a),45*math.sin(a); b=len(v);v += [(0,-dy,-dz),(0,dy,dz),(100,dy*.15,dz*.15),(100,-dy*.15,-dz*.15)];f.append((b,b+1,b+2,b+3))
    S['SM_FX_MuzzleStar']=(v,f)
    S['SM_FX_Tracer']=([(0,0,0),(100,0,0),(50,4,0),(50,-4,0),(50,0,4),(50,0,-4)],[(0,2,4),(0,4,3),(0,3,5),(0,5,2),(1,4,2),(1,3,4),(1,5,3),(1,2,5)])
    v=[];f=[];n=16
    for i in range(n): a=2*math.pi*i/n;v += [(50*math.cos(a),50*math.sin(a),0),(40*math.cos(a),40*math.sin(a),0)]
    for i in range(n): j=(i+1)%n;f.append((2*i,2*j,2*j+1,2*i+1))
    S['SM_FX_Ring']=(v,f)
    v=[(0,0,0)]; seg=12; rings=4
    for r in range(1,rings+1):
        t=math.pi*r/(2*rings)
        for i in range(seg): v.append((50*math.sin(t),50*math.cos(t)*math.cos(2*math.pi*i/seg),50*math.cos(t)*math.sin(2*math.pi*i/seg)))
    f=[(0,1+i,1+(i+1)%seg) for i in range(seg)]
    for r in range(rings-1):
        a=1+r*seg;b=a+seg
        for i in range(seg): f.append((a+i,a+(i+1)%seg,b+(i+1)%seg,b+i))
    S['SM_FX_ShieldShell']=(v,f)
    S['SM_FX_Debris_A']=([(-10,-12,0),(12,-8,3),(8,14,-2),(-6,10,5),(0,0,12)],[(0,1,4),(1,2,4),(2,3,4),(3,0,4)])
    S['SM_FX_Debris_B']=([(-15,-8,-8),(14,-10,-5),(15,9,7),(-12,12,4),(-4,0,15)],[(0,1,2),(0,2,3),(0,4,1),(1,4,2),(2,4,3),(3,4,0)])
    S['SM_FX_Debris_C']=([(-18,-4,-4),(18,-4,-4),(12,5,5),(-12,5,5),(-8,0,10),(8,0,10)],[(0,1,2,3),(0,4,1),(1,4,5),(1,5,2),(2,5,4),(2,4,3),(3,4,0)])
    rng=random.Random(SEED);v=[];f=[];seg=8
    for i in range(6):
        x=-50+20*i;r=50*(1+rng.uniform(-.06,.06));v += [(x,r*math.cos(2*math.pi*j/seg),r*math.sin(2*math.pi*j/seg)) for j in range(seg)]
    for i in range(5):
        for j in range(seg): f.append((i*seg+j,i*seg+(j+1)%seg,(i+1)*seg+(j+1)%seg,(i+1)*seg+j))
    S['SM_FX_SmokePuff']=(v,f); S['SM_FX_RocketBody']=prism(60,10,8); S['SM_FX_Spark']=([(0,0,0),(20,0,0),(10,1.5,0),(10,-1.5,0),(10,0,1.5),(10,0,-1.5)],[(0,2,4),(0,4,3),(0,3,5),(0,5,2),(1,4,2),(1,3,4),(1,5,3),(1,2,5)])
    # Add four fins to rocket
    rv,rf=S['SM_FX_RocketBody'];
    for k in range(4):
        a=k*math.pi/2;y,z=14*math.cos(a),14*math.sin(a);b=len(rv);rv += [(8,y,z),(38,y,z),(8,1.5*y,1.5*z)];rf.append((b,b+1,b+2))
    S['SM_FX_RocketBody']=(rv,rf)
    for name,(v,f) in S.items(): print(name,write_fbx(name,v,f))
if __name__=='__main__': main()
