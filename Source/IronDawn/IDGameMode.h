#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IDGameState.h"
#include "IDGameMode.generated.h"
class AIDRobot;
UCLASS()
class IRONDAWN_API AIDGameMode : public AGameModeBase {
 GENERATED_BODY()
public:
 AIDGameMode();
 virtual void BeginPlay() override;
 virtual void PostLogin(APlayerController* NewPlayer) override;
 virtual void Logout(AController* Exiting) override;
 virtual void PreLogin(const FString& Options,const FString& Address,const FUniqueNetIdRepl& UniqueId,FString& ErrorMessage) override;
 virtual void RestartPlayer(AController* NewPlayer) override;
 void HandleRobotDestroyed(AIDRobot* Victim,AController* Killer);
 bool RequestDeployment(AController* Controller,int32 SlotId,int32 BeaconIndex=-1);
 bool RegisterRoster(AController* Controller,const TArray<FIDMatchRosterSlot>& Slots);
 bool ConfigureMatch(EIDMatchMode Mode,bool bCustom=false,int32 Duration=600);
 void ResetRound();
 static FVector BeaconLocation(int32 Index);
private:
 struct FDisconnectedRoster {
  TArray<FIDMatchRosterSlot> Slots;
  float Charge=0.f;
  bool TitanUsed=false;
  int32 Team=0, Kills=0, Deaths=0, Score=0;
  float ReadyTime=0.f;
 };
 TMap<FString,FDisconnectedRoster> Disconnected;
 int32 RoundDuration=600;
 bool bRoundStarted=false;
 FTimerHandle RoundTimer;
 void EnsureRoster(AController* Controller);
 void FinishRound(int32 Winner);
 bool TeamAvailable(int32 Team) const;
 void RoundTick();
 void CreateArena();
 void FillBots();

};
