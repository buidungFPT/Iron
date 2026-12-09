#include "IDHangarDisplay.h"
#include "IDProgression.h"
#include "IDRobotVisuals.h"
#include "IDWeaponCatalog.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimSequence.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/GameUserSettings.h"
#include "Engine/Engine.h"

namespace
{
    constexpr float PadSpacing = 560.f, PadArc = 90.f, PadHeight = 60.f;
    const FVector OverviewEye(-3900.f, 0.f, 670.f);
    UStaticMesh* LoadMesh(const TCHAR* Path) { return LoadObject<UStaticMesh>(nullptr, Path); }
}

AIDHangarDisplay::AIDHangarDisplay()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bTickEvenWhenPaused = true;
    bReplicates = false;
    SetCanBeDamaged(false);
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

FVector AIDHangarDisplay::PadLocal(int32 Bay) const
{
    const float Offset = Bay - (BayCount - 1) * .5f;
    return FVector(-PadArc * Offset * Offset, Offset * PadSpacing, PadHeight);
}

FVector AIDHangarDisplay::GetPadTop(int32 Bay) const { return GetActorTransform().TransformPosition(PadLocal(Bay)); }
FVector AIDHangarDisplay::GetRobotTop(int32 Bay) const { return GetPadTop(Bay) + FVector(0, 0, 260.f * RobotScale); }

FTransform AIDHangarDisplay::GetOverviewCamera() const
{
    const FVector Eye = GetActorTransform().TransformPosition(OverviewEye);
    const FVector Target = GetActorTransform().TransformPosition(FVector(0, 0, 250.f));
    return FTransform((Target - Eye).Rotation(), Eye);
}

FTransform AIDHangarDisplay::GetBayCamera(int32 Bay) const
{
    const FVector Middle = GetPadTop(FMath::Clamp(Bay, 0, BayCount - 1)) + FVector(0, 0, 130.f * RobotScale);
    const FVector Eye = Middle + GetActorRotation().RotateVector(FVector(-1500.f, 0.f, 160.f));
    return FTransform((Middle - Eye).Rotation(), Eye);
}

UMaterialInstanceDynamic* AIDHangarDisplay::Paint(const TCHAR* Material, FLinearColor Tint)
{
    UMaterialInterface* Parent = LoadObject<UMaterialInterface>(nullptr, *FString::Printf(TEXT("/Game/Environment/Desert/%s.%s"), Material, Material));
    if (!Parent) Parent = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Materials/M_Arena.M_Arena"));
    UMaterialInstanceDynamic* Result = Parent ? UMaterialInstanceDynamic::Create(Parent, this) : nullptr;
    if (Result) { Result->SetVectorParameterValue(TEXT("BodyTint"), Tint); Paints.Add(Result); }
    return Result;
}

UStaticMeshComponent* AIDHangarDisplay::AddBox(UStaticMesh* Mesh, FVector Location, FVector Scale, UMaterialInterface* Material, USceneComponent* Parent, FRotator Rotation)
{
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
    Part->SetupAttachment(Parent ? Parent : RootComponent.Get());
    Part->SetStaticMesh(Mesh);
    Part->SetRelativeTransform(FTransform(Rotation, Location, Scale));
    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Part->SetCanEverAffectNavigation(false);
    if (Material) Part->SetMaterial(0, Material);
    AddInstanceComponent(Part);
    Part->RegisterComponent();
    return Part;
}

