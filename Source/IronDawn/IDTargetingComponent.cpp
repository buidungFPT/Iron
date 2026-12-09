#include "IDTargetingComponent.h"
#include "IDRobot.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"

UIDTargetingComponent::UIDTargetingComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = .15f;
    SetIsReplicatedByDefault(true);
}
AIDRobot* UIDTargetingComponent::GetSelectedTarget() const
{
    return IsValid(SelectedTarget.Get()) && SelectedTarget->IsAlive() ? SelectedTarget.Get() : nullptr;
}
bool UIDTargetingComponent::GetView(FVector& Location, FVector& Forward, float& HalfFOV) const
{
    const AIDRobot* Robot = Cast<AIDRobot>(GetOwner());
    if (!Robot || !Robot->IsAlive()) return false;
    FRotator Rotation;
    const UCameraComponent* Camera = Robot->FindComponentByClass<UCameraComponent>();
    float FOV = Camera ? Camera->FieldOfView : 90.f;
    if (const AController* Controller = Robot->GetController())
    {
        Controller->GetPlayerViewPoint(Location, Rotation);
        if (const APlayerController* PC = Cast<APlayerController>(Controller))
            if (PC->PlayerCameraManager) FOV = PC->PlayerCameraManager->GetFOVAngle();
    }
    else if (Camera)
    {
        Location = Camera->GetComponentLocation();
        Rotation = Camera->GetComponentRotation();
    }
    else Robot->GetActorEyesViewPoint(Location, Rotation);
    Forward = Rotation.Vector();
    HalfFOV = FMath::DegreesToRadians(FMath::Clamp(FOV * .5f, 1.f, 89.f));
    return !Location.ContainsNaN() && !Forward.ContainsNaN();
}
bool UIDTargetingComponent::IsEligible(AIDRobot* Candidate, const FVector& View, const FVector& Forward, float HalfFOV) const
{
    const AIDRobot* Robot = Cast<AIDRobot>(GetOwner());
    if (!Robot || !IsValid(Candidate) || Candidate == Robot || !Candidate->IsAlive() || Candidate->TeamId == Robot->TeamId) return false;
    const FVector Delta = Candidate->GetActorLocation() - View;
    const float Range = Robot->GetWeaponDefinition().Range;
    if (Delta.SizeSquared() > FMath::Square(Range) || FVector::DotProduct(Delta.GetSafeNormal(), Forward) < FMath::Cos(HalfFOV)) return false;
    FHitResult Hit;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(TargetSelection), false, Robot);
    return !GetWorld()->LineTraceSingleByChannel(Hit, View, Candidate->GetActorLocation(), ECC_Visibility, Query) || Hit.GetActor() == Candidate;
}
void UIDTargetingComponent::GatherCandidates(TArray<AIDRobot*>& Candidates) const
{
    FVector View, Forward; float HalfFOV;
    if (!GetWorld() || !GetView(View, Forward, HalfFOV)) return;
    for (TActorIterator<AIDRobot> It(GetWorld()); It; ++It)
        if (IsEligible(*It, View, Forward, HalfFOV)) Candidates.Add(*It);
    // Actor names provide a total, stable server order independent of iterator order or camera jitter.
    Candidates.Sort([](const AIDRobot& A, const AIDRobot& B) { return A.GetFName().LexicalLess(B.GetFName()); });
}
void UIDTargetingComponent::Select(AIDRobot* Target)
{
    if (SelectedTarget == Target) return;
    SelectedTarget = Target;
    GetOwner()->ForceNetUpdate();
}
void UIDTargetingComponent::RefreshSelection()
{
    if (!GetOwner() || !GetOwner()->HasAuthority()) return;
    FVector View, Forward; float HalfFOV;
    if (!GetView(View, Forward, HalfFOV)) { Select(nullptr); return; }
    if (IsEligible(SelectedTarget.Get(), View, Forward, HalfFOV)) return;
    Select(nullptr);
    if (!bAutomatic) return;
    TArray<AIDRobot*> Candidates;
    GatherCandidates(Candidates);
    AIDRobot* Best = nullptr;
    float BestDot = -2.f, BestDistance = MAX_flt;
    for (AIDRobot* Candidate : Candidates)
    {
        const FVector Delta = Candidate->GetActorLocation() - View;
        const float Dot = FVector::DotProduct(Delta.GetSafeNormal(), Forward);
        const float Distance = Delta.SizeSquared();
        if (Dot > BestDot || (Dot == BestDot && Distance < BestDistance))
        {
            Best = Candidate; BestDot = Dot; BestDistance = Distance;
        }
    }
    Select(Best);
}
void UIDTargetingComponent::CycleTarget()
{
    if (!GetOwner()) return;
    if (GetOwner()->HasAuthority()) ServerCycleTarget_Implementation(); else ServerCycleTarget();
}
void UIDTargetingComponent::ServerCycleTarget_Implementation()
{
    TArray<AIDRobot*> Candidates;
    GatherCandidates(Candidates);
    if (Candidates.IsEmpty()) { Select(nullptr); return; }
    const int32 Index = Candidates.IndexOfByKey(SelectedTarget.Get());
    Select(Candidates[(Index + 1) % Candidates.Num()]);
}
void UIDTargetingComponent::SetAutomatic(bool bEnabled)
{
    if (!GetOwner()) return;
    if (GetOwner()->HasAuthority()) ServerSetAutomatic_Implementation(bEnabled); else ServerSetAutomatic(bEnabled);
}
void UIDTargetingComponent::ServerSetAutomatic_Implementation(bool bEnabled)
{
    bAutomatic = bEnabled;
    RefreshSelection();
}
void UIDTargetingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    RefreshSelection();
}
void UIDTargetingComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UIDTargetingComponent, SelectedTarget);
    DOREPLIFETIME(UIDTargetingComponent, bAutomatic);
}
