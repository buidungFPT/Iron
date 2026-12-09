#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFramework/SaveGame.h"
#include "IDInventoryTypes.h"
#include "IDProgression.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnWalletChanged);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnMatchAwarded, bool, int32);

// Local prototype progression only; never trust this save as a multiplayer economy.
UCLASS()
class IRONDAWN_API UIDProgressionSave : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) int32 SaveVersion = 1;
    UPROPERTY(SaveGame) TArray<FIDInventoryItem> Inventory;
    UPROPERTY(SaveGame) TArray<FIDLoadoutRecord> Loadouts;
    UPROPERTY(SaveGame) TArray<FString> ClaimedRewards;
    UPROPERTY(SaveGame) TMap<int32, int32> Components;
    UPROPERTY(SaveGame) int32 LocalMatches = 0;
    UPROPERTY(SaveGame) bool bLocalTaskClaimed = false;
    UPROPERTY(SaveGame) FString PilotName;
    UPROPERTY(SaveGame) int32 Credits = 2500;
    UPROPERTY(SaveGame) int32 Core = 0;
    UPROPERTY(SaveGame) int32 Token = 0;
    UPROPERTY(SaveGame) int32 Experience = 0;
    UPROPERTY(SaveGame) int32 SelectedSlot = 0;
    UPROPERTY(SaveGame) TArray<int32> RobotLevels;
    UPROPERTY(SaveGame) TArray<int32> Archetypes;
    UPROPERTY(SaveGame) TArray<int32> OwnedArchetypes;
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
    int32 GetBalance(EIDCurrency Currency) const;
    bool CanAfford(EIDCurrency Currency, int32 Amount) const;
    bool Spend(EIDCurrency Currency, int32 Amount);
    void Grant(EIDCurrency Currency, int32 Amount);
    bool IsTokenUnlocked() const;
    bool OwnsRobot(int32 Archetype) const;
    bool GrantRobot(int32 Archetype);
    float GetXPProgress() const;
    FOnWalletChanged OnWalletChanged;
    FOnMatchAwarded OnMatchAwarded;
    UFUNCTION(BlueprintPure) int32 GetLevel() const;
    UFUNCTION(BlueprintPure) int32 GetRobotLevel(int32 Slot) const;
    UFUNCTION(BlueprintCallable) bool UpgradeRobot(int32 Slot);
    UFUNCTION(BlueprintCallable) void AwardMatch(bool bWon, int32 Kills);
    UFUNCTION(BlueprintCallable) void Save();
    UFUNCTION(BlueprintCallable) bool EquipRobot(int32 Slot, int32 Archetype);
    UFUNCTION(BlueprintPure) int32 GetEquippedRobot(int32 Slot) const;
    UFUNCTION(BlueprintPure) int32 GetSelectedSlot() const;
    UFUNCTION(BlueprintCallable) bool SelectSlot(int32 Slot);
    const TArray<FIDInventoryItem>& GetInventory() const;
    bool GetLoadout(int32 Slot, FIDLoadoutRecord& Out) const;
    bool GetCombatBuild(int32 Slot, FIDLoadoutSnapshot& Out) const;
    bool EquipWeapon(int32 Slot, int32 Hardpoint, FGuid InstanceId);
    bool UpgradeWeapon(FGuid InstanceId);
    bool EquipSupport(int32 Slot, EIDInventoryKind Kind, FGuid InstanceId);
    bool UpgradeSupport(FGuid InstanceId);
    bool RecruitSupport(EIDInventoryKind Kind, int32 DefinitionId);
    bool TrainPilotSkill(FGuid InstanceId, int32 Skill);
    bool UpgradeSpecialization(int32 Slot, int32 Branch);
    bool SelectSpecialization(int32 Slot, int32 Branch, int32 ActiveModule = 0);
    bool AwardMatchOnce(const FString& MatchId, bool bWon, int32 Kills);
    bool ProduceComponents(int32 WeaponId);
    bool CraftWeapon(int32 WeaponId);
    int32 GetComponents(int32 WeaponId) const;
    bool ClaimLocalTask();
private:
    friend class FIDProgressionInventoryTest;
    void MigrateInventory();
    FGuid AddItem(EIDInventoryKind Kind, int32 DefinitionId);
    FIDInventoryItem* FindItem(FGuid Id);
    const FIDInventoryItem* FindItem(FGuid Id) const;
    bool UpgradeItem(FGuid Id, bool bWeapon);
    friend class FIDFrontEndDeploymentTest;
    friend class FIDHangarDisplayTest;
    friend class FIDProgressionRulesTest;
    friend class FIDProgressionWalletTest;
    friend class FIDProgressionPersistenceTest;
    void LoadProgress();
    bool IsValidSlot(int32 Slot) const;
    UPROPERTY() TObjectPtr<UIDProgressionSave> Data;
    FString SaveSlotName = TEXT("IronDawnProgression_v1");
};
