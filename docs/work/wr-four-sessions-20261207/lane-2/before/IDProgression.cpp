#include "IDProgression.h"
#include "Kismet/GameplayStatics.h"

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
    Data->PilotName = Data->PilotName.TrimStartAndEnd().Left(24);
    for (TCHAR C : Data->PilotName) if (FChar::IsControl(C)) { Data->PilotName.Empty(); break; }
    Data->Credits = FMath::Clamp(Data->Credits, 0, MaxCredits);
    Data->Experience = FMath::Clamp(Data->Experience, 0, MaxExperience);
    Data->SelectedSlot = FMath::Clamp(Data->SelectedSlot, 0, SlotCount - 1);
    const int32 ExistingLevels = Data->RobotLevels.Num();
    const int32 ExistingArchetypes = Data->Archetypes.Num();
    Data->RobotLevels.SetNum(SlotCount);
    Data->Archetypes.SetNum(SlotCount);
    for (int32 Slot = 0; Slot < SlotCount; ++Slot)
    {
        Data->RobotLevels[Slot] = Slot < ExistingLevels ? FMath::Clamp(Data->RobotLevels[Slot], 1, MaxRobotLevel) : 1;
        Data->Archetypes[Slot] = Slot < ExistingArchetypes ? FMath::Clamp(Data->Archetypes[Slot], 0, 2) : Slot % 3;
    }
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
}

bool UIDProgression::EquipRobot(int32 Slot, int32 Archetype)
{
    if (!IsValidSlot(Slot) || Archetype < 0 || Archetype > 2) return false;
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
