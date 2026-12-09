#include "IDCombatVisual.h"
#include "IDWeaponCatalog.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"
#include "EngineUtils.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    constexpr int32 MaxVisualsPerWorld = 80;
    constexpr int32 MaxPieces = 12;
    bool ValidPoint(const FVector& Point)
    {
        return !Point.ContainsNaN() && Point.GetAbsMax() < 10000000.f;
    }
}

AIDCombatVisual::AIDCombatVisual()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = false;
    SetActorEnableCollision(false);
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("CosmeticRoot")));
    // Hard references collected by the cooker; no runtime-only asset discovery.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset(TEXT("/Game/Materials/M_Mech.M_Mech"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Fallback(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Sphere = SphereAsset.Object;
    Cube = CubeAsset.Object;
    TintMaterial = MaterialAsset.Succeeded() ? MaterialAsset.Object : Fallback.Object;
}

AIDCombatVisual* AIDCombatVisual::Create(UWorld* World, FVector Point, float Life)
{
    if (!World || World->GetNetMode() == NM_DedicatedServer || !ValidPoint(Point)) return nullptr;
    const int32 Quality = GEngine && GEngine->GetGameUserSettings() ? GEngine->GetGameUserSettings()->GetOverallScalabilityLevel() : 3;
    if (Quality <= 0 && Life < .5f) return nullptr;
    int32 Count = 0;
    for (TActorIterator<AIDCombatVisual> It(World); It; ++It)
        if (IsValid(*It) && ++Count >= MaxVisualsPerWorld) return nullptr;
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    Params.ObjectFlags |= RF_Transient;
    AIDCombatVisual* Visual = World->SpawnActor<AIDCombatVisual>(Point, FRotator::ZeroRotator, Params);
    if (Visual)
    {
        Visual->Duration = FMath::Clamp(Life, .06f, 1.5f);
        Visual->SetLifeSpan(Visual->Duration);
    }
    return Visual;
}

void AIDCombatVisual::AddPiece(UStaticMesh* Mesh, FVector Offset, FVector Dimensions, FLinearColor Color,
                               FVector Velocity, float Growth, float Gravity, bool bShrink)
{
    if (!Mesh || Pieces.Num() >= MaxPieces) return;
    UStaticMeshComponent* Piece = NewObject<UStaticMeshComponent>(this);
    Piece->SetStaticMesh(Mesh);
    Piece->SetupAttachment(RootComponent);
    Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Piece->SetGenerateOverlapEvents(false);
    Piece->SetCanEverAffectNavigation(false);
    Piece->SetCastShadow(false);
    Piece->SetRelativeLocation(Offset);
    Piece->SetRelativeScale3D(Dimensions / 100.f);
    if (TintMaterial)
    {
        UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(TintMaterial, this);
        Material->SetVectorParameterValue(TEXT("BodyTint"), Color);
        Material->SetVectorParameterValue(TEXT("Color"), Color);
        Piece->SetMaterial(0, Material);
    }
    Piece->RegisterComponent();
    Pieces.Add(Piece);
    FPieceMotion Motion;
    Motion.Velocity = Velocity;
    Motion.InitialScale = Piece->GetRelativeScale3D();
    Motion.Growth = Growth;
    Motion.Gravity = Gravity;
    Motion.bShrink = bShrink;
    Motions.Add(Motion);
}

void AIDCombatVisual::AddLine(FVector Start, FVector End, float Width, FLinearColor Color)
{
    const FVector Delta = End - Start;
    if (Delta.IsNearlyZero()) return;
    const int32 Before = Pieces.Num();
    AddPiece(Cube, (Start + End) * .5f - GetActorLocation(), FVector(Delta.Size(), Width, Width), Color);
    if (Pieces.Num() > Before) Pieces.Last()->SetWorldRotation(Delta.Rotation());
}

