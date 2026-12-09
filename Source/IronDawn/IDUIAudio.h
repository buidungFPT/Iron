#pragma once
#include "CoreMinimal.h"

class UWorld;
class USoundWaveProcedural;

enum class EIDUISound : uint8
{
    Ambience,
    ButtonClick,
    PanelOpen,
    PanelClose,
    Lift,
    Reward,
    Error,
    Count
};

namespace IDUIAudio
{
    IRONDAWN_API USoundWaveProcedural* CreateWave(UObject* Outer, EIDUISound Sound);
    IRONDAWN_API void Play(UWorld* World, EIDUISound Sound, float Volume = 1.f);
    IRONDAWN_API void StartAmbience(UWorld* World, float Volume = 1.f);
    IRONDAWN_API void StopAmbience(UWorld* World);
    IRONDAWN_API float GetMasterVolume();
    IRONDAWN_API void SetMasterVolume(float Volume);
}
