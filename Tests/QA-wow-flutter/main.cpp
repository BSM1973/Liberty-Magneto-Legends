#include "Magnetic/WowFlutter.h"
#include <iostream>
#include <cmath>
using namespace magneto::magnetic;
int main(){
 constexpr double pi=3.14159265358979323846;
 for(int sr:{44100,48000,96000,192000}){
  WowFlutter a,b;a.prepare(sr);b.prepare(sr);double sum=0,moment=0;
  for(int i=0;i<sr/50;++i){float y=a.process(i==0?1.f:0.f,0,0);sum+=y;moment+=i*double(y);if(b.process(0,0,0)!=0)return 1;}
  if(std::abs(sum-1)>1.e-6||std::abs(moment/sum-sr*.004)>1.e-4)return 2;
  a.reset();b.reset();double difference=0;
  for(int i=0;i<sr/2;++i){float x=float(.4*std::sin(2*pi*440*i/sr));float y=a.process(x,1,.2f),z=b.process(x,0,0);if(!std::isfinite(y)||std::abs(y)>.40001f)return 3;difference+=(y-z)*(y-z);}
  if(difference<.001)return 4;
  a.reset();for(int i=0;i<sr/50;++i)a.process(.25f,1,.2f);if(std::abs(a.process(.25f,1,.2f)-.25f)>1.e-6f)return 5;
  std::cout<<sr<<" Hz fixed delay "<<moment/sum<<" samples, modulation difference RMS "<<std::sqrt(difference/(sr/2))<<"\n";
 }
 return 0;
}
