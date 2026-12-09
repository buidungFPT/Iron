#include "IDWalkingMesh.h"
#include "IDRobot.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

UIDWalkingMesh::UIDWalkingMesh()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickGroup = TG_PostPhysics;
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetCanEverAffectNavigation(false);
}

void UIDWalkingMesh::Configure(USkeletalMesh* Mesh, const FTransform& VisualTransform)
{
    bRigReady = false;
    bPlanted = false;
    LegYaw = BodyLift = 0.f;
    NextFoot = 0;
    SetSkinnedAssetAndUpdate(Mesh);
    SetRelativeTransform(VisualTransform);
    SetHiddenInGame(!Mesh);
    SetComponentTickEnabled(Mesh != nullptr);
    if (!Mesh) return;
    const FReferenceSkeleton& Skeleton = Mesh->GetRefSkeleton();
    RestLocal = Skeleton.GetRefBonePose();
    RestPose = RestLocal;
    for (int32 Index=0; Index<RestPose.Num(); ++Index)
    {
        const int32 Parent = Skeleton.GetParentIndex(Index);
        if (Parent != INDEX_NONE) RestPose[Index] = RestLocal[Index] * RestPose[Parent];
    }
    for (int32 Side=0; Side<2; ++Side)
        for (int32 Joint=0; Joint<4; ++Joint)
        {
            LegBones[Side][Joint] = GetBoneIndex(FName(*FString::Printf(TEXT("L%d-%s"), Joint+1, Side==0 ? TEXT("L") : TEXT("R"))));
            if (LegBones[Side][Joint] == INDEX_NONE) return;
        }
    if (GetBoneIndex(TEXT("B")) == INDEX_NONE || GetBoneIndex(TEXT("Head")) == INDEX_NONE) return;
    Pose = RestPose;
    BoneSpaceTransforms = RestLocal;
    RefreshBoneTransforms();
    bRigReady = true;
}

void UIDWalkingMesh::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunction)
{
    UpdateWalking(DeltaTime);
    Super::TickComponent(DeltaTime, TickType, TickFunction);
}

FVector UIDWalkingMesh::GroundedHome(int32 Side, const FQuat& LegRotation, const FVector& Lead, FQuat* ContactRotation) const
{
    const FVector Pelvis = RestPose[GetBoneIndex(TEXT("B"))].GetLocation();
    const FVector Ankle = RestPose[LegBones[Side][3]].GetLocation();
    const FVector LocalHome = Pelvis + LegRotation.RotateVector(Ankle-Pelvis);
    FVector Home = GetComponentTransform().TransformPosition(LocalHome) + Lead;
    if (ContactRotation) *ContactRotation = GetComponentQuat()*LegRotation*RestPose[LegBones[Side][3]].GetRotation();
    const AIDRobot* Robot = CastChecked<AIDRobot>(GetOwner());
    const float Floor = Robot->GetActorLocation().Z - Robot->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const float AnkleHeight = GetComponentTransform().TransformPosition(Ankle).Z - Floor;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(RobotFootGround), false, Robot);
    const FVector Start(Home.X, Home.Y, Floor+70.f);
    const FVector End(Home.X, Home.Y, Floor-100.f);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, Params) && Hit.ImpactNormal.Z > .65f)
    {
        Home.Z = Hit.ImpactPoint.Z + AnkleHeight;
        if (ContactRotation) *ContactRotation = FQuat::FindBetweenNormals(FVector::UpVector, Hit.ImpactNormal) * *ContactRotation;
    }
    return Home;
}

void UIDWalkingMesh::SetPoseBone(int32 Index, const FTransform& Transform)
{
    Pose[Index] = Transform;
    const FReferenceSkeleton& Skeleton = GetSkinnedAsset()->GetRefSkeleton();
    // Refresh this subtree, including armor, pistons and toes attached to the joint.
    for (int32 Child=Index+1; Child<Pose.Num(); ++Child)
        if (Skeleton.BoneIsChildOf(Child, Index))
            Pose[Child] = RestLocal[Child] * Pose[Skeleton.GetParentIndex(Child)];
}

