#include "IDUICountdown.h"
#include "Widgets/Text/STextBlock.h"

FString IDFormatRemaining(FTimespan Remaining)
{
    if (Remaining <= FTimespan::Zero()) return TEXT("Đã hết hạn");
    const int64 TotalSeconds = Remaining.GetTotalSeconds();
    const int64 Days = TotalSeconds / 86400;
    const int64 Hours = (TotalSeconds % 86400) / 3600;
    const int64 Minutes = (TotalSeconds % 3600) / 60;
    const int64 Seconds = TotalSeconds % 60;
    if (Days > 0) return Hours > 0 ? FString::Printf(TEXT("%lldn %lldg"), Days, Hours) : FString::Printf(TEXT("%lldn"), Days);
    if (Hours > 0) return Minutes > 0 ? FString::Printf(TEXT("%lldg %lldp"), Hours, Minutes) : FString::Printf(TEXT("%lldg"), Hours);
    if (Minutes > 0) return FString::Printf(TEXT("%lldp"), Minutes);
    return FString::Printf(TEXT("%llds"), Seconds);
}

void SIDCountdown::Construct(const FArguments& InArgs)
{
    EndUtc = InArgs._EndUtc;
    ExpiredText = InArgs._ExpiredText;
    TimeSource = InArgs._TimeSource;
    ChildSlot [ SAssignNew(Label, STextBlock) ];
    Refresh();
}

void SIDCountdown::Refresh()
{
    if (!Label.IsValid()) return;
    const FDateTime Now = TimeSource ? TimeSource() : FDateTime::UtcNow();
    const FDateTime End = EndUtc.Get(FDateTime::MinValue());
    const FTimespan Remaining = End - Now;
    Label->SetText(Remaining <= FTimespan::Zero() ? FText::FromString(ExpiredText) : FText::FromString(IDFormatRemaining(Remaining)));
}

void SIDCountdown::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
    SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
    Refresh();
}
