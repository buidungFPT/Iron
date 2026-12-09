#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
class UIDShop;
struct FIDShopOffer;
class SIDShopScreen : public SCompoundWidget { public: SLATE_BEGIN_ARGS(SIDShopScreen){} SLATE_ARGUMENT(UIDShop*, Shop) SLATE_EVENT(FSimpleDelegate, OnClose) SLATE_END_ARGS() void Construct(const FArguments&); private: UIDShop* Shop=nullptr; FSimpleDelegate Close; FString Category; TSharedRef<SWidget> Build(); TSharedRef<SWidget> OfferCard(const struct FIDShopOffer&); };
TSharedRef<SWidget> IDMakeShopScreen(UIDShop* Shop, FSimpleDelegate OnClose);

// Shared by the runtime tabs/cards and regression tests.
namespace IDShopUI
{
    IRONDAWN_API TArray<FString> Categories(const TArray<FIDShopOffer>& Offers);
    IRONDAWN_API int32 Price(const FIDShopOffer& Offer);
}
