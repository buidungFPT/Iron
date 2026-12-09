#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "IDController.generated.h"
class SIDFrontEnd;
class ACameraActor;
UCLASS()
class IRONDAWN_API AIDController : public APlayerController {
 GENERATED_BODY()
public:
 AIDController();
 virtual void Tick(float DeltaSeconds) override;
 virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
 UFUNCTION(BlueprintCallable) void OpenFrontEnd();
 UFUNCTION(BlueprintCallable) bool DeployFromFrontEnd();
 bool IsFrontEndOpen() const { return bFrontEndOpen; }
 void PreviewRobot(int32 Archetype);
 void SelectFrontEndWeapon(int32 Id);
 int32 GetFrontEndWeapon() const { return FrontEndWeapon; }
 int32 SelectedArchetype=0;
 UFUNCTION(Server,Reliable) void ServerRestartRound();
 UFUNCTION(Server,Reliable) void ServerChooseRobot(int32 Archetype);
private:
 bool bFrontEndOpen=false, bHasDeployed=false;
 int32 FrontEndWeapon=30;
 TSharedPtr<SIDFrontEnd> FrontEnd;
 UPROPERTY(Transient) TObjectPtr<ACameraActor> HangarCamera;
};
