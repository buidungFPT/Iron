#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IDWeaponCatalog.h"
#include "IDInventoryTypes.h"
#include "IDRobot.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class UStaticMesh;
class UStaticMesh;
class USkeletalMesh;
class UIDWalkingMesh;
class UIDTargetingComponent;
class AIDRobot;
struct FIDDamageFeedbackEvent
{
    float Amount = 0.f;
    FVector Point = FVector::ZeroVector;
    uint8 Kind = 0;
    double Time = -1.0;
};

UENUM(BlueprintType)
enum class EIDCombatShield : uint8 { Aegis, Ancile, Physical, Absorber };

USTRUCT(BlueprintType)
struct FIDCombatStatusRuntime
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) TObjectPtr<AIDRobot> Source;
    UPROPERTY(BlueprintReadOnly) float Buildup = 0.f;
    UPROPERTY(BlueprintReadOnly) float ActiveRemaining = 0.f;
    UPROPERTY(BlueprintReadOnly) float ImmunityRemaining = 0.f;
};

USTRUCT(BlueprintType)
struct FIDWeaponSlotRuntime
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) int32 WeaponId = 30;
    UPROPERTY(BlueprintReadOnly) int32 Ammo = 0;
    UPROPERTY(BlueprintReadOnly) float ReloadRemaining = 0.f;
    UPROPERTY(BlueprintReadOnly) float FireRemaining = 0.f;
    float ConsecutiveFire = 0.f;
};

struct FIDRobotStats
{
    float Health, Shield, Speed, Damage, Interval, Range;
    float Acceleration = 1800.f, BrakingDeceleration = 1400.f, HullTurnRate = 120.f, TurretTurnRate = 240.f, TurretLimit = 55.f;
};

