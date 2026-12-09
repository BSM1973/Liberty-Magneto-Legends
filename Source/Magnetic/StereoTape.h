#pragma once
#include "TapeFormulation.h"
#include "TapeNoise.h"
#include "HeadBump.h"
#include "TapeHFEqualizer.h"
#include "Oversampler.h"
#include <array>
#include <cstdint>
namespace magneto::magnetic {
// Fixed configuration stereo experiment. Separate path memories for each channel.
// No wow/flutter in this candidate: its fractional baseline needs separate alignment.
struct StereoConfig {int formulation=2,factor=1;float amount=0,mix=1,headGain=0,noiseRms=0,headHz=80,headQ=1;HFStandard source=HFStandard::nab,target=HFStandard::nab;};
class StereoTape {
 struct Channel {
  TapeFormulation tape;TapeNoise noise;HeadBump head;TapeHFEqualizer eq;Oversampler os;
  std::array<float,48> dry{};unsigned pos=0;
  void reset() noexcept{tape.reset();noise.reset();head.reset();eq.reset();os.reset();dry.fill(0);pos=0;}
  float process(float x,const StereoConfig& c) noexcept{
   if(!std::isfinite(x))x=0;
   float aligned=x;
   if(os.latency()){aligned=dry[pos];dry[pos]=x;pos=(pos+1)%dry.size();}
   float y=os.process(x,[&](float v){return tape.process(v,c.amount);});
   y=eq.process(head.process(y))+noise.process(c.noiseRms);
   return c.mix==0?aligned:aligned+c.mix*(y-aligned);
  }
 };
 std::array<Channel,2> channels;StereoConfig cfg{};
public:
 void prepare(double sr,StereoConfig c,uint32_t seed=123){cfg=c;cfg.mix=std::clamp(std::isfinite(c.mix)?c.mix:0.f,0.f,1.f);
  for(unsigned i=0;i<2;++i){auto& ch=channels[i];ch.tape.prepare(c.formulation);ch.noise.prepare(sr,seed+i*7919u);ch.head.prepare(sr,c.headHz,c.headGain,c.headQ);ch.eq.prepare(sr,c.source,c.target);ch.os.prepare(c.factor);ch.reset();}
 }
 void reset() noexcept{for(auto& ch:channels)ch.reset();}
 int latency() const noexcept{return channels[0].os.latency();}
 std::array<float,2> process(float l,float r) noexcept{return {channels[0].process(l,cfg),channels[1].process(r,cfg)};}
};
}
