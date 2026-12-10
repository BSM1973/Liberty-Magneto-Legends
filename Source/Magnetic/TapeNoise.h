#pragma once
#include <cstdint>
#include <algorithm>
#include <cmath>
namespace magneto::magnetic {
class TapeNoise {
 uint32_t state=1,initial=1; double alpha=0,variance=1,low=0;
public:
 void prepare(double sr,uint32_t seed,double cutoff=1500) noexcept {
  sr=std::clamp(std::isfinite(sr)?sr:48000.,8000.,384000.);
  cutoff=std::clamp(std::isfinite(cutoff)?cutoff:1500.,0.,sr*.45);
  alpha=cutoff>0?std::exp(-6.283185307179586*cutoff/sr):0;
  variance=cutoff>0?std::sqrt((1+alpha)/2):1;
  reseed(seed);
 }
 void reseed(uint32_t seed) noexcept {initial=seed?seed:1;reset();}
 void reset() noexcept {state=initial;low=0;}
 float process(float gain) noexcept {
  state^=state<<13;state^=state>>17;state^=state<<5;
  double x=(double(state)/4294967296.*2-1)*1.7320508075688772,y=x;
  if(alpha>0){y=(x-low)*variance;low=alpha*low+(1-alpha)*x;}
  if(!std::isfinite(gain)||gain<=0)return 0;
  return float(y*std::min(gain,1.f));
 }
};
}
