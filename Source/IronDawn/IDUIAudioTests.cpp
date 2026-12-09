#include "Misc/AutomationTest.h"
#include "IDUIAudio.h"
#include "IDUIButton.h"
#include "Sound/SoundWaveProcedural.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDUIAudioDataTest, "IronDawn.UIAudio.GeneratedSounds", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDUIAudioDataTest::RunTest(const FString&)
{
    for (uint8 Index = 0; Index < static_cast<uint8>(EIDUISound::Count); ++Index)
    {
        const EIDUISound Sound = static_cast<EIDUISound>(Index);
        USoundWaveProcedural* Wave = IDUIAudio::CreateWave(GetTransientPackage(), Sound);
        TestNotNull(TEXT("Generated wave exists"), Wave);
        if (Wave)
        {
            TestTrue(TEXT("Generated wave has samples"), Wave->Duration > 0.f);
            TestTrue(TEXT("Generated wave has one channel"), Wave->NumChannels == 1);
            TestTrue(TEXT("Generated wave has valid sample rate"), Wave->GetSampleRateForCurrentPlatform() > 0);
        }
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDUIButtonCallbackTest, "IronDawn.UIAudio.ButtonCallback", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIDUIButtonCallbackTest::RunTest(const FString&)
{
    bool bCalled = false;
    TSharedRef<SIDUIButton> Button = SNew(SIDUIButton)
        .Label(FText::FromString(TEXT("Test")))
        .OnClicked(FSimpleDelegate::CreateLambda([&bCalled]() { bCalled = true; }));
    Button->TriggerClickForTest();
    TestTrue(TEXT("Button invokes callback"), bCalled);
    TestTrue(TEXT("Button requests click sound"), Button->DidRequestClickSoundForTest());
    return true;
}