void AIDHangarDisplay::BuildStage()
{
    UStaticMesh* Cube = LoadMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Cylinder = LoadMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    auto* Deck = Paint(TEXT("M_Roof"), FLinearColor(.16f, .2f, .24f));
    auto* Wall = Paint(TEXT("M_Concrete"), FLinearColor(.2f, .25f, .3f));
    auto* PadPaint = Paint(TEXT("M_Roof"), FLinearColor(.3f, .36f, .4f));
    auto* Cyan = Paint(TEXT("M_Concrete"), FLinearColor(.44f, .9f, 1.f));
    auto* Orange = Paint(TEXT("M_Concrete"), FLinearColor(1.2f, .66f, .16f));
    RingIdle = Cyan; RingActive = Orange;

    // Deck, side walls and a back wall with a wide sky window framing the robots.
    AddBox(Cube, FVector(-900, 0, -20), FVector(36, 52, .4f), Deck);
    AddBox(Cube, FVector(-2690, 0, 2), FVector(.2f, 52, .04f), Cyan);
    for (int32 Side : {-1, 1})
    {
        AddBox(Cube, FVector(-900, Side * 2650, 800), FVector(36, 1, 16), Wall);
        AddBox(Cube, FVector(950, Side * 1750, 800), FVector(1, 17, 16), Wall);
        AddBox(Cube, FVector(890, Side * 910, 800), FVector(.4f, .2f, 10), Orange);
        AddBox(Cube, FVector(880, Side * 1500, 800), FVector(.2f, .1f, 14), Cyan);
        for (int32 Lane = 0; Lane < 2; ++Lane)
            AddBox(Cube, FVector(-900, Side * (Lane + .5f) * PadSpacing, 1), FVector(36, .06f, .02f), Cyan);
    }
    AddBox(Cube, FVector(950, 0, 1450), FVector(1, 18, 3), Wall);
    AddBox(Cube, FVector(950, 0, 150), FVector(1, 18, 3), Wall);
    AddBox(Cube, FVector(890, 0, 1300), FVector(.4f, 18.2f, .2f), Orange);
    AddBox(Cube, FVector(890, 0, 300), FVector(.4f, 18.2f, .2f), Orange);

    for (int32 Bay = 0; Bay < BayCount; ++Bay)
    {
        const FVector Pad = PadLocal(Bay);
        AddBox(Cylinder, FVector(Pad.X, Pad.Y, PadHeight * .5f), FVector(4.4f, 4.4f, PadHeight / 100.f), PadPaint);
        Bays[Bay].Ring = AddBox(Cylinder, FVector(Pad.X, Pad.Y, 4), FVector(4.9f, 4.9f, .08f), Cyan);
    }

    UPointLightComponent* Light = NewObject<UPointLightComponent>(this);
    Light->SetupAttachment(RootComponent);
    Light->SetRelativeLocation(FVector(-1600, 0, 1200));
    Light->SetIntensityUnits(ELightUnits::Candelas);
    Light->SetIntensity(400.f);
    Light->SetAttenuationRadius(5000.f);
    Light->SetCastShadows(false);
    AddInstanceComponent(Light);
    Light->RegisterComponent();
}

void AIDHangarDisplay::Build(UIDProgression* Progress)
{
    if (!Bays.IsEmpty()) return;
    Bays.SetNum(BayCount);
    BuildStage();
    for (int32 Bay = 0; Bay < BayCount; ++Bay) RebuildBay(Progress, Bay);
    SetSelectedBay(Progress ? Progress->GetSelectedSlot() : 0);
}

void AIDHangarDisplay::Tick(float DeltaSeconds)
{
    const bool bQuality = bIdleEnabled && (!GEngine || !GEngine->GetGameUserSettings() || GEngine->GetGameUserSettings()->GetOverallScalabilityLevel() > 0);
    IdleTime += FMath::Max(DeltaSeconds, 0.f);
    for (int32 I = 0; I < Bays.Num(); ++I)
    {
        FBayVisual& V = Bays[I];
        if (V.bTransition) { V.TransitionElapsed += FMath::Max(DeltaSeconds, 0.f); if (V.TransitionElapsed >= .6f) { V.TransitionElapsed = .6f; V.bTransition = false; } }
        if (!V.Root) continue;
        const float T = FMath::Clamp(V.TransitionElapsed / .6f, 0.f, 1.f);
        const float Lift = V.bTransition ? (1.f - FMath::InterpEaseInOut(0.f, 1.f, T, 2.f)) * 260.f : 0.f;
        const float Breath = bQuality ? FMath::Sin(IdleTime * 1.8f + I) * 2.5f : 0.f;
        V.Root->SetRelativeLocation(V.BaseLocation + FVector(0, 0, Lift + Breath));
        if (bQuality && V.Model) V.Model->AddLocalRotation(FRotator(0.f, DeltaSeconds * (I == SelectedBay ? 5.f : 1.5f), 0.f));
        for (UStaticMeshComponent* W : V.Weapons) if (W && bQuality) W->AddLocalRotation(FRotator(0.f, DeltaSeconds * 8.f, 0.f));
    }
}

void AIDHangarDisplay::PlayBayTransition(int32 Bay) { if (Bays.IsValidIndex(Bay)) { Bays[Bay].TransitionElapsed = 0.f; Bays[Bay].bTransition = true; } }
void AIDHangarDisplay::SetIdleEnabled(bool bEnabled) { bIdleEnabled = bEnabled; }
bool AIDHangarDisplay::IsBayTransitionActive(int32 Bay) const { return Bays.IsValidIndex(Bay) && Bays[Bay].bTransition; }
float AIDHangarDisplay::GetBayTransitionProgress(int32 Bay) const { return Bays.IsValidIndex(Bay) ? FMath::Clamp(Bays[Bay].TransitionElapsed / .6f, 0.f, 1.f) : 0.f; }

