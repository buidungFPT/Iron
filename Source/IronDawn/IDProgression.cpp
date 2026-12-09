#include "IDProgression.h"
#include "Kismet/GameplayStatics.h"
#include "IDWeaponCatalog.h"

namespace
{
    constexpr int32 SlotCount = 5;
    constexpr int32 MaxRobotLevel = 12;
    constexpr int32 MaxCredits = 1000000000;
    constexpr int32 MaxExperience = 99000;
}

void UIDProgression::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    LoadProgress();
}

void UIDProgression::Deinitialize()
{
    Save();
    Super::Deinitialize();
}

void UIDProgression::LoadProgress()
{
    Data = Cast<UIDProgressionSave>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0));
    if (!Data)
    {
        Data = NewObject<UIDProgressionSave>(this);
    }
    if (Data->SaveVersion > 2)
    {
        UE_LOG(LogTemp, Warning, TEXT("IronDawn: newer local save version; refusing to overwrite."));
        Data = nullptr;
        return;
    }
    Data->PilotName = Data->PilotName.TrimStartAndEnd().Left(24);
    for (TCHAR C : Data->PilotName) if (FChar::IsControl(C)) { Data->PilotName.Empty(); break; }
    Data->Credits = FMath::Clamp(Data->Credits, 0, MaxCredits);
    Data->Core = FMath::Clamp(Data->Core, 0, MaxCredits);
    Data->Token = FMath::Clamp(Data->Token, 0, MaxCredits);
    Data->Experience = FMath::Clamp(Data->Experience, 0, MaxExperience);
    Data->SelectedSlot = FMath::Clamp(Data->SelectedSlot, 0, SlotCount - 1);
    const int32 ExistingLevels = Data->RobotLevels.Num();
    const int32 ExistingArchetypes = Data->Archetypes.Num();
    Data->RobotLevels.SetNum(SlotCount);
    Data->Archetypes.SetNum(SlotCount);
    for (int32 Slot = 0; Slot < SlotCount; ++Slot)
    {
        Data->RobotLevels[Slot] = Slot < ExistingLevels ? FMath::Clamp(Data->RobotLevels[Slot], 1, MaxRobotLevel) : 1;
        Data->Archetypes[Slot] = Slot < ExistingArchetypes ? (Data->Archetypes[Slot] == INDEX_NONE ? INDEX_NONE : FMath::Clamp(Data->Archetypes[Slot], 0, 2)) : (Slot < 3 ? Slot : INDEX_NONE);
    }
    Data->OwnedArchetypes.RemoveAll([](int32 A) { return A < 0 || A > 2; });
    for (int32 Slot = 0; Slot < ExistingArchetypes && Slot < Data->Archetypes.Num(); ++Slot)
        if (Data->Archetypes[Slot] != INDEX_NONE) Data->OwnedArchetypes.AddUnique(Data->Archetypes[Slot]);
    for (int32 A = 0; A < 3 && ExistingArchetypes == 0; ++A) Data->OwnedArchetypes.AddUnique(A);
    MigrateInventory();
    Save();
}

bool UIDProgression::IsValidSlot(int32 Slot) const
{
    return Data && Slot >= 0 && Slot < SlotCount;
}

FString UIDProgression::GetPilotName() const { return Data ? Data->PilotName : FString(); }

bool UIDProgression::SetPilotName(const FString& Name)
{
    const FString Clean = Name.TrimStartAndEnd();
    if (!Data || Clean.IsEmpty() || Clean.Len() > 24) return false;
    for (TCHAR C : Clean) if (FChar::IsControl(C)) return false;
    Data->PilotName = Clean;
    Save();
    return true;
}

