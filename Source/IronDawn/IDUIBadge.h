#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class IRONDAWN_API SIDBadge : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SIDBadge)
        : _Count(0), _bAlert(false) {}
        SLATE_DEFAULT_SLOT(FArguments, Content)
        SLATE_ATTRIBUTE(int32, Count)
        SLATE_ARGUMENT(bool, bAlert)
    SLATE_END_ARGS()
    void Construct(const FArguments& InArgs);
    static FString FormatCount(int32 Count);
    static bool ShouldShow(int32 Count, bool bAlert);
};

IRONDAWN_API TSharedRef<SWidget> IDWithBadge(TSharedRef<SWidget> Content, TAttribute<int32> Count, bool bAlert = false);
