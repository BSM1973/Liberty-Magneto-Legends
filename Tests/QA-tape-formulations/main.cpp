#include "Magnetic/TapeFormulation.h"
#include <iostream>
#include <cmath>
#include <array>
using namespace magneto::magnetic;
int main(){
 constexpr double pi=3.14159265358979323846;
 for(int sr:{44100,48000,96000,192000}){
  std::array<double,5> rms{};
  for(int id=0;id<5;id++){
   TapeFormulation a,b;a.prepare(id);b.prepare(id);
   for(float x:{-2.f,-.5f,0.f,.5f,2.f})if(a.process(x,0)!=x)return 1;
   a.reset();b.reset();double sum=0;int n=sr/10;
   for(int i=0;i<n;++i){float x=float(.8*std::sin(2*pi*1000*i/sr)),y=a.process(x,1),z=b.process(x,1);if(!std::isfinite(y)||std::abs(y)>1.00001f||y!=z)return 2;sum+=double(y)*y;}
   rms[id]=std::sqrt(sum/n);
   a.reset();b.reset();if(a.process(.3f,1)!=b.process(.3f,1))return 3;
   std::cout<<sr<<" Hz profile "<<id<<" RMS "<<rms[id]<<"\n";
  }
  for(int i=0;i<5;i++)for(int j=0;j<i;j++)if(std::abs(rms[i]-rms[j])<.001)return 4;
 }
 std::cout<<"20 profile/rate cases, neutral dry path and reproducibility passed\n";return 0;
}
