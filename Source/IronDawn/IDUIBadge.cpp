#include "IDUIBadge.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"

FString SIDBadge::FormatCount(int32 Count)
{
    return Count > 99 ? TEXT(">99") : FString::Printf(TEXT("%d"), FMath::Max(0, Count));
}

bool SIDBadge::ShouldShow(int32 Count, bool bAlert)
{
    return Count > 0 || bAlert;
}

void SIDBadge::Construct(const FArguments& InArgs)
{
    const TAttribute<int32> Count = InArgs._Count;
    const bool bAlert = InArgs._bAlert;
    ChildSlot
    [
        SNew(SOverlay)
        + SOverlay::Slot()[InArgs._Content.Widget]
        + SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(FMargin(2.f))
        [
            SNew(SBorder)
            .Visibility_Lambda([Count,bAlert](){ return ShouldShow(Count.Get(), bAlert) ? EVisibility::Visible : EVisibility::Collapsed; })
            .BorderBackgroundColor(FLinearColor(0.86f,0.12f,0.12f,1.f))
            .Padding(FMargin(4.f,1.f))
            [
                SNew(STextBlock)
                .Text_Lambda([Count,bAlert](){ return FText::FromString(Count.Get() > 0 ? FormatCount(Count.Get()) : (bAlert ? TEXT("•") : TEXT(""))); })
                .ColorAndOpacity(FLinearColor::White)
                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 10))
            ]
        ]
    ];
}

TSharedRef<SWidget> IDWithBadge(TSharedRef<SWidget> Content, TAttribute<int32> Count, bool bAlert)
{
    return SNew(SIDBadge).Count(Count).bAlert(bAlert)[Content];
}
