#include "IDFrontEnd.h"
#include "IDLobbyPanels.h"
#include "IDUIButton.h"
#include "IDUIIcons.h"
#include "IDShop.h"
#include "IDTasks.h"
#include "IDController.h"
#include "IDProgression.h"
#include "IDInventoryCatalog.h"
#include "IDRobot.h"
#include "IDGameState.h"
#include "IDWeaponCatalog.h"
#include "IDHangarDisplay.h"
#include "IDUIShop.h"
#include "IDUITasks.h"
#include "IDEvents.h"
#include "IDRewards.h"
#include "IDMail.h"
#include "IDUIMail.h"
#include "IDUIRanking.h"
#include "IDRanking.h"
#include "IDUIProfile.h"
#include "IDUINotice.h"
#include "Widgets/Layout/SDPIScaler.h"
#include "Widgets/SCanvas.h"
#include "Engine/GameInstance.h"
#include "GameFramework/GameUserSettings.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Text/STextBlock.h"
#include "InputCoreTypes.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Rendering/DrawElements.h"
#include "Widgets/SLeafWidget.h"
#include "Misc/Paths.h"
#include "HAL/PlatformTime.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Notifications/SProgressBar.h"

namespace
{
 const FLinearColor Ink=FLinearColor(FColor(16,24,32)), FrontEndPanel=FLinearColor(FColor(26,38,48));
 const FLinearColor FrontEndCyan=FLinearColor(FColor(112,184,196)), FrontEndOrange=FLinearColor(FColor(245,156,41)), FrontEndMuted=FLinearColor(FColor(168,181,189));

 const FEditableTextBoxStyle* ProfileInputStyle()
 {
     static const FEditableTextBoxStyle Style=FEditableTextBoxStyle(FCoreStyle::Get().GetWidgetStyle<FEditableTextBoxStyle>("NormalEditableTextBox"))
         .SetBackgroundImageNormal(FSlateRoundedBoxBrush(FLinearColor(.018f,.031f,.043f),3.f,FLinearColor(.17f,.23f,.28f),1.f))
         .SetBackgroundImageHovered(FSlateRoundedBoxBrush(FLinearColor(.025f,.042f,.056f),3.f,FrontEndCyan,1.f))
         .SetBackgroundImageFocused(FSlateRoundedBoxBrush(FLinearColor(.018f,.031f,.043f),3.f,FrontEndOrange,1.f))
         .SetForegroundColor(FLinearColor(.94f,.95f,.96f));
     return &Style;
 }

 // Paint the scrim independently of the content so the robot remains visible.
 class SOperationsBackdrop : public SLeafWidget
 {
 public:
     SLATE_BEGIN_ARGS(SOperationsBackdrop) {} SLATE_ARGUMENT(bool, Hangar) SLATE_END_ARGS()
     void Construct(const FArguments& Args){ bHangar=Args._Hangar; SetVisibility(EVisibility::HitTestInvisible); }
     virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(1280,720); }
     virtual int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle&,bool) const override
     {
         const FVector2D Size=G.GetLocalSize();
         const FLinearColor Dark(.008f,.014f,.022f);
         TArray<FSlateGradientStop> Side;
         Side.Emplace(FVector2D(0,0),Dark.CopyWithNewOpacity(.99f));
         Side.Emplace(FVector2D(Size.X*(bHangar?.18f:.31f),0),Dark.CopyWithNewOpacity(bHangar?0.f:.94f));
         Side.Emplace(FVector2D(Size.X*.51f,0),Dark.CopyWithNewOpacity(bHangar?0.f:.12f));
         if(bHangar) Side.Emplace(FVector2D(Size.X*.82f,0),Dark.CopyWithNewOpacity(0));
         Side.Emplace(FVector2D(Size.X,0),Dark.CopyWithNewOpacity(bHangar?.38f:.05f));
         FSlateDrawElement::MakeGradient(Out,Layer,G.ToPaintGeometry(),Side,Orient_Vertical);
         TArray<FSlateGradientStop> Vertical;
         Vertical.Emplace(FVector2D(0,0),Dark.CopyWithNewOpacity(bHangar?0.f:.72f));
         Vertical.Emplace(FVector2D(0,Size.Y*.20f),Dark.CopyWithNewOpacity(0));
         Vertical.Emplace(FVector2D(0,Size.Y*(bHangar?.86f:.66f)),Dark.CopyWithNewOpacity(0));
         Vertical.Emplace(FVector2D(0,Size.Y),Dark.CopyWithNewOpacity(.99f));
         FSlateDrawElement::MakeGradient(Out,Layer+1,G.ToPaintGeometry(),Vertical,Orient_Horizontal);
         return Layer+1;
     }
 private:
     bool bHangar=false;
 };
 // Brushes are cached: Slate borders keep raw pointers across refreshes.
 const FSlateBrush* Rounded(FLinearColor Fill,float Radius,FLinearColor Outline=FLinearColor::Transparent,float Width=0.f)
 {
     static TMap<FString,TUniquePtr<FSlateRoundedBoxBrush>> Cache;
     const FString Key=Fill.ToString()+Outline.ToString()+FString::SanitizeFloat(Radius)+FString::SanitizeFloat(Width);
     TUniquePtr<FSlateRoundedBoxBrush>& Brush=Cache.FindOrAdd(Key);
     if(!Brush) Brush=MakeUnique<FSlateRoundedBoxBrush>(Fill,Radius,Outline,Width);
     return Brush.Get();
 }

 const TCHAR* ModeNames[]={TEXT("Timed Hold"),TEXT("Domination"),TEXT("Beacon Rush"),TEXT("Team Deathmatch")};
 const TCHAR* FrontEndNames[]={TEXT("SCORPION"),TEXT("RONIN"),TEXT("FENRIR")};
 const TCHAR* Roles[]={TEXT("ASSAULT / ĐỘT KÍCH"),TEXT("SCOUT / CƠ ĐỘNG"),TEXT("HEAVY / PHÒNG THỦ")};
}

float IDLobbyScale(FVector2D ViewportSize)
{
 if(ViewportSize.X<=0 || ViewportSize.Y<=0) return 1.f;
 return FMath::Min(ViewportSize.Y/720.f,ViewportSize.X/1280.f);
}

void SIDFrontEnd::Tick(const FGeometry& Geometry,const double CurrentTime,const float DeltaTime)
{
 SCompoundWidget::Tick(Geometry,CurrentTime,DeltaTime);
 LocalSize=Geometry.GetLocalSize();
 LayoutScale=IDLobbyScale(LocalSize);
}

void SIDFrontEnd::Construct(const FArguments& Args)
{
 Owner=Args._Owner;
 Refresh();
}

UIDProgression* SIDFrontEnd::Progress() const
{
 return Owner.IsValid() && Owner->GetGameInstance()?Owner->GetGameInstance()->GetSubsystem<UIDProgression>():nullptr;
}

