#pragma once
#include "TapeChain.h"
#include <array>
namespace magneto::magnetic {
// Offline eight-slot serial rack, independent stereo state for every slot.
// Fixed configuration; no parallel paths, compensation, or plugin integration.
class TapeRack {
 std::array<std::array<TapeChain,2>,8> slots;
public:
 void prepare(double sr,const std::array<ChainConfig,8>& cfg){
  for(unsigned i=0;i<8;i++)for(unsigned ch=0;ch<2;ch++)slots[i][ch].prepare(sr,cfg[i],123u+i*7919u+ch*104729u);
 }
 void reset() noexcept {for(auto& slot:slots)for(auto& ch:slot)ch.reset();}
 std::array<float,2> process(float l,float r) noexcept{
  for(auto& slot:slots){l=slot[0].process(l);r=slot[1].process(r);}return {l,r};
 }
};
}
