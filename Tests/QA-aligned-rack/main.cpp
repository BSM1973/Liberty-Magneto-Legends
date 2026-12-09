#include "Magnetic/AlignedRack.h"
#include <iostream>
#include <cmath>
#include <initializer_list>
using namespace magneto::magnetic;
int main(){int cases=0;
 for(int sr:{44100,48000,96000,192000})for(bool par:{false,true})for(float bal:{0.f,.5f,1.f}){
  std::array<StereoConfig,8> c{};for(auto& x:c)x.mix=0;c[0].factor=2;c[1].factor=4;c[4].factor=8;
  AlignedRack a;a.prepare(sr,c,par,bal,1);int delay=par?96:144;if(a.latency()!=delay)return 1;
  for(int i=0;i<400;i++){auto y=a.process(i==0?1.f:0.f,i==7?-.5f:0.f);if(y[0]!=(i==delay?1.f:0.f)||y[1]!=(i==delay+7?-.5f:0.f))return 2;}
  a.prepare(sr,c,par,bal,0);for(int i=0;i<400;i++){auto y=a.process(i==0?1.f:0.f,0);if(y[0]!=(i==delay?1.f:0.f)||y[1]!=0)return 3;}
  for(auto& x:c){x.mix=.7f;x.amount=.4f;x.headGain=.5f;}a.prepare(sr,c,par,bal,1);AlignedRack other;other.prepare(sr,c,par,bal,1);
  double energy=0;for(int i=0;i<2048;i++){auto y=a.process(float(.2*std::sin(6.283185307179586*440*i/sr)),0),z=other.process(float(.2*std::sin(6.283185307179586*440*i/sr)),0);if(y!=z||!std::isfinite(y[0])||y[1]!=0)return 4;energy+=double(y[0])*y[0];}if(energy<.001)return 5;
  a.reset();other.reset();for(int i=0;i<400;i++)if(a.process(.1f,0)!=other.process(.1f,0))return 6;
  ++cases;
 }
 // Maximum delay: all eight slots oversampled in series.
 std::array<StereoConfig,8> c{};for(auto& x:c){x.factor=16;x.mix=0;}AlignedRack a;a.prepare(48000,c,false);if(a.latency()!=384)return 7;for(int i=0;i<400;i++)if(a.process(i==0?1.f:0.f,0)[0]!=(i==384?1.f:0.f))return 8;
 std::cout<<cases<<" aligned rack cases plus maximum 384-sample delay passed\n";return 0;}