TSharedRef<SWidget> SIDFrontEnd::Text(const FString& Value,int32 Size,FLinearColor Color) const
{
 return SNew(STextBlock).Text(FText::FromString(Value)).ColorAndOpacity(Color)
     .Font(FCoreStyle::GetDefaultFontStyle(Size>=22?"Bold":"Regular",Size)).AutoWrapText(true);
}

TSharedRef<SWidget> SIDFrontEnd::Action(const FString& Value,TFunction<void()> Callback,bool bPrimary) const
{
 return SNew(SBox).MinDesiredHeight(bPrimary?58.f:40.f)
 [SNew(SIDUIButton).Primary(bPrimary).World(Owner.IsValid()?Owner->GetWorld():nullptr)
     .OnClicked(FSimpleDelegate::CreateLambda([Callback](){ Callback(); }))
     [Text(Value,bPrimary?19:14,bPrimary?FLinearColor(.018f,.025f,.03f):FLinearColor(.88f,.92f,.94f))]];
}

bool IDIsDragGesture(FVector2D Start,FVector2D Now)
{
 return (Now-Start).SizeSquared()>=64.0;
}

bool SIDFrontEnd::CanUseCameraInput() const
{
 return Owner.IsValid() && !ModalContent.IsValid() && (Screen==EScreen::Hangar || Screen==EScreen::Detail);
}

FVector2D SIDFrontEnd::CameraPixels(FVector2D Delta) const
{
 int32 W=0,H=0;
 if(Owner.IsValid()) Owner->GetViewportSize(W,H);
 const FVector2D Size=GetCachedGeometry().GetAbsoluteSize();
 return Size.X>0 && Size.Y>0 && W>0 && H>0 ? Delta*FVector2D(W/Size.X,H/Size.Y) : Delta;
}

void SIDFrontEnd::CancelCameraGesture()
{
 if(bDragging && Owner.IsValid()) Owner->HangarDragEnd(FVector2D::ZeroVector);
 bPointerDown=bDragging=bPinched=false; PendingBay=ActivePointer=INDEX_NONE; Touches.Empty();
 GestureVelocity=FVector2D::ZeroVector;
}

FReply SIDFrontEnd::BeginCameraPointer(const FPointerEvent& E,int32 Bay)
{
 if(!CanUseCameraInput()) return FReply::Unhandled();
 CancelCameraGesture();
 bPointerDown=true; PendingBay=Bay; ActivePointer=E.GetPointerIndex();
 GestureStart=GestureLast=E.GetScreenSpacePosition(); GestureTime=FPlatformTime::Seconds();
 // Capture routes release back here even when the pointer leaves the bay hotspot.
 return FReply::Handled().CaptureMouse(SharedThis(this));
}

FReply SIDFrontEnd::OnMouseButtonDown(const FGeometry&,const FPointerEvent& E)
{
 return E.GetEffectingButton()==EKeys::LeftMouseButton ? BeginCameraPointer(E) : FReply::Unhandled();
}

FReply SIDFrontEnd::OnMouseMove(const FGeometry&,const FPointerEvent& E)
{
 if(!CanUseCameraInput()){ CancelCameraGesture(); return FReply::Unhandled(); }
 if(!bPointerDown) return FReply::Unhandled();
 const FVector2D Now=E.GetScreenSpacePosition();
 const double Time=FPlatformTime::Seconds();
 if(!bDragging && IDIsDragGesture(GestureStart,Now)){
     bDragging=true; Owner->HangarDragBegin();
 }
 if(bDragging){
     const FVector2D Delta=CameraPixels(Now-GestureLast);
     GestureVelocity=Time>GestureTime ? Delta/(Time-GestureTime) : FVector2D::ZeroVector;
     Owner->HangarDrag(Delta);
 }
 GestureLast=Now; GestureTime=Time;
 return FReply::Handled();
}

FReply SIDFrontEnd::OnMouseButtonUp(const FGeometry&,const FPointerEvent& E)
{
 if(E.GetEffectingButton()!=EKeys::LeftMouseButton && !E.IsTouchEvent()) return FReply::Unhandled();
 if(!bPointerDown) return FReply::Unhandled();
 const bool Allowed=CanUseCameraInput();
 const int32 Bay=PendingBay;
 const bool Click=Allowed && !bDragging && !bPinched && !IDIsDragGesture(GestureStart,E.GetScreenSpacePosition());
 if(bDragging && Owner.IsValid()) Owner->HangarDragEnd(Allowed && FPlatformTime::Seconds()-GestureTime<.1 ? GestureVelocity : FVector2D::ZeroVector);
 bDragging=false; CancelCameraGesture();
 if(Click && Bay!=INDEX_NONE && Progress()){
     if(Progress()->GetEquippedRobot(Bay)==INDEX_NONE) OpenShop();
     else if(Progress()->GetSelectedSlot()==Bay) Navigate(EScreen::Detail);
     else SelectBay(Bay);
 }
 return FReply::Handled().ReleaseMouseCapture();
}

FReply SIDFrontEnd::OnMouseWheel(const FGeometry&,const FPointerEvent& E)
{
 if(!CanUseCameraInput()) return FReply::Unhandled();
 Owner->HangarZoom(E.GetWheelDelta()); return FReply::Handled();
}

FReply SIDFrontEnd::OnTouchStarted(const FGeometry& G,const FPointerEvent& E)
{
 if(!CanUseCameraInput()) return FReply::Unhandled();
 if(Touches.Num()==0){
     int32 Bay=INDEX_NONE;
     if(Screen==EScreen::Hangar){
         const FVector2D Local=G.AbsoluteToLocal(E.GetScreenSpacePosition())/LayoutScale;
         for(int32 I=0;I<AIDHangarDisplay::BayCount;++I){
             FVector2D Pad,Top;
             if(BayLayout(I,Pad,Top) && FMath::Abs(Local.X-Pad.X)<=FMath::Max(70.f,(Pad.Y-Top.Y)*.375f) && Local.Y>=Top.Y-30 && Local.Y<=Pad.Y+88){ Bay=I; break; }
         }
     }
     FReply Reply=BeginCameraPointer(E,Bay); Touches.Add(E.GetPointerIndex(),E.GetScreenSpacePosition()); return Reply;
 }
 Touches.Add(E.GetPointerIndex(),E.GetScreenSpacePosition());
 bPinched=true; PendingBay=INDEX_NONE;
 if(bDragging){ Owner->HangarDragEnd(FVector2D::ZeroVector); bDragging=false; }
 return FReply::Handled().CaptureMouse(SharedThis(this));
}

FReply SIDFrontEnd::OnTouchMoved(const FGeometry& G,const FPointerEvent& E)
{
 if(!CanUseCameraInput()){ CancelCameraGesture(); return FReply::Unhandled(); }
 if(!Touches.Contains(E.GetPointerIndex())) return FReply::Unhandled();
 if(Touches.Num()==2){
     TArray<FVector2D> Before; Touches.GenerateValueArray(Before);
     const double OldDistance=CameraPixels(Before[0]-Before[1]).Size();
     Touches[E.GetPointerIndex()]=E.GetScreenSpacePosition();
     TArray<FVector2D> After; Touches.GenerateValueArray(After);
     Owner->HangarZoom((CameraPixels(After[0]-After[1]).Size()-OldDistance)/100.f);
     return FReply::Handled();
 }
 Touches[E.GetPointerIndex()]=E.GetScreenSpacePosition();
 return !bPinched && E.GetPointerIndex()==ActivePointer ? OnMouseMove(G,E) : FReply::Handled();
}

