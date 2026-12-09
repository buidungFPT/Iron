#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "IDUIAudio.h"
#include "Styling/SlateTypes.h"

enum class EIDUIButtonStyle : uint8 { Primary, Quiet, Tile };

class SButton;

class IRONDAWN_API SIDUIButton : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SIDUIButton)
        : _Style(EIDUIButtonStyle::Primary), _Label(FText::GetEmpty()), _Primary(true), _World(nullptr) {}
        SLATE_DEFAULT_SLOT(FArguments, Content)
        SLATE_ARGUMENT(EIDUIButtonStyle, Style)
        SLATE_ARGUMENT(FText, Label)
        SLATE_ARGUMENT(bool, Primary)
        SLATE_ARGUMENT(UWorld*, World)
        SLATE_EVENT(FSimpleDelegate, OnClicked)
    SLATE_END_ARGS()
    void Construct(const FArguments& InArgs);
    virtual FReply OnMouseButtonDown(const FGeometry&, const FPointerEvent&) override;
    virtual FReply OnMouseButtonUp(const FGeometry&, const FPointerEvent&) override;
    virtual void Tick(const FGeometry&, const double, const float) override;
    void TriggerClickForTest();
    bool DidRequestClickSoundForTest() const { return bClickSoundRequested; }
private:
    FReply HandleClick();
    FButtonStyle ButtonStyle;
    FSimpleDelegate Clicked;
    UWorld* World = nullptr;
    TSharedPtr<SButton> Button;
    float CurrentScale = 1.f;
    float TargetScale = 1.f;
    bool bClickSoundRequested = false;
};

IRONDAWN_API TSharedRef<SWidget> SIDUIReveal(TSharedRef<SWidget> Content, float Duration = .22f);
