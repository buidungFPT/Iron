#include "Misc/AutomationTest.h"
#include "IDHUD.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHUDFormattingTest,"IronDawn.HUD.Formatting",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHUDFormattingTest::RunTest(const FString&){ TestEqual(TEXT("normal"),IDHitFeedback::FormatAmmo(8,30,0.f),FString(TEXT("8 / 30"))); TestEqual(TEXT("empty"),IDHitFeedback::FormatAmmo(0,30,0.f),FString(TEXT("HẾT ĐẠN"))); TestEqual(TEXT("reload"),IDHitFeedback::FormatAmmo(0,30,1.5f),FString(TEXT("ĐANG NẠP 1,5 giây"))); TestEqual(TEXT("decimal"),IDHitFeedback::FormatDecimalVN(1.5f),FString(TEXT("1,5"))); return true; }
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHUDFadeTest,"IronDawn.HUD.Fade",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHUDFadeTest::RunTest(const FString&){ TestEqual(TEXT("full"),IDHitFeedback::FadeAlpha(1.0,1.0,.8f),1.f); TestEqual(TEXT("half"),FMath::RoundToInt(IDHitFeedback::FadeAlpha(1.4,1.0,.8f)*10),5); return true; }

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHUDAmmoLowTest,"IronDawn.HUD.LowAmmo",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHUDAmmoLowTest::RunTest(const FString&){
 TestTrue(TEXT("quarter low"),IDHitFeedback::IsLowAmmo(5,20));
 TestFalse(TEXT("normal"),IDHitFeedback::IsLowAmmo(6,20));
 TestEqual(TEXT("low format"),IDHitFeedback::FormatAmmo(5,20,0.f),FString(TEXT("5 / 20")));
 TestEqual(TEXT("expired fade"),IDHitFeedback::FadeAlpha(3.,1.,.8f),0.f);
 return true;
}

