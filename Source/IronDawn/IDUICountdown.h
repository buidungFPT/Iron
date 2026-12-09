#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

IRONDAWN_API FString IDFormatRemaining(FTimespan Remaining);

class IRONDAWN_API SIDCountdown : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SIDCountdown)
        : _EndUtc(FDateTime::UtcNow()), _ExpiredText(TEXT("Đã hết hạn")), _TimeSource([](){ return FDateTime::UtcNow(); }) {}
        SLATE_ATTRIBUTE(FDateTime, EndUtc)
        SLATE_ARGUMENT(FString, ExpiredText)
        SLATE_ARGUMENT(TFunction<FDateTime()>, TimeSource)
    SLATE_END_ARGS()
    void Construct(const FArguments& InArgs);
    virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
private:
    TAttribute<FDateTime> EndUtc;
    FString ExpiredText;
    TFunction<FDateTime()> TimeSource;
    TSharedPtr<STextBlock> Label;
    void Refresh();
};
