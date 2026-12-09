#include "IDLobbyPanels.h"
#include "IDProgression.h"
#include "IDUIButton.h"
#include "IDUIIcons.h"
#include "IDUIBadge.h"
#include "IDUICountdown.h"
#include "IDUIProfile.h"
#include "IDMail.h"
#include "IDTasks.h"
#include "IDRewards.h"
#include "IDEvents.h"
#include "Engine/GameInstance.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

bool IDLobbyTokenLocked(int32 Level) { return Level < 10; }

namespace
{
const FLinearColor Ink(FColor(235,238,240)), Muted(FColor(168,181,189)), Accent(FColor(112,184,196));
FText T(const TCHAR* S) { return FText::FromString(S); }
UIDProgression* Prog(TWeakObjectPtr<UGameInstance> GI) { return GI.IsValid() ? GI->GetSubsystem<UIDProgression>() : nullptr; }
const FSlateBrush* ChipBrush()
{
    static const FSlateRoundedBoxBrush Brush(FLinearColor(FColor(16,24,32)),18.f,FLinearColor(112/255.f,184/255.f,196/255.f,.25f),1.f);
    return &Brush;
}
// local, chưa có lịch server: FIDOffer không có trường EndUtc; giữ mốc ổn định cho mỗi chu kỳ 4 giờ.
FDateTime LocalScheduleEnd()
{
    const int64 Period=ETimespan::TicksPerHour*4;
    return FDateTime((FDateTime::UtcNow().GetTicks()/Period+1)*Period);
}
FDateTime EventEnd(TWeakObjectPtr<UGameInstance> GI)
{
    if(GI.IsValid()) if(auto* Events=GI->GetSubsystem<UIDEvents>())
    { const auto Active=Events->GetActiveEvent(); if(Active.IsSet()) return Active.GetValue().EndUtc; }
    return LocalScheduleEnd();
}
FText EventTitle(TWeakObjectPtr<UGameInstance> GI)
{
    if(GI.IsValid()) if(auto* Events=GI->GetSubsystem<UIDEvents>())
    { const auto Active=Events->GetActiveEvent(); if(Active.IsSet()) return FText::FromString(Active.GetValue().Title); }
    return T(TEXT("Sự kiện"));
}
TSharedRef<SWidget> Icon(EIDUIIcon Kind,float Size,FLinearColor Color=Accent)
{ return SNew(SBox).WidthOverride(Size).HeightOverride(Size)[SNew(SIDUIIcon).Kind(Kind).Color(Color)]; }
TSharedRef<SWidget> Click(TSharedRef<SWidget> Content,UGameInstance* GI,TFunction<void()> Fn,EIDUIButtonStyle Style=EIDUIButtonStyle::Tile)
{
    return SNew(SIDUIButton).Style(Style).World(GI?GI->GetWorld():nullptr)
        .OnClicked(FSimpleDelegate::CreateLambda([Fn=MoveTemp(Fn)](){if(Fn) Fn();}))[Content];
}
TSharedRef<SWidget> Label(const TCHAR* Text,int32 Size=11,FLinearColor Color=Ink)
{ return SNew(STextBlock).Text(T(Text)).Font(FCoreStyle::GetDefaultFontStyle("Bold",Size)).ColorAndOpacity(Color).Justification(ETextJustify::Center); }
TSharedRef<SWidget> Tile(UGameInstance* GI,const TCHAR* Text,EIDUIIcon Kind,TFunction<void()> Fn,float Size,TAttribute<int32> Count=0,bool bAlert=false,bool bTimer=false)
{
    TSharedRef<SVerticalBox> Body=SNew(SVerticalBox)
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[Icon(Kind,Size==84?36:24)]
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0,3,0,0)[SNew(SBox).WidthOverride(Size-8)[SNew(STextBlock).Text(T(Text)).Font(FCoreStyle::GetDefaultFontStyle("Regular",Size==84?11:9)).ColorAndOpacity(Ink).Justification(ETextJustify::Center).AutoWrapText(true)]];
    if(bTimer) Body->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(0,2,0,0)
        [SNew(SBorder).BorderImage(ChipBrush()).Padding(FMargin(3,0))[SNew(SIDCountdown).EndUtc(TAttribute<FDateTime>::CreateLambda([](){return LocalScheduleEnd();}))]];
    TSharedRef<SWidget> Content=IDWithBadge(Click(Body,GI,MoveTemp(Fn)),bAlert?TAttribute<int32>(0):Count);
    if(bAlert) Content=SNew(SOverlay)
        +SOverlay::Slot()[Content]
        +SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top)
            [SNew(SBorder).BorderImage(ChipBrush()).Padding(FMargin(5,1))
                .Visibility_Lambda([Count](){return Count.Get()>0?EVisibility::HitTestInvisible:EVisibility::Collapsed;})[Label(TEXT("!"),11)]];
    return SNew(SBox).WidthOverride(Size).HeightOverride(Size)[Content];
}
TAttribute<int32> CampaignClaimable(TWeakObjectPtr<UGameInstance> WeakGI)
{
    return TAttribute<int32>::CreateLambda([WeakGI]()
    {
        if (!WeakGI.IsValid()) return 0;
        if (auto* Tasks = WeakGI->GetSubsystem<UIDTasks>())
        {
            int32 Count = 0;
            for (const FIDCampaignMilestone& Milestone : Tasks->GetCampaignMilestones())
                if (!Milestone.bClaimed && Tasks->GetCampaignScore() >= Milestone.Score) ++Count;
            return Count;
        }
        return 0;
    });
}
class SLobbyTopShade : public SLeafWidget
{
public:
    SLATE_BEGIN_ARGS(SLobbyTopShade) {} SLATE_END_ARGS()
    void Construct(const FArguments&) { SetVisibility(EVisibility::HitTestInvisible); }
    virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(1,64); }
    virtual int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle&,bool) const override
    {
        TArray<FSlateGradientStop> Stops;
        Stops.Emplace(FVector2D(0,0),FLinearColor(FColor(16,24,32)).CopyWithNewOpacity(.96f));
        Stops.Emplace(FVector2D(0,G.GetLocalSize().Y),FLinearColor(FColor(16,24,32)).CopyWithNewOpacity(.25f));
        FSlateDrawElement::MakeGradient(Out,Layer,G.ToPaintGeometry(),Stops,Orient_Horizontal);
        return Layer;
    }
};
TSharedRef<SWidget> Currency(UGameInstance* GI,EIDCurrency CurrencyKind,const TCHAR* Name,EIDUIIcon Kind,TFunction<void()> Fn)
{
    TWeakObjectPtr<UGameInstance> WeakGI(GI);
    const auto Locked=[WeakGI,CurrencyKind](){const auto* P=Prog(WeakGI); return CurrencyKind==EIDCurrency::Token && IDLobbyTokenLocked(P?P->GetLevel():1);};
    auto Plus=Click(Icon(EIDUIIcon::Plus,12,Ink),GI,MoveTemp(Fn));
    Plus->SetVisibility(TAttribute<EVisibility>::CreateLambda([Locked](){return Locked()?EVisibility::Collapsed:EVisibility::Visible;}));
    return SNew(SBorder).BorderImage(ChipBrush()).Padding(FMargin(9,4))
        [SNew(SHorizontalBox)
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SOverlay)
            +SOverlay::Slot()[SNew(SBox).WidthOverride(20).HeightOverride(20)[SNew(SIDUIIcon).Kind(Kind).Color(Accent).Visibility_Lambda([Locked](){return Locked()?EVisibility::Collapsed:EVisibility::HitTestInvisible;})]]
            +SOverlay::Slot()[SNew(SBox).WidthOverride(20).HeightOverride(20)[SNew(SIDUIIcon).Kind(EIDUIIcon::Lock).Color(Muted).Visibility_Lambda([Locked](){return Locked()?EVisibility::HitTestInvisible:EVisibility::Collapsed;})]]]
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(6,0)[SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",12)).ColorAndOpacity(Ink).Text_Lambda([WeakGI,CurrencyKind,Name,Locked](){if(Locked()) return T(TEXT("Token · Cấp 10")); const auto* P=Prog(WeakGI); return FText::Format(T(TEXT("{0}  {1}")),T(Name),FText::AsNumber(P?P->GetBalance(CurrencyKind):0));})]
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(26).HeightOverride(26)[Plus]]];
}
}

