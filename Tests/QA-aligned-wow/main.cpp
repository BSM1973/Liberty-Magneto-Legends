#include "Magnetic/AlignedWowFlutter.h"
#include <iostream>
#include <cmath>
#include <initializer_list>
using namespace magneto::magnetic;
int main(){constexpr double pi=3.14159265358979323846;int cases=0;
 for(int sr:{44100,48000,96000,192000}){
  for(float mix:{0.f,.5f,1.f}){
   AlignedWowFlutter a;a.prepare(sr,0,0,mix);int d=int(std::ceil(sr*.004));if(a.latency()!=d)return 1;
   for(int i=0;i<d+100;i++){auto y=a.process(i==0?1.f:0.f,i==7?-.5f:0.f);if(y[0]!=(i==d?1.f:0.f)||y[1]!=(i==d+7?-.5f:0.f))return 2;}++cases;
  }
  AlignedWowFlutter a,b,c;a.prepare(sr,2,.5,1);b.prepare(sr,2,.5,0);c.prepare(sr,2,.5,1);double diff=0;
  for(int i=0;i<sr/2;i++){float x=float(.5*std::sin(2*pi*440*i/sr));auto y=a.process(x,0),z=b.process(x,0),t=c.process(x,0);if(y!=t||!std::isfinite(y[0])||std::abs(y[0])>.50001f||y[1]!=0)return 3;diff+=(y[0]-z[0])*(y[0]-z[0]);}
  if(diff<.001)return 4;a.reset();c.reset();for(int i=0;i<1000;i++)if(a.process(.1f,-.2f)!=c.process(.1f,-.2f))return 5;
  std::cout<<"ALIGNED_WOW rate="<<sr<<" latency="<<a.latency()<<" difference_rms="<<std::sqrt(diff/(sr/2))<<std::endl;
 }
 std::cout<<cases<<" neutral delay/mix cases and 4 modulated stereo cases passed\n";return 0;}
