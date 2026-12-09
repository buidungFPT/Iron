#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SLeafWidget.h"
#include "IDUIProfile.generated.h"
USTRUCT() struct FIDXPProgress { GENERATED_BODY() UPROPERTY() int32 Level=1; UPROPERTY() float Percent=0; };
IRONDAWN_API FIDXPProgress IDGetXPProgress(int32 XP);
IRONDAWN_API TSharedRef<SWidget> IDMakeProfileScreen(TSharedRef<SWidget> CloseButton, TFunction<void()> OnClose);
class IRONDAWN_API SIDXPProgressRing : public SLeafWidget { public: SLATE_BEGIN_ARGS(SIDXPProgressRing) : _Percent(0.f), _Level(1) {}
        SLATE_ATTRIBUTE(float, Percent) SLATE_ATTRIBUTE(int32, Level) SLATE_END_ARGS(); void Construct(const FArguments&); virtual int32 OnPaint(const FPaintArgs&,const FGeometry&,const FSlateRect&,FSlateWindowElementList&,int32,const FWidgetStyle&,bool) const override; virtual FVector2D ComputeDesiredSize(float) const override{return FVector2D(72,72);} float GetProgressPercent() const { return FMath::Clamp(Percent.Get(0.f), 0.f, 1.f); } int32 GetProgressLevel() const { return Level.Get(1); } private: TAttribute<float> Percent; TAttribute<int32> Level; };
