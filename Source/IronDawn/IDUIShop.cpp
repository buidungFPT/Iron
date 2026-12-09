#include "IDUIShop.h"
#include "IDShop.h"
#include "IDUIButton.h"
#include "IDUIIcons.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Styling/CoreStyle.h"

namespace
{
const FLinearColor Panel(FColor(26,38,48)), Ink(FColor(16,24,32)), Text(FColor(235,238,240)), Muted(FColor(168,181,189)), Orange(FColor(246,184,68)), Cyan(FColor(112,184,196));
const FSlateBrush* Brush(FLinearColor C)
{
    static TMap<FString,TUniquePtr<FSlateRoundedBoxBrush>> Cache;
    auto& P=Cache.FindOrAdd(C.ToString());
    if(!P) P=MakeUnique<FSlateRoundedBoxBrush>(C,6.f);
    return P.Get();
}
const TCHAR* CurrencyName(EIDCurrency Currency)
{
    return Currency==EIDCurrency::Credits?TEXT("CR"):Currency==EIDCurrency::Core?TEXT("Core"):TEXT("Token");
}
}
TArray<FString> IDShopUI::Categories(const TArray<FIDShopOffer>& Offers)
{
    TArray<FString> Result;
    // Use the catalog keys for both labels and filtering, so every offer is reachable.
    for(const FIDShopOffer& Offer:Offers) Result.AddUnique(Offer.Category);
    return Result;
}
int32 IDShopUI::Price(const FIDShopOffer& Offer)
{
    // Keep integer rounding and discount limits identical to UIDShop::Purchase.
    return Offer.Price*(100-FMath::Clamp(Offer.DiscountPercent,0,90))/100;
}
void SIDShopScreen::Construct(const FArguments& A)
{
    Shop=A._Shop; Close=A._OnClose; ChildSlot[Build()];
}
TSharedRef<SWidget> SIDShopScreen::Build()
{
    auto Root=SNew(SVerticalBox);
    auto Tabs=SNew(SHorizontalBox);
    if(Shop)
    {
        Root->AddSlot().AutoHeight().Padding(0,0,0,12)
        [SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("CỬA HÀNG  ·  %d CR  ·  %d Core"),Shop->GetBalance(EIDCurrency::Credits),Shop->GetBalance(EIDCurrency::Core)))).ColorAndOpacity(Text)];
        const TArray<FString> Categories=IDShopUI::Categories(Shop->GetOffers());
        if(!Categories.Contains(Category)) Category=Categories.IsEmpty()?FString():Categories[0];
        for(const FString& Name:Categories)
        {
            Tabs->AddSlot().AutoWidth().Padding(0,0,8,0)
            [SNew(SIDUIButton).Style(Name==Category?EIDUIButtonStyle::Primary:EIDUIButtonStyle::Quiet)
                .OnClicked(FSimpleDelegate::CreateLambda([this,Name](){Category=Name; ChildSlot[Build()];}))
                [SNew(STextBlock).Text(FText::FromString(Name)).ColorAndOpacity(Text)]];
        }
    }
    Root->AddSlot().AutoHeight().Padding(0,0,0,14)[Tabs];
    auto Scroll=SNew(SScrollBox);
    TSharedPtr<SHorizontalBox> Row;
    int32 Count=0;
    if(Shop) for(const FIDShopOffer& Offer:Shop->GetOffers())
    {
        if(Offer.Category!=Category) continue;
        if(Count%2==0)
        {
            Row=SNew(SHorizontalBox);
            Scroll->AddSlot().Padding(0,0,0,10)[Row.ToSharedRef()];
        }
        Row->AddSlot().FillWidth(1).Padding(0,0,8,0)[OfferCard(Offer)];
        ++Count;
    }
    if(Count%2) Row->AddSlot().FillWidth(1)[SNullWidget::NullWidget];
    Root->AddSlot().FillHeight(1)[Scroll];
    if(Shop) Root->AddSlot().AutoHeight().Padding(0,10,0,0)
        [SNew(STextBlock).Text(FText::FromString(Shop->GetLastMessage())).ColorAndOpacity(Cyan)];
    return SNew(SBorder).BorderImage(Brush(Ink)).Padding(16)[Root];
}
TSharedRef<SWidget> SIDShopScreen::OfferCard(const FIDShopOffer& O)
{
    const bool Owned=Shop&&Shop->IsOwned(O.Id);
    const int32 Cost=IDShopUI::Price(O);
    const int32 Balance=Shop?Shop->GetBalance(O.Currency):0;
    const bool Can=Shop&&!Owned&&Balance>=Cost;
    auto Body=SNew(SVerticalBox);
    Body->AddSlot().AutoHeight()[SNew(SIDUIIcon).Kind(EIDUIIcon::Cart).Color(Cyan)];
    Body->AddSlot().AutoHeight().Padding(0,8)
        [SNew(STextBlock).Text(FText::FromString(O.Name)).Font(FCoreStyle::Get().GetFontStyle("BoldFont")).ColorAndOpacity(Text)];
    Body->AddSlot().AutoHeight().Padding(0,0,0,10)
        [SNew(STextBlock).Text(FText::FromString(O.Category)).ColorAndOpacity(Muted)];
    Body->AddSlot().AutoHeight().HAlign(HAlign_Left)
        [SNew(SBorder).BorderImage(Brush(Ink)).Padding(FMargin(8,4))
            [SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("%d %s"),Cost,CurrencyName(O.Currency)))).ColorAndOpacity(Orange)]];
    if(!Owned&&Balance<Cost) Body->AddSlot().AutoHeight().Padding(0,8)
        [SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("Thiếu %d %s"),Cost-Balance,CurrencyName(O.Currency)))).ColorAndOpacity(Muted)];
    Body->AddSlot().AutoHeight().Padding(0,10,0,0)
        [SNew(SIDUIButton).IsEnabled(Can).Style(Can?EIDUIButtonStyle::Primary:EIDUIButtonStyle::Quiet)
            .OnClicked(FSimpleDelegate::CreateLambda([this,Id=O.Id]()
            {
                if(Shop) Shop->Purchase(Id);
                ChildSlot[Build()];
            }))
            [SNew(STextBlock).Text(FText::FromString(Owned?TEXT("ĐÃ CÓ"):TEXT("MUA"))).ColorAndOpacity(Owned?Cyan:Text)]];
    return SNew(SBorder).BorderImage(Brush(Panel)).Padding(14)[Body];
}
TSharedRef<SWidget> IDMakeShopScreen(UIDShop* Shop,FSimpleDelegate OnClose)
{
    return SNew(SIDShopScreen).Shop(Shop).OnClose(OnClose);
}