int32 UIDProgression::GetCredits() const { return Data ? Data->Credits : 2500; }
int32 UIDProgression::GetBalance(EIDCurrency Currency) const
{
    if (!Data) return Currency == EIDCurrency::Credits ? 2500 : 0;
    return Currency == EIDCurrency::Credits ? Data->Credits : Currency == EIDCurrency::Core ? Data->Core : Data->Token;
}
bool UIDProgression::IsTokenUnlocked() const { return GetLevel() >= 10; }
bool UIDProgression::CanAfford(EIDCurrency Currency, int32 Amount) const
{
    return Amount >= 0 && (Currency != EIDCurrency::Token || IsTokenUnlocked()) && GetBalance(Currency) >= Amount;
}
bool UIDProgression::Spend(EIDCurrency Currency, int32 Amount)
{
    if (!CanAfford(Currency, Amount) || Amount == 0) return Amount == 0;
    int32& Balance = Currency == EIDCurrency::Credits ? Data->Credits : Currency == EIDCurrency::Core ? Data->Core : Data->Token;
    Balance -= Amount; Save(); OnWalletChanged.Broadcast(); return true;
}
void UIDProgression::Grant(EIDCurrency Currency, int32 Amount)
{
    if (!Data || Amount <= 0) return;
    int32& Balance = Currency == EIDCurrency::Credits ? Data->Credits : Currency == EIDCurrency::Core ? Data->Core : Data->Token;
    Balance = FMath::Clamp<int64>(static_cast<int64>(Balance) + Amount, 0, MaxCredits);
    Save(); OnWalletChanged.Broadcast();
}
bool UIDProgression::OwnsRobot(int32 Archetype) const { return Data && Data->OwnedArchetypes.Contains(Archetype); }
bool UIDProgression::GrantRobot(int32 Archetype)
{
    if (!Data || Archetype < 0 || Archetype > 2 || OwnsRobot(Archetype)) return false;
    Data->OwnedArchetypes.Add(Archetype); Save(); return true;
}
float UIDProgression::GetXPProgress() const
{
    if (!Data) return 0.f;
    return static_cast<float>(Data->Experience % 1000) / 1000.f;
}
int32 UIDProgression::GetLevel() const { return Data ? 1 + Data->Experience / 1000 : 1; }
int32 UIDProgression::GetRobotLevel(int32 Slot) const { return IsValidSlot(Slot) ? Data->RobotLevels[Slot] : 0; }
int32 UIDProgression::GetEquippedRobot(int32 Slot) const { return IsValidSlot(Slot) ? Data->Archetypes[Slot] : INDEX_NONE; }
int32 UIDProgression::GetSelectedSlot() const { return Data ? Data->SelectedSlot : 0; }

bool UIDProgression::UpgradeRobot(int32 Slot)
{
    if (!IsValidSlot(Slot) || Data->RobotLevels[Slot] >= MaxRobotLevel) return false;
    const int32 Cost = 250 * Data->RobotLevels[Slot];
    if (Data->Credits < Cost) return false;
    Data->Credits -= Cost;
    ++Data->RobotLevels[Slot];
    Save();
    return true;
}

void UIDProgression::AwardMatch(bool bWon, int32 Kills)
{
    if (!Data) return;
    const int32 SafeKills = FMath::Clamp(Kills, 0, 100);
    Data->Credits = FMath::Min(MaxCredits, Data->Credits + (bWon ? 500 : 250) + SafeKills * 75);
    Data->Experience = FMath::Min(MaxExperience, Data->Experience + (bWon ? 200 : 100) + SafeKills * 10);
    Save();
    OnMatchAwarded.Broadcast(bWon, SafeKills);
}

bool UIDProgression::EquipRobot(int32 Slot, int32 Archetype)
{
    if (!IsValidSlot(Slot) || (Archetype != INDEX_NONE && !OwnsRobot(Archetype))) return false;
    if (Archetype == INDEX_NONE) { Data->Archetypes[Slot] = INDEX_NONE; Data->Loadouts[Slot].Weapons.Empty(); Save(); return true; }
    // Legacy API changes chassis but keeps slot progression. Restore compatible owned weapons.
    const int32 WeaponId = Archetype == 0 ? 30 : Archetype == 1 ? 0 : 60;
    if (Data->Archetypes[Slot] != Archetype)
    {
        Data->Loadouts[Slot].Weapons.Empty();
        for (int32 H = 0; H < 2; ++H)
        {
            FGuid Available;
            for (const auto& Item : Data->Inventory)
            {
                if (Item.Kind != EIDInventoryKind::Weapon || Item.DefinitionId != WeaponId) continue;
                bool bUsed = false;
                for (const auto& L : Data->Loadouts) if (L.Weapons.Contains(Item.InstanceId)) { bUsed = true; break; }
                if (!bUsed) { Available = Item.InstanceId; break; }
            }
            Data->Loadouts[Slot].Weapons.Add(Available.IsValid() ? Available : AddItem(EIDInventoryKind::Weapon, WeaponId));
        }
    }
    Data->Archetypes[Slot] = Archetype;
    Save();
    return true;
}

bool UIDProgression::SelectSlot(int32 Slot)
{
    if (!IsValidSlot(Slot)) return false;
    Data->SelectedSlot = Slot;
    Save();
    return true;
}

void UIDProgression::Save()
{
    if (Data && !UGameplayStatics::SaveGameToSlot(Data, SaveSlotName, 0))
    {
        UE_LOG(LogTemp, Warning, TEXT("IronDawn: could not save local hangar progression."));
    }
}
