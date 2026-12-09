#pragma once
#include <algorithm>
#include <cmath>
namespace IDMatchRules {
struct CaptureState { float Progress; int Owner; };
inline CaptureState Capture(float Progress,int Owner,int Blue,int Red,float Step){
 if((Blue>0)==(Red>0)) return {Progress,Owner};
 float Next=std::clamp(Progress+(Blue>0?-Step:Step),-1.f,1.f);
 // Decimal capture steps otherwise need an extra second due to float rounding.
 if(std::abs(Next)<.000001f) Next=0.f;
 if(std::abs(Next-1.f)<.000001f) Next=1.f;
 if(std::abs(Next+1.f)<.000001f) Next=-1.f;
 // Ownership is lost when capture crosses the midpoint, even if a tick skips zero.
 if((Progress<0 && Next>=0)||(Progress>0 && Next<=0)) Owner=-1;
 if(Next<=-1.f) Owner=0; if(Next>=1.f) Owner=1;
 return {Next,Owner};
}
// A contested beacon keeps its owner but earns no hold-time points.
inline bool BeaconScores(int Owner,bool Contested){ return Owner>=0 && Owner<=1 && !Contested; }
inline int HeldScore(int Score,int HeldBeacons,int RemainingSeconds){ return Score+(RemainingSeconds>0?std::max(0,HeldBeacons):0); }
inline int Winner(int Blue,int Red){ return Blue==Red?-1:(Blue>Red?0:1); }
inline int DrainTickets(int Tickets,int EnemyBeacons){ return std::max(0,Tickets-std::max(0,EnemyBeacons)*2); }
}