FReply SIDFrontEnd::OnTouchEnded(const FGeometry& G,const FPointerEvent& E)
{
 if(!Touches.Contains(E.GetPointerIndex())) return FReply::Unhandled();
 Touches.Remove(E.GetPointerIndex());
 if(Touches.Num()>0) return FReply::Handled();
 return OnMouseButtonUp(G,E);
}

void SIDFrontEnd::OnMouseCaptureLost(const FCaptureLostEvent& E)
{
 CancelCameraGesture(); SCompoundWidget::OnMouseCaptureLost(E);
}

void SIDFrontEnd::Navigate(EScreen Next)
{
 CancelCameraGesture();
 if(HasMouseCapture()) FSlateApplication::Get().ReleaseAllPointerCapture();
 Screen=Next; Message.Empty();
 if(Owner.IsValid()) Owner->FocusHangarBay(Next==EScreen::Detail && Progress()?Progress()->GetSelectedSlot():INDEX_NONE);
 Refresh();
}

void SIDFrontEnd::Refresh()
{
 TSharedRef<SWidget> Content=SNullWidget::NullWidget;
 switch(Screen){
 case EScreen::Welcome: Content=Welcome(); break;
 case EScreen::Profile: Content=Profile(); break;
 case EScreen::Hangar: Content=Hangar(); break;
 case EScreen::Detail: Content=Detail(); break;
 case EScreen::Settings: Content=Settings(); break;
 }
 TSharedRef<SOverlay> Root=SNew(SOverlay)
     +SOverlay::Slot()[SNew(SOperationsBackdrop).Hangar(Screen==EScreen::Hangar || Screen==EScreen::Detail)]
     +SOverlay::Slot()[SNew(SDPIScaler).DPIScale_Lambda([this](){ return LayoutScale; })[Content]];
 if (ModalContent.IsValid())
     Root->AddSlot().ZOrder(100)[SNew(SBorder).BorderImage(Rounded(Ink,0.f)).Padding(48)[SNew(SVerticalBox)
         +SVerticalBox::Slot().FillHeight(1)[ModalContent.ToSharedRef()]
         +SVerticalBox::Slot().AutoHeight().Padding(0,12,0,0)[Action(TEXT("ĐÓNG"),[this](){ CloseModal(); },false)]]];
 ChildSlot[Root];
}

void SIDFrontEnd::OpenModal(const FString& Name,TSharedRef<SWidget> Content)
{
 CancelCameraGesture();
 if(HasMouseCapture()) FSlateApplication::Get().ReleaseAllPointerCapture();
 OpenModalName=Name; ModalContent=SIDUIReveal(Content); Refresh();
}

void SIDFrontEnd::CloseModal()
{
 ModalContent.Reset(); OpenModalName.Empty(); Refresh();
}

TSharedRef<SWidget> SIDFrontEnd::Welcome()
{
 return SNew(SOverlay)
 +SOverlay::Slot().Padding(54,32).HAlign(HAlign_Left).VAlign(VAlign_Top)
 [Text(TEXT("Đấu trường robot"),14,FrontEndMuted)]
 +SOverlay::Slot().Padding(54,112,0,0).HAlign(HAlign_Left).VAlign(VAlign_Top)
 [SNew(SBox).WidthOverride(390)
     [SNew(SVerticalBox)
         +SVerticalBox::Slot().AutoHeight()
         [SNew(STextBlock).Text(FText::FromString(TEXT("IRONDAWN")))
             .Font(FSlateFontInfo(FPaths::EngineContentDir()/TEXT("Slate/Fonts/Roboto-BoldCondensedItalic.ttf"),66))
             .ColorAndOpacity(FLinearColor(.94f,.95f,.96f))]
         +SVerticalBox::Slot().AutoHeight().Padding(2,14,25,0)
         [Text(TEXT("Cỗ máy của bạn.\nChiến trường của bạn."),26)]
         +SVerticalBox::Slot().AutoHeight().Padding(2,18,28,0)
         [Text(TEXT("Triển khai robot, phối hợp cùng đồng đội và kiểm soát năm cứ điểm."),16,FrontEndMuted)]
         +SVerticalBox::Slot().AutoHeight().Padding(0,34,32,0)
         [Action(TEXT("Vào game"),[this](){ Navigate(Progress() && !Progress()->GetPilotName().IsEmpty()?EScreen::Hangar:EScreen::Profile); },true)]
         +SVerticalBox::Slot().AutoHeight().Padding(0,10,32,0)
         [Action(TEXT("Cài đặt"),[this](){ ReturnScreen=Screen; Navigate(EScreen::Settings); })]]]
 +SOverlay::Slot().Padding(0,0,48,48).HAlign(HAlign_Right).VAlign(VAlign_Bottom)
 [SNew(SBox).WidthOverride(278)
     [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FrontEndPanel).Padding(22)
         [SNew(SVerticalBox)
             +SVerticalBox::Slot().AutoHeight()[Text(TEXT("Desert Relay"),25)]
             +SVerticalBox::Slot().AutoHeight().Padding(0,8)[Text(TEXT("Chiếm cứ điểm"),16,FrontEndOrange)]
             +SVerticalBox::Slot().AutoHeight()[Text(TEXT("6 đấu 6   /   10 phút"),15,FrontEndMuted)]]]]
 +SOverlay::Slot().Padding(54,0,0,38).HAlign(HAlign_Left).VAlign(VAlign_Bottom)
 [Text(TEXT("Chơi đơn với bot"),13,FrontEndMuted)];
}

