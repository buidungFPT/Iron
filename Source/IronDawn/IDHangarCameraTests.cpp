#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDHangarCamera.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHangarCameraMathTest,"IronDawn.HangarCamera.Math",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHangarCameraMathTest::RunTest(const FString&){ FIDHangarOrbit O; O=FIDHangarCamera::ApplyDrag(O,FVector2D(400.f,100.f)); TestNearlyEqual(TEXT("Yaw wraps to full orbit"),O.Yaw,40.f,0.01f); TestNearlyEqual(TEXT("Pitch is clamped"),O.Pitch,35.f,0.01f); O=FIDHangarCamera::Zoom(O,100.f); TestNearlyEqual(TEXT("Zoom clamps near bound"),O.Distance,900.f,0.01f); O=FIDHangarCamera::Zoom(O,-100.f); TestNearlyEqual(TEXT("Zoom clamps far bound"),O.Distance,2200.f,0.01f); FVector2D V(100.f,0.f); FIDHangarCamera::ApplyInertia(O,V,.1f); TestTrue(TEXT("Inertia decays"),V.X<100.f); FTransform A(FVector::ZeroVector),B(FVector(100,0,0)); TestTrue(TEXT("Blend reaches target"),FIDHangarCamera::Blend(A,B,1.f).GetLocation().Equals(B.GetLocation())); return true; }
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHangarOrbitTransformTest,"IronDawn.HangarCamera.OrbitTransform",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHangarOrbitTransformTest::RunTest(const FString&)
{
    const FVector Pivot(100,200,8000);
    FIDHangarOrbit O; O.Yaw=123.f; O.Pitch=25.f; O.Distance=1700.f;
    const FTransform View=FIDHangarCamera::OrbitTransform(Pivot,O);
    TestNearlyEqual(TEXT("Orbit distance"),float(FVector::Distance(View.GetLocation(),Pivot)),O.Distance,.01f);
    TestTrue(TEXT("Camera looks at pivot"),View.GetRotation().GetForwardVector().Equals((Pivot-View.GetLocation()).GetSafeNormal(),.0001f));
    O.Yaw=37.f;
    TestNearlyEqual(TEXT("360 degree drag returns to original yaw"),FIDHangarCamera::ApplyDrag(O,FVector2D(1440,0),.25f).Yaw,O.Yaw,.001f);
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHangarBlendTest,"IronDawn.HangarCamera.Blend",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHangarBlendTest::RunTest(const FString&)
{
    const FTransform A(FRotator(0,0,0),FVector(0,0,0)), B(FRotator(0,90,0),FVector(100,200,300));
    TestTrue(TEXT("Blend start"),FIDHangarCamera::Blend(A,B,0).Equals(A));
    TestTrue(TEXT("Blend end"),FIDHangarCamera::Blend(A,B,1).Equals(B));
    const FTransform Mid=FIDHangarCamera::Blend(A,B,.5f);
    TestTrue(TEXT("Blend midpoint position"),Mid.GetLocation().Equals(FVector(50,100,150)));
    TestTrue(TEXT("Blend midpoint rotation"),Mid.GetRotation().Equals(FRotator(0,45,0).Quaternion(),.0001f));
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHangarOverviewPanTest,"IronDawn.HangarCamera.OverviewPan",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHangarOverviewPanTest::RunTest(const FString&)
{
    TestNearlyEqual(TEXT("Pan upper bound"),FIDHangarCamera::ClampOverviewYaw(100.f),12.f,.001f);
    TestNearlyEqual(TEXT("Pan lower bound"),FIDHangarCamera::ClampOverviewYaw(-100.f),-12.f,.001f);
    TestNearlyEqual(TEXT("Pan inside bound"),FIDHangarCamera::ClampOverviewYaw(5.f),5.f,.001f);
    return true;
}
#endif
