#include "Magnetic/ModelTransition.h"
#include <iostream>
#include <chrono>
#include <cmath>
using namespace magneto::magnetic;
int main(){
 int cases=0;
 for(double rate:{44100.,48000.,96000.,192000.}){
  PreparedStageBank bank{};for(int id=0;id<80;id++)bank[size_t(id)].prepare(rate,id);
  for(int factor:{1,2,4,8,16}){
   ModelTransition direct,cached;direct.configureOversampling(factor);cached.configureOversampling(factor);cached.setPreparedBank(&bank);
   for(int id=0;id<80;id++){
    const uint32_t seed=123u+unsigned(id)*7919u;
    direct.prepare(rate,id,seed);cached.prepare(rate,id,seed);
    const int n=direct.transitionSamples();
    for(int i=0;i<n+128;i++){
     if(i==32){direct.request((id+37)%80);cached.request((id+37)%80);}
     const float x=float(.35*std::sin(.041*i)+.1*std::cos(.173*i));
     const float a=direct.process(x,1.1f,18,.9f,.8f,1.f,.7f),b=cached.process(x,1.1f,18,.9f,.8f,1.f,.7f);
     if(!std::isfinite(a)||a!=b)return 1;
    }
    if(direct.activeModel()!=cached.activeModel()||direct.transitioning()!=cached.transitioning())return 2;
    ++cases;
   }
  }
  ExperimentalStage s;volatile float sink=0;
  auto measure=[&](bool cached){auto start=std::chrono::steady_clock::now();for(int i=0;i<10000;i++){if(cached)s.prepareCached(bank[size_t(i%80)],unsigned(i+1));else s.prepare(rate,i%80,unsigned(i+1));sink+=s.process(.2f,1,18,1,1,1,.7f);}return std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();};
  auto direct=measure(false),cached=measure(true);
  std::cout<<"PREPARED_STAGE rate="<<rate<<" direct_ms="<<direct*1000<<" cached_ms="<<cached*1000<<" ratio="<<direct/std::max(cached,1.e-9)<<std::endl;
 }
 std::cout<<cases<<" exact cached/direct transition cases passed"<<std::endl;return 0;
}
