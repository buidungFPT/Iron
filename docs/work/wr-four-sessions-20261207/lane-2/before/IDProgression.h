#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFramework/SaveGame.h"
#include "IDProgression.generated.h"

// Local prototype progression only; never trust this save as a multiplayer economy.
UCLASS()
class IRONDAWN_API UIDProgressionSave : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) FString PilotName;
    UPROPERTY(SaveGame) int32 Credits = 2500;
    UPROPERTY(SaveGame) int32 Experience = 0;
    UPROPERTY(SaveGame) int32 SelectedSlot = 0;
    UPROPERTY(SaveGame) TArray<int32> RobotLevels;
    UPROPERTY(SaveGame) TArray<int32> Archetypes;
};

UCLASS()
class IRONDAWN_API UIDProgression : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    UFUNCTION(BlueprintPure) FString GetPilotName() const;
    UFUNCTION(BlueprintCallable) bool SetPilotName(const FString& Name);
    UFUNCTION(BlueprintPure) int32 GetCredits() const;
    UFUNCTION(BlueprintPure) int32 GetLevel() const;
    UFUNCTION(BlueprintPure) int32 GetRobotLevel(int32 Slot) const;
    UFUNCTION(BlueprintCallable) bool UpgradeRobot(int32 Slot);
    UFUNCTION(BlueprintCallable) void AwardMatch(bool bWon, int32 Kills);
    UFUNCTION(BlueprintCallable) void Save();
    UFUNCTION(BlueprintCallable) bool EquipRobot(int32 Slot, int32 Archetype);
    UFUNCTION(BlueprintPure) int32 GetEquippedRobot(int32 Slot) const;
    UFUNCTION(BlueprintPure) int32 GetSelectedSlot() const;
    UFUNCTION(BlueprintCallable) bool SelectSlot(int32 Slot);
private:
    friend class FIDFrontEndDeploymentTest;
    friend class FIDProgressionRulesTest;
    friend class FIDProgressionPersistenceTest;
    void LoadProgress();
    bool IsValidSlot(int32 Slot) const;
    UPROPERTY() TObjectPtr<UIDProgressionSave> Data;
    FString SaveSlotName = TEXT("IronDawnProgression_v1");
};