#include "Engine/Font.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHUDFontTest,"IronDawn.HUD.CanvasFont",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHUDFontTest::RunTest(const FString&){
 // FCanvasTextItem skips drawing when the font info has no UFont (HasValidText: Font && !Text.IsEmpty()).
 const FSlateFontInfo Info=IDHitFeedback::HUDFont(14);
 const UFont* Font=Cast<const UFont>(Info.FontObject);
 if(!TestNotNull(TEXT("HUD font has a UFont so canvas text is drawn"),Font)) return false;
 TestEqual(TEXT("runtime cache supports Vietnamese glyphs"),Font->FontCacheType,EFontCacheType::Runtime);
 TestEqual(TEXT("size kept"),FMath::RoundToInt(Info.Size),14);
 return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMatchHUDLayoutTest,"IronDawn.HUD.MobileLayout",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDMatchHUDLayoutTest::RunTest(const FString&){
 // Wide phone: height drives scale, layout widens so right-anchored controls reach the screen edge.
 TestEqual(TEXT("phone scale"),IDMatchHUD::LayoutScale(2560.f,1180.f),1180.f/720.f);
 TestEqual(TEXT("phone width"),int32(FMath::RoundToInt(IDMatchHUD::VirtualSize(2560.f,1180.f).X)),1562);
 TestEqual(TEXT("phone height"),int32(FMath::RoundToInt(IDMatchHUD::VirtualSize(2560.f,1180.f).Y)),720);
 // 4:3 tablet: width drives scale, layout grows taller instead.
 TestEqual(TEXT("tablet width"),int32(FMath::RoundToInt(IDMatchHUD::VirtualSize(2048.f,1536.f).X)),1280);
 TestEqual(TEXT("tablet height"),int32(FMath::RoundToInt(IDMatchHUD::VirtualSize(2048.f,1536.f).Y)),960);
 TestEqual(TEXT("bad size"),IDMatchHUD::LayoutScale(0.f,0.f),0.f);
 return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMatchHUDStickTest,"IronDawn.HUD.Joystick",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDMatchHUDStickTest::RunTest(const FString&){
 const FVector2D C(200.f,560.f);
 TestTrue(TEXT("centre"),IDMatchHUD::StickVector(C,C,80.f).Equals(FVector2D::ZeroVector,.001f));
 TestTrue(TEXT("half right"),IDMatchHUD::StickVector(C+FVector2D(40.f,0.f),C,80.f).Equals(FVector2D(.5f,0.f),.001f));
 TestTrue(TEXT("screen up is forward"),IDMatchHUD::StickVector(C-FVector2D(0.f,80.f),C,80.f).Equals(FVector2D(0.f,1.f),.001f));
 TestTrue(TEXT("clamped"),IDMatchHUD::StickVector(C+FVector2D(0.f,400.f),C,80.f).Equals(FVector2D(0.f,-1.f),.001f));
 return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMatchHUDDeployTest,"IronDawn.HUD.DeployCards",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDMatchHUDDeployTest::RunTest(const FString&){
 TestEqual(TEXT("ready"),int32(IDMatchHUD::DeployCardState(0,false,false,0.f,false)),int32(EIDDeployCard::Ready));
 TestEqual(TEXT("spent"),int32(IDMatchHUD::DeployCardState(1,true,false,0.f,false)),int32(EIDDeployCard::Spent));
 TestEqual(TEXT("alive robot waits"),int32(IDMatchHUD::DeployCardState(2,false,true,0.f,false)),int32(EIDDeployCard::Waiting));
 TestEqual(TEXT("titan charging"),int32(IDMatchHUD::DeployCardState(5,false,false,60.f,false)),int32(EIDDeployCard::TitanLocked));
 TestEqual(TEXT("titan ready"),int32(IDMatchHUD::DeployCardState(5,false,false,100.f,false)),int32(EIDDeployCard::Ready));
 TestEqual(TEXT("titan used"),int32(IDMatchHUD::DeployCardState(5,true,false,100.f,true)),int32(EIDDeployCard::Spent));
 TestEqual(TEXT("chassis 1"),IDMatchHUD::ChassisName(1),FString(TEXT("RONIN")));
 TestEqual(TEXT("titan chassis"),IDMatchHUD::ChassisName(3),FString(TEXT("TITAN")));
 return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMatchHUDScoreTest,"IronDawn.HUD.ScoreBar",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDMatchHUDScoreTest::RunTest(const FString&){
 TestEqual(TEXT("tickets"),IDMatchHUD::ScoreFill(true,750,1000),.75f);
 TestEqual(TEXT("tickets floor"),IDMatchHUD::ScoreFill(true,-5,1000),0.f);
 TestEqual(TEXT("share"),IDMatchHUD::ScoreFill(false,3,1),.75f);
 TestEqual(TEXT("no score yet"),IDMatchHUD::ScoreFill(false,0,0),0.f);
 TestEqual(TEXT("clock"),IDMatchHUD::FormatClock(594),FString(TEXT("09:54")));
 TestEqual(TEXT("clock floor"),IDMatchHUD::FormatClock(-3),FString(TEXT("00:00")));
 return true;
}

#include "Engine/Texture2D.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDMatchHUDPortraitTest,"IronDawn.HUD.CardPortraits",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDMatchHUDPortraitTest::RunTest(const FString&){
 // Deploy cards show a rendered portrait of each chassis (Scripts/Models/render_robot_cards.py + import_robot_cards.py).
 TestEqual(TEXT("ronin path"),IDMatchHUD::CardPortraitPath(1),FString(TEXT("/Game/UI/RobotCards/T_Card_ronin.T_Card_ronin")));
 TestTrue(TEXT("unknown chassis has no portrait"),IDMatchHUD::CardPortraitPath(9).IsEmpty());
 for(int32 Chassis=0;Chassis<4;++Chassis) TestNotNull(*FString::Printf(TEXT("portrait %d loads"),Chassis),LoadObject<UTexture2D>(nullptr,*IDMatchHUD::CardPortraitPath(Chassis)));
 return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIDHUDPolishTest,"IronDawn.HUD.PolishGeometry",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FIDHUDPolishTest::RunTest(const FString&){
 TestTrue(TEXT("armour clears scoreboard at minimum width"),24.f+IDMatchHUD::ArmourWidth(1280.f)<310.f);
 TestTrue(TEXT("long button text shrinks"),IDMatchHUD::CircleTextScale(FVector2D(80,16),28,0)<1.f);
 const float Fit=IDMatchHUD::CircleTextScale(FVector2D(80,16),28,9);
 TestTrue(TEXT("all text corners inside inset circle"),FMath::Square(40*Fit)+FMath::Square(9+8*Fit)<=FMath::Square(24.f)+.01f);
 TestEqual(TEXT("short text keeps size"),IDMatchHUD::CircleTextScale(FVector2D(20,10),28,0),1.f);
 TestEqual(TEXT("middle target uses right"),IDMatchHUD::TargetInfoX(640,50,120,1280),700.f);
 TestTrue(TEXT("right edge switches left"),IDMatchHUD::TargetInfoX(1260,50,120,1280)+120<1210.f);
 for(float X:{-20.f,0.f,640.f,1260.f,1300.f}){
  float Left=IDMatchHUD::TargetInfoX(X,50,120,1280);
  TestTrue(TEXT("info stays on screen"),Left>=0 && Left+120<=1280);
 }
 TArray<FBox2D> Names;
 TestTrue(TEXT("priority name accepted"),IDMatchHUD::ReserveName(FBox2D(FVector2D(10,10),FVector2D(90,30)),Names));
 TestFalse(TEXT("overlapping name rejected"),IDMatchHUD::ReserveName(FBox2D(FVector2D(80,20),FVector2D(160,40)),Names));
 TestEqual(TEXT("rejection does not occupy space"),Names.Num(),1);
 TestTrue(TEXT("separate name accepted"),IDMatchHUD::ReserveName(FBox2D(FVector2D(100,10),FVector2D(180,30)),Names));
 return true;
}
