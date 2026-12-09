#include "IDWeaponCatalog.h"
#include "IDUICountdown.h"
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnLocalizationTest, "IronDawn.Localization.WeaponDisplayNames", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnLocalizationTest::RunTest(const FString&){ TSet<FString> Seen; for(const FIDWeaponDefinition& W: IDWeaponCatalog::All()){ const FString D=IDWeaponCatalog::DisplayName(W.Id); TestFalse(TEXT("Tên hiển thị không rỗng"),D.IsEmpty()); TestFalse(TEXT("Tên hiển thị không trùng"),Seen.Contains(D)); TestFalse(TEXT("Tên hiển thị khác ID"),D.Equals(W.Name)); Seen.Add(D); } TestEqual(TEXT("Định dạng thời gian tiếng Việt"), IDFormatRemaining(FTimespan::FromHours(1)+FTimespan::FromMinutes(30)), FString(TEXT("1g 30p"))); return true; }

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FIronDawnLocalizedWeaponVariantsTest, "IronDawn.Localization.WeaponVariants", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FIronDawnLocalizedWeaponVariantsTest::RunTest(const FString&)
{
    TestEqual(TEXT("Hạng đứng sau tên súng"), IDWeaponCatalog::DisplayName(0), FString(TEXT("Thành Lũy Nhẹ")));
    TestEqual(TEXT("Hạng phụ tiếng Việt"), IDWeaponCatalog::DisplayName(90), FString(TEXT("Thành Lũy Phụ")));
    TestEqual(TEXT("Hạng chính tiếng Việt"), IDWeaponCatalog::DisplayName(120), FString(TEXT("Thành Lũy Chính")));
    TestEqual(TEXT("Tên kim tiếng Việt"), IDWeaponCatalog::DisplayName(22), FString(TEXT("Kim Hộ Vệ Nhẹ")));
    TestEqual(TEXT("Biến thể cường kích"), IDWeaponCatalog::DisplayName(150), FString(TEXT("Thành Lũy Nhẹ Cường Kích")));
    const TCHAR* Forbidden[] = {TEXT("Beta"), TEXT("Alpha"), TEXT("Aegis"), TEXT("VICTORY"), TEXT("RELOAD"), TEXT("SHOP"), TEXT("BUY"), TEXT("CLAIM"), TEXT("CLOSE")};
    for (const FIDWeaponDefinition& W : IDWeaponCatalog::All())
        for (const TCHAR* Word : Forbidden)
            TestFalse(TEXT("Tên súng không chứa từ tiếng Anh"), IDWeaponCatalog::DisplayName(W.Id).Contains(Word));
    return true;
}
