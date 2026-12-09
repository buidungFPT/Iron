#include "IDUIProfile.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
FIDXPProgress IDGetXPProgress(int32 XP){FIDXPProgress R; const int32 Safe=FMath::Max(0,XP); R.Level=1+Safe/1000; R.Percent=(Safe%1000)/1000.f; return R;}
void SIDXPProgressRing::Construct(const FArguments& A){Percent=A._Percent; Level=A._Level; ForceVolatile(true);}
int32 SIDXPProgressRing::OnPaint(const FPaintArgs&, const FGeometry& G, const FSlateRect&, FSlateWindowElementList& O, int32 L, const FWidgetStyle&, bool) const
{
    const FVector2D Size = G.GetLocalSize();
    const FVector2D Center = Size * 0.5f;
    const float Radius = FMath::Min(Size.X, Size.Y) * 0.38f;
    const float Thickness = FMath::Max(3.f, Radius * 0.16f);
    const FLinearColor Track(FColor(26,38,48));
    const FLinearColor ProgressColor(FColor(246,184,68));
    TArray<FVector2D> TrackPoints;
    TArray<FVector2D> ProgressPoints;
    const int32 Segments = 32;
    const float Start = -PI * 0.5f;
    const float Full = PI * 2.f;
    const float Progress = GetProgressPercent();
    for (int32 Index = 0; Index <= Segments; ++Index)
    {
        const float A = Start + Full * Index / Segments;
        TrackPoints.Add(Center + FVector2D(FMath::Cos(A), FMath::Sin(A)) * Radius);
        if (Index <= Segments) { const float P = Start + Full * Progress * Index / Segments; ProgressPoints.Add(Center + FVector2D(FMath::Cos(P), FMath::Sin(P)) * Radius); }
    }
    FSlateDrawElement::MakeLines(O, L, G.ToPaintGeometry(), TrackPoints, ESlateDrawEffect::None, Track, true, Thickness);
    if (Progress > 0.f && ProgressPoints.Num() > 1) FSlateDrawElement::MakeLines(O, L + 1, G.ToPaintGeometry(), ProgressPoints, ESlateDrawEffect::None, ProgressColor, true, Thickness);
    const FString LevelText = FString::Printf(TEXT("%d"), GetProgressLevel());
    FSlateDrawElement::MakeText(O, L + 2, G.ToPaintGeometry(FVector2D(28,20), FSlateLayoutTransform(Center - FVector2D(LevelText.Len() * 4.f, 9.f))), FText::FromString(LevelText), FCoreStyle::Get().GetFontStyle("NormalFont"), ESlateDrawEffect::None, FLinearColor(FColor(235,238,240)));
    return L + 2;
}
TSharedRef<SWidget> IDMakeProfileScreen(TSharedRef<SWidget> CloseButton,TFunction<void()>){return SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("HỒ SƠ PHI CÔNG")))]+SVerticalBox::Slot().AutoHeight()[CloseButton];}
