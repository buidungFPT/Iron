#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "IDRanking.generated.h"
USTRUCT(BlueprintType) struct FIDRankEntry { GENERATED_BODY() UPROPERTY(BlueprintReadOnly) FString Name; UPROPERTY(BlueprintReadOnly) int32 Trophies=0; };
UCLASS() class IRONDAWN_API UIDRanking : public UGameInstanceSubsystem { GENERATED_BODY() public: UFUNCTION(BlueprintCallable) void OnMatchAwarded(bool bWon,int32 Kills); UFUNCTION(BlueprintPure) int32 GetTrophies() const{return Trophies;} UFUNCTION(BlueprintPure) FString GetRankName() const; UFUNCTION(BlueprintPure) const TArray<FIDRankEntry>& GetLocalBoard() const{return Board;} UFUNCTION(BlueprintPure) FString GetOnlineStatus() const{return TEXT("Bảng xếp hạng online cần server");} private: int32 Trophies=0; TArray<FIDRankEntry> Board; };
