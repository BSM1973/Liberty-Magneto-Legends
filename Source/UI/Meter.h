#pragma once
#include <cmath>
#include <algorithm>
namespace magneto::meter {
inline float follow(float current,float target,double seconds) noexcept {
 if(!std::isfinite(current)||current<0)current=0;
 if(!std::isfinite(target)||target<0)target=0;
 if(!std::isfinite(seconds)||seconds<=0)return current;
 const double tau=target>current?.3/4.605170186:.3/4.605170186;
 return target+(current-target)*float(std::exp(-seconds/tau));
}
inline float vuDb(float rms) noexcept {
 if(!std::isfinite(rms)||rms<=0)return -60.f;
 return std::max(-60.f,20.f*std::log10(rms)+18.f);
}
inline float scale(float db) noexcept {
 constexpr float levels[]={-20,-10,-7,-5,-3,-2,-1,0,1,2,3};
 if(db<=levels[0])return 0;
 for(int i=1;i<11;i++)if(db<=levels[i])return (float(i-1)+(db-levels[i-1])/(levels[i]-levels[i-1]))/10.f;
 return 1;
}
}
