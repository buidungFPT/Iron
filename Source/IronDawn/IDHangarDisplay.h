#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IDHangarDisplay.generated.h"

class UIDProgression;
class UStaticMeshComponent;
class USkeletalMeshComponent;
class UMaterialInstanceDynamic;

// Front-end showroom: visual-only robots on pads, one per roster bay. No collision, replication or gameplay.
UCLASS(NotPlaceable)
class IRONDAWN_API AIDHangarDisplay : public AActor
{
    GENERATED_BODY()
public:
    static constexpr int32 BayCount = 5;
    static constexpr float CameraFov = 50.f;
    static constexpr float RobotScale = 1.5f;
    // High above Desert Relay, outside the playable volume.
    static inline const FVector DefaultOrigin = FVector(0.f, 0.f, 8000.f);

    AIDHangarDisplay();
    virtual void Tick(float DeltaSeconds) override;
    void PlayBayTransition(int32 Bay);
    void SetIdleEnabled(bool bEnabled);
    bool IsBayTransitionActive(int32 Bay) const;
    float GetBayTransitionProgress(int32 Bay) const;
    void Build(UIDProgression* Progress);
    void RebuildBay(UIDProgression* Progress, int32 Bay);
    void SetSelectedBay(int32 Bay);
    int32 GetSelectedBay() const { return SelectedBay; }
    int32 GetDisplayedArchetype(int32 Bay) const { return Bays.IsValidIndex(Bay) ? Bays[Bay].Archetype : INDEX_NONE; }
    int32 GetDisplayedWeaponCount(int32 Bay) const { return Bays.IsValidIndex(Bay) ? Bays[Bay].Weapons.Num() : 0; }
    FVector GetPadTop(int32 Bay) const;
    FVector GetRobotTop(int32 Bay) const;
    FTransform GetOverviewCamera() const;
    FTransform GetBayCamera(int32 Bay) const;

private:
    struct FBayVisual
    {
        int32 Archetype = INDEX_NONE;
        UStaticMeshComponent* Ring = nullptr;
        USceneComponent* Root = nullptr;
        USceneComponent* Model = nullptr;
        TArray<UStaticMeshComponent*> Weapons;
        float TransitionElapsed = 0.f;
        bool bTransition = false;
        FVector BaseLocation = FVector::ZeroVector;
    };
    TArray<FBayVisual> Bays;
    int32 SelectedBay = 0;
    bool bIdleEnabled = true;
    float IdleTime = 0.f;
    UPROPERTY(Transient) TArray<TObjectPtr<UMaterialInstanceDynamic>> Paints;
    UMaterialInstanceDynamic* RingIdle = nullptr;
    UMaterialInstanceDynamic* RingActive = nullptr;

    FVector PadLocal(int32 Bay) const;
    UMaterialInstanceDynamic* Paint(const TCHAR* Material, FLinearColor Tint);
    UStaticMeshComponent* AddBox(UStaticMesh* Mesh, FVector Location, FVector Scale, UMaterialInterface* Material, USceneComponent* Parent = nullptr, FRotator Rotation = FRotator::ZeroRotator);
    void BuildStage();
    void ClearBay(int32 Bay);
};
