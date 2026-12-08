#pragma once
#include <array>
#include <cmath>
#include <algorithm>
namespace magneto::advisor {
struct Advice{bool valid=false;float rmsDb=-120,crest=0;std::array<float,3> drive{};};
inline Advice analyze(float rms,float crest,int goal) noexcept{
 Advice a{};if(!std::isfinite(rms)||!std::isfinite(crest)||rms<.001f)return a;
 a.valid=true;a.rmsDb=20.f*std::log10(rms);a.crest=std::max(0.f,crest);
 float base=goal==1?4.f:goal==2?10.f:7.f;
 if(a.rmsDb>-15)base-=3;if(a.crest>12)base-=2;
 a.drive={std::clamp(base*.5f,0.f,24.f),std::clamp(base,0.f,24.f),std::clamp(base*1.6f,0.f,24.f)};return a;
}
}
