#pragma once
#include "Magnetic/MechanicalPersonality.h"
#include <vector>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
namespace magneto::magnetic {
// Standalone aligned stereo delay experiment. Integer base latency, independent
// channel history, shared phase, constant configuration. No heap work in process.
class AlignedWowReference {
 using Frame=std::array<float,2>;
 std::vector<Frame> line;
 std::size_t pos=0;int base=0;double sr=48000,wow=0,flutter=0,wp=0,fp=0;
 float wet=1;static constexpr double tau=6.283185307179586;
public:
 void prepare(double rate,double wowMs,double flutterMs,float mix,bool reserveMaximum=false){
  sr=std::clamp(std::isfinite(rate)?rate:48000.,8000.,384000.);
  wow=std::clamp(std::isfinite(wowMs)?wowMs:0.,0.,2.)*sr*.001;
  flutter=std::clamp(std::isfinite(flutterMs)?flutterMs:0.,0.,.5)*sr*.001;
  wet=std::clamp(std::isfinite(mix)?mix:0.f,0.f,1.f);
  base=int(std::ceil(sr*.004));line.assign(std::size_t(std::ceil(base+(reserveMaximum?sr*.0025:wow+flutter)))+3,Frame{});reset();
 }
 int latency() const noexcept{return base;}
 void reset() noexcept{std::fill(line.begin(),line.end(),Frame{});pos=0;wp=fp=0;}
 Frame process(float l,float r) noexcept{return process(l,r,wet);}
 Frame process(float l,float r,float mix) noexcept{return processWithSamples(l,r,mix,wow,flutter,.5,7.);}
 Frame processProfile(float l,float r,float mix,MechanicalProfile profile) noexcept{
  const double maxDepth=std::max(0.,double(line.size())-base-3.);
  const double w=std::clamp(std::isfinite(profile.wowMs)?profile.wowMs:0.,0.,2.)*sr*.001,f=std::clamp(std::isfinite(profile.flutterMs)?profile.flutterMs:0.,0.,.5)*sr*.001;
  const double scale=w+f>maxDepth&&w+f>0?maxDepth/(w+f):1.;
  return processWithSamples(l,r,mix,w*scale,f*scale,std::clamp(std::isfinite(profile.wowHz)?profile.wowHz:.5,.05,5.),std::clamp(std::isfinite(profile.flutterHz)?profile.flutterHz:7.,1.,30.));
 }
private:
 Frame processWithSamples(float l,float r,float mix,double wowSamples,double flutterSamples,double wowHz,double flutterHz) noexcept{
  const float blend=std::clamp(std::isfinite(mix)?mix:0.f,0.f,1.f);
  Frame in{std::isfinite(l)?l:0.f,std::isfinite(r)?r:0.f};if(line.empty())return in;
  line[pos]=in;
  const auto dry=line[(pos+line.size()-std::size_t(base))%line.size()];
  const double delay=base+wowSamples*std::sin(wp)+flutterSamples*std::sin(fp);
  const auto n=std::size_t(std::floor(delay));const float f=float(delay-n);
  const auto a=line[(pos+line.size()-n)%line.size()],b=line[(pos+line.size()-n-1)%line.size()];
  Frame out{};for(int ch=0;ch<2;ch++){float v=a[ch]+f*(b[ch]-a[ch]);out[ch]=blend==0?dry[ch]:dry[ch]+blend*(v-dry[ch]);}
  if(++pos==line.size())pos=0;
  wp+=tau*wowHz/sr;fp+=tau*flutterHz/sr;if(wp>=tau)wp-=tau;if(fp>=tau)fp-=tau;
  return out;
 }
};
}
