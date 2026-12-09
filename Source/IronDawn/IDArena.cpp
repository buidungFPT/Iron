#include "IDArena.h"
#include "IDGameMode.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/PostProcessVolume.h"
#include "Materials/MaterialInstanceDynamic.h"

void IDBuildArena(UWorld* World)
{
 if(!World) return;
 UStaticMesh* Cube=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
 UStaticMesh* Cylinder=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
 auto Mesh=[](const TCHAR* Name){ return LoadObject<UStaticMesh>(nullptr,*FString::Printf(TEXT("/Game/Environment/Desert/%s.%s"),Name,Name)); };
 UStaticMesh* Block=Mesh(TEXT("SM_ChamferBlock"));
 UStaticMesh* Rock=Mesh(TEXT("SM_DesertRock"));
 UStaticMesh* Trunk=Mesh(TEXT("SM_PalmTrunk"));
 UStaticMesh* Crown=Mesh(TEXT("SM_PalmCrown"));
 UMaterialInterface* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Materials/M_Arena.M_Arena"));
 auto Surface=[&](const TCHAR* Name,FLinearColor Color){
  UMaterialInterface* Parent=LoadObject<UMaterialInterface>(nullptr,*FString::Printf(TEXT("/Game/Environment/Desert/%s.%s"),Name,Name));
  UMaterialInstanceDynamic* M=UMaterialInstanceDynamic::Create(Parent?Parent:Base,World);
  if(M) M->SetVectorParameterValue(TEXT("BodyTint"),Color);
  return M;
 };
 auto Sand=Surface(TEXT("M_Sand"),FLinearColor::White);
 auto Stone=Surface(TEXT("M_Rock"),FLinearColor::White);
 auto Wall=Surface(TEXT("M_Concrete"),FLinearColor(1.f,.97f,.88f));
 auto Pale=Surface(TEXT("M_Concrete"),FLinearColor(.82f,.88f,.9f));
 auto Concrete=Surface(TEXT("M_Concrete"),FLinearColor(.62f,.64f,.62f));
 auto Steel=Surface(TEXT("M_Roof"),FLinearColor(.62f,.72f,.76f));
 auto Rust=Surface(TEXT("M_Concrete"),FLinearColor(.62f,.28f,.15f));
 auto Trim=Surface(TEXT("M_Concrete"),FLinearColor(.95f,.62f,.2f));
 auto White=Surface(TEXT("M_Concrete"),FLinearColor(1.25f,1.25f,1.15f));
 auto Blue=Surface(TEXT("M_Roof"),FLinearColor(.28f,.65f,.92f));
 auto Asphalt=Surface(TEXT("M_Asphalt"),FLinearColor::White);
 auto Glass=Surface(TEXT("M_Glass"),FLinearColor::White);
 auto Bark=Surface(TEXT("M_Bark"),FLinearColor::White);
 auto Leaf=Surface(TEXT("M_Leaf"),FLinearColor::White);
 auto SkyMaterial=Surface(TEXT("M_Sky"),FLinearColor::White);

 // Mesh/material/collision groups batch hundreds of facade and foliage details.
 AActor* Scenery=World->SpawnActor<AActor>();
 if(!Scenery) return;
 Scenery->Tags.Add(TEXT("DesertRelayScenery"));
 USceneComponent* Root=NewObject<USceneComponent>(Scenery);
 Scenery->SetRootComponent(Root); Scenery->AddInstanceComponent(Root); Root->RegisterComponent();
 TMap<FString,UInstancedStaticMeshComponent*> Groups;
 auto Shape=[&](UStaticMesh* M,FVector P,FVector S,UMaterialInterface* Mat,float Yaw=0.f,bool Collision=true,bool Shadow=true){
  if(!M) return;
  const FString Key=FString::Printf(TEXT("%p_%p_%d_%d"),M,Mat,Collision,Shadow);
  UInstancedStaticMeshComponent*& C=Groups.FindOrAdd(Key);
  if(!C){
   // Imported meshes may still be compiling on first load. Wait for their
   // collision data before registering instances so physics bodies are created.
   if(Collision) M->GetBodySetup();
   C=NewObject<UInstancedStaticMeshComponent>(Scenery);
   Scenery->AddInstanceComponent(C); C->SetupAttachment(Root);
   C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(M);
   if(Mat) C->SetMaterial(0,Mat);
   C->SetCollisionProfileName(Collision?TEXT("BlockAll"):TEXT("NoCollision"));
   C->SetCastShadow(Shadow); C->SetCanEverAffectNavigation(Collision); C->RegisterComponent();
  }
  C->AddInstance(FTransform(FRotator(0,Yaw,0),P,S));
 };
 auto Box=[&](FVector P,FVector S,UMaterialInterface* M,float Yaw=0.f,bool Collision=true,bool Shadow=true){ Shape(Cube,P,S,M,Yaw,Collision,Shadow); };
 auto Building=[&](FVector P,FVector Footprint,int32 Floors,UMaterialInterface* Paint){
  const float H=Floors*260.f;
  Shape(Block?Block:Cube,P+FVector(0,0,H*.5f),FVector(Footprint.X,Footprint.Y,H/100),Paint);
  // Roof slab, projecting floor bands, recessed windows and vertical columns.
  Shape(Block?Block:Cube,P+FVector(0,0,H+16),FVector(Footprint.X+.35f,Footprint.Y+.35f,.32f),Concrete,0,false);
  for(int32 Floor=0;Floor<Floors;++Floor){
   const float Z=Floor*260.f+145;
   for(int32 Face:{-1,1}){
    for(int32 Col=-1;Col<=1;++Col){
     const float X=Col*Footprint.X*23;
     Box(P+FVector(X,Face*(Footprint.Y*50+2),Z),FVector(Footprint.X*.2f,.06f,1.15f),Glass,0,false,false);
     Box(P+FVector(X,Face*(Footprint.Y*50+10),Z-65),FVector(Footprint.X*.22f,.25f,.12f),White,0,false);
    }
    Box(P+FVector(0,Face*(Footprint.Y*50+7),Floor*260.f+30),FVector(Footprint.X+.15f,.18f,.2f),Concrete,0,false);
    for(int32 Col=-1;Col<=1;++Col){
     Box(P+FVector(Face*(Footprint.X*50+2),Col*Footprint.Y*23,Z),FVector(.06f,Footprint.Y*.2f,1.15f),Glass,0,false,false);
    }
   }
  }
  for(int32 Side:{-1,1}){
   Box(P+FVector(Side*(Footprint.X*50-25),0,H+75),FVector(.18f,Footprint.Y,.9f),Paint,0,false);
   Box(P+FVector(0,Side*(Footprint.Y*50-25),H+75),FVector(Footprint.X,.18f,.9f),Paint,0,false);
  }
  Box(P+FVector(0,0,H+85),FVector(1.8,2.1,1.4),Steel,0,false);
  for(int32 I=-2;I<=2;++I) Box(P+FVector(I*27,0,H+158),FVector(.08,1.7,.04),Concrete,0,false,false);
  Box(P+FVector(Footprint.X*28,0,H+130),FVector(.12,.12,2.5),Steel,0,false);
  Box(P+FVector(Footprint.X*28,0,H+240),FVector(1.4,.12,.12),Trim,0,false);
  // Ground-level loading door and sloping metal awning, outside collision hull.
  Box(P+FVector(0,-Footprint.Y*50-3,100),FVector(1.5,.08,1.9),Steel,0,false,false);
  Box(P+FVector(0,-Footprint.Y*50-50,215),FVector(2.1,1.25,.1),Steel,0,false);
 };

 // Explicit sky background remains visible on mobile without atmospheric rendering.
 UStaticMesh* SkySphere=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Sphere.Sphere"));
 Shape(SkySphere,FVector::ZeroVector,FVector(2000.f),SkyMaterial,0,false,false);
 Box(FVector(0,0,-50),FVector(110,75,1),Sand);
 // Sandstone perimeter and irregular, layered cliffs hide the rectangular world edge.
 for(int32 Side:{-1,1}){
  Box(FVector(0,Side*3750,180),FVector(112,1.5,4.6),Stone);
  Box(FVector(Side*5500,0,180),FVector(1.5,75,4.6),Stone);
  for(int32 I=0;I<11;++I){
   // Broad overlapping ridges avoid a skyline of identical tall rock pillars.
   Shape(Rock,FVector(-6000+I*1200,Side*(4600+(I%3)*260),-80),FVector(26+(I%3)*4,22,10+(I%4)*2.5f),Stone,I*37.f,false);
   Shape(Rock,FVector(Side*6600,-5000+I*1000,-120),FVector(24,24,9+(I%5)*2),Stone,I*49.f,false);
  }
  Box(FVector(Side*4200,0,1),FVector(14,52,.02),Concrete,0,false,false);
  for(int32 I=-2;I<=2;++I) Box(FVector(Side*4720,I*950,4),FVector(.7,5,.02),Side<0?Blue:Rust,0,false,false);
 }
 // Two main avenues run through the four outer objectives. Flush markings/kerbs
 // preserve the existing capture and movement surfaces, including intersections.
 for(int32 Side:{-1,1}){
  Box(FVector(0,Side*1800,2),FVector(102,9,.02),Asphalt,0,false,false);
  for(int32 Edge:{-1,1}){
   Box(FVector(0,Side*1800+Edge*470,3),FVector(102,.42,.04),White,0,false,false);
   Box(FVector(0,Side*1800+Edge*560,1),FVector(102,1.4,.02),Concrete,0,false,false);
  }
  for(int32 I=-9;I<=9;++I){
   if(FMath::Abs(I*520)<700) continue;
   Box(FVector(I*520,Side*1800,4),FVector(2.3,.13,.015),Trim,0,false,false);
  }
 }
 Box(FVector(0,0,5),FVector(10,68,.02),Asphalt,0,false,false);
 for(int32 Side:{-1,1}){
  Box(FVector(Side*520,0,6),FVector(.3,68,.02),White,0,false,false);
  for(int32 I=-6;I<=6;++I){
   if(FMath::Abs(I*480)<650 || FMath::Abs(FMath::Abs(I*480)-1800)<700) continue;
   Box(FVector(Side*12,I*480,7),FVector(.07,1.8,.015),Trim,0,false,false);
  }
  // Crosswalks on the central junction and drainage grates at road edges.
  for(int32 I=-3;I<=3;++I) for(int32 Lane:{-1,1})
   Box(FVector(I*110,Lane*2460,7),FVector(.65,2.2,.02),White,0,false,false);
 }

 for(int32 Side:{-1,1}){
  Building(FVector(Side*1150,Side*1180,0),FVector(6.5,9,0),4,Side<0?Wall:Pale);
  Building(FVector(Side*3050,-Side*900,0),FVector(5,6,0),3,Pale);
  // Taller outer blocks frame the skyline without occupying spawn/capture zones.
  for(int32 Lane:{-1,1}){
   Building(FVector(Side*3300,Lane*3220,0),FVector(7,5.5,0),5,Wall);
   Building(FVector(Side*4500,Lane*3270,0),FVector(7.5,5,0),3,Pale);
   Box(FVector(Side*3600,Lane*1050,180),FVector(1.2,6,3.6),Concrete);
   Box(FVector(Side*3600,Lane*1050,368),FVector(1.4,6.2,.16),Trim,0,false);
   // Corrugated cargo containers give industrial scale and medium-height cover.
   const FVector Cargo(Side*1500,Lane*2850,135);
   Shape(Block?Block:Cube,Cargo,FVector(5,2.8,2.7),Side<0?Rust:Blue);
   for(int32 Rib=-4;Rib<=4;++Rib) for(int32 Face:{-1,1})
    Box(Cargo+FVector(Rib*53,Face*142,0),FVector(.06,.06,2.5),Steel,0,false,false);
   Box(Cargo+FVector(0,0,140),FVector(5.1,2.9,.1),Steel,0,false);
  }
  for(int32 I=0;I<2;++I){
   const FVector P(Side*(650+I*750),-Side*2850,190);
   Shape(Cylinder,P,FVector(3.4,3.4,3.8),Steel);
   Shape(Cylinder,P+FVector(0,0,190),FVector(3.7,3.7,.15),White,0,false);
   Shape(Cylinder,P+FVector(0,0,210),FVector(3.8,3.8,.15),Rust,0,false);
  }
  Shape(Rock,FVector(Side*3000,Side*2850,0),FVector(6.5,5,4),Stone,Side*25.f);
  Shape(Rock,FVector(Side*3450,Side*2650,0),FVector(4,4.5,3),Stone,Side*65.f);
  Box(FVector(Side*1000,Side*400,120),FVector(4,1.2,2.4),Concrete,Side*20.f);
  Box(FVector(Side*1000,Side*400,247),FVector(4.1,1.3,.12),White,Side*20.f,false);
 }

 // Palms and scrub are sparse enough to retain long sightlines. Trunks collide;
 // foliage is visual-only and never blocks a projectile or robot capsule.
 for(int32 Side:{-1,1}) for(int32 Lane:{-1,1}){
  for(int32 I=0;I<4;++I){
   const FVector P(Side*(650+I*850),Lane*(I%2?3500:3300),0);
   const float Scale=.85f+(I%3)*.13f, Yaw=I*73.f+Lane*30.f;
   Shape(Trunk,P,FVector(Scale),Bark,Yaw);
   Shape(Crown,P,FVector(Scale),Leaf,Yaw,false);
   for(int32 J=0;J<3;++J){
    const FVector Q=P+FVector(J*95-90,Side*100,0);
    // Reuse crown silhouette as low dry scrub, partially buried, with varied scale.
    Shape(Crown,Q-FVector(0,0,105),FVector(.15f,.15f,.14f),Leaf,J*110.f,false,false);
   }
  }
  // Roadside lighting: geometric silhouettes, no expensive point light per lamp.
  for(int32 I=0;I<2;++I){
   const FVector P(Side*(1100+I*1900),Lane*2440,0);
   Shape(Cylinder,P+FVector(0,0,420),FVector(.13,.13,8.4),Steel,0,false);
   Box(P+FVector(0,-Lane*100,835),FVector(.15,2,.12),Steel,0,false);
   Box(P+FVector(0,-Lane*180,820),FVector(.6,1,.15),White,0,false);
  }
 }
 // Objective markers stay legible above combat, with flush landing-pad paint.
 for(int32 I=0;I<5;++I){
  const FVector P=AIDGameMode::BeaconLocation(I);
  AActor* Marker=World->SpawnActor<AActor>();
  if(Marker){
   UTextRenderComponent* Text=NewObject<UTextRenderComponent>(Marker);
   Marker->SetRootComponent(Text); Marker->AddInstanceComponent(Text);
   Text->SetText(FText::FromString(FString::Chr('A'+I)));
   Text->SetWorldSize(150.f); Text->SetHorizontalAlignment(EHTA_Center);
   Text->SetTextRenderColor(FColor(240,210,145)); Text->SetCollisionEnabled(ECollisionEnabled::NoCollision);
   Text->RegisterComponent(); Text->SetWorldLocationAndRotation(P+FVector(0,0,420),FRotator(0,90,0));
   UTextRenderComponent* Back=NewObject<UTextRenderComponent>(Marker);
   Marker->AddInstanceComponent(Back); Back->SetupAttachment(Text);
   Back->SetRelativeRotation(FRotator(0,180,0)); Back->SetText(Text->Text);
   Back->SetWorldSize(150.f); Back->SetHorizontalAlignment(EHTA_Center);
   Back->SetTextRenderColor(FColor(240,210,145)); Back->SetCollisionEnabled(ECollisionEnabled::NoCollision); Back->RegisterComponent();
  }
  Shape(Cylinder,FVector(P.X,P.Y,9),FVector(10,10,.08),Steel);
  Shape(Cylinder,FVector(P.X,P.Y,14),FVector(8.8,8.8,.02),Concrete,0,false,false);
  for(int32 X:{-1,1}) for(int32 Y:{-1,1}) Box(FVector(P.X+X*420,P.Y+Y*420,16),FVector(.8,1.5,.02),Trim,0,false,false);
 }
 ADirectionalLight* Sun=World->SpawnActor<ADirectionalLight>(FVector(0,0,2500),FRotator(-32,-38,0));
 if(Sun){
  Sun->SetMobility(EComponentMobility::Movable);
  Sun->GetLightComponent()->SetIntensity(4.2f);
  Sun->GetLightComponent()->SetLightColor(FLinearColor(1.f,.93f,.82f));
  Sun->GetComponent()->bAtmosphereSunLight=true;
  Sun->GetComponent()->SetLightSourceAngle(1.f);
  // Concentrate mobile CSM detail around the player instead of the far skyline.
  Sun->GetComponent()->DynamicShadowDistanceMovableLight=8500.f;
  Sun->GetComponent()->DynamicShadowCascades=2;
 }
 AActor* Atmosphere=World->SpawnActor<AActor>();
 if(Atmosphere){
  auto* Component=NewObject<USkyAtmosphereComponent>(Atmosphere);
  Atmosphere->SetRootComponent(Component); Atmosphere->AddInstanceComponent(Component); Component->RegisterComponent();
 }
 ASkyLight* Sky=World->SpawnActor<ASkyLight>();
 if(Sky){
  Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
  Sky->GetLightComponent()->SetIntensity(1.05f);
  Sky->GetLightComponent()->bLowerHemisphereIsBlack=false;
  Sky->GetLightComponent()->SetLightColor(FLinearColor(.8f,.88f,1.f));
  Sky->GetLightComponent()->RecaptureSky();
 }
 AExponentialHeightFog* Fog=World->SpawnActor<AExponentialHeightFog>();
 if(Fog){
  Fog->GetComponent()->SetFogDensity(.003f);
  Fog->GetComponent()->SetFogHeightFalloff(.25f);
  Fog->GetComponent()->SetFogInscatteringColor(FLinearColor(.62f,.7f,.74f));
  Fog->GetComponent()->SetStartDistance(4200.f);
 }
 APostProcessVolume* Grade=World->SpawnActor<APostProcessVolume>();
 if(Grade){
  Grade->bUnbound=true;
  auto& S=Grade->Settings;
  S.bOverride_AutoExposureBias=true; S.AutoExposureBias=0.f;
  // HDR enables mobile tonemapping/FXAA; avoid extra bloom passes on phones.
  S.bOverride_BloomIntensity=true; S.BloomIntensity=0.f;
  S.bOverride_ColorSaturation=true; S.ColorSaturation=FVector4(1.02f,1.01f,.98f,1.f);
  S.bOverride_VignetteIntensity=true; S.VignetteIntensity=.08f;
 }
}
