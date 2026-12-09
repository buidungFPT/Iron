#include "IDRanking.h"
void UIDRanking::OnMatchAwarded(bool bWon,int32 Kills){Trophies=FMath::Max(0,Trophies+(bWon?20:-10)+FMath::Clamp(Kills,0,20)); Board.Empty(); FIDRankEntry E; E.Name=TEXT("Bạn"); E.Trophies=Trophies; Board.Add(E);}
FString UIDRanking::GetRankName() const { return Trophies>=1000?TEXT("Vệ binh Tinh Vân"):Trophies>=500?TEXT("Kỵ binh Quỹ đạo"):Trophies>=200?TEXT("Chiến binh Tia Sáng"):TEXT("Tân binh Sắt"); }
