#include "IDRoninAnimInstance.h"
#include "IDRobot.h"
#include "Animation/AnimSequence.h"
#include "AnimationRuntime.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"

EIDRoninAnimState IDRoninAnim::SelectState(float Speed, bool bDashing, bool bHitPlaying, bool bDead)
{
    if (bDead) return EIDRoninAnimState::Dead;
    if (bDashing) return EIDRoninAnimState::Dash;
    if (bHitPlaying) return EIDRoninAnimState::Hit;
    return Speed > RunSpeedThreshold ? EIDRoninAnimState::Run : EIDRoninAnimState::Idle;
}

float IDRoninAnim::RunRate(float Speed, float MaxSpeed)
{
    return MaxSpeed > 0.f ? FMath::Clamp(Speed / MaxSpeed, .5f, 1.5f) : 1.f;
}

UIDRoninAnimInstance::UIDRoninAnimInstance()
{
    static ConstructorHelpers::FObjectFinder<UAnimSequence> Idle(TEXT("/Game/Models/forge_mecha/ronin_04/Sentinel.Sentinel"));
    static ConstructorHelpers::FObjectFinder<UAnimSequence> Run(TEXT("/Game/Models/forge_mecha/ronin_04/Run.Run"));
    static ConstructorHelpers::FObjectFinder<UAnimSequence> Dash(TEXT("/Game/Models/forge_mecha/ronin_04/SwordSlash.SwordSlash"));
    static ConstructorHelpers::FObjectFinder<UAnimSequence> HitChest(TEXT("/Game/Models/forge_mecha/ronin_04/HitChest.HitChest"));
    static ConstructorHelpers::FObjectFinder<UAnimSequence> HitHead(TEXT("/Game/Models/forge_mecha/ronin_04/HitHead.HitHead"));
    static ConstructorHelpers::FObjectFinder<UAnimSequence> Death(TEXT("/Game/Models/forge_mecha/ronin_04/Knockback.Knockback"));
    IdleClip = Idle.Object; RunClip = Run.Object; DashClip = Dash.Object;
    HitChestClip = HitChest.Object; HitHeadClip = HitHead.Object; DeathClip = Death.Object;
}

UAnimSequence* UIDRoninAnimInstance::ClipFor(EIDRoninAnimState InState) const
{
    switch (InState)
    {
    case EIDRoninAnimState::Run: return RunClip;
    case EIDRoninAnimState::Dash: return DashClip;
    case EIDRoninAnimState::Hit: return bHitHeadNext ? HitChestClip : HitHeadClip; // toggled when the hit started
    case EIDRoninAnimState::Dead: return DeathClip;
    default: return IdleClip;
    }
}

void UIDRoninAnimInstance::Enter(UAnimSequence* Clip, bool bLoop)
{
    Previous = Current; PreviousTime = CurrentTime; bPreviousLoop = bCurrentLoop;
    Current = Clip; CurrentTime = 0.f; bCurrentLoop = bLoop;
    BlendAlpha = Previous && BlendTime > 0.f ? 0.f : 1.f;
}

void UIDRoninAnimInstance::NativeUpdateAnimation(float Dt)
{
    Super::NativeUpdateAnimation(Dt);
    const AIDRobot* Robot = Cast<AIDRobot>(TryGetPawnOwner());
    const bool bDead = Robot && !Robot->IsAlive();
    Speed = Robot ? Robot->GetVelocity().Size2D() : 0.f;
    HitRemaining = FMath::Max(0.f, HitRemaining - Dt);
    DashRemaining = FMath::Max(0.f, DashRemaining - Dt);
    if (Robot && !bDead)
    {
        // Scout dash lasts 0.5 s; latch the slash so it plays through instead of being cut.
        const bool bAbility = Robot->AbilityActiveRemaining > 0.f;
        if (bAbility && !bWasAbilityActive && DashClip) DashRemaining = DashClip->GetPlayLength() / DashRate;
        bWasAbilityActive = bAbility;
        // Hull damage starts one hit reaction; further damage while it plays (automatic fire) does not restart it.
        if (PreviousHealth >= 0.f && Robot->Health < PreviousHealth && HitRemaining <= 0.f && DashRemaining <= 0.f)
        {
            bHitHeadNext = !bHitHeadNext;
            if (UAnimSequence* Hit = ClipFor(EIDRoninAnimState::Hit)) HitRemaining = Hit->GetPlayLength();
            if (State == EIDRoninAnimState::Hit) State = EIDRoninAnimState::Idle; // force re-entry
        }
    }
    PreviousHealth = Robot ? Robot->Health : -1.f;

    const EIDRoninAnimState Next = IDRoninAnim::SelectState(Speed, DashRemaining > 0.f, HitRemaining > 0.f, bDead);
    if (Next != State || !Current)
    {
        State = Next;
        Enter(ClipFor(State), State == EIDRoninAnimState::Idle || State == EIDRoninAnimState::Run);
    }
    const float MaxSpeed = Robot && Robot->GetCharacterMovement() ? Robot->GetCharacterMovement()->MaxWalkSpeed : 650.f;
    PlayRate = State == EIDRoninAnimState::Run ? IDRoninAnim::RunRate(Speed, MaxSpeed) : State == EIDRoninAnimState::Dash ? DashRate : 1.f;
    auto Advance = [](UAnimSequence* Clip, float& Time, bool bLoop, float Delta)
    {
        if (!Clip) return;
        const float Length = FMath::Max(Clip->GetPlayLength(), KINDA_SMALL_NUMBER);
        Time = bLoop ? FMath::Fmod(Time + Delta, Length) : FMath::Min(Time + Delta, Length); // Dead holds the last frame
    };
    Advance(Current, CurrentTime, bCurrentLoop, Dt * PlayRate);
    Advance(Previous, PreviousTime, bPreviousLoop, Dt);
    BlendAlpha = BlendTime > 0.f ? FMath::Min(1.f, BlendAlpha + Dt / BlendTime) : 1.f;
}

void FIDRoninAnimProxy::PreUpdate(UAnimInstance* Instance, float DeltaSeconds)
{
    FAnimInstanceProxy::PreUpdate(Instance, DeltaSeconds);
    if (const UIDRoninAnimInstance* Ronin = Cast<UIDRoninAnimInstance>(Instance))
    {
        Current = Ronin->Current; Previous = Ronin->Previous;
        CurrentTime = Ronin->CurrentTime; PreviousTime = Ronin->PreviousTime; BlendAlpha = Ronin->BlendAlpha;
        bCurrentLoop = Ronin->bCurrentLoop; bPreviousLoop = Ronin->bPreviousLoop;
    }
}

bool FIDRoninAnimProxy::Evaluate(FPoseContext& Output)
{
    auto Sample = [](const UAnimSequence* Clip, float Time, bool bLoop, FPoseContext& Pose)
    {
        FAnimationPoseData Data(Pose);
        Clip->GetAnimationPose(Data, FAnimExtractContext(static_cast<double>(Time), false, {}, bLoop));
    };
    if (!Current) { Output.ResetToRefPose(); return true; }
    if (!Previous || BlendAlpha >= 1.f) { Sample(Current, CurrentTime, bCurrentLoop, Output); return true; }
    FPoseContext From(Output), To(Output);
    Sample(Previous, PreviousTime, bPreviousLoop, From);
    Sample(Current, CurrentTime, bCurrentLoop, To);
    FAnimationPoseData Out(Output);
    FAnimationRuntime::BlendTwoPosesTogether(FAnimationPoseData(From), FAnimationPoseData(To), 1.f - BlendAlpha, Out);
    return true;
}
