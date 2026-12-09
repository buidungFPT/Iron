#pragma once
#include "CoreMinimal.h"
#include "Components/PoseableMeshComponent.h"
#include "IDWalkingMesh.generated.h"

// Procedural, planted-foot locomotion for the imported three-segment robot rigs.
UCLASS()
class IRONDAWN_API UIDWalkingMesh : public UPoseableMeshComponent
{
    GENERATED_BODY()
public:
    UIDWalkingMesh();
    void Configure(USkeletalMesh* Mesh, const FTransform& VisualTransform);
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunction) override;
private:
    friend class FIDWalkingIntegrationTest;
    struct FFoot
    {
        FVector Position = FVector::ZeroVector;
        FVector Start = FVector::ZeroVector;
        FVector Target = FVector::ZeroVector;
        FQuat Rotation = FQuat::Identity;
        FQuat StartRotation = FQuat::Identity;
        FQuat TargetRotation = FQuat::Identity;
        float Progress = 0.f;
        float Duration = .24f;
        bool bSwing = false;
    };
    FFoot Feet[2];
    int32 LegBones[2][4];
    TArray<FTransform> RestLocal, RestPose, Pose;
    bool bRigReady = false;
    bool bPlanted = false;
    int32 NextFoot = 0;
    float LegYaw = 0.f;
    float BodyLift = 0.f;
    FVector PreviousLocation = FVector::ZeroVector;
    void UpdateWalking(float DeltaTime);
    FVector GroundedHome(int32 Side, const FQuat& LegRotation, const FVector& Lead, FQuat* ContactRotation = nullptr) const;
    void SetPoseBone(int32 Index, const FTransform& Transform);
    void SolveLeg(int32 Side);
};
