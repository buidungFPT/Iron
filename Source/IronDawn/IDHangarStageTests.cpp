#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDHangarStage.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHangarStageTest, "IronDawn.HangarStage.Build", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDHangarStageTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false); if (!TestNotNull(TEXT("World"), World)) return false;
    AActor* Owner = World->SpawnActor<AActor>(); TArray<FVector> Pads; Pads.Add(FVector(0,0,0)); Pads.Add(FVector(0,500,0)); Pads.Add(FVector(0,1000,0));
    IDHangarStage Stage; Stage.Build(Owner, Pads, 0); TestEqual(TEXT("Pads built"), Stage.GetPadCount(), 3); TestEqual(TEXT("Quality zero disables lights"), Stage.GetDynamicLightCount(), 0); TestEqual(TEXT("Quality zero disables dust"), Stage.GetDustCount(), 0);
    Stage.SetSelectedPad(2); TestEqual(TEXT("Selection changes"), Stage.GetSelectedPad(), 2); Stage.SetSelectedPad(99); TestEqual(TEXT("Invalid selection ignored"), Stage.GetSelectedPad(), 2);
    Stage.SetSeasonal(true); TestEqual(TEXT("Seasonal decoration enabled"), Stage.GetSeasonalCount(), 1); World->DestroyWorld(false); return true;
}
#endif
