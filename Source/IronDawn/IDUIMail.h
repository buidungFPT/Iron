#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
class UIDMail;
IRONDAWN_API TSharedRef<SWidget> IDMakeMailScreen(TWeakObjectPtr<class UIDMail> Mail);
