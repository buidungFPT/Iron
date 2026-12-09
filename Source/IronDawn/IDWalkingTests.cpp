#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "IDRobot.h"
#include "IDWalkingMesh.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "CoreGlobals.h"
#include "Engine/SkeletalMesh.h"
#include "Rendering/SkeletalMeshRenderData.h"
#include "Rendering/SkeletalMeshLODRenderData.h"
#include "Engine/SceneCapture2D.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "ShaderCompiler.h"
#include "ContentStreaming.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Misc/Paths.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Engine/GameInstance.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/WorldSettings.h"

IMPLEMENT_COMPLEX_AUTOMATION_TEST(FIDWalkingIntegrationTest, "IronDawn.Movement", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
void FIDWalkingIntegrationTest::GetTests(TArray<FString>& Names, TArray<FString>& Commands) const
{
    Names.Add(TEXT("FenrirWalking")); Commands.Add(TEXT("Fenrir"));
    Names.Add(TEXT("ScorpionWalking")); Commands.Add(TEXT("Scorpion"));
}
bool FIDWalkingIntegrationTest::RunTest(const FString& Parameters)
{
    const int32 Chassis = Parameters == TEXT("Scorpion") ? 0 : 2;
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(World);
    // Start a real game world so component ticks register, without initializing
    // persistence/local players or the arena's bot-spawning game mode.
    UGameInstance* Instance = NewObject<UGameInstance>(GEngine);
    Context.OwningGameInstance = Instance;
    World->SetGameInstance(Instance);
    World->GetWorldSettings()->DefaultGameMode = AGameModeBase::StaticClass();
    World->SetGameMode(FURL());
    World->InitializeActorsForPlay(FURL());
    World->BeginPlay();
    AIDRobot* Robot = World->SpawnActor<AIDRobot>(FVector(0,0,140), FRotator::ZeroRotator);
    Robot->ConfigureLoadout(Chassis);
    UIDWalkingMesh* Walking = Robot->FindComponentByClass<UIDWalkingMesh>();
    if (TestNotNull(TEXT("Fenrir has walking renderer"), Walking))
    {
        if (!TestTrue(TEXT("Selected chassis has an initialized walking rig"), Walking->bRigReady))
        {
            World->DestroyWorld(false);
            GEngine->DestroyWorldContext(World);
            return false;
        }
        Walking->UpdateWalking(1.f / 60.f);
        TestFalse(TEXT("Walking skin is visible"), Walking->bHiddenInGame);
        const FSkeletalMeshLODRenderData& LOD = CastChecked<USkeletalMesh>(Walking->GetSkinnedAsset())->GetResourceForRendering()->LODRenderData[0];
        FSkinWeightVertexBuffer& Weights = *const_cast<FSkinWeightVertexBuffer*>(LOD.GetSkinWeightVertexBuffer());
        int32 SoleVertex[2] = {INDEX_NONE, INDEX_NONE};
        for (const FSkelMeshRenderSection& Section : LOD.RenderSections)
            for (uint32 Vertex=Section.BaseVertexIndex; Vertex<Section.BaseVertexIndex+Section.NumVertices; ++Vertex)
                for (int32 Side=0; Side<2; ++Side)
                    if (SoleVertex[Side] == INDEX_NONE && Weights.GetBoneWeight(Vertex,0) > 65000 &&
                        Section.BoneMap[Weights.GetBoneIndex(Vertex,0)] == Walking->LegBones[Side][3])
                        SoleVertex[Side] = Vertex;
        for (int32 Side=0; Side<2; ++Side)
            TestTrue(TEXT("Visible foot geometry is skinned to its ankle"), SoleVertex[Side] != INDEX_NONE);
        auto VertexWorld = [&](int32 Side)
        {
            return Walking->GetComponentTransform().TransformPosition(FVector(USkinnedMeshComponent::GetSkinnedVertexPosition(Walking, SoleVertex[Side], LOD, Weights)));
        };
        FVector PreviousSole[2];
        for (int32 Side=0; Side<2; ++Side) if (SoleVertex[Side] != INDEX_NONE) PreviousSole[Side]=VertexWorld(Side);
        const FVector Planted = Walking->Feet[1].Position;
        bool bLifted = false;
        bool bAlternated = false;
        for (int32 Frame = 0; Frame < 120; ++Frame)
        {
            Robot->SetActorLocation(Robot->GetActorLocation() + FVector(3,0,0));
            Robot->GetCharacterMovement()->Velocity = FVector(180,0,0);
            const bool WasSwinging[2] = {Walking->Feet[0].bSwing, Walking->Feet[1].bSwing};
            Walking->UpdateWalking(1.f / 60.f);
            for (int32 Side=0; Side<2; ++Side)
                if (SoleVertex[Side] != INDEX_NONE)
                {
                    const FVector Sole = VertexWorld(Side);
                    if (!WasSwinging[Side] && !Walking->Feet[Side].bSwing)
                        TestTrue(TEXT("Actual skinned sole stays planted as hull advances"), Sole.Equals(PreviousSole[Side], .1f));
                    PreviousSole[Side] = Sole;
                }
            TestFalse(TEXT("Both feet cannot swing together"), Walking->Feet[0].bSwing && Walking->Feet[1].bSwing);
            if (Frame < 4) TestTrue(TEXT("Stance foot remains fixed in world space"), Walking->Feet[1].Position.Equals(Planted, .01f));
            bLifted |= Walking->Feet[0].Position.Z > Planted.Z + 3.f;
            bAlternated |= Walking->Feet[1].bSwing;
            for (int32 Side=0; Side<2; ++Side)
            {
                for (int32 Joint=0; Joint<3; ++Joint)
                {
                    const int32 A=Walking->LegBones[Side][Joint], B=Walking->LegBones[Side][Joint+1];
                    const float Actual=FVector::Distance(Walking->Pose[A].GetLocation(), Walking->Pose[B].GetLocation());
                    const float Expected=FVector::Distance(Walking->RestPose[A].GetLocation(), Walking->RestPose[B].GetLocation());
                    TestTrue(TEXT("IK preserves rigid leg segment lengths"), FMath::IsNearlyEqual(Actual, Expected, .05f));
                }
            }
        }
        TestTrue(TEXT("Swing lifts foot clear of ground"), bLifted);
        TestTrue(TEXT("Walking alternates to the other leg"), bAlternated);
        Robot->GetCharacterMovement()->Velocity = FVector(0,180,0);
        for (int32 Frame=0; Frame<60; ++Frame)
        {
            Robot->SetActorLocation(Robot->GetActorLocation()+FVector(0,3,0));
            Walking->UpdateWalking(1.f/60.f);
        }
        TestTrue(TEXT("Legs turn to travel direction"), FMath::Abs(Walking->LegYaw) > 60.f);
        const int32 Head=Walking->GetBoneIndex(TEXT("Head"));
        TestTrue(TEXT("Torso stays aligned to aim while legs turn"), Walking->Pose[Head].GetRotation().Equals(Walking->RestPose[Head].GetRotation(), .001f));
        Robot->GetCharacterMovement()->Velocity = FVector::ZeroVector;
        for (int32 Frame=0; Frame<180; ++Frame) Walking->UpdateWalking(1.f/60.f);
        TestFalse(TEXT("Left foot settles at rest"), Walking->Feet[0].bSwing);
        TestFalse(TEXT("Right foot settles at rest"), Walking->Feet[1].bSwing);
        const FVector Idle=Walking->Feet[0].Position;
        Walking->UpdateWalking(.1f);
        TestTrue(TEXT("Idle foot does not drift"), Walking->Feet[0].Position.Equals(Idle,.01f));
        FQuat SupportRotation[2];
        for (int32 Side=0; Side<2; ++Side)
            SupportRotation[Side] = Walking->GetComponentQuat()*Walking->Pose[Walking->LegBones[Side][3]].GetRotation();
        Robot->SetActorRotation(FRotator(0,20,0));
        Walking->UpdateWalking(1.f/60.f);
        for (int32 Side=0; Side<2; ++Side)
            if (!Walking->Feet[Side].bSwing)
                TestTrue(TEXT("Planted sole does not twist during an idle turn"), (Walking->GetComponentQuat()*Walking->Pose[Walking->LegBones[Side][3]].GetRotation()).Equals(SupportRotation[Side], .001f));
        float MaxContactError = 0.f;
        Robot->SetActorRotation(FRotator(0,90,0));
        for (int32 Frame=0; Frame<240; ++Frame)
        {
            Robot->GetCharacterMovement()->Velocity = FVector(0, AIDRobot::GetStats(Chassis).Speed * 1.05f, 0);
            Robot->SetActorLocation(Robot->GetActorLocation()+Robot->GetVelocity()/60.f);
            Walking->UpdateWalking(1.f/60.f);
            for (int32 Side=0; Side<2; ++Side)
            {
                const FVector Actual = Walking->GetComponentTransform().TransformPosition(Walking->Pose[Walking->LegBones[Side][3]].GetLocation());
                if (FVector::Distance(Actual, Walking->Feet[Side].Position) > MaxContactError && FVector::Distance(Actual, Walking->Feet[Side].Position)>2.f)
                {
                    const FVector Hip=Walking->GetComponentTransform().TransformPosition(Walking->Pose[Walking->LegBones[Side][0]].GetLocation());
                    AddInfo(FString::Printf(TEXT("Reach diagnostic frame %d side %d swing %d hip distance %.2f"), Frame, Side, Walking->Feet[Side].bSwing, FVector::Distance(Hip,Walking->Feet[Side].Position)));
                }
                MaxContactError = FMath::Max(MaxContactError, static_cast<float>(FVector::Distance(Actual, Walking->Feet[Side].Position)));
            }
        }
        TestTrue(FString::Printf(TEXT("Ankles reach ground targets at full Heavy speed (max %.2f cm)"), MaxContactError), MaxContactError < 2.f);
        AddInfo(FString::Printf(TEXT("60 FPS maximum-speed ankle error: %.3f cm"), MaxContactError));
        MaxContactError = 0.f;
        for (int32 Frame=0; Frame<120; ++Frame)
        {
            Robot->SetActorLocation(Robot->GetActorLocation()+Robot->GetVelocity()/15.f);
            Walking->UpdateWalking(1.f/15.f);
            for (int32 Side=0; Side<2; ++Side)
            {
                const FVector Actual=Walking->GetComponentTransform().TransformPosition(Walking->Pose[Walking->LegBones[Side][3]].GetLocation());
                MaxContactError=FMath::Max(MaxContactError,static_cast<float>(FVector::Distance(Actual,Walking->Feet[Side].Position)));
            }
        }
        TestTrue(FString::Printf(TEXT("15 FPS full-speed ankles still reach contacts (max %.2f cm)"),MaxContactError), MaxContactError<2.f);
        AddInfo(FString::Printf(TEXT("15 FPS maximum-speed ankle error: %.3f cm"),MaxContactError));
        Robot->GetCharacterMovement()->Velocity = FVector(0,-180,0);
        for (int32 Frame=0; Frame<60; ++Frame)
        {
            Robot->SetActorLocation(Robot->GetActorLocation()+Robot->GetVelocity()/60.f);
            Walking->UpdateWalking(1.f/60.f);
        }
        TestTrue(TEXT("Backpedaling keeps legs oriented towards aim"), FMath::Abs(FMath::FindDeltaAngleDegrees(90.f, Walking->LegYaw)) < 1.f);
        Robot->GetCharacterMovement()->SetMovementMode(MOVE_Falling);
        Walking->UpdateWalking(1.f/60.f);
        TestFalse(TEXT("Airborne robot releases ground anchors"), Walking->bPlanted);
        TestFalse(TEXT("Airborne left foot stops stepping"), Walking->Feet[0].bSwing);
        Robot->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        Robot->GetCharacterMovement()->Velocity = FVector::ZeroVector;
        Robot->SetActorLocation(Robot->GetActorLocation()+FVector(1000,0,0));
        Walking->UpdateWalking(1.f/60.f);
        TestTrue(TEXT("Landing resets anchors after teleport"), Walking->bPlanted);
        TestTrue(TEXT("Reset foot is near the robot"), FVector::Dist2D(Walking->Feet[0].Position, Robot->GetActorLocation()) < 150.f);
        AActor* Ground = World->SpawnActor<AActor>();
        UBoxComponent* Floor = NewObject<UBoxComponent>(Ground);
        Ground->SetRootComponent(Floor);
        Floor->SetBoxExtent(FVector(500,500,10));
        Floor->SetCollisionObjectType(ECC_WorldStatic);
        Floor->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Floor->SetCollisionResponseToAllChannels(ECR_Block);
        Floor->RegisterComponent();
        const float CapsuleFloor = Robot->GetActorLocation().Z-Robot->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
        Ground->SetActorLocation(FVector(Robot->GetActorLocation().X,Robot->GetActorLocation().Y,CapsuleFloor+10.f));
        Robot->ConfigureLoadout(Chassis);
        Walking->UpdateWalking(1.f/60.f);
        const float RestHeight=Walking->GetComponentTransform().TransformPosition(Walking->RestPose[Walking->LegBones[0][3]].GetLocation()).Z;
        TestTrue(TEXT("Contact traces follow actual raised floor"), FMath::IsNearlyEqual(static_cast<float>(Walking->Feet[0].Position.Z),RestHeight+20.f,.1f));
        Robot->Health = 0.f;
        Walking->UpdateWalking(1.f/60.f);
        TestFalse(TEXT("Dead robot releases ground anchors"),Walking->bPlanted);
        Robot->Health = 1800.f;
        Robot->ConfigureLoadout(1);
        TestFalse(TEXT("Switching to an unsupported rig disables renderer"), Walking->bRigReady);
        Robot->ConfigureLoadout(Chassis);
        TestTrue(TEXT("Returning to walking chassis resets rig"), Walking->bRigReady);
        Robot->SetActorLocation(Robot->GetActorLocation()+FVector(0,0,20.f));
        Robot->GetCharacterMovement()->bRunPhysicsWithNoController = true;
        Robot->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        const FVector BeforeTick=Robot->GetActorLocation();
        bool bTickStepped=false;
        TGuardValue<uint64> FrameGuard(GFrameCounter,GFrameCounter);
        for (int32 Frame=0;Frame<60;++Frame)
        {
            ++GFrameCounter;
            Robot->AddMovementInput(FVector::ForwardVector,1.f,true);
            World->Tick(LEVELTICK_All,1.f/60.f);
            bTickStepped |= Walking->Feet[0].bSwing || Walking->Feet[1].bSwing;
        }
        TestTrue(TEXT("Real CharacterMovement advances robot"),Robot->GetActorLocation().X-BeforeTick.X>100.f);
        TestTrue(TEXT("Walking updates after actual movement tick"),Walking->PreviousLocation.Equals(Robot->GetActorLocation(),.01f));
        TestTrue(TEXT("Real component ticks produce footsteps"),bTickStepped);
        // Opt-in rendered evidence; normal headless regression runs need no GPU.
        if (FParse::Param(FCommandLine::Get(), TEXT("WalkingCapture")))
        {
            Robot->ConfigureLoadout(Chassis);
            Robot->SetActorLocation(FVector(0,0,140));
            Robot->SetActorRotation(FRotator::ZeroRotator);
            UStaticMeshComponent* Surface = NewObject<UStaticMeshComponent>(Ground);
            Surface->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube")));
            Surface->SetWorldScale3D(FVector(100,100,.2f));
            Surface->SetWorldLocation(FVector(0,0,-10));
            Surface->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
            Surface->SetCollisionResponseToAllChannels(ECR_Block);
            Surface->RegisterComponent();
            ADirectionalLight* Light = World->SpawnActor<ADirectionalLight>(FVector(0,0,500),FRotator(-50,45,0));
            Light->GetLightComponent()->SetIntensity(6.f);
            ADirectionalLight* Fill = World->SpawnActor<ADirectionalLight>(FVector(0,0,500),FRotator(-35,-135,0));
            Fill->GetLightComponent()->SetIntensity(3.f);
            ASceneCapture2D* Capture = World->SpawnActor<ASceneCapture2D>();
            USceneCaptureComponent2D* Camera = Capture->GetCaptureComponent2D();
            UTextureRenderTarget2D* Target = NewObject<UTextureRenderTarget2D>(Capture);
            Target->RenderTargetFormat = RTF_RGBA8;
            Target->InitAutoFormat(480,480);
            Camera->TextureTarget = Target;
            Camera->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
            Camera->bCaptureEveryFrame = false;
            Camera->bCaptureOnMovement = false;
            Camera->FOVAngle = 45.f;
            Camera->PostProcessBlendWeight = 1.f;
            Camera->PostProcessSettings.bOverride_AutoExposureMethod = true;
            Camera->PostProcessSettings.AutoExposureMethod = AEM_Manual;
            // Asset loads in automation do not wait for the real materials' shaders.
            if (GShaderCompilingManager) GShaderCompilingManager->FinishAllCompilation();
            IStreamingManager::Get().StreamAllResources(5.f);
            const FString Output = FPaths::ProjectSavedDir()/TEXT("WalkingCapture")/Parameters;
            for (int32 Frame=0; Frame<60; ++Frame)
            {
                ++GFrameCounter;
                Robot->AddMovementInput(FVector::ForwardVector,1.f,true);
                World->Tick(LEVELTICK_All,1.f/30.f);
                const FVector Aim = Robot->GetActorLocation()+FVector(0,0,-10);
                const FVector View = Aim+FVector(-480,-480,260);
                Capture->SetActorLocationAndRotation(View,(Aim-View).Rotation());
                World->SendAllEndOfFrameUpdates();
                Camera->CaptureScene();
                UKismetRenderingLibrary::ExportRenderTarget(World,Target,Output,FString::Printf(TEXT("%03d.png"),Frame));
            }
        }
    }
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
#endif
