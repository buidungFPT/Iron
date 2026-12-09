#include "IDUINotice.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
TSharedRef<SWidget> IDMakeNoticeScreen(const FIDAgeNoticeConfig& C,TFunction<void()>){return SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(C.AgeLabel))]+SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(C.PlayTimeWarning))];}
