#include "IDRobot.h"
#include "IDWalkingMesh.h"
#include "IDTargetingComponent.h"
#include "IDCombatVisual.h"
#include "IDCombatAudio.h"
#include "IDWeaponProjectile.h"
#include "IDGameMode.h"
#include "IDGameState.h"
#include "AIController.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AIDRobot::AIDRobot()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    Targeting = CreateDefaultSubobject<UIDTargetingComponent>(TEXT("Targeting"));
    GetCapsuleComponent()->InitCapsuleSize(85.f, 140.f);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    GetCharacterMovement()->MaxWalkSpeed = 650.f;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    bUseControllerRotationYaw = true;
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 700.f;
    SpringArm->SocketOffset = FVector(0.f, 100.f, 180.f);
    SpringArm->bUsePawnControlRotation = true;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Armor"));
    Body->SetupAttachment(RootComponent);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Weapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cannon"));
    Weapon->SetupAttachment(RootComponent);
    Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    if (Cube.Succeeded()) { Body->SetStaticMesh(Cube.Object); Weapon->SetStaticMesh(Cube.Object); }
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Paint(TEXT("/Game/Materials/M_Mech.M_Mech"));
    if (Paint.Succeeded()) { Body->SetMaterial(0, Paint.Object); Weapon->SetMaterial(0, Paint.Object); }

    ImportedModel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ImportedRobotModel"));
    ImportedModel->SetupAttachment(RootComponent);
    ImportedModel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ImportedModel->SetCanEverAffectNavigation(false);
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->SetCanEverAffectNavigation(false);
    WalkingModel = CreateDefaultSubobject<UIDWalkingMesh>(TEXT("WalkingRobotModel"));
    WalkingModel->SetupAttachment(RootComponent);
    WalkingModel->SetHiddenInGame(true);
    WalkingModel->AddTickPrerequisiteComponent(GetCharacterMovement());
    ImportedStaticMeshes.SetNum(4);
    ImportedSkeletalMeshes.SetNum(4);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Scorpion(TEXT("/Game/Models/wr_scorpion/Robot_wr_scorpion.Robot_wr_scorpion"));
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> Hawk(TEXT("/Game/Models/wr_hawk/Robot_wr_hawk.Robot_wr_hawk"));
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> Fenrir(TEXT("/Game/Models/cryptic_fenrir_rig/Robot_cryptic_fenrir_rig.Robot_cryptic_fenrir_rig"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Kid(TEXT("/Game/Models/wr_titans_kid/Robot_wr_titans_kid.Robot_wr_titans_kid"));
    ImportedStaticMeshes[0] = Scorpion.Object;
    ImportedSkeletalMeshes[1] = Hawk.Object;
    ImportedSkeletalMeshes[2] = Fenrir.Object;
    ImportedStaticMeshes[3] = Kid.Object;

    // Keep the original frames as a fallback if an imported asset is unavailable.
    for (int32 Frame = 0; Frame < 4; ++Frame)
    {
        auto Part = [&](const TCHAR* Label, FVector Position, FVector Size, FRotator Rotation, bool bRound, bool bAccent)
        {
            const FName Name(*FString::Printf(TEXT("Frame%d_%s"), Frame, Label));
            UStaticMeshComponent* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
            Mesh->SetupAttachment(RootComponent);
            Mesh->SetStaticMesh(bRound ? Cylinder.Object : Cube.Object);
            Mesh->SetRelativeLocation(Position);
            Mesh->SetRelativeScale3D(Size);
            Mesh->SetRelativeRotation(Rotation);
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Mesh->SetCanEverAffectNavigation(false);
            Mesh->ComponentTags.Add(FName(*FString::FromInt(Frame)));
            if (bAccent) Mesh->ComponentTags.Add(TEXT("Accent"));
            if (Paint.Succeeded()) Mesh->SetMaterial(0, Paint.Object);
            VisualParts.Add(Mesh);
        };
        const float Width = Frame == 1 ? 42.f : Frame == 2 ? 66.f : Frame == 3 ? 70.f : 52.f;
        for (int32 Side = -1; Side <= 1; Side += 2)
        {
            const FString Prefix = Side < 0 ? TEXT("L") : TEXT("R");
            auto Limb = [&](const TCHAR* Label, FVector Position, FVector Size, FRotator Rotation, bool bRound = false, bool bAccent = false)
            {
                Part(*(Prefix + Label), Position, Size, Rotation, bRound, bAccent);
            };
            // Heel and toe stay above the capsule's -140 cm floor.
            Limb(TEXT("Foot"), FVector(14, Side * Width, -122), FVector(.85f,.46f,.32f), FRotator::ZeroRotator);
            Limb(TEXT("Shin"), FVector(-8, Side * Width, -83), FVector(.32f,.32f,.65f), FRotator(-18,0,0));
            Limb(TEXT("Knee"), FVector(10, Side * Width, -52), FVector(.46f,.26f,.46f), FRotator(0,0,90), true, true);
            Limb(TEXT("Thigh"), FVector(-6, Side * Width, -25), FVector(.42f,.38f,.55f), FRotator(22,0,0));
            if (Frame == 1)
                Limb(TEXT("Fin"), FVector(-30, Side * 48, 42), FVector(.85f,.13f,.55f), FRotator(-30,0,Side * 25), false, true);
            else if (Frame == 2)
                Limb(TEXT("Mantle"), FVector(0, Side * 62, 48), FVector(.8f,.28f,1.05f), FRotator(0,0,Side * 12));
            else if (Frame == 3)
            {
                Limb(TEXT("Tower"), FVector(-20, Side * 60, 70), FVector(.65f,.35f,1.1f), FRotator(0,0,Side * 16));
                Limb(TEXT("Vent"), FVector(-56, Side * 55, 56), FVector(.25f,.28f,.68f), FRotator(-20,0,0), false, true);
            }
        }
        Part(TEXT("Hip"), FVector(-5,0,-12), FVector(.65f, Width * .021f,.3f), FRotator::ZeroRotator, false, false);
        Part(TEXT("Spine"), FVector(-42,0,42), FVector(.32f,.38f,1.15f), FRotator(-12,0,0), false, true);
        Part(TEXT("Sensor"), FVector(43,0,Frame == 1 ? 60 : 86), FVector(.16f,.58f,.12f), FRotator::ZeroRotator, false, true);
        if (Frame == 0)
        {
            Part(TEXT("OffsetShield"), FVector(24,-58,48), FVector(.42f,.25f,.98f), FRotator(-18,0,-12), false, false);
            Part(TEXT("Counterweight"), FVector(-38,48,52), FVector(.5f,.35f,.65f), FRotator(15,0,0), false, true);
        }
        if (Frame == 2 || Frame == 3)
            Part(TEXT("Reactor"), FVector(-57,0,55), FVector(.55f,.55f,.75f), FRotator::ZeroRotator, true, true);
    }
}
FIDRobotStats AIDRobot::GetStats(int32 Index)
{
    switch (Index)
    {
    case 1: return {850.f, 200.f, 800.f, 45.f, .15f, 4500.f};
    case 2: return {1800.f, 600.f, 430.f, 160.f, .6f, 7500.f};
    case 3: return {4000.f, 1000.f, 330.f, 150.f, .3f, 6500.f};
    default: return {1000.f, 300.f, 650.f, 65.f, .2f, 6000.f};
    }
}
void AIDRobot::ApplyShieldDamage(float Damage, float& Armor, float& Barrier)
{
    if (!FMath::IsFinite(Damage) || Damage <= 0.f) return;
    const float Absorbed = FMath::Min(Barrier, Damage);
    Barrier = FMath::Max(0.f, Barrier - Absorbed);
    Armor = FMath::Max(0.f, Armor - (Damage - Absorbed));
}
void AIDRobot::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority()) ConfigureLoadout(LoadoutIndex);
    OnRep_Appearance();
}
void AIDRobot::ConfigureLoadout(int32 Index)
{
    if (!HasAuthority() || !IsAlive() || Index < 0 || Index > 2) return;
    LoadoutIndex = Index;
    const FIDRobotStats Stats = GetStats(Index);
    Health = MaxHealth = Stats.Health;
    Shield = MaxShield = Stats.Shield;
    bTitan = Index == 3;
    OnRep_Appearance();
}
void AIDRobot::OnRep_Appearance()
{
    OnRep_MovementEffects();
    const int32 Frame = bTitan ? 3 : FMath::Clamp(LoadoutIndex, 0, 2);
    const FVector HullSizes[] = {FVector(.9f,1.05f,.85f), FVector(.95f,.65f,.55f), FVector(1.05f,1.15f,.9f), FVector(1.2f,1.25f,1.05f)};
    Body->SetRelativeLocation(FVector(0,0,Frame == 1 ? 28 : 40));
    Body->SetRelativeScale3D(HullSizes[Frame]);
    Body->SetRelativeRotation(FRotator(Frame == 1 ? -15 : -8,0,0));
    Weapon->SetRelativeLocation(FVector(62, Frame == 0 ? 48 : 0, Frame == 1 ? 20 : 52));
    Weapon->SetRelativeScale3D(Frame == 2 ? FVector(1.45f,.58f,.5f) : Frame == 1 ? FVector(1.05f,.25f,.22f) : FVector(1.3f,.38f,.32f));
    const FIDWeaponDefinition& Gun = GetWeaponDefinition();
    if (UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *Gun.MeshPath))
    {
        Weapon->SetStaticMesh(Mesh);
        Weapon->SetRelativeScale3D(FVector::OneVector);
    }
    const bool bImported = ApplyImportedAppearance(Frame);
    Body->SetHiddenInGame(bImported);
    Weapon->SetHiddenInGame(false);
    const FName FrameTag(*FString::FromInt(Frame));
    for (UStaticMeshComponent* Part : VisualParts)
        Part->SetHiddenInGame(bImported || !Part->ComponentHasTag(FrameTag));

    if (VisualPaint.Num() == 0 && HasActorBegunPlay())
    {
        for (int32 Index = 0; Index < 2; ++Index)
            VisualPaint.Add(UMaterialInstanceDynamic::Create(Body->GetMaterial(0), this));
        Body->SetMaterial(0, VisualPaint[0]);
        Weapon->SetMaterial(0, VisualPaint[0]);
        Weapon->SetMaterial(1, VisualPaint[1]);
        for (UStaticMeshComponent* Part : VisualParts)
            Part->SetMaterial(0, VisualPaint[Part->ComponentHasTag(TEXT("Accent")) ? 1 : 0]);
    }
    if (VisualPaint.Num() == 2)
    {
        const FLinearColor HullColors[] = {FLinearColor(.12f,.22f,.26f), FLinearColor(.16f,.28f,.21f), FLinearColor(.28f,.16f,.1f), FLinearColor(.22f,.18f,.3f)};
        VisualPaint[0]->SetVectorParameterValue(TEXT("BodyTint"), HullColors[Frame]);
        VisualPaint[1]->SetVectorParameterValue(TEXT("BodyTint"), TeamId == 0 ? FLinearColor(.08f,.8f,1.f) : FLinearColor(1.f,.28f,.06f));
    }
}
bool AIDRobot::ApplyImportedAppearance(int32 Frame)
{
    WalkingModel->Configure(nullptr, FTransform::Identity);
    UStaticMesh* Static = ImportedStaticMeshes.IsValidIndex(Frame) ? ImportedStaticMeshes[Frame].Get() : nullptr;
    USkeletalMesh* Skeletal = ImportedSkeletalMeshes.IsValidIndex(Frame) ? ImportedSkeletalMeshes[Frame].Get() : nullptr;
    ImportedModel->SetHiddenInGame(!Static);
    GetMesh()->SetHiddenInGame(!Skeletal);
    ImportedModel->SetStaticMesh(Static);
    GetMesh()->SetSkeletalMesh(Skeletal);
    if (!Static && !Skeletal) return false;

    // Source models have different units and pivots. Fit the visible geometry
    // to the existing capsule floor without changing gameplay collision or stats.
    USceneComponent* Visual = Static ? static_cast<USceneComponent*>(ImportedModel) : GetMesh();
    const FRotator Rotation(0.f, -90.f, 0.f);
    const FBox SourceBounds = (Static ? Static->GetBounds() : Skeletal->GetBounds()).GetBox();
    const FBox Bounds = SourceBounds.TransformBy(FTransform(Rotation));
    const float Scale = (Frame == 3 ? 330.f : 260.f) / FMath::Max(Bounds.GetSize().Z, 1.f);
    const FVector Center = Bounds.GetCenter();
    Visual->SetRelativeRotation(Rotation);
    Visual->SetRelativeScale3D(FVector(Scale));
    Visual->SetRelativeLocation(FVector(-Center.X * Scale, -Center.Y * Scale,
        -GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight() - Bounds.Min.Z * Scale));
    if (Frame == 2 && Skeletal)
    {
        WalkingModel->Configure(Skeletal, Visual->GetRelativeTransform());
        GetMesh()->SetHiddenInGame(true);
    }
    return true;
}
void AIDRobot::SetBot(bool Value)
{
    if (!HasAuthority()) return;
    bBot = Value;
    if (bBot)
    {
        WeaponIndex = FMath::Clamp(LoadoutIndex, 0, 2) * IDWeaponCatalog::FamilyCount + GetUniqueID() % IDWeaponCatalog::FamilyCount;
        Ammo = GetWeaponDefinition().Magazine;
        OnRep_Appearance();
    }
}
void AIDRobot::SetMoveInput(FVector2D Value) { MoveInput = Value.ContainsNaN() ? FVector2D::ZeroVector : Value / FMath::Max(1.0, Value.Size()); }
void AIDRobot::SetLookInput(FVector2D Value) { AddControllerYawInput(Value.X); AddControllerPitchInput(Value.Y); }
bool AIDRobot::CanAct() const
{
    const AIDGameState* State = GetWorld() ? GetWorld()->GetGameState<AIDGameState>() : nullptr;
    return IsAlive() && (!State || !State->bMatchEnded);
}
void AIDRobot::ActivateTitan() { ServerTitan(); }
void AIDRobot::ServerTitan_Implementation()
{
    if (!CanAct() || EMPRemaining > 0.f || bTitan || TitanCharge < 100.f) return;
    const float HealthRatio = Health / MaxHealth, ShieldRatio = Shield / MaxShield;
    TitanCharge = 0.f;
    bTitan = true;
    WeaponIndex = IDWeaponCatalog::Default(true);
    Ammo = GetWeaponDefinition().Magazine;
    ReloadRemaining = 0.f;
    LoadoutIndex = 3;
    const FIDRobotStats Stats = GetStats(3);
    MaxHealth = Stats.Health; MaxShield = Stats.Shield;
    Health = MaxHealth * HealthRatio; Shield = MaxShield * ShieldRatio;
    OnRep_Appearance();
}
int32 AIDRobot::MagazineSize(int32 Index) { return Index == 1 ? 30 : Index == 2 ? 4 : 6; }
bool AIDRobot::ConsumeRound(int32& Rounds, float ReloadTime)
{
    if (Rounds <= 0 || ReloadTime > 0.f) return false;
    --Rounds;
    return true;
}
void AIDRobot::CycleWeapon() { ServerCycleWeapon(); }
void AIDRobot::ReloadWeapon() { ServerReloadWeapon(); }
void AIDRobot::ActivateModule() { ServerModule(); }
const FIDWeaponDefinition& AIDRobot::GetWeaponDefinition() const { return IDWeaponCatalog::Get(WeaponIndex); }
UStaticMesh* AIDRobot::GetWeaponMesh() const { return Weapon->GetStaticMesh(); }
void AIDRobot::EquipWeapon(int32 Id) { ServerEquipWeapon(Id); }
void AIDRobot::ServerEquipWeapon_Implementation(int32 Id)
{
    if (!CanAct() || ReloadRemaining > 0.f || !IDWeaponCatalog::CanEquip(Id, bTitan) || Id == WeaponIndex) return;
    WeaponIndex = Id;
    Ammo = 0;
    ReloadRemaining = GetWeaponDefinition().Reload;
    FireTimer = 0.f;
    ConsecutiveFire = 0.f;
    OnRep_Appearance();
    ForceNetUpdate();
}
void AIDRobot::ServerCycleWeapon_Implementation()
{
    ServerEquipWeapon_Implementation(IDWeaponCatalog::Next(WeaponIndex, bTitan));
}
void AIDRobot::ServerReloadWeapon_Implementation()
{
    if (!CanAct() || ReloadRemaining > 0.f || Ammo >= GetWeaponDefinition().Magazine) return;
    ReloadRemaining = GetWeaponDefinition().Reload;
    ConsecutiveFire = 0.f;
}
void AIDRobot::ServerModule_Implementation()
{
    if (!CanAct() || EMPRemaining > 0.f || ModuleCooldown > 0.f) return;
    ModuleCooldown = 30.f;
    Shield = FMath::Min(MaxShield, Shield + MaxShield * .5f);
    SuppressionRemaining = 0.f;
}
void AIDRobot::StartFire() { ServerSetFire(true); }
void AIDRobot::StopFire() { ServerSetFire(false); }
void AIDRobot::ActivateAbility() { ServerAbility(); }
void AIDRobot::ActivateOrbital() { ServerOrbital(); }
void AIDRobot::ServerSetFire_Implementation(bool Value) { bFiring = Value && CanAct(); }
void AIDRobot::ServerAbility_Implementation()
{
    if (!CanAct() || EMPRemaining > 0.f || AbilityCooldown > 0.f) return;
    AbilityCooldown = bTitan ? 20.f : 12.f;
    if (LoadoutIndex == 1) LaunchCharacter(GetActorForwardVector() * 1600.f + FVector(0.f, 0.f, 120.f), true, true);
    else if (LoadoutIndex == 0) Health = FMath::Min(MaxHealth, Health + MaxHealth * .25f);
    else Shield = FMath::Min(MaxShield, Shield + MaxShield * .75f);
}
void AIDRobot::ServerOrbital_Implementation()
{
    if (!CanAct() || EMPRemaining > 0.f || OrbitalCharge < 100.f) return;
    OrbitalCharge = 0.f;
    FVector Eye; FRotator Aim;
    if (Controller) Controller->GetPlayerViewPoint(Eye, Aim);
    else { Eye = GetActorLocation(); Aim = GetActorRotation(); }
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(Orbital), false, this);
    const FVector End = Eye + Aim.Vector() * 6500.f;
    GetWorld()->LineTraceSingleByChannel(Hit, Eye, End, ECC_Visibility, Params);
    const FVector Impact = Hit.bBlockingHit ? Hit.ImpactPoint : End;
    MulticastShot(31, Impact + FVector(0.f, 0.f, 2500.f), Impact, true);
    MulticastImpact(30, Impact, FVector::UpVector, 850.f, false);
    for (TActorIterator<AIDRobot> It(GetWorld()); It; ++It)
        if (It->TeamId != TeamId && It->IsAlive() && FVector::DistSquared(It->GetActorLocation(), Impact) < FMath::Square(850.f))
        {
            FHitResult Occlusion;
            if (!GetWorld()->LineTraceSingleByChannel(Occlusion, Impact + FVector(0.f,0.f,30.f), It->GetActorLocation(), ECC_Visibility, Params) || Occlusion.GetActor() == *It)
                UGameplayStatics::ApplyDamage(*It, 700.f, Controller, this, UDamageType::StaticClass());
        }
}
void AIDRobot::OnRep_MovementEffects()
{
    GetCharacterMovement()->MaxWalkSpeed = RootRemaining > 0.f ? 0.f : GetStats(LoadoutIndex).Speed * 1.05f * (SlowRemaining > 0.f ? .55f : 1.f);
}
float AIDRobot::DealWeaponDamage(AIDRobot* Enemy, float Damage, bool bBypass)
{
    if (!Enemy || Enemy->TeamId == TeamId || !Enemy->IsAlive()) return 0.f;
    const float Barrier = Enemy->Shield;
    if (bBypass) Enemy->Shield = 0.f;
    const float Dealt = UGameplayStatics::ApplyDamage(Enemy, Damage, Controller, this, UDamageType::StaticClass());
    if (bBypass && Enemy->IsAlive()) Enemy->Shield = Barrier;
    OrbitalCharge = FMath::Min(100.f, OrbitalCharge + Dealt * .025f);
    if (!bTitan) TitanCharge = FMath::Min(100.f, TitanCharge + Dealt * .015f);
    return Dealt;
}
void AIDRobot::ApplyWeaponEffect(const FIDWeaponDefinition& Gun, AIDRobot* Enemy)
{
    const float Duration = Gun.EffectDuration;
    switch (Gun.Effect)
    {
    case EIDWeaponEffect::Burn:
    case EIDWeaponEffect::Corrosion:
    {
        // One damage-over-time channel per source; refresh instead of unbounded stacking.
        FDamageOverTime* Existing = Enemy->DamageOverTime.FindByPredicate([this](const FDamageOverTime& D) { return D.Source.Get() == this; });
        const FDamageOverTime DOT{Duration, Gun.Damage * .18f, Gun.Effect == EIDWeaponEffect::Corrosion, this};
        if (Existing) *Existing = DOT; else Enemy->DamageOverTime.Add(DOT);
        break;
    }
    case EIDWeaponEffect::Freeze: Enemy->SlowRemaining = FMath::Max(Enemy->SlowRemaining, Duration); break;
    case EIDWeaponEffect::EMP: Enemy->EMPRemaining = FMath::Max(Enemy->EMPRemaining, Duration); break;
    case EIDWeaponEffect::Suppression: Enemy->SuppressionRemaining = FMath::Max(Enemy->SuppressionRemaining, Duration); break;
    case EIDWeaponEffect::Root: Enemy->RootRemaining = FMath::Max(Enemy->RootRemaining, Duration); break;
    case EIDWeaponEffect::Gravity:
        Enemy->SlowRemaining = FMath::Max(Enemy->SlowRemaining, Duration);
        Enemy->LaunchCharacter((GetActorLocation() - Enemy->GetActorLocation()).GetSafeNormal2D() * 250.f, false, false);
        break;
    case EIDWeaponEffect::Disrupt:
        Enemy->AbilityCooldown = FMath::Max(Enemy->AbilityCooldown, Duration);
        Enemy->ModuleCooldown = FMath::Max(Enemy->ModuleCooldown, Duration);
        break;
    default: break;
    }
    Enemy->OnRep_MovementEffects();
}
void AIDRobot::ResolveWeaponImpact(const FIDWeaponDefinition& Gun, AIDRobot* DirectTarget, FVector Point, FVector Normal)
{
    if (!HasAuthority()) return;
    const bool bShieldHit = DirectTarget && DirectTarget->Shield > 0.f &&
        Gun.Effect != EIDWeaponEffect::ShieldBreak && Gun.Effect != EIDWeaponEffect::Corrosion;
    MulticastImpact(Gun.Id, Point, Normal, Gun.SplashRadius, bShieldHit);
    auto Hit = [&](AIDRobot* Enemy, float Scale)
    {
        const float Dealt = DealWeaponDamage(Enemy, Gun.Damage * Scale, Gun.Effect == EIDWeaponEffect::ShieldBreak || Gun.Effect == EIDWeaponEffect::Corrosion);
        if (Dealt > 0.f && Enemy->IsAlive()) ApplyWeaponEffect(Gun, Enemy);
        if (Gun.Effect == EIDWeaponEffect::Drain && IsAlive()) Health = FMath::Min(MaxHealth, Health + Dealt * .3f);
    };
    if (Gun.SplashRadius <= 0.f) { if (DirectTarget) Hit(DirectTarget, 1.f); return; }
    for (TActorIterator<AIDRobot> It(GetWorld()); It; ++It)
    {
        if (It->TeamId == TeamId || !It->IsAlive()) continue;
        const float Distance = FVector::Dist(Point, It->GetActorLocation());
        if (Distance > Gun.SplashRadius) continue;
        FHitResult Cover;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(ArsenalBlast), false, this);
        if (GetWorld()->LineTraceSingleByChannel(Cover, Point, It->GetActorLocation(), ECC_Visibility, Query) && Cover.GetActor() != *It) continue;
        Hit(*It, FMath::Lerp(1.f, .3f, Distance / Gun.SplashRadius));
    }
}
void AIDRobot::FireWeapon()
{
    if (!ConsumeRound(Ammo, ReloadRemaining)) return;
    FIDWeaponDefinition Gun = GetWeaponDefinition();
    Gun.Damage *= SuppressionRemaining > 0.f ? .75f : 1.f;
    if (Gun.Family == 29) Gun.Damage *= 1.f + FMath::Min(ConsecutiveFire, 3.f) * .12f;
    FVector Eye; FRotator Aim;
    if (Controller) Controller->GetPlayerViewPoint(Eye, Aim);
    else { Eye = GetActorLocation() + FVector(0,0,60); Aim = GetActorRotation(); }
    if (bBot && Target.IsValid()) { Eye = GetActorLocation() + FVector(0,0,60); Aim = (Target->GetActorLocation() - Eye).Rotation(); }
    AIDRobot* Selected = nullptr;
    if (!bBot && Targeting)
    {
        Targeting->RefreshSelection();
        Selected = Targeting->GetSelectedTarget();
        if (Selected) Aim = (Selected->GetActorLocation() - Eye).Rotation();
    }
    const FBoxSphereBounds Bounds = Weapon->GetStaticMesh()->GetBounds();
    const FVector Muzzle = Weapon->GetComponentTransform().TransformPosition(FVector(Bounds.Origin.X + Bounds.BoxExtent.X + 5.f, 0, 0));
    for (int32 Pellet = 0; Pellet < Gun.Pellets; ++Pellet)
    {
        const FVector Direction = FMath::VRandCone(Aim.Vector(), FMath::DegreesToRadians(Gun.SpreadDegrees));
        FCollisionQueryParams Query(SCENE_QUERY_STAT(ArsenalAim), false, this);
        FHitResult AimHit;
        FVector End = Eye + Direction * Gun.Range;
        if (GetWorld()->LineTraceSingleByChannel(AimHit, Eye, End, ECC_Visibility, Query)) End = AimHit.ImpactPoint;
        if (Gun.Delivery == EIDWeaponDelivery::Projectile || Gun.Delivery == EIDWeaponDelivery::Guided || Gun.Delivery == EIDWeaponDelivery::Artillery)
        {
            AIDRobot* Lock = Selected;
            if (Gun.Delivery == EIDWeaponDelivery::Guided && !Lock)
            {
                float Best = .965f;
                for (TActorIterator<AIDRobot> It(GetWorld()); It; ++It)
                {
                    const FVector Delta = It->GetActorLocation() - Muzzle;
                    const float Dot = FVector::DotProduct(Delta.GetSafeNormal(), Aim.Vector());
                    if (It->TeamId == TeamId || !It->IsAlive() || Delta.SizeSquared() > FMath::Square(Gun.Range) || Dot <= Best) continue;
                    FHitResult Sight;
                    if (GetWorld()->LineTraceSingleByChannel(Sight, Muzzle, It->GetActorLocation(), ECC_Visibility, Query) && Sight.GetActor() != *It) continue;
                    Lock = *It; Best = Dot;
                }
            }
            FActorSpawnParameters Spawn; Spawn.Owner = this; Spawn.Instigator = this;
            Spawn.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
            if (AIDWeaponProjectile* Projectile = GetWorld()->SpawnActor<AIDWeaponProjectile>(Muzzle, (End - Muzzle).Rotation(), Spawn))
                Projectile->Initialize(this, Gun, End, Lock);
            MulticastShot(Gun.Id, Muzzle, End, Pellet == 0);
        }
        else
        {
            FHitResult Hit;
            AIDRobot* Enemy = nullptr;
            if (GetWorld()->LineTraceSingleByChannel(Hit, Muzzle, End + Direction * 2.f, ECC_Visibility, Query))
            {
                End = Hit.ImpactPoint;
                Enemy = Cast<AIDRobot>(Hit.GetActor());
                ResolveWeaponImpact(Gun, Enemy, End + Hit.ImpactNormal * .5f, Hit.ImpactNormal);
            }
            if (Gun.Delivery == EIDWeaponDelivery::Chain && Enemy && Enemy->TeamId != TeamId)
            {
                // Up to two secondary targets, with an occlusion check for every arc.
                TArray<AIDRobot*> Visited{Enemy};
                FVector Previous = Enemy->GetActorLocation();
                for (int32 Jump = 0; Jump < 2; ++Jump)
                {
                    AIDRobot* Next = nullptr; float Nearest = 900.f;
                    for (TActorIterator<AIDRobot> It(GetWorld()); It; ++It)
                    {
                        const float Distance = FVector::Dist(Previous, It->GetActorLocation());
                        if (*It == this || It->TeamId == TeamId || !It->IsAlive() || Visited.Contains(*It) || Distance >= Nearest) continue;
                        FHitResult Block; FCollisionQueryParams ArcQuery(SCENE_QUERY_STAT(ArsenalArc), false, Enemy);
                        if (GetWorld()->LineTraceSingleByChannel(Block, Previous, It->GetActorLocation(), ECC_Visibility, ArcQuery) && Block.GetActor() != *It) continue;
                        Next = *It; Nearest = Distance;
                    }
                    if (!Next) break;
                    Gun.Damage *= .65f;
                    ResolveWeaponImpact(Gun, Next, Next->GetActorLocation());
                    MulticastShot(Gun.Id, Previous, Next->GetActorLocation(), false);
                    Previous = Next->GetActorLocation(); Enemy = Next; Visited.Add(Next);
                }
            }
            MulticastShot(Gun.Id, Muzzle, End, Pellet == 0);
        }
    }
}
void AIDRobot::MulticastShot_Implementation(int32 Id, FVector Start, FVector End, bool bPlayAudio)
{
    AIDCombatVisual::SpawnShot(GetWorld(), Id, Start, End, false);
    if (bPlayAudio) IDCombatAudio::PlayShot(GetWorld(), Id, Start);
}
void AIDRobot::MulticastImpact_Implementation(int32 Id, FVector Point, FVector Normal, float Radius, bool bShield)
{
    AIDCombatVisual::SpawnImpact(GetWorld(), Id, Point, Normal, Radius, bShield);
    IDCombatAudio::PlayImpact(GetWorld(), Id, Point, Radius);
}
void AIDRobot::OnRep_Health()
{
    if (IsAlive() || bDeathPresented) return;
    bDeathPresented = true;
    AIDCombatVisual::SpawnDeath(GetWorld(), GetActorLocation(), bTitan ? 1.5f : 1.f);
    IDCombatAudio::PlayDeath(GetWorld(), GetActorLocation());
}
float AIDRobot::TakeDamage(float Damage, const FDamageEvent& Event, AController* Instigator, AActor* Causer)
{
    if (!HasAuthority() || !CanAct() || !FMath::IsFinite(Damage) || Damage <= 0.f) return 0.f;
    const AIDRobot* Attacker = Cast<AIDRobot>(Causer);
    if (Attacker && Attacker->TeamId == TeamId) return 0.f;
    const float Before = Health + Shield;
    ApplyShieldDamage(Damage, Health, Shield);
    SinceDamage = 0.f;
    if (!IsAlive() && !bDeathHandled)
    {
        bDeathHandled = true;
        OnRep_Health();
        bFiring = false;
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        if (AIDGameMode* Mode = GetWorld()->GetAuthGameMode<AIDGameMode>()) Mode->HandleRobotDestroyed(this, Instigator);
    }
    return Before - Health - Shield;
}
void AIDRobot::UpdateBot(float DeltaSeconds)
{
    BotDecisionTimer -= DeltaSeconds;
    if (BotDecisionTimer <= 0.f)
    {
        BotDecisionTimer = .5f;
        Target.Reset();
        float Nearest = TNumericLimits<float>::Max();
        for (TActorIterator<AIDRobot> It(GetWorld()); It; ++It)
            if (It->TeamId != TeamId && It->IsAlive())
            {
                const float Distance = FVector::DistSquared(GetActorLocation(), It->GetActorLocation());
                if (Distance < Nearest) { Nearest = Distance; Target = *It; }
            }
    }
    FVector Objective = FVector::ZeroVector;
    float ObjectiveDistance = TNumericLimits<float>::Max();
    if (const AIDGameState* State = GetWorld()->GetGameState<AIDGameState>())
    {
        for (int32 Index = 0; Index < State->BeaconOwners.Num(); ++Index)
            if (State->BeaconOwners[Index] != TeamId)
            {
                const FVector Beacon = AIDGameMode::BeaconLocation(Index);
                const float Distance = FVector::DistSquared2D(GetActorLocation(), Beacon);
                if (Distance < ObjectiveDistance) { ObjectiveDistance = Distance; Objective = Beacon; }
            }
    }
    if (ObjectiveDistance < TNumericLimits<float>::Max())
    {
        FVector Direction = (Objective - GetActorLocation()).GetSafeNormal2D();
        FHitResult Obstacle;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(BotSteering), false, this);
        if (GetWorld()->LineTraceSingleByChannel(Obstacle, GetActorLocation(), GetActorLocation() + Direction * 250.f, ECC_Visibility, Params))
            Direction = FVector(-Direction.Y, Direction.X, 0.f) * (GetUniqueID() % 2 == 0 ? 1.f : -1.f);
        if (ObjectiveDistance > FMath::Square(180.f)) AddMovementInput(Direction);
    }
    if (!Target.IsValid()) { bFiring = false; return; }
    const FVector Delta = Target->GetActorLocation() - GetActorLocation();
    FRotator Facing = Delta.Rotation(); Facing.Pitch = 0.f; Facing.Roll = 0.f;
    SetActorRotation(Facing);
    if (Controller) Controller->SetControlRotation(Facing);
    if (ObjectiveDistance == TNumericLimits<float>::Max() && Delta.SizeSquared2D() > FMath::Square(GetWeaponDefinition().Range * .5f)) AddMovementInput(Delta.GetSafeNormal2D());
    bFiring = Delta.SizeSquared() < FMath::Square(GetWeaponDefinition().Range);
    if (Shield < MaxShield * .35f && ModuleCooldown <= 0.f) ServerModule_Implementation();
    if (Health < MaxHealth * .65f && AbilityCooldown <= 0.f) ServerAbility_Implementation();
    if (OrbitalCharge >= 100.f) ServerOrbital_Implementation();
    if (TitanCharge >= 100.f && !bTitan) ServerTitan_Implementation();
}
void AIDRobot::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!CanAct()) return;
    if (IsLocallyControlled() && !bBot)
    {
        const FRotator Yaw(0.f, GetControlRotation().Yaw, 0.f);
        AddMovementInput(Yaw.Vector(), MoveInput.Y);
        AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), MoveInput.X);
    }
    if (!HasAuthority()) return;
    EMPRemaining = FMath::Max(0.f, EMPRemaining - DeltaSeconds);
    SlowRemaining = FMath::Max(0.f, SlowRemaining - DeltaSeconds);
    RootRemaining = FMath::Max(0.f, RootRemaining - DeltaSeconds);
    OnRep_MovementEffects();
    for (int32 Index = DamageOverTime.Num() - 1; Index >= 0; --Index)
    {
        FDamageOverTime& DOT = DamageOverTime[Index];
        const float Step = FMath::Min(DOT.Remaining, DeltaSeconds);
        if (DOT.Source.IsValid()) DOT.Source->DealWeaponDamage(this, DOT.Rate * Step, DOT.bBypass);
        DOT.Remaining -= Step;
        if (DOT.Remaining <= 0.f || !DOT.Source.IsValid()) DamageOverTime.RemoveAtSwap(Index);
    }
    if (!IsAlive()) return;
    ModuleCooldown = FMath::Max(0.f, ModuleCooldown - DeltaSeconds);
    SuppressionRemaining = FMath::Max(0.f, SuppressionRemaining - DeltaSeconds);
    if (ReloadRemaining > 0.f)
    {
        ReloadRemaining = FMath::Max(0.f, ReloadRemaining - DeltaSeconds);
        if (ReloadRemaining == 0.f) Ammo = GetWeaponDefinition().Magazine;
    }
    AbilityCooldown = FMath::Max(0.f, AbilityCooldown - DeltaSeconds);
    SinceDamage += DeltaSeconds;
    if (SinceDamage > 6.f) Health = FMath::Min(MaxHealth, Health + DeltaSeconds * 8.f); // Repair drone passive.
    if (SinceDamage > 6.f) Shield = FMath::Min(MaxShield, Shield + DeltaSeconds * 25.f);
    if (bBot) UpdateBot(DeltaSeconds);
    FireTimer -= DeltaSeconds;
    if (!bFiring) ConsecutiveFire = 0.f;
    if (bFiring && Ammo == 0 && ReloadRemaining <= 0.f) ServerReloadWeapon_Implementation();
    if (bFiring && FireTimer <= 0.f && ReloadRemaining <= 0.f)
    {
        FireWeapon();
        ConsecutiveFire += GetWeaponDefinition().Interval;
        FireTimer = GetWeaponDefinition().Interval;
        if (GetWeaponDefinition().Family == 3 || GetWeaponDefinition().Family == 29)
            FireTimer /= 1.f + FMath::Min(ConsecutiveFire, 3.f) * .25f;
    }
}
void AIDRobot::MoveForward(float Value) { if (CanAct()) AddMovementInput(FRotator(0.f, GetControlRotation().Yaw, 0.f).Vector(), Value); }
void AIDRobot::MoveRight(float Value) { if (CanAct()) AddMovementInput(FRotationMatrix(FRotator(0.f, GetControlRotation().Yaw, 0.f)).GetUnitAxis(EAxis::Y), Value); }
void AIDRobot::LookYaw(float Value) { AddControllerYawInput(Value); }
void AIDRobot::LookPitch(float Value) { AddControllerPitchInput(Value); }
void AIDRobot::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("MoveForward"), this, &AIDRobot::MoveForward);
    Input->BindAxis(TEXT("MoveRight"), this, &AIDRobot::MoveRight);
    Input->BindAxis(TEXT("Turn"), this, &AIDRobot::LookYaw);
    Input->BindAxis(TEXT("LookUp"), this, &AIDRobot::LookPitch);
    Input->BindAction(TEXT("Fire"), IE_Pressed, this, &AIDRobot::StartFire);
    Input->BindAction(TEXT("Fire"), IE_Released, this, &AIDRobot::StopFire);
    Input->BindAction(TEXT("Ability"), IE_Pressed, this, &AIDRobot::ActivateAbility);
    Input->BindAction(TEXT("CycleWeapon"), IE_Pressed, this, &AIDRobot::CycleWeapon);
    Input->BindAction(TEXT("Reload"), IE_Pressed, this, &AIDRobot::ReloadWeapon);
    Input->BindAction(TEXT("Module"), IE_Pressed, this, &AIDRobot::ActivateModule);
    Input->BindAction(TEXT("Orbital"), IE_Pressed, this, &AIDRobot::ActivateOrbital);
    Input->BindKey(EKeys::T, IE_Pressed, Targeting.Get(), &UIDTargetingComponent::CycleTarget);
}
void AIDRobot::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AIDRobot, EMPRemaining); DOREPLIFETIME(AIDRobot, SlowRemaining); DOREPLIFETIME(AIDRobot, RootRemaining);
    DOREPLIFETIME(AIDRobot, WeaponIndex); DOREPLIFETIME(AIDRobot, Ammo); DOREPLIFETIME(AIDRobot, ReloadRemaining);
    DOREPLIFETIME(AIDRobot, ModuleCooldown); DOREPLIFETIME(AIDRobot, SuppressionRemaining);
    DOREPLIFETIME(AIDRobot, TeamId); DOREPLIFETIME(AIDRobot, Health); DOREPLIFETIME(AIDRobot, MaxHealth);
    DOREPLIFETIME(AIDRobot, Shield); DOREPLIFETIME(AIDRobot, MaxShield); DOREPLIFETIME(AIDRobot, bTitan);
    DOREPLIFETIME(AIDRobot, AbilityCooldown); DOREPLIFETIME(AIDRobot, OrbitalCharge); DOREPLIFETIME(AIDRobot, LoadoutIndex); DOREPLIFETIME(AIDRobot, TitanCharge);
}