void UIDWalkingMesh::SolveLeg(int32 Side)
{
    FVector Points[4];
    float Lengths[3];
    for (int32 Joint=0; Joint<4; ++Joint) Points[Joint] = Pose[LegBones[Side][Joint]].GetLocation();
    float Reach = 0.f;
    for (int32 Joint=0; Joint<3; ++Joint)
    {
        Lengths[Joint] = FVector::Distance(Points[Joint], Points[Joint+1]);
        Reach += Lengths[Joint];
    }
    const FVector Root = Points[0];
    FVector Target = GetComponentTransform().InverseTransformPosition(Feet[Side].Position);
    Target = Root + (Target-Root).GetClampedToMaxSize(Reach*.98f);
    // FABRIK preserves three rigid segments and the source rig's knee bend.
    for (int32 Iteration=0; Iteration<16; ++Iteration)
    {
        Points[3] = Target;
        for (int32 Joint=2; Joint>=0; --Joint)
            Points[Joint] = Points[Joint+1] + (Points[Joint]-Points[Joint+1]).GetSafeNormal()*Lengths[Joint];
        Points[0] = Root;
        for (int32 Joint=0; Joint<3; ++Joint)
            Points[Joint+1] = Points[Joint] + (Points[Joint+1]-Points[Joint]).GetSafeNormal()*Lengths[Joint];
        if (Points[3].Equals(Target, .005f)) break;
    }
    for (int32 Joint=0; Joint<3; ++Joint)
    {
        const int32 Bone = LegBones[Side][Joint];
        const FVector OldDirection = Pose[LegBones[Side][Joint+1]].GetLocation()-Pose[Bone].GetLocation();
        const FQuat Delta = FQuat::FindBetweenNormals(OldDirection.GetSafeNormal(), (Points[Joint+1]-Points[Joint]).GetSafeNormal());
        FTransform Transform = Pose[Bone];
        Transform.SetLocation(Points[Joint]);
        Transform.SetRotation((Delta*Transform.GetRotation()).GetNormalized());
        SetPoseBone(Bone, Transform);
    }
    FTransform Foot = Pose[LegBones[Side][3]];
    // Keep the sole level instead of inheriting the shin's pitch.
    Foot.SetRotation((GetComponentQuat().Inverse()*Feet[Side].Rotation).GetNormalized());
    SetPoseBone(LegBones[Side][3], Foot);
}