TSharedRef<SWidget> IDMakeLobbyTopBar(UGameInstance* GI,const FIDLobbyActions& A)
{
    TWeakObjectPtr<UGameInstance> WeakGI(GI);
    const auto* P=Prog(WeakGI);
    auto Profile=SNew(SHorizontalBox)
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(52).HeightOverride(52)[SNew(SIDXPProgressRing).Percent(TAttribute<float>::CreateLambda([WeakGI](){const auto* Progress=Prog(WeakGI); return Progress?Progress->GetXPProgress():0.f;})).Level(TAttribute<int32>::CreateLambda([WeakGI](){const auto* Progress=Prog(WeakGI); return Progress?Progress->GetLevel():1;}))]]
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8,0)[SNew(SVerticalBox)
            +SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text_Lambda([WeakGI](){const auto* Progress=Prog(WeakGI); return Progress?FText::FromString(Progress->GetPilotName()):T(TEXT("Phi công"));}).Font(FCoreStyle::GetDefaultFontStyle("Bold",16)).ColorAndOpacity(Ink)]
            +SVerticalBox::Slot().AutoHeight()[Label(TEXT("PHI CÔNG"),9,Muted)]];
    return SNew(SBox).HeightOverride(64)[SNew(SOverlay)
        +SOverlay::Slot()[SNew(SLobbyTopShade)]
        +SOverlay::Slot().Padding(10,3)[SNew(SHorizontalBox)
            +SHorizontalBox::Slot().FillWidth(1).HAlign(HAlign_Left)[Click(Profile,GI,A.OpenProfile,EIDUIButtonStyle::Quiet)]
            +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(4,0)[Currency(GI,EIDCurrency::Core,TEXT("Core"),EIDUIIcon::Star,A.OpenShop)]
            +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(4,0)[Currency(GI,EIDCurrency::Credits,TEXT("CR"),EIDUIIcon::Chevrons,A.OpenEarnCredits)]
            +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(4,0)[Currency(GI,EIDCurrency::Token,TEXT("Token"),EIDUIIcon::Ammo,A.OpenShop)]
            +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8,0,0,0)[SNew(SBox).WidthOverride(44).HeightOverride(44)[Click(Icon(EIDUIIcon::Gear,28),GI,A.OpenSettings)]]]];
}
TSharedRef<SWidget> IDMakeLobbyLeftColumn(UGameInstance* GI,const FIDLobbyActions& A)
{
    TWeakObjectPtr<UGameInstance> WeakGI(GI);
    auto Event=IDMakeEventBanner(
        SNew(STextBlock).Text_Lambda([WeakGI](){return EventTitle(WeakGI);}).Font(FCoreStyle::GetDefaultFontStyle("Bold",11)).ColorAndOpacity(Ink),
        TAttribute<FDateTime>::CreateLambda([WeakGI](){return EventEnd(WeakGI);}));
    return SNew(SBox).WidthOverride(180)[SNew(SVerticalBox)
        +SVerticalBox::Slot().AutoHeight()[SNew(SBox).WidthOverride(180).HeightOverride(90)[Click(Event,GI,A.OpenEvent)]]
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(0,6,0,0)[Tile(GI,TEXT("Chiến dịch"),EIDUIIcon::Star,A.OpenCampaign,84,CampaignClaimable(WeakGI))]
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(0,6,0,0)[Tile(GI,TEXT("Hòm tiếp tế"),EIDUIIcon::Crate,A.OpenRewards,84,TAttribute<int32>::CreateLambda([WeakGI](){if(WeakGI.IsValid()) if(auto* S=WeakGI->GetSubsystem<UIDRewards>()) return S->GetPoints()>=100?1:0; return 0;}),true)]
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(0,6,0,0)[Tile(GI,TEXT("Ưu đãi"),EIDUIIcon::Cart,A.OpenOffers,84,0,false,true)]
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(0,6,0,0)[SNew(SBox).WidthOverride(44).HeightOverride(28)[Click(Label(TEXT("18+")),GI,A.OpenNotice)]]];
}
TSharedRef<SWidget> IDMakeLobbyRightColumn(UGameInstance* GI,const FIDLobbyActions& A)
{
    TWeakObjectPtr<UGameInstance> WeakGI(GI);
    return SNew(SBox).WidthOverride(64)[SNew(SVerticalBox)
        +SVerticalBox::Slot().AutoHeight()[Tile(GI,TEXT("Nhiệm vụ ngày"),EIDUIIcon::Check,A.OpenDailyTasks,64,TAttribute<int32>::CreateLambda([WeakGI](){if(WeakGI.IsValid()) if(auto* S=WeakGI->GetSubsystem<UIDTasks>()) return S->GetClaimableCount(); return 0;}))]
        +SVerticalBox::Slot().AutoHeight().Padding(0,6)[Tile(GI,TEXT("Xếp hạng"),EIDUIIcon::Trophy,A.OpenRanking,64)]
        +SVerticalBox::Slot().AutoHeight()[Tile(GI,TEXT("Hộp thư"),EIDUIIcon::Envelope,A.OpenMail,64,TAttribute<int32>::CreateLambda([WeakGI](){if(WeakGI.IsValid()) if(auto* S=WeakGI->GetSubsystem<UIDMail>()) return S->GetUnreadCount(); return 0;}))]];
}
TSharedRef<SWidget> IDMakeLobbyShopButton(UGameInstance* GI,const FIDLobbyActions& A)
{
    return SNew(SBox).WidthOverride(200).HeightOverride(72)[Click(SNew(SHorizontalBox)
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8,0)[Icon(EIDUIIcon::Gift,36,FLinearColor(FColor(16,24,32)))]
        +SHorizontalBox::Slot().FillWidth(1).VAlign(VAlign_Center)[Label(TEXT("CỬA HÀNG"),17,FLinearColor(FColor(16,24,32)))],GI,A.OpenShop,EIDUIButtonStyle::Primary)];
}
