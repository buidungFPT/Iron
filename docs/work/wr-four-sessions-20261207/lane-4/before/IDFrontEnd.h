#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class AIDController;
class UIDProgression;
class SEditableTextBox;

// Viewport UI only: no simulated accounts or remote services.
class SIDFrontEnd : public SCompoundWidget
{
public:
 SLATE_BEGIN_ARGS(SIDFrontEnd) {} SLATE_ARGUMENT(TWeakObjectPtr<AIDController>, Owner) SLATE_END_ARGS()
 void Construct(const FArguments& Args);
 virtual bool SupportsKeyboardFocus() const override { return true; }
 virtual FReply OnKeyDown(const FGeometry& Geometry,const FKeyEvent& Event) override;
private:
 friend class FIDFrontEndDeploymentTest;
 enum class EScreen { Welcome, Profile, Hangar, Settings };
 TWeakObjectPtr<AIDController> Owner;
 TSharedPtr<SEditableTextBox> NameInput;
 EScreen Screen=EScreen::Welcome, ReturnScreen=EScreen::Welcome;
 FString Message;
 int32 WeaponPage=0;
 bool bArsenal=false;
 UIDProgression* Progress() const;
 void Refresh();
 void Navigate(EScreen Next);
 void SelectClass(int32 Archetype);
 void SelectBay(int32 Bay);
 FReply SaveProfile();
 TSharedRef<SWidget> Welcome();
 TSharedRef<SWidget> Profile();
 TSharedRef<SWidget> Hangar();
 TSharedRef<SWidget> Settings();
 TSharedRef<SWidget> Text(const FString& Value,int32 Size=16,FLinearColor Color=FLinearColor::White) const;
 TSharedRef<SWidget> Action(const FString& Value,TFunction<void()> Callback,bool bPrimary=false) const;
};
