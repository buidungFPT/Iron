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
void AIDGameMode::BeginPlay(){ Super::BeginPlay(); if(AIDGameState* GS=GetGameState<AIDGameState>()) GS->MatchId=FGuid::NewGuid(); FTimerHandle H; GetWorldTimerManager().SetTimer(H,this,&AIDGameMode::FillBots,1.f,false); GetWorldTimerManager().SetTimer(RoundTimer,this,&AIDGameMode::RoundTick,1.f,true); }
void AIDGameMode::PreLogin(const FString& Options,const FString& Address,const FUniqueNetIdRepl& UniqueId,FString& ErrorMessage){
 Super::PreLogin(Options,Address,UniqueId,ErrorMessage);
 int32 Humans=0; for(TActorIterator<APlayerController> I(GetWorld());I;++I) ++Humans;
 if(Humans>=12) ErrorMessage=TEXT("Đấu trường đầy (12 người chơi)");
}
void AIDGameMode::PostLogin(APlayerController* NewPlayer){
 int32 Humans[2]={0,0};
 for(TActorIterator<APlayerController> I(GetWorld());I;++I) if(*I!=NewPlayer) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()) ++Humans[FMath::Clamp(PS->TeamId,0,1)];
 int32 Team=Humans[0]<=Humans[1]?0:1;
 if(AIDPlayerState* PS=NewPlayer->GetPlayerState<AIDPlayerState>()) if(PS->GetUniqueId().IsValid()){
  const FString Key=PS->GetUniqueId().GetUniqueNetId()->ToString();
  if(const FDisconnectedRoster* R=Disconnected.Find(Key)){ PS->Roster=R->Slots; PS->TitanCharge=R->Charge; PS->bTitanDeployed=R->TitanUsed; Team=R->Team; PS->Kills=R->Kills; PS->Deaths=R->Deaths; PS->MatchScore=R->Score; PS->DeployReadyTime=R->ReadyTime; Disconnected.Remove(Key); }
 }
 if(AIDPlayerState* PS=NewPlayer->GetPlayerState<AIDPlayerState>()) PS->TeamId=Team;
 // Replace a bot from the joining player's team, including bots awaiting respawn.
 for(TActorIterator<AIDBotController> I(GetWorld());I;++I) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()) if(PS->TeamId==Team){ if(APawn* Pawn=I->GetPawn()) Pawn->Destroy(); I->Destroy(); break; }
 Super::PostLogin(NewPlayer);
 FTimerHandle H; GetWorldTimerManager().SetTimer(H,this,&AIDGameMode::FillBots,.1f,false);
}
void AIDGameMode::Logout(AController* Exiting){
 if(Exiting){
  if(AIDPlayerState* PS=Exiting->GetPlayerState<AIDPlayerState>()) if(PS->GetUniqueId().IsValid()){
   FDisconnectedRoster R; R.Slots=PS->Roster; R.Charge=PS->TitanCharge; R.TitanUsed=PS->bTitanDeployed; R.Team=PS->TeamId; R.Kills=PS->Kills; R.Deaths=PS->Deaths; R.Score=PS->MatchScore; R.ReadyTime=FMath::Max(PS->DeployReadyTime,GetWorld()->GetTimeSeconds()+5.f); Disconnected.Add(PS->GetUniqueId().GetUniqueNetId()->ToString(),R);
  }
  if(APawn* Pawn=Exiting->GetPawn()){ Exiting->UnPossess(); Pawn->Destroy(); }
 }
 Super::Logout(Exiting);
 FTimerHandle H; GetWorldTimerManager().SetTimer(H,this,&AIDGameMode::FillBots,.2f,false);
}
void AIDGameMode::EnsureRoster(AController* C){
 AIDPlayerState* PS=C?C->GetPlayerState<AIDPlayerState>():nullptr;
 if(!PS || !PS->Roster.IsEmpty()) return;
 for(int32 I=0;I<6;++I){ FIDMatchRosterSlot S; S.SlotId=I; S.InstanceId=FGuid::NewGuid(); S.Chassis=I==5?3:I%3;
 if(I==0) if(AIDController* PC=Cast<AIDController>(C)) S.Chassis=FMath::Clamp(PC->SelectedArchetype,0,2);
 PS->Roster.Add(S); }
}
bool AIDGameMode::RegisterRoster(AController* C,const TArray<FIDMatchRosterSlot>& Slots){
 if(!HasAuthority() || !C || C->GetPawn() || Slots.Num()<1 || Slots.Num()>6) return false;
 AIDPlayerState* PS=C->GetPlayerState<AIDPlayerState>(); if(!PS) return false;
 for(const auto& S:PS->Roster) if(S.bSpent) return false;
 TSet<int32> Ids; TSet<FGuid> Instances; int32 Robots=0;
 for(const auto& S:Slots){ if(S.SlotId<0 || S.SlotId>5 || !S.InstanceId.IsValid() || S.bSpent || Ids.Contains(S.SlotId) || Instances.Contains(S.InstanceId) || (S.SlotId==5?S.Chassis!=3:(S.Chassis<0 || S.Chassis>2))) return false;
 Ids.Add(S.SlotId); Instances.Add(S.InstanceId); Robots+=S.SlotId!=5; }
 if(Robots<1 || Robots>5) return false;
 PS->Roster=Slots; return true;
}
bool AIDGameMode::RequestDeployment(AController* C,int32 SlotId,int32 BeaconIndex){
 AIDGameState* GS=GetGameState<AIDGameState>(); AIDPlayerState* PS=C?C->GetPlayerState<AIDPlayerState>():nullptr;
 if(!HasAuthority() || !GS || !PS || C->GetWorld()!=GetWorld() || GetWorld()->GetTimeSeconds()<PS->DeployReadyTime) return false;
 FIDMatchRosterSlot* Slot=PS->Roster.FindByPredicate([SlotId](const FIDMatchRosterSlot& S){return S.SlotId==SlotId;});
 if(!Slot || !IDMatchRules::CanDeploy(SlotId,Slot->bSpent,C->GetPawn()!=nullptr,GS->bMatchEnded,PS->TitanCharge,PS->bTitanDeployed)) return false;
 if(PS->TeamId<0 || PS->TeamId>1 || BeaconIndex < -1 || BeaconIndex>=5) return false;
 if(BeaconIndex>=0 && !IDMatchRules::BeaconSpawnAllowed(GS->Mode==EIDMatchMode::BeaconRush,PS->TeamId,GS->BeaconOwners[BeaconIndex],GS->BeaconContested[BeaconIndex])) return false;
 FVector Pos=BeaconIndex<0?FVector(PS->TeamId==0?-4200.f:4200.f,FMath::FRandRange(-2200.f,2200.f),200):BeaconLocation(BeaconIndex)+FVector(0,0,160);
 FActorSpawnParameters P; P.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
 AIDRobot* Robot=GetWorld()->SpawnActor<AIDRobot>(AIDRobot::StaticClass(),Pos,FRotator(0,PS->TeamId==0?0:180,0),P);
 if(!Robot && BeaconIndex<0) for(int32 Attempt=0;Attempt<8 && !Robot;++Attempt){
  Pos.Y=FMath::FRandRange(-2200.f,2200.f);
  Robot=GetWorld()->SpawnActor<AIDRobot>(AIDRobot::StaticClass(),Pos,FRotator(0,PS->TeamId==0?0:180,0),P);
 }
 if(!Robot) return false;
 Robot->TeamId=PS->TeamId;
 if(SlotId==5){ if(!Robot->InitializeTitan()){ Robot->Destroy(); return false; } }else Robot->ConfigureLoadout(Slot->Chassis);
 C->Possess(Robot);
 Slot->bSpent=true; if(SlotId==5){ PS->bTitanDeployed=true; PS->TitanCharge=0.f; }
 bRoundStarted=true;
 return true;
}
void AIDGameMode::RestartPlayer(AController* C){
 if(!C) return; EnsureRoster(C);
 if(AIDPlayerState* PS=C->GetPlayerState<AIDPlayerState>()) for(const auto& S:PS->Roster) if(!S.bSpent && RequestDeployment(C,S.SlotId)) return;
}
void AIDGameMode::FillBots(){
 for(TActorIterator<AIDBotController> I(GetWorld());I;++I) if(!I->GetPawn()) RestartPlayer(*I);
 int32 Counts[2]={0,0}; int32 Total=0;
 for(TActorIterator<AController> I(GetWorld());I;++I) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()){ ++Counts[FMath::Clamp(PS->TeamId,0,1)]; ++Total; }
 while(Total<12){ const int32 Team=Counts[0]<=Counts[1]?0:1; AAIController* Bot=GetWorld()->SpawnActor<AIDBotController>(); if(!Bot) break;
 // AIController does not create a PlayerState by default.
 AIDPlayerState* PS=Bot->GetPlayerState<AIDPlayerState>(); if(!PS){ Bot->Destroy(); break; }
  PS->TeamId=Team; PS->SetPlayerName(FString::Printf(TEXT("Vệ Binh %02d"),Total)); RestartPlayer(Bot); ++Counts[Team]; ++Total; }
}
void AIDGameMode::HandleRobotDestroyed(AIDRobot* Victim,AController* Killer){
 AIDGameState* GS=GetGameState<AIDGameState>(); if(!Victim || !GS || GS->bMatchEnded) return;
 AController* Dead=Victim->GetController(); if(!Dead) return;
 if(AIDPlayerState* PS=Dead->GetPlayerState<AIDPlayerState>()){ ++PS->Deaths; PS->DeployReadyTime=GetWorld()->GetTimeSeconds()+5.f; }
 if(AIDPlayerState* V=Dead->GetPlayerState<AIDPlayerState>()){
  // TDM awards the opposing team even for suicide/replacement; callback is idempotent after UnPossess.
  if(GS->Mode==EIDMatchMode::TeamDeathmatch){ if(V->TeamId==0) ++GS->RedKills; else ++GS->BlueKills; }
  if(Killer && Killer!=Dead) if(AIDPlayerState* PS=Killer->GetPlayerState<AIDPlayerState>()) if(PS->TeamId!=V->TeamId){ ++PS->Kills; PS->MatchScore+=100; PS->TitanCharge=FMath::Min(100.f,PS->TitanCharge+15.f); }
 }
 Dead->UnPossess(); Victim->SetLifeSpan(4.f);
 TWeakObjectPtr<AController> Weak(Dead); const FGuid RoundId=GS->MatchId; FTimerHandle H;
 GetWorldTimerManager().SetTimer(H,FTimerDelegate::CreateWeakLambda(this,[this,Weak,RoundId](){ if(GetGameState<AIDGameState>()->MatchId!=RoundId) return; if(Weak.IsValid()){ if(AIDPlayerState* PS=Weak->GetPlayerState<AIDPlayerState>()) PS->DeployReadyTime=GetWorld()->GetTimeSeconds(); if(Cast<AIDBotController>(Weak.Get())) RestartPlayer(Weak.Get()); } }),5.f,false);
}
void AIDGameMode::RoundTick(){
 AIDGameState* GS=GetGameState<AIDGameState>(); if(!GS || GS->bMatchEnded) return;
 const int32 SecondsBeforeTick=GS->RemainingSeconds;
 if(GS->Mode!=EIDMatchMode::TeamDeathmatch) for(int32 B=0;B<5;++B){ int32 Present[2]={0,0};
 for(TActorIterator<AIDRobot> I(GetWorld());I;++I) if(I->IsAlive() && FVector::DistSquared2D(I->GetActorLocation(),BeaconLocation(B))<FMath::Square(650.f)) ++Present[FMath::Clamp(I->TeamId,0,1)];
 GS->BeaconContested[B]=Present[0]>0 && Present[1]>0;
 const auto Captured=IDMatchRules::Capture(GS->BeaconProgress[B],GS->BeaconOwners[B],Present[0],Present[1],.2f);
 GS->BeaconProgress[B]=Captured.Progress; GS->BeaconOwners[B]=Captured.Owner;
 }
 int32 Blue=0,Red=0;
 for(int32 B=0;B<5;++B) if(IDMatchRules::BeaconScores(GS->BeaconOwners[B],GS->BeaconContested[B])){ Blue+=GS->BeaconOwners[B]==0; Red+=GS->BeaconOwners[B]==1; }
 if(GS->Mode==EIDMatchMode::TimedHold){
 GS->BlueHoldSeconds=IDMatchRules::HeldScore(GS->BlueHoldSeconds,Blue,SecondsBeforeTick);
 GS->RedHoldSeconds=IDMatchRules::HeldScore(GS->RedHoldSeconds,Red,SecondsBeforeTick);
 }else if(GS->Mode==EIDMatchMode::Domination || GS->Mode==EIDMatchMode::BeaconRush){
  // IronDawn prototype tuning: owned beacons drain 2 tickets/s, including contested owned beacons.
  int32 Owned[2]={0,0}; for(int32 Owner:GS->BeaconOwners) if(Owner>=0 && Owner<=1) ++Owned[Owner];
  GS->BlueTickets=IDMatchRules::DrainTickets(GS->BlueTickets,Owned[1]); GS->RedTickets=IDMatchRules::DrainTickets(GS->RedTickets,Owned[0]);
 }
 for(TActorIterator<AController> I(GetWorld());I;++I) if(I->GetPawn()) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()) if(!PS->bTitanDeployed) PS->TitanCharge=FMath::Min(100.f,PS->TitanCharge+1.f);
 GS->RemainingSeconds=FMath::Max(0,SecondsBeforeTick-1);
 const bool TDM=GS->Mode==EIDMatchMode::TeamDeathmatch;
 const int32 Winner=IDMatchRules::Resolve(static_cast<IDMatchRules::Mode>(GS->Mode),GS->RemainingSeconds,TDM?GS->BlueKills:GS->BlueHoldSeconds,TDM?GS->RedKills:GS->RedHoldSeconds,GS->BlueTickets,GS->RedTickets,!bRoundStarted || TeamAvailable(0),!bRoundStarted || TeamAvailable(1));
 if(Winner!=-2) FinishRound(Winner);
}

