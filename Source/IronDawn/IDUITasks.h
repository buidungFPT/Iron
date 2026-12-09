#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
class IRONDAWN_API SIDTasksScreen : public SCompoundWidget { public: SLATE_BEGIN_ARGS(SIDTasksScreen){} SLATE_ARGUMENT(TWeakObjectPtr<class UIDTasks>, Tasks) SLATE_END_ARGS() void Construct(const FArguments&); private: TWeakObjectPtr<class UIDTasks> Tasks; int32 Tab=0; TSharedRef<SWidget> Build(); TSharedRef<SWidget> TaskCard(const struct FIDTaskEntry&,int32); TSharedRef<SWidget> MilestoneCard(const struct FIDCampaignMilestone&,int32); };
IRONDAWN_API TSharedRef<SWidget> IDMakeTasksScreen(TWeakObjectPtr<class UIDTasks> Tasks);
