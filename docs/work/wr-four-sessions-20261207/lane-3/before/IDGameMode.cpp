#include "IDGameMode.h"
#include "IDMatchRules.h"
#include "IDRobot.h"
#include "IDGameState.h"
#include "IDController.h"
#include "IDHUD.h"
#include "AIController.h"
#include "IDBotController.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "GameFramework/PlayerStart.h"
AIDGameMode::AIDGameMode(){ DefaultPawnClass=AIDRobot::StaticClass(); PlayerControllerClass=AIDController::StaticClass(); PlayerStateClass=AIDPlayerState::StaticClass(); GameStateClass=AIDGameState::StaticClass(); HUDClass=AIDHUD::StaticClass(); }
FVector AIDGameMode::BeaconLocation(int32 Index){ static const FVector Points[]={FVector(-2300,-1800,80),FVector(-2300,1800,80),FVector(0,0,80),FVector(2300,-1800,80),FVector(2300,1800,80)}; return Points[FMath::Clamp(Index,0,4)]; }
void AIDGameMode::BeginPlay(){ Super::BeginPlay(); FTimerHandle H; GetWorldTimerManager().SetTimer(H,this,&AIDGameMode::FillBots,1.f,false); GetWorldTimerManager().SetTimer(RoundTimer,this,&AIDGameMode::RoundTick,1.f,true); }
void AIDGameMode::PreLogin(const FString& Options,const FString& Address,const FUniqueNetIdRepl& UniqueId,FString& ErrorMessage){
 Super::PreLogin(Options,Address,UniqueId,ErrorMessage);
 int32 Humans=0; for(TActorIterator<APlayerController> I(GetWorld());I;++I) ++Humans;
 if(Humans>=12) ErrorMessage=TEXT("Arena full (12 players)");
}
void AIDGameMode::PostLogin(APlayerController* NewPlayer){
 int32 Humans[2]={0,0};
 for(TActorIterator<APlayerController> I(GetWorld());I;++I) if(*I!=NewPlayer) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()) ++Humans[FMath::Clamp(PS->TeamId,0,1)];
 const int32 Team=Humans[0]<=Humans[1]?0:1;
 if(AIDPlayerState* PS=NewPlayer->GetPlayerState<AIDPlayerState>()) PS->TeamId=Team;
 // Replace a bot from the joining player's team, including bots awaiting respawn.
 for(TActorIterator<AIDBotController> I(GetWorld());I;++I) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()) if(PS->TeamId==Team){ if(APawn* Pawn=I->GetPawn()) Pawn->Destroy(); I->Destroy(); break; }
 Super::PostLogin(NewPlayer);
 FTimerHandle H; GetWorldTimerManager().SetTimer(H,this,&AIDGameMode::FillBots,.1f,false);
}
void AIDGameMode::Logout(AController* Exiting){
 Super::Logout(Exiting);
 FTimerHandle H; GetWorldTimerManager().SetTimer(H,this,&AIDGameMode::FillBots,.2f,false);
}
void AIDGameMode::RestartPlayer(AController* Controller){
 AIDGameState* GS=GetGameState<AIDGameState>(); if(!Controller || (GS && GS->bMatchEnded)) return;
 AIDPlayerState* PS=Controller->GetPlayerState<AIDPlayerState>(); const int32 Team=PS?PS->TeamId:0;
 FActorSpawnParameters P; P.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
 const FVector Pos(Team==0?-4200.f:4200.f,FMath::FRandRange(-2200.f,2200.f),200);
 AIDRobot* Robot=GetWorld()->SpawnActor<AIDRobot>(AIDRobot::StaticClass(),Pos,FRotator(0,Team==0?0:180,0),P);
 if(!Robot) return; Robot->TeamId=Team; Controller->Possess(Robot);
 if(AIDController* PC=Cast<AIDController>(Controller)) Robot->ConfigureLoadout(PC->SelectedArchetype);
 else { Robot->ConfigureLoadout(FMath::RandRange(0,2)); Robot->SetBot(true); }
}
void AIDGameMode::FillBots(){
 int32 Counts[2]={0,0}; int32 Total=0;
 for(TActorIterator<AController> I(GetWorld());I;++I) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()){ ++Counts[FMath::Clamp(PS->TeamId,0,1)]; ++Total; }
 while(Total<12){ const int32 Team=Counts[0]<=Counts[1]?0:1; AAIController* Bot=GetWorld()->SpawnActor<AIDBotController>(); if(!Bot) break;
 // AIController does not create a PlayerState by default.
 AIDPlayerState* PS=Bot->GetPlayerState<AIDPlayerState>(); if(!PS){ Bot->Destroy(); break; }
  PS->TeamId=Team; PS->SetPlayerName(FString::Printf(TEXT("Sentinel %02d"),Total)); RestartPlayer(Bot); ++Counts[Team]; ++Total; }
}
void AIDGameMode::HandleRobotDestroyed(AIDRobot* Victim,AController* Killer){
 AIDGameState* GS=GetGameState<AIDGameState>(); if(!Victim || !GS || GS->bMatchEnded) return;
 AController* Dead=Victim->GetController(); if(!Dead) return;
 if(AIDPlayerState* PS=Dead->GetPlayerState<AIDPlayerState>()) ++PS->Deaths;
 if(Killer && Killer!=Dead) if(AIDPlayerState* PS=Killer->GetPlayerState<AIDPlayerState>()){ ++PS->Kills; PS->MatchScore+=100; }
 Dead->UnPossess(); Victim->SetLifeSpan(4.f);
 TWeakObjectPtr<AController> Weak(Dead); FTimerHandle H;
 GetWorldTimerManager().SetTimer(H,FTimerDelegate::CreateWeakLambda(this,[this,Weak](){ if(Weak.IsValid()) RestartPlayer(Weak.Get()); }),5.f,false);
}
void AIDGameMode::RoundTick(){
 AIDGameState* GS=GetGameState<AIDGameState>(); if(!GS || GS->bMatchEnded) return;
 const int32 SecondsBeforeTick=GS->RemainingSeconds;
 for(int32 B=0;B<5;++B){ int32 Present[2]={0,0};
 for(TActorIterator<AIDRobot> I(GetWorld());I;++I) if(I->IsAlive() && FVector::DistSquared2D(I->GetActorLocation(),BeaconLocation(B))<FMath::Square(650.f)) ++Present[FMath::Clamp(I->TeamId,0,1)];
 GS->BeaconContested[B]=Present[0]>0 && Present[1]>0;
 const auto Captured=IDMatchRules::Capture(GS->BeaconProgress[B],GS->BeaconOwners[B],Present[0],Present[1],.2f);
 GS->BeaconProgress[B]=Captured.Progress; GS->BeaconOwners[B]=Captured.Owner;
 }
 int32 Blue=0,Red=0;
 for(int32 B=0;B<5;++B) if(IDMatchRules::BeaconScores(GS->BeaconOwners[B],GS->BeaconContested[B])){ Blue+=GS->BeaconOwners[B]==0; Red+=GS->BeaconOwners[B]==1; }
 GS->BlueHoldSeconds=IDMatchRules::HeldScore(GS->BlueHoldSeconds,Blue,SecondsBeforeTick);
 GS->RedHoldSeconds=IDMatchRules::HeldScore(GS->RedHoldSeconds,Red,SecondsBeforeTick);
 GS->RemainingSeconds=FMath::Max(0,SecondsBeforeTick-1);
 if(GS->RemainingSeconds==0){ GS->bMatchEnded=true; GS->WinningTeam=IDMatchRules::Winner(GS->BlueHoldSeconds,GS->RedHoldSeconds); }
}
