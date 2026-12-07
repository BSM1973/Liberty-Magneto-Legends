#pragma once
#include <cmath>
namespace magneto::rack {
inline float processStage(float x,float in,float driveDb,float out,float mix,float active) noexcept {
 const float driven=x*in;
 // Preliminary memoryless soft saturation, not a magnetic recording model.
 const float amount=driveDb>0?driveDb/24.f:0.f;
 const float saturated=driven+amount*(std::tanh(driven)-driven);
 const float wet=saturated*out;
 return x+mix*active*(wet-x);
}
}
