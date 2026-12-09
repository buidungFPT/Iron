#include "IDWeaponProjectile.h"
#include "IDRobot.h"
#include "IDCombatVisual.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

AIDWeaponProjectile::AIDWeaponProjectile()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    SetReplicateMovement(true);
    NetUpdateFrequency = 30.f;
    Visual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ordnance"));
    SetRootComponent(Visual);
    Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Visual->SetCanEverAffectNavigation(false);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Paint(TEXT("/Game/Materials/M_Mech.M_Mech"));
    if (Sphere.Succeeded()) Visual->SetStaticMesh(Sphere.Object);
    if (Paint.Succeeded()) Visual->SetMaterial(0, Paint.Object);
    Visual->SetRelativeScale3D(FVector(.12f));
}
void AIDWeaponProjectile::BeginPlay()
{
    Super::BeginPlay();
    OnRep_Appearance();
}
void AIDWeaponProjectile::OnRep_Appearance()
{
    LastTrailPoint = GetActorLocation();
    TrailElapsed = 0.f;
    if (GetNetMode() == NM_DedicatedServer) return;
    UMaterialInstanceDynamic* Paint = Visual->CreateAndSetMaterialInstanceDynamic(0);
    if (Paint) Paint->SetVectorParameterValue(TEXT("BodyTint"), IDWeaponCatalog::Get(DefinitionId).Color);
    Visual->SetRelativeScale3D(FVector(IDWeaponCatalog::Get(DefinitionId).Family == 16 ? .24f : .12f));
}
void AIDWeaponProjectile::Initialize(AIDRobot* Source, const FIDWeaponDefinition& Definition, FVector Destination, AIDRobot* Target)
{
    Shooter = Source; Gun = Definition; DefinitionId = Definition.Id; HomingTarget = Target;
    const FVector Delta = Destination - GetActorLocation();
    Velocity = Delta.GetSafeNormal() * Gun.ProjectileSpeed;
    if (Gun.Delivery == EIDWeaponDelivery::Artillery)
    {
        const float FlightTime = FMath::Max(.2f, Delta.Size2D() / Gun.ProjectileSpeed);
        Velocity = Delta / FlightTime + FVector(0,0,490.f * FlightTime);
    }
    SetLifeSpan(FMath::Clamp(2.f * Gun.Range / Gun.ProjectileSpeed + 1.f, 1.f, 12.f));
    OnRep_Appearance();
}
void AIDWeaponProjectile::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority()) { UpdateTrail(DeltaSeconds); return; }
    if (!Shooter.IsValid()) { Destroy(); return; }
    // Substeps keep the ballistic arc stable during slow server frames.
    float Remaining = FMath::Min(DeltaSeconds, .5f);
    while (Remaining > KINDA_SMALL_NUMBER)
    {
        const float Step = FMath::Min(Remaining, 1.f / 60.f); Remaining -= Step;
        if (Gun.Delivery == EIDWeaponDelivery::Guided && HomingTarget.IsValid() && HomingTarget->IsAlive())
        {
            const FVector Desired = (HomingTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal() * Gun.ProjectileSpeed;
            Velocity = FMath::VInterpConstantTo(Velocity, Desired, Step, Gun.ProjectileSpeed * 2.f).GetSafeNormal() * Gun.ProjectileSpeed;
        }
        const FVector Gravity = Gun.Delivery == EIDWeaponDelivery::Artillery ? FVector(0,0,-980) : FVector::ZeroVector;
        const FVector Start = GetActorLocation();
        const FVector End = Start + Velocity * Step + Gravity * (.5f * Step * Step);
        Velocity += Gravity * Step;
        FHitResult Hit;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(ArsenalProjectile), false, this); Query.AddIgnoredActor(Shooter.Get());
        if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Query))
        {
            Shooter->ResolveWeaponImpact(Gun, Cast<AIDRobot>(Hit.GetActor()), Hit.ImpactPoint + Hit.ImpactNormal * .5f, Hit.ImpactNormal);
            Destroy(); return;
        }
        SetActorLocation(End); SetActorRotation(Velocity.Rotation());
        Travelled += FVector::Dist(Start, End);
        // Ballistic path is longer than horizontal range.
        if (Travelled > Gun.Range * (Gun.Delivery == EIDWeaponDelivery::Artillery ? 1.5f : 1.f)) { Destroy(); return; }
    }
    UpdateTrail(DeltaSeconds);
}
void AIDWeaponProjectile::UpdateTrail(float DeltaSeconds)
{
    if (GetNetMode() == NM_DedicatedServer) return;
    TrailElapsed += DeltaSeconds;
    if (TrailElapsed < .07f) return;
    const FVector Current = GetActorLocation();
    const float Distance = FVector::DistSquared(Current, LastTrailPoint);
    // Replication initialization/teleports must never draw a trail across the map.
    if (Distance > 1.f && Distance < FMath::Square(3000.f))
        AIDCombatVisual::SpawnShot(GetWorld(), DefinitionId, LastTrailPoint, Current, true);
    LastTrailPoint = Current;
    TrailElapsed = 0.f;
}
void AIDWeaponProjectile::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AIDWeaponProjectile, DefinitionId);
}
