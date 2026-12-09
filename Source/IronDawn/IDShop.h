#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFramework/SaveGame.h"
#include "IDInventoryTypes.h"
#include "IDShop.generated.h"

USTRUCT() struct FIDShopOffer { GENERATED_BODY() UPROPERTY() FString Id; UPROPERTY() FString Name; UPROPERTY() FString Category; UPROPERTY() EIDCurrency Currency=EIDCurrency::Credits; UPROPERTY() int32 Price=0; UPROPERTY() int32 DiscountPercent=0; };
UCLASS() class IRONDAWN_API UIDShopSave : public USaveGame { GENERATED_BODY() public: UPROPERTY(SaveGame) int32 Credits=2500; UPROPERTY(SaveGame) int32 Core=0; UPROPERTY(SaveGame) int32 Token=0; UPROPERTY(SaveGame) TSet<FString> Owned; };
struct FIDShopData { int32 Credits=2500; int32 Core=0; int32 Token=0; TSet<FString> Owned; };
struct FIDShopTestState { int32 Credits=0; TSet<FString> Owned; };
namespace IDShop { inline bool TryPurchase(FIDShopTestState& S,const FString& Id,EIDCurrency C,int32 Price){ if(S.Owned.Contains(Id)) return false; if(C!=EIDCurrency::Credits || S.Credits<Price) return false; S.Credits-=Price; S.Owned.Add(Id); return true; } }
UCLASS() class IRONDAWN_API UIDShop : public UGameInstanceSubsystem { GENERATED_BODY()
public: virtual void Initialize(FSubsystemCollectionBase&) override; virtual void Deinitialize() override;
 const TArray<FIDShopOffer>& GetOffers() const; bool IsOwned(const FString&) const; bool Purchase(const FString& Id,int32 Bay=INDEX_NONE); bool PurchaseRobot(const FString& Archetype,int32 Bay); int32 GetBalance(EIDCurrency) const; FString GetLastMessage() const; void Save(); FString SaveSlotName=TEXT("IronDawnShop_v1");
private: UPROPERTY() TObjectPtr<USaveGame> DataObject; FIDShopData Data; TArray<FIDShopOffer> Offers; FString LastMessage; void Load(); const FIDShopOffer* Find(const FString&) const;
};
