#pragma once
#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimInstanceProxy.h"
#include "IDRoninAnimInstance.generated.h"

class UAnimSequence;

UENUM(BlueprintType)
enum class EIDRoninAnimState : uint8 { Idle, Run, Dash, Hit, Dead };

namespace IDRoninAnim
{
    constexpr float RunSpeedThreshold = 30.f;
    // Priority: Dead > Dash > Hit > Run > Idle.
    IRONDAWN_API EIDRoninAnimState SelectState(float Speed, bool bDashing, bool bHitPlaying, bool bDead);
    // Run clip play rate from ground speed, clamped to [0.5, 1.5].
    IRONDAWN_API float RunRate(float Speed, float MaxSpeed);
}

// Samples and crossfades RONIN's AnimSequences directly, bypassing the (empty) anim graph.
USTRUCT()
struct FIDRoninAnimProxy : public FAnimInstanceProxy
{
    GENERATED_BODY()
    FIDRoninAnimProxy() = default;
    explicit FIDRoninAnimProxy(UAnimInstance* Instance) : FAnimInstanceProxy(Instance) {}
    virtual void PreUpdate(UAnimInstance* Instance, float DeltaSeconds) override;
    virtual bool Evaluate(FPoseContext& Output) override;
private:
    UAnimSequence* Current = nullptr;
    UAnimSequence* Previous = nullptr;
    float CurrentTime = 0.f, PreviousTime = 0.f, BlendAlpha = 1.f;
    bool bCurrentLoop = true, bPreviousLoop = true;
};

// Parent class of ABP_Ronin. State comes only from replicated robot data, so it runs on every client.
UCLASS(Transient, Blueprintable)
class IRONDAWN_API UIDRoninAnimInstance : public UAnimInstance
{
    GENERATED_BODY()
public:
    UIDRoninAnimInstance();
    UPROPERTY(EditDefaultsOnly, Category="Ronin") TObjectPtr<UAnimSequence> IdleClip;
    UPROPERTY(EditDefaultsOnly, Category="Ronin") TObjectPtr<UAnimSequence> RunClip;
    UPROPERTY(EditDefaultsOnly, Category="Ronin") TObjectPtr<UAnimSequence> DashClip;
    UPROPERTY(EditDefaultsOnly, Category="Ronin") TObjectPtr<UAnimSequence> HitChestClip;
    UPROPERTY(EditDefaultsOnly, Category="Ronin") TObjectPtr<UAnimSequence> HitHeadClip;
    UPROPERTY(EditDefaultsOnly, Category="Ronin") TObjectPtr<UAnimSequence> DeathClip;
    UPROPERTY(EditDefaultsOnly, Category="Ronin") float BlendTime = .2f;
    UPROPERTY(EditDefaultsOnly, Category="Ronin") float DashRate = 1.5f;
    UPROPERTY(BlueprintReadOnly, Category="Ronin") EIDRoninAnimState State = EIDRoninAnimState::Idle;
    UPROPERTY(BlueprintReadOnly, Category="Ronin") float Speed = 0.f;
protected:
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;
    virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override { return new FIDRoninAnimProxy(this); }
private:
    friend struct FIDRoninAnimProxy;
    UAnimSequence* Current = nullptr;
    UAnimSequence* Previous = nullptr;
    float CurrentTime = 0.f, PreviousTime = 0.f, BlendAlpha = 1.f, PlayRate = 1.f;
    bool bCurrentLoop = true, bPreviousLoop = true;
    float PreviousHealth = -1.f, HitRemaining = 0.f, DashRemaining = 0.f;
    bool bWasAbilityActive = false, bHitHeadNext = false;
    UAnimSequence* ClipFor(EIDRoninAnimState InState) const;
    void Enter(UAnimSequence* Clip, bool bLoop);
};
