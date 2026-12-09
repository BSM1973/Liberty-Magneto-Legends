#pragma once
#include <array>
namespace magneto::presets {
inline constexpr int first=6,count=400,last=first+count-1;
inline constexpr std::array<const char*,5> styles{{"Subtle","Warm","Dense","Parallel","Texture"}};
struct Entry{int model,style;float input,drive,output,mix;};
inline constexpr Entry entry(int index) noexcept {
 int m=index/5,k=index%5;
 constexpr float gain[]{0,1.5f,3,2,4},drive[]{2,6,12,10,19},out[]{0,-1,-2,-1,-3},mix[]{100,85,100,35,60};
 // Small deterministic level variations, not measured machine-specific DSP.
 return {m,k,gain[k]+float(m%8)*.1f,drive[k]+float(m/8)*.2f,out[k],mix[k]};
}
}