TSharedRef<SWidget> SIDFrontEnd::Profile()
{
 const FString Existing=Progress()?Progress()->GetPilotName():FString();
 return SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Center)
 [SNew(SBox).WidthOverride(530)
     [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink).Padding(40)
         [SNew(SVerticalBox)
             +SVerticalBox::Slot().AutoHeight()[Text(TEXT("Hồ sơ phi công"),15,FrontEndCyan)]
             +SVerticalBox::Slot().AutoHeight().Padding(0,14)[Text(TEXT("Tên hiệu của bạn"),36)]
             +SVerticalBox::Slot().AutoHeight().Padding(0,4,0,22)[Text(TEXT("Đặt tên 1–24 ký tự. Hồ sơ lưu trên máy này."),16,FrontEndMuted)]
             +SVerticalBox::Slot().AutoHeight()
             [SAssignNew(NameInput,SEditableTextBox).Style(ProfileInputStyle()).Text(FText::FromString(Existing))
                 .HintText(FText::FromString(TEXT("Nhập tên phi công…")))
                 .Font(FCoreStyle::GetDefaultFontStyle("Regular",22)).Padding(FMargin(14))
                 .OnTextCommitted_Lambda([this](const FText&,ETextCommit::Type Type){ if(Type==ETextCommit::OnEnter) SaveProfile(); })]
             +SVerticalBox::Slot().AutoHeight().Padding(0,10)
             [SNew(STextBlock).Text_Lambda([this](){ return FText::FromString(Message); }).ColorAndOpacity(FrontEndOrange).AutoWrapText(true)]
             +SVerticalBox::Slot().AutoHeight().Padding(0,6)[Action(TEXT("Vào Hangar"),[this](){ SaveProfile(); },true)]
             +SVerticalBox::Slot().AutoHeight().Padding(0,6)[Action(TEXT("Quay lại"),[this](){ Navigate(Progress() && !Progress()->GetPilotName().IsEmpty()?EScreen::Hangar:EScreen::Welcome); })]
             +SVerticalBox::Slot().AutoHeight().Padding(0,18,0,0)[Text(TEXT("Bạn có thể đổi tên bất cứ lúc nào trong Hangar."),12,FrontEndMuted)]]]];
}

FReply SIDFrontEnd::SaveProfile()
{
 if(Progress() && NameInput.IsValid() && Progress()->SetPilotName(NameInput->GetText().ToString())) Navigate(EScreen::Hangar);
 else Message=TEXT("Vui lòng nhập tên từ 1 đến 24 ký tự, không xuống dòng.");
 return FReply::Handled();
}

void SIDFrontEnd::SelectClass(int32 Archetype)
{
 if(UIDProgression* P=Progress()){
     P->EquipRobot(P->GetSelectedSlot(),Archetype);
     if(Owner.IsValid()) Owner->PreviewRobot(Archetype);
     RefreshShowroomBay();
 }
 Message.Empty(); Refresh();
}

void SIDFrontEnd::SelectBay(int32 Bay)
{
 if(UIDProgression* P=Progress()){
     P->SelectSlot(Bay);
     if(Owner.IsValid()) Owner->PreviewRobot(P->GetEquippedRobot(Bay));
     if(Owner.IsValid() && Owner->GetHangarDisplay()) Owner->GetHangarDisplay()->SetSelectedBay(P->GetSelectedSlot());
 }
 Message.Empty(); Refresh();
}

bool SIDFrontEnd::BayLayout(int32 Bay,FVector2D& Pad,FVector2D& Top) const
{
 int32 W=0,H=0;
 if(!Owner.IsValid() || !Owner->ProjectHangarBay(Bay,Pad,Top)) return false;
 Owner->GetViewportSize(W,H);
 if(W<=0 || H<=0) return false;
 // Viewport pixels -> this widget's local space -> scaled layout units.
 const FVector2D Ratio=LocalSize/FVector2D(W,H)/LayoutScale;
 Pad*=Ratio; Top*=Ratio;
 return true;
}

TSharedRef<SWidget> SIDFrontEnd::BayMarker(int32 Bay)
{
 UIDProgression* P=Progress();
 const bool Selected=P && P->GetSelectedSlot()==Bay;
 const int32 RawType=P?P->GetEquippedRobot(Bay):INDEX_NONE;
 if(RawType==INDEX_NONE) return SNew(SBox).WidthOverride(64).HeightOverride(64)
     [SNew(SBorder).BorderImage(Rounded(FrontEndPanel,32.f,FrontEndOrange,2.f)).Padding(12)
         .OnMouseButtonDown_Lambda([this,Bay](const FGeometry&,const FPointerEvent& E){ return E.GetEffectingButton()==EKeys::LeftMouseButton ? BeginCameraPointer(E,Bay) : FReply::Unhandled(); })
         [SNew(SIDUIIcon).Kind(EIDUIIcon::Plus).Color(FrontEndOrange)]];
 const int32 Type=FMath::Clamp(RawType,0,2);
 const FLinearColor Accent=Selected?FrontEndOrange:FrontEndCyan;
 return SNew(SBorder).BorderImage(Rounded(FrontEndPanel,22.f,Accent,1.f)).Padding(FMargin(6,4))
     [SNew(SHorizontalBox)
         +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0,0,8,0)
         [SNew(SBox).WidthOverride(40).HeightOverride(40)
             [SNew(SBorder).BorderImage(Rounded(FrontEndPanel,20.f,Accent,2.f)).HAlign(HAlign_Center).VAlign(VAlign_Center).Padding(0)
                 [Text(FString::Printf(TEXT("Lv %d"),P->GetRobotLevel(Bay)),12,Accent)]]]
         +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Text(FrontEndNames[Type],14)]];
}

bool SIDFrontEnd::HasEmptyBay() const
{
 const UIDProgression* P=Progress();
 if(!P) return false;
 for(int32 I=0;I<AIDHangarDisplay::BayCount;++I) if(P->GetEquippedRobot(I)==INDEX_NONE) return true;
 return false;
}

void SIDFrontEnd::OpenShop()
{
 UGameInstance* GI=Owner.IsValid()?Owner->GetGameInstance():nullptr;
 UIDShop* Shop=GI?GI->GetSubsystem<UIDShop>():nullptr;
 if(Shop) OpenModal(TEXT("Shop"),IDMakeShopScreen(Shop,FSimpleDelegate::CreateLambda([this](){ CloseModal(); })));
 else { Message=TEXT("Cửa hàng chưa sẵn sàng."); Refresh(); }
}

TSharedRef<SWidget> SIDFrontEnd::Tile(int32 Icon,const FString& Label,TFunction<void()> Callback) const
{
 return SNew(SBox).WidthOverride(84).HeightOverride(84)
 [SNew(SIDUIButton).Style(EIDUIButtonStyle::Tile).World(Owner.IsValid()?Owner->GetWorld():nullptr)
     .OnClicked(FSimpleDelegate::CreateLambda([Callback](){ Callback(); }))
     [SNew(SVerticalBox)
         +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(SBox).WidthOverride(32).HeightOverride(32)[SNew(SIDUIIcon).Kind(static_cast<EIDUIIcon>(Icon)).Color(FrontEndCyan)]]
         +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0,4,0,0)[Text(Label,11)]]];
}

