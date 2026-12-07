#pragma once
#include <algorithm>
namespace magneto::rack {
inline float routeBlend(float serial,float a,float b,float blend) noexcept {return serial+blend*(.5f*(a+b)-serial);}
inline float sampleProtect(float x,float enabled) noexcept {return x+enabled*(std::clamp(x,-1.f,1.f)-x);}
}
