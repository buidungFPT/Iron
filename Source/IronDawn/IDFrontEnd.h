#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class AIDController;
class UIDProgression;
class SEditableTextBox;
class SWidget;

// Uniform UI scale for the 1280x720 reference layout; wide phones keep full width.
IRONDAWN_API float IDLobbyScale(FVector2D ViewportSize);

IRONDAWN_API bool IDIsDragGesture(FVector2D Start, FVector2D Now);

// Viewport UI only: no simulated accounts or remote services.
class SIDFrontEnd : public SCompoundWidget
{
public:
 SLATE_BEGIN_ARGS(SIDFrontEnd) {} SLATE_ARGUMENT(TWeakObjectPtr<AIDController>, Owner) SLATE_END_ARGS()
 void Construct(const FArguments& Args);
 virtual bool SupportsKeyboardFocus() const override { return true; }
 virtual FReply OnKeyDown(const FGeometry& Geometry,const FKeyEvent& Event) override;
 virtual FReply OnMouseButtonDown(const FGeometry&,const FPointerEvent&) override;
 virtual FReply OnMouseMove(const FGeometry&,const FPointerEvent&) override;
 virtual FReply OnMouseButtonUp(const FGeometry&,const FPointerEvent&) override;
 virtual FReply OnMouseWheel(const FGeometry&,const FPointerEvent&) override;
 virtual FReply OnTouchStarted(const FGeometry&,const FPointerEvent&) override;
 virtual FReply OnTouchMoved(const FGeometry&,const FPointerEvent&) override;
 virtual FReply OnTouchEnded(const FGeometry&,const FPointerEvent&) override;
 virtual void OnMouseCaptureLost(const FCaptureLostEvent&) override;
 bool CanUseCameraInput() const;
 virtual void Tick(const FGeometry& Geometry,const double CurrentTime,const float DeltaTime) override;
 bool HasEmptyBay() const;
 bool HasModalForTest() const { return ModalContent.IsValid(); }
 const FString& GetOpenModalName() const { return OpenModalName; }
private:
 friend class FIDFrontEndCameraInputTest;
 friend class FIDFrontEndDeploymentTest;
 friend class FIDFrontEndLobbyPanelsTest;
 enum class EScreen { Welcome, Profile, Hangar, Detail, Settings };
 TWeakObjectPtr<AIDController> Owner;
 TSharedPtr<SEditableTextBox> NameInput;
 EScreen Screen=EScreen::Welcome, ReturnScreen=EScreen::Welcome;
 FString Message;
 int32 Hardpoint=0;
 int32 DetailTab=0;
 bool bPointerDown=false, bDragging=false, bPinched=false;
 int32 PendingBay=INDEX_NONE, ActivePointer=INDEX_NONE;
 FVector2D GestureStart=FVector2D::ZeroVector, GestureLast=FVector2D::ZeroVector, GestureVelocity=FVector2D::ZeroVector;
 double GestureTime=0;
 TMap<int32,FVector2D> Touches;
 FReply BeginCameraPointer(const FPointerEvent&,int32 Bay=INDEX_NONE);
 void CancelCameraGesture();
 FVector2D CameraPixels(FVector2D Delta) const;
 bool bArsenal=false;
 float LayoutScale=1.f;
 FVector2D LocalSize=FVector2D(1280,720);
 UIDProgression* Progress() const;
 void Refresh();
 void Navigate(EScreen Next);
 void SelectClass(int32 Archetype);
 void SelectBay(int32 Bay);
 FReply SaveProfile();
 TSharedRef<SWidget> Welcome();
 TSharedRef<SWidget> Profile();
 TSharedRef<SWidget> Hangar();
 TSharedRef<SWidget> Detail();
 TSharedRef<SWidget> BayMarker(int32 Bay);
 TSharedRef<SWidget> Tile(int32 Icon,const FString& Label,TFunction<void()> Callback) const;
 void RefreshShowroomBay();
 bool BayLayout(int32 Bay,FVector2D& Pad,FVector2D& Top) const;
 TSharedRef<SWidget> Settings();
 void OpenModal(const FString& Name, TSharedRef<SWidget> Content);
 void CloseModal();
 void OpenShop();
 TSharedRef<SWidget> Text(const FString& Value,int32 Size=16,FLinearColor Color=FLinearColor::White) const;
 TSharedRef<SWidget> Action(const FString& Value,TFunction<void()> Callback,bool bPrimary=false) const;
 TSharedPtr<SWidget> ModalContent;
 FString OpenModalName;
};
