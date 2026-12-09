#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFramework/SaveGame.h"
#include "IDTasks.generated.h"
USTRUCT(BlueprintType) struct IRONDAWN_API FIDTaskEntry { GENERATED_BODY() UPROPERTY() FString Id; UPROPERTY() FText Title; UPROPERTY() int32 Goal=1; UPROPERTY() int32 Progress=0; UPROPERTY() int32 CreditsReward=0; UPROPERTY() int32 CoreReward=0; UPROPERTY() bool bClaimed=false; };
USTRUCT(BlueprintType) struct IRONDAWN_API FIDCampaignMilestone { GENERATED_BODY() UPROPERTY() int32 Score=0; UPROPERTY() int32 CreditsReward=0; UPROPERTY() int32 CoreReward=0; UPROPERTY() bool bClaimed=false; };
UCLASS() class IRONDAWN_API UIDTasksSave : public USaveGame { GENERATED_BODY() public: UPROPERTY() int32 SaveVersion=1; UPROPERTY() FDateTime DayUtc; UPROPERTY() TArray<FIDTaskEntry> Tasks; UPROPERTY() int32 CampaignScore=0; UPROPERTY() TArray<FIDCampaignMilestone> Milestones; UPROPERTY() FDateTime CampaignEndUtc; };
UCLASS() class IRONDAWN_API UIDTasks : public UGameInstanceSubsystem { GENERATED_BODY() public:
 virtual void Initialize(FSubsystemCollectionBase&) override; virtual void Deinitialize() override;
 const TArray<FIDTaskEntry>& GetTasks() const { return Tasks; } const TArray<FIDCampaignMilestone>& GetCampaignMilestones() const { return Milestones; }
 int32 GetClaimableCount() const; bool OnMatchAwarded(bool bWon,int32 Kills); bool ClaimTask(int32 Index); bool ClaimCampaignMilestone(int32 Index); int32 GetCampaignScore() const { return CampaignScore; }
 void SetTimeSource(TFunction<FDateTime()> Source); void ResetForTests(); FString SaveSlotName=TEXT("IronDawnTasks_v1");
private: TFunction<FDateTime()> TimeSource; TArray<FIDTaskEntry> Tasks; TArray<FIDCampaignMilestone> Milestones; FDateTime DayUtc,CampaignEndUtc; int32 CampaignScore=0; TSet<FString> AwardedMatches; void Load(); void Save(); void ResetDaily(FDateTime Day); void BuildDefaults();
};
