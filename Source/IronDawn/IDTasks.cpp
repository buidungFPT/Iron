#include "IDTasks.h"
#include "Kismet/GameplayStatics.h"

void UIDTasks::Initialize(FSubsystemCollectionBase& C){ Super::Initialize(C); TimeSource=[](){return FDateTime::UtcNow();}; Load(); }
void UIDTasks::Deinitialize(){ Save(); Super::Deinitialize(); }
void UIDTasks::SetTimeSource(TFunction<FDateTime()> Source){ TimeSource=MoveTemp(Source); }
void UIDTasks::BuildDefaults(){
 Tasks.Reset();
 auto Add=[this](const TCHAR* Id,const TCHAR* Title,int32 Goal,int32 Cr,int32 Core){ FIDTaskEntry E; E.Id=Id; E.Title=FText::FromString(Title); E.Goal=Goal; E.CreditsReward=Cr; E.CoreReward=Core; Tasks.Add(E); };
 Add(TEXT("win"),TEXT("Thắng 1 trận"),1,300,0); Add(TEXT("kills"),TEXT("Hạ 5 robot"),5,250,1); Add(TEXT("matches"),TEXT("Chơi 3 trận"),3,400,0);
 Milestones.Reset(); for(int32 I=0;I<5;++I){ FIDCampaignMilestone M; M.Score=(I+1)*10; M.CreditsReward=250+I*150; M.CoreReward=I==4?3:0; Milestones.Add(M); }
 CampaignScore=0; CampaignEndUtc=DayUtc+FTimespan::FromDays(28);
}
void UIDTasks::ResetDaily(FDateTime Day){ DayUtc=FDateTime(Day.GetYear(),Day.GetMonth(),Day.GetDay()); BuildDefaults(); Save(); }
void UIDTasks::Load(){ UIDTasksSave* D=Cast<UIDTasksSave>(UGameplayStatics::LoadGameFromSlot(SaveSlotName,0)); const FDateTime Now=TimeSource?TimeSource():FDateTime::UtcNow(); if(!D){ ResetDaily(Now); return; } DayUtc=D->DayUtc; Tasks=D->Tasks; Milestones=D->Milestones; CampaignScore=D->CampaignScore; CampaignEndUtc=D->CampaignEndUtc; if(DayUtc.GetDate()!=Now.GetDate()) ResetDaily(Now); }
void UIDTasks::Save(){ UIDTasksSave* D=NewObject<UIDTasksSave>(); D->DayUtc=DayUtc; D->Tasks=Tasks; D->Milestones=Milestones; D->CampaignScore=CampaignScore; D->CampaignEndUtc=CampaignEndUtc; UGameplayStatics::SaveGameToSlot(D,SaveSlotName,0); }
void UIDTasks::ResetForTests(){ ResetDaily(TimeSource?TimeSource():FDateTime::UtcNow()); }
int32 UIDTasks::GetClaimableCount() const { int32 N=0; for(const auto& E:Tasks) if(!E.bClaimed&&E.Progress>=E.Goal) ++N; for(const auto& M:Milestones) if(!M.bClaimed&&CampaignScore>=M.Score) ++N; return N; }
bool UIDTasks::OnMatchAwarded(bool bWon,int32 Kills){ if(Tasks.Num()<3) return false; const int32 K=FMath::Clamp(Kills,0,100); Tasks[0].Progress=FMath::Min(Tasks[0].Goal,Tasks[0].Progress+(bWon?1:0)); Tasks[1].Progress=FMath::Min(Tasks[1].Goal,Tasks[1].Progress+K); Tasks[2].Progress=FMath::Min(Tasks[2].Goal,Tasks[2].Progress+1); CampaignScore=FMath::Min(100000,CampaignScore+(bWon?10:3)+K); Save(); return true; }
bool UIDTasks::ClaimTask(int32 Index){ if(!Tasks.IsValidIndex(Index)||Tasks[Index].bClaimed||Tasks[Index].Progress<Tasks[Index].Goal) return false; Tasks[Index].bClaimed=true; Save(); return true; }
bool UIDTasks::ClaimCampaignMilestone(int32 Index){ if(!Milestones.IsValidIndex(Index)||Milestones[Index].bClaimed||CampaignScore<Milestones[Index].Score) return false; Milestones[Index].bClaimed=true; Save(); return true; }
