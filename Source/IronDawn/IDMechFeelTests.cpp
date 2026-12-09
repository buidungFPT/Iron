#include "Misc/AutomationTest.h"
#include "IDRobot.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnMechFeelTurnRate, "IronDawn.MechFeel.TurnRate", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnMechFeelTurnRate::RunTest(const FString&)
{
    TestEqual(TEXT("shortest turn clamps to rate"), AIDRobot::StepYawTowards(170.f, -170.f, 90.f, 1.f),  -170.f);
    TestEqual(TEXT("large turn is limited"), AIDRobot::StepYawTowards(0.f, 180.f, 45.f, .5f), 22.5f);
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnMechFeelTurretLimit, "IronDawn.MechFeel.TurretLimit", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnMechFeelTurretLimit::RunTest(const FString&)
{
    TestEqual(TEXT("turret offset clamps"), AIDRobot::ClampTurretYaw(0.f, 100.f, 35.f), 35.f);
    TestEqual(TEXT("turret offset wraps"), AIDRobot::ClampTurretYaw(170.f, -170.f, 35.f), -170.f);
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnMechFeelHeavyInertia, "IronDawn.MechFeel.HeavyInertia", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnMechFeelHeavyInertia::RunTest(const FString&)
{
    const FIDRobotStats Light = AIDRobot::GetStats(1), Heavy = AIDRobot::GetStats(2);
    TestTrue(TEXT("heavy accelerates slower"), Heavy.Acceleration < Light.Acceleration);
    TestTrue(TEXT("heavy brakes longer"), Heavy.BrakingDeceleration < Light.BrakingDeceleration);
    return true;
}
