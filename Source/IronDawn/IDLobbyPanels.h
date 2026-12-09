#pragma once
#include "CoreMinimal.h"
#include "Widgets/SWidget.h"

class UGameInstance;

struct FIDLobbyActions
{
    TFunction<void()> OpenProfile, OpenShop, OpenEarnCredits, OpenDailyTasks, OpenCampaign,
        OpenEvent, OpenRewards, OpenOffers, OpenMail, OpenRanking, OpenNotice, OpenSettings;
};

IRONDAWN_API TSharedRef<SWidget> IDMakeLobbyTopBar(UGameInstance* GI, const FIDLobbyActions& A);
IRONDAWN_API TSharedRef<SWidget> IDMakeLobbyLeftColumn(UGameInstance* GI, const FIDLobbyActions& A);
IRONDAWN_API TSharedRef<SWidget> IDMakeLobbyRightColumn(UGameInstance* GI, const FIDLobbyActions& A);
IRONDAWN_API TSharedRef<SWidget> IDMakeLobbyShopButton(UGameInstance* GI, const FIDLobbyActions& A);

IRONDAWN_API bool IDLobbyTokenLocked(int32 Level);
