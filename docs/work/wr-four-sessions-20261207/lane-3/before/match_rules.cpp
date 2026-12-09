#include "../Source/IronDawn/IDMatchRules.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace IDMatchRules;
 auto P=Capture(0.f,-1,1,0,.2f); assert(P.Owner==-1 && P.Progress<0);
 for(int I=0;I<5;++I) P=Capture(P.Progress,P.Owner,1,0,.2f);
 assert(P.Owner==0 && P.Progress==-1.f);
 auto Contested=Capture(P.Progress,P.Owner,1,1,.2f); assert(Contested.Owner==0 && Contested.Progress==-1.f);
 auto Neutral=Capture(-.1f,0,0,1,.2f); assert(Neutral.Owner==-1);
 assert(Winner(0,0)==-1); assert(Winner(100,0)==0); assert(Winner(0,100)==1);
 assert(DrainTickets(3,2)==0); assert(DrainTickets(100,0)==100);
 assert(!Capture(0,-1,0,0,.2f).Progress);
 assert(HeldScore(0,3,600)==3);
 assert(HeldScore(7,0,599)==7);
 assert(HeldScore(7,5,0)==7);
 assert(HeldScore(7,5,-1)==7);
 assert(BeaconScores(0,false));
 assert(!BeaconScores(0,true));
 assert(!BeaconScores(-1,false));
 auto Flip=Capture(-1.f,0,0,1,.2f);
 for(int I=0;I<9;++I) Flip=Capture(Flip.Progress,Flip.Owner,0,1,.2f);
 assert(Flip.Owner==1 && Flip.Progress==1.f);
 std::cout<<"Match rules: capture, contest, neutralization, tickets, timed holding, contest scoring, draws passed\n";
}
