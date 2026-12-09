#include "IDUITasks.h"
#include "IDTasks.h"
#include "IDUIButton.h"
#include "IDUIIcons.h"
#include "IDUIBadge.h"
#include "IDUICountdown.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Styling/CoreStyle.h"
namespace { const FLinearColor Panel(FColor(26,38,48)), Text(FColor(235,238,240)), Muted(FColor(168,181,189)), Orange(FColor(246,184,68)), Cyan(FColor(112,184,196)); const FSlateBrush* B(){static FSlateRoundedBoxBrush X(Panel,6.f);return &X;} }
void SIDTasksScreen::Construct(const FArguments& A){Tasks=A._Tasks; ChildSlot[Build()];}
TSharedRef<SWidget> SIDTasksScreen::Build()
{
    auto Root=SNew(SVerticalBox);
    Root->AddSlot().AutoHeight().Padding(0,0,0,12)
        [SNew(STextBlock).Text(FText::FromString(TEXT("NHIỆM VỤ & CHIẾN DỊCH"))).Font(FCoreStyle::Get().GetFontStyle("BoldFont")).ColorAndOpacity(Text)];
    auto Tabs=SNew(SHorizontalBox);
    for(int32 I=0;I<2;++I)
        Tabs->AddSlot().AutoWidth().Padding(0,0,8,0)
        [SNew(SIDUIButton).Style(Tab==I?EIDUIButtonStyle::Primary:EIDUIButtonStyle::Quiet)
            .OnClicked(FSimpleDelegate::CreateLambda([this,I](){Tab=I;ChildSlot[Build()];}))
            [SNew(STextBlock).Text(FText::FromString(I==0?TEXT("NHIỆM VỤ NGÀY"):TEXT("CHIẾN DỊCH"))).ColorAndOpacity(Text)]];
    Root->AddSlot().AutoHeight().Padding(0,0,0,12)[Tabs];
    auto Scroll=SNew(SScrollBox);
    if(Tasks.IsValid())
    {
        if(Tab==0)
            for(int32 I=0;I<Tasks->GetTasks().Num();++I)
                Scroll->AddSlot().Padding(0,0,0,10)[TaskCard(Tasks->GetTasks()[I],I)];
        else
        {
            const int32 Score=Tasks->GetCampaignScore();
            const auto& Milestones=Tasks->GetCampaignMilestones();
            const int32 Target=Milestones.IsEmpty()?1:Milestones.Last().Score;
            Scroll->SetOrientation(Orient_Horizontal);
            auto Track=SNew(SVerticalBox);
            Track->AddSlot().AutoHeight().Padding(0,0,0,12)
                [SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("Điểm chiến dịch: %d / %d"),Score,Target))).ColorAndOpacity(Text)];
            Track->AddSlot().AutoHeight().Padding(0,0,0,16)
                [SNew(SProgressBar).Percent(FMath::Clamp(float(Score)/FMath::Max(1,Target),0.f,1.f)).FillColorAndOpacity(Cyan)];
            auto Row=SNew(SHorizontalBox);
            for(int32 I=0;I<Milestones.Num();++I)
                Row->AddSlot().AutoWidth().Padding(0,0,12,0)
                    [SNew(SBox).WidthOverride(210)[MilestoneCard(Milestones[I],I)]];
            Track->AddSlot().AutoHeight()[Row];
            Scroll->AddSlot()[Track];
        }
    }
    Root->AddSlot().FillHeight(1)[Scroll];
    return Root;
}
TSharedRef<SWidget> SIDTasksScreen::TaskCard(const FIDTaskEntry& T,int32 I){auto V=SNew(SVerticalBox)+SVerticalBox::Slot().AutoHeight()[SNew(SHorizontalBox)+SHorizontalBox::Slot().AutoWidth().Padding(0,0,8,0)[SNew(SIDUIIcon).Kind(EIDUIIcon::Check).Color(Cyan)]+SHorizontalBox::Slot().FillWidth(1)[SNew(STextBlock).Text(T.Title).ColorAndOpacity(Text)]]+SVerticalBox::Slot().AutoHeight().Padding(0,8)[SNew(SProgressBar).Percent(FMath::Clamp((float)T.Progress/FMath::Max(1,T.Goal),0.f,1.f))]+SVerticalBox::Slot().AutoHeight()[SNew(SHorizontalBox)+SHorizontalBox::Slot().FillWidth(1)[SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("%d/%d  ·  Thưởng %d CR · %d Core"),T.Progress,T.Goal,T.CreditsReward,T.CoreReward))).ColorAndOpacity(Muted)]]; if(T.bClaimed) V->AddSlot().AutoHeight().Padding(0,8)[SNew(STextBlock).Text(FText::FromString(TEXT("ĐÃ NHẬN"))).ColorAndOpacity(Cyan)]; if(T.Progress>=T.Goal&&!T.bClaimed) V->AddSlot().AutoHeight().HAlign(HAlign_Right).Padding(0,8,0,0)[SNew(SIDUIButton).Style(EIDUIButtonStyle::Primary).OnClicked(FSimpleDelegate::CreateLambda([this,I](){if(Tasks.IsValid())Tasks->ClaimTask(I);ChildSlot[Build()];}))[SNew(STextBlock).Text(FText::FromString(TEXT("NHẬN"))).ColorAndOpacity(Text)]]; return SNew(SBorder).BorderImage(B()).Padding(14)[V];}
TSharedRef<SWidget> SIDTasksScreen::MilestoneCard(const FIDCampaignMilestone& M,int32 I)
{
    const bool Ready=Tasks.IsValid()&&Tasks->GetCampaignScore()>=M.Score&&!M.bClaimed;
    auto V=SNew(SVerticalBox);
    V->AddSlot().AutoHeight().HAlign(HAlign_Center)
        [IDWithBadge(SNew(SIDUIIcon).Kind(EIDUIIcon::Flag).Color(Ready?Orange:Cyan),TAttribute<int32>(Ready?1:0))];
    V->AddSlot().AutoHeight().Padding(0,12)
        [SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("Mốc %d"),M.Score))).ColorAndOpacity(Text)];
    V->AddSlot().AutoHeight().Padding(0,0,0,12)
        [SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("%d CR · %d Core"),M.CreditsReward,M.CoreReward))).ColorAndOpacity(Muted)];
    V->AddSlot().AutoHeight()
        [SNew(SIDUIButton).IsEnabled(Ready).Style(Ready?EIDUIButtonStyle::Primary:EIDUIButtonStyle::Quiet)
            .OnClicked(FSimpleDelegate::CreateLambda([this,I](){if(Tasks.IsValid())Tasks->ClaimCampaignMilestone(I);ChildSlot[Build()];}))
            [SNew(STextBlock).Text(FText::FromString(M.bClaimed?TEXT("ĐÃ NHẬN"):Ready?TEXT("NHẬN"):TEXT("CHƯA ĐẠT"))).ColorAndOpacity(Text)]];
    return SNew(SBorder).BorderImage(B()).Padding(14)[V];
}
TSharedRef<SWidget> IDMakeTasksScreen(TWeakObjectPtr<UIDTasks> Tasks){return SNew(SIDTasksScreen).Tasks(Tasks);}
