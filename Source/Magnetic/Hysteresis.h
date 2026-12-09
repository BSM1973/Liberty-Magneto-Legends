#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace magneto::magnetic {
// Experimental scalar, rate-independent hysteresis: weighted play operators.
// Normalised signal domain, not a measured tape/head or bias model.
class Hysteresis final {
public:
 void reset() noexcept { memory.fill(0.f); last=0.f; }
 float process(float input,float strength=1.f) noexcept {
  if(!std::isfinite(input))return last;
  if(!std::isfinite(strength))strength=0.f;
  const float x=std::clamp(input,-1.f,1.f);
  const float blend=std::clamp(strength,0.f,1.f);
  float y=.30f*x;
  for(std::size_t i=0;i<radii.size();++i){
   const float r=radii[i];
   memory[i]=std::clamp(memory[i],x-r,x+r);
   y+=weights[i]*memory[i]/(1.f-r);
  }
  last=std::clamp(x+blend*(y-x),-1.f,1.f);
  return last;
 }
private:
 inline static constexpr std::array<float,5> radii{.025f,.075f,.15f,.27f,.40f};
 inline static constexpr std::array<float,5> weights{.10f,.14f,.18f,.16f,.12f};
 std::array<float,5> memory{};
 float last=0.f;
};
}
