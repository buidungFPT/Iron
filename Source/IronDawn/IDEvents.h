#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "IDEvents.generated.h"
USTRUCT() struct IRONDAWN_API FIDEvent { GENERATED_BODY() UPROPERTY() FString Id; UPROPERTY() FString Title; UPROPERTY() FDateTime StartUtc; UPROPERTY() FDateTime EndUtc; };
UCLASS() class IRONDAWN_API UIDEvents : public UGameInstanceSubsystem { GENERATED_BODY() public: void SetNowSource(TFunction<FDateTime()> In); TOptional<FIDEvent> GetActiveEvent() const; TArray<FIDEvent> GetEvents() const; private: FDateTime Now() const; TFunction<FDateTime()> TimeSource; };

class SWidget; class UGameInstance;
IRONDAWN_API TSharedRef<SWidget> IDMakeEventBanner(TSharedRef<SWidget> Content, TAttribute<FDateTime> EndUtc);
IRONDAWN_API TSharedRef<SWidget> IDMakeEventScreen(TSharedPtr<SWidget> CloseTarget = nullptr);
IRONDAWN_API TSharedRef<SWidget> IDMakeEventScreen(UGameInstance* GI, TSharedPtr<SWidget> CloseTarget);
