#include "Misc/AutomationTest.h"
#include "IDHUD.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHitDamageMergeTest,"IronDawn.HitFeedback.DamageMerge",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHitDamageMergeTest::RunTest(const FString&){ FIDDamageAggregate A; IDHitFeedback::AddDamage(A,10.f,1.0); IDHitFeedback::AddDamage(A,7.f,1.2); TestEqual(TEXT("merged damage"),A.Total,17.f); IDHitFeedback::AddDamage(A,3.f,1.31); TestEqual(TEXT("new window"),A.Total,3.f); return true; }
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHitDirectionTest,"IronDawn.HitFeedback.IncomingDirection",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHitDirectionTest::RunTest(const FString&){ TestEqual(TEXT("right angle"),FMath::RoundToInt(IDHitFeedback::IncomingAngleDegrees(FVector::ForwardVector,FVector::RightVector,FVector::RightVector)),90); return true; }
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHitMarkerColorTest,"IronDawn.HitFeedback.MarkerColor",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHitMarkerColorTest::RunTest(const FString&){ TestTrue(TEXT("shield cyan"),IDHitFeedback::MarkerColor(EIDHitMarkerKind::Shield).B>IDHitFeedback::MarkerColor(EIDHitMarkerKind::Shield).R); TestTrue(TEXT("kill red"),IDHitFeedback::MarkerColor(EIDHitMarkerKind::Kill).R>IDHitFeedback::MarkerColor(EIDHitMarkerKind::Kill).B); return true; }

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHitKindTest,"IronDawn.HitFeedback.Kind",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHitKindTest::RunTest(const FString&){
 TestEqual(TEXT("shield"),IDHitFeedback::DamageKind(10.f,0.f,false),EIDHitMarkerKind::Shield);
 TestEqual(TEXT("overflow hits hull"),IDHitFeedback::DamageKind(10.f,2.f,false),EIDHitMarkerKind::Body);
 TestEqual(TEXT("kill priority"),IDHitFeedback::DamageKind(10.f,2.f,true),EIDHitMarkerKind::Kill);
 return true;
}
