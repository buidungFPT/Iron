#include "IDHUD.h"
#include "IDRobot.h"
#include "IDTargetingComponent.h"
#include "IDController.h"
#include "IDGameState.h"
#include "IDGameMode.h"
#include "IDProgression.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Fonts/SlateFontInfo.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/SlateRenderer.h"
#include "Fonts/FontMeasure.h"
#include "Engine/GameInstance.h"
#include "InputCoreTypes.h"
#include "EngineUtils.h"
#include "IDMatchRules.h"
#include "IDWeaponCatalog.h"
#include "Engine/Texture2D.h"
#include "UObject/ConstructorHelpers.h"
namespace IDHitFeedback {
EIDHitMarkerKind DamageKind(float ShieldDamage,float HullDamage,bool bDead){ return bDead?EIDHitMarkerKind::Kill:(HullDamage>0.f || ShieldDamage<=0.f?EIDHitMarkerKind::Body:EIDHitMarkerKind::Shield); }
bool IsLowAmmo(int32 Ammo,int32 MaxAmmo){ return Ammo<=MaxAmmo*.25f; }
void AddDamage(FIDDamageAggregate& A, float Damage, double Now){ if(!FMath::IsFinite(Damage)||Damage<=0.f)return; if(A.WindowStart<0.0 || Now-A.WindowStart>0.3){A.Total=0.f;A.Hits=0;A.WindowStart=Now;} A.Total+=Damage; ++A.Hits; }
float IncomingAngleDegrees(const FVector& Forward,const FVector& Right,const FVector& SourceDirection){ const FVector D=SourceDirection.GetSafeNormal2D(); if(D.IsNearlyZero()) return 0.f; return FMath::RadiansToDegrees(FMath::Atan2(FVector::DotProduct(Right,D),FVector::DotProduct(Forward,D))); }
FLinearColor MarkerColor(EIDHitMarkerKind Kind){ switch(Kind){case EIDHitMarkerKind::Shield:return FLinearColor(.15f,.75f,1.f); case EIDHitMarkerKind::Kill:return FLinearColor(1.f,.25f,.08f); default:return FLinearColor(1.f,.85f,.25f);} }
float FadeAlpha(double Now,double Start,float Duration){ return Start<0.0?0.f:FMath::Clamp(1.f-float((Now-Start)/FMath::Max(.001f,Duration)),0.f,1.f); }
FString FormatDecimalVN(float Value){ FString S=FString::Printf(TEXT("%.1f"),Value); S.ReplaceInline(TEXT("."),TEXT(",")); return S; }
FString FormatAmmo(int32 Ammo,int32 MaxAmmo,float Reload){ if(Reload>0.f) return FString::Printf(TEXT("ĐANG NẠP %s giây"),*FormatDecimalVN(Reload)); if(Ammo<=0) return TEXT("HẾT ĐẠN"); return FString::Printf(TEXT("%d / %d"),Ammo,MaxAmmo); }
// Canvas text needs a UFont (FCanvasTextItem::HasValidText); the engine Roboto font uses the runtime cache, so Vietnamese glyphs render.
FSlateFontInfo HUDFont(int32 Size){ return FSlateFontInfo(GEngine?GEngine->GetMediumFont():nullptr,Size,TEXT("Regular")); }
}
namespace { const FLinearColor Panel(.025,.045,.065,.82), Cyan(.1,.8,.95), Orange(1,.35,.12), Muted(.55,.65,.72), Ally(.15,.72,1.f), Enemy(1.f,.22,.16), HealthGreen(.25,.9,.55), Ink(.01,.02,.03,.55);
 constexpr float StickRadius=80.f, FireRadius=70.f, ClusterRadius=135.f, SmallButton=28.f;
 FVector2D ClusterPos(const FVector2D& Fire,float Degrees){ const float A=FMath::DegreesToRadians(Degrees); return Fire+FVector2D(FMath::Cos(A),-FMath::Sin(A))*ClusterRadius; }
 // Bottom-right action cluster around the fire button (screen angles, 90 = straight up).
 constexpr float TargetAngle=60.f, WeaponAngles[3]={92.f,119.f,146.f}, ReloadAngle=173.f, ModuleAngle=200.f, AbilityAngle=227.f, OrbitalAngle=254.f;
}
namespace IDMatchHUD {
float ArmourWidth(float LayoutWidth){ return FMath::Min(260.f,LayoutWidth*.5f-330.f-24.f-20.f); }
float CircleTextScale(FVector2D Extent,float Radius,float OffsetY){
 const float Inner=FMath::Max(0.f,Radius-4.f);
 auto Fits=[&](float S){ return FMath::Square(Extent.X*S*.5f)+FMath::Square(FMath::Abs(OffsetY)+Extent.Y*S*.5f)<=Inner*Inner; };
 if(Fits(1.f)) return 1.f;
 float Low=0.f,High=1.f;
 for(int32 I=0;I<20;++I){ const float Mid=(Low+High)*.5f; if(Fits(Mid)) Low=Mid; else High=Mid; }
 return Low;
}
float TargetInfoX(float X,float HalfWidth,float InfoWidth,float LayoutWidth){
 const float Right=X+HalfWidth+10.f;
 return FMath::Clamp(Right+InfoWidth<=LayoutWidth?Right:X-HalfWidth-10.f-InfoWidth,0.f,FMath::Max(0.f,LayoutWidth-InfoWidth));
}
bool ReserveName(const FBox2D& Bounds,TArray<FBox2D>& Occupied){
 for(const FBox2D& Other:Occupied) if(Bounds.Intersect(Other)) return false;
 Occupied.Add(Bounds); return true;
}
float LayoutScale(float SizeX,float SizeY){ return SizeX>0.f && SizeY>0.f ? FMath::Min(SizeX/1280.f,SizeY/720.f) : 0.f; }
FVector2D VirtualSize(float SizeX,float SizeY){ const float S=LayoutScale(SizeX,SizeY); return S>0.f?FVector2D(SizeX/S,SizeY/S):FVector2D(1280.f,720.f); }
FVector2D StickVector(const FVector2D& Touch,const FVector2D& Center,float Radius){ if(Radius<=0.f) return FVector2D::ZeroVector; FVector2D V((Touch.X-Center.X)/Radius,(Center.Y-Touch.Y)/Radius); if(V.SizeSquared()>1.f) V.Normalize(); return V; }
EIDDeployCard DeployCardState(int32 SlotId,bool bSpent,bool bHasRobot,float TitanCharge,bool bTitanDeployed){
 if(bSpent) return EIDDeployCard::Spent;
 if(SlotId==5 && (TitanCharge<100.f || bTitanDeployed)) return EIDDeployCard::TitanLocked;
 return IDMatchRules::CanDeploy(SlotId,bSpent,bHasRobot,false,TitanCharge,bTitanDeployed)?EIDDeployCard::Ready:EIDDeployCard::Waiting;
}
FString ChassisName(int32 Chassis){ static const TCHAR* Names[]={TEXT("SCORPION"),TEXT("RONIN"),TEXT("FENRIR"),TEXT("TITAN")}; return Chassis>=0 && Chassis<4?Names[Chassis]:TEXT("ROBOT"); }
float ScoreFill(bool bTickets,int32 Own,int32 Other){ if(bTickets) return FMath::Clamp(Own/1000.f,0.f,1.f); const int32 Total=FMath::Max(0,Own)+FMath::Max(0,Other); return Total>0?FMath::Clamp(float(FMath::Max(0,Own))/Total,0.f,1.f):0.f; }
FString CardPortraitPath(int32 Chassis){ static const TCHAR* Names[]={TEXT("scorpion"),TEXT("ronin"),TEXT("fenrir"),TEXT("titan")}; return Chassis>=0 && Chassis<4?FString::Printf(TEXT("/Game/UI/RobotCards/T_Card_%s.T_Card_%s"),Names[Chassis],Names[Chassis]):FString(); }
FString FormatClock(int32 Seconds){ Seconds=FMath::Max(0,Seconds); return FString::Printf(TEXT("%02d:%02d"),Seconds/60,Seconds%60); }
}
AIDHUD::AIDHUD(){
 static ConstructorHelpers::FObjectFinder<UTexture2D> Scorpion(*IDMatchHUD::CardPortraitPath(0)), Ronin(*IDMatchHUD::CardPortraitPath(1)), Fenrir(*IDMatchHUD::CardPortraitPath(2)), Titan(*IDMatchHUD::CardPortraitPath(3));
 CardPortraits={Scorpion.Object,Ronin.Object,Fenrir.Object,Titan.Object};
}
void AIDHUD::Rect(float X,float Y,float W,float H,FLinearColor C){ DrawRect(C,X*Scale,Y*Scale,W*Scale,H*Scale); }
void AIDHUD::Label(const FString& Text,float X,float Y,float Size,FLinearColor C,bool bCenter){
 const FSlateFontInfo Font=IDHitFeedback::HUDFont(FMath::Max(1,FMath::RoundToInt(14.f*Size*Scale)));
 FCanvasTextItem Shadow(FVector2D(X*Scale+1.f,Y*Scale+1.f),FText::FromString(Text),Font,FLinearColor(0.f,0.f,0.f,C.A*.8f)); Shadow.bCentreX=Shadow.bCentreY=bCenter; Canvas->DrawItem(Shadow);
 FCanvasTextItem Item(FVector2D(X*Scale,Y*Scale),FText::FromString(Text),Font,C); Item.bCentreX=Item.bCentreY=bCenter; Canvas->DrawItem(Item);
}
FVector2D AIDHUD::TextExtent(const FString& Text,float Size) const {
 const FSlateFontInfo Font=IDHitFeedback::HUDFont(FMath::Max(1,FMath::RoundToInt(14.f*Size*Scale)));
 return FSlateApplication::Get().GetRenderer()->GetFontMeasureService()->Measure(Text,Font)/Scale;
}
void AIDHUD::CircleLabel(const FString& Text,float X,float Y,float Size,float R,float Offset,FLinearColor C){
 // Re-measure after font-size rounding, including room for the one-pixel shadow.
 for(int32 I=0;I<16;++I){
  const float Fit=IDMatchHUD::CircleTextScale(TextExtent(Text,Size)+FVector2D(2.f/Scale),R,Offset);
  if(Fit>=.999f) break;
  Size=FMath::Max(1.f/(14.f*Scale),Size*Fit-.5f/(14.f*Scale));
 }
 Label(Text,X,Y+Offset,Size,C,true);
}
void AIDHUD::Circle(float X,float Y,float R,FLinearColor C){ FCanvasNGonItem Item(FVector2D(X,Y)*Scale,FVector2D(R*Scale),32,C); Item.BlendMode=SE_BLEND_Translucent; Canvas->DrawItem(Item); }
void AIDHUD::Line(FVector2D A,FVector2D B,float Thickness,FLinearColor C){ FCanvasLineItem Item(A*Scale,B*Scale); Item.SetColor(C); Item.LineThickness=Thickness*Scale; Canvas->DrawItem(Item); }
void AIDHUD::Ring(float X,float Y,float R,float Thickness,FLinearColor C){ constexpr int32 Segments=40; for(int32 I=0;I<Segments;++I){ const float A=2.f*PI*I/Segments,B=2.f*PI*(I+1)/Segments; Line(FVector2D(X+R*FMath::Cos(A),Y+R*FMath::Sin(A)),FVector2D(X+R*FMath::Cos(B),Y+R*FMath::Sin(B)),Thickness,C); } }
void AIDHUD::Frame(float X,float Y,float W,float H,float T,FLinearColor C){ Rect(X,Y,W,T,C); Rect(X,Y+H-T,W,T,C); Rect(X,Y,T,H,C); Rect(X+W-T,Y,T,H,C); }
void AIDHUD::RobotGlyph(float X,float Y,float Size,int32 Chassis,FLinearColor C){
 const float S=Size/100.f*(Chassis==3?1.2f:1.f); const float Wide=Chassis==2?1.25f:Chassis==1?.8f:1.f;
 auto Box=[&](float L,float T,float W,float H){ Rect(X+L*S,Y+T*S,W*S,H*S,C); };
 Box(-30*Wide,-42,60*Wide,30); Box(-11,-54,22,11);                       // hull + cockpit
 Box(-30*Wide-20,-38,18,9); Box(30*Wide+2,-38,18,9);                      // weapon pods
 Box(-24*Wide,-10,11,42); Box(13*Wide,-10,11,42);                         // legs
 Box(-28*Wide,32,19,6); Box(9*Wide,32,19,6);                              // feet
 if(Chassis==0){ Box(-40*Wide,-6,8,34); Box(32*Wide,-6,8,34); }            // scorpion outer legs
 if(Chassis==1) Box(30*Wide+12,-60,4,40);                                  // ronin blade
 if(Chassis==3){ Box(-30*Wide-28,-50,10,22); Box(30*Wide+18,-50,10,22); }  // titan shoulder guns
}
bool AIDHUD::RoundButton(const FString& Text,const FString& Sub,float X,float Y,float R,bool bEnabled,const TArray<FVector2D>& Clicks){
 Circle(X,Y,R,Panel); Ring(X,Y,R,2.f,bEnabled?Cyan:Muted*FLinearColor(1,1,1,.6f));
 CircleLabel(Text,X,Y,.68f,R,Sub.IsEmpty()?0.f:-7.f,bEnabled?FLinearColor::White:Muted);
 if(!Sub.IsEmpty()) CircleLabel(Sub,X,Y,.66f,R,9.f,bEnabled?Cyan:Orange);
 for(const FVector2D& P:Clicks) if(FVector2D::Distance(P,FVector2D(X,Y))<=R) return bEnabled;
 return false;
}
bool AIDHUD::Button(const FString& Text,float X,float Y,float W,float H,const TArray<FVector2D>& Clicks){ Rect(X,Y,W,H,Panel); Rect(X,Y,3,H,Cyan); Label(Text,X+W*.5f,Y+H*.5f,1.1f,FLinearColor::White,true); for(FVector2D P:Clicks) if(P.X>=X && P.X<=X+W && P.Y>=Y && P.Y<=Y+H) return true; return false; }
void AIDHUD::DrawHUD(){
 Super::DrawHUD(); if(!Canvas || !PlayerOwner) return;
 if(const AIDController* PC=Cast<AIDController>(PlayerOwner)) if(PC->IsFrontEndOpen()) return;
 Scale=IDMatchHUD::LayoutScale(Canvas->SizeX,Canvas->SizeY); if(Scale<=0) return;
 const FVector2D Layout=IDMatchHUD::VirtualSize(Canvas->SizeX,Canvas->SizeY); LayoutW=Layout.X; LayoutH=Layout.Y;
 AimCenter=FVector2D(LayoutW*.5f,LayoutH*.5f-5.f);
 AIDRobot* Robot=Cast<AIDRobot>(PlayerOwner->GetPawn()); AIDGameState* GS=GetWorld()->GetGameState<AIDGameState>(); AIDPlayerState* PS=PlayerOwner->GetPlayerState<AIDPlayerState>();
 if(PlayerOwner->WasInputKeyJustPressed(EKeys::H)) bHangar=!bHangar;
 PlayerOwner->bShowMouseCursor=!Robot || bHangar || (GS && GS->bMatchEnded);
 const bool Combat=Robot && !bHangar && (!GS || !GS->bMatchEnded);
 const FVector2D Fire(LayoutW-190.f,LayoutH-175.f);
 TArray<FVector2D> Controls;
 if(Combat){ for(float A:{TargetAngle,WeaponAngles[0],WeaponAngles[1],WeaponAngles[2],ReloadAngle,ModuleAngle,AbilityAngle,OrbitalAngle}) Controls.Add(ClusterPos(Fire,A)); Controls.Add(FVector2D(LayoutW-60.f,42.f)); }
 TArray<FVector2D> Clicks; bool FireTouch=false; FVector2D Move=FVector2D::ZeroVector;
 for(int32 I=0;I<10;++I){ float X=0,Y=0; bool Pressed=false; PlayerOwner->GetInputTouchState(static_cast<ETouchIndex::Type>(I),X,Y,Pressed); const FVector2D P(X/Scale,Y/Scale);
  if(Pressed && !PreviousTouch[I]){
   Clicks.Add(P); TouchRole[I]=ETouchRole::None;
   if(Combat){
    bool OnControl=false; for(const FVector2D& C:Controls) OnControl|=FVector2D::Distance(P,C)<=SmallButton+6.f;
    if(OnControl) TouchRole[I]=ETouchRole::Control;
    else if(FVector2D::Distance(P,Fire)<=FireRadius+6.f) TouchRole[I]=ETouchRole::Fire;
    else if(StickTouch<0 && P.X<LayoutW*.42f && P.Y>LayoutH*.4f){ TouchRole[I]=ETouchRole::Stick; StickTouch=I; StickCenter=FVector2D(FMath::Max(P.X,StickRadius+20.f),FMath::Min(P.Y,LayoutH-StickRadius-20.f)); StickKnob=StickCenter; }
    else TouchRole[I]=ETouchRole::Look;
   }
  }
  if(Pressed && Combat){
   if(TouchRole[I]==ETouchRole::Stick){ Move=IDMatchHUD::StickVector(P,StickCenter,StickRadius); StickKnob=StickCenter+FVector2D(Move.X,-Move.Y)*StickRadius; }
   else if(TouchRole[I]==ETouchRole::Fire) FireTouch=true;
   else if(TouchRole[I]==ETouchRole::Look && PreviousTouch[I]) Robot->SetLookInput((P-PreviousPosition[I])*.15f);
  }
  if(!Pressed){ if(StickTouch==I) StickTouch=-1; TouchRole[I]=ETouchRole::None; }
  PreviousPosition[I]=P; PreviousTouch[I]=Pressed;
 }
 if(Robot){ Robot->SetMoveInput(Move); if(FireTouch && !bTouchFire) Robot->StartFire(); if(!FireTouch && bTouchFire) Robot->StopFire(); }
 bTouchFire=FireTouch;
 if(PlayerOwner->WasInputKeyJustPressed(EKeys::LeftMouseButton)){ float X,Y; if(PlayerOwner->GetMousePosition(X,Y)) Clicks.Add(FVector2D(X/Scale,Y/Scale)); }
 const bool Blocked=bHangar || (GS && GS->bMatchEnded);
 if(Robot && (InputPawn.Get()!=Robot || bCombatBlocked!=Blocked)){
  if(Blocked){ Robot->StopFire(); Robot->DisableInput(PlayerOwner); Robot->SetMoveInput(FVector2D::ZeroVector); }
  else Robot->EnableInput(PlayerOwner);
  InputPawn=Robot; bCombatBlocked=Blocked;
 }
 if(GS) DrawTopBar(GS,Robot);
 if(GS && GS->bMatchEnded){
  const float CX=LayoutW*.5f,CY=LayoutH*.5f;
  Rect(0,0,LayoutW,LayoutH,FLinearColor(0,0,0,.4f)); Rect(CX-340,CY-120,680,240,Panel); Rect(CX-340,CY-120,680,4,Cyan);
  Label(GS->WinningTeam<0?TEXT("HÒA"):(PS && GS->WinningTeam==PS->TeamId?TEXT("CHIẾN THẮNG"):TEXT("THẤT BẠI")),CX,CY-60,3.f,Cyan,true);
  Label(GetNetMode()==NM_Standalone?TEXT("Đã lưu kết quả cục bộ. Ván tiếp mở Sảnh."):TEXT("Kết quả máy chủ. Trực tuyến không có thưởng kinh tế cục bộ."),CX,CY+5,1.f,Muted,true);
  if(Button(TEXT("VÁN TIẾP"),CX-125,CY+40,250,52,Clicks)) if(AIDController* PC=Cast<AIDController>(PlayerOwner)) PC->ServerRestartRound();
 }else if((!Robot || bHangar) && PS && GS) DrawDeploy(Robot,GS,PS,Clicks);
 else if(Robot) DrawCombat(Robot,GS,PS,Clicks);
}
void AIDHUD::DrawTopBar(AIDGameState* GS,AIDRobot* Robot){
 const float CX=LayoutW*.5f;
 const AIDPlayerState* PS=PlayerOwner->GetPlayerState<AIDPlayerState>();
 const int32 Mine=FMath::Clamp(PS?PS->TeamId:(Robot?Robot->TeamId:0),0,1), Other=1-Mine;
 int32 Alive[2]={0,0}; for(TActorIterator<AIDRobot> It(GetWorld());It;++It) if(It->IsAlive() && It->TeamId>=0 && It->TeamId<=1) ++Alive[It->TeamId];
 Rect(CX-330,4,660,92,FLinearColor(.01,.02,.03,.35));
 Label(IDMatchHUD::FormatClock(GS->RemainingSeconds),CX,28,1.8f,FLinearColor::White,true);
 for(int32 Side=0;Side<2;++Side) for(int32 I=0;I<6;++I){
  const bool Left=Side==0; const int32 Count=Alive[Left?Mine:Other];
  FLinearColor C=Left?Ally:Enemy; if(I>=Count) C=C*FLinearColor(.35f,.35f,.35f,.6f);
  const float X=Left?CX-72.f-I*26.f:CX+72.f+I*26.f;
  Circle(X,17,6,C); Rect(X-7,25,14,10,C);                                  // pilot pip
 }
 const bool TDM=GS->Mode==EIDMatchMode::TeamDeathmatch, Tickets=GS->Mode==EIDMatchMode::Domination || GS->Mode==EIDMatchMode::BeaconRush;
 auto ScoreOf=[&](int32 Team){ return TDM?(Team==0?GS->BlueKills:GS->RedKills):GS->Mode==EIDMatchMode::TimedHold?(Team==0?GS->BlueHoldSeconds:GS->RedHoldSeconds):(Team==0?GS->BlueTickets:GS->RedTickets); };
 const int32 MyScore=ScoreOf(Mine), TheirScore=ScoreOf(Other);
 const float MyFill=IDMatchHUD::ScoreFill(Tickets,MyScore,TheirScore)*190.f, TheirFill=IDMatchHUD::ScoreFill(Tickets,TheirScore,MyScore)*190.f;
 Rect(CX-300,62,190,12,Ink); Rect(CX-110-MyFill,62,MyFill,12,Ally);
 Rect(CX+110,62,190,12,Ink); Rect(CX+110,62,TheirFill,12,Enemy);
 Label(FString::FromInt(MyScore),CX-325,68,.85f,Ally,true); Label(FString::FromInt(TheirScore),CX+325,68,.85f,Enemy,true);
 if(TDM){ Label(TEXT("HẠ ĐỊCH"),CX,68,.8f,Muted,true); return; }
 const int32 N=GS->BeaconOwners.Num(); const bool Blink=FMath::Frac(GetWorld()->GetTimeSeconds()*2.f)<.5f;
 for(int32 I=0;I<N;++I){
  const float X=CX+(I-(N-1)*.5f)*40.f; const int32 Owner=GS->BeaconOwners[I];
  FLinearColor C=Owner<0?Muted:(Owner==Mine?Ally:Enemy); if(GS->BeaconContested.IsValidIndex(I) && GS->BeaconContested[I] && Blink) C=Orange;
  Circle(X,68,15,Owner<0?Panel:C*FLinearColor(1,1,1,.35f)); Ring(X,68,15,2.f,C);
  Label(FString::Chr('A'+I),X,68,.85f,FLinearColor::White,true);
 }
}
void AIDHUD::DrawNameplates(AIDRobot* Robot){
 const UIDTargetingComponent* Lock=Robot->FindComponentByClass<UIDTargetingComponent>();
 const AIDRobot* Selected=Lock?Lock->GetSelectedTarget():nullptr;
 TArray<AIDRobot*> Candidates;
 for(TActorIterator<AIDRobot> It(GetWorld());It;++It) if(*It!=Robot && It->IsAlive() && FVector::DistSquared(Robot->GetActorLocation(),It->GetActorLocation())<=FMath::Square(150000.f)) Candidates.Add(*It);
 Candidates.StableSort([&](const AIDRobot& A,const AIDRobot& B){
  if((&A==Selected)!=(&B==Selected)) return &A==Selected;
  return FVector::DistSquared(Robot->GetActorLocation(),A.GetActorLocation())<FVector::DistSquared(Robot->GetActorLocation(),B.GetActorLocation());
 });
 TArray<FBox2D> Occupied;
 for(AIDRobot* Other:Candidates){
  FVector2D S; if(!PlayerOwner->ProjectWorldLocationToScreen(Other->GetActorLocation()+FVector(0,0,380),S)) continue;
  const float X=S.X/Scale,Y=S.Y/Scale; if(X<0 || X>LayoutW || Y<0 || Y>LayoutH) continue;
  const FLinearColor C=Other->TeamId==Robot->TeamId?Ally:Enemy;
  if(const APlayerState* OtherState=Other->GetPlayerState()){
   const FString Name=OtherState->GetPlayerName();
   const FVector2D Half=TextExtent(Name,.75f)*.5f+FVector2D(2.f/Scale);
   const FVector2D Center(X,Y-14.f);
   if(IDMatchHUD::ReserveName(FBox2D(Center-Half,Center+Half),Occupied)) Label(Name,X,Y-14,.75f,C,true);
  }
  Line(FVector2D(X-7,Y),FVector2D(X,Y+9),3.f,C); Line(FVector2D(X+7,Y),FVector2D(X,Y+9),3.f,C);
 }
}
void AIDHUD::DrawCombat(AIDRobot* Robot,AIDGameState* GS,AIDPlayerState* PS,const TArray<FVector2D>& Clicks){
 const float CX=LayoutW*.5f;
 DrawNameplates(Robot);
 // Pilot + armour, top left.
 const float HealthPct=FMath::Clamp(Robot->Health/FMath::Max(1.f,Robot->MaxHealth),0.f,1.f);
 const float ArmourW=IDMatchHUD::ArmourWidth(LayoutW);
 const FString Pilot=PS?PS->GetPlayerName():FString(TEXT("Phi công"));
 const float PilotSize=1.05f*FMath::Min(1.f,(ArmourW-4.f)/FMath::Max(1.f,float(TextExtent(Pilot,1.05f).X)));
 Label(Pilot,24,10,PilotSize);
 Rect(24,36,ArmourW,20,Ink); Rect(24,36,ArmourW*HealthPct,20,HealthPct<.25f?Enemy:HealthGreen); Label(FString::FromInt(FMath::RoundToInt(Robot->Health)),32,37,1.05f);
 Rect(24,59,ArmourW,5,Ink); Rect(24,59,ArmourW*FMath::Clamp(Robot->Shield/FMath::Max(1.f,Robot->MaxShield),0.f,1.f),5,FLinearColor(.45f,.6f,1.f));
 if(PS) Label(FString::Printf(TEXT("TITAN %.0f%%"),PS->TitanCharge),24,70,.8f,PS->TitanCharge>=100.f?Orange:Muted);
 static const TCHAR* EffectNames[]={TEXT("Không"),TEXT("Thiêu đốt"),TEXT("Đóng băng"),TEXT("Ăn mòn"),TEXT("EMP"),TEXT("Áp chế"),TEXT("Ghim chân"),TEXT("Phá khiên"),TEXT("Hút năng lượng"),TEXT("Trọng lực"),TEXT("Nhiễu loạn")};
 int32 Row=0;
 for(int32 I=1;I<Robot->CombatStatuses.Num() && I<11;++I){ const auto& S=Robot->CombatStatuses[I]; if(S.ActiveRemaining>0.f) Label(FString::Printf(TEXT("%s %ss"),EffectNames[I],*IDHitFeedback::FormatDecimalVN(S.ActiveRemaining)),24,92+Row++*18,.8f,Orange); else if(S.Buildup>0.f) Label(FString::Printf(TEXT("%s %.0f%%"),EffectNames[I],S.Buildup),24,92+Row++*18,.8f,Muted); }
 if(HealthPct<.25f){ const FLinearColor Warn(1.f,.05f,.04f,.6f); Rect(0,0,LayoutW,5,Warn); Rect(0,LayoutH-5,LayoutW,5,Warn); Rect(0,0,5,LayoutH,Warn); Rect(LayoutW-5,0,5,LayoutH,Warn); }
 // Beacon capture progress, under the score bar.
 if(GS && GS->Mode!=EIDMatchMode::TeamDeathmatch) for(int32 I=0;I<GS->BeaconOwners.Num() && GS->BeaconProgress.IsValidIndex(I);++I){
  if(FVector::DistSquared2D(Robot->GetActorLocation(),AIDGameMode::BeaconLocation(I))>=FMath::Square(650.f)) continue;
  const float P=GS->BeaconProgress[I]; const bool Contested=GS->BeaconContested.IsValidIndex(I) && GS->BeaconContested[I];
  const FLinearColor C=Contested?Orange:((P<0.f)==(Robot->TeamId==0)?Ally:Enemy);
  Label(FString::Printf(TEXT("%c · %s"),'A'+I,Contested?TEXT("ĐANG TRANH CHẤP"):(GS->BeaconOwners[I]==Robot->TeamId?TEXT("ĐANG GIỮ"):TEXT("ĐANG CHIẾM"))),CX,112,.85f,C,true);
  Rect(CX-150,124,300,6,Ink); const float W=FMath::Abs(P)*150.f; Rect(P<0.f?CX-W:CX,124,W,6,C);
 }
 // Crosshair.
 const FLinearColor Aim(.35f,1.f,.55f,.9f);
 Line(AimCenter+FVector2D(-22,0),AimCenter+FVector2D(-8,0),2.f,Aim); Line(AimCenter+FVector2D(8,0),AimCenter+FVector2D(22,0),2.f,Aim);
 Line(AimCenter+FVector2D(0,-22),AimCenter+FVector2D(0,-8),2.f,Aim); Line(AimCenter+FVector2D(0,8),AimCenter+FVector2D(0,22),2.f,Aim);
 // Locked target.
 UIDTargetingComponent* Lock=Robot->FindComponentByClass<UIDTargetingComponent>();
 if(AIDRobot* Selected=Lock?Lock->GetSelectedTarget():nullptr){
  const float Distance=FVector::Dist(Robot->GetActorLocation(),Selected->GetActorLocation())/100.f;
  const bool OutOfRange=Distance>Robot->GetWeaponDefinition().Range/100.f;
  const FLinearColor C=OutOfRange?Muted:Enemy;
  FVector2D Screen;
  if(PlayerOwner->ProjectWorldLocationToScreen(Selected->GetActorLocation(),Screen)){
   const float X=Screen.X/Scale,Y=Screen.Y/Scale,HW=50.f,HH=60.f,L=18.f;
   for(int32 SX:{-1,1}) for(int32 SY:{-1,1}){ const FVector2D Corner(X+SX*HW,Y+SY*HH); Line(Corner,Corner-FVector2D(SX*L,0),3.f,C); Line(Corner,Corner-FVector2D(0,SY*L),3.f,C); }
   const float InfoX=IDMatchHUD::TargetInfoX(X,HW,120.f,LayoutW);
   Rect(InfoX,Y-HH,110,5,Ink); Rect(InfoX,Y-HH,110*FMath::Clamp(Selected->Health/FMath::Max(1.f,Selected->MaxHealth),0.f,1.f),5,Enemy);
   Label(FString::Printf(TEXT("%.0fm"),Distance),InfoX,Y-HH+8,.95f,FLinearColor::White);
   if(OutOfRange) Label(TEXT("NGOÀI TẦM"),InfoX,Y-HH+28,.7f,Muted);
  }
 }
 if(!bHangar) DrawHitFeedback(Robot);
 // Joystick, bottom left (floats to where the thumb lands).
 const FVector2D Base=StickTouch>=0?StickCenter:FVector2D(190.f,LayoutH-170.f), Knob=StickTouch>=0?StickKnob:Base;
 Circle(Base.X,Base.Y,StickRadius,FLinearColor(.02f,.05f,.07f,.35f)); Ring(Base.X,Base.Y,StickRadius,2.f,FLinearColor(.55f,.65f,.72f,.5f));
 Circle(Knob.X,Knob.Y,32,FLinearColor(.8f,.9f,.95f,.55f));
 // Fire button and action cluster, bottom right.
 const FVector2D Fire(LayoutW-190.f,LayoutH-175.f);
 Circle(Fire.X,Fire.Y,FireRadius,Enemy*FLinearColor(1,1,1,bTouchFire?.8f:.45f)); Ring(Fire.X,Fire.Y,FireRadius,3.f,Enemy); Ring(Fire.X,Fire.Y,26.f,2.f,FLinearColor::White);
 Line(Fire+FVector2D(-14,0),Fire+FVector2D(14,0),2.f,FLinearColor::White); Line(Fire+FVector2D(0,-14),Fire+FVector2D(0,14),2.f,FLinearColor::White);
 for(int32 Slot=0;Slot<FMath::Min(3,Robot->WeaponSlots.Num());++Slot){
  const auto& W=Robot->WeaponSlots[Slot]; const int32 MaxAmmo=IDWeaponCatalog::Get(W.WeaponId).Magazine; const FVector2D P=ClusterPos(Fire,WeaponAngles[Slot]);
  FLinearColor C=IDHitFeedback::IsLowAmmo(W.Ammo,MaxAmmo)?Orange:Cyan; if(W.Ammo<=0 && W.ReloadRemaining<=0.f) C.A=.35f+.65f*FMath::Abs(FMath::Sin(GetWorld()->GetTimeSeconds()*5.f));
  Circle(P.X,P.Y,SmallButton,Panel);
  const float Progress=W.ReloadRemaining>0.f?1.f-W.ReloadRemaining/FMath::Max(.01f,IDWeaponCatalog::Get(W.WeaponId).Reload):float(W.Ammo)/FMath::Max(1,MaxAmmo);
  const int32 Lit=FMath::RoundToInt(FMath::Clamp(Progress,0.f,1.f)*24.f);
  for(int32 Seg=0;Seg<24;++Seg){ const float A=-PI*.5f+2.f*PI*Seg/24.f,B=-PI*.5f+2.f*PI*(Seg+1)/24.f; Line(P+FVector2D(FMath::Cos(A),FMath::Sin(A))*SmallButton,P+FVector2D(FMath::Cos(B),FMath::Sin(B))*SmallButton,3.f,Seg<Lit?C:Ink); }
  CircleLabel(W.ReloadRemaining>0.f?IDHitFeedback::FormatDecimalVN(W.ReloadRemaining):FString::FromInt(W.Ammo),P.X,P.Y,.9f,SmallButton,0.f,C);
 }
 auto Seconds=[](float T){ return T>0.f?FString::Printf(TEXT("%.0fs"),FMath::CeilToFloat(T)):FString(); };
 FVector2D P=ClusterPos(Fire,ReloadAngle); if(RoundButton(TEXT("NẠP"),Seconds(Robot->ReloadRemaining),P.X,P.Y,SmallButton,Robot->ReloadRemaining<=0.f,Clicks)) Robot->ReloadWeapon();
 P=ClusterPos(Fire,ModuleAngle); if(RoundButton(TEXT("MÔ-ĐUN"),Seconds(Robot->ModuleCooldown),P.X,P.Y,SmallButton,Robot->ModuleCooldown<=0.f,Clicks)) Robot->ActivateModule();
 P=ClusterPos(Fire,AbilityAngle); if(RoundButton(TEXT("KỸ NĂNG"),Seconds(Robot->AbilityCooldown),P.X,P.Y,SmallButton,Robot->AbilityCooldown<=0.f,Clicks)) Robot->ActivateAbility();
 P=ClusterPos(Fire,OrbitalAngle); if(RoundButton(TEXT("QUỸ ĐẠO"),FString::Printf(TEXT("%.0f%%"),Robot->OrbitalCharge),P.X,P.Y,SmallButton,true,Clicks)) Robot->ActivateOrbital();
 P=ClusterPos(Fire,TargetAngle); if(Lock && RoundButton(TEXT("ĐỔI MT"),FString(),P.X,P.Y,SmallButton,true,Clicks)) Lock->CycleTarget();
 // Menu (opens the deploy/loadout panel), top right.
 const float MX=LayoutW-96.f; Rect(MX,14,76,56,Panel); Frame(MX,14,76,56,2.f,Cyan*FLinearColor(1,1,1,.7f));
 for(int32 I=0;I<3;++I) Rect(MX+20,30+I*10,36,4,FLinearColor::White);
 for(const FVector2D& C:Clicks) if(C.X>=MX && C.X<=MX+76 && C.Y>=14 && C.Y<=70){ bHangar=true; Robot->StopFire(); break; }
}
void AIDHUD::DrawDeploy(AIDRobot* Robot,AIDGameState* GS,AIDPlayerState* PS,const TArray<FVector2D>& Clicks){
 const float CX=LayoutW*.5f;
 Rect(0,100,LayoutW,LayoutH-100,FLinearColor(0,0,0,.45f));
 if(Robot && Button(TEXT("THU GỌN"),LayoutW-200,14,180,52,Clicks)) bHangar=false;
 const float Wait=FMath::Max(0.f,PS->DeployReadyTime-GS->GetServerWorldTimeSeconds());
 Label(Robot?TEXT("ĐANG CHIẾN ĐẤU · đội hình cho lần xuất kích sau"):TEXT("CHỌN ROBOT XUẤT KÍCH"),CX,140,1.3f,Cyan,true);
 if(!Robot && Wait>0.f) Label(FString::Printf(TEXT("Sẵn sàng sau %.0f giây"),FMath::CeilToFloat(Wait)),CX,168,.9f,Orange,true);
 const int32 N=PS->Roster.Num(); const float CardW=168.f,CardH=230.f,Gap=16.f; const float X0=CX-(N*CardW+(N-1)*Gap)*.5f, Y=200.f;
 for(int32 I=0;I<N;++I){
  const auto& Slot=PS->Roster[I]; const float X=X0+I*(CardW+Gap);
  const EIDDeployCard State=IDMatchHUD::DeployCardState(Slot.SlotId,Slot.bSpent,Robot!=nullptr,PS->TitanCharge,PS->bTitanDeployed);
  const bool Ready=State==EIDDeployCard::Ready;
  Rect(X,Y,CardW,CardH,Ready?FLinearColor(.05f,.17f,.24f,.92f):FLinearColor(.04f,.07f,.09f,.85f));
  Rect(X,Y,CardW,4,Ready?Cyan:State==EIDDeployCard::TitanLocked?Orange:Muted*FLinearColor(1,1,1,.5f));
  Circle(X+22,Y+26,13,Ink); Label(FString::FromInt(Slot.SlotId+1),X+22,Y+26,.8f,FLinearColor::White,true);
  Label(IDMatchHUD::ChassisName(Slot.Chassis),X+42,Y+16,.95f,Ready?FLinearColor::White:Muted);
  if(UTexture2D* Portrait=CardPortraits.IsValidIndex(Slot.Chassis)?CardPortraits[Slot.Chassis].Get():nullptr){
   const float PH=160.f,PW=PH*Portrait->GetSizeX()/FMath::Max(1,Portrait->GetSizeY());
   DrawTexture(Portrait,(X+(CardW-PW)*.5f)*Scale,(Y+36.f)*Scale,PW*Scale,PH*Scale,0.f,0.f,1.f,1.f,Ready?FLinearColor::White:FLinearColor(.45f,.45f,.45f,.8f),BLEND_Translucent);
  }else RobotGlyph(X+CardW*.5f,Y+118,85.f,Slot.Chassis,Ready?Cyan:Muted*FLinearColor(1,1,1,.45f));
  FString Caption; FLinearColor CaptionColor=Muted;
  switch(State){
   case EIDDeployCard::Ready: Caption=TEXT("XUẤT KÍCH"); CaptionColor=Cyan; break;
   case EIDDeployCard::Spent: Caption=TEXT("ĐÃ DÙNG"); break;
   case EIDDeployCard::Waiting: Caption=TEXT("ĐANG CHỜ"); break;
   case EIDDeployCard::TitanLocked: Caption=FString::Printf(TEXT("TITAN %.0f%%"),PS->TitanCharge); CaptionColor=Orange; Rect(X+CardW*.5f-9,Y+CardH-64,18,14,Orange); Frame(X+CardW*.5f-6,Y+CardH-74,12,12,2.f,Orange); break;
  }
  Label(Caption,X+CardW*.5f,Y+CardH-26,1.f,CaptionColor,true);
  if(State==EIDDeployCard::Spent) Rect(X,Y,CardW,CardH,FLinearColor(0,0,0,.35f));
  if(Ready) for(const FVector2D& C:Clicks) if(C.X>=X && C.X<=X+CardW && C.Y>=Y && C.Y<=Y+CardH){
   if(AIDController* PC=Cast<AIDController>(PlayerOwner)) PC->ServerRequestDeployment(Slot.SlotId,SpawnBeacon);
   bHangar=false; break;
  }
 }
 // Spawn point.
 TArray<int32> Points; Points.Add(-1);
 if(GS->Mode==EIDMatchMode::BeaconRush) for(int32 B=0;B<GS->BeaconOwners.Num();++B) if(GS->BeaconOwners[B]==PS->TeamId) Points.Add(B);
 if(!Points.Contains(SpawnBeacon)) SpawnBeacon=-1;
 const float ChipW=130.f, ChipY=Y+CardH+26.f, ChipX0=CX-(Points.Num()*ChipW+(Points.Num()-1)*12.f)*.5f;
 Label(TEXT("ĐIỂM XUẤT KÍCH"),CX,ChipY-10,.75f,Muted,true);
 for(int32 I=0;I<Points.Num();++I){
  const float X=ChipX0+I*(ChipW+12.f); const bool Selected=Points[I]==SpawnBeacon;
  Rect(X,ChipY,ChipW,40,Panel); Frame(X,ChipY,ChipW,40,2.f,Selected?Cyan:Muted*FLinearColor(1,1,1,.4f));
  Label(Points[I]<0?FString(TEXT("CĂN CỨ")):FString::Printf(TEXT("TRẠM %c"),'A'+Points[I]),X+ChipW*.5f,ChipY+20,.9f,Selected?Cyan:Muted,true);
  for(const FVector2D& C:Clicks) if(C.X>=X && C.X<=X+ChipW && C.Y>=ChipY && C.Y<=ChipY+40) SpawnBeacon=Points[I];
 }
}

