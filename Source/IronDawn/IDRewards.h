#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "IDRewards.generated.h"
USTRUCT() struct IRONDAWN_API FIDRewardResult { GENERATED_BODY() UPROPERTY() bool bOpened=false; UPROPERTY() int32 Amount=0; UPROPERTY() FString Kind; };
USTRUCT() struct IRONDAWN_API FIDOffer { GENERATED_BODY() UPROPERTY() int32 Id=0; UPROPERTY() int32 Price=0; UPROPERTY() FString Currency; };
UCLASS() class IRONDAWN_API UIDRewards : public UGameInstanceSubsystem { GENERATED_BODY() public: void SetNowSource(TFunction<FDateTime()> In); void AddMatchPoints(int32 Points); int32 GetPoints() const; FIDRewardResult OpenCrate(int32 Seed); TArray<FIDOffer> GetOffers() const; private: FDateTime Now() const; TFunction<FDateTime()> TimeSource; int32 Points=0; int32 Month=0; };
class SWidget; class UGameInstance;
IRONDAWN_API TSharedRef<SWidget> IDMakeRewardsScreen(TSharedPtr<SWidget> CloseTarget = nullptr);
IRONDAWN_API TSharedRef<SWidget> IDMakeRewardsScreen(UGameInstance* GI, TSharedPtr<SWidget> CloseTarget);
IRONDAWN_API TSharedRef<SWidget> IDMakeOffersScreen(TSharedPtr<SWidget> CloseTarget = nullptr);
IRONDAWN_API TSharedRef<SWidget> IDMakeOffersScreen(UGameInstance* GI, TSharedPtr<SWidget> CloseTarget);
