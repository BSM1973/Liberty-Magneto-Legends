#include "Rack/Stage.h"
#include "Magnetic/AlignedWowFlutter.h"
#include "AlignedWowReference.h"
#include <iostream>
#include <chrono>
#include <cmath>
using namespace magneto::magnetic;
static float legacy(float x,float in,float drive,float out,float mix,float active){
 float driven=x*in,amount=drive>0?drive/24.f:0.f;
 float saturated=driven+amount*(std::tanh(driven)-driven);
 float wet=saturated*out;return x+mix*active*(wet-x);
}
int main(){
 int cases=0;
 for(float x:{-4.f,-.5f,0.f,.5f,4.f})for(float in:{.0625f,1.f,15.f})for(float drive:{0.f,6.f,24.f})for(float out:{.0625f,1.f,15.f})for(float mix:{0.f,.2f,1.f})for(float active:{0.f,.3f,1.f}){
  if(magneto::rack::processStage(x,in,drive,out,mix,active)!=legacy(x,in,drive,out,mix,active))return 1;++cases;
 }
 for(double sr:{44100.,48000.,96000.,192000.}){
  AlignedWowFlutter fast;AlignedWowReference ref;fast.prepare(sr,.35,.08,1,true);ref.prepare(sr,.35,.08,1,true);
  for(int i=0;i<16384;i++){
   auto p=mechanicalProfile((i/128)%80,(i/256)%7);if(i%2048<256)p={0,0,.5,7};
   float mix=i%1024<512?0.f:.75f,l=float(.3*std::sin(.03*i)),r=float(.2*std::cos(.07*i));
   auto a=fast.processProfile(l,r,mix,p),b=ref.processProfile(l,r,mix,p);
   if(a!=b||!std::isfinite(a[0])||!std::isfinite(a[1]))return 2;
  }
  auto time=[&](auto& os,float mix){os.reset();volatile float sum=0;auto start=std::chrono::steady_clock::now();for(int i=0;i<200000;i++){auto a=os.process(float(i%101)*.001f,0.f,mix);sum+=a[0];}return std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();};
  for(float mix:{0.f,1.f}){auto old=time(ref,mix),now=time(fast,mix);std::cout<<"WOW_FASTPATH rate="<<sr<<" mix="<<mix<<" reference_ms="<<old*1000<<" candidate_ms="<<now*1000<<" ratio="<<old/std::max(now,1.e-9)<<std::endl;}
 }
 std::cout<<cases<<" exact legacy stage cases and 65536 transport samples matched previous code\n";
}
