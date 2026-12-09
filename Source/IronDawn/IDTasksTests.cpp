#include "IDTasks.h"
#include "Misc/AutomationTest.h"
#include "Engine/GameInstance.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDTasksDailyTest,"IronDawn.Tasks.DailyResetAndClaims",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDTasksDailyTest::RunTest(const FString&)
{
 UIDTasks* T=NewObject<UIDTasks>(NewObject<UGameInstance>(GetTransientPackage())); T->SaveSlotName=TEXT("IronDawnTasks_Test");
 FDateTime Day(2026,12,9,8); T->SetTimeSource([Day](){return Day;}); T->ResetForTests();
 TestEqual(TEXT("three tasks"),T->GetTasks().Num(),3); TestFalse(TEXT("not claimable"),T->GetTasks()[0].bClaimed);
 TestTrue(TEXT("progress once"),T->OnMatchAwarded(true,3)); TestEqual(TEXT("win progress"),T->GetTasks()[0].Progress,1);
 TestTrue(TEXT("claim"),T->ClaimTask(0)); TestFalse(TEXT("claim once"),T->ClaimTask(0));
 T->SetTimeSource([Day](){return Day+FTimespan::FromDays(1);}); T->ResetForTests(); TestFalse(TEXT("reset"),T->GetTasks()[0].bClaimed); return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDTasksCampaignTest,"IronDawn.Tasks.CampaignMilestones",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDTasksCampaignTest::RunTest(const FString&)
{ UIDTasks* T=NewObject<UIDTasks>(NewObject<UGameInstance>(GetTransientPackage())); T->SaveSlotName=TEXT("IronDawnCampaign_Test"); T->SetTimeSource([](){return FDateTime(2026,12,9);}); T->ResetForTests(); TestFalse(TEXT("milestone locked"),T->ClaimCampaignMilestone(0)); T->OnMatchAwarded(true,0); TestTrue(TEXT("milestone claim"),T->ClaimCampaignMilestone(0)); TestFalse(TEXT("once"),T->ClaimCampaignMilestone(0)); return true; }
