#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IDWeaponCatalog.h"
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
struct FIDRobotStats
{
    float Health, Shield, Speed, Damage, Interval, Range;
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
    static int32 MagazineSize(int32 Index);
    static bool ConsumeRound(int32& Rounds, float ReloadTime);
    void SetMoveInput(FVector2D Value);
    void SetLookInput(FVector2D Value);
    void ConfigureLoadout(int32 Index);
    void SetBot(bool Value);
    bool IsAlive() const { return Health > 0.f; }
    int32 GetLoadoutIndex() const { return LoadoutIndex; }
    static FIDRobotStats GetStats(int32 Index);
    static void ApplyShieldDamage(float Damage, float& Armor, float& Barrier);
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UIDTargetingComponent> Targeting;
    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> SpringArm;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> ImportedModel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UIDWalkingMesh> WalkingModel;
    UPROPERTY() TArray<TObjectPtr<UStaticMesh>> ImportedStaticMeshes;
    UPROPERTY() TArray<TObjectPtr<USkeletalMesh>> ImportedSkeletalMeshes;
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
    float ConsecutiveFire = 0.f;
    void ApplyWeaponEffect(const FIDWeaponDefinition& Definition, AIDRobot* Enemy);
    float DealWeaponDamage(AIDRobot* Enemy, float Damage, bool bBypass);
    UFUNCTION() void OnRep_MovementEffects();
    bool bBot = false;
    bool bFiring = false;
    bool bDeathHandled = false;
    bool bDeathPresented = false;
    float FireTimer = 0.f;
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
    void UpdateBot(float DeltaSeconds);
    void MoveForward(float Value);
    void MoveRight(float Value);
    void LookYaw(float Value);
    void LookPitch(float Value);
};