TSharedRef<SWidget> SIDFrontEnd::Hangar()
{
 UIDProgression* P=Progress();
 if(!P) return Text(TEXT("Không thể tải hồ sơ phi công."),24,FrontEndOrange);
 UGameInstance* GI=Owner.IsValid()?Owner->GetGameInstance():nullptr;
 const int32 Mode=Owner.IsValid()?FMath::Clamp(static_cast<int32>(Owner->FrontEndMode),0,3):0;
 auto CycleMode=[this](int32 Step){ if(Owner.IsValid()) Owner->FrontEndMode=static_cast<EIDMatchMode>((static_cast<int32>(Owner->FrontEndMode)+Step+4)%4); Refresh(); };
 FIDLobbyActions A;
 A.OpenShop=[this](){ OpenShop(); };
 A.OpenDailyTasks=[this](){ UGameInstance* Instance=Owner.IsValid()?Owner->GetGameInstance():nullptr; OpenModal(TEXT("Tasks"),IDMakeTasksScreen(Instance?Instance->GetSubsystem<UIDTasks>():nullptr)); };
 A.OpenCampaign=A.OpenDailyTasks;
 A.OpenEarnCredits=A.OpenDailyTasks;
 A.OpenEvent=[this](){ UGameInstance* Instance=Owner.IsValid()?Owner->GetGameInstance():nullptr; OpenModal(TEXT("Event"),IDMakeEventScreen(Instance,nullptr)); };
 A.OpenRewards=[this](){ UGameInstance* Instance=Owner.IsValid()?Owner->GetGameInstance():nullptr; OpenModal(TEXT("Rewards"),IDMakeRewardsScreen(Instance,nullptr)); };
 A.OpenOffers=[this](){ UGameInstance* Instance=Owner.IsValid()?Owner->GetGameInstance():nullptr; OpenModal(TEXT("Offers"),IDMakeOffersScreen(Instance,nullptr)); };
 A.OpenMail=[this](){ UGameInstance* GI=Owner.IsValid()?Owner->GetGameInstance():nullptr; OpenModal(TEXT("Mail"),IDMakeMailScreen(GI?GI->GetSubsystem<UIDMail>():nullptr)); };
 A.OpenRanking=[this](){ UGameInstance* GI=Owner.IsValid()?Owner->GetGameInstance():nullptr; OpenModal(TEXT("Ranking"),IDMakeRankingScreen(GI?GI->GetSubsystem<UIDRanking>():nullptr,GI?GI->GetSubsystem<UIDProgression>():nullptr)); };
 A.OpenProfile=[this](){ OpenModal(TEXT("Profile"),SNew(SVerticalBox)
     +SVerticalBox::Slot().FillHeight(1)[IDMakeProfileScreen(SNullWidget::NullWidget,[this](){ CloseModal(); })]
     +SVerticalBox::Slot().AutoHeight()[Action(TEXT("ĐỔI TÊN"),[this](){ CloseModal(); Navigate(EScreen::Profile); })]); };
 A.OpenNotice=[this](){ OpenModal(TEXT("Notice"),IDMakeNoticeScreen(FIDAgeNoticeConfig(),[this](){ CloseModal(); })); };
 A.OpenSettings=[this](){ ReturnScreen=Screen; Navigate(EScreen::Settings); };

 TSharedRef<SCanvas> Pads=SNew(SCanvas);
 for(int32 I=0;I<AIDHangarDisplay::BayCount;++I){
     auto Visible=[this,I](){ FVector2D X,Y; return BayLayout(I,X,Y)?EVisibility::Visible:EVisibility::Collapsed; };
     Pads->AddSlot().HAlign(HAlign_Center).VAlign(VAlign_Bottom)
         .Position_Lambda([this,I](){ FVector2D X,Y; return BayLayout(I,X,Y)?FVector2D(X.X,X.Y+10):FVector2D::ZeroVector; })
         .Size_Lambda([this,I](){ FVector2D X,Y; return BayLayout(I,X,Y)?FVector2D(FMath::Max(140.f,(X.Y-Y.Y)*.75f),FMath::Max(0.f,X.Y-Y.Y+40)):FVector2D::ZeroVector; })
         [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("NoBrush")).Visibility_Lambda(Visible)
             .OnMouseButtonDown_Lambda([this,I](const FGeometry&,const FPointerEvent& E){
                 return E.GetEffectingButton()==EKeys::LeftMouseButton ? BeginCameraPointer(E,I) : FReply::Unhandled(); })];
     Pads->AddSlot().HAlign(HAlign_Center).VAlign(VAlign_Top).Size(FVector2D(230,72))
         .Position_Lambda([this,I](){ FVector2D X,Y; return BayLayout(I,X,Y)?FVector2D(X.X,X.Y+16):FVector2D::ZeroVector; })
         [SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Top).Visibility_Lambda(Visible)[BayMarker(I)]];
 }
 TSharedRef<SVerticalBox> Banner=SNew(SVerticalBox);
 Banner->AddSlot().AutoHeight()[Text(HasEmptyBay()?TEXT("Bạn có ô trống cho robot mới"):(Message.IsEmpty()?TEXT("Chạm robot để chọn · chạm lần nữa để xem chi tiết"):Message),14,FrontEndMuted)];
 if(HasEmptyBay()){
     Banner->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(0,6)[Action(TEXT("MUA ROBOT"),A.OpenShop)];
     if(!Message.IsEmpty()) Banner->AddSlot().AutoHeight()[Text(Message,14,FrontEndOrange)];
 }
 return SNew(SOverlay)
 +SOverlay::Slot()[Pads]
 +SOverlay::Slot().VAlign(VAlign_Top)[IDMakeLobbyTopBar(GI,A)]
 +SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(200,80,320,0)
 [SNew(SBorder).BorderImage(Rounded(FrontEndPanel.CopyWithNewOpacity(.65f),12.f)).Padding(12)[Banner]]
 +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(20,84,0,0)[IDMakeLobbyLeftColumn(GI,A)]
 +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(20,0,0,24)
 [SNew(SHorizontalBox)
     +SHorizontalBox::Slot().AutoWidth()[Tile(static_cast<int32>(EIDUIIcon::Wrench),TEXT("XƯỞNG"),[this](){ bArsenal=false; Navigate(EScreen::Detail); })]
     +SHorizontalBox::Slot().AutoWidth().Padding(8,0)[Tile(static_cast<int32>(EIDUIIcon::Ammo),TEXT("KHO SÚNG"),[this](){ bArsenal=true; Navigate(EScreen::Detail); })]]
 +SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(0,84,24,0)
 [SNew(SBox).WidthOverride(280)[SNew(SVerticalBox)
     +SVerticalBox::Slot().AutoHeight()[SNew(SBox).HeightOverride(104)
         [SNew(SIDUIButton).Primary(true).World(Owner.IsValid()?Owner->GetWorld():nullptr)
             .OnClicked(FSimpleDelegate::CreateLambda([this](){ if(Owner.IsValid() && !Owner->DeployFromFrontEnd()){ Message=TEXT("Chưa thể ra trận. Hãy kiểm tra hồ sơ và robot."); Refresh(); } }))
             [SNew(SHorizontalBox)
                 +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Center)[Text(TEXT("RA TRẬN"),32,FLinearColor(.018f,.025f,.03f))]
                 +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(40).HeightOverride(40)[SNew(SIDUIIcon).Kind(EIDUIIcon::Chevrons).Color(FLinearColor(.018f,.025f,.03f))]]]]]
     +SVerticalBox::Slot().AutoHeight().Padding(0,8)[SNew(SHorizontalBox)
         +SHorizontalBox::Slot().AutoWidth()[Action(TEXT("‹"),[CycleMode](){ CycleMode(-1); })]
         +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Center).HAlign(HAlign_Center)[Text(ModeNames[Mode],14)]
         +SHorizontalBox::Slot().AutoWidth()[Action(TEXT("›"),[CycleMode](){ CycleMode(1); })]]
     +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)[IDMakeLobbyRightColumn(GI,A)]]]
 +SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Bottom).Padding(0,0,24,24)
 [SNew(SVerticalBox)
     +SVerticalBox::Slot().AutoHeight().Padding(0,0,0,8)[SNew(SBox).WidthOverride(200)[Action(TEXT("CHI TIẾT ROBOT"),[this](){ Navigate(EScreen::Detail); })]]
     +SVerticalBox::Slot().AutoHeight()[IDMakeLobbyShopButton(GI,A)]];
}

