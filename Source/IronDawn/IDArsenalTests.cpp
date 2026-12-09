#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDRobot.h"
#include "Engine/DamageEvents.h"
#include "IDWeaponProjectile.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Engine/StaticMeshActor.h"
#include "UObject/ConstructorHelpers.h"
#include "IDWeaponCatalog.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/DamageEvents.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDArsenalCombatTest, "IronDawn.Arsenal.Combat", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDArsenalCombatTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    if (!TestNotNull(TEXT("World"), World)) return false;
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    World->InitializeActorsForPlay(FURL());
    World->BeginPlay();
    FActorSpawnParameters Spawn; Spawn.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AIDRobot* Shooter = World->SpawnActor<AIDRobot>(FVector(0,0,140), FRotator::ZeroRotator, Spawn);
    AIDRobot* Enemy = World->SpawnActor<AIDRobot>(FVector(1000,0,140), FRotator::ZeroRotator, Spawn);
    AIDRobot* Ally = World->SpawnActor<AIDRobot>(FVector(1050,0,140), FRotator::ZeroRotator, Spawn);
    Enemy->TeamId = 1;
    Shooter->EquipWeapon(31);
    TestEqual(TEXT("Compatible medium weapon equips"), Shooter->WeaponIndex, 31);
    Shooter->EquipWeapon(120);
    TestEqual(TEXT("Normal robot rejects Alpha"), Shooter->WeaponIndex, 31);
    Shooter->EquipWeapon(-1);
    TestEqual(TEXT("Invalid ID rejected"), Shooter->WeaponIndex, 31);
    Shooter->Tick(10.f);
    FIDWeaponDefinition Gun = IDWeaponCatalog::Get(30);
    Gun.Damage = 100.f; Gun.Pellets = 1; Gun.SplashRadius = 0.f; Gun.Effect = EIDWeaponEffect::None;
    const float Shield = Enemy->Shield;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    TestEqual(TEXT("Direct hit removes shield"), Enemy->Shield, Shield - 100.f);
    const float Friendly = Ally->Health + Ally->Shield;
    Shooter->ResolveWeaponImpact(Gun, Ally, Ally->GetActorLocation());
    TestEqual(TEXT("Friendly fire blocked"), Ally->Health + Ally->Shield, Friendly);
    Gun.Effect = EIDWeaponEffect::ShieldBreak;
    const float Armor = Enemy->Health, Barrier = Enemy->Shield;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    TestEqual(TEXT("Shieldbreaker reaches hull"), Enemy->Health, Armor - 100.f);
    TestEqual(TEXT("Shieldbreaker preserves barrier"), Enemy->Shield, Barrier);
    Gun.Effect = EIDWeaponEffect::EMP; Gun.EffectDuration = 3.f;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    const float OldAbility = Enemy->AbilityCooldown;
    Enemy->ActivateAbility();
    TestEqual(TEXT("EMP prevents ability"), Enemy->AbilityCooldown, OldAbility);
    Gun.Effect = EIDWeaponEffect::Freeze;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    TestTrue(TEXT("Cryo slows movement"), Enemy->GetCharacterMovement()->MaxWalkSpeed < AIDRobot::GetStats(0).Speed);
    Gun.Effect = EIDWeaponEffect::Corrosion;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    const float BeforeDOT = Enemy->Health + Enemy->Shield;
    Enemy->Tick(1.f);
    TestTrue(TEXT("Corrosion ticks after impact"), Enemy->Health + Enemy->Shield < BeforeDOT);
    Gun.Effect = EIDWeaponEffect::None; Gun.SplashRadius = 250.f;
    const float BeforeSplash = Enemy->Health + Enemy->Shield;
    Shooter->ResolveWeaponImpact(Gun, nullptr, Enemy->GetActorLocation() + FVector(0,80,0));
    TestTrue(TEXT("Explosion hits nearby enemy"), Enemy->Health + Enemy->Shield < BeforeSplash);
    TestEqual(TEXT("Explosion spares teammate"), Ally->Health + Ally->Shield, Friendly);
    for (int32 Id = 0; Id < 300; ++Id)
    {
        if (IDWeaponCatalog::Get(Id).Mount != EIDWeaponMount::Medium) continue;
        Shooter->Tick(20.f);
        Shooter->EquipWeapon(Id);
        TestEqual(TEXT("Every normal weapon selectable"), Shooter->WeaponIndex, Id);
        TestNotNull(TEXT("Equipped asset has mesh"), Shooter->GetWeaponMesh());
        if (Shooter->GetWeaponMesh()) TestEqual(TEXT("Correct authored mesh loaded"), Shooter->GetWeaponMesh()->GetPathName(), IDWeaponCatalog::Get(Id).MeshPath);
    }
    TArray<UStaticMeshComponent*> Components;
    Shooter->GetComponents(Components);
    for (UStaticMeshComponent* Component : Components)
        if (Component->GetName() == TEXT("Cannon")) TestFalse(TEXT("Arsenal weapon visible on imported robot"), Component->bHiddenInGame);
    Enemy->Health = Enemy->MaxHealth = 10000.f;
    Enemy->Shield = Enemy->MaxShield = 10000.f;
    Enemy->SetActorLocation(FVector(2000,0,140));
    Ally->SetActorLocation(FVector(2000,1000,140));
    auto SpawnRound = [&](FIDWeaponDefinition Definition, FVector Destination, AIDRobot* Target)
    {
        FActorSpawnParameters Params; Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AIDWeaponProjectile* Round = World->SpawnActor<AIDWeaponProjectile>(FVector(300,0,140), FRotator::ZeroRotator, Params);
        Round->Initialize(Shooter, Definition, Destination, Target);
        return Round;
    };
    Gun = IDWeaponCatalog::Get(30); Gun.Damage = 100.f; Gun.SplashRadius = 0.f;
    AIDWeaponProjectile* Round = SpawnRound(Gun, Enemy->GetActorLocation(), nullptr);
    const float BeforeProjectile = Enemy->Health + Enemy->Shield;
    for (int32 Step=0;Step<60 && !Round->IsActorBeingDestroyed();++Step) Round->Tick(1.f/60.f);
    TestTrue(TEXT("Swept projectile damages target"), Enemy->Health + Enemy->Shield < BeforeProjectile);
    TestTrue(TEXT("Impact destroys projectile"), Round->IsActorBeingDestroyed());
    Gun = IDWeaponCatalog::Get(45);
    Round = SpawnRound(Gun, FVector(2500,0,140), Enemy);
    Enemy->SetActorLocation(FVector(2000,500,140));
    Round->Tick(.05f);
    TestTrue(TEXT("Guided round steers toward moving target"), Round->GetVelocity().Y > 0.f);
    Round->Destroy();
    Gun = IDWeaponCatalog::Get(46);
    Round = SpawnRound(Gun, FVector(3000,0,140), nullptr);
    TestTrue(TEXT("Artillery starts on an upward trajectory"), Round->GetVelocity().Z > 0.f);
    const float VerticalSpeed = Round->GetVelocity().Z;
    Round->Tick(.1f);
    TestTrue(TEXT("Artillery follows gravity"), Round->GetVelocity().Z < VerticalSpeed);
    Round->Destroy();
    Enemy->SetActorLocation(FVector(2000,0,140));
    Gun = IDWeaponCatalog::Get(30); Gun.Damage = 100.f; Gun.SplashRadius = 500.f;
    AStaticMeshActor* Wall = World->SpawnActor<AStaticMeshActor>(FVector(1900,0,140), FRotator::ZeroRotator, Spawn);
    Wall->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable);
    Wall->GetStaticMeshComponent()->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube")));
    Wall->SetActorScale3D(FVector(.02f,5.f,5.f));
    Wall->GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Wall->GetStaticMeshComponent()->SetCollisionResponseToAllChannels(ECR_Block);
    const float ProtectedHealth = Enemy->Health + Enemy->Shield;
    Shooter->ResolveWeaponImpact(Gun, nullptr, FVector(1898,0,140));
    TestEqual(TEXT("Thin wall blocks blast damage"), Enemy->Health + Enemy->Shield, ProtectedHealth);
    Wall->Destroy();
    Enemy->Tick(4.f); // Expire initial effects before checking new channels.
    Gun.Effect = EIDWeaponEffect::Root; Gun.EffectDuration = .5f; Gun.SplashRadius = 0.f;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    TestEqual(TEXT("Root stops movement"), Enemy->GetCharacterMovement()->MaxWalkSpeed, 0.f);
    Enemy->Tick(.6f);
    TestTrue(TEXT("Root expiry restores movement"), Enemy->GetCharacterMovement()->MaxWalkSpeed > 0.f);
    Enemy->ClearNegativeEffects(); Enemy->Tick(3.1f);
    Gun.Effect = EIDWeaponEffect::EMP;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    Enemy->Tick(.6f); Enemy->ActivateAbility();
    TestTrue(TEXT("EMP expiry reopens ability"), Enemy->AbilityCooldown > 0.f);
    Enemy->Shield = 10000.f; Enemy->Health = 10000.f;
    Gun.Effect = EIDWeaponEffect::Burn; Gun.EffectDuration = 2.f;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    const float ShieldBeforeBurn = Enemy->Shield;
    Enemy->Tick(1.f);
    TestTrue(TEXT("Burn refreshes one channel per attacker"), FMath::IsNearlyEqual(Enemy->Shield, ShieldBeforeBurn-18.f,.01f));
    TestEqual(TEXT("Burn respects remaining shield"), Enemy->Health, 10000.f);
    Shooter->RepairableHealth = Shooter->MaxHealth;
    Shooter->Health = Shooter->MaxHealth - 10.f;
    Gun.Effect = EIDWeaponEffect::Drain;
    Shooter->ResolveWeaponImpact(Gun, Enemy, Enemy->GetActorLocation());
    TestEqual(TEXT("Siphon healing caps at max hull"), Shooter->Health, Shooter->MaxHealth);
    Shooter->TitanCharge = 100.f; Shooter->ActivateTitan();
    TestFalse(TEXT("Legacy Titan cannot transform living robot"), Shooter->bTitan);
    TestTrue(TEXT("Match initializes dedicated Titan pawn"), Shooter->InitializeTitan());
    Shooter->EquipWeapon(30);
    TestTrue(TEXT("Titan rejects normal mount"), IDWeaponCatalog::CanEquip(Shooter->WeaponIndex, true));
    for (int32 Id=0;Id<300;++Id)
    {
        if (IDWeaponCatalog::Get(Id).Mount != EIDWeaponMount::Beta) continue;
        Shooter->Tick(20.f); Shooter->EquipWeapon(Id);
        TestEqual(TEXT("Every Titan weapon equips"), Shooter->WeaponIndex, Id);
        if (Shooter->GetWeaponMesh()) TestEqual(TEXT("Titan authored mesh loaded"), Shooter->GetWeaponMesh()->GetPathName(), IDWeaponCatalog::Get(Id).MeshPath);
    }
    AIDRobot* Runtime = World->SpawnActor<AIDRobot>(FVector(-3000,0,140), FRotator::ZeroRotator, Spawn);
    TestTrue(TEXT("Heterogeneous magazine build"), Runtime->ApplyCombatLoadout(0, {30, 31}));
    const float InitialHull = Runtime->Health;
    TestFalse(TEXT("Invalid build atomic rejection"), Runtime->ApplyCombatLoadout(0, {30, 0}));
    TestEqual(TEXT("Rejected loadout preserves hull"), Runtime->Health, InitialHull);
    Runtime->WeaponSlots[0].Ammo = 0; Runtime->WeaponSlots[0].ReloadRemaining = 2.f;
    const int32 SecondAmmo = Runtime->WeaponSlots[1].Ammo;
    Runtime->StartFire(); Runtime->Tick(.1f); Runtime->StopFire();
    TestEqual(TEXT("Reloading first gun stays empty"), Runtime->WeaponSlots[0].Ammo, 0);
    TestEqual(TEXT("Second hardpoint fires independently"), Runtime->WeaponSlots[1].Ammo, SecondAmmo - 1);
    TestTrue(TEXT("First reload advances independently"), FMath::IsNearlyEqual(Runtime->WeaponSlots[0].ReloadRemaining, 1.9f));
    Runtime->Tick(2.f);
    TestEqual(TEXT("First magazine refills"), Runtime->WeaponSlots[0].Ammo, IDWeaponCatalog::Get(30).Magazine);
    FIDLoadoutSnapshot Build; Build.Archetype = 0; Build.WeaponIds = {30,31}; Build.WeaponDamageScales = {1.f,1.2f};
    Build.HealthScale = 1.2f; Build.DroneRepairPerSecond = .01f; Build.ActiveModule = 0; Build.RepairFraction = .1f;
    TestTrue(TEXT("Trusted support snapshot applies"), Runtime->ApplySupportBuild(Build));
    TestFalse(TEXT("Cannot stack snapshot bonuses"), Runtime->ApplySupportBuild(Build));
    TestEqual(TEXT("Upgrade changes health"), Runtime->MaxHealth, 1200.f);
    FDamageEvent DamageEvent;
    Runtime->TakeDamage(500.f, DamageEvent, nullptr, nullptr);
    const float DamagedHull = Runtime->Health;
    TestTrue(TEXT("Grey damage lowers green ceiling"), Runtime->RepairableHealth < Runtime->MaxHealth);
    Runtime->Repair(9999.f);
    TestEqual(TEXT("Normal repair capped by grey ceiling"), Runtime->Health, Runtime->RepairableHealth);
    Runtime->Repair(9999.f, 9999.f);
    TestEqual(TEXT("Explicit grey repair restores full hull"), Runtime->Health, Runtime->MaxHealth);
    TestTrue(TEXT("Damage actually reached hull"), DamagedHull < Runtime->MaxHealth);
    Runtime->TeamId = 1; Runtime->Shield = 1000.f;
    Gun = IDWeaponCatalog::Get(30); Gun.Damage = 1.f; Gun.SplashRadius = 0.f;
    Gun.Effect = EIDWeaponEffect::Root; Gun.EffectBuildup = 50.f; Gun.EffectDuration = 1.f; Gun.EffectImmunity = 2.f;
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestTrue(TEXT("Subthreshold does not root"), Runtime->GetCharacterMovement()->MaxWalkSpeed > 0.f);
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestEqual(TEXT("Threshold roots"), Runtime->GetCharacterMovement()->MaxWalkSpeed, 0.f);
    Runtime->Tick(1.1f);
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestTrue(TEXT("Immunity prevents re-root"), Runtime->GetCharacterMovement()->MaxWalkSpeed > 0.f);
    Runtime->ClearNegativeEffects();
    TestEqual(TEXT("Cleanse clears buildup"), Runtime->CombatStatuses[static_cast<int32>(EIDWeaponEffect::Root)].Buildup, 0.f);
    Runtime->AbsorberRemaining = 1.f;
    const float AbsorbedHealth = Runtime->Health + Runtime->Shield;
    Gun.Effect = EIDWeaponEffect::None;
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestEqual(TEXT("Timed absorber prevents loss"), Runtime->Health + Runtime->Shield, AbsorbedHealth);
    Gun.Effect = EIDWeaponEffect::ShieldBreak;
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestTrue(TEXT("Shieldbreaker counters absorber"), Runtime->Health + Runtime->Shield < AbsorbedHealth);
    Runtime->AbsorberRemaining = 0.f; Runtime->ShieldKind = EIDCombatShield::Ancile;
    Runtime->Health = Runtime->MaxHealth = Runtime->RepairableHealth = 4000.f; Runtime->Shield = 1000.f;
    Gun.Effect = EIDWeaponEffect::None; Gun.Damage = 100.f; Gun.DamageKind = EIDCombatDamageKind::Energy;
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestEqual(TEXT("Ancile does not block energy"), Runtime->Health, 3900.f);
    TestEqual(TEXT("Ancile capacity preserved on energy"), Runtime->Shield, 1000.f);
    Gun.DamageKind = EIDCombatDamageKind::Explosive;
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestEqual(TEXT("Ancile blocks explosive"), Runtime->Shield, 900.f);
    Runtime->ShieldKind = EIDCombatShield::Physical; Runtime->SetActorRotation(FRotator::ZeroRotator);
    Gun.Effect = EIDWeaponEffect::ShieldBreak;
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestEqual(TEXT("Shieldbreaker does not bypass frontal physical shield"), Runtime->Shield, 800.f);
    Runtime->SetActorRotation(FRotator(0,180,0));
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestEqual(TEXT("Rear attack bypasses physical shield"), Runtime->Health, 3800.f);
    Runtime->DefensePoints = 100.f;
    Shooter->ResolveWeaponImpact(Gun, Runtime, Runtime->GetActorLocation());
    TestEqual(TEXT("Defense reduces hull damage"), Runtime->Health, 3750.f);
    World->DestroyWorld(false); GEngine->DestroyWorldContext(World);
    return true;
}
#endif
