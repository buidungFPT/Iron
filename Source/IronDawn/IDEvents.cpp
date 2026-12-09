#include "IDEvents.h"
#include "Engine/GameInstance.h"
#include "IDUIIcons.h"
#include "IDUICountdown.h"
#include "IDUIButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Styling/CoreStyle.h"
FDateTime UIDEvents::Now() const{return TimeSource?TimeSource():FDateTime::UtcNow();}
void UIDEvents::SetNowSource(TFunction<FDateTime()> In){TimeSource=MoveTemp(In);}
TArray<FIDEvent> UIDEvents::GetEvents() const { TArray<FIDEvent> E; FIDEvent A; A.Id=TEXT("iron-surge"); A.Title=TEXT("Xung lực sắt"); A.StartUtc=FDateTime(2026,12,1); A.EndUtc=FDateTime(2027,1,1); E.Add(A); return E; }
TOptional<FIDEvent> UIDEvents::GetActiveEvent() const { for(const FIDEvent& E:GetEvents()) if(Now()>=E.StartUtc&&Now()<E.EndUtc)return E; return {}; }
namespace { TSharedRef<SWidget> Card(const FIDEvent& E,bool Active){ return SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).Padding(2).BorderBackgroundColor(Active?FLinearColor(FColor(246,156,41)):FLinearColor(FColor(26,38,48)))[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(FColor(26,38,48))).Padding(12)[SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(SIDUIIcon).Kind(EIDUIIcon::Flag).Color(FLinearColor(FColor(246,184,68)))]+SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(STextBlock).Text(FText::FromString(E.Title)).ColorAndOpacity(FLinearColor(FColor(235,238,240)))]+SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(SIDCountdown).EndUtc(E.EndUtc)]]]; } }
TSharedRef<SWidget> IDMakeEventBanner(TSharedRef<SWidget> Content, TAttribute<FDateTime> EndUtc)
{
    return SNew(SBox).WidthOverride(180).HeightOverride(90)
        [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(FColor(26,38,48))).Padding(6)
        [SNew(SVerticalBox)
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(SBox).WidthOverride(24).HeightOverride(24)[SNew(SIDUIIcon).Kind(EIDUIIcon::Flag).Color(FLinearColor(FColor(246,184,68)))]]
        +SVerticalBox::Slot().FillHeight(1).HAlign(HAlign_Center).VAlign(VAlign_Center)[Content]
        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(SIDCountdown).EndUtc(EndUtc)]]];
}
TSharedRef<SWidget> IDMakeEventScreen(TSharedPtr<SWidget>){ return IDMakeEventScreen(nullptr,nullptr); }
TSharedRef<SWidget> IDMakeEventScreen(UGameInstance* GI,TSharedPtr<SWidget>){ TArray<FIDEvent> Events; if(GI) if(auto* S=GI->GetSubsystem<UIDEvents>()) Events=S->GetEvents(); if(Events.Num()==0){ FIDEvent E; E.Title=TEXT("Sự kiện"); E.EndUtc=FDateTime::UtcNow(); Events.Add(E); } auto Row=SNew(SHorizontalBox); TOptional<FIDEvent> Active; if(GI) if(auto* S=GI->GetSubsystem<UIDEvents>()) Active=S->GetActiveEvent(); for(const FIDEvent& E:Events) Row->AddSlot().AutoWidth().Padding(6)[Card(E,Active.IsSet()&&Active->Id==E.Id)]; return SNew(SBorder).Padding(24)[SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("SỰ KIỆN"))).ColorAndOpacity(FLinearColor(FColor(235,238,240)))]+SVerticalBox::Slot().AutoHeight().Padding(0,12)[Row]]; }
