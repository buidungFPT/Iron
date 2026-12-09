#if WITH_DEV_AUTOMATION_TESTS
#include "IDTargetingComponent.h"
#include "IDRobot.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDTargetSelectionTest, "IronDawn.Targeting.SelectionLifecycle", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDTargetSelectionTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    if (!TestNotNull(TEXT("Test world"), World)) return false;
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    World->InitializeActorsForPlay(FURL()); World->BeginPlay();
    auto SpawnRobot = [&](const TCHAR* Name, FVector Location, int32 Team)
    {
        FActorSpawnParameters Params; Params.Name = FName(Name);
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AIDRobot* Robot = World->SpawnActor<AIDRobot>(Location, FRotator::ZeroRotator, Params);
        Robot->TeamId = Team;
        return Robot;
    };
    AIDRobot* Owner = SpawnRobot(TEXT("TargetOwner"), FVector(0,0,200), 0);
    AIDRobot* First = SpawnRobot(TEXT("AlphaEnemy"), FVector(1600,0,200), 1);
    AIDRobot* Second = SpawnRobot(TEXT("BetaEnemy"), FVector(1900,650,200), 1);
    AIDRobot* Friend = SpawnRobot(TEXT("Friendly"), FVector(1100,-750,200), 0);
    AIDRobot* Dead = SpawnRobot(TEXT("DeadEnemy"), FVector(1100,750,200), 1);
    Dead->Health = 0.f;
    Dead->SetActorEnableCollision(false); // Match the real death path, not an invisible blocking corpse.
    SpawnRobot(TEXT("BehindEnemy"), FVector(-1500,0,200), 1);
    // Controlled view fixture isolates selection from spring-arm lag/physical movement.
    UCameraComponent* Camera = Owner->FindComponentByClass<UCameraComponent>();
    Camera->SetWorldLocationAndRotation(FVector(0,0,200), FRotator::ZeroRotator);
    Camera->SetFieldOfView(90.f);
    UIDTargetingComponent* Targeting = NewObject<UIDTargetingComponent>(Owner);
    Owner->AddInstanceComponent(Targeting); Targeting->RegisterComponent();
    Targeting->RefreshSelection();
    TestTrue(TEXT("Auto selects visible central enemy, rejects friendly/dead/behind"), Targeting->GetSelectedTarget() == First);
    First->SetActorLocation(FVector(1800,-500,200)); Second->SetActorLocation(FVector(1600,0,200));
    auto HasClearSight = [&](AIDRobot* Target)
    {
        FHitResult Hit;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(TargetFixtureSight), false, Owner);
        return !World->LineTraceSingleByChannel(Hit, Camera->GetComponentLocation(), Target->GetActorLocation(), ECC_Visibility, Query) || Hit.GetActor() == Target;
    };
    TestTrue(TEXT("Persistence fixture keeps prior target physically visible"), HasClearSight(First));
    TestTrue(TEXT("Cycle fixture keeps alternate target physically visible"), HasClearSight(Second));
    Targeting->RefreshSelection();
    TestTrue(TEXT("Valid target persists when another becomes better centered"), Targeting->GetSelectedTarget() == First);
    Targeting->CycleTarget();
    TestTrue(TEXT("Cycle advances in deterministic name order"), Targeting->GetSelectedTarget() == Second);
    Targeting->CycleTarget();
    TestTrue(TEXT("Cycle wraps without including invalid candidates"), Targeting->GetSelectedTarget() == First);
    First->SetActorLocation(FVector(30000,0,200)); Targeting->RefreshSelection();
    TestTrue(TEXT("Range invalidation reacquires eligible enemy"), Targeting->GetSelectedTarget() == Second);
    Second->TeamId = 0; Targeting->RefreshSelection();
    TestNull(TEXT("Team change invalidates selected enemy"), Targeting->GetSelectedTarget());
    Second->TeamId = 1; Targeting->RefreshSelection();
    Second->Health = 0.f; Second->SetActorEnableCollision(false); Targeting->RefreshSelection();
    TestNull(TEXT("Death invalidates selected enemy"), Targeting->GetSelectedTarget());
    First->SetActorLocation(FVector(1600,0,200)); Targeting->RefreshSelection();
    FActorSpawnParameters WallParams; WallParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AStaticMeshActor* Wall = World->SpawnActor<AStaticMeshActor>(FVector(800,0,200), FRotator::ZeroRotator, WallParams);
    UStaticMeshComponent* WallMesh = Wall->GetStaticMeshComponent();
    WallMesh->SetMobility(EComponentMobility::Movable);
    WallMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
    Wall->SetActorScale3D(FVector(.1f,6.f,6.f));
    WallMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    WallMesh->SetCollisionResponseToAllChannels(ECR_Block);
    Targeting->RefreshSelection();
    TestNull(TEXT("Solid cover invalidates lock"), Targeting->GetSelectedTarget());
    Targeting->CycleTarget();
    TestNull(TEXT("Manual cycle cannot acquire through cover"), Targeting->GetSelectedTarget());
    Wall->SetActorEnableCollision(false);
    TestTrue(TEXT("Cover removal fixture has clear sight without a blocking dead capsule"), HasClearSight(First));
    Targeting->RefreshSelection();
    TestTrue(TEXT("Removing cover permits reacquisition"), Targeting->GetSelectedTarget() == First);
    First->SetActorLocation(FVector(-1600,0,200)); Targeting->SetAutomatic(false);
    TestNull(TEXT("FOV invalidation clears manual lock"), Targeting->GetSelectedTarget());
    First->SetActorLocation(FVector(1600,0,200)); Targeting->RefreshSelection();
    TestNull(TEXT("Automatic disabled prevents reacquisition"), Targeting->GetSelectedTarget());
    Targeting->CycleTarget();
    TestTrue(TEXT("Manual mode still allows explicit cycle"), Targeting->GetSelectedTarget() == First);
    Owner->Health = 0.f; Targeting->RefreshSelection(); Targeting->CycleTarget();
    TestNull(TEXT("Dead owner cannot retain or acquire target"), Targeting->GetSelectedTarget());
    Owner->Health = 1000.f; Targeting->SetAutomatic(true);
    First->Destroy(); Targeting->RefreshSelection();
    TestNull(TEXT("Destroyed target leaves no dangling selection"), Targeting->GetSelectedTarget());
    TestTrue(TEXT("Component replicates"), Targeting->GetIsReplicated());
    TestTrue(TEXT("Friendly fixture remains alive"), Friend->IsAlive());
    World->DestroyWorld(false); GEngine->DestroyWorldContext(World);
    return true;
}
#endif
