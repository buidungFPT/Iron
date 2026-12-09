#include "IDHUD.h"
#include "IDRobot.h"
#include "IDTargetingComponent.h"
#include "IDController.h"
#include "IDGameState.h"
#include "IDGameMode.h"
#include "IDProgression.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "InputCoreTypes.h"
namespace { const FLinearColor Panel(.025,.045,.065,.95), Cyan(.1,.8,.95), Orange(1,.35,.12), Muted(.55,.65,.72); }
void AIDHUD::Rect(float X,float Y,float W,float H,FLinearColor C){ DrawRect(C,X*Scale,Y*Scale,W*Scale,H*Scale); }
void AIDHUD::Label(const FString& Text,float X,float Y,float Size,FLinearColor C){ DrawText(Text,C,X*Scale,Y*Scale,GEngine->GetSmallFont(),Size*Scale,false); }
bool AIDHUD::Button(const FString& Text,float X,float Y,float W,float H,const TArray<FVector2D>& Clicks){ Rect(X,Y,W,H,Panel); Rect(X,Y,3,H,Cyan); Label(Text,X+12,Y+H*.3f,1.25f); for(FVector2D P:Clicks) if(P.X>=X && P.X<=X+W && P.Y>=Y && P.Y<=Y+H) return true; return false; }
void AIDHUD::DrawHUD(){
 Super::DrawHUD(); if(!Canvas || !PlayerOwner) return;
 if(const AIDController* PC=Cast<AIDController>(PlayerOwner)) if(PC->IsFrontEndOpen()) return;
 Scale=FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/720.f); if(Scale<=0) return;
 AIDRobot* Robot=Cast<AIDRobot>(PlayerOwner->GetPawn()); AIDGameState* GS=GetWorld()->GetGameState<AIDGameState>(); AIDPlayerState* PS=PlayerOwner->GetPlayerState<AIDPlayerState>();
 UIDProgression* Progress=GetGameInstance()->GetSubsystem<UIDProgression>();
 if(PlayerOwner->WasInputKeyJustPressed(EKeys::H)) bHangar=!bHangar;
 PlayerOwner->bShowMouseCursor=bHangar || (GS && GS->bMatchEnded);
 TArray<FVector2D> Clicks; bool FireTouch=false; FVector2D Move=FVector2D::ZeroVector;
 for(int32 I=0;I<10;++I){ float X=0,Y=0; bool Pressed=false; PlayerOwner->GetInputTouchState(static_cast<ETouchIndex::Type>(I),X,Y,Pressed); FVector2D P(X/Scale,Y/Scale);
 if(Pressed && !PreviousTouch[I]) Clicks.Add(P);
 if(Pressed && !bHangar && Robot && (!GS || !GS->bMatchEnded)){
 if(P.X<320 && P.Y>380){ Move=FVector2D(FMath::Clamp((P.X-165)/90.f,-1.f,1.f),FMath::Clamp((560-P.Y)/90.f,-1.f,1.f)); }
 else if(P.X>1070 && P.Y>490 && P.Y<620) FireTouch=true;
 else if(P.X>400 && P.Y>150 && P.Y<490 && PreviousTouch[I]) Robot->SetLookInput((P-PreviousPosition[I])*.15f);
 }
 PreviousPosition[I]=P; PreviousTouch[I]=Pressed;
 }
 if(Robot){ Robot->SetMoveInput(Move); if(FireTouch && !bTouchFire) Robot->StartFire(); if(!FireTouch && bTouchFire) Robot->StopFire(); }
 bTouchFire=FireTouch;
 if(PlayerOwner->WasInputKeyJustPressed(EKeys::LeftMouseButton)){ float X,Y; if(PlayerOwner->GetMousePosition(X,Y)) Clicks.Add(FVector2D(X/Scale,Y/Scale)); }
 Rect(0,0,1280,82,Panel); Label(TEXT("IRON / DAWN"),24,18,2.f,Cyan); Label(TEXT("DESERT RELAY / HOLD POINTS / 6 v 6"),24,51,.95f,Muted);
 if(GS){ Label(FString::Printf(TEXT("%04d"),GS->BlueHoldSeconds),440,20,2.f,Cyan); Label(FString::Printf(TEXT("%02d:%02d"),GS->RemainingSeconds/60,GS->RemainingSeconds%60),600,22,1.7f); Label(FString::Printf(TEXT("%04d"),GS->RedHoldSeconds),760,20,2.f,Orange);
 for(int32 I=0;I<GS->BeaconOwners.Num();++I){ FLinearColor C=GS->BeaconOwners[I]<0?Muted:(GS->BeaconOwners[I]==0?Cyan:Orange); Rect(508+I*52,94,42,32,Panel); Label(FString::Chr('A'+I),522+I*52,99,1.3f,C); if(GS->BeaconContested[I]) Label(TEXT("!"),540+I*52,99,1.3f,Orange); }
 }
 if(GS && Robot && !bHangar && !GS->bMatchEnded){
 Label(TEXT("10 MIN / HOLD EACH BEACON: +1 POINT PER SECOND"),405,134,.9f,Muted);
 for(int32 I=0;I<GS->BeaconOwners.Num();++I){
 if(FVector::DistSquared2D(Robot->GetActorLocation(),AIDGameMode::BeaconLocation(I))>=FMath::Square(650.f)) continue;
 const float P=GS->BeaconProgress[I];
 const FLinearColor CaptureColor=P<0.f?Cyan:Orange;
 Rect(475,172,330,58,Panel);
 const bool Owned=GS->BeaconOwners[I]==Robot->TeamId;
 const FString Status=GS->BeaconContested[I]?TEXT("CONTESTED / SCORING PAUSED"):(Owned?TEXT("HELD / +1 POINT PER SECOND"):TEXT("CAPTURING"));
 Label(FString::Printf(TEXT("%c / %s"),'A'+I,*Status),487,180,1.f,GS->BeaconContested[I]?Orange:CaptureColor);
 Rect(487,211,306,7,Muted*.3f);
 Rect(640,211,FMath::Abs(P)*153,7,CaptureColor);
 if(P<0.f){ Rect(640,211,FMath::Abs(P)*153,7,Muted*.3f); Rect(640-FMath::Abs(P)*153,211,FMath::Abs(P)*153,7,CaptureColor); }
 }
 }
 if(Button(TEXT("HANGAR [H]"),1080,18,175,45,Clicks)){ bHangar=!bHangar; if(Robot) Robot->StopFire(); }
 const bool Blocked=bHangar || (GS && GS->bMatchEnded);
 if(Robot && (InputPawn.Get()!=Robot || bCombatBlocked!=Blocked)){
 if(Blocked){ Robot->StopFire(); Robot->DisableInput(PlayerOwner); Robot->SetMoveInput(FVector2D::ZeroVector); }
 else Robot->EnableInput(PlayerOwner);
 InputPawn=Robot; bCombatBlocked=Blocked;
 }
 if(Robot && !bHangar && (!GS || !GS->bMatchEnded)){
 if(Button(FString::Printf(TEXT("%s / %d"),*Robot->GetWeaponDefinition().Name,Robot->Ammo),850,150,400,42,Clicks)) Robot->CycleWeapon();
 if(Button(FString::Printf(TEXT("RELOAD %.1f [R]"),Robot->ReloadRemaining),1000,202,250,42,Clicks)) Robot->ReloadWeapon();
 if(Button(FString::Printf(TEXT("MODULE %.0f [E]"),Robot->ModuleCooldown),1000,254,250,42,Clicks)) Robot->ActivateModule();
 if(UIDTargetingComponent* Lock=Robot->FindComponentByClass<UIDTargetingComponent>()){
 if(Button(TEXT("NEXT TARGET [T]"),1000,306,250,42,Clicks)) Lock->CycleTarget();
 if(AIDRobot* Selected=Lock->GetSelectedTarget()){
 Label(FString::Printf(TEXT("TARGET %.0fm / HULL %d / SHIELD %d"),FVector::Dist(Robot->GetActorLocation(),Selected->GetActorLocation())/100.f,FMath::RoundToInt(Selected->Health),FMath::RoundToInt(Selected->Shield)),850,362,1.f,Orange);
 FVector2D Screen;
 if(PlayerOwner->ProjectWorldLocationToScreen(Selected->GetActorLocation(),Screen)){
 const float X=Screen.X/Scale,Y=Screen.Y/Scale;
 Rect(X-45,Y-50,20,3,Orange); Rect(X-45,Y-50,3,20,Orange);
 Rect(X+25,Y-50,20,3,Orange); Rect(X+42,Y-50,3,20,Orange);
 Rect(X-45,Y+30,20,3,Orange); Rect(X-45,Y+13,3,20,Orange);
 Rect(X+25,Y+30,20,3,Orange); Rect(X+42,Y+13,3,20,Orange);
 }
 }else Label(TEXT("NO TARGET / AIM AT AN ENEMY"),850,362,1.f,Muted);
 }
 }
 if(GS && GS->bMatchEnded){
 if(!bRewarded && Progress && PS){ Progress->AwardMatch(GS->WinningTeam==PS->TeamId,PS->Kills); bRewarded=true; }
 Rect(300,230,680,220,Panel); Label(GS->WinningTeam<0?TEXT("DRAW"):(PS && GS->WinningTeam==PS->TeamId?TEXT("VICTORY"):TEXT("DEFEAT")),510,260,3.f,Cyan); Label(TEXT("Round complete. Open hangar to upgrade."),375,340,1.5f); if(Button(TEXT("NEXT ROUND"),510,385,250,48,Clicks)) if(AIDController* PC=Cast<AIDController>(PlayerOwner)) PC->ServerRestartRound();
 }else if(Robot){
 Rect(24,630,330,65,Panel); Rect(38,646,300,10,FLinearColor(.15,.2,.25)); Rect(38,646,300*FMath::Clamp(Robot->Health/Robot->MaxHealth,0.f,1.f),10,Cyan); Rect(38,663,300*FMath::Clamp(Robot->Shield/FMath::Max(1.f,Robot->MaxShield),0.f,1.f),5,FLinearColor(.5,.6,1)); Label(FString::Printf(TEXT("HULL %d  /  SHIELD %d"),FMath::RoundToInt(Robot->Health),FMath::RoundToInt(Robot->Shield)),38,677,1.f);
 Rect(632,354,16,2,Cyan); Rect(639,347,2,16,Cyan);
 Rect(92,487,145,145,FLinearColor(.04,.1,.14,.42)); Label(TEXT("MOVE"),137,549,1.3f,Muted);
 if(Button(TEXT("FIRE"),1080,500,150,110,Clicks)){};
 if(Button(FString::Printf(TEXT("ABILITY %.0f [SPACE]"),Robot->AbilityCooldown),850,570,210,52,Clicks) && !bHangar) Robot->ActivateAbility();
 if(Button(FString::Printf(TEXT("ORBITAL %.0f [Q]"),Robot->OrbitalCharge),850,635,210,52,Clicks) && !bHangar) Robot->ActivateOrbital();
 if(Button(FString::Printf(TEXT("TITAN %.0f"),Robot->TitanCharge),1080,635,150,52,Clicks) && !bHangar) Robot->ActivateTitan();
 Label(TEXT("WASD / drag left: move    Mouse / drag right: aim"),395,691,1.f,Muted);
 }else Label(TEXT("REDEPLOYING IN A FEW SECONDS..."),440,350,1.8f,Cyan);
 if(bHangar && Progress){
 Rect(120,140,1040,470,FLinearColor(.015,.025,.04,.99)); Label(TEXT("HANGAR / FIELD OPERATIONS"),150,163,2.f,Cyan);
 if(Button(bArsenal?TEXT("ROBOT BAYS"):TEXT("ARSENAL / 300"),900,155,230,40,Clicks)) bArsenal=!bArsenal;
 if(bArsenal){
 Label(TEXT("ORIGINAL ARSENAL / 30 FAMILIES / 5 MOUNTS"),150,210,1.2f,Muted);
 const TCHAR* Mounts[]={TEXT("LIGHT"),TEXT("MEDIUM"),TEXT("HEAVY"),TEXT("BETA"),TEXT("ALPHA")};
 for(int32 M=0;M<5;++M) if(Button(FString::Printf(TEXT("%s%s"),M==ArsenalMount?TEXT("> "):TEXT(""),Mounts[M]),150+M*140,242,130,35,Clicks)){ ArsenalMount=M; ArsenalPage=0; }
 if(Button(bOverdrive?TEXT("OVERDRIVE"):TEXT("STANDARD"),870,242,260,35,Clicks)){ bOverdrive=!bOverdrive; }
 for(int32 Row=0;Row<6;++Row){
 const int32 Family=ArsenalPage*6+Row;
 const FIDWeaponDefinition& W=IDWeaponCatalog::Get((bOverdrive?150:0)+ArsenalMount*30+Family);
 const float Y=292+Row*42;
 const bool Fits=Robot && IDWeaponCatalog::CanEquip(W.Id,Robot->bTitan);
 Label(W.Name,150,Y+4,1.1f,Robot && Robot->WeaponIndex==W.Id?Cyan:FLinearColor::White);
 Label(FString::Printf(TEXT("%.0f dmg x%d | %.0fm | %d rounds | %.1fs reload"),W.Damage,W.Pellets,W.Range/100.f,W.Magazine,W.Reload),500,Y+4,.95f,Muted);
 if(Button(Robot && Robot->WeaponIndex==W.Id?TEXT("EQUIPPED"):Fits?TEXT("EQUIP"):TEXT("OTHER MOUNT"),950,Y,180,34,Clicks) && Fits) Robot->EquipWeapon(W.Id);
 }
 if(Button(TEXT("< PREVIOUS"),150,553,180,36,Clicks)) ArsenalPage=(ArsenalPage+4)%5;
 Label(FString::Printf(TEXT("PAGE %d / 5"),ArsenalPage+1),365,563,1.f,Muted);
 if(Button(TEXT("NEXT >"),510,553,180,36,Clicks)) ArsenalPage=(ArsenalPage+1)%5;
 Label(Robot && Robot->ReloadRemaining>0.f?TEXT("Weapon fitting... wait for reload."):TEXT("Equip applies to this deployment. Beta/Alpha require Titan."),710,565,.9f,Muted);
 }else{
 Label(FString::Printf(TEXT("Credits %d    Pilot level %d"),Progress->GetCredits(),Progress->GetLevel()),150,206,1.5f);
 const TCHAR* Names[]={TEXT("ASSAULT"),TEXT("SCOUT"),TEXT("HEAVY")};
 for(int32 I=0;I<5;++I){ float X=150+I*198; Rect(X,255,182,240,Panel); Label(FString::Printf(TEXT("BAY %d%s"),I+1,I==Progress->GetSelectedSlot()?TEXT(" / ACTIVE"):TEXT("")),X+12,270,1.3f,Cyan); int32 Type=Progress->GetEquippedRobot(I); Label(Names[FMath::Clamp(Type,0,2)],X+12,310,1.5f); Label(FString::Printf(TEXT("Level %d"),Progress->GetRobotLevel(I)),X+12,346,1.2f,Muted);
 if(Button(TEXT("SELECT"),X+8,380,166,38,Clicks)){ Progress->SelectSlot(I); if(AIDController* PC=Cast<AIDController>(PlayerOwner)) PC->ServerChooseRobot(Type); }
 if(Button(TEXT("CHANGE CLASS"),X+8,426,166,38,Clicks)){ Progress->EquipRobot(I,(Type+1)%3); if(I==Progress->GetSelectedSlot()) if(AIDController* PC=Cast<AIDController>(PlayerOwner)) PC->ServerChooseRobot(Progress->GetEquippedRobot(I)); }
 if(Button(FString::Printf(TEXT("UPGRADE %d"),250*Progress->GetRobotLevel(I)),X+8,507,166,40,Clicks)) Progress->UpgradeRobot(I);
 }
 Label(TEXT("Class selection applies on redeploy. Local upgrade records; online combat uses equal base stats."),150,571,1.1f,Muted);
 }
 }
}
