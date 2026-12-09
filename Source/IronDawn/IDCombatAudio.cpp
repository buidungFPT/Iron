#include "IDCombatAudio.h"

#include "IDWeaponCatalog.h"
#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
    constexpr int32 MaxVoices = 24;
    TArray<TWeakObjectPtr<UAudioComponent>> Voices;
    TArray<TWeakObjectPtr<UAudioComponent>> MovementVoices;
    double LastAdmissionTime = 0.0;
    double Tokens = 8.0;

    void Play(UWorld* World, EIDCombatSound Sound, FVector Point, float Volume, float Pitch = 1.f)
    {
        if (!IsInGameThread() || !IsValid(World) || World->GetNetMode() == NM_DedicatedServer ||
            !World->IsGameWorld() || Point.ContainsNaN()) return;
        Voices.RemoveAll([](const TWeakObjectPtr<UAudioComponent>& Voice)
        {
            return !Voice.IsValid() || !Voice->IsPlaying();
        });
        const bool bMovement = Sound == EIDCombatSound::Step || Sound == EIDCombatSound::Mechanical;
        MovementVoices.RemoveAll([](const TWeakObjectPtr<UAudioComponent>& Voice)
        {
            return !Voice.IsValid() || !Voice->IsPlaying();
        });
        if (bMovement && MovementVoices.Num() >= 6) return;
        const bool bDeath = Sound == EIDCombatSound::Death;
        const double Now = FPlatformTime::Seconds();
        Tokens = FMath::Min(8.0, Tokens + FMath::Max(0.0, Now - LastAdmissionTime) * 40.0);
        LastAdmissionTime = Now;
        // Death cues take priority over a saturated burst of gunfire.
        if (!bDeath && ((!bMovement && Tokens < 1.0) || Voices.Num() >= MaxVoices)) return;
        USoundWave* Wave = IDCombatAudio::GetSound(Sound);
        if (!Wave) return;
        if (Voices.Num() >= MaxVoices)
        {
            if (UAudioComponent* Oldest = Voices[0].Get()) Oldest->Stop();
            Voices.RemoveAt(0);
        }
        if (!bDeath && !bMovement) Tokens -= 1.0;
        static TStrongObjectPtr<USoundAttenuation> Attenuation([]
        {
            USoundAttenuation* Result = NewObject<USoundAttenuation>();
            Result->Attenuation.bAttenuate = true;
            Result->Attenuation.bSpatialize = true;
            Result->Attenuation.AttenuationShape = EAttenuationShape::Sphere;
            Result->Attenuation.AttenuationShapeExtents = FVector(200.f, 0.f, 0.f);
            Result->Attenuation.FalloffDistance = 5500.f;
            return Result;
        }());
        if (UAudioComponent* Audio = UGameplayStatics::SpawnSoundAtLocation(World, Wave, Point,
            FRotator::ZeroRotator, Volume, Pitch, 0.f, Attenuation.Get(), nullptr, true))
        {
            Voices.Add(Audio);
            if (bMovement) MovementVoices.Add(Audio);
        }
    }
}

USoundWave* IDCombatAudio::GetSound(EIDCombatSound Sound)
{
    const int32 Index = static_cast<int32>(Sound);
    if (Index < 0 || Index >= static_cast<int32>(EIDCombatSound::Count)) return nullptr;
    // Strong references retain these small, reusable samples across garbage collection.
    static const TArray<TStrongObjectPtr<USoundWave>> Samples = []
    {
        TArray<TStrongObjectPtr<USoundWave>> Result;
        for (const TCHAR* Name : {TEXT("S_Gunfire"), TEXT("S_Cannon"), TEXT("S_Rocket"), TEXT("S_Energy"), TEXT("S_Impact"), TEXT("S_Explosion"), TEXT("S_Death"), TEXT("S_Step"), TEXT("S_Mechanical")})
            Result.Emplace(LoadObject<USoundWave>(nullptr, *FString::Printf(TEXT("/Game/Audio/CC0/%s.%s"), Name, Name)));
        return Result;
    }();
    return Samples[Index].Get();
}

EIDCombatSound IDCombatAudio::ShotSound(int32 WeaponId)
{
    if (!IDWeaponCatalog::IsValid(WeaponId)) return EIDCombatSound::Count;
    const FIDWeaponDefinition& Gun = IDWeaponCatalog::Get(WeaponId);
    if (Gun.Delivery == EIDWeaponDelivery::Beam || Gun.Delivery == EIDWeaponDelivery::Chain) return EIDCombatSound::Energy;
    if (Gun.Delivery == EIDWeaponDelivery::Guided) return EIDCombatSound::Rocket;
    if (Gun.Delivery == EIDWeaponDelivery::Artillery || Gun.SplashRadius >= 100.f) return EIDCombatSound::Cannon;
    return EIDCombatSound::Gunfire;
}

void IDCombatAudio::PlayShot(UWorld* World, int32 WeaponId, FVector Point)
{
    const EIDCombatSound Sound = ShotSound(WeaponId);
    if (Sound != EIDCombatSound::Count) Play(World, Sound, Point, .65f);
}

void IDCombatAudio::PlayImpact(UWorld* World, int32 WeaponId, FVector Point, float Radius)
{
    if (!IDWeaponCatalog::IsValid(WeaponId) || !FMath::IsFinite(Radius)) return;
    Play(World, Radius > 0.f ? EIDCombatSound::Explosion : EIDCombatSound::Impact, Point, Radius > 0.f ? .8f : .35f);
}

void IDCombatAudio::PlayDeath(UWorld* World, FVector Point)
{
    Play(World, EIDCombatSound::Death, Point, 1.f);
}

void IDCombatAudio::PlayMovement(UWorld* World, FVector Point, bool bHeavy)
{
    Play(World, EIDCombatSound::Step, Point, bHeavy ? .65f : .4f, bHeavy ? .8f : 1.f);
    Play(World, EIDCombatSound::Mechanical, Point, .22f, bHeavy ? .85f : 1.f);
}
