#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/WorldSettings.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "CoreGlobals.h"
#include "IDGameMode.h"
#include "IDGameState.h"
#include "IDRobot.h"
#include "IDBotController.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/CapsuleComponent.h"

namespace
{
    // No GameInstance::Init: intentionally do not initialize persistence subsystems
    // or local players. The real game mode, actors and world timers still run.
    struct FIDTransientMatch
    {
        UWorld* World = nullptr;
        FIDTransientMatch()
        {
            World = UWorld::CreateWorld(EWorldType::Game, false);
            if (!World) return;
            FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
            Context.SetCurrentWorld(World);
            UGameInstance* Instance = NewObject<UGameInstance>(GEngine);
            Context.OwningGameInstance = Instance;
            World->SetGameInstance(Instance);
            World->GetWorldSettings()->DefaultGameMode = AIDGameMode::StaticClass();
            const FURL URL;
            World->SetGameMode(URL);
            World->InitializeActorsForPlay(URL);
            World->BeginPlay();
        }
        ~FIDTransientMatch()
        {
            if (World)
            {
                World->DestroyWorld(false);
                GEngine->DestroyWorldContext(World);
            }
        }
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDServerMatchIntegrationTest, "IronDawn.Integration.ServerMatch", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDServerMatchIntegrationTest::RunTest(const FString& Parameters)
{
    FIDTransientMatch Match;
    UWorld* World = Match.World;
    if (!TestNotNull(TEXT("Transient world created"), World)) return false;
    if (!TestNotNull(TEXT("Actual authoritative game mode"), World->GetAuthGameMode<AIDGameMode>())) return false;
    AIDGameState* State = World->GetGameState<AIDGameState>();
    if (!TestNotNull(TEXT("Actual game state"), State)) return false;

    // TimerManager ticks once per GFrameCounter and activates pending timers at
    // the end of its first tick. Restore the engine counter before returning.
    TGuardValue<uint64> FrameGuard(GFrameCounter, GFrameCounter);
    auto AdvanceTimers = [World](float Seconds)
    {
        ++GFrameCounter;
        World->GetTimerManager().Tick(Seconds);
    };
    AdvanceTimers(0.f);
    AdvanceTimers(1.1f);
    int32 Counts[2] = {0, 0};
    AIDRobot* Blue = nullptr;
    AIDRobot* OtherBlue = nullptr;
    AIDRobot* Red = nullptr;
    for (TActorIterator<AIDBotController> It(World); It; ++It)
    {
        AIDRobot* Robot = Cast<AIDRobot>(It->GetPawn());
        if (!TestNotNull(TEXT("Spawned bot possesses robot"), Robot)) continue;
        AIDPlayerState* Player = It->GetPlayerState<AIDPlayerState>();
        if (!TestNotNull(TEXT("Bot owns real player state"), Player)) continue;
        TestEqual(TEXT("Pawn matches controller team"), Robot->TeamId, Player->TeamId);
        if (!TestTrue(TEXT("Team is valid"), Robot->TeamId == 0 || Robot->TeamId == 1)) continue;
        ++Counts[Robot->TeamId];
        if (Robot->TeamId == 0) { if (!Blue) Blue = Robot; else OtherBlue = Robot; }
        else Red = Robot;
    }
    TestEqual(TEXT("Six blue bots"), Counts[0], 6);
    TestEqual(TEXT("Six red bots"), Counts[1], 6);
    if (!Blue || !OtherBlue || !Red) return false;

    FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(IronDawnIntegrationWeaponTrace), false);
    for (TActorIterator<AIDRobot> It(World); It; ++It)
        if (*It != Blue) TraceParams.AddIgnoredActor(*It);
    FHitResult WeaponHit;
    const FVector TargetCenter = Blue->GetActorLocation();
    const bool bWeaponHit = World->LineTraceSingleByChannel(WeaponHit,
        TargetCenter - FVector(500.f, 0.f, 0.f), TargetCenter + FVector(500.f, 0.f, 0.f),
        ECC_Visibility, TraceParams);
    TestTrue(TEXT("Real weapon visibility trace hits robot"), bWeaponHit);
    TestEqual(TEXT("Weapon trace identifies damageable pawn"), WeaponHit.GetActor(), static_cast<AActor*>(Blue));

