#include "IDGameState.h"
#include "Net/UnrealNetwork.h"
AIDGameState::AIDGameState(){ BeaconOwners.Init(-1,5); BeaconProgress.Init(0.f,5); BeaconContested.Init(false,5); }
void AIDPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const { Super::GetLifetimeReplicatedProps(OutLifetimeProps); DOREPLIFETIME(AIDPlayerState,Roster); DOREPLIFETIME(AIDPlayerState,TitanCharge); DOREPLIFETIME(AIDPlayerState,bTitanDeployed); DOREPLIFETIME(AIDPlayerState,DeployReadyTime); DOREPLIFETIME(AIDPlayerState,TeamId); DOREPLIFETIME(AIDPlayerState,Kills); DOREPLIFETIME(AIDPlayerState,Deaths); DOREPLIFETIME(AIDPlayerState,MatchScore); }
void AIDGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const { Super::GetLifetimeReplicatedProps(OutLifetimeProps); DOREPLIFETIME(AIDGameState,Mode); DOREPLIFETIME(AIDGameState,bCustomMatch); DOREPLIFETIME(AIDGameState,MatchId); DOREPLIFETIME(AIDGameState,ResultSerial); DOREPLIFETIME(AIDGameState,BlueKills); DOREPLIFETIME(AIDGameState,RedKills); DOREPLIFETIME(AIDGameState,RemainingSeconds); DOREPLIFETIME(AIDGameState,BlueHoldSeconds); DOREPLIFETIME(AIDGameState,RedHoldSeconds); DOREPLIFETIME(AIDGameState,BeaconContested); DOREPLIFETIME(AIDGameState,BlueTickets); DOREPLIFETIME(AIDGameState,RedTickets); DOREPLIFETIME(AIDGameState,bMatchEnded); DOREPLIFETIME(AIDGameState,WinningTeam); DOREPLIFETIME(AIDGameState,BeaconOwners); DOREPLIFETIME(AIDGameState,BeaconProgress); }

#include "IDArena.h"
void AIDGameState::BeginPlay(){ Super::BeginPlay(); IDBuildArena(GetWorld()); }
