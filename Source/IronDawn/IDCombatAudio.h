#pragma once

#include "CoreMinimal.h"

class UWorld;
class USoundWave;

enum class EIDCombatSound : uint8 { Gunfire, Cannon, Rocket, Energy, Impact, Explosion, Death, Step, Mechanical, Count };

// Local cosmetics only. Call once from replicated cosmetic events, on the game thread.
namespace IDCombatAudio
{
    USoundWave* GetSound(EIDCombatSound Sound);
    EIDCombatSound ShotSound(int32 WeaponId);
    void PlayShot(UWorld* World, int32 WeaponId, FVector Point);
    void PlayImpact(UWorld* World, int32 WeaponId, FVector Point, float Radius);
    void PlayDeath(UWorld* World, FVector Point);
    void PlayMovement(UWorld* World, FVector Point, bool bHeavy);
}
