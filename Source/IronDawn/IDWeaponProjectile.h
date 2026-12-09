#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IDWeaponCatalog.h"
#include "IDWeaponProjectile.generated.h"
class AIDRobot;
class UStaticMeshComponent;

UCLASS()
class IRONDAWN_API AIDWeaponProjectile : public AActor
{
    GENERATED_BODY()
public:
    AIDWeaponProjectile();
    void Initialize(AIDRobot* Source, const FIDWeaponDefinition& Definition, FVector Destination, AIDRobot* Target);
    virtual void Tick(float DeltaSeconds) override;
    virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    FVector GetVelocity() const override { return Velocity; }
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Visual;
    UPROPERTY(ReplicatedUsing=OnRep_Appearance) int32 DefinitionId = 30;
    UFUNCTION() void OnRep_Appearance();
    TWeakObjectPtr<AIDRobot> Shooter, HomingTarget;
    FIDWeaponDefinition Gun;
    FVector Velocity = FVector::ZeroVector;
    float Travelled = 0.f;
    FVector LastTrailPoint = FVector::ZeroVector;
    float TrailElapsed = 0.f;
    void UpdateTrail(float DeltaSeconds);
};
