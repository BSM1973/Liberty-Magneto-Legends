#pragma once
#include "Hysteresis.h"
#include <array>
#include <algorithm>
#include <cmath>
namespace magneto::magnetic {
// Dimensionless research profiles, not measured commercial tape formulations.
struct TapeProfile{float fieldScale,strength,outputTrim;};
inline constexpr std::array<TapeProfile,5> tapeProfiles{{
 {.65f,.35f,1.f},{.85f,.55f,.98f},{1.f,.7f,.96f},{1.15f,.85f,.94f},{1.35f,1.f,.92f}
}};
class TapeFormulation {
 Hysteresis medium;
 TapeProfile profile=tapeProfiles[2];
public:
 void prepare(int id) noexcept {profile=tapeProfiles[std::clamp(id,0,4)];reset();}
 void reset() noexcept {medium.reset();}
 float process(float input,float amount) noexcept {
  if(!std::isfinite(input))input=0;
  if(!std::isfinite(amount))amount=0;
  amount=std::clamp(amount,0.f,1.f);
  // Field mapping intentionally normalized, with distinct dry bypass.
  float wet=medium.process(input*profile.fieldScale,profile.strength)*profile.outputTrim;
  return amount==0?input:input+amount*(wet-input);
 }
};
}