UCLASS()
class IRONDAWN_API AIDRobot : public ACharacter
{
    GENERATED_BODY()
public:
    AIDRobot();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    virtual float TakeDamage(float Damage, const FDamageEvent& Event, AController* Instigator, AActor* Causer) override;
    UPROPERTY(ReplicatedUsing=OnRep_Appearance, BlueprintReadOnly) int32 TeamId = 0;
    UPROPERTY(ReplicatedUsing=OnRep_Health, BlueprintReadOnly) float Health = 1000.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float MaxHealth = 1000.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float Shield = 300.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float MaxShield = 300.f;
    UPROPERTY(ReplicatedUsing=OnRep_Appearance, BlueprintReadOnly) bool bTitan = false;
    UPROPERTY(Replicated, BlueprintReadOnly) float AbilityCooldown = 0.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float OrbitalCharge = 0.f;
    UFUNCTION(BlueprintCallable) void StartFire();
    UFUNCTION(BlueprintCallable) void StopFire();
    UFUNCTION(BlueprintCallable) void ActivateAbility();
    UFUNCTION(BlueprintCallable) void ActivateOrbital();
    UFUNCTION(BlueprintCallable) void ActivateTitan();
    UPROPERTY(Replicated, BlueprintReadOnly) float TitanCharge = 0.f;
    UPROPERTY(ReplicatedUsing=OnRep_Appearance, BlueprintReadOnly) int32 WeaponIndex = 30;
    UPROPERTY(Replicated, BlueprintReadOnly) int32 Ammo = 6;
    UPROPERTY(Replicated, BlueprintReadOnly) float ReloadRemaining = 0.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float ModuleCooldown = 0.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float SuppressionRemaining = 0.f;
    UFUNCTION(BlueprintCallable) void CycleWeapon();
    UFUNCTION(BlueprintCallable) void ReloadWeapon();
    UFUNCTION(BlueprintCallable) void ActivateModule();
    UFUNCTION(BlueprintCallable) void EquipWeapon(int32 Id);
    const FIDWeaponDefinition& GetWeaponDefinition() const;
    UStaticMesh* GetWeaponMesh() const;
    void ResolveWeaponImpact(const FIDWeaponDefinition& Definition, AIDRobot* DirectTarget, FVector Point, FVector Normal = FVector::UpVector);
    static bool ValidateCombatLoadout(int32 Chassis, const TArray<int32>& Weapons);
    bool ApplyCombatLoadout(int32 Chassis, const TArray<int32>& Weapons);
    bool InitializeTitan();
    bool ApplySupportBuild(const FIDLoadoutSnapshot& Build);
    UPROPERTY(Replicated, BlueprintReadOnly) TArray<FIDCombatStatusRuntime> CombatStatuses;
    UPROPERTY(Replicated, BlueprintReadOnly) float AbsorberRemaining = 0.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float DamageBoostRemaining = 0.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float AbilityActiveRemaining = 0.f;
    UPROPERTY(ReplicatedUsing=OnRep_WeaponSlots, BlueprintReadOnly) TArray<FIDWeaponSlotRuntime> WeaponSlots;
    UPROPERTY(Replicated, BlueprintReadOnly) EIDCombatShield ShieldKind = EIDCombatShield::Aegis;
    UPROPERTY(Replicated, BlueprintReadOnly) float DefensePoints = 0.f;
    UPROPERTY(Replicated, BlueprintReadOnly) float RepairableHealth = 1000.f;
    void Repair(float Amount, float GreyAmount = 0.f);
    void ClearNegativeEffects();
    static int32 MagazineSize(int32 Index);
    static bool ConsumeRound(int32& Rounds, float ReloadTime);
    void SetMoveInput(FVector2D Value);
    void SetLookInput(FVector2D Value);
    void ConfigureLoadout(int32 Index);
    void SetBot(bool Value);
    bool IsAlive() const { return Health > 0.f; }
    UFUNCTION(Client, Unreliable) void ClientNotifyDamageDealt(float Amount, FVector Point, uint8 Kind);
    UFUNCTION(Client, Unreliable) void ClientNotifyDamageTaken(float Amount, FVector SourceLocation);
    TArray<FIDDamageFeedbackEvent> PendingDamageFeedback;
    float LastDamageDealt = 0.f; FVector LastDamagePoint = FVector::ZeroVector; uint8 LastDamageKind = 0; double LastDamageTime = -1.0;
    float LastDamageTaken = 0.f; FVector LastDamageSource = FVector::ZeroVector; double LastDamageTakenTime = -1.0;
    int32 GetLoadoutIndex() const { return LoadoutIndex; }
    static FIDRobotStats GetStats(int32 Index);
    static float StepYawTowards(float Current, float Target, float RateDegreesPerSecond, float DeltaSeconds);
    static float ClampTurretYaw(float HullYaw, float DesiredYaw, float LimitDegrees);
    static void ApplyShieldDamage(float Damage, float& Armor, float& Barrier);
protected:
    virtual void BeginPlay() override;
    virtual void PostInitializeComponents() override;
private:
    friend class FIDCombatMovementAudioTest;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UIDTargetingComponent> Targeting;
    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> SpringArm;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> ImportedModel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UIDWalkingMesh> WalkingModel;
    UPROPERTY() TArray<TObjectPtr<UStaticMesh>> ImportedStaticMeshes;
    UPROPERTY() TArray<TObjectPtr<USkeletalMesh>> ImportedSkeletalMeshes;
    // Scout (frame 1) is RONIN, animated by ABP_Ronin (falls back to UIDRoninAnimInstance).
    UPROPERTY() TSubclassOf<UAnimInstance> RoninAnimClass;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Weapon;
    UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> VisualParts;
    UPROPERTY(Transient) TArray<TObjectPtr<UMaterialInstanceDynamic>> VisualPaint;
    UPROPERTY(ReplicatedUsing=OnRep_Appearance) int32 LoadoutIndex = 0;
    struct FDamageOverTime
    {
        float Remaining, Rate;
        bool bBypass;
        TWeakObjectPtr<AIDRobot> Source;
    };
    TArray<FDamageOverTime> DamageOverTime;
    UPROPERTY(Replicated) float EMPRemaining = 0.f;
    UPROPERTY(ReplicatedUsing=OnRep_MovementEffects) float SlowRemaining = 0.f;
    UPROPERTY(ReplicatedUsing=OnRep_MovementEffects) float RootRemaining = 0.f;
    void ApplyWeaponEffect(const FIDWeaponDefinition& Definition, AIDRobot* Enemy);
    float DealWeaponDamage(AIDRobot* Enemy, float Damage, bool bBypass, EIDCombatDamageKind Kind = EIDCombatDamageKind::Kinetic);
    UFUNCTION() void OnRep_MovementEffects();
    bool bBot = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mech Feel", meta=(AllowPrivateAccess="true")) bool bMoveRelativeToHull = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mech Feel", meta=(ClampMin="0", ClampMax="2", AllowPrivateAccess="true")) float CameraShakeIntensity = 1.f;
    float HullYaw = 0.f;
    float TurretYaw = 0.f;
    float ShotShakeRemaining = 0.f;
    float HitShakeRemaining = 0.f;
    float StepPhase = 0.f;
    float MovementSoundRemaining = 0.f;
    float PreviousHealth = 1000.f;
    bool bFiring = false;
    bool bDeathHandled = false;
    bool bDeathPresented = false;
    float SinceDamage = 0.f;
    float BotDecisionTimer = 0.f;
    FVector2D MoveInput = FVector2D::ZeroVector;
    TWeakObjectPtr<AIDRobot> Target;
    UFUNCTION(Server, Reliable) void ServerSetFire(bool Value);
    UFUNCTION(Server, Reliable) void ServerAbility();
    UFUNCTION(Server, Reliable) void ServerOrbital();
    UFUNCTION(Server, Reliable) void ServerTitan();
    UFUNCTION(Server, Reliable) void ServerEquipWeapon(int32 Id);
    UFUNCTION(Server, Reliable) void ServerCycleWeapon();
    UFUNCTION(Server, Reliable) void ServerReloadWeapon();
    UFUNCTION(Server, Reliable) void ServerModule();
    bool CanAct() const;
    bool ApplyImportedAppearance(int32 Frame);
    UFUNCTION() void OnRep_Appearance();
    UFUNCTION() void OnRep_Health();
    UFUNCTION(NetMulticast, Unreliable) void MulticastShot(int32 Id, FVector Start, FVector End, bool bPlayAudio);
    UFUNCTION(NetMulticast, Unreliable) void MulticastImpact(int32 Id, FVector Point, FVector Normal, float Radius, bool bShield);
    void FireWeapon();
    int32 ActiveHardpoint = 0;
    float BuildDamageScale = 1.f;
    UPROPERTY(ReplicatedUsing=OnRep_MovementEffects) float BuildSpeedScale = 1.f;
    bool bIncomingShieldBypass = false;
    EIDCombatDamageKind IncomingDamageKind = EIDCombatDamageKind::Kinetic;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> HardpointMeshes;
    float BuildRepairFraction = 0.f, BuildDroneRepair = 0.f, BuildOrbitalRepair = 0.f;
    TArray<float> BuildWeaponScales;
    int32 BuildActiveModule = INDEX_NONE;
    bool bSupportApplied = false, bOrbitalAvailable = false;
    void SyncPrimaryWeapon();
    UFUNCTION() void OnRep_WeaponSlots();
    TArray<int32> VisualWeaponIds;
    void UpdateBot(float DeltaSeconds);
    void MoveForward(float Value);
    void MoveRight(float Value);
    void LookYaw(float Value);
    void LookPitch(float Value);
};
