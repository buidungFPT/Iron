#include "IDController.h"
#include "IDHUD.h"
#include "IDGameMode.h"
AIDController::AIDController(){ bEnableTouchEvents=true; bEnableClickEvents=true; bShowMouseCursor=false; }
void AIDController::ServerChooseRobot_Implementation(int32 Archetype){ if(Archetype>=0 && Archetype<3) SelectedArchetype=Archetype; }

#include "IDGameState.h"
void AIDController::ServerRestartRound_Implementation(){
 if(const AIDGameState* GS=GetWorld()->GetGameState<AIDGameState>()) if(GS->bMatchEnded) GetWorld()->ServerTravel(GetNetMode()==NM_ListenServer?TEXT("/Game/Maps/Arena?listen"):TEXT("/Game/Maps/Arena"));
}

#include "IDFrontEnd.h"
#include "IDHangarDisplay.h"
#include "IDRobot.h"
#include "IDProgression.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerState.h"

void AIDController::Tick(float DeltaSeconds)
{
 Super::Tick(DeltaSeconds);
 if(GetNetMode()==NM_Standalone && bHasDeployed){
     const AIDGameState* GS=GetWorld()->GetGameState<AIDGameState>();
     const AIDPlayerState* PS=GetPlayerState<AIDPlayerState>();
     if(GS && PS && GS->bMatchEnded && !GS->bCustomMatch && GS->ResultSerial>0)
         if(UIDProgression* P=GetGameInstance()->GetSubsystem<UIDProgression>()) P->AwardMatchOnce(GS->MatchId.ToString(),GS->WinningTeam==PS->TeamId,PS->Kills);
 }

 // A real viewport and a possessed pawn are required; commandlet tests and servers skip this.
 if(!bHasDeployed && !bFrontEndOpen && GetNetMode()==NM_Standalone && IsLocalController() && GetPawn()
    && GetWorld()->GetGameViewport()) OpenFrontEnd();
}

void AIDController::OpenFrontEnd()
{
 if(bFrontEndOpen || bHasDeployed || !IsLocalController() || GetNetMode()!=NM_Standalone) return;
 AIDRobot* Robot=Cast<AIDRobot>(GetPawn());
 if(!Robot || !SetPause(true)) return;
 bFrontEndOpen=true;
 FrontEndWeapon=Robot->WeaponIndex;
 Robot->StopFire();
 Robot->SetMoveInput(FVector2D::ZeroVector);
 Robot->GetCharacterMovement()->StopMovementImmediately();
 Robot->DisableInput(this);
 if(UIDProgression* Progress=GetGameInstance()?GetGameInstance()->GetSubsystem<UIDProgression>():nullptr)
     PreviewRobot(Progress->GetEquippedRobot(Progress->GetSelectedSlot()));
 FActorSpawnParameters Params;
 Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
 HangarDisplay=GetWorld()->SpawnActor<AIDHangarDisplay>(AIDHangarDisplay::StaticClass(),AIDHangarDisplay::DefaultOrigin,FRotator::ZeroRotator,Params);
 if(HangarDisplay) HangarDisplay->Build(GetGameInstance()?GetGameInstance()->GetSubsystem<UIDProgression>():nullptr);
 HangarCamera=GetWorld()->SpawnActor<ACameraActor>(Params);
 if(HangarCamera){
     HangarCamera->GetCameraComponent()->SetFieldOfView(AIDHangarDisplay::CameraFov);
     FocusHangarBay(INDEX_NONE,true);
     SetViewTarget(HangarCamera);
     bHangarPreviousCameraMoveableWhenPaused=GetWorld()->bIsCameraMoveableWhenPaused;
     GetWorld()->bIsCameraMoveableWhenPaused=true;
     HangarTicker=FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(this,[this](float DeltaSeconds){ return UpdateHangarCamera(DeltaSeconds); }));
 }
 bShowMouseCursor=true;
 if(UGameViewportClient* Viewport=GetWorld()->GetGameViewport()){
     SAssignNew(FrontEnd,SIDFrontEnd).Owner(this);
     Viewport->AddViewportWidgetContent(FrontEnd.ToSharedRef(),100);
     SetInputMode(FInputModeUIOnly().SetWidgetToFocus(FrontEnd).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock));
 }
}

void AIDController::FocusHangarBay(int32 Bay,bool bInstant)
{
 if(!HangarCamera || !HangarDisplay || Bay>=AIDHangarDisplay::BayCount) return;
 HangarFocusedBay=Bay<0?INDEX_NONE:Bay;
 HangarVelocity=FVector2D::ZeroVector;
 bHangarDragging=false;
 HangarOverviewYaw=0.f;
 if(HangarFocusedBay!=INDEX_NONE){
     HangarPivot=(HangarDisplay->GetPadTop(Bay)+HangarDisplay->GetRobotTop(Bay))*.5f;
     const FVector Offset=HangarDisplay->GetBayCamera(Bay).GetLocation()-HangarPivot;
     const FRotator Angles=Offset.Rotation();
     HangarOrbit.Yaw=Angles.Yaw;
     HangarOrbit.Pitch=FIDHangarCamera::ClampPitch(Angles.Pitch);
     HangarOrbit.Distance=FIDHangarCamera::ClampDistance(Offset.Size());
 }
 HangarBlendFrom=HangarCamera->GetActorTransform();
 HangarBlendElapsed=0.f;
 bHangarBlending=!bInstant;
 if(bInstant){
     const FTransform View=GetHangarCameraTarget();
     HangarCamera->SetActorLocationAndRotation(View.GetLocation(),View.GetRotation());
 }
}

