#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "GameFramework/WorldSettings.h"
#include "IDGameMode.h"
#include "IDGameState.h"
#include "IDBotController.h"
#include "IDRobot.h"
#include "TimerManager.h"
#include "CoreGlobals.h"
#include "Engine/DamageEvents.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMatchDeploymentTest,"IronDawn.Match.DeploymentLedger",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDMatchDeploymentTest::RunTest(const FString&){
 UWorld* W=UWorld::CreateWorld(EWorldType::Game,false);
 FWorldContext& C=GEngine->CreateNewWorldContext(EWorldType::Game); C.SetCurrentWorld(W);
 UGameInstance* GI=NewObject<UGameInstance>(GEngine); C.OwningGameInstance=GI; W->SetGameInstance(GI);
 W->GetWorldSettings()->DefaultGameMode=AIDGameMode::StaticClass(); FURL URL;
 W->SetGameMode(URL); W->InitializeActorsForPlay(URL); W->BeginPlay();
 AIDGameMode* GM=W->GetAuthGameMode<AIDGameMode>(); AIDGameState* GS=W->GetGameState<AIDGameState>();
 TestTrue(TEXT("Configure Beacon Rush"),GM->ConfigureMatch(EIDMatchMode::BeaconRush));
 AIDBotController* Bot=W->SpawnActor<AIDBotController>(); AIDPlayerState* PS=Bot->GetPlayerState<AIDPlayerState>();
 TArray<FIDMatchRosterSlot> Slots;
 for(int32 I=0;I<6;++I){ FIDMatchRosterSlot S; S.SlotId=I; S.Chassis=I==5?3:0; S.InstanceId=FGuid::NewGuid(); Slots.Add(S); }
 TestTrue(TEXT("Register trusted roster"),GM->RegisterRoster(Bot,Slots));
 auto Duplicate=Slots; Duplicate[1].InstanceId=Duplicate[0].InstanceId;
 TestFalse(TEXT("Reject duplicate inventory instance"),GM->RegisterRoster(Bot,Duplicate));
 TestFalse(TEXT("Reject negative slot"),GM->RequestDeployment(Bot,-1));
 TestFalse(TEXT("Reject uncharged Titan"),GM->RequestDeployment(Bot,5));
 GS->BeaconOwners[0]=1;
 TestFalse(TEXT("Reject enemy spawn"),GM->RequestDeployment(Bot,0,0));
 GS->BeaconOwners[0]=0; GS->BeaconContested[0]=true;
 TestTrue(TEXT("Contested owned spawn allowed"),GM->RequestDeployment(Bot,0,0));
 AIDRobot* First=Cast<AIDRobot>(Bot->GetPawn());
 First->Health=First->MaxHealth*.3f;
 Bot->Tick(.3f);
 TestTrue(TEXT("Bot activates real ability API"),First->AbilityCooldown>0.f);
 TestFalse(TEXT("Reject live redeploy"),GM->RequestDeployment(Bot,1));
 if(APawn* P=Bot->GetPawn()){Bot->UnPossess(); P->Destroy();}
 TestFalse(TEXT("Reject reused slot"),GM->RequestDeployment(Bot,0));
 GS->BeaconOwners[0]=1;
 TestFalse(TEXT("Ownership revalidated after menu"),GM->RequestDeployment(Bot,1,0));
 PS->TitanCharge=100.f;
 TestTrue(TEXT("Charged Titan deploys"),GM->RequestDeployment(Bot,5));
 TestTrue(TEXT("Titan is separate pawn"),Cast<AIDRobot>(Bot->GetPawn())->bTitan);
 if(APawn* P=Bot->GetPawn()){Bot->UnPossess(); P->Destroy();}
 PS->TitanCharge=100.f;
 TestFalse(TEXT("Titan once only"),GM->RequestDeployment(Bot,5));
 for(int32 I=1;I<5;++I){
  TestTrue(TEXT("Next robot can deploy"),GM->RequestDeployment(Bot,I));
  if(APawn* P=Bot->GetPawn()){Bot->UnPossess(); P->Destroy();}
 }
 GM->RestartPlayer(Bot);
 TestNull(TEXT("Exhausted roster does not respawn"),Bot->GetPawn());
 const FGuid OldRound=GS->MatchId;
 GM->ResetRound();
 TestTrue(TEXT("Reset changes reward identity"),GS->MatchId!=OldRound);
 TestFalse(TEXT("Reset clears spent"),PS->Roster[0].bSpent);
 TestEqual(TEXT("Reset charge"),PS->TitanCharge,0.f);
 TestFalse(TEXT("Reset Titan flag"),PS->bTitanDeployed);
 TestTrue(TEXT("Custom TDM configuration"),GM->ConfigureMatch(EIDMatchMode::TeamDeathmatch,true,1));
 // Avoid auto-fill; advance actual server timer twice to timeout.
 TGuardValue<uint64> Guard(GFrameCounter,GFrameCounter);
 ++GFrameCounter; W->GetTimerManager().Tick(0.f);
 ++GFrameCounter; W->GetTimerManager().Tick(1.1f);
 TestTrue(TEXT("Timeout ends round"),GS->bMatchEnded);
 TestEqual(TEXT("Equal kills draws"),GS->WinningTeam,-1);
 TestEqual(TEXT("Custom has no reward event"),GS->ResultSerial,0);
 GM->ResetRound(); GM->ConfigureMatch(EIDMatchMode::TimedHold,false,1);
 ++GFrameCounter; W->GetTimerManager().Tick(1.1f);
 TestEqual(TEXT("One reward event"),GS->ResultSerial,1);
 ++GFrameCounter; W->GetTimerManager().Tick(2.f);
 TestEqual(TEXT("No repeated reward event"),GS->ResultSerial,1);
 TestFalse(TEXT("No deploy after end"),GM->RequestDeployment(Bot,0));
 GM->ResetRound(); GM->ConfigureMatch(EIDMatchMode::Domination,false,1);
 GS->BlueTickets=10; GS->RedTickets=20;
 ++GFrameCounter; W->GetTimerManager().Tick(1.1f);
 TestEqual(TEXT("Domination timeout uses tickets"),GS->WinningTeam,1);
 GM->ResetRound(); GM->ConfigureMatch(EIDMatchMode::BeaconRush,false,600);
 GS->BlueTickets=0;
 ++GFrameCounter; W->GetTimerManager().Tick(1.1f);
 TestTrue(TEXT("Beacon Rush empty tickets ends round"),GS->bMatchEnded);
 TestEqual(TEXT("Beacon Rush depleted team loses"),GS->WinningTeam,1);
 GM->ResetRound(); GM->ConfigureMatch(EIDMatchMode::TeamDeathmatch,false,1);
 GM->RestartPlayer(Bot);
 AIDRobot* Victim=Cast<AIDRobot>(Bot->GetPawn());
 if(TestNotNull(TEXT("TDM victim spawned"),Victim)){
  FDamageEvent Damage;
  Victim->TakeDamage(100000.f,Damage,nullptr,nullptr);
  TestEqual(TEXT("TDM death scores opposing team"),GS->RedKills,1);
  GM->HandleRobotDestroyed(Victim,nullptr);
  TestEqual(TEXT("Duplicate death cannot score twice"),GS->RedKills,1);
 }
 ++GFrameCounter; W->GetTimerManager().Tick(1.1f);
 TestEqual(TEXT("TDM timeout uses kills"),GS->WinningTeam,1);
 W->DestroyWorld(false); GEngine->DestroyWorldContext(W); return true;
}
#endif
