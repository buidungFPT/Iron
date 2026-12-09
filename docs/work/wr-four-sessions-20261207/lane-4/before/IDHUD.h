#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "IDHUD.generated.h"
UCLASS()
class IRONDAWN_API AIDHUD : public AHUD {
 GENERATED_BODY()
public:
 virtual void DrawHUD() override;
private:
 TWeakObjectPtr<AActor> InputPawn;
 bool bCombatBlocked=false;
 bool bArsenal=false, bOverdrive=false;
 int32 ArsenalMount=1, ArsenalPage=0;
 float Scale=1.f;
 bool bHangar=false,bRewarded=false,bTouchFire=false;
 bool PreviousTouch[10]={};
 FVector2D PreviousPosition[10];
 void Rect(float X,float Y,float W,float H,FLinearColor C);
 void Label(const FString& Text,float X,float Y,float Size,FLinearColor C=FLinearColor::White);
 bool Button(const FString& Text,float X,float Y,float W,float H,const TArray<FVector2D>& Clicks);
};
