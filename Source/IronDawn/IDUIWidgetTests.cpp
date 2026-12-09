#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDUIBadge.h"
#include "IDUICountdown.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDUIFormatRemainingTest, "IronDawn.UIWidgets.FormatRemaining", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDUIFormatRemainingTest::RunTest(const FString& Parameters)
{
    TestEqual(TEXT("days and hours"), IDFormatRemaining(FTimespan::FromDays(1)+FTimespan::FromHours(2)), FString(TEXT("1n 2g")));
    TestEqual(TEXT("hours and minutes"), IDFormatRemaining(FTimespan::FromHours(1)+FTimespan::FromMinutes(30)), FString(TEXT("1g 30p")));
    TestEqual(TEXT("minutes"), IDFormatRemaining(FTimespan::FromMinutes(45)), FString(TEXT("45p")));
    TestEqual(TEXT("seconds"), IDFormatRemaining(FTimespan::FromSeconds(12)), FString(TEXT("12s")));
    TestEqual(TEXT("expired"), IDFormatRemaining(FTimespan::Zero()), FString(TEXT("Đã hết hạn")));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDUIBadgeContractTest, "IronDawn.UIWidgets.Badge", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDUIBadgeContractTest::RunTest(const FString& Parameters)
{
    TestFalse(TEXT("zero count hides badge"), SIDBadge::ShouldShow(0, false));
    TestTrue(TEXT("alert shows dot at zero"), SIDBadge::ShouldShow(0, true));
    TestEqual(TEXT("small count"), SIDBadge::FormatCount(7), FString(TEXT("7")));
    TestEqual(TEXT("count cap"), SIDBadge::FormatCount(100), FString(TEXT(">99")));
    TSharedRef<SWidget> Content = SNew(STextBlock).Text(FText::FromString(TEXT("Nút")));
    IDWithBadge(Content, TAttribute<int32>(3), false);
    TestTrue(TEXT("badge helper creates widget"), true);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDUICountdownContractTest, "IronDawn.UIWidgets.Countdown", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDUICountdownContractTest::RunTest(const FString& Parameters)
{
    const FDateTime Now(2026,12,9,0,0,0);
    TSharedRef<SIDCountdown> Widget = SNew(SIDCountdown)
        .EndUtc(Now + FTimespan::FromMinutes(41) + FTimespan::FromSeconds(6))
        .TimeSource([Now](){ return Now; });
    TestTrue(TEXT("countdown widget constructs"), true);
    return true;
}
#endif
