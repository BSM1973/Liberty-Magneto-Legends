#include "Magnetic/Oversampler.h"
#include <iostream>
#include <cmath>
#include <initializer_list>
using namespace magneto::magnetic;
constexpr double pi=3.14159265358979323846;
int main(){int cases=0;auto identity=[](float x){return x;};auto cube=[](float x){return x*x*x;};
 for(int sr:{44100,48000,96000,192000})for(int factor:{2,4,8,16}){
  Oversampler os;os.prepare(factor);if(os.latency()!=48)return 1;
  double sum=0,moment=0;int peak=0;float best=0;
  for(int i=0;i<200;i++){float y=os.process(i==0?1.f:0.f,identity);if(!std::isfinite(y))return 2;sum+=y;moment+=i*double(y);if(std::abs(y)>best){best=std::abs(y);peak=i;}}
  if(peak!=48||std::abs(sum-1)>.0005||std::abs(moment/sum-48)>.001)return 3;
  os.reset();int n=sr/100;double e=0,power=0;
  for(int i=0;i<2*n;i++){float x=float(.5*std::sin(2*pi*1000*i/sr)),y=os.process(x,identity);if(i>=n){float expected=float(.5*std::sin(2*pi*1000*(i-48)/sr));e+=(y-expected)*(y-expected);power+=expected*expected;}}
  if(std::sqrt(e/power)>.001)return 4;
  ++cases;
 }
 // Coherent 10 kHz cubic test at 48 kHz: 30 kHz harmonic aliases to 18 kHz.
 for(int factor:{2,4,8,16}){
  Oversampler os;os.prepare(factor);double directR=0,directI=0,filteredR=0,filteredI=0;const int n=4800;
  for(int i=0;i<2*n;i++){float x=float(.8*std::sin(2*pi*10000*i/48000.));float a=cube(x),y=os.process(x,cube);if(i<n)continue;double phase=2*pi*18000*i/48000.;directR+=a*std::cos(phase);directI+=a*std::sin(phase);filteredR+=y*std::cos(phase);filteredI+=y*std::sin(phase);}
  double ratio=std::hypot(filteredR,filteredI)/std::hypot(directR,directI);
  std::cout<<"factor "<<factor<<" alias reduction dB "<<-20*std::log10(std::max(ratio,1.e-15))<<"\n";if(ratio>.1)return 5;
 }
 std::cout<<cases<<" latency and linear response cases, four alias suppression cases passed\n";return 0;}
