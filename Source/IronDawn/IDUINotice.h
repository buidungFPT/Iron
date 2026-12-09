#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "IDUINotice.generated.h"
USTRUCT(BlueprintType) struct FIDAgeNoticeConfig { GENERATED_BODY() UPROPERTY(EditAnywhere,BlueprintReadWrite) FString AgeLabel=TEXT("12+"); UPROPERTY(EditAnywhere,BlueprintReadWrite) FString PlayTimeWarning=TEXT("Hãy nghỉ giải lao sau thời gian chơi dài."); };
IRONDAWN_API TSharedRef<SWidget> IDMakeNoticeScreen(const FIDAgeNoticeConfig& Config,TFunction<void()> OnClose);