bool AIDGameMode::TeamAvailable(int32 Team) const {
 for(TActorIterator<AController> I(GetWorld());I;++I) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()) if(PS->TeamId==Team){
  if(const AIDRobot* R=Cast<AIDRobot>(I->GetPawn())) if(R->IsAlive()) return true;
  for(const auto& S:PS->Roster) if(!S.bSpent && (S.SlotId!=5 || PS->TitanCharge>=100.f)) return true;
 }
 return false;
}
void AIDGameMode::FinishRound(int32 Winner){
 AIDGameState* GS=GetGameState<AIDGameState>(); if(!GS || GS->bMatchEnded) return;
 GS->WinningTeam=Winner; GS->bMatchEnded=true; if(!GS->bCustomMatch) ++GS->ResultSerial; GS->ForceNetUpdate();
}
bool AIDGameMode::ConfigureMatch(EIDMatchMode Mode,bool bCustom,int32 Duration){
 if(!HasAuthority() || bRoundStarted || static_cast<uint8>(Mode)>3 || Duration<1 || Duration>3600) return false;
 AIDGameState* GS=GetGameState<AIDGameState>(); if(!GS) return false;
 GS->Mode=Mode; GS->bCustomMatch=bCustom; RoundDuration=Duration; GS->RemainingSeconds=Duration; return true;
}
void AIDGameMode::ResetRound(){
 if(!HasAuthority()) return; AIDGameState* GS=GetGameState<AIDGameState>(); if(!GS) return;
 Disconnected.Empty(); bRoundStarted=false;
 FTimerHandle Refill; GetWorldTimerManager().SetTimer(Refill,this,&AIDGameMode::FillBots,.1f,false);
 GS->MatchId=FGuid::NewGuid(); GS->ResultSerial=0; GS->bMatchEnded=false; GS->WinningTeam=-1; GS->RemainingSeconds=RoundDuration;
 GS->BlueHoldSeconds=GS->RedHoldSeconds=GS->BlueKills=GS->RedKills=0; GS->BlueTickets=GS->RedTickets=1000;
 GS->BeaconOwners.Init(-1,5); GS->BeaconProgress.Init(0.f,5); GS->BeaconContested.Init(false,5);
 for(TActorIterator<AController> I(GetWorld());I;++I) if(AIDPlayerState* PS=I->GetPlayerState<AIDPlayerState>()){
  if(APawn* P=I->GetPawn()){ I->UnPossess(); P->Destroy(); }
  for(auto& Slot:PS->Roster) Slot.bSpent=false;
  PS->TitanCharge=0.f; PS->bTitanDeployed=false; PS->DeployReadyTime=0.f; PS->Kills=PS->Deaths=PS->MatchScore=0;
 }
}
