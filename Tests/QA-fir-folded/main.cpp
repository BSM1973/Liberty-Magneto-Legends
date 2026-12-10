#include "Magnetic/Oversampler.h"
#include "Magnetic/TapeFormulation.h"
#include "OversamplerUnfolded.h"
#include <iostream>
#include <chrono>
#include <cmath>
#include <array>
#include <algorithm>
using namespace magneto::magnetic;
int main(){
 constexpr int N=16384;int cases=0;
 for(int f:{1,2,4,8,16}){
  Oversampler fast;OversamplerUnfolded old;fast.prepare(f);old.prepare(f);if(fast.latency()!=old.latency())return 1;
  for(int mode=0;mode<7;mode++){
   fast.reset();old.reset();TapeFormulation a,b;a.prepare(std::max(0,mode-2));b.prepare(std::max(0,mode-2));
   double maxError=0;
   for(int i=0;i<N;i++){
    float x=i<128?(i==0?1.f:0.f):float(.7*std::sin(.71*i)+.15*std::cos(.133*i));
    auto apply=[&](float v,TapeFormulation& t){if(mode==0)return v;if(mode==1)return v*v*v;return t.process(v,.65f);};
    float y=fast.process(x,[&](float v){return apply(v,a);}),z=old.process(x,[&](float v){return apply(v,b);});
    if(!std::isfinite(y)||!std::isfinite(z))return 2;
    maxError=std::max(maxError,std::abs(double(y)-z));
   }
   if(maxError>1.e-7)return 3;
   ++cases;
  }
  auto time=[](auto& os){os.reset();volatile float sum=0;auto begin=std::chrono::steady_clock::now();for(int i=0;i<65536;i++)sum+=os.process(float((i%31)-15)/20.f,[](float x){return x*x*x;});return std::chrono::duration<double>(std::chrono::steady_clock::now()-begin).count();};
  std::array<double,5> prev{},now{};
  for(int i=0;i<5;i++){if(i%2==0){prev[i]=time(old);now[i]=time(fast);}else{now[i]=time(fast);prev[i]=time(old);}}
  std::sort(prev.begin(),prev.end());std::sort(now.begin(),now.end());
  std::cout<<"FIR_FOLDED backend="<<Oversampler::backend()<<" factor="<<f<<" baseline_ms="<<prev[2]*1000<<" candidate_ms="<<now[2]*1000<<" ratio="<<prev[2]/std::max(now[2],1.e-9)<<std::endl;
 }
 std::cout<<cases<<" Folded/unfolded FIR reference cases, identity/cubic/all five tape formulations, absolute error <=1e-7 passed\n";
}
