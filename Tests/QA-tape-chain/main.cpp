#include "Magnetic/TapeChain.h"
#include <cmath>
#include <iostream>
using namespace magneto::magnetic;
int main(){constexpr double pi=3.14159265358979323846;
 for(int sr:{44100,48000,96000,192000}){
  TapeChain a,b;ChainConfig c{};a.prepare(sr,c,123);for(float x:{-2.f,-.5f,0.f,.5f,2.f})if(a.process(x)!=x)return 1;
  c.amount=.65f;c.headGain=3;c.noiseRms=.0001f;c.delayEnabled=true;c.wowMs=.5f;c.flutterMs=.1f;a.prepare(sr,c,123);b.prepare(sr,c,123);
  double sum=0,err=0;int n=sr/2;
  for(int i=0;i<n;i++){float x=float(.35*std::sin(2*pi*440*i/sr)),y=a.process(x),z=b.process(x);if(!std::isfinite(y)||std::abs(y)>4||y!=z)return 2;sum+=double(y)*y;err+=(y-x)*(y-x);}
  if(sum<.001||err<.001)return 3;
  a.reset();b.reset();for(int i=0;i<1000;i++)if(a.process(.1f)!=b.process(.1f))return 4;
  std::cout<<sr<<" Hz chain RMS "<<std::sqrt(sum/n)<<" difference "<<std::sqrt(err/n)<<"\n";
 }
 return 0;}
