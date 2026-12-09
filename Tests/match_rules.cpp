#include "../Source/IronDawn/IDMatchRules.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace IDMatchRules;
 assert(BeaconSpawnAllowed(true,0,0,true));
 assert(!BeaconSpawnAllowed(true,0,1,false));
 assert(!BeaconSpawnAllowed(false,0,0,false));
 assert(Resolve(Mode::TimedHold,0,9,8,100,0,true,true)==0);
 assert(Resolve(Mode::TeamDeathmatch,0,2,2,100,0,true,true)==-1);
 assert(Resolve(Mode::Domination,10,0,0,0,100,true,true)==1);
 assert(Resolve(Mode::BeaconRush,10,0,0,0,0,true,true)==-1);
 assert(Resolve(Mode::Domination,10,0,0,100,100,false,true)==1);
 assert(Resolve(Mode::Domination,10,0,0,100,100,true,true)==-2);
 assert(!CanDeploy(0, true, false, false, 100, false));
 assert(!CanDeploy(5, false, false, false, 99, false));
 assert(CanDeploy(5, false, false, false, 100, false));
 assert(!CanDeploy(6, false, false, false, 100, false));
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
