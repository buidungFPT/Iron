#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Fonts/SlateFontInfo.h"
#include "IDHUD.generated.h"
class AIDRobot;
enum class EIDHitMarkerKind : uint8 { Shield, Body, Kill };

struct FIDDamageAggregate { float Total = 0.f; double WindowStart = -1.0; int32 Hits = 0; };

namespace IDHitFeedback {
    IRONDAWN_API EIDHitMarkerKind DamageKind(float ShieldDamage, float HullDamage, bool bDead);
    IRONDAWN_API bool IsLowAmmo(int32 Ammo, int32 MaxAmmo);
    IRONDAWN_API void AddDamage(FIDDamageAggregate& Aggregate, float Damage, double TimeSeconds);
    IRONDAWN_API float IncomingAngleDegrees(const FVector& Forward, const FVector& Right, const FVector& SourceDirection);
    IRONDAWN_API FLinearColor MarkerColor(EIDHitMarkerKind Kind);
    IRONDAWN_API float FadeAlpha(double Now, double Start, float Duration);
    IRONDAWN_API FString FormatDecimalVN(float Value);
    IRONDAWN_API FString FormatAmmo(int32 Ammo, int32 MaxAmmo, float ReloadRemaining);
    IRONDAWN_API FSlateFontInfo HUDFont(int32 Size);
}

enum class EIDDeployCard : uint8 { Ready, Waiting, Spent, TitanLocked };

// Pure layout/state helpers for the touch match HUD (layout units: 720 tall, width follows the screen aspect).
namespace IDMatchHUD {
    IRONDAWN_API float ArmourWidth(float LayoutWidth);
    IRONDAWN_API float CircleTextScale(FVector2D Extent, float Radius, float OffsetY);
    IRONDAWN_API float TargetInfoX(float X, float HalfWidth, float InfoWidth, float LayoutWidth);
    IRONDAWN_API bool ReserveName(const FBox2D& Bounds, TArray<FBox2D>& Occupied);
    IRONDAWN_API float LayoutScale(float SizeX, float SizeY);
    IRONDAWN_API FVector2D VirtualSize(float SizeX, float SizeY);
    IRONDAWN_API FVector2D StickVector(const FVector2D& Touch, const FVector2D& Center, float Radius);
    IRONDAWN_API EIDDeployCard DeployCardState(int32 SlotId, bool bSpent, bool bHasRobot, float TitanCharge, bool bTitanDeployed);
    IRONDAWN_API FString ChassisName(int32 Chassis);
    IRONDAWN_API float ScoreFill(bool bTickets, int32 Own, int32 Other);
    IRONDAWN_API FString FormatClock(int32 Seconds);
    IRONDAWN_API FString CardPortraitPath(int32 Chassis);
}

UCLASS()
class IRONDAWN_API AIDHUD : public AHUD {
 GENERATED_BODY()
public:
 AIDHUD();
 virtual void DrawHUD() override;
private:
 // Rendered chassis portraits for the deploy cards (hard refs so they are cooked).
 UPROPERTY() TArray<TObjectPtr<class UTexture2D>> CardPortraits;
 TWeakObjectPtr<AActor> InputPawn;
 TWeakObjectPtr<AIDRobot> FeedbackPawn;
 FIDDamageAggregate DamageAggregate;
 FVector DamagePoint = FVector::ZeroVector;
 double DamageTime = -1.0;
 EIDHitMarkerKind DamageMarkerKind = EIDHitMarkerKind::Body;
 bool bCombatBlocked=false;
 int32 SpawnBeacon=-1;
 float Scale=1.f;
 float LayoutW=1280.f,LayoutH=720.f;
 FVector2D AimCenter=FVector2D(640.f,355.f);
 enum class ETouchRole : uint8 { None, Stick, Fire, Look, Control };
 ETouchRole TouchRole[10]={};
 int32 StickTouch=-1;
 FVector2D StickCenter=FVector2D::ZeroVector,StickKnob=FVector2D::ZeroVector;
 bool bHangar=false,bTouchFire=false;
 bool PreviousTouch[10]={};
 FVector2D PreviousPosition[10];
 void Rect(float X,float Y,float W,float H,FLinearColor C);
 void Label(const FString& Text,float X,float Y,float Size,FLinearColor C=FLinearColor::White,bool bCenter=false);
 FVector2D TextExtent(const FString& Text,float Size) const;
 void CircleLabel(const FString& Text,float X,float Y,float Size,float R,float Offset,FLinearColor C);
 void Circle(float X,float Y,float R,FLinearColor C);
 void Ring(float X,float Y,float R,float Thickness,FLinearColor C);
 void Line(FVector2D A,FVector2D B,float Thickness,FLinearColor C);
 void Frame(float X,float Y,float W,float H,float Thickness,FLinearColor C);
 void RobotGlyph(float X,float Y,float Size,int32 Chassis,FLinearColor C);
 bool RoundButton(const FString& Text,const FString& Sub,float X,float Y,float R,bool bEnabled,const TArray<FVector2D>& Clicks);
 void DrawTopBar(class AIDGameState* GS,AIDRobot* Robot);
 void DrawCombat(AIDRobot* Robot,class AIDGameState* GS,class AIDPlayerState* PS,const TArray<FVector2D>& Clicks);
 void DrawDeploy(AIDRobot* Robot,class AIDGameState* GS,class AIDPlayerState* PS,const TArray<FVector2D>& Clicks);
 void DrawNameplates(AIDRobot* Robot);
 void DrawHitFeedback(AIDRobot* Robot);
 bool Button(const FString& Text,float X,float Y,float W,float H,const TArray<FVector2D>& Clicks);
};