    FDamageEvent DamageEvent;
    const float Before = Blue->Health + Blue->Shield;
    TestEqual(TEXT("Friendly damage rejected"), Blue->TakeDamage(100.f, DamageEvent, OtherBlue->GetController(), OtherBlue), 0.f);
    TestEqual(TEXT("Friendly fire preserves shields and armor"), Blue->Health + Blue->Shield, Before);
    TestEqual(TEXT("Enemy damage applied"), Blue->TakeDamage(100.f, DamageEvent, Red->GetController(), Red), 100.f);
    TestEqual(TEXT("Enemy reduces total durability"), Blue->Health + Blue->Shield, Before - 100.f);

    AController* VictimController = Blue->GetController();
    AIDPlayerState* VictimState = VictimController->GetPlayerState<AIDPlayerState>();
    AIDPlayerState* KillerState = Red->GetController()->GetPlayerState<AIDPlayerState>();
    const int32 TicketsBefore = State->BlueTickets;
    Blue->TakeDamage(100000.f, DamageEvent, Red->GetController(), Red);
    TestFalse(TEXT("Lethal damage kills"), Blue->IsAlive());
    TestNull(TEXT("Dead bot unpossessed"), VictimController->GetPawn());
    TestEqual(TEXT("One death recorded"), VictimState->Deaths, 1);
    TestEqual(TEXT("One kill recorded"), KillerState->Kills, 1);
    TestEqual(TEXT("Death preserves tickets in timed hold mode"), State->BlueTickets, TicketsBefore);
    Blue->TakeDamage(100000.f, DamageEvent, Red->GetController(), Red);
    TestEqual(TEXT("Repeated corpse damage records no duplicate kill"), KillerState->Kills, 1);
    TestEqual(TEXT("Repeated corpse damage preserves tickets"), State->BlueTickets, TicketsBefore);
    AdvanceTimers(5.1f);
    AIDRobot* Respawned = Cast<AIDRobot>(VictimController->GetPawn());
    if (TestNotNull(TEXT("Timer respawns actual robot"), Respawned))
    {
        TestTrue(TEXT("Respawn is alive"), Respawned->IsAlive());
        TestEqual(TEXT("Respawn preserves team"), Respawned->TeamId, 0);
        TestTrue(TEXT("Respawn uses new pawn"), Respawned != Blue);
    }
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDImportedRobotAppearanceTest, "IronDawn.Integration.ImportedRobotAppearance", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDImportedRobotAppearanceTest::RunTest(const FString& Parameters)
{
    FIDTransientMatch Match;
    AIDRobot* Robot = Match.World->SpawnActor<AIDRobot>(FVector(0.f, 0.f, 500.f), FRotator::ZeroRotator);
    if (!TestNotNull(TEXT("Robot spawned"), Robot)) return false;
    auto CheckAppearance = [this, Robot](const TCHAR* ExpectedName, float Height)
    {
        int32 VisibleModels = 0;
        TArray<UMeshComponent*> Components;
        Robot->GetComponents(Components);
        for (UMeshComponent* Component : Components)
        {
            if (Component->bHiddenInGame) continue;
            UObject* Asset = nullptr;
            if (UStaticMeshComponent* Static = Cast<UStaticMeshComponent>(Component)) Asset = Static->GetStaticMesh();
            if (USkeletalMeshComponent* Skeletal = Cast<USkeletalMeshComponent>(Component)) Asset = Skeletal->GetSkeletalMeshAsset();
            if (UPoseableMeshComponent* Walking = Cast<UPoseableMeshComponent>(Component)) Asset = Walking->GetSkinnedAsset();
            if (!Asset) continue;
            // The original arsenal is a separate visible attachment on imported robots.
            if (Component->ComponentHasTag(TEXT("WeaponHardpoint")))
            {
                TestTrue(TEXT("Mounted weapon uses original arsenal asset"), Asset->GetPathName().StartsWith(TEXT("/Game/Weapons/Original/")));
                TestEqual(TEXT("Mounted weapon has no gameplay collision"), Component->GetCollisionEnabled(), ECollisionEnabled::NoCollision);
                continue;
            }
            ++VisibleModels;
            TestTrue(TEXT("Visible mesh uses expected downloaded model"), Asset->GetName().Contains(ExpectedName));
            const FBox Bounds = Component->CalcBounds(Component->GetComponentTransform()).GetBox();
            TestTrue(TEXT("Model has the intended height"), FMath::IsNearlyEqual(Bounds.GetSize().Z, Height, 2.f));
            TestTrue(TEXT("Model feet align with capsule floor"), FMath::IsNearlyEqual(Bounds.Min.Z - Robot->GetActorLocation().Z, -Robot->GetCapsuleComponent()->GetScaledCapsuleHalfHeight(), 2.f));
            TestTrue(TEXT("Imported texture material retained"), Component->GetMaterial(0) && Component->GetMaterial(0)->GetPathName().StartsWith(TEXT("/Game/Models/")));
            TestEqual(TEXT("Visual mesh does not replace capsule collision"), Component->GetCollisionEnabled(), ECollisionEnabled::NoCollision);
        }
        TestEqual(TEXT("One imported model visible, no placeholder blocks"), VisibleModels, 1);
    };
    Robot->ConfigureLoadout(0);
    CheckAppearance(TEXT("scorpion"), 260.f);
    Robot->ConfigureLoadout(1);
    CheckAppearance(TEXT("ronin"), 260.f);
    Robot->ConfigureLoadout(2);
    CheckAppearance(TEXT("fenrir"), 260.f);
    Robot->TitanCharge = 100.f;
    Robot->ActivateTitan();
    TestFalse(TEXT("Legacy Titan activation cannot transform living robot"), Robot->bTitan);
    TestTrue(TEXT("Authority initializes separate unpossessed Titan"),Robot->InitializeTitan());
    CheckAppearance(TEXT("titans_kid"), 330.f);
    Robot->Destroy();
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDDesertWallCollisionTest, "IronDawn.Integration.DesertWallCollision", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDDesertWallCollisionTest::RunTest(const FString& Parameters)
{
    FIDTransientMatch Match;
    UWorld* World = Match.World;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(DesertWallCollision), false);
    for (TActorIterator<AIDRobot> It(World); It; ++It) Query.AddIgnoredActor(*It);
    auto CheckBuilding = [&](FVector Center, FVector HalfSize)
    {
        for (int32 Axis = 0; Axis < 2; ++Axis) for (int32 Side : {-1, 1})
        {
            FVector Start = Center + FVector(0, 0, 150);
            Start[Axis] += Side * (HalfSize[Axis] + 200.f);
            const FVector End = Center + FVector(0, 0, 150);
            FHitResult Hit;
            TestTrue(*FString::Printf(TEXT("Building %s axis %d side %d blocks robot capsule"), *Center.ToString(), Axis, Side),
                World->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Pawn,
                    FCollisionShape::MakeCapsule(85.f, 140.f), Query));
        }
    };
    for (int32 Side : {-1, 1})
    {
        CheckBuilding(FVector(Side*1150, Side*1180, 0), FVector(325, 450, 520));
        CheckBuilding(FVector(Side*3050, -Side*900, 0), FVector(250, 300, 390));
        for (int32 Lane : {-1, 1})
        {
            CheckBuilding(FVector(Side*3300, Lane*3220, 0), FVector(350, 275, 650));
            CheckBuilding(FVector(Side*4500, Lane*3270, 0), FVector(375, 250, 390));
        }
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDTimedDesertTest, "IronDawn.Integration.TimedDesert", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDTimedDesertTest::RunTest(const FString& Parameters)
{
    FIDTransientMatch Match;
    UWorld* World=Match.World;
    AIDGameState* State=World->GetGameState<AIDGameState>();
    if(!TestNotNull(TEXT("Timed match state"),State)) return false;
    TGuardValue<uint64> FrameGuard(GFrameCounter,GFrameCounter);
    auto Tick=[World](){ ++GFrameCounter; World->GetTimerManager().Tick(1.001f); };
    ++GFrameCounter; World->GetTimerManager().Tick(0.f);
    Tick(); // Fill both teams.
    AIDRobot* Blue=nullptr; AIDRobot* Red=nullptr;
    for(TActorIterator<AIDRobot> It(World);It;++It){
        It->SetActorLocation(FVector(It->TeamId==0?-4700.f:4700.f,0,200),false,nullptr,ETeleportType::TeleportPhysics);
        if(It->TeamId==0) Blue=*It; else Red=*It;
    }
    if(!TestNotNull(TEXT("Blue robot"),Blue) || !TestNotNull(TEXT("Red robot"),Red)) return false;
    // Map keeps the whole capture disc clear at normal pawn height.
    FCollisionQueryParams Params(SCENE_QUERY_STAT(DesertCaptureClearance),false);
    for(TActorIterator<AIDRobot> It(World);It;++It) Params.AddIgnoredActor(*It);
    for(int32 B=0;B<5;++B) for(int32 Angle=0;Angle<8;++Angle){
        const float R=Angle*PI/4.f;
        const FVector P=AIDGameMode::BeaconLocation(B)+FVector(FMath::Cos(R)*520.f,FMath::Sin(R)*520.f,120.f);
        TestFalse(*FString::Printf(TEXT("Beacon %d angle %d clear for robot capsule"),B,Angle),World->OverlapBlockingTestByChannel(P,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeCapsule(85.f,140.f),Params));
    }
    Blue->SetActorLocation(AIDGameMode::BeaconLocation(2)+FVector(0,0,120),false,nullptr,ETeleportType::TeleportPhysics);
    for(int32 I=0;I<4;++I) Tick();
    TestEqual(TEXT("Not owned before five seconds"),State->BeaconOwners[2],-1);
    TestEqual(TEXT("Neutral beacon earns no points"),State->BlueHoldSeconds,0);
    Tick();
    TestEqual(TEXT("Captured at five seconds"),State->BeaconOwners[2],0);
    TestEqual(TEXT("Held beacon begins scoring"),State->BlueHoldSeconds,1);
    Red->SetActorLocation(AIDGameMode::BeaconLocation(2)+FVector(250,0,120),false,nullptr,ETeleportType::TeleportPhysics);
    Tick();
    TestTrue(TEXT("Enemy presence contests beacon"),State->BeaconContested[2]);
    TestEqual(TEXT("Contest preserves capture"),State->BeaconProgress[2],-1.f);
    TestEqual(TEXT("Contest pauses points"),State->BlueHoldSeconds,1);
    Blue->SetActorLocation(FVector(-4700,0,200),false,nullptr,ETeleportType::TeleportPhysics);
    for(int32 I=0;I<5;++I) Tick();
    TestEqual(TEXT("Enemy neutralizes in five seconds"),State->BeaconOwners[2],-1);
    for(int32 I=0;I<5;++I) Tick();
    TestEqual(TEXT("Enemy captures after another five seconds"),State->BeaconOwners[2],1);
    const int32 BlueScore=State->BlueHoldSeconds;
    AController* Killer=Blue->GetController();
    Red->TakeDamage(100000.f,FDamageEvent(),Killer,Blue);
    TestEqual(TEXT("Kills do not affect hold score"),State->BlueHoldSeconds,BlueScore);
    // Remove combatants from all objectives; existing ownership persists.
    State->BlueHoldSeconds=0; State->RedHoldSeconds=0;
    State->BeaconOwners.Init(-1,5); State->BeaconProgress.Init(0.f,5);
    State->BeaconOwners[0]=0; State->BeaconProgress[0]=-1.f;
    State->RemainingSeconds=600;
    for(int32 I=0;I<599;++I) Tick();
    TestFalse(TEXT("No early victory at 599 seconds"),State->bMatchEnded);
    TestEqual(TEXT("One second left"),State->RemainingSeconds,1);
    Tick();
    TestTrue(TEXT("Ends at ten minutes"),State->bMatchEnded);
    TestEqual(TEXT("600 hold-seconds awarded"),State->BlueHoldSeconds,600);
    TestEqual(TEXT("Higher hold time wins"),State->WinningTeam,0);
    Tick();
    TestEqual(TEXT("No scoring after result"),State->BlueHoldSeconds,600);
    TestEqual(TEXT("Clock stays zero"),State->RemainingSeconds,0);
    return true;
}
#endif
