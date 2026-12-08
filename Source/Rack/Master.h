#pragma once
#include <algorithm>
namespace magneto::rack {
inline float routeBlend(float serial,float a,float b,float blend) noexcept {return serial+blend*(.5f*(a+b)-serial);}
inline float advancedRoute(float serial,float a,float b,float dry,float topology,float balance,float direct) noexcept {float p=.5f*(std::clamp(balance,-1.f,1.f)+1.f);float wet=serial+topology*((a*(1-p)+b*p)-serial);return wet+std::clamp(direct,0.f,1.f)*(dry-wet);}
inline float sampleProtect(float x,float enabled) noexcept {return x+enabled*(std::clamp(x,-1.f,1.f)-x);}
}