void UIDWalkingMesh::UpdateWalking(float DeltaTime)
{
    AIDRobot* Robot = Cast<AIDRobot>(GetOwner());
    if (!bRigReady || !Robot || DeltaTime <= 0.f || !FMath::IsFinite(DeltaTime)) return;
    const FVector Location = Robot->GetActorLocation();
    const bool bGrounded = !Robot->GetCharacterMovement()->IsFalling() && Robot->IsAlive();
    if (!bGrounded || (bPlanted && FVector::DistSquared(Location, PreviousLocation) > FMath::Square(300.f))) bPlanted = false;
    PreviousLocation = Location;
    FVector Velocity = Robot->GetVelocity();
    Velocity.Z = 0.f;
    const float Speed = Velocity.Size();
    float LegReach = 0.f;
    for (int32 Joint=0; Joint<3; ++Joint)
        LegReach += FVector::Distance(RestPose[LegBones[0][Joint]].GetLocation(), RestPose[LegBones[0][Joint+1]].GetLocation())*GetComponentScale().Z;
    const float SwingDuration = FMath::Clamp(LegReach*.25f/FMath::Max(Speed, 1.f), .1f, .32f);
    const float ActorYaw = Robot->GetActorRotation().Yaw;
    if (!bPlanted) LegYaw = ActorYaw;
    if (Speed > 5.f)
    {
        float Desired = Velocity.Rotation().Yaw;
        // Backpedal instead of twisting the torso 180 degrees away from aim.
        if (FMath::Abs(FMath::FindDeltaAngleDegrees(ActorYaw, Desired)) > 100.f) Desired += 180.f;
        LegYaw = FMath::FixedTurn(LegYaw, Desired, 180.f*DeltaTime);
    }
    else LegYaw = FMath::FixedTurn(LegYaw, ActorYaw, 120.f*DeltaTime);
    const FQuat LegRotation(FVector::UpVector, FMath::DegreesToRadians(FMath::FindDeltaAngleDegrees(ActorYaw, LegYaw)));
    FVector Homes[2] = {GroundedHome(0, LegRotation, FVector::ZeroVector), GroundedHome(1, LegRotation, FVector::ZeroVector)};
    if (!bPlanted)
    {
        for (int32 Side=0; Side<2; ++Side)
        {
            Feet[Side] = FFoot();
            Feet[Side].Position = GroundedHome(Side, LegRotation, FVector::ZeroVector, &Feet[Side].Rotation);
        }
        bPlanted = bGrounded;
    }
    if (bGrounded)
    {
        int32 Swing = Feet[0].bSwing ? 0 : Feet[1].bSwing ? 1 : INDEX_NONE;
        if (Swing == INDEX_NONE)
        {
            // Alternate support; at rest, finish a small recovery step if necessary.
            int32 Candidate = NextFoot;
            const float Threshold = Speed > 5.f ? 25.f : 12.f;
            if (FVector::Dist2D(Feet[Candidate].Position, Homes[Candidate]) < Threshold) Candidate = 1-Candidate;
            if (FVector::Dist2D(Feet[Candidate].Position, Homes[Candidate]) >= Threshold)
            {
                Swing = Candidate;
                FFoot& Foot = Feet[Swing];
                Foot.bSwing = true;
                Foot.Start = Foot.Position;
                Foot.StartRotation = Foot.Rotation;
                // Limit travel per support phase to the rig's reach, including
                // the extra sideways distance during a change of heading.
                Foot.Duration = SwingDuration;
                Foot.Target = GroundedHome(Swing, LegRotation, Velocity*Foot.Duration*.8f, &Foot.TargetRotation);
                Foot.Progress = 0.f;
            }
        }
        if (Swing != INDEX_NONE)
        {
            FFoot& Foot = Feet[Swing];
            // Accelerating during an idle turn must shorten that already-running
            // recovery step before the supporting leg reaches full extension.
            Foot.Duration = FMath::Min(Foot.Duration, SwingDuration);
            Foot.Progress = FMath::Min(1.f, Foot.Progress + DeltaTime/Foot.Duration);
            const float T = Foot.Progress;
            const float Smooth = T*T*(3.f-2.f*T);
            Foot.Position = FMath::Lerp(Foot.Start, Foot.Target, Smooth);
            Foot.Rotation = FQuat::Slerp(Foot.StartRotation, Foot.TargetRotation, Smooth).GetNormalized();
            Foot.Position.Z += FMath::Sin(PI*T)*18.f;
            if (T >= 1.f) { Foot.bSwing = false; Foot.Position = Foot.Target; NextFoot = 1-Swing; }
        }
    }
    Pose = RestPose;
    const int32 Pelvis = GetBoneIndex(TEXT("B")), Head = GetBoneIndex(TEXT("Head"));
    const float Lift = bGrounded ? -3.f * FMath::Max(FMath::Sin(PI*Feet[0].Progress)*(Feet[0].bSwing?1.f:0.f), FMath::Sin(PI*Feet[1].Progress)*(Feet[1].bSwing?1.f:0.f)) : 0.f;
    BodyLift = FMath::FInterpTo(BodyLift, Lift, DeltaTime, 12.f);
    FTransform Hip = RestPose[Pelvis];
    Hip.SetRotation((LegRotation*Hip.GetRotation()).GetNormalized());
    Hip.AddToTranslation(FVector(0,0,BodyLift/GetComponentScale().Z));
    SetPoseBone(Pelvis, Hip);
    FTransform Torso = Pose[Head];
    Torso.SetRotation(RestPose[Head].GetRotation());
    SetPoseBone(Head, Torso);
    if (bGrounded) { SolveLeg(0); SolveLeg(1); }
    const FReferenceSkeleton& Skeleton = GetSkinnedAsset()->GetRefSkeleton();
    for (int32 Index=0; Index<Pose.Num(); ++Index)
    {
        const int32 Parent = Skeleton.GetParentIndex(Index);
        BoneSpaceTransforms[Index] = Parent==INDEX_NONE ? Pose[Index] : Pose[Index].GetRelativeTransform(Pose[Parent]);
    }
    RefreshBoneTransforms();
}
