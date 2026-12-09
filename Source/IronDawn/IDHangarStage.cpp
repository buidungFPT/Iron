#include "IDHangarStage.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/Material.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace { UStaticMesh* Mesh(const TCHAR* Path) { return LoadObject<UStaticMesh>(nullptr, Path); } }

UMaterialInstanceDynamic* IDHangarStage::MakeMaterial(const FLinearColor& Color, float Emissive)
{
    UMaterial* Base = LoadObject<UMaterial>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(Base, Owner);
    M->SetVectorParameterValue(TEXT("BaseColor"), Color);
    M->SetVectorParameterValue(TEXT("EmissiveColor"), Color * Emissive);
    M->SetScalarParameterValue(TEXT("EmissiveStrength"), Emissive);
    return M;
}

UStaticMeshComponent* IDHangarStage::AddMesh(UStaticMesh* MeshAsset, const FVector& Location, const FVector& Scale, UMaterialInterface* Material)
{
    if (!Owner || !MeshAsset) return nullptr;
    UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(Owner);
    C->SetStaticMesh(MeshAsset); C->SetRelativeLocation(Location); C->SetRelativeScale3D(Scale);
    C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCanEverAffectNavigation(false);
    if (Material) C->SetMaterial(0, Material);
    Owner->AddInstanceComponent(C); C->RegisterComponent(); return C;
}

void IDHangarStage::Build(AActor* InOwner, const TArray<FVector>& PadLocals, int32 Quality)
{
    Owner = InOwner; PadRings.Reset(); Holograms.Reset(); DustComponents.Reset(); SpotLights.Reset(); SeasonalComponents.Reset();
    if (!Owner) return;
    UStaticMesh* Cylinder = Mesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    UStaticMesh* Cube = Mesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    IdleMaterial = MakeMaterial(FLinearColor(0.44f, 0.90f, 1.0f), 4.0f);
    SelectedMaterial = MakeMaterial(FLinearColor(0.96f, 0.61f, 0.16f), 6.0f);
    for (const FVector& Pad : PadLocals)
    {
        UStaticMeshComponent* Ring = AddMesh(Cylinder, Pad + FVector(0,0,5), FVector(4.8f,4.8f,.06f), IdleMaterial);
        if (Ring) PadRings.Add(Ring);
        UStaticMeshComponent* Holo = AddMesh(Cube, Pad + FVector(0,0,100), FVector(1.8f,1.8f,.015f), IdleMaterial);
        if (Holo) Holograms.Add(Holo);
        if (Quality >= 1 && Owner->GetWorld())
        {
            UPointLightComponent* L = NewObject<UPointLightComponent>(Owner); L->SetRelativeLocation(Pad + FVector(0,0,260));
            L->SetIntensity(500.f); L->SetLightColor(FLinearColor(0.44f,0.90f,1.0f)); L->SetAttenuationRadius(700.f); L->SetCastShadows(false);
            Owner->AddInstanceComponent(L); L->RegisterComponent(); SpotLights.Add(L);
        }
    }
    // Back window, orbit silhouette and floor light strips.
    AddMesh(Cube, FVector(850,0,900), FVector(.2f,20.f,9.f), MakeMaterial(FLinearColor(.08f,.14f,.20f), .2f));
    AddMesh(Cube, FVector(-900,0,2), FVector(36.f,.08f,.03f), IdleMaterial);
    if (Quality >= 1)
        for (int32 I=0; I<12; ++I) { UStaticMeshComponent* D=AddMesh(Cube, FVector(-1700 + I*280, (I%4-2)*260, 180 + (I%3)*120), FVector(.025f,.025f,.025f), IdleMaterial); if(D) DustComponents.Add(D); }
    SetSelectedPad(SelectedPad == INDEX_NONE ? 0 : SelectedPad);
    SetSeasonal(bSeasonal);
}

void IDHangarStage::SetSelectedPad(int32 Pad)
{
    if (Pad < 0 || Pad >= PadRings.Num()) return;
    if (SelectedPad >= 0 && SelectedPad < PadRings.Num()) PadRings[SelectedPad]->SetMaterial(0, IdleMaterial);
    SelectedPad = Pad; PadRings[SelectedPad]->SetMaterial(0, SelectedMaterial);
}

void IDHangarStage::SetSeasonal(bool bEnabled)
{
    bSeasonal = bEnabled;
    for (UStaticMeshComponent* C : SeasonalComponents) if (C) C->SetVisibility(bEnabled);
    if (bEnabled && SeasonalComponents.IsEmpty() && Owner) {
        UStaticMesh* Cube = Mesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
        if (UStaticMeshComponent* C = AddMesh(Cube, FVector(700,0,80), FVector(.15f,3.f,1.2f), SelectedMaterial)) SeasonalComponents.Add(C);
    }
}
