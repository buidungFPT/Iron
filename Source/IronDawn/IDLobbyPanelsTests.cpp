#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "IDLobbyPanels.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDLobbyPanelsBuildTest,"IronDawn.LobbyPanels.BuildNull",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDLobbyPanelsBuildTest::RunTest(const FString&){ FIDLobbyActions A; TestTrue(TEXT("top"),TSharedPtr<SWidget>(IDMakeLobbyTopBar(nullptr,A)).IsValid()); TestTrue(TEXT("left"),TSharedPtr<SWidget>(IDMakeLobbyLeftColumn(nullptr,A)).IsValid()); TestTrue(TEXT("right"),TSharedPtr<SWidget>(IDMakeLobbyRightColumn(nullptr,A)).IsValid()); TestTrue(TEXT("shop"),TSharedPtr<SWidget>(IDMakeLobbyShopButton(nullptr,A)).IsValid()); return true; }
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDLobbyPanelsLogicTest,"IronDawn.LobbyPanels.TokenLock",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDLobbyPanelsLogicTest::RunTest(const FString&){ TestTrue(TEXT("locked"),IDLobbyTokenLocked(1)); TestFalse(TEXT("unlocked"),IDLobbyTokenLocked(10)); return true; }

#include "IDUIButton.h"
#include "IDUIIcons.h"
#include "Widgets/Text/STextBlock.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDLobbyContentTest,"IronDawn.LobbyPanels.ButtonContent",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDLobbyContentTest::RunTest(const FString&)
{
    bool bClicked=false;
    auto Button=SNew(SIDUIButton).OnClicked(FSimpleDelegate::CreateLambda([&bClicked](){bClicked=true;}))[SNew(STextBlock).Text(FText::FromString(TEXT("Nội dung")))];
    Button->TriggerClickForTest();
    TestTrue(TEXT("Content button dispatches click"),bClicked);
    TestTrue(TEXT("Click requests audio"),Button->DidRequestClickSoundForTest());
    TestTrue(TEXT("Level 9 locked"),IDLobbyTokenLocked(9));
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDLobbyIconsTest,"IronDawn.LobbyPanels.IconSizes",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDLobbyIconsTest::RunTest(const FString&)
{
    for(EIDUIIcon Kind : {EIDUIIcon::Star,EIDUIIcon::Gear,EIDUIIcon::Crate,EIDUIIcon::Chevrons,EIDUIIcon::Check,EIDUIIcon::Trophy,EIDUIIcon::Envelope,EIDUIIcon::Cart,EIDUIIcon::Gift,EIDUIIcon::Lock,EIDUIIcon::Flag,EIDUIIcon::Plus,EIDUIIcon::User,EIDUIIcon::Wrench,EIDUIIcon::Ammo})
    {
        const auto Icon=SNew(SIDUIIcon).Kind(Kind);
        const FVector2D Size=Icon->ComputeDesiredSize(1.f);
        TestTrue(TEXT("Icon has positive dimensions"),Size.X>0 && Size.Y>0);
    }
    return true;
}
#include "IDEvents.h"
#include "IDRewards.h"
#include "IDUIProfile.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDLobbyFactoriesNullTest,"IronDawn.LobbyPanels.EventRewardsNull",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDLobbyFactoriesNullTest::RunTest(const FString&){ TestTrue(TEXT("event"),TSharedPtr<SWidget>(IDMakeEventScreen(nullptr)).IsValid()); TestTrue(TEXT("rewards"),TSharedPtr<SWidget>(IDMakeRewardsScreen(nullptr)).IsValid()); TestTrue(TEXT("offers"),TSharedPtr<SWidget>(IDMakeOffersScreen(nullptr)).IsValid()); TestTrue(TEXT("event GI null"),TSharedPtr<SWidget>(IDMakeEventScreen(nullptr,nullptr)).IsValid()); TestTrue(TEXT("rewards GI null"),TSharedPtr<SWidget>(IDMakeRewardsScreen(nullptr,nullptr)).IsValid()); TestTrue(TEXT("offers GI null"),TSharedPtr<SWidget>(IDMakeOffersScreen(nullptr,nullptr)).IsValid()); TestTrue(TEXT("banner"),TSharedPtr<SWidget>(IDMakeEventBanner(SNew(STextBlock),FDateTime::UtcNow())).IsValid()); return true; }
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDLobbyXPAttributeTest,"IronDawn.LobbyPanels.XPAttribute",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDLobbyXPAttributeTest::RunTest(const FString&)
{
    float Percent = .25f; int32 Level = 2;
    const auto Ring = SNew(SIDXPProgressRing).Percent_Lambda([&Percent]() { return Percent; }).Level_Lambda([&Level]() { return Level; });
    TestEqual(TEXT("Initial percent"), Ring->GetProgressPercent(), .25f);
    TestEqual(TEXT("Initial level"), Ring->GetProgressLevel(), 2);
    Percent = .75f; Level = 4;
    TestEqual(TEXT("Updated percent"), Ring->GetProgressPercent(), .75f);
    TestEqual(TEXT("Updated level"), Ring->GetProgressLevel(), 4);
    const auto ConstantRing = SNew(SIDXPProgressRing).Percent(.5f).Level(3);
    TestEqual(TEXT("Constant compatibility"), ConstantRing->GetProgressLevel(), 3);
    return true;
}
