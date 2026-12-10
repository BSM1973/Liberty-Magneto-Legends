#pragma once
#include <cmath>
namespace magneto::rack {
inline float processStage(float x,float in,float driveDb,float out,float mix,float active) noexcept {
 // Stateless legacy path: no hidden state to advance when contribution is zero.
 if(mix==0.f||active==0.f)return x;
 const float driven=x*in;
 // Preliminary memoryless soft saturation, not a magnetic recording model.
 const float amount=driveDb>0?driveDb/24.f:0.f;
 const float saturated=amount==0.f?driven:driven+amount*(std::tanh(driven)-driven);
 const float wet=saturated*out;
 return x+mix*active*(wet-x);
}
}
