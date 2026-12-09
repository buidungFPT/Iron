#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IDTargetingComponent.generated.h"

class AIDRobot;

// Selection is advisory: firing still validates the actual shot on the server.
UCLASS(ClassGroup=(IronDawn), meta=(BlueprintSpawnableComponent))
class IRONDAWN_API UIDTargetingComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UIDTargetingComponent();
    AIDRobot* GetSelectedTarget() const;
    void CycleTarget();
    void SetAutomatic(bool bEnabled);
    void RefreshSelection();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
private:
    UPROPERTY(Replicated) TObjectPtr<AIDRobot> SelectedTarget;
    UPROPERTY(Replicated) bool bAutomatic = true;
    UFUNCTION(Server, Reliable) void ServerCycleTarget();
    UFUNCTION(Server, Reliable) void ServerSetAutomatic(bool bEnabled);
    bool GetView(FVector& Location, FVector& Forward, float& HalfFOV) const;
    bool IsEligible(AIDRobot* Candidate, const FVector& View, const FVector& Forward, float HalfFOV) const;
    void GatherCandidates(TArray<AIDRobot*>& Candidates) const;
    void Select(AIDRobot* Target);
};
