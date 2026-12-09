#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Sound/SoundWave.h"
#include "IDCombatAudio.h"
#include "IDWeaponCatalog.h"
#include "IDRobot.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDCombatAudioAssetsTest, "IronDawn.CombatAudio.ImportedSamples", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDCombatAudioAssetsTest::RunTest(const FString&)
{
    for (const TCHAR* Name : {TEXT("S_Gunfire"), TEXT("S_Cannon"), TEXT("S_Rocket"), TEXT("S_Energy"), TEXT("S_Impact"), TEXT("S_Explosion"), TEXT("S_Death"), TEXT("S_Step"), TEXT("S_Mechanical")})
    {
        USoundWave* Wave = LoadObject<USoundWave>(nullptr, *FString::Printf(TEXT("/Game/Audio/CC0/%s.%s"), Name, Name));
        if (TestNotNull(Name, Wave))
        {
            TestTrue(TEXT("Imported sample has duration"), Wave->Duration > 0.f && Wave->Duration < 4.f);
            TestEqual(TEXT("Spatial sample is mono"), Wave->NumChannels, 1);
            TestFalse(TEXT("One shot never loops"), Wave->bLooping);
        }
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDCombatAudioRoutingTest, "IronDawn.CombatAudio.WeaponRouting", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDCombatAudioRoutingTest::RunTest(const FString&)
{
    for (const FIDWeaponDefinition& Gun : IDWeaponCatalog::All())
    {
        const EIDCombatSound Sound = IDCombatAudio::ShotSound(Gun.Id);
        TestNotNull(TEXT("Every catalog weapon resolves to an imported sound"), IDCombatAudio::GetSound(Sound));
        if (Gun.Delivery == EIDWeaponDelivery::Beam || Gun.Delivery == EIDWeaponDelivery::Chain)
            TestTrue(TEXT("Energy weapons use energy recording"), Sound == EIDCombatSound::Energy);
        else if (Gun.Delivery == EIDWeaponDelivery::Guided)
            TestTrue(TEXT("Guided weapons use rocket recording"), Sound == EIDCombatSound::Rocket);
        else if (Gun.Delivery == EIDWeaponDelivery::Artillery)
            TestTrue(TEXT("Artillery uses cannon recording"), Sound == EIDCombatSound::Cannon);
    }
    TestNull(TEXT("Invalid weapon has no sound"), IDCombatAudio::GetSound(IDCombatAudio::ShotSound(-1)));
    TestNotEqual(TEXT("Robot destruction and ordinary explosion have distinct samples"),
        IDCombatAudio::GetSound(EIDCombatSound::Death), IDCombatAudio::GetSound(EIDCombatSound::Explosion));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDCombatMovementAudioTest, "IronDawn.CombatAudio.MovementCadence", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDCombatMovementAudioTest::RunTest(const FString&)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    World->InitializeActorsForPlay(FURL()); World->BeginPlay();
    AIDRobot* Robot = World->SpawnActor<AIDRobot>();
    if (TestNotNull(TEXT("Movement audio robot"), Robot))
    {
        auto* Movement = Robot->GetCharacterMovement();
        Movement->SetMovementMode(MOVE_Walking);
        Movement->Velocity = FVector(300, 0, 0);
        Robot->Tick(.01f);
        const float Interval = Robot->MovementSoundRemaining;
        TestTrue(TEXT("Walking starts a bounded step interval"), Interval >= .28f && Interval <= .8f);
        Robot->Tick(.01f);
        TestTrue(TEXT("Walking does not replay sound every frame"), Robot->MovementSoundRemaining < Interval);
        Movement->Velocity = FVector::ZeroVector;
        Robot->Tick(.01f);
        TestEqual(TEXT("Standing stops step cadence"), Robot->MovementSoundRemaining, 0.f);
        Movement->Velocity = FVector(300, 0, 0);
        Movement->SetMovementMode(MOVE_Falling);
        Robot->Tick(.01f);
        TestEqual(TEXT("Airborne robots make no walking sounds"), Robot->MovementSoundRemaining, 0.f);
        Movement->SetMovementMode(MOVE_Walking);
        Robot->Health = 0.f;
        Robot->Tick(.01f);
        TestEqual(TEXT("Destroyed robot cannot start walking sounds"), Robot->MovementSoundRemaining, 0.f);
    }
    World->DestroyWorld(false); GEngine->DestroyWorldContext(World);
    return true;
}
#endif