void AIDHangarDisplay::ClearBay(int32 Bay)
{
    FBayVisual& Visual = Bays[Bay];
    if (Visual.Root) Visual.Root->DestroyComponent(true);
    for (UStaticMeshComponent* Weapon : Visual.Weapons) if (Weapon) Weapon->DestroyComponent();
    if (Visual.Model) Visual.Model->DestroyComponent();
    Visual.Root = Visual.Model = nullptr;
    Visual.Weapons.Reset();
    Visual.Archetype = INDEX_NONE;
}

void AIDHangarDisplay::RebuildBay(UIDProgression* Progress, int32 Bay)
{
    if (!Progress || !Bays.IsValidIndex(Bay)) return;
    ClearBay(Bay);
    FBayVisual& Visual = Bays[Bay];
    const int32 Equipped = Progress->GetEquippedRobot(Bay);
    Visual.Archetype = Equipped;
    if (Equipped == INDEX_NONE) return;
    const int32 Frame = FMath::Clamp(Equipped, 0, 2);

    // Face the overview camera with a slight three-quarter turn.
    const FVector Pad = PadLocal(Bay);
    Visual.Root = NewObject<USceneComponent>(this);
    Visual.Root->SetupAttachment(RootComponent);
    Visual.BaseLocation = Pad;
    Visual.Root->SetRelativeLocationAndRotation(Pad, FRotator(0, (OverviewEye - Pad).Rotation().Yaw + 15.f, 0));
    AddInstanceComponent(Visual.Root);
    Visual.Root->RegisterComponent();

    static const TCHAR* Skeletal[] = {
        TEXT("/Game/Models/wr_scorpion/Walking/Robot_ScorpionWalking.Robot_ScorpionWalking"),
        TEXT("/Game/Models/forge_mecha/ronin_04/Robot_ronin_04.Robot_ronin_04"),
        TEXT("/Game/Models/cryptic_fenrir_rig/Robot_cryptic_fenrir_rig.Robot_cryptic_fenrir_rig")};
    if (USkeletalMesh* Mesh = LoadObject<USkeletalMesh>(nullptr, Skeletal[Frame]))
    {
        USkeletalMeshComponent* Model = NewObject<USkeletalMeshComponent>(this);
        Model->SetupAttachment(Visual.Root);
        Model->SetSkeletalMesh(Mesh);
        Model->SetRelativeTransform(IDRobotVisuals::FitModel(Mesh->GetBounds().GetBox(), Frame, 0.f, RobotScale));
        Model->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Model->SetTickableWhenPaused(true); // the front-end pauses the game while the Hangar is open
        AddInstanceComponent(Model); Model->RegisterComponent();
        // RONIN stands in its guard loop on the pad; combat uses ABP_Ronin.
        if (Frame == 1) if (UAnimSequence* Idle = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Models/forge_mecha/ronin_04/Sentinel.Sentinel"))) Model->PlayAnimation(Idle, true);
        Visual.Model = Model;
    }
    else if (UStaticMesh* Static = Frame == 0 ? LoadMesh(TEXT("/Game/Models/wr_scorpion/Robot_wr_scorpion.Robot_wr_scorpion")) : nullptr)
    {
        Visual.Model = AddBox(Static, FVector::ZeroVector, FVector::OneVector, nullptr, Visual.Root);
        Visual.Model->SetRelativeTransform(IDRobotVisuals::FitModel(Static->GetBounds().GetBox(), Frame, 0.f, RobotScale));
    }

    FIDLoadoutSnapshot Build;
    if (!Progress->GetCombatBuild(Bay, Build)) return;
    for (int32 I = 0; I < Build.WeaponIds.Num(); ++I)
    {
        UStaticMesh* Gun = LoadMesh(*IDWeaponCatalog::Get(Build.WeaponIds[I]).MeshPath);
        const FVector Offset = (IDRobotVisuals::HardpointOffset(I, Build.WeaponIds.Num(), Frame) + FVector(0, 0, IDRobotVisuals::CapsuleHalfHeight)) * RobotScale;
        Visual.Weapons.Add(AddBox(Gun, Offset, FVector(RobotScale), nullptr, Visual.Root));
    }
    PlayBayTransition(Bay);
}

void AIDHangarDisplay::SetSelectedBay(int32 Bay)
{
    if (!Bays.IsValidIndex(Bay)) return;
    SelectedBay = Bay;
    for (int32 I = 0; I < Bays.Num(); ++I)
        if (Bays[I].Ring) Bays[I].Ring->SetMaterial(0, I == Bay ? RingActive : RingIdle);
}
