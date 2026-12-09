#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDRobotVisuals.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHangarVisualsTest, "IronDawn.Hangar.Visuals", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDHangarVisualsTest::RunTest(const FString& Parameters)
{
    const FBox Source(FVector(-50,-20,0),FVector(50,20,100));
    auto Fitted=[&](int32 Frame,float Floor,float Extra){ return Source.TransformBy(IDRobotVisuals::FitModel(Source,Frame,Floor,Extra)); };
    const FBox Combat=Fitted(0,-140.f,1.f);
    TestEqual(TEXT("Model feet rest on floor"),Combat.Min.Z,-140.0,0.01);
    TestEqual(TEXT("Combat model height"),Combat.GetSize().Z,260.0,0.01);
    TestEqual(TEXT("Model centred on X"),Combat.GetCenter().X,0.0,0.01);
    TestEqual(TEXT("Model centred on Y"),Combat.GetCenter().Y,0.0,0.01);
    TestEqual(TEXT("Titan height"),Fitted(3,0.f,1.f).GetSize().Z,330.0,0.01);
    TestEqual(TEXT("Display scale enlarges model"),Fitted(1,0.f,1.5f).GetSize().Z,390.0,0.01);
    TestEqual(TEXT("Left hardpoint"),IDRobotVisuals::HardpointOffset(0,2,0).Y,-32.5,0.01);
    TestEqual(TEXT("Right hardpoint"),IDRobotVisuals::HardpointOffset(1,2,0).Y,32.5,0.01);
    TestEqual(TEXT("Scout hardpoint height"),IDRobotVisuals::HardpointOffset(0,1,1).Z,20.0,0.01);
    return true;
}

#include "IDHangarDisplay.h"
#include "IDProgression.h"
#include "Engine/SkeletalMesh.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"

