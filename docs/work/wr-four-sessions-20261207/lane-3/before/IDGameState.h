#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "IDGameState.generated.h"
UCLASS()
class IRONDAWN_API AIDPlayerState : public APlayerState {
 GENERATED_BODY()
public:
 UPROPERTY(Replicated, BlueprintReadOnly) int32 TeamId=0;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 Kills=0;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 Deaths=0;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 MatchScore=0;
 virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
UCLASS()
class IRONDAWN_API AIDGameState : public AGameStateBase {
 GENERATED_BODY()
public:
 AIDGameState();
 virtual void BeginPlay() override;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 RemainingSeconds=600;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 BlueHoldSeconds=0;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 RedHoldSeconds=0;
 UPROPERTY(Replicated, BlueprintReadOnly) TArray<bool> BeaconContested;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 BlueTickets=1000;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 RedTickets=1000;
 UPROPERTY(Replicated, BlueprintReadOnly) bool bMatchEnded=false;
 UPROPERTY(Replicated, BlueprintReadOnly) int32 WinningTeam=-1;
 UPROPERTY(Replicated, BlueprintReadOnly) TArray<int32> BeaconOwners;
 UPROPERTY(Replicated, BlueprintReadOnly) TArray<float> BeaconProgress;
 virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