void SIDFrontEnd::RefreshShowroomBay()
{
 if(Owner.IsValid() && Owner->GetHangarDisplay() && Progress()) Owner->GetHangarDisplay()->RebuildBay(Progress(),Progress()->GetSelectedSlot());
}

TSharedRef<SWidget> SIDFrontEnd::Detail()
{
 UIDProgression* P=Progress();
 if(!P) return Text(TEXT("Không thể tải hồ sơ phi công."),24,FrontEndOrange);
 const int32 Bay=P->GetSelectedSlot(), Type=FMath::Clamp(P->GetEquippedRobot(Bay),0,2);
 AIDRobot* Robot=Owner.IsValid()?Cast<AIDRobot>(Owner->GetPawn()):nullptr;
 const FIDRobotStats Stats=AIDRobot::GetStats(Type);
 FIDLoadoutSnapshot Preview; const bool ValidBuild=P->GetCombatBuild(Bay,Preview);
 TSharedRef<SVerticalBox> Left=SNew(SVerticalBox);
 Left->AddSlot().AutoHeight()[Text(TEXT("Robot của bạn"),13,FrontEndCyan)];
 Left->AddSlot().AutoHeight().Padding(0,12)[Text(FrontEndNames[Type],34)];
 Left->AddSlot().AutoHeight()[Text(Roles[Type],14,FrontEndOrange)];
 Left->AddSlot().AutoHeight().Padding(0,8)[SNew(SBorder).BorderImage(Rounded(FrontEndPanel,16.f,FrontEndOrange,1.f)).Padding(8)
     [Text(FString::Printf(TEXT("Lv %d"),P->GetRobotLevel(Bay)),16,FrontEndOrange)]];
 // Each bar compares this chassis to the strongest current chassis for that stat.
 float MaxHealth=0,MaxShield=0,MaxSpeed=0;
 for(int32 I=0;I<3;++I){ const auto Base=AIDRobot::GetStats(I); MaxHealth=FMath::Max(MaxHealth,Base.Health); MaxShield=FMath::Max(MaxShield,Base.Shield); MaxSpeed=FMath::Max(MaxSpeed,Base.Speed); }
 auto StatBar=[this,&Left](const FString& Label,float Value,float Maximum){
     Left->AddSlot().AutoHeight().Padding(0,8,0,3)[Text(FString::Printf(TEXT("%s  %.0f"),*Label,Value),14,FrontEndMuted)];
     Left->AddSlot().AutoHeight()[SNew(SBox).HeightOverride(6)[SNew(SProgressBar).Percent(FMath::Clamp(Maximum>0?Value/Maximum:0.f,0.f,1.f)).FillColorAndOpacity(FrontEndCyan)]];
 };
 StatBar(TEXT("Máu"),Stats.Health*(ValidBuild?Preview.HealthScale:1.f),MaxHealth*(ValidBuild?Preview.HealthScale:1.f));
 StatBar(TEXT("Giáp / khiên"),Stats.Shield,MaxShield);
 StatBar(TEXT("Tốc độ"),Stats.Speed*(ValidBuild?Preview.SpeedScale:1.f),MaxSpeed*(ValidBuild?Preview.SpeedScale:1.f));
 float Firepower=0,MaxFirepower=0;
 if(ValidBuild) for(int32 I=0;I<Preview.WeaponIds.Num();++I){
     const auto& W=IDWeaponCatalog::Get(Preview.WeaponIds[I]);
     const float Scale=Preview.WeaponDamageScales.IsValidIndex(I)?Preview.WeaponDamageScales[I]:1.f;
     Firepower+=W.Damage*W.Pellets/FMath::Max(W.Interval,.001f)*Scale*Preview.DamageScale;
     float Best=0;
     for(const auto& Candidate:IDWeaponCatalog::All()) if(Candidate.Mount==W.Mount)
         Best=FMath::Max(Best,Candidate.Damage*Candidate.Pellets/FMath::Max(Candidate.Interval,.001f));
     MaxFirepower+=Best*Scale*Preview.DamageScale;
 }
 StatBar(TEXT("Hoả lực / giây"),Firepower,MaxFirepower);
 for(int32 I=0;I<3;++I) Left->AddSlot().AutoHeight().Padding(0,4)
     [Action(FString(I==Type?TEXT("●  "):TEXT("○  "))+FrontEndNames[I],[this,I](){ SelectClass(I); })];
 Left->AddSlot().AutoHeight().Padding(0,20,0,0)[Text(TEXT("Chọn khung robot cho bay này."),13,FrontEndMuted)];

 TSharedRef<SVerticalBox> Right=SNew(SVerticalBox);
 const TCHAR* SectionNames[]={TEXT("Trang bị"),TEXT("Nâng cấp"),TEXT("Phi công / hỗ trợ"),TEXT("Xưởng")};
 Right->AddSlot().AutoHeight()[Text(DetailTab==0 && bArsenal?TEXT("Kho vũ khí"):SectionNames[DetailTab],13,FrontEndCyan)];
 FIDLoadoutRecord Build;
 P->GetLoadout(Bay,Build);
 Hardpoint=FMath::Clamp(Hardpoint,0,FMath::Max(0,Build.Weapons.Num()-1));
 for(int32 H=0;H<Build.Weapons.Num();++H){
     FString Name=TEXT("Trống");
     for(const auto& Item:P->GetInventory()) if(Item.InstanceId==Build.Weapons[H]) Name=IDWeaponCatalog::Get(Item.DefinitionId).Name+FString::Printf(TEXT(" Lv%d"),Item.Level);
     Right->AddSlot().AutoHeight().Padding(0,4)
         [SNew(SIDUIButton).Style(EIDUIButtonStyle::Tile).World(Owner.IsValid()?Owner->GetWorld():nullptr)
             .OnClicked(FSimpleDelegate::CreateLambda([this,H](){ Hardpoint=H; DetailTab=0; bArsenal=true; Refresh(); }))
             [SNew(SHorizontalBox)
                 +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0,0,10,0)
                     [SNew(SBox).WidthOverride(32).HeightOverride(32)[SNew(SIDUIIcon).Kind(EIDUIIcon::Ammo).Color(H==Hardpoint?FrontEndOrange:FrontEndCyan)]]
                 +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Center)[Text(FString::Printf(TEXT("Slot %d · %s"),H+1,*Name),14)]]];
 }
 if(DetailTab==0) Right->AddSlot().AutoHeight().Padding(0,8)[Action(bArsenal?TEXT("Hỗ trợ / nâng cấp"):TEXT("Kho vũ khí sở hữu"),[this](){ bArsenal=!bArsenal; Refresh(); })];
 if(DetailTab==0 && bArsenal){
     for(const auto& Item:P->GetInventory()) if(Item.Kind==EIDInventoryKind::Weapon){
         const FGuid Id=Item.InstanceId;
         Right->AddSlot().AutoHeight().Padding(0,3)[Action(IDWeaponCatalog::Get(Item.DefinitionId).Name+FString::Printf(TEXT(" Lv%d"),Item.Level),[this,Bay,Id](){
             const bool Ok=Progress()->EquipWeapon(Bay,Hardpoint,Id); Message=Ok?TEXT("Đã lưu trang bị."):TEXT("Sai mount hoặc vũ khí đang dùng ở slot khác."); if(Ok) RefreshShowroomBay(); Refresh();
         })];
     }
 }else{
     if(DetailTab==1 || DetailTab==0) Right->AddSlot().AutoHeight().Padding(0,6)[Action(TEXT("Nâng cấp súng đang chọn"),[this,Build](){ Message=Build.Weapons.IsValidIndex(Hardpoint) && Progress()->UpgradeWeapon(Build.Weapons[Hardpoint])?TEXT("Đã nâng cấp súng."):TEXT("Không đủ credits / cấp tối đa."); Refresh(); })];
     if(DetailTab==2 || DetailTab==0) for(const auto& Item:P->GetInventory()) if(Item.Kind!=EIDInventoryKind::Weapon){
         const FGuid Id=Item.InstanceId; const auto Kind=Item.Kind;
         const TCHAR* Names[]={TEXT("Súng"),TEXT("Pilot"),TEXT("Drone"),TEXT("Mothership"),TEXT("Turret")};
         const bool Equipped=Build.Pilot==Id || Build.Drone==Id || Build.Mothership==Id || Build.Turret==Id;
         Right->AddSlot().AutoHeight().Padding(0,3)[Action(FString::Printf(TEXT("%s%s %d Lv%d"),Equipped?TEXT("● "):TEXT(""),Names[static_cast<int32>(Kind)],Item.DefinitionId,Item.Level),[this,Bay,Kind,Id](){ Message=Progress()->EquipSupport(Bay,Kind,Id)?TEXT("Đã lưu hỗ trợ."):TEXT("Không thể trang bị."); Refresh(); })];
         Right->AddSlot().AutoHeight()[Action(TEXT("Nâng cấp hỗ trợ"),[this,Id](){ Message=Progress()->UpgradeSupport(Id)?TEXT("Đã nâng cấp."):TEXT("Không đủ credits / cấp tối đa."); Refresh(); })];
         if(Kind==EIDInventoryKind::Pilot) for(int32 Skill=1;Skill<=3;++Skill) Right->AddSlot().AutoHeight()[Action(FString::Printf(TEXT("Huấn luyện: %s"),Skill==1?TEXT("Damage"):Skill==2?TEXT("Hull"):TEXT("Speed")),[this,Id,Skill](){ Message=Progress()->TrainPilotSkill(Id,Skill)?TEXT("Đã huấn luyện."):TEXT("Không thể huấn luyện."); Refresh(); })];
     }
     if(DetailTab==1 || DetailTab==0) for(int32 Branch=0;Branch<=2;++Branch){
         Right->AddSlot().AutoHeight().Padding(0,4)[Action(Branch==0?TEXT("Specialization cơ bản"):Branch==1?TEXT("Chọn specialization Attack"):TEXT("Chọn specialization Defense"),[this,Bay,Branch](){ Message=Progress()->SelectSpecialization(Bay,Branch)?TEXT("Đã chọn nhánh."):TEXT("Không thể chọn."); Refresh(); })];
         Right->AddSlot().AutoHeight()[Action(TEXT("Nâng cấp cell nhánh"),[this,Bay,Branch](){ Message=Progress()->UpgradeSpecialization(Bay,Branch)?TEXT("Đã nâng cấp cell."):TEXT("Không đủ credits / cell tối đa."); Refresh(); })];
     }
     if(DetailTab==1 || DetailTab==0) for(int32 Module=0;Module<2;++Module) Right->AddSlot().AutoHeight()[Action(Module==0?TEXT("Module: Repair"):TEXT("Module: Damage boost"),[this,Bay,Build,Module](){ Message=Progress()->SelectSpecialization(Bay,Build.Specialization,Module)?TEXT("Đã chọn module."):TEXT("Cần hoàn thành cell cơ bản."); Refresh(); })];
     if(DetailTab==2 || DetailTab==0) for(const auto& Support:IDInventoryCatalog::Supports()){
         const auto Kind=Support.Kind; const int32 Id=Support.Id;
         Right->AddSlot().AutoHeight().Padding(0,3)[Action(FString::Printf(TEXT("Tuyển %s / 500 CR"),Support.Name),[this,Kind,Id](){ Message=Progress()->RecruitSupport(Kind,Id)?TEXT("Đã thêm vào kho."):TEXT("Không đủ credits."); Refresh(); })];
     }
     if(DetailTab==1 || DetailTab==0) Right->AddSlot().AutoHeight().Padding(0,6)[Action(FString::Printf(TEXT("Nâng cấp robot / %d CR"),250*P->GetRobotLevel(Bay)),[this,Bay](){ Message=Progress()->UpgradeRobot(Bay)?TEXT("Đã nâng cấp robot."):TEXT("Không đủ credits / cấp tối đa."); Refresh(); })];
     Right->AddSlot().AutoHeight()[Text(TEXT("Build và hỗ trợ lưu cục bộ. Online dùng roster do server cấp."),11,FrontEndMuted)];
 }
 if(DetailTab==3){
 const int32 WorkshopWeapon=Type==0?30:Type==1?0:60;
 Right->AddSlot().AutoHeight().Padding(0,8)[Text(FString::Printf(TEXT("Workshop / %s / %d components"),*IDWeaponCatalog::Get(WorkshopWeapon).Name,P->GetComponents(WorkshopWeapon)),13,FrontEndCyan)];
 Right->AddSlot().AutoHeight()[Action(TEXT("+10 components / 100 CR"),[this,WorkshopWeapon](){ Message=Progress()->ProduceComponents(WorkshopWeapon)?TEXT("Đã sản xuất."):TEXT("Không đủ credits / đã đủ components."); Refresh(); })];
 Right->AddSlot().AutoHeight()[Action(TEXT("Chế tạo / 100 components"),[this,WorkshopWeapon](){ Message=Progress()->CraftWeapon(WorkshopWeapon)?TEXT("Đã thêm súng vào kho."):TEXT("Chưa đủ components."); Refresh(); })];
 Right->AddSlot().AutoHeight()[Action(TEXT("Thưởng 3 trận local / 300 CR"),[this](){ Message=Progress()->ClaimLocalTask()?TEXT("Đã nhận thưởng."):TEXT("Chưa hoàn thành hoặc đã nhận."); Refresh(); })];
 }
 TSharedRef<SHorizontalBox> Tabs=SNew(SHorizontalBox);
 const TCHAR* TabNames[]={TEXT("Trang bị"),TEXT("Nâng cấp"),TEXT("Phi công"),TEXT("Xưởng")};
 for(int32 I=0;I<4;++I) Tabs->AddSlot().FillWidth(1).Padding(4,0)
     [Action(TabNames[I],[this,I](){ DetailTab=I; bArsenal=I==0; Refresh(); },DetailTab==I)];
 return SNew(SVerticalBox)
 +SVerticalBox::Slot().AutoHeight()
 [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink).Padding(FMargin(28,18))
     [SNew(SHorizontalBox)
         +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(110)[Action(TEXT("‹  Sảnh"),[this](){ Navigate(EScreen::Hangar); })]]
         +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Center).Padding(20,0)[Text(FString::Printf(TEXT("Chi tiết robot   /   Bay %02d"),Bay+1),20,FrontEndCyan)]
         +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Text(FString::Printf(TEXT("%s CR"),*FText::AsNumber(P->GetCredits()).ToString()),17)]]]
 +SVerticalBox::Slot().FillHeight(1).Padding(24,20)
 [SNew(SHorizontalBox)
     +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(246)
         [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FrontEndPanel).Padding(20)[SNew(SScrollBox)+SScrollBox::Slot()[Left]]]]
     +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Bottom).HAlign(HAlign_Center)
         [Text(TEXT("Kéo để xoay · cuộn để phóng to"),12,FrontEndCyan)]
     +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(282)
         [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FrontEndPanel).Padding(20)
             [SNew(SScrollBox)+SScrollBox::Slot()[Right]]]]]
 +SVerticalBox::Slot().AutoHeight().Padding(24,0,24,8)[Tabs]
 +SVerticalBox::Slot().AutoHeight()
 [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink).Padding(FMargin(28,14))
     [SNew(SHorizontalBox)
         +SHorizontalBox::Slot().FillWidth(1)
         [SNew(SVerticalBox)
             +SVerticalBox::Slot().AutoHeight()[Text(FString::Printf(TEXT("Desert Relay / %s / 6 v 6"),ModeNames[Owner.IsValid()?static_cast<int32>(Owner->FrontEndMode):0]),16)]
             +SVerticalBox::Slot().AutoHeight().Padding(0,5)[Text(Message.IsEmpty()?TEXT("Chơi đơn với bot · Trận đấu bắt đầu khi bạn sẵn sàng."):Message,13,Message.IsEmpty()?FrontEndMuted:FrontEndOrange)]]
         +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(230)[Action(TEXT("Ra trận"),[this](){
             if(Owner.IsValid() && !Owner->DeployFromFrontEnd()){ Message=TEXT("Chưa thể ra trận. Hãy kiểm tra hồ sơ và robot."); Refresh(); }
         },true)]]]];
}

