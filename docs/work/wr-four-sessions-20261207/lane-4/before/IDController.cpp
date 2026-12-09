#include "IDController.h"
#include "IDHUD.h"
AIDController::AIDController(){ bEnableTouchEvents=true; bEnableClickEvents=true; bShowMouseCursor=false; }
void AIDController::ServerChooseRobot_Implementation(int32 Archetype){ if(Archetype>=0 && Archetype<3) SelectedArchetype=Archetype; }

#include "IDGameState.h"
void AIDController::ServerRestartRound_Implementation(){
 if(const AIDGameState* GS=GetWorld()->GetGameState<AIDGameState>()) if(GS->bMatchEnded) GetWorld()->ServerTravel(GetNetMode()==NM_ListenServer?TEXT("/Game/Maps/Arena?listen"):TEXT("/Game/Maps/Arena"));
}

#include "IDFrontEnd.h"
#include "IDRobot.h"
#include "IDProgression.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerState.h"

void AIDController::Tick(float DeltaSeconds)
{
 Super::Tick(DeltaSeconds);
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
 HangarCamera=GetWorld()->SpawnActor<ACameraActor>(Params);
 if(HangarCamera){
     const FVector Target=Robot->GetActorLocation()+FVector(0,0,-15);
     const FVector Location=Target+Robot->GetActorForwardVector()*820+Robot->GetActorRightVector()*360+FVector(0,0,120);
     HangarCamera->SetActorLocationAndRotation(Location,(Target-Location).Rotation());
     HangarCamera->GetCameraComponent()->SetFieldOfView(48);
     SetViewTarget(HangarCamera);
 }
 bShowMouseCursor=true;
 if(UGameViewportClient* Viewport=GetWorld()->GetGameViewport()){
     SAssignNew(FrontEnd,SIDFrontEnd).Owner(this);
     Viewport->AddViewportWidgetContent(FrontEnd.ToSharedRef(),100);
     SetInputMode(FInputModeUIOnly().SetWidgetToFocus(FrontEnd).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock));
 }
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
 PreviewRobot(Progress->GetEquippedRobot(Progress->GetSelectedSlot()));
 Robot->EquipWeapon(FrontEndWeapon);
 if(APlayerState* State=PlayerState) State->SetPlayerName(Progress->GetPilotName());
 if(FrontEnd.IsValid()){
     if(UGameViewportClient* Viewport=GetWorld()->GetGameViewport()) Viewport->RemoveViewportWidgetContent(FrontEnd.ToSharedRef());
     FrontEnd.Reset();
 }
 bFrontEndOpen=false; bHasDeployed=true;
 SetViewTarget(Robot);
 if(HangarCamera){ HangarCamera->Destroy(); HangarCamera=nullptr; }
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
 if(HangarCamera){ HangarCamera->Destroy(); HangarCamera=nullptr; }
 Super::EndPlay(EndPlayReason);
}
