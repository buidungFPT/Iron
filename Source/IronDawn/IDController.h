#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "IDGameState.h"
#include "IDHangarCamera.h"
#include "Containers/Ticker.h"
#include "IDController.generated.h"
class SIDFrontEnd;
class ACameraActor;
class AIDHangarDisplay;
UCLASS(Config=Game)
class IRONDAWN_API AIDController : public APlayerController {
 GENERATED_BODY()
public:
 AIDController();
 virtual void AddYawInput(float Value) override;
 virtual void AddPitchInput(float Value) override;
 void SetAimSettings(float Sensitivity, bool Invert);
 float GetAimSensitivity() const { return AimSensitivity; }
 bool IsAimInverted() const { return bInvertAim; }
 virtual void Tick(float DeltaSeconds) override;
 virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
 UFUNCTION(BlueprintCallable) void OpenFrontEnd();
 UFUNCTION(BlueprintCallable) bool DeployFromFrontEnd();
 bool IsFrontEndOpen() const { return bFrontEndOpen; }
 void PreviewRobot(int32 Archetype);
 void SelectFrontEndWeapon(int32 Id);
 int32 GetFrontEndWeapon() const { return FrontEndWeapon; }
 AIDHangarDisplay* GetHangarDisplay() const { return HangarDisplay; }
 // Bay < 0 frames the whole showroom; otherwise zooms to that pad.
 void FocusHangarBay(int32 Bay, bool bInstant=false);
 void HangarDragBegin();
 void HangarDrag(FVector2D DeltaPixels);
 void HangarDragEnd(FVector2D VelocityPixelsPerSec);
 void HangarZoom(float WheelOrPinchDelta);
 bool IsHangarCameraBlending() const { return bHangarBlending; }
 // Viewport pixels of a bay's pad top and robot top; false without a viewport or showroom.
 bool ProjectHangarBay(int32 Bay,FVector2D& OutPad,FVector2D& OutTop) const;
 EIDMatchMode FrontEndMode=EIDMatchMode::TimedHold;
 UFUNCTION(Server,Reliable) void ServerRequestDeployment(int32 SlotId,int32 BeaconIndex=-1);
 int32 SelectedArchetype=0;
 UFUNCTION(Server,Reliable) void ServerRestartRound();
 UFUNCTION(Server,Reliable) void ServerChooseRobot(int32 Archetype);
private:
 UPROPERTY(Config) float AimSensitivity=1.f;
 UPROPERTY(Config) bool bInvertAim=false;
 bool bFrontEndOpen=false, bHasDeployed=false;
 int32 FrontEndWeapon=30;
 TSharedPtr<SIDFrontEnd> FrontEnd;
 UPROPERTY(Transient) TObjectPtr<ACameraActor> HangarCamera;
 UPROPERTY(Transient) TObjectPtr<AIDHangarDisplay> HangarDisplay;
 FTSTicker::FDelegateHandle HangarTicker;
 FIDHangarOrbit HangarOrbit;
 FVector HangarPivot=FVector::ZeroVector;
 FVector2D HangarVelocity=FVector2D::ZeroVector;
 FTransform HangarBlendFrom=FTransform::Identity;
 float HangarBlendElapsed=0.f, HangarOverviewYaw=0.f;
 int32 HangarFocusedBay=INDEX_NONE;
 bool bHangarDragging=false, bHangarBlending=false;
 bool bHangarPreviousCameraMoveableWhenPaused=false;
 bool UpdateHangarCamera(float DeltaSeconds);
 FTransform GetHangarCameraTarget() const;
 void DestroyHangar();
};
