#include "IDRewards.h"
#include "IDUIIcons.h"
#include "IDUICountdown.h"
#include "IDUIButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Widgets/SBoxPanel.h"
#include "Styling/CoreStyle.h"
#include "Engine/GameInstance.h"
FDateTime UIDRewards::Now() const { return TimeSource ? TimeSource() : FDateTime::UtcNow(); }
void UIDRewards::SetNowSource(TFunction<FDateTime()> In){TimeSource=MoveTemp(In); const int32 M=Now().GetYear()*12+Now().GetMonth(); if(!Month) Month=M; if(M!=Month){Points=0;Month=M;}}
void UIDRewards::AddMatchPoints(int32 P){SetNowSource(TimeSource); Points=FMath::Clamp(Points+FMath::Max(0,P),0,100000);}
int32 UIDRewards::GetPoints() const { const_cast<UIDRewards*>(this)->SetNowSource(TimeSource); return Points; }
FIDRewardResult UIDRewards::OpenCrate(int32 Seed){ FIDRewardResult R; if(GetPoints()<100)return R; Points-=100; FRandomStream S(Seed); R.bOpened=true; R.Amount=100+S.RandRange(0,400); R.Kind=S.FRand()<0.1f?TEXT("Core"):TEXT("CR"); return R; }
TArray<FIDOffer> UIDRewards::GetOffers() const { const_cast<UIDRewards*>(this)->SetNowSource(TimeSource); const int32 Cycle=Now().GetTicks()/(ETimespan::TicksPerHour*4); TArray<FIDOffer> O; FIDOffer A; A.Id=Cycle%3; A.Price=200+(Cycle%3)*100; A.Currency=A.Id==1?TEXT("Core"):TEXT("CR"); O.Add(A); return O; }
namespace
{
TSharedRef<SWidget> Rewards(UIDRewards* S)
{
    TSharedRef<FIDRewardResult> Result = MakeShared<FIDRewardResult>();
    TWeakObjectPtr<UIDRewards> WeakRewards(S);
    auto Points = [WeakRewards]() { return WeakRewards.IsValid() ? WeakRewards->GetPoints() : 0; };
    auto ResultText = [Result]()
    {
        if (!Result->bOpened) return FText::FromString(TEXT("Chưa có phần thưởng mới"));
        return FText::Format(FText::FromString(TEXT("Nhận {0} {1}")), FText::AsNumber(Result->Amount), FText::FromString(Result->Kind));
    };
    return SNew(SBorder).Padding(24)
        [SNew(SVerticalBox)
        + SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("HÒM TIẾP TẾ"))).ColorAndOpacity(FLinearColor(FColor(235,238,240)))]
        + SVerticalBox::Slot().AutoHeight().Padding(0,14)[SNew(SProgressBar).Percent_Lambda([Points]() { return FMath::Clamp(Points() / 100.f, 0.f, 1.f); })]
        + SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text_Lambda([Points]() { return FText::Format(FText::FromString(TEXT("Điểm: {0}/100")), FText::AsNumber(Points())); })]
        + SVerticalBox::Slot().AutoHeight().Padding(0,14)[SNew(SIDUIButton).Style(EIDUIButtonStyle::Primary).Label(FText::FromString(TEXT("MỞ HÒM"))).IsEnabled_Lambda([Points](){return Points()>=100;}).OnClicked(FSimpleDelegate::CreateLambda([WeakRewards, Result]() { if (WeakRewards.IsValid()) *Result = WeakRewards->OpenCrate(FMath::Rand()); }))]
        + SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text_Lambda(ResultText).ColorAndOpacity(FLinearColor(FColor(112,184,196)))]
        ];
}
}
TSharedRef<SWidget> IDMakeRewardsScreen(TSharedPtr<SWidget>){return Rewards(nullptr);} TSharedRef<SWidget> IDMakeRewardsScreen(UGameInstance* GI,TSharedPtr<SWidget>){return Rewards(GI?GI->GetSubsystem<UIDRewards>():nullptr);}
TSharedRef<SWidget> IDMakeOffersScreen(TSharedPtr<SWidget>){return IDMakeOffersScreen(nullptr,nullptr);} TSharedRef<SWidget> IDMakeOffersScreen(UGameInstance* GI,TSharedPtr<SWidget>){ TArray<FIDOffer> Offers; if(GI) if(auto* S=GI->GetSubsystem<UIDRewards>()) Offers=S->GetOffers(); const FDateTime OfferEnd((FDateTime::UtcNow().GetTicks()/(ETimespan::TicksPerHour*4)+1)*(ETimespan::TicksPerHour*4)); auto Row=SNew(SHorizontalBox); for(const FIDOffer& O:Offers) Row->AddSlot().AutoWidth().Padding(6)[SNew(SBorder).Padding(12)[SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(SIDUIIcon).Kind(EIDUIIcon::Gift).Color(FLinearColor(FColor(246,184,68)))]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::Format(FText::FromString(TEXT("Ưu đãi {0}")),FText::AsNumber(O.Id+1)))]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::Format(FText::FromString(TEXT("{0} {1}")),FText::AsNumber(O.Price),FText::FromString(O.Currency)))]+SVerticalBox::Slot().AutoHeight().Padding(0,6)[SNew(SIDCountdown).EndUtc(OfferEnd)]+SVerticalBox::Slot().AutoHeight().Padding(0,6)[SNew(SIDUIButton).Style(EIDUIButtonStyle::Primary).Label(FText::FromString(TEXT("MUA"))).IsEnabled(false)]]]; return SNew(SBorder).Padding(24)[SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("ƯU ĐÃI"))).ColorAndOpacity(FLinearColor(FColor(235,238,240)))]+SVerticalBox::Slot().AutoHeight().Padding(0,12)[Row]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("Mua ưu đãi chưa khả dụng. Lịch làm mới dự kiến: 4 giờ.")))]]; }
