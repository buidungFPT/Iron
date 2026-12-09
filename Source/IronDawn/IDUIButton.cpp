#include "IDUIButton.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Widgets/SNullWidget.h"
#include "Widgets/Layout/SBorder.h"

namespace
{
class SIDUIRevealWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SIDUIRevealWidget) : _Duration(.22f) {}
        SLATE_DEFAULT_SLOT(FArguments, Content)
        SLATE_ARGUMENT(float, Duration)
    SLATE_END_ARGS()
    void Construct(const FArguments& Args)
    {
        Duration = FMath::Max(Args._Duration, .001f);
        ChildSlot[Args._Content.Widget];
        SetRenderTransformPivot(FVector2D(.5f, .5f));
        SetRenderOpacity(0.f);
    }
    virtual void Tick(const FGeometry& Geometry, const double CurrentTime, const float DeltaTime) override
    {
        Elapsed = FMath::Min(Elapsed + DeltaTime, Duration);
        const float Alpha = FMath::InterpEaseOut(0.f, 1.f, Elapsed / Duration, 2.f);
        SetRenderOpacity(Alpha);
        SetRenderTransform(FSlateRenderTransform(FScale2D(FMath::Lerp(.94f, 1.f, Alpha))));
        SCompoundWidget::Tick(Geometry, CurrentTime, DeltaTime);
    }
private:
    float Duration = .22f;
    float Elapsed = 0.f;
};
}

void SIDUIButton::Construct(const FArguments& InArgs)
{
    Clicked = InArgs._OnClicked; World = InArgs._World;
    SetRenderTransformPivot(FVector2D(.5f, .5f));
    const EIDUIButtonStyle Kind = InArgs._Style == EIDUIButtonStyle::Primary && !InArgs._Primary ? EIDUIButtonStyle::Quiet : InArgs._Style;
    const bool bPrimary = Kind == EIDUIButtonStyle::Primary;
    const FLinearColor Normal(FColor(bPrimary ? 246 : 26, bPrimary ? 184 : 38, bPrimary ? 68 : 48));
    const FLinearColor Outline = bPrimary ? FLinearColor(FColor(245,156,41)) : FLinearColor(112/255.f,184/255.f,196/255.f,.3f);
    ButtonStyle = FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("Button");
    ButtonStyle.SetNormal(FSlateRoundedBoxBrush(Normal,6.f,Outline,1.f));
    ButtonStyle.SetHovered(FSlateRoundedBoxBrush(Normal + FLinearColor(.04f,.04f,.04f,0),6.f,Outline,1.f));
    ButtonStyle.SetPressed(FSlateRoundedBoxBrush(Normal * .8f,6.f,Outline,1.f));
    TSharedRef<SWidget> Content = InArgs._Content.Widget;
    if (Content == SNullWidget::NullWidget)
        Content = SNew(STextBlock).Text(InArgs._Label).ColorAndOpacity(bPrimary ? FLinearColor(FColor(16,24,32)) : FLinearColor(FColor(235,238,240)));
    ChildSlot [ SAssignNew(Button, SButton).ButtonStyle(&ButtonStyle)
        .ContentPadding(Kind == EIDUIButtonStyle::Tile ? FMargin(3.f) : FMargin(6.f,3.f))
        .OnPressed_Lambda([this](){TargetScale=.95f;})
        .OnReleased_Lambda([this](){TargetScale=1.f;})
        .OnClicked(FOnClicked::CreateSP(this, &SIDUIButton::HandleClick))[Content] ];
}
FReply SIDUIButton::HandleClick() { bClickSoundRequested = true; IDUIAudio::Play(World, EIDUISound::ButtonClick); if (Clicked.IsBound()) Clicked.Execute(); return FReply::Handled(); }
FReply SIDUIButton::OnMouseButtonDown(const FGeometry& G, const FPointerEvent& E) { TargetScale = .95f; return SCompoundWidget::OnMouseButtonDown(G,E); }
FReply SIDUIButton::OnMouseButtonUp(const FGeometry& G, const FPointerEvent& E) { TargetScale = 1.f; return SCompoundWidget::OnMouseButtonUp(G,E); }
void SIDUIButton::Tick(const FGeometry&, const double, const float Delta) { CurrentScale = FMath::FInterpTo(CurrentScale, TargetScale, Delta, 18.f); SetRenderTransform(FSlateRenderTransform(FScale2D(CurrentScale))); }
void SIDUIButton::TriggerClickForTest() { HandleClick(); }
TSharedRef<SWidget> SIDUIReveal(TSharedRef<SWidget> Content, float Duration)
{
    return SNew(SIDUIRevealWidget).Duration(Duration)[Content];
}