void AIDController::HangarDragBegin()
{
 if(!bFrontEndOpen || !HangarCamera) return;
 bHangarDragging=true;
 HangarVelocity=FVector2D::ZeroVector;
}

void AIDController::HangarDrag(FVector2D DeltaPixels)
{
 if(!bFrontEndOpen || !HangarCamera || !bHangarDragging || DeltaPixels.ContainsNaN()) return;
 if(HangarFocusedBay==INDEX_NONE) HangarOverviewYaw=FIDHangarCamera::ClampOverviewYaw(HangarOverviewYaw+float(DeltaPixels.X)*.25f);
 else HangarOrbit=FIDHangarCamera::ApplyDrag(HangarOrbit,DeltaPixels,.25f);
}

void AIDController::HangarDragEnd(FVector2D VelocityPixelsPerSec)
{
 if(!bFrontEndOpen || !HangarCamera || !bHangarDragging) return;
 bHangarDragging=false;
 HangarVelocity=HangarFocusedBay!=INDEX_NONE && !VelocityPixelsPerSec.ContainsNaN()?VelocityPixelsPerSec*.25f:FVector2D::ZeroVector;
}

void AIDController::HangarZoom(float WheelOrPinchDelta)
{
 if(bFrontEndOpen && HangarCamera && HangarFocusedBay!=INDEX_NONE && FMath::IsFinite(WheelOrPinchDelta))
     HangarOrbit=FIDHangarCamera::Zoom(HangarOrbit,WheelOrPinchDelta);
}

FTransform AIDController::GetHangarCameraTarget() const
{
 if(HangarFocusedBay!=INDEX_NONE) return FIDHangarCamera::OrbitTransform(HangarPivot,HangarOrbit);
 const FTransform Overview=HangarDisplay->GetOverviewCamera();
 const FQuat Pan(FVector::UpVector,FMath::DegreesToRadians(HangarOverviewYaw));
 return FTransform(Pan*Overview.GetRotation(),Overview.GetLocation());
}

bool AIDController::UpdateHangarCamera(float DeltaSeconds)
{
 if(!bFrontEndOpen || !HangarCamera || !HangarDisplay) return false;
 const float Dt=FMath::Max(0.f,DeltaSeconds);
 if(!bHangarDragging){
     if(HangarFocusedBay==INDEX_NONE) HangarOverviewYaw*=FMath::Exp(-7.f*Dt);
     else HangarOrbit=FIDHangarCamera::ApplyInertia(HangarOrbit,HangarVelocity,Dt);
 }
 const FTransform Target=GetHangarCameraTarget();
 FTransform View=Target;
 if(bHangarBlending){
     HangarBlendElapsed+=Dt;
     View=FIDHangarCamera::Blend(HangarBlendFrom,Target,HangarBlendElapsed/.5f);
     bHangarBlending=HangarBlendElapsed<.5f;
 }
 HangarCamera->SetActorLocationAndRotation(View.GetLocation(),View.GetRotation());
 // Core ticker uses real frame time even while world simulation is paused.
 // Refresh the cached POV too, so Slate projection and rendering see this frame.
 if(PlayerCameraManager && GetWorld()->IsPaused()) PlayerCameraManager->UpdateCamera(Dt);
 return true;
}

bool AIDController::ProjectHangarBay(int32 Bay,FVector2D& OutPad,FVector2D& OutTop) const
{
 if(!HangarDisplay || Bay<0 || Bay>=AIDHangarDisplay::BayCount || !GetWorld()->GetGameViewport()) return false;
 return ProjectWorldLocationToScreen(HangarDisplay->GetPadTop(Bay),OutPad,true) && ProjectWorldLocationToScreen(HangarDisplay->GetRobotTop(Bay),OutTop,true);
}

void AIDController::DestroyHangar()
{
 if(HangarTicker.IsValid()) GetWorld()->bIsCameraMoveableWhenPaused=bHangarPreviousCameraMoveableWhenPaused;
 FTSTicker::GetCoreTicker().RemoveTicker(HangarTicker);
 HangarTicker.Reset();
 bHangarBlending=false;
 bHangarDragging=false;
 HangarVelocity=FVector2D::ZeroVector;
 if(HangarCamera){ HangarCamera->Destroy(); HangarCamera=nullptr; }
 if(HangarDisplay){ HangarDisplay->Destroy(); HangarDisplay=nullptr; }
}

void AIDController::PreviewRobot(int32 Archetype)
{
 if(!bFrontEndOpen || Archetype<0 || Archetype>2) return;
 SelectedArchetype=Archetype;
 if(AIDRobot* Robot=Cast<AIDRobot>(GetPawn())) Robot->ConfigureLoadout(Archetype);
}

