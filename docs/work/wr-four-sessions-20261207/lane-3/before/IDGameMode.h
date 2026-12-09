#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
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
 static FVector BeaconLocation(int32 Index);
private:
 FTimerHandle RoundTimer;
 void RoundTick();
 void CreateArena();
 void FillBots();

};