AIDCombatVisual* AIDCombatVisual::SpawnShot(UWorld* World, int32 WeaponId, FVector Start, FVector End, bool bFlight)
{
    if (!IDWeaponCatalog::IsValid(WeaponId) || !ValidPoint(Start) || !ValidPoint(End)) return nullptr;
    const FIDWeaponDefinition& Gun = IDWeaponCatalog::Get(WeaponId);
    const bool bBeam = Gun.Delivery == EIDWeaponDelivery::Beam;
    const bool bChain = Gun.Delivery == EIDWeaponDelivery::Chain;
    const bool bRocket = Gun.Family == 14 || Gun.Family == 15 || Gun.Family == 16;
    AIDCombatVisual* V = Create(World, Start, bFlight ? .22f : bBeam ? .1f : .18f);
    if (!V) return nullptr;
    const FVector Direction = (End - Start).GetSafeNormal();
    const float Size = Gun.Mount == EIDWeaponMount::Alpha || Gun.Mount == EIDWeaponMount::Beta ? 1.6f : 1.f;
    if (bFlight)
    {
        // End is the current projectile position; never paint its future path.
        V->AddLine(Start, End, (bRocket ? 6.f : 3.f) * Size, Gun.Color);
        if (bRocket)
        {
            V->AddPiece(V->Sphere, End - Start - Direction * 12.f, FVector(15, 15, 15) * Size,
                        FLinearColor(1.f,.38f,.08f), -Direction * 30.f, 1.8f);
            V->AddPiece(V->Sphere, FVector::ZeroVector, FVector(13, 13, 13) * Size,
                        FLinearColor(.24f,.27f,.3f), FVector(0,0,35), 2.2f, 0.f, false);
        }
        return V;
    }
    V->AddPiece(V->Sphere, Direction * 8.f, FVector(18,18,18) * Size,
                bBeam ? Gun.Color : FLinearColor(1.f,.72f,.22f));
    if (bRocket) return V; // Physical projectile owns all flight visuals.
    if (bChain)
    {
        FVector Previous = Start;
        const FVector Side = FVector::CrossProduct(Direction, FVector::UpVector).GetSafeNormal();
        for (int32 Index = 1; Index <= 5; ++Index)
        {
            const FVector Next = FMath::Lerp(Start, End, Index / 5.f) +
                (Index == 5 ? FVector::ZeroVector : Side * (Index % 2 ? 18.f : -18.f));
            V->AddLine(Previous, Next, 3.f * Size, Gun.Color);
            Previous = Next;
        }
    }
    else if (bBeam)
    {
        V->AddLine(Start, End, 6.f * Size, Gun.Color);
        V->AddPiece(V->Sphere, End - Start, FVector(15,15,15) * Size, Gun.Color);
    }
    else if (Gun.Delivery == EIDWeaponDelivery::Hitscan)
    {
        // Short kinetic tracer, distinct from the full continuous energy line.
        const float Length = FMath::Min(260.f, FVector::Distance(Start, End));
        V->AddLine(Start, Start + Direction * Length, 3.f * Size, FLinearColor(1.f,.8f,.4f));
    }
    return V;
}

