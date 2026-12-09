#include "IDShop.h"
#include "Kismet/GameplayStatics.h"
#include "IDWeaponCatalog.h"
#include "Misc/ConfigCacheIni.h"
void UIDShop::Initialize(FSubsystemCollectionBase&){ Load(); Offers={
 {TEXT("robot_0"),TEXT("Aster"),TEXT("Rô-bốt"),EIDCurrency::Credits,900,0},
 {TEXT("robot_1"),TEXT("Brink"),TEXT("Rô-bốt"),EIDCurrency::Credits,1400,10},
 {TEXT("robot_2"),TEXT("Cinder"),TEXT("Rô-bốt"),EIDCurrency::Core,80,15},
 {TEXT("weapon_0"),IDWeaponCatalog::DisplayName(IDWeaponCatalog::Default(false)),TEXT("Vũ khí"),EIDCurrency::Credits,650,0},
 {TEXT("component_0"),TEXT("Gói linh kiện"),TEXT("Gói"),EIDCurrency::Credits,300,5}}; }
void UIDShop::Deinitialize(){ Save(); }
void UIDShop::Load(){ DataObject=UGameplayStatics::LoadGameFromSlot(SaveSlotName,0); if(UIDShopSave* S=Cast<UIDShopSave>(DataObject)) Data={S->Credits,S->Core,S->Token,S->Owned}; }
void UIDShop::Save(){ if(!GetGameInstance()) return; UIDShopSave* S=Cast<UIDShopSave>(UGameplayStatics::CreateSaveGameObject(UIDShopSave::StaticClass())); S->Credits=Data.Credits; S->Core=Data.Core; S->Token=Data.Token; S->Owned=Data.Owned; UGameplayStatics::SaveGameToSlot(S,SaveSlotName,0); DataObject=S; }
const TArray<FIDShopOffer>& UIDShop::GetOffers() const{return Offers;}
const FIDShopOffer* UIDShop::Find(const FString& Id) const { return Offers.FindByPredicate([&](const FIDShopOffer& O){return O.Id==Id;}); }
bool UIDShop::IsOwned(const FString& Id) const{return Data.Owned.Contains(Id);}
int32 UIDShop::GetBalance(EIDCurrency C) const{return C==EIDCurrency::Credits?Data.Credits:C==EIDCurrency::Core?Data.Core:Data.Token;}
FString UIDShop::GetLastMessage() const{return LastMessage;}
bool UIDShop::Purchase(const FString& Id,int32){ const FIDShopOffer* O=Find(Id); if(!O){LastMessage=TEXT("Sản phẩm không tồn tại");return false;} if(IsOwned(Id)){LastMessage=TEXT("Bạn đã sở hữu sản phẩm này");return false;} int32* B=O->Currency==EIDCurrency::Credits?&Data.Credits:O->Currency==EIDCurrency::Core?&Data.Core:&Data.Token; const int32 Cost=O->Price*(100-FMath::Clamp(O->DiscountPercent,0,90))/100; if(*B<Cost){LastMessage=TEXT("Bạn không đủ tiền");return false;} *B-=Cost; Data.Owned.Add(Id); LastMessage=TEXT("Đã mua (local)"); Save(); return true; }
bool UIDShop::PurchaseRobot(const FString& Archetype,int32 Bay){ if(Bay<0){LastMessage=TEXT("Cần một bay trống");return false;} return Purchase(Archetype,Bay); }
