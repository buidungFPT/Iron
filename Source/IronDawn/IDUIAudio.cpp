#include "IDUIAudio.h"
#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWaveProcedural.h"
#include "TimerManager.h"
#include "HAL/PlatformApplicationMisc.h"

namespace
{
    constexpr int32 Rate = 22050;
    float MasterVolume = .7f;
    TMap<TWeakObjectPtr<UWorld>, TWeakObjectPtr<UAudioComponent>> Ambience;
    float DurationFor(EIDUISound Sound)
    {
        switch (Sound) { case EIDUISound::Ambience: return 2.4f; case EIDUISound::Lift: return .8f; case EIDUISound::Reward: return .55f; case EIDUISound::Error: return .24f; default: return .12f; }
    }
    float FrequencyFor(EIDUISound Sound)
    {
        switch (Sound) { case EIDUISound::ButtonClick: return 620.f; case EIDUISound::PanelOpen: return 280.f; case EIDUISound::PanelClose: return 210.f; case EIDUISound::Lift: return 95.f; case EIDUISound::Reward: return 740.f; case EIDUISound::Error: return 155.f; default: return 110.f; }
    }
}

USoundWaveProcedural* IDUIAudio::CreateWave(UObject* Outer, EIDUISound Sound)
{
    if (!Outer || Sound >= EIDUISound::Count) return nullptr;
    const float Duration = DurationFor(Sound);
    const int32 Count = FMath::Max(1, FMath::CeilToInt(Duration * Rate));
    TArray<int16> PCM; PCM.SetNumUninitialized(Count);
    float Phase = 0.f;
    for (int32 I = 0; I < Count; ++I)
    {
        const float T = static_cast<float>(I) / Rate;
        const float Attack = FMath::Min(T / .008f, 1.f);
        const float Tail = FMath::Clamp(1.f - T / Duration, 0.f, 1.f);
        const float Envelope = Attack * Tail * Tail;
        const float Freq = FrequencyFor(Sound) * (Sound == EIDUISound::Lift ? 1.f + T * 1.2f : 1.f);
        Phase += 2.f * PI * Freq / Rate;
        const float Tone = FMath::Sin(Phase) * .72f + FMath::Sin(Phase * 2.01f) * .18f;
        const float Sample = FMath::Clamp(Envelope * Tone, -1.f, 1.f);
        PCM[I] = static_cast<int16>(Sample * 22000.f);
    }
    USoundWaveProcedural* Wave = NewObject<USoundWaveProcedural>(Outer);
    Wave->SetSampleRate(Rate); Wave->NumChannels = 1; Wave->Duration = Duration; Wave->bLooping = Sound == EIDUISound::Ambience;
    Wave->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()), PCM.Num() * sizeof(int16));
    return Wave;
}

void IDUIAudio::Play(UWorld* World, EIDUISound Sound, float Volume)
{
    if (!IsInGameThread() || !IsValid(World) || !World->IsGameWorld() || IsRunningCommandlet() || Sound == EIDUISound::Ambience) return;
    USoundWaveProcedural* Wave = CreateWave(World, Sound);
    if (!Wave) return;
    UGameplayStatics::SpawnSound2D(World, Wave, FMath::Clamp(Volume, 0.f, 1.f) * MasterVolume, 1.f, 0.f, nullptr, true);
}

void IDUIAudio::StartAmbience(UWorld* World, float Volume)
{
    if (!IsInGameThread() || !IsValid(World) || !World->IsGameWorld() || IsRunningCommandlet()) return;
    StopAmbience(World);
    USoundWaveProcedural* Wave = CreateWave(World, EIDUISound::Ambience);
    UAudioComponent* Audio = Wave ? UGameplayStatics::SpawnSound2D(World, Wave, FMath::Clamp(Volume, 0.f, 1.f) * MasterVolume, 1.f, 0.f, nullptr, false) : nullptr;
    if (Audio) Ambience.Add(World, Audio);
}

void IDUIAudio::StopAmbience(UWorld* World)
{
    if (TWeakObjectPtr<UAudioComponent>* Existing = Ambience.Find(World))
    { if (Existing->IsValid()) (*Existing)->Stop(); Ambience.Remove(World); }
}
float IDUIAudio::GetMasterVolume() { return MasterVolume; }
void IDUIAudio::SetMasterVolume(float Volume) { MasterVolume = FMath::Clamp(Volume, 0.f, 1.f); }
