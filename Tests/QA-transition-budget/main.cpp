#include "Magnetic/TransitionBudget.h"
#include <iostream>
using namespace magneto::magnetic;
int main(){
 int cases=0;
 for(unsigned limit:{1u,2u,8u})for(int duration:{882,960,1920,3840}){
  TransitionBudget s;std::array<int,8> initial{};s.reset(initial,duration,limit);
  for(unsigned j=0;j<8;j++)s.request(j,int(j+1));
  int seen[8]{},start[8]{},last[8]{},time=0;
  while(s.busy()&&time<duration*12){
   ++time;
   if(time==2){s.request(7,70);s.request(7,71);}
   if(time==3){s.request(0,55);s.request(0,56);}
   const unsigned mask=s.tick();unsigned running=0;
   for(unsigned j=0;j<8;j++){
    if(mask&(1u<<j)){if(last[j]&&time-last[j]<duration)return 1;if(!seen[j])start[j]=time;++seen[j];last[j]=time;}
    if(last[j]&&time-last[j]<duration)++running;
   }
   if(running>limit)return 2;
  }
  if(s.busy()||s.queued()||s.model(0)!=56||s.model(7)!=71)return 3;
  for(unsigned j=0;j<8;j++)if(!seen[j]||start[j]>duration*8+1)return 4;
  if(seen[0]!=2||seen[7]!=(limit==8?2:1))return 5;
  ++cases;
 }
 // Cancel a queued request before admission; do not start an unnecessary fade.
 TransitionBudget s;std::array<int,8> a{};s.reset(a,32,1);s.request(0,1);s.request(1,2);
 if(s.tick()!=1)return 6;s.request(1,0);for(int i=0;i<64;i++)if(s.tick())return 7;
 if(s.busy()||s.model(1)!=0)return 8;
 std::cout<<cases<<" bounded transition scheduler cases plus cancellation passed\n";
}
