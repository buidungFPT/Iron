#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
class UIDRanking;
class UIDProgression;
IRONDAWN_API TSharedRef<SWidget> IDMakeRankingScreen(TWeakObjectPtr<class UIDRanking> Ranking, TWeakObjectPtr<class UIDProgression> Progress);
