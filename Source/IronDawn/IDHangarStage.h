#pragma once
#include "CoreMinimal.h"

class AActor;
class UStaticMeshComponent;
class UPointLightComponent;

/** Lightweight, reusable visual stage for the IronDawn hangar lobby. */
class IRONDAWN_API IDHangarStage
{
public:
    void Build(AActor* Owner, const TArray<FVector>& PadLocals, int32 Quality);
    void SetSelectedPad(int32 Pad);
    void SetSeasonal(bool bEnabled);

    int32 GetPadCount() const { return PadRings.Num(); }
    int32 GetDynamicLightCount() const { return SpotLights.Num(); }
    int32 GetDustCount() const { return DustComponents.Num(); }
    int32 GetSeasonalCount() const { return SeasonalComponents.Num(); }
    int32 GetSelectedPad() const { return SelectedPad; }

private:
    UMaterialInstanceDynamic* MakeMaterial(const FLinearColor& Color, float Emissive);
    UStaticMeshComponent* AddMesh(UStaticMesh* Mesh, const FVector& Location, const FVector& Scale, UMaterialInterface* Material);
    AActor* Owner = nullptr;
    TArray<UStaticMeshComponent*> PadRings;
    TArray<UStaticMeshComponent*> Holograms;
    TArray<UStaticMeshComponent*> DustComponents;
    TArray<UPointLightComponent*> SpotLights;
    TArray<UStaticMeshComponent*> SeasonalComponents;
    UMaterialInstanceDynamic* IdleMaterial = nullptr;
    UMaterialInstanceDynamic* SelectedMaterial = nullptr;
    int32 SelectedPad = INDEX_NONE;
    bool bSeasonal = false;
};
