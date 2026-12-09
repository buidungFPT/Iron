#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDProgression.h"
#include "IDController.h"
#include "UObject/UnrealType.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDFrontEndContractTest, "IronDawn.FrontEnd.Contract", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDFrontEndContractTest::RunTest(const FString& Parameters)
{
    const FProperty* Name = FindFProperty<FProperty>(UIDProgressionSave::StaticClass(), TEXT("PilotName"));
    TestNotNull(TEXT("Local profile has a saved pilot name"), Name);
    if (Name) TestTrue(TEXT("Pilot name uses existing save persistence"), Name->HasAnyPropertyFlags(CPF_SaveGame));
    TestNotNull(TEXT("Controller exposes frontend entry"), AIDController::StaticClass()->FindFunctionByName(TEXT("OpenFrontEnd")));
    TestNotNull(TEXT("Controller exposes deployment"), AIDController::StaticClass()->FindFunctionByName(TEXT("DeployFromFrontEnd")));
    return true;
}

#include "IDFrontEnd.h"
#include "IDRobot.h"
#include "IDGameMode.h"
#include "IDGameState.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "GameFramework/WorldSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Guid.h"
#include "CoreGlobals.h"
#include "Widgets/Input/SEditableTextBox.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDFrontEndDeploymentTest, "IronDawn.FrontEnd.Deployment", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDFrontEndDeploymentTest::RunTest(const FString& Parameters)
{
    UWorld* World=UWorld::CreateWorld(EWorldType::Game,false);
    if(!TestNotNull(TEXT("Menu test world"),World)) return false;
    FWorldContext& Context=GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    UGameInstance* Instance=NewObject<UGameInstance>(GEngine);
    Context.OwningGameInstance=Instance;
    World->SetGameInstance(Instance);
    Instance->Init();
    UIDProgression* P=Instance->GetSubsystem<UIDProgression>();
    const FString TestSave=TEXT("IronDawnFrontendTest_")+FGuid::NewGuid().ToString();
    if(P){ P->SaveSlotName=TestSave; P->LoadProgress(); }
    World->GetWorldSettings()->DefaultGameMode=AIDGameMode::StaticClass();
    const FURL URL;
    World->SetGameMode(URL);
    World->InitializeActorsForPlay(URL);
    World->BeginPlay();
    AIDController* PC=World->SpawnActor<AIDController>();
    FActorSpawnParameters Spawn;
    Spawn.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AIDRobot* Robot=World->SpawnActor<AIDRobot>(AIDRobot::StaticClass(),FVector(0,0,500),FRotator::ZeroRotator,Spawn);
    if(TestNotNull(TEXT("Controller spawned"),PC) && TestNotNull(TEXT("Robot spawned"),Robot) && TestNotNull(TEXT("Progression subsystem"),P)){
        PC->Possess(Robot);
        PC->OpenFrontEnd();
        TestTrue(TEXT("Frontend opens for local standalone player"),PC->IsFrontEndOpen());
        TestTrue(TEXT("Waiting in menu pauses the match"),World->IsPaused());
        TestTrue(TEXT("Menu shows cursor"),PC->bShowMouseCursor);
        TestTrue(TEXT("Hangar camera replaces combat camera"),PC->GetViewTarget()!=Robot);
        TestFalse(TEXT("Empty profile cannot deploy"),PC->DeployFromFrontEnd());
        TestTrue(TEXT("Rejected deployment remains paused"),World->IsPaused());
        P->SetPilotName(TEXT("Frontend Test"));
        P->EquipRobot(0,2);
        PC->PreviewRobot(2);
        TestEqual(TEXT("Preview uses selected model class"),Robot->GetLoadoutIndex(),2);
        PC->SelectFrontEndWeapon(60);
        PC->SelectFrontEndWeapon(90); // Beta is a Titan-only mount.
        TestEqual(TEXT("Titan-only equipment rejected in normal hangar"),PC->GetFrontEndWeapon(),60);
        PC->SelectFrontEndWeapon(31);
        TestEqual(TEXT("Weapon selection can change repeatedly while paused"),PC->GetFrontEndWeapon(),31);
        // Exercise actual Slate construction and every navigation screen without a renderer.
        TSharedRef<SIDFrontEnd> Widget=SNew(SIDFrontEnd).Owner(PC);
        TestTrue(TEXT("Frontend takes keyboard focus"),Widget->SupportsKeyboardFocus());
        Widget->Navigate(SIDFrontEnd::EScreen::Profile);
        Widget->NameInput->SetText(FText::FromString(TEXT("   ")));
        Widget->SaveProfile();
        TestTrue(TEXT("Invalid name stays on profile screen"),Widget->Screen==SIDFrontEnd::EScreen::Profile);
        TestFalse(TEXT("Invalid name has visible feedback"),Widget->Message.IsEmpty());
        Widget->NameInput->SetText(FText::FromString(TEXT("Menu Pilot")));
        Widget->SaveProfile();
        TestTrue(TEXT("Valid name enters hangar"),Widget->Screen==SIDFrontEnd::EScreen::Hangar);
        TestEqual(TEXT("Profile form saves name"),P->GetPilotName(),FString(TEXT("Menu Pilot")));
        Widget->bArsenal=true;
        Widget->Refresh();
        Widget->ReturnScreen=SIDFrontEnd::EScreen::Hangar;
        Widget->Navigate(SIDFrontEnd::EScreen::Settings);
        Widget->Navigate(SIDFrontEnd::EScreen::Hangar);
        TestTrue(TEXT("Deployment succeeds with valid profile"),PC->DeployFromFrontEnd());
        TestFalse(TEXT("Deployment closes frontend"),PC->IsFrontEndOpen());
        TestFalse(TEXT("Match resumes on deployment"),World->IsPaused());
        TestFalse(TEXT("Combat cursor hidden"),PC->bShowMouseCursor);
        TestEqual(TEXT("Combat camera restored"),PC->GetViewTarget(),static_cast<AActor*>(Robot));
        TestEqual(TEXT("Selected class deploys"),Robot->GetLoadoutIndex(),2);
        TestEqual(TEXT("Selected weapon deploys"),Robot->WeaponIndex,31);
        TestTrue(TEXT("Robot input restored"),Robot->InputEnabled());
        TestFalse(TEXT("Double deployment rejected"),PC->DeployFromFrontEnd());
        PC->OpenFrontEnd();
        TestFalse(TEXT("Startup menu cannot reset a live match"),PC->IsFrontEndOpen());
    }
    Instance->Shutdown();
    UGameplayStatics::DeleteGameInSlot(TestSave,0);
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
#endif
