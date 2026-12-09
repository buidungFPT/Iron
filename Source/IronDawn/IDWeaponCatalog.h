#pragma once
#include "CoreMinimal.h"

enum class EIDCombatDamageKind : uint8 { Kinetic, Energy, Explosive };

enum class EIDWeaponMount : uint8 { Light, Medium, Heavy, Beta, Alpha };
enum class EIDWeaponEffect : uint8 { None, Burn, Freeze, Corrosion, EMP, Suppression, Root, ShieldBreak, Drain, Gravity, Disrupt };
enum class EIDWeaponDelivery : uint8 { Hitscan, Projectile, Guided, Artillery, Beam, Chain };

struct FIDWeaponDefinition
{
    int32 Id = 0, Family = 0;
    FString Name;
    EIDWeaponMount Mount = EIDWeaponMount::Light;
    bool bOverdrive = false;
    EIDCombatDamageKind DamageKind = EIDCombatDamageKind::Kinetic;
    EIDWeaponDelivery Delivery = EIDWeaponDelivery::Projectile;
    EIDWeaponEffect Effect = EIDWeaponEffect::None;
    float Damage = 0.f, Range = 0.f, Interval = 1.f, Reload = 1.f;
    float SpreadDegrees = 0.f, ProjectileSpeed = 0.f, SplashRadius = 0.f, EffectDuration = 0.f;
    // IronDawn tuning: explicit accumulation, then active duration and immunity.
    float EffectBuildup = 100.f, EffectImmunity = 3.f;
    int32 Magazine = 1, Pellets = 1;
    FLinearColor Color = FLinearColor::White;
    FString MeshPath;
};

namespace IDWeaponCatalog
{
    constexpr int32 FamilyCount = 30;
    const TArray<FIDWeaponDefinition>& All();
    const FIDWeaponDefinition& Get(int32 Id);
    bool IsValid(int32 Id);
    bool CanEquip(int32 Id, bool bTitan);
    int32 Next(int32 Id, bool bTitan);
    int32 Default(bool bTitan);
    IRONDAWN_API FString DisplayName(int32 WeaponId);
}
