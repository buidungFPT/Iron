#pragma once
#include "CoreMinimal.h"
#include "IDInventoryTypes.generated.h"

UENUM()
enum class EIDCurrency : uint8 { Credits, Core, Token };

UENUM()
enum class EIDInventoryKind : uint8 { Weapon, Pilot, Drone, Mothership, Turret };

USTRUCT()
struct FIDInventoryItem
{
    GENERATED_BODY()
    UPROPERTY(SaveGame) FGuid InstanceId;
    UPROPERTY(SaveGame) EIDInventoryKind Kind = EIDInventoryKind::Weapon;
    UPROPERTY(SaveGame) int32 DefinitionId = 0;
    UPROPERTY(SaveGame) int32 Level = 1;
    UPROPERTY(SaveGame) int32 Skill = 0; // pilot: 0 none, 1 damage, 2 durability, 3 speed
};

USTRUCT()
struct FIDLoadoutRecord
{
    GENERATED_BODY()
    UPROPERTY(SaveGame) FGuid SlotId;
    UPROPERTY(SaveGame) FGuid RobotId;
    UPROPERTY(SaveGame) TArray<FGuid> Weapons;
    UPROPERTY(SaveGame) FGuid Pilot;
    UPROPERTY(SaveGame) FGuid Drone;
    UPROPERTY(SaveGame) FGuid Mothership;
    UPROPERTY(SaveGame) FGuid Turret;
    UPROPERTY(SaveGame) int32 BasicCells = 0;
    UPROPERTY(SaveGame) int32 ActiveModule = 0; // 0 repair, 1 damage boost
    UPROPERTY(SaveGame) int32 Specialization = 0; // 0 none, 1 attack, 2 defense
    UPROPERTY(SaveGame) int32 AttackCells = 0;
    UPROPERTY(SaveGame) int32 DefenseCells = 0;
};

// Immutable-by-copy local build; multipliers dimensionless, repair fraction of maximum health.
struct FIDLoadoutSnapshot
{
    FGuid SlotId, RobotId;
    int32 Archetype = 0, RobotLevel = 1;
    TArray<int32> WeaponIds, WeaponLevels;
    TArray<float> WeaponDamageScales;
    float HealthScale = 1.f, DamageScale = 1.f, SpeedScale = 1.f;
    float RepairFraction = 0.f, DroneRepairPerSecond = 0.f, OrbitalRepairFraction = 0.f;
    int32 PilotId = INDEX_NONE, DroneId = INDEX_NONE, MothershipId = INDEX_NONE, TurretId = INDEX_NONE;
    int32 ActiveModule = INDEX_NONE;
};
