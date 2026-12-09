#include "Magnetic/StereoTape.h"
#include <iostream>
#include <cmath>
#include <initializer_list>
using namespace magneto::magnetic;
int main(){int cases=0;constexpr double pi=3.14159265358979323846;
 for(int sr:{44100,48000,96000,192000})for(int factor:{1,2,4,8,16}){
  StereoConfig c{};c.factor=factor;c.mix=0;c.amount=.8f;c.headGain=3;c.target=HFStandard::iec15;
  StereoTape a,b;a.prepare(sr,c);int latency=factor==1?0:48;if(a.latency()!=latency)return 1;
  for(int i=0;i<150;i++){auto y=a.process(i==0?1.f:0.f,i==10?-.5f:0.f);if(y[0]!=(i==latency?1.f:0.f)||y[1]!=(i==latency+10?-.5f:0.f))return 2;}
  c.mix=.65f;a.prepare(sr,c);b.prepare(sr,c);double power=0;
  for(int i=0;i<sr/50;i++){float x=float(.35*std::sin(2*pi*1000*i/sr));auto y=a.process(x,0),z=b.process(x,0);if(y!=z||!std::isfinite(y[0])||y[1]!=0)return 3;power+=double(y[0])*y[0];}
  if(power<.001)return 4;
  a.reset();b.reset();for(int i=0;i<200;i++)if(a.process(.2f,-.1f)!=b.process(.2f,-.1f))return 5;
  ++cases;
 }
 std::cout<<cases<<" stereo chain cases, exact dry latency, channel isolation and reset passed\n";return 0;}