void AIDHUD::DrawHitFeedback(AIDRobot* Robot)
{
 const double Now=GetWorld()->GetTimeSeconds();
 if(FeedbackPawn.Get()!=Robot){ FeedbackPawn=Robot; DamageAggregate=FIDDamageAggregate(); DamageTime=-1.0; }
 for(const FIDDamageFeedbackEvent& Event:Robot->PendingDamageFeedback){
   IDHitFeedback::AddDamage(DamageAggregate,Event.Amount,Event.Time);
   DamagePoint=Event.Point; DamageTime=Event.Time;
   DamageMarkerKind=static_cast<EIDHitMarkerKind>(Event.Kind);
 }
 Robot->PendingDamageFeedback.Reset();
 const FLinearColor Color=IDHitFeedback::MarkerColor(DamageMarkerKind);
 const float MarkerAlpha=IDHitFeedback::FadeAlpha(Now,DamageTime,.25f);
 const FVector2D Center=AimCenter;
 if(MarkerAlpha>0.f){
   const float Radius=DamageMarkerKind==EIDHitMarkerKind::Kill?19.f:12.f;
   for(int32 XSign:{-1,1}) for(int32 YSign:{-1,1}){
     FCanvasLineItem Line((Center+FVector2D(XSign*5.f,YSign*5.f))*Scale,(Center+FVector2D(XSign*Radius,YSign*Radius))*Scale);
     Line.SetColor(FLinearColor(Color.R,Color.G,Color.B,MarkerAlpha)); Line.LineThickness=2.f*Scale; Canvas->DrawItem(Line);
   }
 }
 const float DamageAlpha=IDHitFeedback::FadeAlpha(Now,DamageTime,.8f);
 FVector2D Screen;
 if(DamageAlpha>0.f && PlayerOwner->ProjectWorldLocationToScreen(DamagePoint,Screen))
   Label(FString::Printf(TEXT("%d"),FMath::RoundToInt(DamageAggregate.Total)),Screen.X/Scale,Screen.Y/Scale-30.f-float(Now-DamageTime)*45.f,1.4f,FLinearColor(Color.R,Color.G,Color.B,DamageAlpha));
 const float IncomingAlpha=IDHitFeedback::FadeAlpha(Now,Robot->LastDamageTakenTime,1.2f);
 if(Robot->LastDamageTaken>0.f && IncomingAlpha>0.f){
   const float Angle=FMath::DegreesToRadians(IDHitFeedback::IncomingAngleDegrees(Robot->GetActorForwardVector(),Robot->GetActorRightVector(),Robot->LastDamageSource-Robot->GetActorLocation()));
   const FVector2D Direction(FMath::Sin(Angle),-FMath::Cos(Angle)),Side(-Direction.Y,Direction.X);
   const FVector2D Tip=Center+Direction*85.f,Base=Center+Direction*67.f;
   for(int32 Sign:{-1,1}){ FCanvasLineItem Line(Tip*Scale,(Base+Side*(Sign*11.f))*Scale); Line.SetColor(FLinearColor(1.f,.2f,.08f,IncomingAlpha)); Line.LineThickness=4.f*Scale; Canvas->DrawItem(Line); }
 }
}
