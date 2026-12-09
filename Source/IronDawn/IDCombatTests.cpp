#include "IDRobot.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDDamageTest, "IronDawn.Combat.ShieldOverflow", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDDamageTest::RunTest(const FString& Parameters)
{
    float Health = 1000.f, Shield = 100.f;
    AIDRobot::ApplyShieldDamage(150.f, Health, Shield);
    TestEqual(TEXT("Shield absorbs its remaining capacity"), Shield, 0.f);
    TestEqual(TEXT("Overflow reaches armor"), Health, 950.f);
    AIDRobot::ApplyShieldDamage(-100.f, Health, Shield);
    TestEqual(TEXT("Negative damage cannot heal"), Health, 950.f);
    AIDRobot::ApplyShieldDamage(2000.f, Health, Shield);
    TestEqual(TEXT("Lethal damage clamps armor"), Health, 0.f);
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDLoadoutTest, "IronDawn.Combat.LoadoutRoles", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDLoadoutTest::RunTest(const FString& Parameters)
{
    const FIDRobotStats Assault = AIDRobot::GetStats(0), Scout = AIDRobot::GetStats(1), Heavy = AIDRobot::GetStats(2);
    TestTrue(TEXT("Scout outruns heavy"), Scout.Speed > Heavy.Speed);
    TestTrue(TEXT("Heavy has more armor"), Heavy.Health > Scout.Health);
    TestTrue(TEXT("Heavy reaches beyond scout"), Heavy.Range > Scout.Range);
    TestEqual(TEXT("Invalid archetype resolves to assault"), AIDRobot::GetStats(99).Health, Assault.Health);
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMagazineTest, "IronDawn.Combat.MagazineRules", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDMagazineTest::RunTest(const FString& Parameters)
{
    int32 Ammo = 1;
    TestFalse(TEXT("Reload blocks shooting"), AIDRobot::ConsumeRound(Ammo, 1.f));
    TestEqual(TEXT("Reload preserves ammo"), Ammo, 1);
    TestTrue(TEXT("Last round fires"), AIDRobot::ConsumeRound(Ammo, 0.f));
    TestEqual(TEXT("Magazine empties"), Ammo, 0);
    TestFalse(TEXT("Empty gun cannot fire"), AIDRobot::ConsumeRound(Ammo, 0.f));
    TestTrue(TEXT("Cannon has smaller magazine than laser"), AIDRobot::MagazineSize(0) < AIDRobot::MagazineSize(1));
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHardpointTest, "IronDawn.Combat.HardpointValidation", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDHardpointTest::RunTest(const FString& Parameters)
{
    TestTrue(TEXT("Assault medium pair"), AIDRobot::ValidateCombatLoadout(0, {30, 31}));
    TestFalse(TEXT("Reject wrong mount"), AIDRobot::ValidateCombatLoadout(0, {0, 31}));
    TestFalse(TEXT("Reject missing gun"), AIDRobot::ValidateCombatLoadout(0, {30}));
    TestTrue(TEXT("Titan beta beta alpha"), AIDRobot::ValidateCombatLoadout(3, {90, 91, 120}));
    TestFalse(TEXT("Reject invalid ID"), AIDRobot::ValidateCombatLoadout(3, {90, 91, 999}));
    return true;
}
#endif
