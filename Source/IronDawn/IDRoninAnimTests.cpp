#include "Misc/AutomationTest.h"
#include "IDRoninAnimInstance.h"
#include "IDRobot.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DamageEvents.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/WorldSettings.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnRoninAnimStatePriority, "IronDawn.RoninAnim.StatePriority", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnRoninAnimStatePriority::RunTest(const FString&)
{
    using namespace IDRoninAnim;
    TestTrue(TEXT("dead beats dash, hit and run"), SelectState(400.f, true, true, true) == EIDRoninAnimState::Dead);
    TestTrue(TEXT("dash beats hit and run"), SelectState(400.f, true, true, false) == EIDRoninAnimState::Dash);
    TestTrue(TEXT("hit beats run"), SelectState(400.f, false, true, false) == EIDRoninAnimState::Hit);
    TestTrue(TEXT("slow drift stays idle"), SelectState(10.f, false, false, false) == EIDRoninAnimState::Idle);
    TestTrue(TEXT("moving runs"), SelectState(200.f, false, false, false) == EIDRoninAnimState::Run);
    TestEqual(TEXT("run rate clamps high"), RunRate(1300.f, 650.f), 1.5f);
    TestEqual(TEXT("run rate clamps low"), RunRate(100.f, 650.f), .5f);
    TestEqual(TEXT("run rate at walk speed"), RunRate(650.f, 650.f), 1.f);
    TestEqual(TEXT("run rate survives zero max speed"), RunRate(300.f, 0.f), 1.f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnRoninAnimClips, "IronDawn.RoninAnim.Clips", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnRoninAnimClips::RunTest(const FString&)
{
    // A fresh instance (new pawn, respawn) starts idle and has every clip bound to RONIN's skeleton.
    const UIDRoninAnimInstance* Defaults = GetDefault<UIDRoninAnimInstance>();
    TestTrue(TEXT("starts idle"), Defaults->State == EIDRoninAnimState::Idle);
    for (const UAnimSequence* Clip : {Defaults->IdleClip.Get(), Defaults->RunClip.Get(), Defaults->DashClip.Get(),
                                      Defaults->HitChestClip.Get(), Defaults->HitHeadClip.Get(), Defaults->DeathClip.Get()})
        TestNotNull(TEXT("clip loaded"), Clip);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnRoninScoutWiring, "IronDawn.RoninAnim.ScoutWiring", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnRoninScoutWiring::RunTest(const FString&)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    UGameInstance* Instance = NewObject<UGameInstance>(GEngine);
    Context.OwningGameInstance = Instance;
    World->SetGameInstance(Instance);
    World->GetWorldSettings()->DefaultGameMode = AGameModeBase::StaticClass();
    World->SetGameMode(FURL());
    World->InitializeActorsForPlay(FURL());
    World->BeginPlay();
    AIDRobot* Robot = World->SpawnActor<AIDRobot>(FVector(0, 0, 140), FRotator::ZeroRotator);
    Robot->ConfigureLoadout(1);
    USkeletalMeshComponent* Mesh = Robot->GetMesh();
    TestTrue(TEXT("Scout wears RONIN"), Mesh->GetSkeletalMeshAsset() && Mesh->GetSkeletalMeshAsset()->GetPathName().Contains(TEXT("ronin_04")));
    TestFalse(TEXT("RONIN is visible"), Mesh->bHiddenInGame);
    UIDRoninAnimInstance* Anim = Cast<UIDRoninAnimInstance>(Mesh->GetAnimInstance());
    if (TestNotNull(TEXT("Scout runs the RONIN anim instance"), Anim))
    {
        Anim->UpdateAnimation(.05f, false);
        TestTrue(TEXT("standing still is idle"), Anim->State == EIDRoninAnimState::Idle);
        Robot->Health -= 50.f;
        Anim->UpdateAnimation(.05f, false);
        TestTrue(TEXT("hull damage plays a hit"), Anim->State == EIDRoninAnimState::Hit);
        Robot->Health = 0.f;
        Anim->UpdateAnimation(.05f, false);
        TestTrue(TEXT("death overrides the hit"), Anim->State == EIDRoninAnimState::Dead);
    }
    Robot->Health = Robot->MaxHealth;
    Robot->ConfigureLoadout(2);
    TestNull(TEXT("other frames drop the RONIN anim instance"), Cast<UIDRoninAnimInstance>(Mesh->GetAnimInstance()));
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnRoninDeathHidesGuns, "IronDawn.RoninAnim.DeathHidesGuns", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnRoninDeathHidesGuns::RunTest(const FString&)
{
    // RONIN falls flat on death; capsule-mounted guns must not hover over the body.
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    UGameInstance* Instance = NewObject<UGameInstance>(GEngine);
    Context.OwningGameInstance = Instance;
    World->SetGameInstance(Instance);
    World->GetWorldSettings()->DefaultGameMode = AGameModeBase::StaticClass();
    World->SetGameMode(FURL());
    World->InitializeActorsForPlay(FURL());
    World->BeginPlay();
    auto VisibleGuns = [](AIDRobot* Robot)
    {
        int32 Count = 0;
        TArray<UStaticMeshComponent*> Parts; Robot->GetComponents(Parts);
        for (UStaticMeshComponent* Part : Parts) if (Part->ComponentHasTag(TEXT("WeaponHardpoint")) && !Part->bHiddenInGame) ++Count;
        return Count;
    };
    AIDRobot* Scout = World->SpawnActor<AIDRobot>(FVector(0, 0, 140), FRotator::ZeroRotator);
    Scout->ConfigureLoadout(1);
    TestTrue(TEXT("living Scout shows its guns"), VisibleGuns(Scout) > 0);
    Scout->TakeDamage(1.e6f, FDamageEvent(), nullptr, nullptr);
    TestFalse(TEXT("Scout is dead"), Scout->IsAlive());
    TestEqual(TEXT("dead RONIN hides its guns"), VisibleGuns(Scout), 0);
    AIDRobot* Heavy = World->SpawnActor<AIDRobot>(FVector(600, 0, 140), FRotator::ZeroRotator);
    Heavy->ConfigureLoadout(2);
    const int32 HeavyGuns = VisibleGuns(Heavy);
    Heavy->TakeDamage(1.e6f, FDamageEvent(), nullptr, nullptr);
    TestEqual(TEXT("other frames keep their guns on death"), VisibleGuns(Heavy), HeavyGuns);
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnRoninGunsInHands, "IronDawn.RoninAnim.GunsInHands", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnRoninGunsInHands::RunTest(const FString&)
{
    // RONIN's guns ride its hands so they follow the sword dash instead of hovering at the capsule.
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    UGameInstance* Instance = NewObject<UGameInstance>(GEngine);
    Context.OwningGameInstance = Instance;
    World->SetGameInstance(Instance);
    World->GetWorldSettings()->DefaultGameMode = AGameModeBase::StaticClass();
    World->SetGameMode(FURL());
    World->InitializeActorsForPlay(FURL());
    World->BeginPlay();
    auto Guns = [](AIDRobot* Robot)
    {
        TArray<UStaticMeshComponent*> Parts, Out; Robot->GetComponents(Parts);
        for (UStaticMeshComponent* Part : Parts) if (Part->ComponentHasTag(TEXT("WeaponHardpoint")) && !Part->bHiddenInGame) Out.Add(Part);
        return Out;
    };
    AIDRobot* Scout = World->SpawnActor<AIDRobot>(FVector(0, 0, 140), FRotator::ZeroRotator);
    Scout->ConfigureLoadout(1);
    USkeletalMeshComponent* Mesh = Scout->GetMesh();
    const TArray<UStaticMeshComponent*> ScoutGuns = Guns(Scout);
    if (!TestTrue(TEXT("Scout shows guns"), ScoutGuns.Num() > 0)) return false;
    for (UStaticMeshComponent* Gun : ScoutGuns)
    {
        const FName Bone = Gun->GetAttachSocketName();
        TestTrue(TEXT("gun rides the RONIN mesh"), Gun->GetAttachParent() == Mesh);
        TestTrue(TEXT("gun sits on a hand bone"), Bone == TEXT("hand_R") || Bone == TEXT("hand_L"));
        TestTrue(TEXT("hand bone exists on RONIN"), Mesh->GetBoneIndex(Bone) != INDEX_NONE);
        TestTrue(TEXT("gun is at the hand"), FVector::Dist(Gun->GetComponentLocation(), Mesh->GetSocketLocation(Bone)) < 1.f);
    }
    TestTrue(TEXT("first gun in the sword hand"), ScoutGuns[0]->GetAttachSocketName() == TEXT("hand_R"));
    Scout->Tick(.016f);
    for (UStaticMeshComponent* Gun : ScoutGuns)
        TestTrue(TEXT("gun aims with the turret, not the hand"), FVector::DotProduct(Gun->GetForwardVector(), Scout->GetActorForwardVector()) > .95f);
    Scout->ConfigureLoadout(2);
    for (UStaticMeshComponent* Gun : Guns(Scout))
    {
        TestTrue(TEXT("other frames mount guns on the hull"), Gun->GetAttachParent() == Scout->GetRootComponent());
        TestTrue(TEXT("hull guns use hull-relative rotation"), !Gun->IsUsingAbsoluteRotation());
    }
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
