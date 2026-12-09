#pragma once
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstddef>
namespace magneto::magnetic {
// Fractional delay research. prepare allocates; process does not.
// Zero depths retain a fixed delay, not a zero-latency bypass.
class WowFlutter {
 std::vector<float> line;
 std::size_t write=0;double sr=48000,wowPhase=0,flutterPhase=0;
 static constexpr double tau=6.283185307179586;
public:
 void prepare(double rate){sr=std::clamp(std::isfinite(rate)?rate:48000.,8000.,384000.);line.assign(std::size_t(std::ceil(sr*.012))+4,0);write=0;wowPhase=flutterPhase=0;}
 void reset() noexcept {std::fill(line.begin(),line.end(),0);write=0;wowPhase=flutterPhase=0;}
 float process(float x,float wowMs,float flutterMs) noexcept {
  if(line.empty())return x;
  if(!std::isfinite(x))x=0;
  const double w=std::clamp(std::isfinite(wowMs)?double(wowMs):0.,0.,2.);
  const double f=std::clamp(std::isfinite(flutterMs)?double(flutterMs):0.,0.,.5);
  double delay=sr*.001*(4+w*std::sin(wowPhase)+f*std::sin(flutterPhase));
  line[write]=x;auto whole=std::size_t(std::floor(delay));float frac=float(delay-whole);
  auto a=(write+line.size()-whole)%line.size(),b=(a+line.size()-1)%line.size();
  float y=line[a]+frac*(line[b]-line[a]);write=(write+1)%line.size();
  wowPhase+=tau*.5/sr;flutterPhase+=tau*7/sr;if(wowPhase>=tau)wowPhase-=tau;if(flutterPhase>=tau)flutterPhase-=tau;
  return y;
 }
};
}
