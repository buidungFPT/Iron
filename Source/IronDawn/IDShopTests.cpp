#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Engine/GameInstance.h"
#include "IDShop.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDShopPurchaseTest, "IronDawn.Shop.PurchaseAndDuplicate", EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDShopPurchaseTest::RunTest(const FString&)
{
    FIDShopTestState S; S.Credits=1000;
    TestTrue(TEXT("first purchase succeeds"), IDShop::TryPurchase(S, TEXT("robot_0"), EIDCurrency::Credits, 500));
    TestFalse(TEXT("duplicate purchase rejected"), IDShop::TryPurchase(S, TEXT("robot_0"), EIDCurrency::Credits, 500));
    TestEqual(TEXT("balance reduced"), S.Credits, 500); return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDShopInsufficientTest, "IronDawn.Shop.InsufficientFunds", EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDShopInsufficientTest::RunTest(const FString&){ FIDShopTestState S; S.Credits=10; TestFalse(TEXT("insufficient rejected"),IDShop::TryPurchase(S,TEXT("robot_1"),EIDCurrency::Credits,100)); return true; }

#include "IDUIShop.h"
#include "Subsystems/SubsystemCollection.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDShopTabsTest, "IronDawn.Shop.CatalogTabs", EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDShopTabsTest::RunTest(const FString&)
{
    UIDShop* Shop=NewObject<UIDShop>(NewObject<UGameInstance>(GetTransientPackage()));
    Shop->SaveSlotName=TEXT("IronDawnShop_T7_CatalogOnly");
    FSubsystemCollection<UGameInstanceSubsystem> Collection;
    Shop->Initialize(Collection);
    const auto Tabs=IDShopUI::Categories(Shop->GetOffers());
    TestTrue(TEXT("robot catalog key is reachable"),Tabs.Contains(TEXT("Rô-bốt")));
    for(const FIDShopOffer& Offer:Shop->GetOffers())
        TestTrue(TEXT("every catalog category has a tab"),Tabs.Contains(Offer.Category));
    TestEqual(TEXT("categories are unique"),Tabs.Num(),3);
    TestTrue(TEXT("empty catalog has no invented tabs"),IDShopUI::Categories({}).IsEmpty());
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDShopDisplayPriceTest, "IronDawn.Shop.DiscountedDisplayPrice", EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDShopDisplayPriceTest::RunTest(const FString&)
{
    FIDShopOffer Offer; Offer.Price=1400; Offer.DiscountPercent=10;
    TestEqual(TEXT("display matches purchase cost"),IDShopUI::Price(Offer),1260);
    Offer.Price=81; Offer.DiscountPercent=15;
    TestEqual(TEXT("integer rounding matches purchase"),IDShopUI::Price(Offer),68);
    Offer.DiscountPercent=100;
    TestEqual(TEXT("discount capped at ninety"),IDShopUI::Price(Offer),8);
    Offer.DiscountPercent=-1;
    TestEqual(TEXT("negative discount ignored"),IDShopUI::Price(Offer),81);
    return true;
}
