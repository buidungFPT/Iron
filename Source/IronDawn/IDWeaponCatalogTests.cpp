#include "IDWeaponCatalog.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDArsenalCatalogTest, "IronDawn.Arsenal.CatalogIntegrity", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDArsenalCatalogTest::RunTest(const FString& Parameters)
{
    const TArray<FIDWeaponDefinition>& Catalog = IDWeaponCatalog::All();
    TestEqual(TEXT("Thirty families across five mounts and two variants"), Catalog.Num(), 300);
    TSet<FString> Names, Meshes;
    TSet<uint8> Effects, Deliveries;
    for (int32 Id = 0; Id < Catalog.Num(); ++Id)
    {
        const FIDWeaponDefinition& D = Catalog[Id];
        TestEqual(TEXT("Contiguous stable ID"), D.Id, Id);
        TestEqual(TEXT("Family encoding"), D.Family, Id % 30);
        TestEqual(TEXT("Mount encoding"), static_cast<int32>(D.Mount), (Id % 150) / 30);
        TestEqual(TEXT("Variant encoding"), D.bOverdrive, Id >= 150);
        TestTrue(TEXT("Finite positive damage"), FMath::IsFinite(D.Damage) && D.Damage > 0.f);
        TestTrue(TEXT("Finite positive range"), FMath::IsFinite(D.Range) && D.Range > 0.f);
        TestTrue(TEXT("Positive timings and capacity"), D.Interval > 0.f && D.Reload > 0.f && D.Magazine > 0 && D.Pellets > 0);
        TestTrue(TEXT("Valid geometry and effects"), D.SpreadDegrees >= 0.f && D.SplashRadius >= 0.f && D.EffectDuration >= 0.f);
        const bool bNeedsProjectile = D.Delivery == EIDWeaponDelivery::Projectile || D.Delivery == EIDWeaponDelivery::Guided || D.Delivery == EIDWeaponDelivery::Artillery;
        TestTrue(TEXT("Moving ordnance has speed"), !bNeedsProjectile || D.ProjectileSpeed > 0.f);
        TestTrue(TEXT("Chain arcs never multiply splash hits"), D.Delivery != EIDWeaponDelivery::Chain || D.SplashRadius == 0.f);
        TestTrue(TEXT("Status weapons have duration"), D.Effect == EIDWeaponEffect::None || D.EffectDuration > 0.f);
        TestEqual(TEXT("Canonical asset reference"), D.MeshPath, FString::Printf(TEXT("/Game/Weapons/Original/SM_W%03d.SM_W%03d"), Id, Id));
        const bool bTitanMount = (Id % 150) >= 90;
        TestEqual(TEXT("Normal mounting validation"), IDWeaponCatalog::CanEquip(Id, false), !bTitanMount);
        TestEqual(TEXT("Titan mounting validation"), IDWeaponCatalog::CanEquip(Id, true), bTitanMount);
        Names.Add(D.Name);
        Meshes.Add(D.MeshPath);
        Effects.Add(static_cast<uint8>(D.Effect));
        Deliveries.Add(static_cast<uint8>(D.Delivery));
        if (Id < 150)
        {
            const FIDWeaponDefinition& Overdrive = Catalog[Id + 150];
            TestTrue(TEXT("Overdrive increases burst at reload and range cost"), Overdrive.Damage > D.Damage && Overdrive.Interval < D.Interval && Overdrive.Reload > D.Reload && Overdrive.Range < D.Range);
        }
    }
    TestEqual(TEXT("Unique names"), Names.Num(), 300);
    TestEqual(TEXT("Unique mesh references"), Meshes.Num(), 300);
    TestEqual(TEXT("Every effect is represented"), Effects.Num(), 11);
    TestEqual(TEXT("Every delivery is represented"), Deliveries.Num(), 6);
    TestFalse(TEXT("Negative ID rejected"), IDWeaponCatalog::IsValid(-1));
    TestFalse(TEXT("Upper bound rejected"), IDWeaponCatalog::IsValid(300));
    TestFalse(TEXT("Invalid mount rejected"), IDWeaponCatalog::CanEquip(MAX_int32, true));
    TestEqual(TEXT("Invalid lookup falls back safely"), IDWeaponCatalog::Get(MIN_int32).Id, 30);
    TestEqual(TEXT("Upper invalid lookup falls back safely"), IDWeaponCatalog::Get(MAX_int32).Id, 30);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDArsenalCycleTest, "IronDawn.Arsenal.CompatibleCycles", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDArsenalCycleTest::RunTest(const FString& Parameters)
{
    for (bool bTitan : {false, true})
    {
        const int32 Start = IDWeaponCatalog::Default(bTitan);
        const int32 Count = bTitan ? 120 : 180;
        TSet<int32> Visited;
        int32 Id = Start;
        for (int32 Step = 0; Step < Count; ++Step)
        {
            TestTrue(TEXT("Every cycled weapon fits platform"), IDWeaponCatalog::CanEquip(Id, bTitan));
            TestFalse(TEXT("No duplicate before wrap"), Visited.Contains(Id));
            Visited.Add(Id);
            Id = IDWeaponCatalog::Next(Id, bTitan);
        }
        TestEqual(TEXT("Cycle returns to start"), Id, Start);
        TestEqual(TEXT("Cycle covers compatible catalog"), Visited.Num(), Count);
        TestEqual(TEXT("Invalid cycle recovers to default"), IDWeaponCatalog::Next(MAX_int32, bTitan), Start);
        TestEqual(TEXT("Incompatible cycle recovers to default"), IDWeaponCatalog::Next(IDWeaponCatalog::Default(!bTitan), bTitan), Start);
    }
    return true;
}
#endif
