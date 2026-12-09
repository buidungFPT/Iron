#include "IDFrontEnd.h"
#include "IDController.h"
#include "IDProgression.h"
#include "IDRobot.h"
#include "IDWeaponCatalog.h"
#include "Engine/GameInstance.h"
#include "GameFramework/GameUserSettings.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Text/STextBlock.h"
#include "InputCoreTypes.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Rendering/DrawElements.h"
#include "Widgets/SLeafWidget.h"
#include "Misc/Paths.h"

namespace
{
 const FLinearColor Ink(.013f,.021f,.029f,.98f), FrontEndPanel(.022f,.035f,.047f,.87f);
 const FLinearColor FrontEndCyan(.44f,.72f,.77f), FrontEndOrange(.96f,.61f,.16f), FrontEndMuted(.64f,.70f,.74f);

 const FButtonStyle* ButtonStyle(bool Primary)
 {
     static const FButtonStyle Quiet=FButtonStyle()
         .SetNormal(FSlateRoundedBoxBrush(FLinearColor(.035f,.055f,.07f,.92f),3.f,FLinearColor(.14f,.20f,.24f),1.f))
         .SetHovered(FSlateRoundedBoxBrush(FLinearColor(.075f,.12f,.15f),3.f,FLinearColor(.40f,.60f,.66f),1.f))
         .SetPressed(FSlateRoundedBoxBrush(FLinearColor(.02f,.035f,.045f),3.f,FLinearColor(.7f,.77f,.80f),1.f))
         .SetNormalPadding(FMargin(0)).SetPressedPadding(FMargin(0));
     static const FButtonStyle Main=FButtonStyle()
         .SetNormal(FSlateRoundedBoxBrush(FrontEndOrange,3.f))
         .SetHovered(FSlateRoundedBoxBrush(FLinearColor(1.f,.76f,.30f),3.f))
         .SetPressed(FSlateRoundedBoxBrush(FLinearColor(.72f,.40f,.07f),3.f))
         .SetNormalPadding(FMargin(0)).SetPressedPadding(FMargin(0));
     return Primary?&Main:&Quiet;
 }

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
         Side.Emplace(FVector2D(Size.X*(bHangar?.23f:.31f),0),Dark.CopyWithNewOpacity(.94f));
         Side.Emplace(FVector2D(Size.X*.51f,0),Dark.CopyWithNewOpacity(.12f));
         Side.Emplace(FVector2D(Size.X,0),Dark.CopyWithNewOpacity(bHangar?.38f:.05f));
         FSlateDrawElement::MakeGradient(Out,Layer,G.ToPaintGeometry(),Side,Orient_Vertical);
         TArray<FSlateGradientStop> Vertical;
         Vertical.Emplace(FVector2D(0,0),Dark.CopyWithNewOpacity(.72f));
         Vertical.Emplace(FVector2D(0,Size.Y*.20f),Dark.CopyWithNewOpacity(0));
         Vertical.Emplace(FVector2D(0,Size.Y*.66f),Dark.CopyWithNewOpacity(0));
         Vertical.Emplace(FVector2D(0,Size.Y),Dark.CopyWithNewOpacity(.99f));
         FSlateDrawElement::MakeGradient(Out,Layer+1,G.ToPaintGeometry(),Vertical,Orient_Horizontal);
         return Layer+1;
     }
 private:
     bool bHangar=false;
 };
 const TCHAR* FrontEndNames[]={TEXT("SCORPION"),TEXT("HAWK"),TEXT("FENRIR")};
 const TCHAR* Roles[]={TEXT("ASSAULT / ĐỘT KÍCH"),TEXT("SCOUT / CƠ ĐỘNG"),TEXT("HEAVY / PHÒNG THỦ")};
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
 [SNew(SButton).ButtonStyle(ButtonStyle(bPrimary))
     .ContentPadding(FMargin(16,9)).HAlign(HAlign_Center).VAlign(VAlign_Center)
     .OnClicked_Lambda([Callback](){ Callback(); return FReply::Handled(); })
     [Text(Value,bPrimary?19:14,bPrimary?FLinearColor(.018f,.025f,.03f):FLinearColor(.88f,.92f,.94f))]];
}

void SIDFrontEnd::Navigate(EScreen Next)
{
 Screen=Next; Message.Empty(); Refresh();
}

void SIDFrontEnd::Refresh()
{
 TSharedRef<SWidget> Content=SNullWidget::NullWidget;
 switch(Screen){
 case EScreen::Welcome: Content=Welcome(); break;
 case EScreen::Profile: Content=Profile(); break;
 case EScreen::Hangar: Content=Hangar(); break;
 case EScreen::Settings: Content=Settings(); break;
 }
 ChildSlot
 [SNew(SOverlay)
     +SOverlay::Slot()[SNew(SOperationsBackdrop).Hangar(Screen==EScreen::Hangar)]
     +SOverlay::Slot()[SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
         [SNew(SBox).WidthOverride(1280).HeightOverride(720)[Content]]]];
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
 }
 Message.Empty(); Refresh();
}