AIDCombatVisual* AIDCombatVisual::SpawnImpact(UWorld* World, int32 WeaponId, FVector Point, FVector Normal, float Radius, bool bShield)
{
    if (!IDWeaponCatalog::IsValid(WeaponId) || !ValidPoint(Point) || !ValidPoint(Normal) || !FMath::IsFinite(Radius)) return nullptr;
    const FIDWeaponDefinition& Gun = IDWeaponCatalog::Get(WeaponId);
    const int32 Quality = GEngine && GEngine->GetGameUserSettings() ? GEngine->GetGameUserSettings()->GetOverallScalabilityLevel() : 3;
    const bool bBlast = Radius > 0.f && Quality > 1;
    if (Quality <= 1) Radius = 0.f;
    AIDCombatVisual* V = Create(World, Point, bBlast ? .85f : bShield ? .3f : .35f);
    if (!V) return nullptr;
    Normal = Normal.GetSafeNormal();
    if (Normal.IsNearlyZero()) Normal = FVector::UpVector;
    const FVector ColorSize = bBlast ? FVector(40.f) : FVector(16.f);
    V->AddPiece(V->Sphere, Normal * 4.f, ColorSize, bShield ? FLinearColor(.1f,.65f,1.f) : Gun.Color,
                Normal * 20.f, bBlast ? 3.f : 1.f);
    if (bShield)
    {
        V->AddPiece(V->Sphere, Normal * 7.f, FVector(5,48,48), FLinearColor(.2f,.8f,1.f), FVector::ZeroVector, 1.5f);
        if (!V->Pieces.IsEmpty()) V->Pieces.Last()->SetWorldRotation(Normal.Rotation());
        if (!bBlast) return V;
    }
    if (bBlast)
    {
        // Six expanding lobes read as an explosion without expensive translucent overdraw.
        const float Span = FMath::Clamp(Radius * .35f, 25.f, 160.f);
        for (int32 I = 0; I < 6; ++I)
        {
            const float A = I * PI / 3.f;
            const FVector Out(FMath::Cos(A), FMath::Sin(A), .4f);
            V->AddPiece(V->Sphere, Out * 12.f, FVector(Span * .35f), FLinearColor(1.f,.28f,.045f), Out * Span, 2.f);
        }
        V->AddPiece(V->Sphere, FVector(0,0,18), FVector(Span * .65f), FLinearColor(.18f,.2f,.22f), FVector(0,0,80), 2.f, 0.f, false);
    }
    else
    {
        const FVector Tangent = FVector::CrossProduct(Normal, FMath::Abs(Normal.Z) < .9f ? FVector::UpVector : FVector::RightVector).GetSafeNormal();
        for (int32 I = 0; I < 4; ++I)
            V->AddPiece(V->Cube, Normal * 7.f, FVector(5,5,12), FLinearColor(1.f,.65f,.15f),
                        Normal * 110.f + Tangent * ((I - 1.5f) * 55.f) + FVector(0,0,I * 22.f), 0.f, 220.f);
    }
    return V;
}

AIDCombatVisual* AIDCombatVisual::SpawnDeath(UWorld* World, FVector Point, float Scale)
{
    if (!FMath::IsFinite(Scale)) return nullptr;
    Scale = FMath::Clamp(Scale, .5f, 3.f);
    AIDCombatVisual* V = Create(World, Point, 1.5f);
    if (!V) return nullptr;
    V->AddPiece(V->Sphere, FVector::ZeroVector, FVector(90.f * Scale), FLinearColor(1.f,.38f,.06f), FVector::ZeroVector, 3.f);
    for (int32 I = 0; I < 7; ++I)
    {
        const float A = I * 2.f * PI / 7.f;
        V->AddPiece(V->Cube, FVector(0,0,20), FVector(18,12,25) * Scale, FLinearColor(.14f,.2f,.24f),
                    FVector(FMath::Cos(A)*200.f,FMath::Sin(A)*200.f,180.f + I*15.f)*Scale, 0.f, 400.f);
    }
    for (int32 I = 0; I < 3; ++I)
        V->AddPiece(V->Sphere, FVector((I-1)*24.f,0,35.f)*Scale, FVector(45.f*Scale), FLinearColor(.2f,.22f,.24f),
                    FVector((I-1)*20.f,0,65.f)*Scale, 2.f, 0.f, false);
    return V;
}

void AIDCombatVisual::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Elapsed += DeltaSeconds;
    const float Phase = FMath::Clamp(Elapsed / Duration, 0.f, 1.f);
    for (int32 I = 0; I < Pieces.Num(); ++I)
    {
        FPieceMotion& M = Motions[I];
        Pieces[I]->AddRelativeLocation(M.Velocity * DeltaSeconds);
        M.Velocity.Z -= M.Gravity * DeltaSeconds;
        const float Envelope = M.bShrink ? FMath::Max(.01f, 1.f - Phase) : 1.f;
        Pieces[I]->SetRelativeScale3D(M.InitialScale * (1.f + M.Growth * Phase) * Envelope);
    }
}
