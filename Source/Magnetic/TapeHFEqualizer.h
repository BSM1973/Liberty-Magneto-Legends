#pragma once
#include <cmath>
#include <algorithm>
namespace magneto::magnetic {
// High-frequency time-constant component ONLY, not complete tape replay EQ.
// Bilinear first-order ratio (1+s*tauZero)/(1+s*tauPole), matched at DC.
enum class HFStandard {nab,iec15,iec7};
inline constexpr double hfTau(HFStandard s) noexcept {return (s==HFStandard::nab?50.:s==HFStandard::iec15?35.:70.)*1.e-6;}
class TapeHFEqualizer {
 double b0=1,b1=0,a1=0,z=0;
 bool identity=true;
public:
 void prepare(double rate,HFStandard source,HFStandard target) noexcept {
  rate=std::clamp(std::isfinite(rate)?rate:48000.,8000.,384000.);
  const double pole=2*rate*hfTau(target),zero=2*rate*hfTau(source);
  identity=source==target;z=0;b0=(1+zero)/(1+pole);b1=(1-zero)/(1+pole);a1=(1-pole)/(1+pole);
 }
 void reset() noexcept {z=0;}
 float process(float x) noexcept {if(!std::isfinite(x))return 0;if(identity)return x;double y=b0*x+z;z=b1*x-a1*y;if(std::abs(z)<1.e-25)z=0;return float(y);}
};
}
