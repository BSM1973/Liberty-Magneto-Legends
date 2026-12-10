#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <limits>
namespace magneto::magnetic {
// Audio-thread-owned, fixed-size scheduler. Never interrupts an active fade.
// Latest requests coalesce; round-robin admission prevents starvation.
class TransitionBudget {
 std::array<int,8> desired{},dispatched{};
 std::array<std::uint64_t,8> end{};
 std::uint64_t clock=0,nextScan=0,length=1;
 unsigned pending=0,cursor=0,limit=8;
public:
 void reset(const std::array<int,8>& models,int duration,unsigned maxConcurrent) noexcept {
  desired=dispatched=models;end.fill(0);clock=nextScan=0;pending=cursor=0;
  length=std::uint64_t(std::max(1,duration));limit=std::clamp(maxConcurrent,1u,8u);
 }
 void request(unsigned slot,int id) noexcept {
  if(slot>=8)return;id=std::clamp(id,0,79);if(desired[slot]==id)return;
  desired[slot]=id;const unsigned bit=1u<<slot;
  if(id==dispatched[slot])pending&=~bit;else pending|=bit;
  nextScan=0;
 }
 int model(unsigned slot) const noexcept{return dispatched[slot];}
 unsigned queued() const noexcept{return pending;}
 unsigned active() const noexcept{unsigned count=0;for(auto e:end)if(e>clock+1)++count;return count;}
 bool busy() const noexcept{return pending!=0||active()!=0;}
 unsigned tick() noexcept{
  ++clock;if(!pending||clock<nextScan)return 0;
  unsigned busyCount=0;for(auto e:end)if(e>clock)++busyCount;
  unsigned admitted=0;const unsigned first=cursor;
  for(unsigned k=0;k<8&&busyCount<limit;k++){
   const unsigned j=(first+k)%8,bit=1u<<j;
   if((pending&bit)&&end[j]<=clock){
    dispatched[j]=desired[j];end[j]=clock+length;pending&=~bit;admitted|=bit;
    ++busyCount;cursor=(j+1)%8;
   }
  }
  if(pending){nextScan=std::numeric_limits<std::uint64_t>::max();for(auto e:end)if(e>clock)nextScan=std::min(nextScan,e);}
  else nextScan=0;
  return admitted;
 }
};
}
