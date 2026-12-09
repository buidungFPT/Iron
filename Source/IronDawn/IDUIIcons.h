#pragma once
#include "CoreMinimal.h"
#include "Widgets/SLeafWidget.h"

enum class EIDUIIcon : uint8
{
    Star, Gear, Crate, Chevrons, Check, Trophy, Envelope, Cart, Gift, Lock, Flag, Plus, User, Wrench, Ammo
};

class IRONDAWN_API SIDUIIcon : public SLeafWidget
{
public:
    SLATE_BEGIN_ARGS(SIDUIIcon) : _Kind(EIDUIIcon::Star), _Color(FLinearColor::White), _HitTestInvisible(true) {}
        SLATE_ARGUMENT(EIDUIIcon, Kind)
        SLATE_ATTRIBUTE(FLinearColor, Color)
        SLATE_ARGUMENT(bool, HitTestInvisible)
    SLATE_END_ARGS()
    void Construct(const FArguments& Args);
    virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(40,40); }
    virtual int32 OnPaint(const FPaintArgs&, const FGeometry&, const FSlateRect&, FSlateWindowElementList&, int32, const FWidgetStyle&, bool) const override;
private:
    EIDUIIcon Kind = EIDUIIcon::Star;
    TAttribute<FLinearColor> Color;
};
