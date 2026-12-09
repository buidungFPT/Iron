#include "IDProgression.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Guid.h"
#include "Engine/GameInstance.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDProgressionRulesTest, "IronDawn.Progression.Rules", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDProgressionRulesTest::RunTest(const FString& Parameters)
{
    UGameInstance* Instance = NewObject<UGameInstance>();
    UIDProgression* Progress = NewObject<UIDProgression>(Instance);
    Progress->SaveSlotName = TEXT("IronDawnTest_") + FGuid::NewGuid().ToString();
    Progress->LoadProgress();
    TestEqual(TEXT("Starting credits"), Progress->GetCredits(), 2500);
    TestEqual(TEXT("Starting level"), Progress->GetLevel(), 1);
    TestFalse(TEXT("Negative slot rejected"), Progress->UpgradeRobot(-1));
    TestFalse(TEXT("Sixth slot rejected"), Progress->SelectSlot(5));
    TestEqual(TEXT("Invalid level sentinel"), Progress->GetRobotLevel(5), 0);
    TestEqual(TEXT("Invalid archetype sentinel"), Progress->GetEquippedRobot(-1), INDEX_NONE);
    TestFalse(TEXT("Titan is not a hangar archetype"), Progress->EquipRobot(0, 3));
    TestTrue(TEXT("Fifth slot available"), Progress->EquipRobot(4, 2));
    TestTrue(TEXT("Select fifth slot"), Progress->SelectSlot(4));
    TestTrue(TEXT("Upgrade affordable"), Progress->UpgradeRobot(4));
    TestEqual(TEXT("Upgrade level"), Progress->GetRobotLevel(4), 2);
    TestEqual(TEXT("Upgrade deducts 250"), Progress->GetCredits(), 2250);
    TestTrue(TEXT("Equip scout"), Progress->EquipRobot(4, 1));
    TestEqual(TEXT("Upgrade retained by slot"), Progress->GetRobotLevel(4), 2);
    while (Progress->UpgradeRobot(4)) {}
    const int32 Before = Progress->GetCredits();
    TestFalse(TEXT("Unaffordable purchase fails"), Progress->UpgradeRobot(4));
    TestEqual(TEXT("Rejected purchase preserves credits"), Progress->GetCredits(), Before);
    Progress->AwardMatch(false, -50);
    TestEqual(TEXT("Negative kills give base reward only"), Progress->GetCredits(), Before + 250);
    Progress->AwardMatch(true, MAX_int32);
    TestTrue(TEXT("Untrusted kill count bounded"), Progress->GetCredits() < 20000);
    for (int32 Match = 0; Match < 20; ++Match) Progress->AwardMatch(true, 100);
    while (Progress->UpgradeRobot(4)) {}
    TestEqual(TEXT("Upgrade capped"), Progress->GetRobotLevel(4), 12);
    UGameplayStatics::DeleteGameInSlot(Progress->SaveSlotName, 0);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDProgressionPersistenceTest, "IronDawn.Progression.Persistence", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDProgressionPersistenceTest::RunTest(const FString& Parameters)
{
    UGameInstance* Instance = NewObject<UGameInstance>();
    UIDProgression* First = NewObject<UIDProgression>(Instance);
    First->SaveSlotName = TEXT("IronDawnTest_") + FGuid::NewGuid().ToString();
    First->LoadProgress();
    TestFalse(TEXT("Blank pilot name rejected"), First->SetPilotName(TEXT("   ")));
    TestFalse(TEXT("Long pilot name rejected"), First->SetPilotName(FString::ChrN(25, TEXT('A'))));
    TestFalse(TEXT("Multiline pilot name rejected"), First->SetPilotName(TEXT("Pilot\nName")));
    TestTrue(TEXT("Unicode pilot name accepted"), First->SetPilotName(TEXT("  Phi công Việt  ")));
    TestEqual(TEXT("Pilot name trimmed"), First->GetPilotName(), FString(TEXT("Phi công Việt")));
    TestFalse(TEXT("Invalid rename rejected"), First->SetPilotName(TEXT("")));
    TestEqual(TEXT("Invalid rename preserves profile"), First->GetPilotName(), FString(TEXT("Phi công Việt")));
    First->EquipRobot(3, 2);
    First->SelectSlot(3);
    First->UpgradeRobot(3);
    First->AwardMatch(true, 4);
    First->Save();
    UIDProgression* Second = NewObject<UIDProgression>(Instance);
    Second->SaveSlotName = First->SaveSlotName;
    Second->LoadProgress();
    TestEqual(TEXT("Pilot name persists"), Second->GetPilotName(), FString(TEXT("Phi công Việt")));
    TestEqual(TEXT("Credits persist"), Second->GetCredits(), First->GetCredits());
    TestEqual(TEXT("Selected slot persists"), Second->GetSelectedSlot(), 3);
    TestEqual(TEXT("Equipment persists"), Second->GetEquippedRobot(3), 2);
    TestEqual(TEXT("Upgrade persists"), Second->GetRobotLevel(3), 2);
    First->Data->Credits = -100;
    First->Data->Experience = MAX_int32;
    First->Data->SelectedSlot = 100;
    First->Data->RobotLevels = { -10, 999 };
    First->Data->Archetypes = { -1, 999 };
    First->Save();
    Second->LoadProgress();
    TestEqual(TEXT("Negative saved balance sanitized"), Second->GetCredits(), 0);
    TestEqual(TEXT("Experience capped"), Second->GetLevel(), 100);
    TestEqual(TEXT("Selected slot sanitized"), Second->GetSelectedSlot(), 4);
    TestEqual(TEXT("Saved robot level lower bound"), Second->GetRobotLevel(0), 1);
    TestEqual(TEXT("Saved robot level upper bound"), Second->GetRobotLevel(1), 12);
    TestEqual(TEXT("Missing fifth slot restored"), Second->GetRobotLevel(4), 1);
    TestEqual(TEXT("Saved archetype upper bound"), Second->GetEquippedRobot(1), 2);
    First->Data->Credits = 1000000000;
    First->AwardMatch(true, MAX_int32);
    TestEqual(TEXT("Credits saturate without overflow"), First->GetCredits(), 1000000000);
    UGameplayStatics::DeleteGameInSlot(First->SaveSlotName, 0);
    return true;
}
#endif