TSharedRef<SWidget> SIDFrontEnd::Settings()
{
 TSharedRef<SVerticalBox> Options=SNew(SVerticalBox);
 Options->AddSlot().AutoHeight()[Text(TEXT("Cài đặt"),36)];
 Options->AddSlot().AutoHeight().Padding(0,14)[Text(TEXT("Chất lượng đồ họa"),14,FrontEndCyan)];
 const TCHAR* Quality[]={TEXT("Thấp"),TEXT("Vừa"),TEXT("Cao"),TEXT("Rất cao")};
 UGameUserSettings* Settings=UGameUserSettings::GetGameUserSettings();
 for(int32 I=0;I<4;++I){
     const bool Active=Settings && Settings->GetOverallScalabilityLevel()==I;
     Options->AddSlot().AutoHeight().Padding(0,4)[Action(FString(Active?TEXT("●  "):TEXT(""))+Quality[I],[this,I](){
         if(UGameUserSettings* S=UGameUserSettings::GetGameUserSettings()){ S->SetOverallScalabilityLevel(I); S->ApplyNonResolutionSettings(); S->SaveSettings(); }
         Refresh();
     })];
 }
 if(Owner.IsValid()){
     Options->AddSlot().AutoHeight().Padding(0,12)[Text(FString::Printf(TEXT("Độ nhạy chuột / cảm ứng: %.2f"),Owner->GetAimSensitivity()),14,FrontEndCyan)];
     for(float Sensitivity:{.5f,1.f,1.5f,2.f}) Options->AddSlot().AutoHeight().Padding(0,2)
         [Action(FString::Printf(TEXT("Độ nhạy %.1f"),Sensitivity),[this,Sensitivity](){ if(Owner.IsValid()) Owner->SetAimSettings(Sensitivity,Owner->IsAimInverted()); Refresh(); })];
     Options->AddSlot().AutoHeight().Padding(0,4)[Action(Owner->IsAimInverted()?TEXT("Đảo trục dọc: Bật"):TEXT("Đảo trục dọc: Tắt"),[this](){ if(Owner.IsValid()) Owner->SetAimSettings(Owner->GetAimSensitivity(),!Owner->IsAimInverted()); Refresh(); })];
 }
 Options->AddSlot().AutoHeight().Padding(0,8)[Text(TEXT("WASD / kéo trái: di chuyển · Chuột / kéo phải: ngắm\nGiữ vùng FIRE: bắn · Space: kỹ năng · R: nạp · E: hỗ trợ · Q: orbital"),12,FrontEndMuted)];
 Options->AddSlot().AutoHeight().Padding(0,20)[Text(TEXT("Thiết lập được lưu cho lần mở game tiếp theo."),14,FrontEndMuted)];
 Options->AddSlot().AutoHeight()[Action(TEXT("Quay lại"),[this](){ Navigate(ReturnScreen); },true)];
 return SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Center)
     [SNew(SBox).WidthOverride(500)
         [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink).Padding(36)[SNew(SScrollBox)+SScrollBox::Slot()[Options]]]];
}

FReply SIDFrontEnd::OnKeyDown(const FGeometry& Geometry,const FKeyEvent& Event)
{
 if(Event.GetKey()==EKeys::Escape){
     if(ModalContent.IsValid()){ CloseModal(); return FReply::Handled(); }
     if(Screen==EScreen::Settings) Navigate(ReturnScreen);
     else if(Screen==EScreen::Profile) Navigate(Progress() && !Progress()->GetPilotName().IsEmpty()?EScreen::Hangar:EScreen::Welcome);
     else if(Screen==EScreen::Detail) Navigate(EScreen::Hangar);
     else if(Screen==EScreen::Hangar) Navigate(EScreen::Welcome);
     return FReply::Handled();
 }
 return SCompoundWidget::OnKeyDown(Geometry,Event);
}
