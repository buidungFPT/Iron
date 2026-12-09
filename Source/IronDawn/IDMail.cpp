#include "IDMail.h"
#include "Kismet/GameplayStatics.h"
#include "IDProgression.h"
void UIDMail::Initialize(FSubsystemCollectionBase&) { if (auto* S=Cast<UIDMailSave>(UGameplayStatics::LoadGameFromSlot(Slot,0))) { Messages=S->Messages; return; } FIDMailMessage M; M.Id=TEXT("welcome"); M.Subject=TEXT("Chào mừng đến IronDawn"); M.Body=TEXT("Chúc bạn chiến thắng trong những trận đầu tiên."); M.Credits=250; Messages.Add(M); Save(); }
int32 UIDMail::GetUnreadCount() const { int32 N=0; for(const auto& M:Messages) N+=!M.bRead; return N; }
bool UIDMail::MarkRead(const FString& Id){ for(auto& M:Messages) if(M.Id==Id){M.bRead=true;Save();return true;} return false; }
bool UIDMail::Claim(const FString& Id){ for(auto& M:Messages) if(M.Id==Id && !M.bClaimed){ if(auto* GI=GetGameInstance()){ if(auto* P=GI->GetSubsystem<UIDProgression>()){ P->AwardMatch(false,0); M.bClaimed=true; M.bRead=true; Save(); return true; } } } return false; }
void UIDMail::Save(){ auto* S=NewObject<UIDMailSave>(this); S->Messages=Messages; UGameplayStatics::SaveGameToSlot(S,Slot,0); }
