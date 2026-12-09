#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDRobot.h"
#include "IDTargetingComponent.h"
#include "IDCombatVisual.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/DamageType.h"
#include "Engine/DamageEvents.h"
#include "TimerManager.h"
#include "GameFramework/GameUserSettings.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDCombatPresentationTest, "IronDawn.Demo.CombatPresentation", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDCombatPresentationTest::RunTest(const FString& Parameters)
{
    // Full presentation geometry is intentionally reduced at low quality.
    UGameUserSettings* Settings = GEngine->GetGameUserSettings();
    TGuardValue<Scalability::FQualityLevels> QualityGuard(Settings->ScalabilityQuality, Settings->ScalabilityQuality);
    Settings->SetOverallScalabilityLevel(3);
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    if (!TestNotNull(TEXT("Presentation test world"), World)) return false;
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    World->InitializeActorsForPlay(FURL()); World->BeginPlay();
    FActorSpawnParameters Spawn; Spawn.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AIDRobot* Shooter = World->SpawnActor<AIDRobot>(FVector(0,0,140), FRotator::ZeroRotator, Spawn);
    AIDRobot* Victim = World->SpawnActor<AIDRobot>(FVector(2000,0,140), FRotator::ZeroRotator, Spawn);
    Victim->TeamId = 1;
    auto CountVisuals = [&]() { int32 Count=0; for(TActorIterator<AIDCombatVisual> It(World);It;++It) ++Count; return Count; };
    TestNotNull(TEXT("Spawned robot includes targeting component"), Shooter->FindComponentByClass<UIDTargetingComponent>());
    const int32 InitialAmmo=Shooter->Ammo;
    Shooter->StartFire(); Shooter->Tick(.01f); Shooter->StopFire();
    TestEqual(TEXT("Actual firing consumes one round"), Shooter->Ammo, InitialAmmo-1);
    TestTrue(TEXT("Actual firing creates a shipping-visible muzzle effect"), CountVisuals()>0);
    // Presentation alone must never damage pawns or obstruct gameplay queries.
    const float Before=Victim->Health+Victim->Shield;
    AIDCombatVisual* Impact=AIDCombatVisual::SpawnImpact(World,30,Victim->GetActorLocation(),FVector::UpVector,300.f,false);
    if(TestNotNull(TEXT("Standalone impact spawns"),Impact))
    {
        TestFalse(TEXT("Cosmetic is local"),Impact->GetIsReplicated());
        TestFalse(TEXT("Cosmetic actor has no collision"),Impact->GetActorEnableCollision());
        TArray<UStaticMeshComponent*> Pieces; Impact->GetComponents(Pieces);
        TestTrue(TEXT("Impact has bounded visible geometry"),Pieces.Num()>0 && Pieces.Num()<=12);
        for(UStaticMeshComponent* Piece:Pieces)
        {
            TestEqual(TEXT("Cosmetic never blocks shot or movement"),Piece->GetCollisionEnabled(),ECollisionEnabled::NoCollision);
            TestFalse(TEXT("Cosmetic never changes navigation"),Piece->CanEverAffectNavigation());
        }
        Impact->Tick(.1f);
        TestEqual(TEXT("Visual explosion alone causes no damage"),Victim->Health+Victim->Shield,Before);
        TestTrue(TEXT("Visual expires promptly"),Impact->GetLifeSpan()>0.f && Impact->GetLifeSpan()<=1.5f);
    }
    const int32 BeforeDeath=CountVisuals();
    FDamageEvent Damage;
    Victim->TakeDamage(100000.f,Damage,nullptr,Shooter);
    TestEqual(TEXT("Lethal damage presents exactly one death effect"),CountVisuals(),BeforeDeath+1);
    Victim->TakeDamage(100000.f,Damage,nullptr,Shooter);
    TestEqual(TEXT("Repeated damage cannot duplicate death effect"),CountVisuals(),BeforeDeath+1);
    for(int32 I=0;I<100;++I) AIDCombatVisual::SpawnImpact(World,30,FVector(5000,0,100),FVector::UpVector,300.f,false);
    TestTrue(TEXT("Effect storm is capped per world"),CountVisuals()<=80);
    TestNull(TEXT("Invalid weapon effect rejected"),AIDCombatVisual::SpawnShot(World,-1,FVector::ZeroVector,FVector(100,0,0),false));
    for(TActorIterator<AIDCombatVisual> It(World);It;++It) It->Destroy();
    AIDCombatVisual* Beam=AIDCombatVisual::SpawnShot(World,31,FVector::ZeroVector,FVector(2000,0,0),false);
    AIDCombatVisual* Rocket=AIDCombatVisual::SpawnShot(World,44,FVector::ZeroVector,FVector(2000,0,0),false);
    if(Beam && Rocket)
    {
        TArray<UStaticMeshComponent*> BeamPieces,RocketPieces; Beam->GetComponents(BeamPieces); Rocket->GetComponents(RocketPieces);
        TestTrue(TEXT("Beam and physical-rocket muzzle have distinct geometry"),BeamPieces.Num()>RocketPieces.Num());
    }
    else AddError(TEXT("Effects can spawn again after previous visuals are destroyed"));
    AIDCombatVisual* Shield=AIDCombatVisual::SpawnImpact(World,30,FVector::ZeroVector,FVector::UpVector,0.f,true);
    AIDCombatVisual* ShieldBlast=AIDCombatVisual::SpawnImpact(World,30,FVector::ZeroVector,FVector::UpVector,300.f,true);
    if(TestNotNull(TEXT("Direct shield impact spawns"),Shield) && TestNotNull(TEXT("Splash shield impact spawns"),ShieldBlast))
    {
        TArray<UStaticMeshComponent*> ShieldPieces,BlastPieces; Shield->GetComponents(ShieldPieces); ShieldBlast->GetComponents(BlastPieces);
        TestTrue(TEXT("Splash preserves explosion geometry alongside shield ripple"),BlastPieces.Num()>ShieldPieces.Num() && BlastPieces.Num()<=12);
        TestTrue(TEXT("Shield blast lives longer than direct shield ripple"),ShieldBlast->GetLifeSpan()>Shield->GetLifeSpan());
    }
    {
        TGuardValue<uint64> FrameGuard(GFrameCounter,GFrameCounter);
        ++GFrameCounter; World->GetTimerManager().Tick(0.f);
        ++GFrameCounter; World->GetTimerManager().Tick(2.f);
        TestEqual(TEXT("Cosmetic actors expire automatically"),CountVisuals(),0);
    }
    World->DestroyWorld(false); GEngine->DestroyWorldContext(World);
    return true;
}
#endif
