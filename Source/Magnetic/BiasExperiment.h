#pragma once
#include "Hysteresis.h"
#include <algorithm>
#include <cmath>
namespace magneto::magnetic {
// Normalized research experiment: carrier excitation of a scalar hysteresis model.
// 16 substeps, two carrier cycles per held input sample. Boxcar readout is
// NOT a production anti-alias filter or calibrated high-frequency bias model.
class BiasExperiment {
 Hysteresis medium;
public:
 void reset() noexcept {medium.reset();}
 float process(float input,float bias,float strength=1.f) noexcept {
  if(!std::isfinite(input))input=0;
  if(!std::isfinite(bias))bias=0;
  if(!std::isfinite(strength))strength=0;
  const float x=std::clamp(input,-1.f,1.f),a=std::clamp(bias,0.f,.6f);
  if(a==0)return medium.process(x,strength);
  constexpr float carrier[]={.38268343f,.92387953f,.92387953f,.38268343f,-.38268343f,-.92387953f,-.92387953f,-.38268343f};
  float sum=0;
  for(int j=0;j<16;++j)sum+=medium.process(x+a*carrier[j%8],strength);
  return sum/16.f;
 }
};
}
