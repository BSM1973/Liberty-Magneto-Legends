#pragma once
#include "StereoTape.h"
#include <array>
#include <algorithm>
namespace magneto::magnetic {
// Fixed configuration research rack. Each slot belongs to exactly one path.
// Route/factor changes require prepare outside the audio callback.
class AlignedRack {
 using Frame=std::array<float,2>;
 struct Delay {
  std::array<Frame,384> data{};unsigned pos=0,length=0;
  void prepare(int n) noexcept {length=unsigned(std::clamp(n,0,384));reset();}
  void reset() noexcept {data.fill(Frame{});pos=0;}
  Frame process(Frame v) noexcept {if(!length)return v;auto y=data[pos];data[pos]=v;if(++pos==length)pos=0;return y;}
 };
 std::array<StereoTape,8> slots;
 Delay alignA,alignB,alignDry;
 bool parallel=false;int delay=0;float balance=.5f,wet=1;
public:
 void prepare(double sr,const std::array<StereoConfig,8>& cfg,bool par,float bal=.5f,float mix=1){
  parallel=par;balance=std::clamp(std::isfinite(bal)?bal:.5f,0.f,1.f);wet=std::clamp(std::isfinite(mix)?mix:1.f,0.f,1.f);
  int a=0,b=0;for(int i=0;i<8;i++){slots[i].prepare(sr,cfg[i],123u+unsigned(i)*104729u);(i<4?a:b)+=slots[i].latency();}
  delay=par?std::max(a,b):a+b;alignA.prepare(par?delay-a:0);alignB.prepare(par?delay-b:0);alignDry.prepare(delay);
 }
 int latency() const noexcept {return delay;}
 void reset() noexcept {for(auto& x:slots)x.reset();alignA.reset();alignB.reset();alignDry.reset();}
 Frame process(float l,float r) noexcept {
  Frame x{std::isfinite(l)?l:0.f,std::isfinite(r)?r:0.f},a=x,b=x;
  auto dry=alignDry.process(x);
  for(int i=0;i<4;i++)a=slots[i].process(a[0],a[1]);
  if(!parallel)b=a;
  for(int i=4;i<8;i++)b=slots[i].process(b[0],b[1]);
  if(parallel){a=alignA.process(a);b=alignB.process(b);for(int ch=0;ch<2;ch++)b[ch]=a[ch]+balance*(b[ch]-a[ch]);}
  for(int ch=0;ch<2;ch++)b[ch]=wet==0?dry[ch]:dry[ch]+wet*(b[ch]-dry[ch]);
  return b;
 }
};
}
