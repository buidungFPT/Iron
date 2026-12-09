#include "IDProgression.h"
#include "IDWeaponCatalog.h"

namespace
{
// All costs, unlock counts and bonuses in this file are IronDawn local design.
bool ValidDefinition(EIDInventoryKind Kind, int32 Id)
{
    if (Kind == EIDInventoryKind::Weapon) return IDWeaponCatalog::IsValid(Id) && IDWeaponCatalog::CanEquip(Id, false);
    return static_cast<uint8>(Kind) <= static_cast<uint8>(EIDInventoryKind::Turret) && Id >= 0 && Id < 2;
}
EIDWeaponMount MountFor(int32 Archetype)
{
    return Archetype == 0 ? EIDWeaponMount::Medium : Archetype == 1 ? EIDWeaponMount::Light : EIDWeaponMount::Heavy;
}
}

const TArray<FIDInventoryItem>& UIDProgression::GetInventory() const
{
    static const TArray<FIDInventoryItem> Empty;
    return Data ? Data->Inventory : Empty;
}
const FIDInventoryItem* UIDProgression::FindItem(FGuid Id) const
{
    return Data ? Data->Inventory.FindByPredicate([Id](const FIDInventoryItem& I) { return I.InstanceId == Id; }) : nullptr;
}
FIDInventoryItem* UIDProgression::FindItem(FGuid Id)
{
    return Data ? Data->Inventory.FindByPredicate([Id](const FIDInventoryItem& I) { return I.InstanceId == Id; }) : nullptr;
}
FGuid UIDProgression::AddItem(EIDInventoryKind Kind, int32 DefinitionId)
{
    FIDInventoryItem Item;
    Item.InstanceId = FGuid::NewGuid(); Item.Kind = Kind; Item.DefinitionId = DefinitionId;
    Data->Inventory.Add(Item);
    return Item.InstanceId;
}
void UIDProgression::MigrateInventory()
{
    const bool bLegacy = Data->SaveVersion < 2;
    TSet<FGuid> Ids;
    Data->Inventory.RemoveAll([&Ids](FIDInventoryItem& I)
    {
        if (!ValidDefinition(I.Kind, I.DefinitionId) || !I.InstanceId.IsValid() || Ids.Contains(I.InstanceId)) return true;
        Ids.Add(I.InstanceId);
        I.Level = FMath::Clamp(I.Level, 1, 12);
        I.Skill = I.Kind == EIDInventoryKind::Pilot ? FMath::Clamp(I.Skill, 0, 3) : 0;
        return false;
    });
    Data->Loadouts.SetNum(5);
    TSet<FGuid> Slots, Robots, Equipped;
    for (int32 Slot = 0; Slot < 5; ++Slot)
    {
        FIDLoadoutRecord& L = Data->Loadouts[Slot];
        if (!L.SlotId.IsValid() || Slots.Contains(L.SlotId)) L.SlotId = FGuid::NewGuid();
        if (!L.RobotId.IsValid() || Robots.Contains(L.RobotId)) L.RobotId = FGuid::NewGuid();
        Slots.Add(L.SlotId); Robots.Add(L.RobotId);
        if (Data->Archetypes[Slot] == INDEX_NONE)
        {
            L.Weapons.Empty();
            L.Pilot.Invalidate(); L.Drone.Invalidate(); L.Mothership.Invalidate(); L.Turret.Invalidate();
            continue;
        }
        L.Weapons.SetNum(2);
        for (FGuid& Id : L.Weapons)
        {
            const FIDInventoryItem* I = FindItem(Id);
            if (!I || I->Kind != EIDInventoryKind::Weapon || Equipped.Contains(Id) || IDWeaponCatalog::Get(I->DefinitionId).Mount != MountFor(Data->Archetypes[Slot]))
                Id = AddItem(EIDInventoryKind::Weapon, Data->Archetypes[Slot] == 0 ? 30 : Data->Archetypes[Slot] == 1 ? 0 : 60);
            Equipped.Add(Id);
        }
        FGuid* Supports[] = { &L.Pilot, &L.Drone, &L.Mothership, &L.Turret };
        for (int32 K = 0; K < 4; ++K)
        {
            FGuid& Id = *Supports[K];
            const auto Kind = static_cast<EIDInventoryKind>(K + 1);
            if (bLegacy) Id = AddItem(Kind, 0);
            const FIDInventoryItem* I = FindItem(Id);
            if (!I || I->Kind != Kind || Equipped.Contains(Id)) Id.Invalidate();
            if (Id.IsValid()) Equipped.Add(Id);
        }
        if (!L.Mothership.IsValid()) L.Turret.Invalidate();
        L.BasicCells = FMath::Clamp(L.BasicCells, 0, 4);
        L.AttackCells = FMath::Clamp(L.AttackCells, 0, 5);
        L.DefenseCells = FMath::Clamp(L.DefenseCells, 0, 5);
        L.Specialization = L.BasicCells == 4 ? FMath::Clamp(L.Specialization, 0, 2) : 0;
        L.ActiveModule = FMath::Clamp(L.ActiveModule, 0, 1);
    }
    for (auto It = Data->Components.CreateIterator(); It; ++It)
    {
        if (!ValidDefinition(EIDInventoryKind::Weapon, It.Key())) It.RemoveCurrent();
        else It.Value() = FMath::Clamp(It.Value(), 0, 1000000);
    }
    Data->LocalMatches = FMath::Clamp(Data->LocalMatches, 0, 1000000);
    Data->SaveVersion = 2;
}
bool UIDProgression::GetLoadout(int32 Slot, FIDLoadoutRecord& Out) const
{
    if (!IsValidSlot(Slot) || !Data->Loadouts.IsValidIndex(Slot)) return false;
    Out = Data->Loadouts[Slot]; return true;
}
bool UIDProgression::GetCombatBuild(int32 Slot, FIDLoadoutSnapshot& Out) const
{
    FIDLoadoutRecord L;
    if (!GetLoadout(Slot, L) || GetEquippedRobot(Slot) == INDEX_NONE || L.Weapons.Num() != 2) return false;
    FIDLoadoutSnapshot B;
    B.SlotId = L.SlotId; B.RobotId = L.RobotId;
    B.Archetype = GetEquippedRobot(Slot); B.RobotLevel = GetRobotLevel(Slot);
    B.HealthScale = 1.f + .05f * (B.RobotLevel - 1) + .01f * FMath::Min(L.BasicCells, 2);
    B.DamageScale = 1.f + .01f * L.BasicCells;
    // Unselected branches retain permanent bonuses; only selected passive cells apply.
    B.DamageScale += .01f * L.AttackCells + (L.Specialization == 1 ? .02f * L.AttackCells : 0.f);
    B.HealthScale += .01f * L.DefenseCells + (L.Specialization == 2 ? .02f * L.DefenseCells : 0.f);
    if (L.BasicCells == 4) { B.ActiveModule = L.ActiveModule; B.RepairFraction = L.ActiveModule == 0 ? .2f : 0.f; }
    TSet<FGuid> Seen;
    auto UniqueOwner = [&](FGuid Id)
    {
        if (Seen.Contains(Id)) return false;
        Seen.Add(Id);
        for (int32 S = 0; S < Data->Loadouts.Num(); ++S)
        {
            if (S == Slot) continue;
            const auto& Other = Data->Loadouts[S];
            if (Other.Weapons.Contains(Id) || Other.Pilot == Id || Other.Drone == Id || Other.Mothership == Id || Other.Turret == Id) return false;
        }
        return true;
    };
    for (FGuid Id : L.Weapons)
    {
        const FIDInventoryItem* I = FindItem(Id);
        if (!I || I->Kind != EIDInventoryKind::Weapon || !ValidDefinition(I->Kind, I->DefinitionId) || IDWeaponCatalog::Get(I->DefinitionId).Mount != MountFor(B.Archetype) || !UniqueOwner(Id)) return false;
        B.WeaponIds.Add(I->DefinitionId); B.WeaponLevels.Add(I->Level);
        B.WeaponDamageScales.Add(1.f + .06f * (I->Level - 1));
    }
    const FGuid Supports[] = { L.Pilot, L.Drone, L.Mothership, L.Turret };
    int32* SupportIds[] = { &B.PilotId, &B.DroneId, &B.MothershipId, &B.TurretId };
    for (int32 K = 0; K < 4; ++K)
    {
        if (!Supports[K].IsValid()) continue;
        const auto* I = FindItem(Supports[K]);
        if (!I || I->Kind != static_cast<EIDInventoryKind>(K + 1) || !ValidDefinition(I->Kind, I->DefinitionId) || !UniqueOwner(Supports[K])) return false;
        *SupportIds[K] = I->DefinitionId;
        const float Bonus = .01f * I->Level;
        if (K == 0) { if (I->Skill == 1) B.DamageScale += Bonus; if (I->Skill == 2) B.HealthScale += Bonus; if (I->Skill == 3) B.SpeedScale += Bonus; }
        if (K == 1) { if (I->DefinitionId == 0) B.DroneRepairPerSecond = .001f * I->Level; else B.DamageScale += Bonus; }
        if (K == 2) B.OrbitalRepairFraction = .15f + Bonus;
        if (K == 3) { if (!L.Mothership.IsValid()) return false; B.OrbitalRepairFraction += Bonus; }
    }
    Out = MoveTemp(B); return true;
}
bool UIDProgression::EquipWeapon(int32 Slot, int32 Hardpoint, FGuid Id)
{
    const auto* I = FindItem(Id);
    if (!IsValidSlot(Slot) || Hardpoint < 0 || Hardpoint >= 2 || !I || I->Kind != EIDInventoryKind::Weapon || IDWeaponCatalog::Get(I->DefinitionId).Mount != MountFor(GetEquippedRobot(Slot))) return false;
    auto& L = Data->Loadouts[Slot];
    if (L.Weapons[Hardpoint] == Id) return true;
    for (const auto& Other : Data->Loadouts) if (Other.Weapons.Contains(Id)) return false;
    L.Weapons[Hardpoint] = Id; Save(); return true;
}
bool UIDProgression::UpgradeItem(FGuid Id, bool bWeapon)
{
    auto* I = FindItem(Id);
    if (!I || (I->Kind == EIDInventoryKind::Weapon) != bWeapon || I->Level >= 12) return false;
    const int32 Cost = 150 * I->Level;
    if (Data->Credits < Cost) return false;
    Data->Credits -= Cost; ++I->Level; Save(); return true;
}
bool UIDProgression::UpgradeWeapon(FGuid Id) { return UpgradeItem(Id, true); }
bool UIDProgression::UpgradeSupport(FGuid Id) { return UpgradeItem(Id, false); }
bool UIDProgression::EquipSupport(int32 Slot, EIDInventoryKind Kind, FGuid Id)
{
    const auto* I = FindItem(Id);
    if (!IsValidSlot(Slot) || Kind == EIDInventoryKind::Weapon || !I || I->Kind != Kind) return false;
    auto& L = Data->Loadouts[Slot];
    if (Kind == EIDInventoryKind::Turret && !L.Mothership.IsValid()) return false;
    FGuid* Target = Kind == EIDInventoryKind::Pilot ? &L.Pilot : Kind == EIDInventoryKind::Drone ? &L.Drone : Kind == EIDInventoryKind::Mothership ? &L.Mothership : &L.Turret;
    if (*Target == Id) return true;
    for (const auto& Other : Data->Loadouts) if (Other.Pilot == Id || Other.Drone == Id || Other.Mothership == Id || Other.Turret == Id) return false;
    *Target = Id; Save(); return true;
}
bool UIDProgression::TrainPilotSkill(FGuid Id, int32 Skill)
{
    auto* I = FindItem(Id);
    if (!I || I->Kind != EIDInventoryKind::Pilot || Skill < 1 || Skill > 3 || I->Skill == Skill || Data->Credits < 100) return false;
    Data->Credits -= 100; I->Skill = Skill; Save(); return true;
}
bool UIDProgression::UpgradeSpecialization(int32 Slot, int32 Branch)
{
    if (!IsValidSlot(Slot) || Branch < 0 || Branch > 2) return false;
    auto& L = Data->Loadouts[Slot];
    if (Branch != 0 && L.BasicCells != 4) return false;
    int32& Cells = Branch == 0 ? L.BasicCells : Branch == 1 ? L.AttackCells : L.DefenseCells;
    if (Cells >= (Branch == 0 ? 4 : 5) || Data->Credits < 200 * (Cells + 1)) return false;
    Data->Credits -= 200 * (Cells + 1); ++Cells; Save(); return true;
}
bool UIDProgression::SelectSpecialization(int32 Slot, int32 Branch, int32 Module)
{
    if (!IsValidSlot(Slot) || Branch < 0 || Branch > 2 || Module < 0 || Module > 1) return false;
    auto& L = Data->Loadouts[Slot];
    if (L.BasicCells != 4) return false;
    L.Specialization = Branch; L.ActiveModule = Module; Save(); return true;
}
bool UIDProgression::AwardMatchOnce(const FString& Id, bool bWon, int32 Kills)
{
    if (!Data || Id.IsEmpty() || Id.Len() > 128 || Data->ClaimedRewards.Contains(Id)) return false;
    for (TCHAR C : Id) if (FChar::IsControl(C)) return false;
    Data->ClaimedRewards.Add(Id);
    Data->LocalMatches = FMath::Min(1000000, Data->LocalMatches + 1);
    AwardMatch(bWon, Kills); return true;
}
int32 UIDProgression::GetComponents(int32 Id) const { return Data ? Data->Components.FindRef(Id) : 0; }
bool UIDProgression::ProduceComponents(int32 Id)
{
    if (!Data || !ValidDefinition(EIDInventoryKind::Weapon, Id) || Data->Credits < 100 || GetComponents(Id) > 999990) return false;
    Data->Credits -= 100; Data->Components.FindOrAdd(Id) += 10; Save(); return true;
}
bool UIDProgression::CraftWeapon(int32 Id)
{
    if (!Data || !ValidDefinition(EIDInventoryKind::Weapon, Id) || GetComponents(Id) < 100) return false;
    Data->Components.FindOrAdd(Id) -= 100; AddItem(EIDInventoryKind::Weapon, Id); Save(); return true;
}
bool UIDProgression::ClaimLocalTask()
{
    if (!Data || Data->LocalMatches < 3 || Data->bLocalTaskClaimed) return false;
    Data->bLocalTaskClaimed = true; Data->Credits = FMath::Min(1000000000, Data->Credits + 300); Save(); return true;
}

bool UIDProgression::RecruitSupport(EIDInventoryKind Kind, int32 DefinitionId)
{
    if (!Data || Kind == EIDInventoryKind::Weapon || !ValidDefinition(Kind, DefinitionId) || Data->Credits < 500) return false;
    Data->Credits -= 500; AddItem(Kind, DefinitionId); Save(); return true;
}
