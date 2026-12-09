#include "Magnetic/TapeNoise.h"
#include <iostream>
#include <cmath>
#include <initializer_list>
using namespace magneto::magnetic;
int main(){
 for(int sr:{44100,48000,96000,192000})for(double cutoff:{0.,1500.}){
  TapeNoise a,b,c;a.prepare(sr,123,cutoff);b.prepare(sr,123,cutoff);c.prepare(sr,456,cutoff);
  if(a.process(0)!=0)return 1;a.reset();double sum=0,mean=0,cross=0,other=0;int n=sr*2;const float gain=.001f;
  for(int i=0;i<n;i++){float x=a.process(gain),y=b.process(gain),z=c.process(gain);if(x!=y||!std::isfinite(x))return 2;sum+=double(x)*x;other+=double(z)*z;mean+=x;cross+=double(x)*z;}
  double db=20*std::log10(std::sqrt(sum/n)),corr=cross/std::sqrt(sum*other);
  if(std::abs(db+60)>.25||std::abs(mean/n)>gain*.02||std::abs(corr)>.03)return 3;
  a.reset();b.reset();if(a.process(gain)!=b.process(gain))return 4;
  std::cout<<sr<<" Hz cutoff "<<cutoff<<" RMS "<<db<<" dBFS correlation "<<corr<<"\n";
 }
 std::cout<<"Eight noise level and decorrelation cases passed\n";return 0;
}
