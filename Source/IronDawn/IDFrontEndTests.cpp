#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDProgression.h"
#include "IDController.h"
#include "UObject/UnrealType.h"
#include "UObject/StrongObjectPtr.h"
#include "IDFrontEnd.h"
#include "IDHangarDisplay.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDFrontEndContractTest, "IronDawn.FrontEnd.Contract", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDFrontEndContractTest::RunTest(const FString& Parameters)
{
    const FProperty* Name = FindFProperty<FProperty>(UIDProgressionSave::StaticClass(), TEXT("PilotName"));
    TestNotNull(TEXT("Local profile has a saved pilot name"), Name);
    if (Name) TestTrue(TEXT("Pilot name uses existing save persistence"), Name->HasAnyPropertyFlags(CPF_SaveGame));
    TestNotNull(TEXT("Controller exposes frontend entry"), AIDController::StaticClass()->FindFunctionByName(TEXT("OpenFrontEnd")));
    TestNotNull(TEXT("Controller exposes deployment"), AIDController::StaticClass()->FindFunctionByName(TEXT("DeployFromFrontEnd")));
    TestEqual(TEXT("Reference layout scale"), IDLobbyScale(FVector2D(1280,720)), 1.f);
    TestEqual(TEXT("Wide phone scales by height"), IDLobbyScale(FVector2D(2340,1080)), 1.5f);
    TestEqual(TEXT("Tablet scales by width"), IDLobbyScale(FVector2D(1024,768)), .8f);
    TestEqual(TEXT("Empty viewport keeps unit scale"), IDLobbyScale(FVector2D::ZeroVector), 1.f);
    return true;
}

