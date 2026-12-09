#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IDCombatVisual.generated.h"

class UWorld;
class UStaticMesh;
class UStaticMeshComponent;
class UMaterialInterface;

// Local presentation only: gameplay traces and damage remain authoritative elsewhere.
UCLASS(NotBlueprintable, Transient)
class IRONDAWN_API AIDCombatVisual : public AActor
{
    GENERATED_BODY()
public:
    AIDCombatVisual();
    static AIDCombatVisual* SpawnShot(UWorld* World, int32 WeaponId, FVector Start, FVector End, bool bFlight);
    static AIDCombatVisual* SpawnImpact(UWorld* World, int32 WeaponId, FVector Point, FVector Normal, float Radius, bool bShield);
    static AIDCombatVisual* SpawnDeath(UWorld* World, FVector Point, float Scale = 1.f);
    virtual void Tick(float DeltaSeconds) override;

private:
    struct FPieceMotion
    {
        FVector Velocity = FVector::ZeroVector;
        FVector InitialScale = FVector::OneVector;
        float Growth = 0.f;
        float Gravity = 0.f;
        bool bShrink = true;
    };
    static AIDCombatVisual* Create(UWorld* World, FVector Point, float Life);
    void AddPiece(UStaticMesh* Mesh, FVector Offset, FVector Dimensions, FLinearColor Color,
                  FVector Velocity = FVector::ZeroVector, float Growth = 0.f, float Gravity = 0.f, bool bShrink = true);
    void AddLine(FVector Start, FVector End, float Width, FLinearColor Color);
    UPROPERTY() TObjectPtr<UStaticMesh> Sphere;
    UPROPERTY() TObjectPtr<UStaticMesh> Cube;
    UPROPERTY() TObjectPtr<UMaterialInterface> TintMaterial;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Pieces;
    TArray<FPieceMotion> Motions;
    float Elapsed = 0.f;
    float Duration = .3f;
};
