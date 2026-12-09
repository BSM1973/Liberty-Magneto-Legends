#include "Magnetic/Oversampler.h"
#include "OversamplerReference.h"
#include <iostream>
#include <chrono>
#include <cmath>
#include <initializer_list>
using namespace magneto::magnetic;
int main(){using Clock=std::chrono::steady_clock;constexpr int n=12000;constexpr double pi=3.14159265358979323846;
 for(int f:{1,2,4,8,16}){
  Oversampler fast;OversamplerReference ref;fast.prepare(f);ref.prepare(f);if(fast.latency()!=ref.latency())return 1;
  auto nonlinear=[](float x){return x*x*x;};
  for(int i=0;i<n;i++){float x=float(.75*std::sin(2*pi*.17*i)+.1*std::sin(2*pi*.073*i));float a=fast.process(x,nonlinear),b=ref.process(x,nonlinear);if(!std::isfinite(a)||std::abs(a-b)>1.e-7f)return 2;}
  fast.reset();ref.reset();for(int i=0;i<200;i++)if(std::abs(fast.process(i==0?1.f:0.f,nonlinear)-ref.process(i==0?1.f:0.f,nonlinear))>1.e-7f)return 3;
  auto measure=[&](auto& os){os.reset();volatile float sum=0;auto begin=Clock::now();for(int i=0;i<n;i++)sum+=os.process(float((i%31)-15)/20.f,nonlinear);return std::chrono::duration<double>(Clock::now()-begin).count();};
  double original=measure(ref),candidate=measure(fast);
  std::cout<<"OVERSAMPLER_COMPARE factor="<<f<<" reference_ms="<<original*1000<<" optimized_ms="<<candidate*1000<<" speed_ratio="<<original/std::max(candidate,1.e-9)<<std::endl;
 }
 return 0;}