void SIDFrontEnd::SelectBay(int32 Bay)
{
 if(UIDProgression* P=Progress()){
     P->SelectSlot(Bay);
     if(Owner.IsValid()) Owner->PreviewRobot(P->GetEquippedRobot(Bay));
 }
 Message.Empty(); Refresh();
}

TSharedRef<SWidget> SIDFrontEnd::Hangar()
{
 UIDProgression* P=Progress();
 if(!P) return Text(TEXT("Không thể tải hồ sơ phi công."),24,FrontEndOrange);
 const int32 Bay=P->GetSelectedSlot(), Type=FMath::Clamp(P->GetEquippedRobot(Bay),0,2);
 AIDRobot* Robot=Owner.IsValid()?Cast<AIDRobot>(Owner->GetPawn()):nullptr;
 const FIDRobotStats Stats=AIDRobot::GetStats(Type);
 TSharedRef<SVerticalBox> Left=SNew(SVerticalBox);
 Left->AddSlot().AutoHeight()[Text(TEXT("Robot của bạn"),13,FrontEndCyan)];
 Left->AddSlot().AutoHeight().Padding(0,12)[Text(FrontEndNames[Type],34)];
 Left->AddSlot().AutoHeight()[Text(Roles[Type],14,FrontEndOrange)];
 Left->AddSlot().AutoHeight().Padding(0,22)[Text(FString::Printf(TEXT("GIÁP     %.0f\nKHIÊN    %.0f\nTỐC ĐỘ   %.0f"),Stats.Health,Stats.Shield,Stats.Speed),17,FrontEndMuted)];
 for(int32 I=0;I<3;++I) Left->AddSlot().AutoHeight().Padding(0,4)
     [Action(FString(I==Type?TEXT("●  "):TEXT("○  "))+FrontEndNames[I],[this,I](){ SelectClass(I); })];
 Left->AddSlot().AutoHeight().Padding(0,20,0,0)[Text(TEXT("Chọn khung robot phù hợp với lối chơi."),13,FrontEndMuted)];

 TSharedRef<SVerticalBox> Right=SNew(SVerticalBox);
 Right->AddSlot().AutoHeight()[Text(bArsenal?TEXT("Kho vũ khí"):TEXT("Trang bị"),13,FrontEndCyan)];
 const FIDWeaponDefinition& SelectedWeapon=IDWeaponCatalog::Get(Owner.IsValid()?Owner->GetFrontEndWeapon():30);
 Right->AddSlot().AutoHeight().Padding(0,12)[Text(Robot?SelectedWeapon.Name:TEXT("CHƯA CÓ ROBOT"),22)];
 if(Robot){
     const auto& W=SelectedWeapon;
     Right->AddSlot().AutoHeight()[Text(FString::Printf(TEXT("%.0f sát thương × %d\nTầm %.0f m · %d đạn / băng"),W.Damage,W.Pellets,W.Range/100,W.Magazine),14,FrontEndMuted)];
 }
 Right->AddSlot().AutoHeight().Padding(0,14)[Action(bArsenal?TEXT("Đóng kho vũ khí"):TEXT("Đổi vũ khí"),[this](){ bArsenal=!bArsenal; Refresh(); })];
 if(bArsenal){
     // Standard and Overdrive across Light/Medium/Heavy; Titan mounts remain in the combat hangar.
     for(int32 Row=0;Row<4;++Row){
         const int32 Index=WeaponPage*4+Row;
         if(Index>=180) break;
         const int32 Id=Index<90?Index:Index+60;
         const auto& W=IDWeaponCatalog::Get(Id);
         Right->AddSlot().AutoHeight().Padding(0,3)[Action((SelectedWeapon.Id==Id?FString(TEXT("●  ")):FString())+W.Name,[this,Id](){
             if(Owner.IsValid()){ Owner->SelectFrontEndWeapon(Id); Message=TEXT("Vũ khí sẽ được trang bị khi ra trận."); Refresh(); }
         })];
     }
     Right->AddSlot().AutoHeight().Padding(0,6)
     [SNew(SHorizontalBox)
         +SHorizontalBox::Slot().FillWidth(1)[Action(TEXT("←"),[this](){ WeaponPage=(WeaponPage+44)%45; Refresh(); })]
         +SHorizontalBox::Slot().FillWidth(1)[Text(FString::Printf(TEXT(" %d / 45"),WeaponPage+1),14,FrontEndMuted)]
         +SHorizontalBox::Slot().FillWidth(1)[Action(TEXT("→"),[this](){ WeaponPage=(WeaponPage+1)%45; Refresh(); })]];
 }else{
     Right->AddSlot().AutoHeight().Padding(0,12)[Text(TEXT("Kỹ năng"),13,FrontEndCyan)];
     const TCHAR* Abilities[]={TEXT("Hồi phục giáp"),TEXT("Lướt nhanh"),TEXT("Tăng cường khiên")};
     Right->AddSlot().AutoHeight().Padding(0,8)[Text(Abilities[Type],20)];
     Right->AddSlot().AutoHeight().Padding(0,12)[Text(TEXT("Titan Kid được kích hoạt trong trận khi đủ năng lượng."),14,FrontEndMuted)];
     const int32 Level=P->GetRobotLevel(Bay);
     Right->AddSlot().AutoHeight().Padding(0,12)[Action(Level>=12?TEXT("ĐẠT CẤP TỐI ĐA"):FString::Printf(TEXT("NÂNG CẤP / %d CR"),250*Level),[this,Bay](){
         if(Progress()) Message=Progress()->UpgradeRobot(Bay)?TEXT("Đã nâng cấp hồ sơ robot."):TEXT("Không đủ credits hoặc đã đạt cấp tối đa.");
         Refresh();
     })];
     Right->AddSlot().AutoHeight()[Text(TEXT("Cấp hồ sơ được lưu; chỉ số chiến đấu hiện dùng mức cơ bản."),11,FrontEndMuted)];
 }
 TSharedRef<SHorizontalBox> Bays=SNew(SHorizontalBox);
 for(int32 I=0;I<5;++I){
     const int32 BayType=FMath::Clamp(P->GetEquippedRobot(I),0,2);
     Bays->AddSlot().FillWidth(1).Padding(4,0)
     [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
         .BorderBackgroundColor(I==Bay?FrontEndOrange:FLinearColor(.12f,.17f,.20f,.7f)).Padding(FMargin(1,1,1,I==Bay?3:1))
         [Action(FString::Printf(TEXT("%02d   %s   /   Lv %d"),I+1,FrontEndNames[BayType],P->GetRobotLevel(I)),[this,I](){ SelectBay(I); })]];
 }
 return SNew(SVerticalBox)
 +SVerticalBox::Slot().AutoHeight()
 [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink).Padding(FMargin(28,18))
     [SNew(SHorizontalBox)
         +SHorizontalBox::Slot().FillWidth(1)[Text(TEXT("IRONDAWN   /   Hangar"),20,FrontEndCyan)]
         +SHorizontalBox::Slot().AutoWidth().Padding(16,0)[Text(FString::Printf(TEXT("%s  /  LV %d   ·   %d CR"),*P->GetPilotName(),P->GetLevel(),P->GetCredits()),16)]
         +SHorizontalBox::Slot().AutoWidth()[Action(TEXT("Cài đặt"),[this](){ ReturnScreen=Screen; Navigate(EScreen::Settings); })]]]
 +SVerticalBox::Slot().FillHeight(1).Padding(24,20)
 [SNew(SHorizontalBox)
     +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(246)
         [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FrontEndPanel).Padding(20)[Left]]]
     +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Bottom).HAlign(HAlign_Center)
         [Text(TEXT("Sẵn sàng triển khai"),12,FrontEndCyan)]
     +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(282)
         [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FrontEndPanel).Padding(20)
             [SNew(SScrollBox)+SScrollBox::Slot()[Right]]]]]
 +SVerticalBox::Slot().AutoHeight().Padding(24,0,24,12)[Bays]
 +SVerticalBox::Slot().AutoHeight()
 [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink).Padding(FMargin(28,14))
     [SNew(SHorizontalBox)
         +SHorizontalBox::Slot().FillWidth(1)
         [SNew(SVerticalBox)
             +SVerticalBox::Slot().AutoHeight()[Text(TEXT("Desert Relay   /   Chiếm cứ điểm   /   6 đấu 6"),16)]
             +SVerticalBox::Slot().AutoHeight().Padding(0,5)[Text(Message.IsEmpty()?TEXT("Chơi đơn với bot · Trận đấu bắt đầu khi bạn sẵn sàng."):Message,13,Message.IsEmpty()?FrontEndMuted:FrontEndOrange)]]
         +SHorizontalBox::Slot().AutoWidth().Padding(12,0)[Action(TEXT("Đổi tên"),[this](){ Navigate(EScreen::Profile); })]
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
 Options->AddSlot().AutoHeight().Padding(0,20)[Text(TEXT("Thiết lập được lưu cho lần mở game tiếp theo."),14,FrontEndMuted)];
 Options->AddSlot().AutoHeight()[Action(TEXT("Quay lại"),[this](){ Navigate(ReturnScreen); },true)];
 return SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Center)
     [SNew(SBox).WidthOverride(500)
         [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink).Padding(36)[Options]]];
}

FReply SIDFrontEnd::OnKeyDown(const FGeometry& Geometry,const FKeyEvent& Event)
{
 if(Event.GetKey()==EKeys::Escape){
     if(Screen==EScreen::Settings) Navigate(ReturnScreen);
     else if(Screen==EScreen::Profile) Navigate(Progress() && !Progress()->GetPilotName().IsEmpty()?EScreen::Hangar:EScreen::Welcome);
     else if(Screen==EScreen::Hangar) Navigate(EScreen::Welcome);
     return FReply::Handled();
 }
 return SCompoundWidget::OnKeyDown(Geometry,Event);
}
