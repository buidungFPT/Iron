#include "IDRewards.h"
#include "IDEvents.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Engine/GameInstance.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDRewardsCrateTest, "IronDawn.Rewards.CrateSeed", EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDRewardsCrateTest::RunTest(const FString&)
{
    UIDRewards* R = NewObject<UIDRewards>(NewObject<UGameInstance>(GetTransientPackage()));
    R->SetNowSource([](){ return FDateTime(2026, 12, 9); });
    R->AddMatchPoints(100);
    const FIDRewardResult A = R->OpenCrate(1234);
    TestTrue(TEXT("crate opens"), A.bOpened);
    TestTrue(TEXT("reward is valid"), A.Amount > 0);
    TestEqual(TEXT("points consumed"), R->GetPoints(), 0);
    const FIDRewardResult B = R->OpenCrate(1234);
    TestFalse(TEXT("empty crate rejected"), B.bOpened);
    R->AddMatchPoints(100); R->SetNowSource([](){ return FDateTime(2027, 1, 1); });
    TestEqual(TEXT("new month resets points"), R->GetPoints(), 0);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDEventsScheduleTest, "IronDawn.Rewards.EventsSchedule", EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDEventsScheduleTest::RunTest(const FString&)
{
    UIDEvents* E = NewObject<UIDEvents>(NewObject<UGameInstance>(GetTransientPackage()));
    E->SetNowSource([](){ return FDateTime(2026,12,9,12); });
    TestTrue(TEXT("active event"), E->GetActiveEvent().IsSet());
    E->SetNowSource([](){ return FDateTime(2027,2,1); });
    TestFalse(TEXT("expired event"), E->GetActiveEvent().IsSet());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDOffersRefreshTest, "IronDawn.Rewards.OffersRefresh", EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDOffersRefreshTest::RunTest(const FString&)
{
    UIDRewards* R = NewObject<UIDRewards>(NewObject<UGameInstance>(GetTransientPackage()));
    R->SetNowSource([](){ return FDateTime(2026,12,9,0); });
    const auto First = R->GetOffers();
    R->SetNowSource([](){ return FDateTime(2026,12,9,3); });
    TestEqual(TEXT("same cycle stable"), R->GetOffers()[0].Id, First[0].Id);
    R->SetNowSource([](){ return FDateTime(2026,12,9,4); });
    TestNotEqual(TEXT("cycle refreshes"), R->GetOffers()[0].Id, First[0].Id);
    return true;
}
#endif
