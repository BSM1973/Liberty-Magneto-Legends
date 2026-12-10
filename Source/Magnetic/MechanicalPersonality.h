#pragma once
#include <array>
#include <algorithm>
namespace magneto::magnetic {
// Original creative transport recipes, not measurements of historical hardware.
struct MechanicalProfile {double wowMs,flutterMs,wowHz,flutterHz;};
inline constexpr MechanicalProfile standardTransport{.35,.08,.5,7.};
inline constexpr std::array<MechanicalProfile,10> mechanicalFamilies{{
 {.07,.015,.35,5.5},{.035,.010,.25,6.0},{.22,.055,.65,6.8},
 {.18,.045,.55,7.5},{.13,.035,.45,8.0},{.28,.070,.80,9.0},
 {.55,.140,1.10,12.0},{.75,.180,.95,10.5},{.92,.230,1.35,14.0},{1.25,.300,1.65,17.0}
}};
inline constexpr MechanicalProfile mechanicalProfile(int id,int speed) noexcept {
 id=std::clamp(id,0,79);speed=std::clamp(speed,0,6);
 auto p=mechanicalFamilies[unsigned(id/8)];const double v=id%8;
 constexpr double depthScale[]{1.6,1.4,1.2,1.0,.8,.65,.5};
 constexpr double rateScale[]{.65,.75,.9,1.,1.15,1.3,1.45};
 p.wowMs=std::min(2.,(p.wowMs+v*.009)*depthScale[speed]);
 p.flutterMs=std::min(.5,(p.flutterMs+v*.003)*depthScale[speed]);
 p.wowHz=(p.wowHz+v*.017)*rateScale[speed];p.flutterHz=(p.flutterHz+v*.13)*rateScale[speed];
 return p;
}
struct MechanicalAccumulator {
 MechanicalProfile sum{0,0,0,0};double total=0;
 void add(MechanicalProfile p,double weight) noexcept{
  weight=std::clamp(weight,0.,1.);sum.wowMs+=p.wowMs*weight;sum.flutterMs+=p.flutterMs*weight;sum.wowHz+=p.wowHz*weight;sum.flutterHz+=p.flutterHz*weight;total+=weight;
 }
 MechanicalProfile result() const noexcept{
  if(total<=0)return {0,0,standardTransport.wowHz,standardTransport.flutterHz};
  const double depthNorm=std::max(1.,total);
  return {sum.wowMs/depthNorm,sum.flutterMs/depthNorm,sum.wowHz/total,sum.flutterHz/total};
 }
};
}