#include "IDFrontEnd.h"
#include "IDRobot.h"
#include "IDGameMode.h"
#include "IDGameState.h"
#include "Engine/DamageEvents.h"
#include "TimerManager.h"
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
        PC->PlayerState=World->SpawnActor<AIDPlayerState>();
        PC->Possess(Robot);
        PC->OpenFrontEnd();
        TestTrue(TEXT("Frontend opens for local standalone player"),PC->IsFrontEndOpen());
        TestTrue(TEXT("Waiting in menu pauses the match"),World->IsPaused());
        TestTrue(TEXT("Menu shows cursor"),PC->bShowMouseCursor);
        TestTrue(TEXT("Hangar camera replaces combat camera"),PC->GetViewTarget()!=Robot);
        AIDHangarDisplay* Display=PC->GetHangarDisplay();
        if(TestNotNull(TEXT("Showroom spawned with frontend"),Display)){
            TestEqual(TEXT("Showroom shows every bay"),Display->GetDisplayedArchetype(4),P->GetEquippedRobot(4));
            TestTrue(TEXT("Hangar opens on showroom overview"),PC->GetViewTarget()->GetActorLocation().Equals(Display->GetOverviewCamera().GetLocation(),1.f));
        }
        TestFalse(TEXT("Empty profile cannot deploy"),PC->DeployFromFrontEnd());
        TestTrue(TEXT("Rejected deployment remains paused"),World->IsPaused());
        P->SetPilotName(TEXT("Frontend Test"));
        P->EquipRobot(0,2);
        PC->PreviewRobot(2);
        TestEqual(TEXT("Preview uses selected model class"),Robot->GetLoadoutIndex(),2);
        TestTrue(TEXT("Upgrade selected robot"),P->UpgradeRobot(0));
        PC->FrontEndMode=EIDMatchMode::BeaconRush;
        FIDLoadoutSnapshot ExpectedBuild;
        TestTrue(TEXT("Selected build validates before deploy"),P->GetCombatBuild(0,ExpectedBuild));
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
        if(Display){
            Widget->SelectBay(1);
            TestEqual(TEXT("Tapping a bay moves showroom highlight"),Display->GetSelectedBay(),1);
            Widget->Navigate(SIDFrontEnd::EScreen::Detail);
            PC->FocusHangarBay(1,true); // Framing assertion deliberately skips the T2 blend.
            TestTrue(TEXT("Detail zooms to selected pad"),PC->GetViewTarget()->GetActorLocation().Equals(Display->GetBayCamera(1).GetLocation(),1.f));
            Widget->SelectClass(1);
            TestEqual(TEXT("Chassis change rebuilds showroom bay"),Display->GetDisplayedArchetype(1),1);
            Widget->bArsenal=true;
            Widget->Refresh();
            Widget->OnKeyDown(FGeometry(),FKeyEvent(EKeys::Escape,FModifierKeysState(),0,false,0,0));
            TestTrue(TEXT("Escape returns from detail to lobby"),Widget->Screen==SIDFrontEnd::EScreen::Hangar);
            PC->FocusHangarBay(INDEX_NONE,true);
            TestTrue(TEXT("Lobby restores overview"),PC->GetViewTarget()->GetActorLocation().Equals(Display->GetOverviewCamera().GetLocation(),1.f));
            Widget->SelectBay(0);
        }
        Widget->ReturnScreen=SIDFrontEnd::EScreen::Hangar;
        Widget->Navigate(SIDFrontEnd::EScreen::Settings);
        Widget->Navigate(SIDFrontEnd::EScreen::Hangar);
        TestTrue(TEXT("Deployment succeeds with valid profile"),PC->DeployFromFrontEnd());
        TestFalse(TEXT("Deployment closes frontend"),PC->IsFrontEndOpen());
        TestNull(TEXT("Showroom removed on deployment"),PC->GetHangarDisplay());
        TestFalse(TEXT("Showroom actor destroyed"),IsValid(Display));
        TestFalse(TEXT("Match resumes on deployment"),World->IsPaused());
        TestFalse(TEXT("Combat cursor hidden"),PC->bShowMouseCursor);
        TestEqual(TEXT("Combat camera restored"),PC->GetViewTarget(),static_cast<AActor*>(PC->GetPawn()));
        TestEqual(TEXT("Selected class deploys"),Cast<AIDRobot>(PC->GetPawn())->GetLoadoutIndex(),2);
        Robot=Cast<AIDRobot>(PC->GetPawn());
        TestEqual(TEXT("Inventory weapon deploys"),Robot->WeaponIndex,ExpectedBuild.WeaponIds[0]);
        TestEqual(TEXT("Robot upgrade snapshot applied"),Robot->MaxHealth,AIDRobot::GetStats(2).Health*ExpectedBuild.HealthScale);
        TestTrue(TEXT("Upgrade changes combat hull"),Robot->MaxHealth>AIDRobot::GetStats(2).Health);
        TestTrue(TEXT("Selected mode starts"),World->GetGameState<AIDGameState>()->Mode==EIDMatchMode::BeaconRush);
        TestEqual(TEXT("All hardpoints applied"),Robot->WeaponSlots.Num(),ExpectedBuild.WeaponIds.Num());
        PC->ServerRequestDeployment(1,-1);
        TestEqual(TEXT("Live pawn cannot deploy again"),PC->GetPawn(),static_cast<APawn*>(Robot));
        PC->ServerRequestDeployment(99,99);
        TestEqual(TEXT("Invalid deployment cannot replace pawn"),PC->GetPawn(),static_cast<APawn*>(Robot));
        TestTrue(TEXT("Robot input restored"),Robot->InputEnabled());
        TestFalse(TEXT("Double deployment rejected"),PC->DeployFromFrontEnd());
        PC->OpenFrontEnd();
        TestFalse(TEXT("Startup menu cannot reset a live match"),PC->IsFrontEndOpen());
        Robot->EquipWeapon(ExpectedBuild.WeaponIds[0]+1);
        TestEqual(TEXT("Deployed build cannot change via legacy equip"),Robot->WeaponIndex,ExpectedBuild.WeaponIds[0]);
        FDamageEvent Lethal;
        Robot->TakeDamage(100000.f,Lethal,nullptr,nullptr);
        TestNull(TEXT("Dead human unpossessed"),PC->GetPawn());
        { TGuardValue<uint64> Frames(GFrameCounter,GFrameCounter);
          ++GFrameCounter; World->GetTimerManager().Tick(0.f);
          ++GFrameCounter; World->GetTimerManager().Tick(5.1f); }
        TestNull(TEXT("Human waits for explicit slot after cooldown"),PC->GetPawn());
        PC->ServerRequestDeployment(0,-1);
        TestNull(TEXT("Dead slot cannot be reused"),PC->GetPawn());
        PC->ServerRequestDeployment(1,-1);
        if(TestNotNull(TEXT("Human selects next saved build"),PC->GetPawn())){
            FIDLoadoutSnapshot NextBuild; P->GetCombatBuild(1,NextBuild);
            TestEqual(TEXT("Redeploy consumes next build"),Cast<AIDRobot>(PC->GetPawn())->WeaponIndex,NextBuild.WeaponIds[0]);
        }

    }
    Instance->Shutdown();
    UGameplayStatics::DeleteGameInSlot(TestSave,0);
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDFrontEndLobbyPanelsTest, "IronDawn.FrontEnd.LobbyPanels", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDFrontEndLobbyPanelsTest::RunTest(const FString& Parameters)
{
    UWorld* World=UWorld::CreateWorld(EWorldType::Game,false);
    if(!TestNotNull(TEXT("Lobby test world"),World)) return false;
    FWorldContext& Context=GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    UGameInstance* Instance=NewObject<UGameInstance>(GEngine);
    Context.OwningGameInstance=Instance;
    World->SetGameInstance(Instance);
    Instance->Init();
    UIDProgression* P=Instance->GetSubsystem<UIDProgression>();
    AIDController* PC=World->SpawnActor<AIDController>();
    FObjectProperty* DataProperty=FindFProperty<FObjectProperty>(UIDProgression::StaticClass(),TEXT("Data"));
    if(TestNotNull(TEXT("Progression"),P) && TestNotNull(TEXT("Controller"),PC) && TestNotNull(TEXT("Save property"),DataProperty)){
        // Swap only the in-memory save; restore it before subsystem shutdown saves.
        TStrongObjectPtr<UIDProgressionSave> Original(Cast<UIDProgressionSave>(DataProperty->GetObjectPropertyValue_InContainer(P)));
        TStrongObjectPtr<UIDProgressionSave> Temporary(NewObject<UIDProgressionSave>(P));
        Temporary->Archetypes={0,1,2,INDEX_NONE,INDEX_NONE};
        Temporary->RobotLevels={1,1,1,1,1};
        Temporary->PilotName=TEXT("Lobby Test");
        DataProperty->SetObjectPropertyValue_InContainer(P,Temporary.Get());
        TSharedRef<SIDFrontEnd> Widget=SNew(SIDFrontEnd).Owner(PC);
        Widget->Navigate(SIDFrontEnd::EScreen::Hangar);
        TestTrue(TEXT("Hangar constructs with temporary save"),Widget->Screen==SIDFrontEnd::EScreen::Hangar);
        TestTrue(TEXT("Empty bays detected"),Widget->HasEmptyBay());
        Temporary->Archetypes={0,1,2,0,1};
        TestFalse(TEXT("Full hangar has no empty bay"),Widget->HasEmptyBay());
        TestFalse(TEXT("Modal initially closed"),Widget->HasModalForTest());
        Widget->OpenShop();
        TestTrue(TEXT("Shop modal opens"),Widget->HasModalForTest());
        TestEqual(TEXT("Shop modal name"),Widget->GetOpenModalName(),FString(TEXT("Shop")));
        Widget->CloseModal();
        TestFalse(TEXT("Shop modal closes"),Widget->HasModalForTest());
        TestTrue(TEXT("Modal name clears"),Widget->GetOpenModalName().IsEmpty());
        Widget->OpenShop();
        Widget->OnKeyDown(FGeometry(),FKeyEvent(EKeys::Escape,FModifierKeysState(),0,false,0,0));
        TestFalse(TEXT("Escape closes modal"),Widget->HasModalForTest());
        TestTrue(TEXT("Escape keeps hangar behind modal"),Widget->Screen==SIDFrontEnd::EScreen::Hangar);
        DataProperty->SetObjectPropertyValue_InContainer(P,Original.Get());
    }
    Instance->Shutdown();
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDFrontEndDragGestureTest, "IronDawn.FrontEnd.DragGesture", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDFrontEndDragGestureTest::RunTest(const FString& Parameters)
{
    TestFalse(TEXT("Stationary pointer is a click"),IDIsDragGesture(FVector2D(20,30),FVector2D(20,30)));
    TestFalse(TEXT("Below eight pixels remains a click"),IDIsDragGesture(FVector2D::ZeroVector,FVector2D(7.99,0)));
    TestTrue(TEXT("Eight pixels starts a drag"),IDIsDragGesture(FVector2D::ZeroVector,FVector2D(8,0)));
    TestTrue(TEXT("Diagonal distance starts a drag"),IDIsDragGesture(FVector2D::ZeroVector,FVector2D(-6,6)));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDFrontEndCameraInputTest, "IronDawn.FrontEnd.CameraInput", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDFrontEndCameraInputTest::RunTest(const FString& Parameters)
{
    UWorld* World=UWorld::CreateWorld(EWorldType::Game,false);
    if(!TestNotNull(TEXT("Camera input test world"),World)) return false;
    AIDController* PC=World->SpawnActor<AIDController>();
    if(TestNotNull(TEXT("Camera input controller"),PC)){
        TSharedRef<SIDFrontEnd> Widget=SNew(SIDFrontEnd).Owner(PC);
        TestFalse(TEXT("Welcome ignores camera input"),Widget->CanUseCameraInput());
        for(const auto Screen:{SIDFrontEnd::EScreen::Hangar,SIDFrontEnd::EScreen::Detail}){
            Widget->Screen=Screen;
            TestTrue(TEXT("Showroom screen accepts camera input"),Widget->CanUseCameraInput());
            Widget->ModalContent=Widget->Text(TEXT("Modal"));
            TestFalse(TEXT("Modal blocks camera input"),Widget->CanUseCameraInput());
            const FPointerEvent Event;
            const FGeometry Geometry;
            TestFalse(TEXT("Modal ignores wheel"),Widget->OnMouseWheel(Geometry,Event).IsEventHandled());
            TestFalse(TEXT("Modal ignores touch start"),Widget->OnTouchStarted(Geometry,Event).IsEventHandled());
            Widget->bPointerDown=true; Widget->bDragging=true;
            TestFalse(TEXT("Modal ignores drag movement"),Widget->OnMouseMove(Geometry,Event).IsEventHandled());
            TestFalse(TEXT("Blocked drag is cancelled"),Widget->bPointerDown || Widget->bDragging);
            Widget->ModalContent.Reset();
            TestTrue(TEXT("Closing modal restores input"),Widget->CanUseCameraInput());
        }
        Widget->Screen=SIDFrontEnd::EScreen::Settings;
        TestFalse(TEXT("Settings ignores camera input"),Widget->CanUseCameraInput());
    }
    World->DestroyWorld(false);
    return true;
}
#endif