void AIDController::SelectFrontEndWeapon(int32 Id)
{
 if(bFrontEndOpen && IDWeaponCatalog::CanEquip(Id,false)) FrontEndWeapon=Id;
}

bool AIDController::DeployFromFrontEnd()
{
 if(!bFrontEndOpen) return false;
 UIDProgression* Progress=GetGameInstance()?GetGameInstance()->GetSubsystem<UIDProgression>():nullptr;
 if(!Progress || Progress->GetPilotName().IsEmpty()) return false;
 AIDRobot* Robot=Cast<AIDRobot>(GetPawn());
 if(!Robot || !Robot->IsAlive()) return false;
 FIDLoadoutSnapshot Build;
 if(!Progress->GetCombatBuild(Progress->GetSelectedSlot(),Build)) return false;
 AIDGameMode* Mode=GetWorld()->GetAuthGameMode<AIDGameMode>();
 if(!Mode || !GetPlayerState<AIDPlayerState>()) return false;
 TArray<FIDMatchRosterSlot> Roster;
 for(int32 I=0;I<5;++I){
     if(Progress->GetEquippedRobot(I)==INDEX_NONE) continue;
     FIDLoadoutSnapshot B; if(!Progress->GetCombatBuild(I,B)) return false;
     FIDMatchRosterSlot Slot; Slot.SlotId=I; Slot.InstanceId=B.RobotId; Slot.Chassis=B.Archetype; Roster.Add(Slot);
 }
 FIDMatchRosterSlot Titan; Titan.SlotId=5; Titan.InstanceId=FGuid::NewGuid(); Titan.Chassis=3; Roster.Add(Titan);
 Mode->ResetRound();
 if(!Mode->ConfigureMatch(FrontEndMode)) return false;
 if(!Mode->RegisterRoster(this,Roster)) return false;
 ServerRequestDeployment_Implementation(Progress->GetSelectedSlot(),-1);
 Robot=Cast<AIDRobot>(GetPawn()); if(!Robot) return false;
 if(APlayerState* State=PlayerState) State->SetPlayerName(Progress->GetPilotName());
 if(FrontEnd.IsValid()){
     if(UGameViewportClient* Viewport=GetWorld()->GetGameViewport()) Viewport->RemoveViewportWidgetContent(FrontEnd.ToSharedRef());
     FrontEnd.Reset();
 }
 bFrontEndOpen=false; bHasDeployed=true;
 SetViewTarget(Robot);
 DestroyHangar();
 Robot->EnableInput(this);
 bShowMouseCursor=false;
 SetInputMode(FInputModeGameOnly());
 SetPause(false);
 return true;
}

void AIDController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
 if(FrontEnd.IsValid()){
     if(UGameViewportClient* Viewport=GetWorld()->GetGameViewport()) Viewport->RemoveViewportWidgetContent(FrontEnd.ToSharedRef());
     FrontEnd.Reset();
 }
 DestroyHangar();
 Super::EndPlay(EndPlayReason);
}

void AIDController::AddYawInput(float Value)
{
 Super::AddYawInput(Value*FMath::Clamp(AimSensitivity,.25f,2.f));
}
void AIDController::AddPitchInput(float Value)
{
 Super::AddPitchInput(Value*FMath::Clamp(AimSensitivity,.25f,2.f)*(bInvertAim?-1.f:1.f));
}
void AIDController::SetAimSettings(float Sensitivity,bool Invert)
{
 if(!FMath::IsFinite(Sensitivity)) return;
 AimSensitivity=FMath::Clamp(Sensitivity,.25f,2.f);
 bInvertAim=Invert;
 SaveConfig();
}

void AIDController::ServerRequestDeployment_Implementation(int32 SlotId,int32 BeaconIndex)
{
 AIDGameMode* Mode=GetWorld()->GetAuthGameMode<AIDGameMode>();
 if(!Mode) return;
 FIDLoadoutSnapshot Build;
 const bool LocalBuild=GetNetMode()==NM_Standalone && SlotId>=0 && SlotId<5;
 if(LocalBuild){
     UIDProgression* P=GetGameInstance()->GetSubsystem<UIDProgression>();
     const AIDPlayerState* PS=GetPlayerState<AIDPlayerState>();
     if(!P || !PS || !P->GetCombatBuild(SlotId,Build)) return;
     const auto* Slot=PS->Roster.FindByPredicate([SlotId](const FIDMatchRosterSlot& S){ return S.SlotId==SlotId; });
     if(!Slot || Slot->InstanceId!=Build.RobotId || Slot->Chassis!=Build.Archetype) return;
 }
 if(!Mode->RequestDeployment(this,SlotId,BeaconIndex)) return;
 if(LocalBuild) if(AIDRobot* R=Cast<AIDRobot>(GetPawn())){
     if(!R->ApplyCombatLoadout(Build.Archetype,Build.WeaponIds) || !R->ApplySupportBuild(Build)){
         UnPossess(); R->Destroy(); return;
     }
 }
 SetInputMode(FInputModeGameOnly()); bShowMouseCursor=false;
}
