#include "Misc/AutomationTest.h"
#include "IDUIMail.h"
#include "IDUIRanking.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMailScreenTest,"IronDawn.UIWidgets.MailScreen",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDMailScreenTest::RunTest(const FString&){ TestTrue(TEXT("Mail factory builds with null"),TSharedPtr<SWidget>(IDMakeMailScreen(nullptr)).IsValid()); return true; }
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDRankingScreenTest,"IronDawn.UIWidgets.RankingScreen",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDRankingScreenTest::RunTest(const FString&){ TestTrue(TEXT("Ranking factory builds with null"),TSharedPtr<SWidget>(IDMakeRankingScreen(nullptr,nullptr)).IsValid()); return true; }