namespace
{
    // Perspective projection with UE's horizontal FOV convention at 16:9.
    FVector2D ProjectNdc(const FTransform& Camera, float Fov, FVector Point)
    {
        const FVector D = Point - Camera.GetLocation();
        const FVector F = Camera.GetRotation().GetForwardVector(), R = Camera.GetRotation().GetRightVector(), U = Camera.GetRotation().GetUpVector();
        const float Depth = FVector::DotProduct(D, F);
        if (Depth <= 1.f) return FVector2D(99, 99);
        const float TanX = FMath::Tan(FMath::DegreesToRadians(Fov * .5f)), TanY = TanX * 9.f / 16.f;
        return FVector2D(FVector::DotProduct(D, R) / Depth / TanX, FVector::DotProduct(D, U) / Depth / TanY);
    }
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHangarDisplayTest, "IronDawn.Hangar.Display", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDHangarDisplayTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    if (!TestNotNull(TEXT("World"), World)) return false;
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    UGameInstance* Instance = NewObject<UGameInstance>(GEngine);
    Context.OwningGameInstance = Instance;
    World->SetGameInstance(Instance);
    Instance->Init();
    UIDProgression* P = Instance->GetSubsystem<UIDProgression>();
    const FString TestSave = TEXT("IronDawnHangarTest_") + FGuid::NewGuid().ToString();
    if (P) { P->SaveSlotName = TestSave; P->LoadProgress(); }
    AIDHangarDisplay* Display = World->SpawnActor<AIDHangarDisplay>(AIDHangarDisplay::StaticClass(), AIDHangarDisplay::DefaultOrigin, FRotator::ZeroRotator);
    if (TestNotNull(TEXT("Progression"), P) && TestNotNull(TEXT("Display spawned"), Display))
    {
        Display->Build(P);
        for (int32 Bay = 0; Bay < AIDHangarDisplay::BayCount; ++Bay)
        {
            FIDLoadoutSnapshot Build;
            const int32 Weapons = P->GetCombatBuild(Bay, Build) ? Build.WeaponIds.Num() : 0;
            TestEqual(FString::Printf(TEXT("Bay %d shows equipped chassis"), Bay), Display->GetDisplayedArchetype(Bay), P->GetEquippedRobot(Bay));
            TestEqual(FString::Printf(TEXT("Bay %d shows mounted weapons"), Bay), Display->GetDisplayedWeaponCount(Bay), Weapons);
            TestTrue(FString::Printf(TEXT("Bay %d robot stands above pad"), Bay), Display->GetRobotTop(Bay).Z > Display->GetPadTop(Bay).Z + 300.f);
        }
        TestEqual(TEXT("Initial selection follows save"), Display->GetSelectedBay(), P->GetSelectedSlot());
        P->EquipRobot(2, 2);
        Display->RebuildBay(P, 2);
        TestEqual(TEXT("Rebuilt bay shows new chassis"), Display->GetDisplayedArchetype(2), 2);
        P->GrantRobot(1);
        if (TestTrue(TEXT("Scout equips into bay 1"), P->EquipRobot(1, 1)))
        {
            Display->RebuildBay(P, 1);
            USkeletalMeshComponent* Ronin = nullptr;
            TArray<USkeletalMeshComponent*> Skins; Display->GetComponents(Skins);
            for (USkeletalMeshComponent* Skin : Skins)
                if (Skin->GetSkeletalMeshAsset() && Skin->GetSkeletalMeshAsset()->GetName().Contains(TEXT("ronin"))) Ronin = Skin;
            if (TestNotNull(TEXT("Scout bay shows RONIN"), Ronin))
            {
                // The front-end pauses the game while the Hangar is open.
                TestTrue(TEXT("RONIN animates while the Hangar is paused"), Ronin->PrimaryComponentTick.bTickEvenWhenPaused);
                TestTrue(TEXT("RONIN plays its guard loop"), Ronin->IsPlaying());
            }
        }
        Display->SetIdleEnabled(true);
        Display->PlayBayTransition(2);
        TestTrue(TEXT("Bay transition starts active"), Display->IsBayTransitionActive(2));
        TestTrue(TEXT("Bay transition progress starts at zero"), Display->GetBayTransitionProgress(2) <= 0.01f);
        Display->Tick(0.3f);
        TestTrue(TEXT("Bay transition advances while paused"), Display->GetBayTransitionProgress(2) > 0.f);
        Display->Tick(0.4f);
        TestFalse(TEXT("Bay transition ends after 0.6 seconds"), Display->IsBayTransitionActive(2));
        TestTrue(TEXT("Robot remains anchored to pad"), FMath::IsNearlyEqual(Display->GetRobotTop(2).X, Display->GetPadTop(2).X));

        Display->SetSelectedBay(3);
        TestEqual(TEXT("Selection highlight moves"), Display->GetSelectedBay(), 3);
        Display->SetSelectedBay(42);
        TestEqual(TEXT("Invalid selection ignored"), Display->GetSelectedBay(), 3);

        const FTransform Overview = Display->GetOverviewCamera();
        for (int32 Bay = 0; Bay < AIDHangarDisplay::BayCount; ++Bay)
            for (const FVector Point : {Display->GetPadTop(Bay), Display->GetRobotTop(Bay)})
            {
                const FVector2D Ndc = ProjectNdc(Overview, AIDHangarDisplay::CameraFov, Point);
                TestTrue(FString::Printf(TEXT("Bay %d visible in overview (%.2f, %.2f)"), Bay, Ndc.X, Ndc.Y), FMath::Abs(Ndc.X) < .8f && FMath::Abs(Ndc.Y) < .9f);
            }
        const FVector2D Focus = ProjectNdc(Display->GetBayCamera(3), AIDHangarDisplay::CameraFov, (Display->GetPadTop(3) + Display->GetRobotTop(3)) * .5f);
        TestTrue(TEXT("Detail camera centres selected robot"), Focus.Size() < .35f);
        const FVector2D Top = ProjectNdc(Display->GetBayCamera(3), AIDHangarDisplay::CameraFov, Display->GetRobotTop(3));
        TestTrue(TEXT("Detail camera keeps robot top in frame"), FMath::Abs(Top.Y) < .95f);
    }
    Instance->Shutdown();
    UGameplayStatics::DeleteGameInSlot(TestSave, 0);
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
#endif
