#include "IDProgression.h"
#include "IDInventoryCatalog.h"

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
    TestEqual(TEXT("Starting core"), Progress->GetBalance(EIDCurrency::Core), 0);
    TestFalse(TEXT("Token starts locked"), Progress->IsTokenUnlocked());
    TestFalse(TEXT("Cannot spend beyond balance"), Progress->Spend(EIDCurrency::Credits, 2501));
    Progress->Grant(EIDCurrency::Core, 7);
    TestTrue(TEXT("Spend core"), Progress->Spend(EIDCurrency::Core, 3));
    TestEqual(TEXT("Core balance"), Progress->GetBalance(EIDCurrency::Core), 4);
    TestEqual(TEXT("Starting level"), Progress->GetLevel(), 1);
    TestFalse(TEXT("Negative slot rejected"), Progress->UpgradeRobot(-1));
    TestFalse(TEXT("Sixth slot rejected"), Progress->SelectSlot(5));
    TestEqual(TEXT("Invalid level sentinel"), Progress->GetRobotLevel(5), 0);
    TestEqual(TEXT("Invalid archetype sentinel"), Progress->GetEquippedRobot(-1), INDEX_NONE);
    TestTrue(TEXT("Starter robot owned"), Progress->OwnsRobot(0));
    TestFalse(TEXT("Unknown robot not owned"), Progress->OwnsRobot(99));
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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDProgressionWalletTest, "IronDawn.Wallet.Behavior", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDProgressionWalletTest::RunTest(const FString& Parameters)
{
    auto* P = NewObject<UIDProgression>(NewObject<UGameInstance>());
    P->SaveSlotName = TEXT("IronDawnTest_") + FGuid::NewGuid().ToString(); P->LoadProgress();
    int32 Changes = 0; P->OnWalletChanged.AddLambda([&Changes]() { ++Changes; });
    P->Grant(EIDCurrency::Credits, -50); TestEqual(TEXT("Negative grant ignored"), P->GetCredits(), 2500);
    TestFalse(TEXT("Negative spend rejected"), P->Spend(EIDCurrency::Credits, -1));
    P->Data->Experience = 9000; TestTrue(TEXT("Token unlocks at level ten"), P->IsTokenUnlocked());
    P->Grant(EIDCurrency::Token, 4); TestTrue(TEXT("Token spend"), P->Spend(EIDCurrency::Token, 4));
    TestEqual(TEXT("Wallet broadcasts changes"), Changes, 2);
    UGameplayStatics::DeleteGameInSlot(P->SaveSlotName, 0); return true;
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
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDProgressionInventoryTest, "IronDawn.Progression.Inventory", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDProgressionInventoryTest::RunTest(const FString& Parameters)
{
    auto* P = NewObject<UIDProgression>(NewObject<UGameInstance>());
    P->SaveSlotName = TEXT("IronDawnTest_") + FGuid::NewGuid().ToString();
    auto* Legacy = NewObject<UIDProgressionSave>();
    Legacy->PilotName = TEXT("Legacy"); Legacy->Credits = 50000;
    Legacy->RobotLevels = {3, 2, 1, 1, 1}; Legacy->Archetypes = {0, 1, 2, 0, 1};
    UGameplayStatics::SaveGameToSlot(Legacy, P->SaveSlotName, 0);
    P->LoadProgress();
    TestEqual(TEXT("Support catalog entries"), IDInventoryCatalog::Supports().Num(), 8);
    TestEqual(TEXT("Migrated version"), P->Data->SaveVersion, 2);
    TestEqual(TEXT("Legacy level preserved"), P->GetRobotLevel(0), 3);
    TestEqual(TEXT("Legacy credits preserved"), P->GetCredits(), 50000);
    FIDLoadoutSnapshot Before, After;
    TestTrue(TEXT("Migrated build valid"), P->GetCombatBuild(0, Before));
    FIDLoadoutRecord L, Other;
    P->GetLoadout(0, L); P->GetLoadout(1, Other);
    TestFalse(TEXT("Mount mismatch"), P->EquipWeapon(0, 0, Other.Weapons[0]));
    TestFalse(TEXT("Duplicate hardpoint"), P->EquipWeapon(0, 1, L.Weapons[0]));
    P->GetLoadout(3, Other);
    TestFalse(TEXT("Another robot owns instance"), P->EquipWeapon(0, 0, Other.Weapons[0]));
    TestFalse(TEXT("Unknown instance"), P->UpgradeWeapon(FGuid::NewGuid()));
    TestTrue(TEXT("Weapon upgrade"), P->UpgradeWeapon(L.Weapons[0]));
    TestTrue(TEXT("Robot upgrade"), P->UpgradeRobot(0));
    TestTrue(TEXT("Pilot skill"), P->TrainPilotSkill(L.Pilot, 1));
    TestTrue(TEXT("Drone upgrade"), P->UpgradeSupport(L.Drone));
    TestFalse(TEXT("Branch locked"), P->UpgradeSpecialization(0, 1));
    for (int32 I = 0; I < 4; ++I) TestTrue(TEXT("Basic unlock"), P->UpgradeSpecialization(0, 0));
    TestTrue(TEXT("Attack cell"), P->UpgradeSpecialization(0, 1));
    TestTrue(TEXT("Attack selection"), P->SelectSpecialization(0, 1));
    TestTrue(TEXT("Updated build"), P->GetCombatBuild(0, After));
    TestTrue(TEXT("Weapon stat increases"), After.WeaponDamageScales[0] > Before.WeaponDamageScales[0]);
    TestTrue(TEXT("Health stat increases"), After.HealthScale > Before.HealthScale);
    TestTrue(TEXT("Pilot and module damage"), After.DamageScale > Before.DamageScale);
    TestTrue(TEXT("Drone repair increases"), After.DroneRepairPerSecond > Before.DroneRepairPerSecond);
    TestEqual(TEXT("Repair active unlocked"), After.ActiveModule, 0);
    TestTrue(TEXT("First reward"), P->AwardMatchOnce(TEXT("match-1"), true, 3));
    const int32 Balance = P->GetCredits();
    TestFalse(TEXT("Duplicate reward"), P->AwardMatchOnce(TEXT("match-1"), true, 3));
    TestEqual(TEXT("Duplicate preserves balance"), P->GetCredits(), Balance);
    TestTrue(TEXT("Second reward"), P->AwardMatchOnce(TEXT("match-2"), false, 0));
    TestTrue(TEXT("Third reward"), P->AwardMatchOnce(TEXT("match-3"), false, 0));
    TestTrue(TEXT("Local task claim"), P->ClaimLocalTask());
    TestFalse(TEXT("Local task duplicate"), P->ClaimLocalTask());
    for (int32 I = 0; I < 10; ++I) TestTrue(TEXT("Workshop production"), P->ProduceComponents(31));
    TestTrue(TEXT("Craft"), P->CraftWeapon(31));
    TestFalse(TEXT("Cannot craft twice"), P->CraftWeapon(31));
    const float SelectedDamage = After.DamageScale;
    TestTrue(TEXT("Deselect attack"), P->SelectSpecialization(0, 0));
    TestTrue(TEXT("Deselected build valid"), P->GetCombatBuild(0, After));
    TestTrue(TEXT("Passive bonus disabled"), After.DamageScale < SelectedDamage);
    TestTrue(TEXT("Permanent bonus retained"), After.DamageScale > Before.DamageScale);
    P->Data->Loadouts[0].Weapons[1] = L.Weapons[0];
    TestFalse(TEXT("Corrupt duplicate rejected by snapshot"), P->GetCombatBuild(0, After));
    P->Data->Loadouts[0].Weapons[1] = L.Weapons[1];
    const FGuid Stable = L.RobotId;
    P->Save(); P->LoadProgress(); P->GetLoadout(0, L);
    TestTrue(TEXT("Stable robot survives reload"), L.RobotId == Stable);
    TestFalse(TEXT("Reward ledger persists"), P->AwardMatchOnce(TEXT("match-1"), true, 3));
    TestTrue(TEXT("Build survives reload"), P->GetCombatBuild(0, After));
    TestEqual(TEXT("Weapon level persisted"), After.WeaponLevels[0], 2);
    P->Data->Credits = 0;
    TestFalse(TEXT("Insufficient robot funds"), P->UpgradeRobot(0));
    TestFalse(TEXT("Insufficient weapon funds"), P->UpgradeWeapon(L.Weapons[0]));
    TestFalse(TEXT("Insufficient support funds"), P->UpgradeSupport(L.Pilot));
    TestFalse(TEXT("Insufficient workshop funds"), P->ProduceComponents(31));
    TestFalse(TEXT("Invalid catalog"), P->ProduceComponents(9999));
    TestFalse(TEXT("Titan weapon disallowed"), P->ProduceComponents(90));
    UGameplayStatics::DeleteGameInSlot(P->SaveSlotName, 0);
    return true;
}
#endif
