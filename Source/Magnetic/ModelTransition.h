#pragma once
#include "ExperimentalStage.h"
#include <array>
namespace magneto::magnetic {
// Two preallocated engines; finish current crossfade before accepting the latest
// requested model. No allocation, locks, or coefficient reset of the audible engine.
class ModelTransition {
 std::array<ExperimentalStage,2> engines;
 int current=0,model=0,target=0,requested=0,elapsed=0,length=1;
 bool fading=false;
 double rate=48000;uint32_t seed=123;
 const PreparedStageBank* bank=nullptr;
 void prepareEngine(int index,int id) noexcept{if(bank)engines[index].prepareCached((*bank)[size_t(id)],seed);else engines[index].prepare(rate,id,seed);}
public:
 void setPreparedBank(const PreparedStageBank* prepared) noexcept{bank=prepared;}
 void configureOversampling(int factor){for(auto& engine:engines)engine.configureOversampling(factor);}
 void prepare(double sr,int id,uint32_t s=123u) noexcept {
  rate=std::clamp(std::isfinite(sr)?sr:48000.,8000.,384000.);
  seed=s;length=std::max(2,int(std::ceil(rate*.02)));
  current=0;model=target=requested=std::clamp(id,0,79);elapsed=0;fading=false;
  prepareEngine(0,model);
 }
 void request(int id) noexcept {requested=std::clamp(id,0,79);}
 int activeModel() const noexcept{return model;}
 bool transitioning() const noexcept{return fading;}
 int transitionSamples() const noexcept{return length;}
 float process(float x,float in,float drive,float out,float mix,float active,float noiseMix=0.f) noexcept {
  if(!fading&&requested!=model){target=requested;prepareEngine(1-current,target);elapsed=0;fading=true;}
  const float a=engines[current].process(x,in,drive,out,mix,active,noiseMix);
  if(!fading)return a;
  const float b=engines[1-current].process(x,in,drive,out,mix,active,noiseMix);
  const float t=float(elapsed)/float(length-1);
  // Smoothstep: exact endpoints and zero slope at each end.
  const float w=t*t*(3.f-2.f*t);
  const float y=elapsed==0?a:elapsed==length-1?b:a+w*(b-a);
  if(++elapsed==length){current=1-current;model=target;fading=false;elapsed=0;}
  return y;
 }
};
}
