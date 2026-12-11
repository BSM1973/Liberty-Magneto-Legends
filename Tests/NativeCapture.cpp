#include "PluginProcessor.h"
#include "Presets/FactoryBank.h"
#include "PluginEditor.h"
#include "UI/Geometry.h"
#include "UI/Faceplate.h"
#include "Rack/Rack.h"
#include <iostream>
#include <cmath>
#include <chrono>
#include <limits>
#include <algorithm>
#include <vector>
struct MagnetoNativeQA {
 static int loadMatrix(){
  using Clock=std::chrono::steady_clock;constexpr double pi=3.14159265358979323846;int cases=0;
  for(double sr:{44100.,48000.,96000.,192000.})for(int block:{32,64,128,256,512})for(int route=0;route<2;route++){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int i=0;i<8;i++){set(MagnetoProcessor::slotId(i,"active"),1);set(MagnetoProcessor::slotId(i,"drive"),12);set(MagnetoProcessor::slotId(i,"mod_drive"),i%2?70:-70);}
   set("master_routing",float(route));set("mod_depth",75);set("mod_rate",3);p.prepareToPlay(sr,block);
   juce::AudioBuffer<float> signal(2,block);juce::MidiBuffer midi;double total=0,max=0;int over=0;
   const double budget=block/sr;const int iterations=juce::jmax(64,int(sr*.25/block));
   for(int n=0;n<iterations+16;n++){
    for(int i=0;i<block;i++){double t=double(n*block+i)/sr;signal.setSample(0,i,float(.25*std::sin(2*pi*440*t)));signal.setSample(1,i,float(.25*std::sin(2*pi*660*t)));}
    auto start=Clock::now();p.processBlock(signal,midi);double elapsed=std::chrono::duration<double>(Clock::now()-start).count();
    for(int ch=0;ch<2;ch++)for(int i=0;i<block;i++)if(!std::isfinite(signal.getSample(ch,i)))return 130;
    if(n>=16){total+=elapsed;max=std::max(max,elapsed);if(elapsed>budget)++over;}
   }
   std::cout<<"LOAD rate="<<sr<<" buffer="<<block<<" route="<<route<<" mean_budget_percent="<<100*total/iterations/budget<<" max_budget_percent="<<100*max/budget<<" deadline_exceedances="<<over<<" blocks="<<iterations<<std::endl;
   p.releaseResources();++cases;
  }
  std::cout<<cases<<" processor load cases completed with finite audio; timings observational only"<<std::endl;return 0;
 }
 static int shortBufferRepeat(){
  using Clock=std::chrono::steady_clock;constexpr double sr=192000,pi=3.14159265358979323846;
  unsigned long long all=0,late=0;double worst=0;
  for(int block:{32,64})for(int route=0;route<2;route++)for(int repeat=0;repeat<3;repeat++){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int i=0;i<8;i++){set(MagnetoProcessor::slotId(i,"active"),1);set(MagnetoProcessor::slotId(i,"drive"),12);set(MagnetoProcessor::slotId(i,"mod_drive"),i%2?70:-70);}
   set("master_routing",float(route));set("mod_depth",75);set("mod_rate",3);p.prepareToPlay(sr,block);
   juce::AudioBuffer<float> signal(2,block);juce::MidiBuffer midi;const int nblocks=int(sr*5/block);double budget=block/sr;
   std::vector<double> timings;timings.reserve(size_t(nblocks));int exceedances=0;
   for(int n=0;n<nblocks+64;n++){
    for(int i=0;i<block;i++){double t=double(n*block+i)/sr;signal.setSample(0,i,float(.25*std::sin(2*pi*440*t)));signal.setSample(1,i,float(.25*std::sin(2*pi*660*t)));}
    auto start=Clock::now();p.processBlock(signal,midi);double elapsed=std::chrono::duration<double>(Clock::now()-start).count();
    for(int ch=0;ch<2;ch++)for(int i=0;i<block;i++)if(!std::isfinite(signal.getSample(ch,i)))return 131;
    if(n>=64){timings.push_back(100*elapsed/budget);if(elapsed>budget)++exceedances;}
   }
   std::sort(timings.begin(),timings.end());double peak=timings.back(),p99=timings[size_t(.99*(timings.size()-1))],p999=timings[size_t(.999*(timings.size()-1))];
   all+=timings.size();late+=exceedances;worst=std::max(worst,peak);
   std::cout<<"SHORT_BUFFER_REPEAT rate="<<sr<<" buffer="<<block<<" route="<<route<<" repeat="<<repeat<<" p99_budget_percent="<<p99<<" p999_budget_percent="<<p999<<" max_budget_percent="<<peak<<" deadline_exceedances="<<exceedances<<" blocks="<<timings.size()<<std::endl;
   p.releaseResources();
  }
  std::cout<<"SHORT_BUFFER_TOTAL blocks="<<all<<" deadline_exceedances="<<late<<" max_budget_percent="<<worst<<" timings observational only"<<std::endl;return 0;
 }
 static int nativeMagnetic(){
  constexpr int N=1024;constexpr double pi=3.14159265358979323846;int cases=0;
  auto render=[&](double sr,int id,bool enabled,float drive,int route){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),j==0?1:0);set(MagnetoProcessor::slotId(j,"model"),float(id));set(MagnetoProcessor::slotId(j,"drive"),drive);}
   set("experimental_magnetic",enabled?1:0);set("master_routing",float(route));p.prepareToPlay(sr,128);
   std::array<float,N> out{};juce::MidiBuffer midi;
   for(int i=0;i<N;i+=128){juce::AudioBuffer<float> signal(2,128);for(int j=0;j<128;j++){signal.setSample(0,j,float(.35*std::sin(2*pi*73*(i+j)/sr)+.32*std::sin(2*pi*1379*(i+j)/sr)));signal.setSample(1,j,0);}p.processBlock(signal,midi);for(int j=0;j<128;j++){out[size_t(i+j)]=signal.getSample(0,j);if(signal.getSample(1,j)!=0)out[size_t(i+j)]=std::numeric_limits<float>::quiet_NaN();}}
   return out;
  };
  for(double sr:{44100.,48000.,96000.,192000.}){
   auto legacy=render(sr,0,false,12,0);auto dry=render(sr,0,false,0,0),zero=render(sr,79,true,0,0);
   for(int i=0;i<N;i++)if(!std::isfinite(zero[size_t(i)])||std::abs(dry[size_t(i)]-zero[size_t(i)])>1.e-7f)return 132;
   std::array<std::array<float,N>,80> fingerprints{};
   for(int id=0;id<80;id++){auto a=render(sr,id,true,12,0);double diff=0;for(int i=0;i<N;i++){if(!std::isfinite(a[size_t(i)]))return 133;double d=a[size_t(i)]-legacy[size_t(i)];diff+=d*d;}if(diff<1.e-5)return 134;fingerprints[size_t(id)]=a;++cases;}
   for(int a=0;a<80;a++)for(int b=0;b<a;b++){double e=0;for(int i=0;i<N;i++){double d=fingerprints[size_t(a)][size_t(i)]-fingerprints[size_t(b)][size_t(i)];e+=d*d;}if(std::sqrt(e/N)<1.e-7)return 135;}
   auto repeat=render(sr,79,true,12,0);if(repeat!=fingerprints[79])return 136;
   auto parallel=render(sr,79,true,12,1);for(float x:parallel)if(!std::isfinite(x))return 137;
  }
  std::cout<<cases<<" native opt-in magnetic profile/rate cases, neutral zero-drive, isolation and distinct outputs passed"<<std::endl;return 0;
 }
 static int nativeProfileRack(){
  constexpr int N=256;int cases=0;
  auto render=[&](double sr,int id,int slot,int route,bool noise,bool magnetic,float drive,bool silence){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),j==slot?1.f:0.f);set(MagnetoProcessor::slotId(j,"model"),float(id));set(MagnetoProcessor::slotId(j,"drive"),drive);}
   set("experimental_magnetic",magnetic?1:0);set("magnetic_noise",noise?1:0);set("master_routing",float(route));p.prepareToPlay(sr,64);
   std::array<float,2*N> out{};juce::MidiBuffer midi;juce::AudioBuffer<float> signal(2,64);
   for(int i=0;i<N;i+=64){for(int j=0;j<64;j++){signal.setSample(0,j,silence?0.f:float(.4*std::sin(6.283185307179586*311*(i+j)/sr)));signal.setSample(1,j,0.f);}p.processBlock(signal,midi);for(int j=0;j<64;j++)for(int ch=0;ch<2;ch++)out[size_t(ch*N+i+j)]=signal.getSample(ch,j);}
   return out;
  };
  for(double sr:{44100.,48000.,96000.,192000.})for(int slot=0;slot<8;slot++)for(int route=0;route<2;route++){
   for(int id:{0,17,39,58,79}){
    auto clean=render(sr,id,slot,route,false,true,12,false);
    auto legacy=render(sr,id,slot,route,false,false,12,false);
    double diff=0;for(int i=0;i<N;i++){if(!std::isfinite(clean[size_t(i)])||clean[size_t(N+i)]!=0)return 141;double d=clean[size_t(i)]-legacy[size_t(i)];diff+=d*d;}
    if(diff<1.e-9)return 142;++cases;
   }
   auto off=render(sr,79,slot,route,false,true,12,true);
   auto hiss=render(sr,79,slot,route,true,true,12,true);
   auto repeat=render(sr,79,slot,route,true,true,12,true);
   auto zero=render(sr,79,slot,route,true,true,0,true);
   auto disabled=render(sr,79,slot,route,true,false,12,true);
   if(hiss!=repeat)return 143;double l=0,r=0,diff=0;
   for(int i=0;i<N;i++){if(off[size_t(i)]!=0||off[size_t(N+i)]!=0||zero[size_t(i)]!=0||zero[size_t(N+i)]!=0||disabled[size_t(i)]!=0||disabled[size_t(N+i)]!=0)return 144;
    double a=hiss[size_t(i)],b=hiss[size_t(N+i)];if(!std::isfinite(a)||!std::isfinite(b))return 145;l+=a*a;r+=b*b;diff+=(a-b)*(a-b);}
   if(l<1.e-12||r<1.e-12||diff<1.e-12)return 146;
  }
  std::cout<<cases<<" native slot/profile/rate/routing cases; deterministic optional hiss, stereo decorrelation and zero-drive silence passed"<<std::endl;return 0;
 }
 static int nativeWow(){
  int cases=0;
  auto render=[](double sr,int block,bool mode,float depth,float mix,bool master,bool bypass,bool impulse){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++)set(MagnetoProcessor::slotId(j,"active"),0);
   set("wow_mode",mode?1:0);set("wow_depth",depth);set("mix",mix);set("master_active",master?1:0);p.prepareToPlay(sr,block);
   const int latency=mode?int(std::ceil(sr*.004)):0;
   if(p.getLatencySamples()!=latency)return std::vector<float>{};
   const int N=4096;std::vector<float> out(size_t(N),0.f);juce::MidiBuffer midi;juce::AudioBuffer<float> signal(2,block);
   for(int i=0;i<N;i+=block){
    for(int j=0;j<block;j++){const int k=i+j;signal.setSample(0,j,impulse?(k==0?.5f:0.f):float(.3*std::sin(6.283185307179586*997*k/sr)));signal.setSample(1,j,0.f);}
    if(bypass)p.processBlockBypassed(signal,midi);else p.processBlock(signal,midi);
    for(int j=0;j<block;j++){float x=signal.getSample(0,j);if(!std::isfinite(x)||signal.getSample(1,j)!=0)return std::vector<float>{};out[size_t(i+j)]=x;}
   }
   return out;
  };
  for(double sr:{44100.,48000.,96000.,192000.}){
   const int latency=int(std::ceil(sr*.004));
   for(int block:{32,64,128,256,512}){
    for(int test=0;test<5;test++){
     bool mode=test!=0;float depth=test==1?0.f:100.f;float mix=test==2?0.f:100.f;bool master=test!=3;bool bypass=test==4;
     auto out=render(sr,block,mode,depth,mix,master,bypass,true);if(out.empty())return 151;
     for(int i=0;i<int(out.size());i++)if(std::abs(out[size_t(i)]-(i==(mode?latency:0)?.5f:0.f))>1.e-7f)return 152;
     ++cases;
    }
    auto dry=render(sr,block,true,0,100,true,false,false),wet=render(sr,block,true,100,100,true,false,false),other=render(sr,128,true,100,100,true,false,false);
    if(dry.empty()||wet.empty()||wet!=other)return 153;
    double diff=0;for(size_t i=0;i<wet.size();i++){double d=wet[i]-dry[i];diff+=d*d;}
    if(diff<1.e-6)return 154;++cases;
   }
  }
  std::cout<<cases<<" native wow rate/buffer cases; latency, bypass, mix, stereo isolation, modulation and block independence passed"<<std::endl;return 0;
 }
 static int pdcQualification(){
  int cases=0;
  auto configure=[](MagnetoProcessor& p,bool mono){
   if(mono){juce::AudioProcessor::BusesLayout layout;layout.inputBuses.add(juce::AudioChannelSet::mono());layout.outputBuses.add(juce::AudioChannelSet::mono());if(!p.setBusesLayout(layout))return false;}
   return true;
  };
  auto set=[](MagnetoProcessor& p,juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
  auto neutral=[&](MagnetoProcessor& p){for(int j=0;j<8;j++)set(p,MagnetoProcessor::slotId(j,"active"),0);set(p,"wow_mode",1);set(p,"wow_depth",0);};
  for(double sr:{44100.,48000.,96000.,192000.})for(bool mono:{false,true}){
   const int channels=mono?1:2,L=int(std::ceil(sr*.004));
   for(int route=0;route<2;route++)for(float direct:{0.f,50.f,100.f})for(float mix:{0.f,50.f,100.f}){
    MagnetoProcessor p;if(!configure(p,mono))return 161;neutral(p);set(p,"master_routing",float(route));set(p,"route_direct",direct);set(p,"mix",mix);set(p,"monitor_delta",1);p.prepareToPlay(sr,512);
    if(p.getLatencySamples()!=L)return 162;
    juce::MidiBuffer midi;int pos=0;
    for(int block:{32,127,64,511,128,256,512,256}){
     juce::AudioBuffer<float> signal(channels,block);
     for(int ch=0;ch<channels;ch++)for(int j=0;j<block;j++)signal.setSample(ch,j,float(.3*std::sin(.041*(pos+j)+ch*.7)));
     p.processBlock(signal,midi);
     for(int ch=0;ch<channels;ch++)for(int j=0;j<block;j++)if(!std::isfinite(signal.getSample(ch,j))||std::abs(signal.getSample(ch,j))>2.e-7f)return 163;
     pos+=block;
    }
    ++cases;
   }
   for(bool mode:{false,true}){
    MagnetoProcessor reference,switched;if(!configure(reference,mono)||!configure(switched,mono))return 164;
    for(auto* p:{&reference,&switched}){set(*p,"wow_mode",mode?1:0);set(*p,"wow_depth",75);set(*p,"experimental_magnetic",1);set(*p,"master_routing",1);for(int j=0;j<8;j++){set(*p,MagnetoProcessor::slotId(j,"active"),1);set(*p,MagnetoProcessor::slotId(j,"drive"),12);}p->prepareToPlay(sr,512);}
    const int delay=mode?L:0;int pos=0;juce::MidiBuffer midi;
    for(int blockIndex=0;blockIndex<24;blockIndex++){
     const int block=blockIndex%3==0?32:blockIndex%3==1?127:512;
     juce::AudioBuffer<float> a(channels,block),b(channels,block);
     auto input=[](int n,int ch){return n<0?0.f:float(.15*std::sin(.037*n+ch*.3));};
     for(int ch=0;ch<channels;ch++)for(int j=0;j<block;j++){float x=input(pos+j,ch);a.setSample(ch,j,x);b.setSample(ch,j,x);}
     const bool bypass=(blockIndex>=4&&blockIndex<12)||(blockIndex>=16&&blockIndex<20);
     reference.processBlock(a,midi);if(bypass)switched.processBlockBypassed(b,midi);else switched.processBlock(b,midi);
     for(int ch=0;ch<channels;ch++)for(int j=0;j<block;j++){float expected=bypass?input(pos+j-delay,ch):a.getSample(ch,j);if(!std::isfinite(b.getSample(ch,j))||std::abs(b.getSample(ch,j)-expected)>2.e-7f)return 165;}
     pos+=block;
    }
    ++cases;
   }
   MagnetoProcessor p;if(!configure(p,mono))return 166;neutral(p);p.prepareToPlay(sr,128);if(p.getLatencySamples()!=L)return 167;
   juce::MemoryBlock state;p.getStateInformation(state);set(p,"wow_mode",0);if(p.getLatencySamples()!=L)return 168;p.releaseResources();p.prepareToPlay(sr,128);if(p.getLatencySamples()!=0)return 169;
   p.setStateInformation(state.getData(),int(state.getSize()));if(p.getLatencySamples()!=0)return 170;p.releaseResources();p.prepareToPlay(sr,128);if(p.getLatencySamples()!=L)return 171;++cases;
  }
  std::cout<<cases<<" native PDC cases: mono/stereo, delta null, mixed routing, warm bypass and reprepare/recall passed"<<std::endl;return 0;
 }
 static int modelTransitions(){
  int cases=0;
  auto render=[](double sr,int block,int route,bool changed,bool noise){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),1);set(MagnetoProcessor::slotId(j,"model"),float(j));set(MagnetoProcessor::slotId(j,"drive"),12);}
   set("experimental_magnetic",1);set("magnetic_noise",noise?1:0);set("master_routing",float(route));p.prepareToPlay(sr,block);
   constexpr int N=16384;std::vector<float> out(size_t(2*N),0.f);juce::MidiBuffer midi;juce::AudioBuffer<float> signal(2,block);
   for(int i=0;i<N;i+=block){
    if(changed&&(i==2048||i==2560||i==3072)){for(int j=0;j<8;j++)set(MagnetoProcessor::slotId(j,"model"),float((j+int(i/512)*17)%80));}
    for(int j=0;j<block;j++){signal.setSample(0,j,float(.15*std::sin(.037*(i+j))));signal.setSample(1,j,noise?float(.12*std::sin(.053*(i+j))):0.f);}
    p.processBlock(signal,midi);
    for(int j=0;j<block;j++)for(int ch=0;ch<2;ch++){float v=signal.getSample(ch,j);if(!std::isfinite(v)||(!noise&&ch==1&&v!=0))return std::vector<float>{};out[size_t(ch*N+i+j)]=v;}
   }
   return out;
  };
  for(double sr:{44100.,48000.,96000.,192000.})for(int route=0;route<2;route++)for(bool noise:{false,true}){
   auto base=render(sr,128,route,false,noise),a=render(sr,64,route,true,noise),b=render(sr,256,route,true,noise);
   if(base.empty()||a.empty()||b.empty()||a!=b)return 172;
   constexpr int N=16384;double diff=0;
   for(int ch=0;ch<2;ch++){for(int i=0;i<=2048;i++)if(a[size_t(ch*N+i)]!=base[size_t(ch*N+i)])return 173;
    for(int i=8192;i<N;i++){double d=a[size_t(ch*N+i)]-base[size_t(ch*N+i)];diff+=d*d;}}
   if(diff<1.e-10)return 174;++cases;
  }
  std::cout<<cases<<" native rack transition cases, rapid requests, all slots, both routes, noise modes and block independence passed"<<std::endl;return 0;
 }
 static int nativeOversampling(){
  int cases=0;
  auto render=[](double sr,int factorIndex,int route,int mode,bool wow,bool colored){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),colored&&j==0?1:0);set(MagnetoProcessor::slotId(j,"drive"),colored?18:0);}
   set("experimental_magnetic",1);set("magnetic_oversampling",float(factorIndex));set("master_routing",float(route));set("wow_mode",wow?1:0);set("wow_depth",0);set("route_direct",mode==1?100:0);set("mix",mode==2?0:100);set("monitor_delta",mode==3?1:0);set("master_active",mode==4?0:1);p.prepareToPlay(sr,128);
   const int latency=(factorIndex?384:0)+(wow?int(std::ceil(sr*.004)):0);if(p.getLatencySamples()!=latency)return std::vector<float>{};
   constexpr int N=2048;std::vector<float> out(size_t(N),0.f);juce::MidiBuffer midi;juce::AudioBuffer<float> signal(2,128);
   for(int i=0;i<N;i+=128){for(int j=0;j<128;j++){signal.setSample(0,j,colored?float(.45*std::sin(.37*(i+j))):(i+j==0?.5f:0.f));signal.setSample(1,j,0.f);}
    if(mode==5)p.processBlockBypassed(signal,midi);else p.processBlock(signal,midi);
    for(int j=0;j<128;j++){float x=signal.getSample(0,j);if(!std::isfinite(x)||signal.getSample(1,j)!=0)return std::vector<float>{};out[size_t(i+j)]=x;}}
   return out;
  };
  for(double sr:{44100.,48000.,96000.,192000.})for(int factor=0;factor<5;factor++)for(int route=0;route<2;route++){
   bool wow=route==1;const int latency=(factor?384:0)+(wow?int(std::ceil(sr*.004)):0);
   for(int mode=0;mode<6;mode++){auto out=render(sr,factor,route,mode,wow,false);if(out.empty())return 181;for(int i=0;i<int(out.size());i++)if(std::abs(out[size_t(i)]-(mode!=3&&i==latency?.5f:0.f))>2.e-7f)return 182;++cases;}
   auto colored=render(sr,factor,route,0,wow,true);if(colored.empty())return 183;double power=0;for(float x:colored)power+=double(x)*x;if(power<.001)return 184;++cases;
  }
  std::cout<<cases<<" native oversampling cases: all factors, rate/routing, aligned dry/delta/bypass, finite magnetic signal passed"<<std::endl;return 0;
 }
 static int nativeMechanical(){
  auto render=[](double sr,int id,int speed,int block,bool personality,bool active,bool wow,float depth=100.f){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),active&&j==0?1:0);set(MagnetoProcessor::slotId(j,"model"),float(id));set(MagnetoProcessor::slotId(j,"speed"),float(speed));set(MagnetoProcessor::slotId(j,"drive"),0);}
   set("wow_mode",wow?1:0);set("wow_depth",depth);set("mechanical_personality",personality?1:0);p.prepareToPlay(sr,block);
   if(p.getLatencySamples()!=(wow?int(std::ceil(sr*.004)):0))return std::vector<float>{};
   constexpr int N=4096;std::vector<float> out(size_t(N),0.f);juce::MidiBuffer midi;juce::AudioBuffer<float> signal(2,block);
   for(int i=0;i<N;i+=block){for(int j=0;j<block;j++){signal.setSample(0,j,float(.3*std::sin(.31*(i+j))));signal.setSample(1,j,0.f);}p.processBlock(signal,midi);
    for(int j=0;j<block;j++){float x=signal.getSample(0,j);if(!std::isfinite(x)||signal.getSample(1,j)!=0)return std::vector<float>{};out[size_t(i+j)]=x;}}
   return out;
  };
  auto differs=[](const auto& a,const auto& b){if(a.empty()||b.empty()||a.size()!=b.size())return false;double e=0;for(size_t i=0;i<a.size();i++){double d=a[i]-b[i];e+=d*d;}return e>1.e-9;};
  int cases=0;
  for(double sr:{44100.,48000.,96000.,192000.}){
   auto base=render(sr,0,3,128,false,true,true);
   if(base.empty()||base!=render(sr,79,6,128,false,true,true))return 191;
   auto inactive=render(sr,79,0,128,true,false,true),zero=render(sr,79,0,128,true,true,true,0);
   if(inactive.empty()||inactive!=zero)return 192;
   for(int id=0;id<80;id++){
    auto slow=render(sr,id,0,128,true,true,true),fast=render(sr,id,6,128,true,true,true);
    if(!differs(slow,fast)||slow!=render(sr,id,0,64,true,true,true))return 193;++cases;
   }
   if(render(sr,79,0,128,true,true,false)!=render(sr,0,6,128,false,true,false))return 194;
  }
  std::cout<<cases<<" native model/rate cases, speed variation, off compatibility, zero depth, channel isolation and block independence passed"<<std::endl;return 0;
 }
 static int magneticRealtimeMatrix(){
  using Clock=std::chrono::steady_clock;int cases=0;
  std::cout<<"MAGNETIC_FIR_BACKEND "<<magneto::magnetic::Oversampler::backend()<<std::endl;
  for(double sr:{44100.,48000.,96000.,192000.})for(int block:{32,64,256})for(int route=0;route<2;route++)for(int factor:{0,1}){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),1);set(MagnetoProcessor::slotId(j,"model"),float(j*10));set(MagnetoProcessor::slotId(j,"drive"),12);}
   set("experimental_magnetic",1);set("magnetic_noise",1);set("magnetic_oversampling",float(factor));set("master_routing",float(route));set("wow_mode",1);set("mechanical_personality",1);p.prepareToPlay(sr,block);
   juce::AudioBuffer<float> signal(2,block);juce::MidiBuffer midi;std::vector<double> times;times.reserve(96);int late=0,transitionLate=0,steadyLate=0,transitionBlocks=0,steadyBlocks=0;double transitionMax=0,steadyMax=0;
   for(int n=0;n<112;n++){
    if(n==48)for(int j=0;j<8;j++)set(MagnetoProcessor::slotId(j,"model"),float(79-j*10));
    for(int i=0;i<block;i++){signal.setSample(0,i,float(.2*std::sin(.041*(n*block+i))));signal.setSample(1,i,float(.2*std::cos(.053*(n*block+i))));}
    const bool transitionBefore=p.transitionBudget.busy();auto start=Clock::now();p.processBlock(signal,midi);double pct=100*std::chrono::duration<double>(Clock::now()-start).count()*sr/block;
    for(int ch=0;ch<2;ch++)for(int i=0;i<block;i++)if(!std::isfinite(signal.getSample(ch,i)))return 196;
    if(n>=16){times.push_back(pct);if(pct>100)++late;
     const bool inTransition=factor==0?(n>=48&&((n-48)*block)<int(std::ceil(sr*.02))):transitionBefore||p.transitionBudget.busy()||n==48;
     if(inTransition){++transitionBlocks;transitionMax=std::max(transitionMax,pct);if(pct>100)++transitionLate;}
     else{++steadyBlocks;steadyMax=std::max(steadyMax,pct);if(pct>100)++steadyLate;}}
   }
   std::sort(times.begin(),times.end());std::cout<<"MAGNETIC_LOAD rate="<<sr<<" block="<<block<<" route="<<route<<" factor="<<(1<<factor)<<" p50="<<times[times.size()/2]<<" p99="<<times[size_t(.99*(times.size()-1))]<<" max="<<times.back()<<" deadline_exceedances="<<late<<" blocks="<<times.size()<<std::endl;
   std::cout<<"MAGNETIC_SPLIT rate="<<sr<<" block="<<block<<" route="<<route<<" factor="<<(1<<factor)<<" steady_blocks="<<steadyBlocks<<" steady_late="<<steadyLate<<" steady_max="<<steadyMax<<" transition_blocks="<<transitionBlocks<<" transition_late="<<transitionLate<<" transition_max="<<transitionMax<<std::endl;
   ++cases;
  }
  std::cout<<cases<<" eight-slot magnetic load cases, timings observational only"<<std::endl;return 0;
 }
 static int boundedNativeTransitions(){
  using Clock=std::chrono::steady_clock;int cases=0;
  for(double sr:{96000.,192000.})for(int route=0;route<2;route++){
   std::vector<float> reference;
   for(int block:{32,64}){
    MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
    for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),1);set(MagnetoProcessor::slotId(j,"model"),float(j));set(MagnetoProcessor::slotId(j,"drive"),12);}
    set("experimental_magnetic",1);set("magnetic_oversampling",1);set("master_routing",float(route));set("magnetic_noise",1);p.prepareToPlay(sr,block);
    if(p.getLatencySamples()!=384)return 197;
    const int N=int(std::ceil(sr*.24/64))*64;std::vector<float> result;result.reserve(size_t(N)*2);
    juce::AudioBuffer<float> signal(2,block);juce::MidiBuffer midi;int late=0,measured=0;double worst=0;
    for(int i=0;i<N;i+=block){
     if(i==2048||i==4096)for(int j=0;j<8;j++)set(MagnetoProcessor::slotId(j,"model"),float((i==2048?20:70)-j));
     for(int k=0;k<block;k++){signal.setSample(0,k,float(.2*std::sin(.041*(i+k))));signal.setSample(1,k,float(.2*std::cos(.053*(i+k))));}
     auto begin=Clock::now();p.processBlock(signal,midi);double pct=100*std::chrono::duration<double>(Clock::now()-begin).count()*sr/block;
     if(i>=2048){++measured;if(pct>100)++late;worst=std::max(worst,pct);}
     unsigned count=0;for(unsigned j=0;j<8;j++){
      auto& slot=p.experimentalStages[j];bool active=slot[0][0].transitioning();if(active)++count;
      if(slot[0][1].transitioning()!=active||(j>=4&&(slot[1][0].transitioning()!=active||slot[1][1].transitioning()!=active)))return 198;
     }
     if(count>(sr>=192000.?1u:2u))return 199;
     for(int k=0;k<block;k++)for(int ch=0;ch<2;ch++){float v=signal.getSample(ch,k);if(!std::isfinite(v))return 200;result.push_back(v);}
    }
    if(p.transitionBudget.busy())return 201;
    for(unsigned j=0;j<8;j++)if(p.experimentalStages[j][0][0].activeModel()!=70-int(j))return 202;
    if(block==32)reference=std::move(result);else if(result!=reference)return 203;
    std::cout<<"BOUNDED_NATIVE rate="<<sr<<" block="<<block<<" route="<<route<<" deadline_exceedances="<<late<<" blocks="<<measured<<" max="<<worst<<std::endl;++cases;
   }
  }
  std::cout<<cases<<" full rack queued crossfade cases passed, timing observational"<<std::endl;return 0;
 }
 static int fullRackAllFactors(){
  int cases=0;
  // Same eight-machine state, same input, different callback partitions.
  // High-quality factors are tested functionally, not certified for realtime.
  auto render=[](double sr,int factor,int route,int block){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),1);set(MagnetoProcessor::slotId(j,"model"),float(j*10));set(MagnetoProcessor::slotId(j,"drive"),12);set(MagnetoProcessor::slotId(j,"mix"),float(60+j*5));}
   set("experimental_magnetic",1);set("magnetic_oversampling",float(factor));set("master_routing",float(route));set("magnetic_noise",1);p.prepareToPlay(sr,block);
   if(p.getLatencySamples()!=(factor?384:0))return std::vector<float>{};
   constexpr int N=2048;std::vector<float> result;result.reserve(N*2);juce::AudioBuffer<float> signal(2,block);juce::MidiBuffer midi;
   for(int i=0;i<N;i+=block){
    for(int k=0;k<block;k++){signal.setSample(0,k,float(.28*std::sin(.041*(i+k))));signal.setSample(1,k,float(.22*std::cos(.053*(i+k))));}
    p.processBlock(signal,midi);
    for(int k=0;k<block;k++)for(int ch=0;ch<2;ch++){float v=signal.getSample(ch,k);if(!std::isfinite(v))return std::vector<float>{};result.push_back(v);}
   }
   return result;
  };
  for(double sr:{44100.,48000.,96000.,192000.})for(int route=0;route<2;route++)for(int factor=0;factor<5;factor++){
   auto a=render(sr,factor,route,32),b=render(sr,factor,route,64);
   if(a.empty()||a!=b)return 204;
   double energy=0;for(float x:a)energy+=double(x)*x;if(energy<.001)return 205;++cases;
  }
  std::cout<<cases<<" eight-active-machine cases all factors, 32/64 block independence and PDC passed"<<std::endl;return 0;
 }
 static int magneticEndurance(){
  using Clock=std::chrono::steady_clock;
  struct Scenario{double sr;int block,factor,seconds;};
  const std::array<Scenario,3> scenarios{{{48000.,64,1,60},{192000.,32,0,30},{192000.,64,1,15}}};
  for(auto s:scenarios){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),1);set(MagnetoProcessor::slotId(j,"model"),float(j*10));set(MagnetoProcessor::slotId(j,"drive"),12);set(MagnetoProcessor::slotId(j,"mod_drive"),j%2?40:-40);}
   set("experimental_magnetic",1);set("magnetic_oversampling",float(s.factor));set("magnetic_noise",1);set("wow_mode",1);set("mechanical_personality",1);set("mod_depth",35);set("mod_rate",2);p.prepareToPlay(s.sr,s.block);
   const int latency=(s.factor?384:0)+int(std::ceil(s.sr*.004));if(p.getLatencySamples()!=latency)return 206;
   std::array<magneto::magnetic::FixedDelay<2048>,2> dry;for(auto& d:dry)d.prepare(unsigned(latency));
   juce::AudioBuffer<float> signal(2,s.block);juce::MidiBuffer midi;std::array<std::array<float,64>,2> expected{};
   const int nblocks=int(std::ceil(s.sr*s.seconds/s.block)),perSecond=int(std::ceil(s.sr/s.block));
   std::vector<double> timings;timings.reserve(size_t(nblocks));unsigned late=0,transitionLate=0,steadyLate=0,bypassed=0,changes=0;double max=0,energy=0;
   std::array<int,8> finalModels{};for(int j=0;j<8;j++)finalModels[size_t(j)]=j*10;
   for(int n=0;n<nblocks;n++){
    const int epoch=n/perSecond;
    const bool change=n>0&&n%perSecond==0&&n<nblocks-perSecond/2;
    if(change){
     ++changes;
     set("master_routing",float(epoch%2));set("route_balance",float((epoch%5-2)*30));set("route_direct",float((epoch%4)*10));
     set("wow_depth",float(20+(epoch%5)*20));set("mod_depth",float(20+(epoch%4)*15));set("mix",float(60+(epoch%3)*20));
     for(int j=0;j<8;j++){
      finalModels[size_t(j)]=(epoch*13+j*10)%80;
      set(MagnetoProcessor::slotId(j,"model"),float(finalModels[size_t(j)]));
      set(MagnetoProcessor::slotId(j,"speed"),float((epoch+j)%7));
      set(MagnetoProcessor::slotId(j,"drive"),float(6+((epoch+j)%4)*5));
      set(MagnetoProcessor::slotId(j,"mix"),float(60+((epoch+j)%5)*10));
     }
    }
    const bool bypass=(n%(perSecond*7))>=perSecond*3&&(n%(perSecond*7))<perSecond*3+8;
    for(int k=0;k<s.block;k++){
     const int sample=n*s.block+k;
     for(int ch=0;ch<2;ch++){
      const float v=float(.22*std::sin((ch==0?.041:.053)*sample)+.08*std::cos((ch==0?.127:.191)*sample));
      signal.setSample(ch,k,v);expected[size_t(ch)][size_t(k)]=dry[size_t(ch)].process(v);
     }
    }
    const bool before=s.factor&&p.transitionBudget.busy();
    const auto start=Clock::now();
    if(bypass)p.processBlockBypassed(signal,midi);else p.processBlock(signal,midi);
    const double pct=100*std::chrono::duration<double>(Clock::now()-start).count()*s.sr/s.block;
    if(p.getLatencySamples()!=latency)return 207;
    const bool during=change||(s.factor?(before||p.transitionBudget.busy()):(n%perSecond)*s.block<int(std::ceil(s.sr*.02))&&epoch>0);
    timings.push_back(pct);max=std::max(max,pct);if(pct>100){++late;if(during)++transitionLate;else ++steadyLate;}
    if(bypass)++bypassed;
    for(int k=0;k<s.block;k++)for(int ch=0;ch<2;ch++){
     const float v=signal.getSample(ch,k);
     if(!std::isfinite(v))return 208;
     if(bypass&&v!=expected[size_t(ch)][size_t(k)])return 209;
     energy+=double(v)*v;
    }
   }
   if(s.factor&&p.transitionBudget.busy())return 210;
   for(int j=0;j<8;j++)if(p.experimentalStages[size_t(j)][0][0].activeModel()!=finalModels[size_t(j)]||p.experimentalStages[size_t(j)][0][0].transitioning())return 211;
   if(energy<=0||!changes||!bypassed)return 212;
   std::sort(timings.begin(),timings.end());
   std::cout<<"MAGNETIC_ENDURANCE rate="<<s.sr<<" block="<<s.block<<" factor="<<(1<<s.factor)<<" audio_seconds="<<double(nblocks)*s.block/s.sr<<" blocks="<<nblocks<<" model_batches="<<changes<<" bypass_blocks="<<bypassed<<" p50="<<timings[timings.size()/2]<<" p99="<<timings[size_t(.99*(timings.size()-1))]<<" p999="<<timings[size_t(.999*(timings.size()-1))]<<" max="<<max<<" deadline_exceedances="<<late<<" transition_late="<<transitionLate<<" steady_late="<<steadyLate<<std::endl;
   p.releaseResources();
  }
  std::cout<<"105 audio-seconds endurance across three scenarios, finite signal, exact host bypass and final model settlement passed; timing observational only"<<std::endl;return 0;
 }
 static int acousticEvidence(const juce::File& dir){
  constexpr int rate=48000,block=128,N=96000;constexpr double pi=3.14159265358979323846;
  using Stereo=std::array<std::vector<float>,2>;
  Stereo dry;for(auto& channel:dry)channel.resize(N);
  // Original synthetic musical material: bass, chords, decaying transients,
  // high-frequency content, stereo variation, and a final silent section.
  for(int i=0;i<N;i++){
   const double t=double(i)/rate,beat=std::fmod(t,.25),env=std::exp(-beat*30.);
   const double gate=std::min(1.,std::min(t*100.,std::max(0.,(1.8-t)*100.)));
   const double bass=.13*std::sin(2*pi*73.416*t);
   const double chord=.045*(std::sin(2*pi*220*t)+std::sin(2*pi*277.183*t)+std::sin(2*pi*329.628*t));
   const double drum=.16*env*std::sin(2*pi*(55*beat+6*(1-std::exp(-beat*40.))));
   dry[0][i]=float(gate*(bass+chord+drum+.025*env*std::sin(2*pi*6311*t)));
   dry[1][i]=float(gate*(bass+.85*chord+drum+.022*env*std::sin(2*pi*7919*t+.8)));
  }
  auto writeWav=[&](const juce::String& name,const Stereo& data,double gain){
   auto file=dir.getChildFile(name);file.deleteFile();juce::FileOutputStream stream(file);
   if(!stream.openedOk())return false;
   stream.write("RIFF",4);stream.writeInt(36+N*4);stream.write("WAVEfmt ",8);stream.writeInt(16);
   stream.writeShort(1);stream.writeShort(2);stream.writeInt(rate);stream.writeInt(rate*4);stream.writeShort(4);stream.writeShort(16);
   stream.write("data",4);stream.writeInt(N*4);
   for(int i=0;i<N;i++)for(int ch=0;ch<2;ch++){
    const double v=double(data[size_t(ch)][size_t(i)])*gain;
    if(!std::isfinite(v)||std::abs(v)>1.)return false;
    if(!stream.writeShort(short(std::lround(v*32767.))))return false;
   }
   stream.flush();return stream.getStatus().wasOk()&&file.getSize()==44+N*4;
  };
  auto stats=[](const Stereo& data){
   double e=0,peak=0,dc=0;for(auto& ch:data)for(float v:ch){e+=double(v)*v;peak=std::max(peak,std::abs(double(v)));dc+=v;}
   return std::array<double,3>{std::sqrt(e/(2*N)),peak,dc/(2*N)};
  };
  auto render=[&](int model,int factor,float drive,const Stereo& source){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
   for(int j=0;j<8;j++){set(MagnetoProcessor::slotId(j,"active"),j==0?1:0);set(MagnetoProcessor::slotId(j,"model"),float(model));set(MagnetoProcessor::slotId(j,"drive"),drive);}
   set("experimental_magnetic",1);set("magnetic_oversampling",float(factor));p.prepareToPlay(rate,block);
   const int latency=p.getLatencySamples();Stereo result;for(auto& ch:result)ch.resize(N);
   juce::AudioBuffer<float> signal(2,block);juce::MidiBuffer midi;
   for(int start=0;start<N+latency;start+=block){
    for(int k=0;k<block;k++)for(int ch=0;ch<2;ch++)signal.setSample(ch,k,start+k<N?source[size_t(ch)][size_t(start+k)]:0.f);
    p.processBlock(signal,midi);
    for(int k=0;k<block;k++){const int index=start+k-latency;if(index>=0&&index<N)for(int ch=0;ch<2;ch++)result[size_t(ch)][size_t(index)]=signal.getSample(ch,k);}
   }
   return result;
  };
  auto csvFile=dir.getChildFile("acoustic-metrics.csv");csvFile.deleteFile();juce::FileOutputStream csv(csvFile);
  if(!csv.openedOk()||!csv.writeText("model,factor,drive,rms,peak,dc,crest_db,delta_rms,matched_gain_db\n",false,false,"\n"))return 213;
  const auto baseline=stats(dry);
  // Common gain leaves headroom while retaining actual output level differences.
  if(!writeWav("acoustic-dry.wav",dry,.5))return 214;
  auto save=[&](int model,int factor,float drive,bool matched){
   auto result=render(model,factor,drive,dry);auto st=stats(result);
   if(!std::isfinite(st[0])||!std::isfinite(st[1])||!std::isfinite(st[2])||st[0]<=0||st[1]<=0||st[1]>2.)return false;
   double delta=0;for(int ch=0;ch<2;ch++)for(int i=0;i<N;i++){const double v=double(result[size_t(ch)][size_t(i)])-dry[size_t(ch)][size_t(i)];delta+=v*v;}
   const double gain=baseline[0]/st[0];const double crest=20*std::log10(st[1]/st[0]);
   const auto name="acoustic-model-"+juce::String(model+1).paddedLeft('0',2)+"-x"+juce::String(1<<factor)+"-drive"+juce::String(int(drive));
   if(!writeWav(name+".wav",result,.5))return false;
   if(matched&&!writeWav(name+"-rms-matched.wav",result,.5*gain))return false;
   return csv.writeText(juce::String::formatted("%d,%d,%.0f,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g",model+1,1<<factor,double(drive),st[0],st[1],st[2],crest,std::sqrt(delta/(2*N)),20*std::log10(gain))+"\n",false,false,"\n");
  };
  for(int id=0;id<80;id++)if(!save(id,0,12,id%8==0))return 215;
  for(int id:{0,32,72})for(int factor:{1,2})for(float drive:{6.f,18.f})if(!save(id,factor,drive,false))return 216;
  csv.flush();if(!csv.getStatus().wasOk())return 217;
  std::cout<<"ACOUSTIC_EVIDENCE 80 model renders, 12 factor/drive comparisons, 10 RMS-matched versions and dry reference; synthetic stimulus, not listening certification"<<std::endl;
  return 0;
 }
 static int fullState(){
  MagnetoProcessor source,restored;
  const auto params=source.getParameters();
  if(params.isEmpty()||restored.getParameters().size()!=params.size())return 111;
  // Host-facing normalised values must represent legal discrete/stepped values.
  // Three passes also exercise both states of every boolean.
  for(int pass=0;pass<3;++pass){
   std::vector<float> expectedRaw,expectedNormal;
   std::vector<juce::String> ids;
   for(int i=0;i<params.size();++i){
    auto* p=dynamic_cast<juce::RangedAudioParameter*>(params[i]);if(!p)return 119;
    const auto id=p->getParameterID();
    float n=pass==0?0.f:pass==1?1.f:float((i%7)+1)/8.f;
    float legal=p->getNormalisableRange().snapToLegalValue(p->convertFrom0to1(n));
    float normalized=p->convertTo0to1(legal);
    p->setValueNotifyingHost(normalized);
    auto* raw=source.parameters.getRawParameterValue(id);if(!raw)return 119;
    if(std::abs(raw->load()-legal)>1.e-5f){
     std::cerr<<"Source parameter rejected legal value "<<id<<" expected "<<legal<<" actual "<<raw->load()<<std::endl;return 120;
    }
    ids.push_back(id);expectedRaw.push_back(raw->load());expectedNormal.push_back(p->getValue());
   }
   juce::MemoryBlock state;source.getStateInformation(state);if(state.getSize()==0)return 110;
   restored.setStateInformation(state.getData(),int(state.getSize()));
   for(size_t i=0;i<ids.size();++i){
    auto* p=restored.parameters.getParameter(ids[i]);auto* raw=restored.parameters.getRawParameterValue(ids[i]);
    if(!p||!raw||!std::isfinite(raw->load())||!std::isfinite(p->getValue())||
       std::abs(raw->load()-expectedRaw[i])>1.e-5f||std::abs(p->getValue()-expectedNormal[i])>1.e-5f){
     std::cerr<<"State mismatch "<<ids[i]<<" pass "<<pass<<" expected raw "<<expectedRaw[i]<<" actual "<<(raw?raw->load():-9999.f)<<" expected normalized "<<expectedNormal[i]<<" actual "<<(p?p->getValue():-9999.f)<<std::endl;return 112;
    }
   }
   std::cout<<ids.size()<<" parameter IDs survived binary state roundtrip pass "<<pass+1<<std::endl;
  }
  return 0;
 }
 static int tenPages(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){
  auto saved=p.parameters.copyState();
  const char* names[]={"rack","machines","lab","routing","modulation","analyzers","presets","intelligence","history","settings"};
  std::array<juce::Component*,10> probes{&e.cards[0].machine,&e.machineSearch,&e.labSlot,&e.routeMode,&e.lfoShape,&e.deltaButton,&e.presetLabSlot,&e.advisorSlot,&e.historyModel,&e.settingsAnimations};
  juce::PNGImageFormat png;
  int count=0;
  for(auto size:{std::pair<int,int>{960,600},{1280,800},{1366,768},{1568,986},{1870,1176},{1920,1080}}){
   e.setSize(size.first,size.second);
   for(int page=0;page<10;page++){
    if(!e.tabs[size_t(page)].onClick)return 113;
    e.tabs[size_t(page)].onClick();
    auto z=magneto::ui::layout(size.first,size.second)[3];juce::Rectangle<int> content(z.x,z.y,z.w,z.h);
    for(int j=0;j<10;j++){auto* el=probes[size_t(j)];if(el->isVisible()!=(j==page)){std::cerr<<"Page visibility mismatch "<<page+1<<" probe "<<j+1<<std::endl;return 114;}if(j==page){auto b=el->getBounds();if(b.getWidth()<8||b.getHeight()<8||!content.contains(b)){std::cerr<<"Page probe outside content "<<page+1<<" "<<size.first<<"x"<<size.second<<" "<<b.toString()<<std::endl;return 115;}}}
    if(e.settingsOversampling.isVisible()!=(page==9)||e.settingsPersonality.isVisible()!=(page==9))return 185;
    if(page==9){auto b=e.settingsPersonality.getBounds();if(b.getHeight()<8||!content.contains(b)||b.intersects(e.settingsWowDepth.getBounds()))return 195;}
    if(page==9){auto b=e.settingsOversampling.getBounds();if(b.getHeight()<8||!content.contains(b)||b.intersects(e.settingsNoise.getBounds()))return 186;}
    if(e.settingsNoise.isVisible()!=(page==9)||e.settingsWow.isVisible()!=(page==9)||e.settingsWowDepth.isVisible()!=(page==9))return 147;
    if(page==9){auto a=e.settingsWow.getBounds(),b=e.settingsWowDepth.getBounds();if(a.getHeight()<8||b.getHeight()<8||!content.contains(a)||!content.contains(b)||a.intersects(b)||a.intersects(e.settingsAnimations.getBounds()))return 155;}
    if(page==9){auto b=e.settingsNoise.getBounds();if(b.getHeight()<8||!content.contains(b)||b.intersects(e.settingsMagnetic.getBounds()))return 148;}
    for(int j=0;j<10;j++)if(e.tabs[size_t(j)].getToggleState()!=(j==page)||e.tabs[size_t(j)].getTooltip().isEmpty())return 116;
    // Inspect all visible interactive direct children inside the content band.
    std::vector<juce::Component*> controls;
    for(int j=0;j<e.getNumChildComponents();j++){
     auto* el=e.getChildComponent(j);if(!el->isVisible())continue;
     if(!dynamic_cast<juce::Button*>(el)&&!dynamic_cast<juce::Slider*>(el)&&!dynamic_cast<juce::ComboBox*>(el)&&!dynamic_cast<juce::TextEditor*>(el)&&!dynamic_cast<juce::ScrollBar*>(el))continue;
     const auto b=el->getBounds();if(!b.intersects(content))continue;
     if(!content.contains(b)||b.getWidth()<8||b.getHeight()<8){std::cerr<<"UI bounds page="<<page+1<<" size="<<size.first<<"x"<<size.second<<" "<<b.toString()<<std::endl;return 218;}
     for(auto* prev:controls)if(prev->getBounds().intersects(b)){std::cerr<<"UI overlap page="<<page+1<<" size="<<size.first<<"x"<<size.second<<" "<<prev->getBounds().toString()<<" / "<<b.toString()<<std::endl;return 219;}
     controls.push_back(el);
    }
    if(page==0)for(auto& card:e.cards){if(card.machine.getTooltip().isEmpty()||card.speed.getTooltip().isEmpty())return 220;for(auto& knob:card.controls)if(knob.getTooltip().isEmpty()||knob.getTextBoxWidth()>knob.getWidth())return 221;}
    if(page==2)for(auto& knob:e.labKnobs)if(knob.getTooltip().isEmpty()||knob.getTextBoxWidth()>knob.getWidth())return 222;
    auto image=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);
    auto file=dir.getChildFile("ten-"+juce::String(names[page])+"-"+juce::String(size.first)+"x"+juce::String(size.second)+".png");file.deleteFile();juce::FileOutputStream stream(file);
    if(!image.isValid()||!stream.openedOk()||!png.writeImageToStream(image,stream))return 117;stream.flush();++count;
   }
  }
  p.parameters.replaceState(saved);e.tabs[0].onClick();std::cout<<count<<" native page/size navigation captures completed"<<std::endl;return count==60?0:118;
 }
 static int compact(MagnetoEditor& e){
  for(auto size:{std::pair<int,int>{960,600},{1280,800},{1568,986},{1870,1176}}){
   e.setSize(size.first,size.second);auto zones=magneto::ui::layout(size.first,size.second);
   for(int i=0;i<8;i++){
    auto q=magneto::ui::slot(zones[3],i);juce::Rectangle<int> bounds(q.x,q.y,q.w,q.h);auto& card=e.cards[size_t(i)];
    std::array<juce::Component*,9> controls{&card.machine,&card.power,&card.speed,&card.edit,&card.replace,&card.menu,&card.controls[0],&card.controls[1],&card.controls[2]};
    std::vector<juce::Component*> all(controls.begin(),controls.end());all.push_back(&card.controls[3]);
    for(size_t j=0;j<all.size();j++){auto b=all[j]->getBounds();if(b.getWidth()<12||b.getHeight()<10||!bounds.contains(b)){std::cerr<<"Bounds failure at "<<size.first<<"x"<<size.second<<" slot "<<i+1<<" control "<<j<<" "<<b.toString()<<std::endl;return 31;}for(size_t k=0;k<j;k++)if(b.intersects(all[k]->getBounds())){std::cerr<<"Overlap at "<<size.first<<"x"<<size.second<<" slot "<<i+1<<" controls "<<j<<"/"<<k<<std::endl;return 32;}}
   }
   for(auto* b:{&e.rewind,&e.stop,&e.play,&e.pause,&e.fast})if(int(b->getProperties().getWithDefault("transportIcon",0))==0)return 33;
   for(auto* b:{&e.searchPreset,&e.favourite,&e.undo,&e.redo})if(int(b->getProperties().getWithDefault("transportIcon",0))<7)return 34;
   auto checkBand=[&](int band,const std::vector<juce::Component*>& controls){
     auto z=zones[size_t(band)];juce::Rectangle<int> area(z.x,z.y,z.w,z.h);
     for(size_t j=0;j<controls.size();j++){auto b=controls[j]->getBounds();if(b.getWidth()<8||b.getHeight()<8||!area.contains(b)){std::cerr<<"Permanent band "<<band<<" control "<<j<<" bounds failure "<<size.first<<"x"<<size.second<<std::endl;return false;}for(size_t k=0;k<j;k++)if(b.intersects(controls[k]->getBounds())){std::cerr<<"Permanent band "<<band<<" overlap "<<j<<"/"<<k<<std::endl;return false;}}return true;
   };
   if(!checkBand(0,{&e.prevPreset,&e.preset,&e.nextPreset,&e.searchPreset,&e.savePreset,&e.favourite,&e.ab,&e.copyAB,&e.undo,&e.redo,&e.active,&e.presetSearch}))return 35;
   std::vector<juce::Component*> tabs;for(auto& t:e.tabs)tabs.push_back(&t);if(!checkBand(1,tabs))return 36;
   if(!checkBand(2,{&e.rewind,&e.stop,&e.play,&e.pause,&e.fast,&e.hostSync}))return 37;
   std::vector<juce::Component*> master{&e.masterRouting,&e.protect};for(auto& k:e.knobs)master.push_back(&k);for(auto& l:e.labels)master.push_back(&l);if(!checkBand(4,master))return 38;
   std::cout<<"38 permanent controls checked at "<<size.first<<"x"<<size.second<<std::endl;
   std::cout<<"Native rack bounds and header icon configuration "<<size.first<<"x"<<size.second<<" passed"<<std::endl;
  }
  return 0;
 }
 static int catalog(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){
  auto saved=p.parameters.copyState();e.tabs[1].onClick();e.machineCategory=-1;e.machineSearch.clear();e.refreshMachines(true);
  if(e.machineMatches.size()!=80)return 60;e.scrollBarMoved(&e.machineScroll,25);if(e.machinePage!=25||e.machineMatches[size_t(e.machinePage*3+4)]!=79)return 68;e.refreshMachines(true);
  for(int category=0;category<10;category++){e.machineCategory=category;e.refreshMachines(true);if(e.machineMatches.size()!=8||e.machineMatches.front()!=category*8)return 61;}
  e.machineCategory=-1;e.machineSearch.setText("Swiss Studio 800",true);e.refreshMachines(true);if(e.machineMatches.size()!=1||e.machineMatches.front()!=0)return 62;
  e.machineSearch.setText("no such machine 999",true);e.refreshMachines(true);if(!e.machineMatches.empty())return 63;
  e.machineSearch.clear();e.refreshMachines(true);e.machineTarget.setSelectedId(8,juce::dontSendNotification);e.loadMachine(9);
  if(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(7,"model"))->load()!=9||p.parameters.getRawParameterValue(MagnetoProcessor::slotId(7,"active"))->load()!=1)return 64;
  p.parameters.replaceState(saved);e.machineTarget.setSelectedId(1,juce::dontSendNotification);e.refreshMachines(true);
  for(auto size:{std::pair<int,int>{1870,1176},{960,600}}){e.setSize(size.first,size.second);auto image=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("machines-"+juce::String(size.first)+"x"+juce::String(size.second)+".png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(image,stream))return 65;stream.flush();}
  e.openHistory(9);if(e.page!=8||e.historyModel.getSelectedId()!=10||!e.historyModel.isVisible()||e.machineSearch.isVisible())return 66;
  e.openHistory(0);e.setSize(1870,1176);auto hist=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto hf=dir.getChildFile("history-1870x1176.png");hf.deleteFile();juce::FileOutputStream hs(hf);juce::PNGImageFormat hp;if(!hs.openedOk()||!hp.writeImageToStream(hist,hs))return 67;hs.flush();
  e.page=0;e.showRack();std::cout<<"Catalog search, categories, target loading, history link and captures passed"<<std::endl;return 0;
 }
 static int lab(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){
  auto saved=p.parameters.copyState();e.tabs[2].onClick();
  for(int i=0;i<8;i++){e.labSlot.setSelectedId(i+1,juce::dontSendNotification);e.bindLab();e.labKnobs[0].setValue(3.5f,juce::sendNotificationSync);
   if(std::abs(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(i,"input"))->load()-3.5f)>.11f)return 70;
   e.labSpeed.setSelectedId(3,juce::sendNotificationSync);if(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(i,"speed"))->load()!=2)return 71;
   const char* keys[]={"drive","output","mix"};const float vals[]={6.f,-4.f,35.f};for(int j=0;j<3;j++){e.labKnobs[size_t(j+1)].setValue(vals[j],juce::sendNotificationSync);if(std::abs(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(i,keys[j]))->load()-vals[j])>.11f)return 73;}
   e.labActive.setToggleState(false,juce::sendNotificationSync);if(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(i,"active"))->load()!=0)return 74;
  }
  p.parameters.replaceState(saved);e.labSlot.setSelectedId(1,juce::dontSendNotification);e.bindLab();
  for(auto size:{std::pair<int,int>{1870,1176},{960,600}}){e.setSize(size.first,size.second);auto image=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("lab-"+juce::String(size.first)+"x"+juce::String(size.second)+".png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(image,stream))return 72;stream.flush();}
  e.page=0;e.showRack();std::cout<<"Tape lab slot attachments and native snapshots passed"<<std::endl;return 0;
 }
 static int headerPresetNavigation(MagnetoEditor& e,MagnetoProcessor& p){
  auto saved=p.parameters.copyState();e.presetSearch.clear();e.refreshPresetList();
  std::vector<int> ids{2,3,4};for(int id=magneto::presets::first;id<=magneto::presets::last;++id)ids.push_back(id);
  e.preset.setSelectedId(1,juce::dontSendNotification);
  auto verify=[&](int id){if(e.preset.getSelectedId()!=id)return false;
   if(id>=magneto::presets::first){auto x=magneto::presets::entry(id-magneto::presets::first);return p.parameters.getRawParameterValue(MagnetoProcessor::slotId(0,"model"))->load()==float(x.model)&&std::abs(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(0,"drive"))->load()-x.drive)<.11f;}
   return true;};
  for(int id:ids){e.nextPreset.onClick();if(!verify(id)){std::cerr<<"Header next failed at "<<id<<std::endl;return 243;}}
  e.nextPreset.onClick();if(!verify(ids.front()))return 244;
  for(auto it=ids.rbegin();it!=ids.rend();++it){e.prevPreset.onClick();if(!verify(*it)){std::cerr<<"Header previous failed at "<<*it<<std::endl;return 245;}}
  e.prevPreset.onClick();if(!verify(ids.back()))return 246;
  e.presetSearch.setText("Swiss Studio 800",false);e.refreshPresetList();e.preset.setSelectedId(magneto::presets::first,juce::dontSendNotification);
  for(int i=1;i<5;i++){e.nextPreset.onClick();if(!verify(magneto::presets::first+i))return 247;}
  e.nextPreset.onClick();if(!verify(magneto::presets::first))return 248;
  e.presetSearch.clear();e.refreshPresetList();p.parameters.replaceState(saved);e.preset.setSelectedId(1,juce::dontSendNotification);
  std::cout<<"Header preset arrows: 403 presets both directions, wrap and filtered navigation passed"<<std::endl;return 0;
 }
 static int factoryBank(MagnetoEditor& e,MagnetoProcessor& p){
  auto saved=p.parameters.copyState();e.presetSearch.clear();e.refreshPresetList();if(e.preset.getNumItems()!=405)return 120;
  for(int i=0;i<magneto::presets::count;i++){
   auto x=magneto::presets::entry(i);
   // Deliberately dirty every slot before every recall, not just the first.
   for(int j=0;j<8;j++){e.setSlotValue(j,"active",1);e.setSlotValue(j,"mod_drive",j%2?75.f:-75.f);}
   e.loadPreset(i+magneto::presets::first);
   auto read=[&](int slot,const char* key){return p.parameters.getRawParameterValue(MagnetoProcessor::slotId(slot,key))->load();};
   if(read(0,"model")!=x.model||std::abs(read(0,"drive")-x.drive)>.11f||std::abs(read(0,"input")-x.input)>.11f||std::abs(read(0,"output")-x.output)>.11f||std::abs(read(0,"mix")-x.mix)>.11f||read(0,"active")!=1)return 121;
   for(int j=0;j<8;j++)for(auto* key:{"active","mod_drive"}){
    auto id=MagnetoProcessor::slotId(j,key);auto* param=p.parameters.getParameter(id);
    float target=juce::String(key)=="active"&&j==0?1.f:0.f;
    float normalized=param->convertTo0to1(target),canonical=param->convertFrom0to1(normalized),actual=read(j,key);
    if(!std::isfinite(actual)||std::abs(canonical-target)>1.e-5f||std::abs(actual-canonical)>1.e-5f||std::abs(param->getValue()-normalized)>1.e-5f){
     std::cerr<<"Factory preset "<<i<<" parameter "<<id<<" target "<<target<<" canonical "<<canonical<<" raw "<<actual<<" normalized "<<param->getValue()<<" expected "<<normalized<<std::endl;return 122;
    }
   }
  }
  e.presetSearch.setText("Swiss Studio 800",true);e.refreshPresetList();if(e.preset.getNumItems()!=5)return 123;e.presetSearch.clear();e.refreshPresetList();p.parameters.replaceState(saved);e.preset.setSelectedId(1,juce::dontSendNotification);std::cout<<"400 factory preset entries loaded and checked"<<std::endl;return 0;
 }
 static int presets(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){auto saved=p.parameters.copyState();e.tabs[6].onClick();e.presetLabSlot.setSelectedId(1,juce::dontSendNotification);e.applyLabValues({0,0,0,20});e.captureLab(false);e.applyLabValues({8,12,-4,80});e.captureLab(true);e.morph.setValue(50,juce::sendNotificationSync);auto v=e.readLabValues();if(std::abs(v[0]-4)>.11f||std::abs(v[1]-6)>.11f||std::abs(v[2]+2)>.11f||std::abs(v[3]-50)>.11f)return 92;e.lockMix.setToggleState(true,juce::dontSendNotification);e.variationIntensity.setValue(100,juce::dontSendNotification);e.varyLab();if(std::abs(e.readLabValues()[3]-50)>.11f)return 93;e.variationIntensity.setValue(0,juce::dontSendNotification);auto before=e.readLabValues();e.varyLab();if(before!=e.readLabValues())return 94;e.setSize(1870,1176);auto im=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("presets-1870x1176.png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(im,stream))return 95;stream.flush();p.parameters.replaceState(saved);e.tabs[0].onClick();return 0;}
 static int settings(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){auto saved=p.parameters.copyState();e.tabs[9].onClick();e.settingsAnimations.setToggleState(false,juce::sendNotificationSync);if(p.parameters.getRawParameterValue("visual_animations")->load()!=0)return 100;auto pos=e.cards[0].reels.frame().position;e.advanceVisualTransport(1.0);if(e.cards[0].reels.frame().position!=pos)return 101;e.settingsProtection.setToggleState(true,juce::sendNotificationSync);if(p.parameters.getRawParameterValue("master_protect")->load()!=1)return 102;e.setSize(1870,1176);auto im=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("settings-1870x1176.png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(im,stream))return 103;stream.flush();p.parameters.replaceState(saved);e.tabs[0].onClick();return 0;}
 static int deltaQA(){
  MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* a=p.parameters.getParameter(key);a->setValueNotifyingHost(a->convertTo0to1(v));};
  for(int i=0;i<8;i++)set(MagnetoProcessor::slotId(i,"active"),0);
  set("monitor_delta",1);p.prepareToPlay(48000,1024);juce::AudioBuffer<float> signal(2,1024);juce::MidiBuffer midi;
  for(int i=0;i<1024;i++)for(int ch=0;ch<2;ch++)signal.setSample(ch,i,.25f);p.processBlock(signal,midi);if(signal.getMagnitude(0,1024)>1.e-6f)return 88;
  set("output",6);p.prepareToPlay(48000,1024);for(int i=0;i<1024;i++)for(int ch=0;ch<2;ch++)signal.setSample(ch,i,.25f);p.processBlock(signal,midi);if(std::abs(signal.getSample(0,0)-.25f*(std::pow(10.f,.3f)-1))>.0001f)return 89;
  return 0;
 }
 static int intelligence(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){auto saved=p.parameters.copyState();p.prepareToPlay(48000,480);juce::AudioBuffer<float> signal(2,480);signal.clear();juce::MidiBuffer midi;p.processBlock(signal,midi);e.tabs[7].onClick();e.analyzeSignal();if(e.advice.valid)return 96;for(int i=0;i<480;i++)for(int ch=0;ch<2;ch++)signal.setSample(ch,i,.1f);p.processBlock(signal,midi);e.analyzeSignal();if(!e.advice.valid)return 97;e.applySuggestion(1);if(std::abs(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(0,"drive"))->load()-e.advice.drive[1])>.11f)return 98;e.setSize(1870,1176);auto im=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("intelligence-1870x1176.png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(im,stream))return 99;stream.flush();p.parameters.replaceState(saved);p.releaseResources();e.tabs[0].onClick();return 0;}
 static int analyzers(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){
 auto saved=p.parameters.copyState();auto* active=p.parameters.getParameter("master_active");active->setValueNotifyingHost(0);p.prepareToPlay(48000,480);
 juce::AudioBuffer<float> signal(2,480);juce::MidiBuffer midi;for(int i=0;i<480;i++){float v=.5f*std::sin(float(i)*juce::MathConstants<float>::twoPi/48.f);signal.setSample(0,i,v);signal.setSample(1,i,v);}p.processBlock(signal,midi);
 if(std::abs(p.peak(0)-.5f)>.001f||std::abs(p.crest()-3.0103f)>.02f||std::abs(p.stereoCorrelation()-1)>.001f)return 85;
 for(int i=0;i<480;i++)signal.setSample(1,i,-signal.getSample(0,i));p.processBlock(signal,midi);if(std::abs(p.stereoCorrelation()+1)>.001f)return 86;
 e.tabs[5].onClick();for(int i=0;i<4;i++)e.vu[size_t(i)]=p.meter(i%2,i>=2);e.setSize(1870,1176);auto im=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("analyzers-1870x1176.png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(im,stream))return 87;stream.flush();p.parameters.replaceState(saved);p.releaseResources();e.tabs[0].onClick();return 0;
 }
 static int modulationAudio(){
  auto render=[](double sr,int block,int shape,float depth,float route,int slot){
   MagnetoProcessor p;auto set=[&](juce::String key,float v){auto* param=p.parameters.getParameter(key);param->setValueNotifyingHost(param->convertTo0to1(v));};
   for(int i=0;i<8;i++){set(MagnetoProcessor::slotId(i,"active"),i==slot?1.f:0.f);set(MagnetoProcessor::slotId(i,"drive"),12);}
   set("mod_rate",2);set("mod_shape",float(shape));set("mod_depth",depth);set(MagnetoProcessor::slotId(slot,"mod_drive"),route);p.prepareToPlay(sr,block);
   std::vector<float> out;int total=int(sr*.12);out.reserve(size_t(total));juce::MidiBuffer midi;
   for(int offset=0;offset<total;offset+=block){int n=juce::jmin(block,total-offset);juce::AudioBuffer<float> buf(2,n);for(int i=0;i<n;i++)for(int ch=0;ch<2;ch++)buf.setSample(ch,i,.8f);p.processBlock(buf,midi);for(int i=0;i<n;i++)out.push_back(buf.getSample(0,i));}
   return out;
  };
  int passed=0;
  for(double sr:{44100.,48000.,96000.,192000.})for(int shape=0;shape<4;shape++){
   int slot=(shape+int(sr/1000))%8;auto ref=render(sr,127,shape,0,100,slot);auto muted=render(sr,127,shape,100,0,slot);auto pos=render(sr,127,shape,100,100,slot);auto neg=render(sr,127,shape,100,-100,slot);auto split=render(sr,512,shape,100,100,slot);
   float effect=0,polarity=0;
   for(size_t i=0;i<ref.size();i++){if(!std::isfinite(pos[i])||!std::isfinite(neg[i])||std::abs(ref[i]-muted[i])>1.e-6f||std::abs(pos[i]-split[i])>1.e-6f)return 90;effect=std::max(effect,std::abs(pos[i]-ref[i]));polarity=std::max(polarity,std::abs(pos[i]-neg[i]));}
   if(effect<.001f||polarity<.001f)return 91;++passed;
  }
  std::cout<<passed<<" modulation audio cases: neutral routes, audible effect, polarity, block independence passed"<<std::endl;return 0;
 }
 static int browserAndLanguage(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){
  auto saved=p.parameters.copyState();auto original=e.browserDirectory;
  auto folder=dir.getChildFile("browser-test-"+juce::Uuid().toString());e.browserDirectory=folder;
  e.openBrowser(true);e.browserSource.setSelectedId(2,juce::sendNotificationSync);if(e.getNumRows()!=400)return 230;
  e.browserCategory.setSelectedId(2,juce::sendNotificationSync);if(e.getNumRows()!=40)return 231;
  e.browserTag.setSelectedId(2,juce::sendNotificationSync);if(e.getNumRows()!=8)return 232;
  e.browserSearch.setText("Swiss Studio 800",true);e.refreshBrowser();if(e.getNumRows()!=1)return 233;
  e.browserSearch.clear();e.browserCategory.setSelectedId(1,juce::dontSendNotification);e.browserTag.setSelectedId(1,juce::dontSendNotification);e.refreshBrowser();
  e.browserName.setText("QA preset 1");e.browserTags.setText("Warm, drums");if(!e.saveNamedPreset())return 234;
  e.browserName.setText("QA preset 2");e.browserTags.setText("Texture");if(!e.saveNamedPreset())return 235;
  e.browserSource.setSelectedId(3,juce::sendNotificationSync);if(e.getNumRows()!=2)return 236;
  int custom=e.browserTagKeys.indexOf("drums",true);if(custom<5)return 241;e.browserTag.setSelectedId(custom+2,juce::sendNotificationSync);if(e.getNumRows()!=1)return 242;e.browserTag.setSelectedId(1,juce::sendNotificationSync);
  e.browserList.selectRow(0);e.toggleBrowserFavourite();e.browserSource.setSelectedId(4,juce::sendNotificationSync);bool found=false;for(auto& row:e.browserEntries)if(row.id==0&&row.fav)found=true;if(!found)return 237;
  e.browserSource.setSelectedId(3,juce::sendNotificationSync);e.browserList.selectRow(0);e.loadBrowserSelection();
  e.applyLanguage(true,false);if(e.lfoShape.getItemText(2)!="Square"||e.tabs[9].getTooltip()!="SETTINGS"||e.browserClose.getButtonText()!="Close")return 238;
  e.applyLanguage(false,false);if(e.lfoShape.getItemText(2)!=juce::String("Carr")+juce::String::charToString(0xe9)||e.browserClose.getButtonText()!="Fermer")return 239;
  e.browserSource.setSelectedId(2,juce::sendNotificationSync);e.setSize(1280,800);e.openBrowser(true);auto im=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);juce::PNGImageFormat png;auto file=dir.getChildFile("preset-browser-1280x800.png");file.deleteFile();juce::FileOutputStream stream(file);if(!stream.openedOk()||!png.writeImageToStream(im,stream))return 240;stream.flush();
  e.openBrowser(false);folder.deleteRecursively();e.browserDirectory=original;p.parameters.replaceState(saved);e.tabs[0].onClick();return 0;
 }
 static int frenchAndWaveforms(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){
  auto saved=p.parameters.copyState();e.setSize(1280,800);e.tabs[4].onClick();
  auto expectedSquare=juce::String("Carr")+juce::String::charToString(0xe9);
  if(e.lfoShape.getItemText(2)!=expectedSquare)return 223;
  auto accent=juce::String::charToString(0xe9);
  if(!e.settingsNoise.getButtonText().contains(accent)||!e.listenA.getButtonText().startsWithChar(0xc9)||
     !e.settingsOversampling.getTitle().contains(accent)||!e.tabs[9].getTooltip().containsChar(0xc9))return 224;
  auto graph=e.modulationGraphBounds();juce::PNGImageFormat png;
  std::array<juce::Image,4> images;
  for(int id=1;id<=4;id++){
   e.lfoShape.setSelectedId(id,juce::sendNotificationSync);
   if(e.page!=4||e.modulationPreviewShape!=id-1||p.parameters.getRawParameterValue("mod_shape")->load()!=float(id-1))return 225;
   images[size_t(id-1)]=e.createComponentSnapshot(graph,true,1.f);
   if(!images[size_t(id-1)].isValid())return 226;
   auto file=dir.getChildFile("modulation-wave-"+juce::String(id)+".png");file.deleteFile();juce::FileOutputStream stream(file);
   if(!stream.openedOk()||!png.writeImageToStream(images[size_t(id-1)],stream))return 227;stream.flush();
  }
  for(int i=1;i<4;i++)for(int j=0;j<i;j++){
   int changed=0;for(int y=0;y<graph.getHeight();y++)for(int x=0;x<graph.getWidth();x++)
    if(images[size_t(i)].getPixelAt(x,y)!=images[size_t(j)].getPixelAt(x,y))++changed;
   if(changed<20)return 228;
  }
  auto* parameter=p.parameters.getParameter("mod_shape");
  for(int id:{0,2,1,3}){
   parameter->setValueNotifyingHost(parameter->convertTo0to1(float(id)));
   // APVTS updates synchronously on the message thread; timer handles silent UI changes.
   e.timerCallback();
   if(e.page!=4||e.modulationPreviewShape!=id||e.lfoShape.getSelectedId()!=id+1)return 229;
  }
  p.parameters.replaceState(saved);e.tabs[0].onClick();
  std::cout<<"Four live modulation waveforms, host shape updates and French Unicode code points passed"<<std::endl;return 0;
 }
 static int modulation(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){auto saved=p.parameters.copyState();e.tabs[4].onClick();e.lfoShape.setSelectedId(3,juce::sendNotificationSync);if(p.parameters.getRawParameterValue("mod_shape")->load()!=2)return 80;e.lfoKnobs[1].setValue(50,juce::sendNotificationSync);if(std::abs(p.parameters.getRawParameterValue("mod_depth")->load()-50)>.11f)return 81;for(int i=0;i<8;i++){e.lfoMatrix[size_t(i)].setValue(i%2?-50:50,juce::sendNotificationSync);if(std::abs(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(i,"mod_drive"))->load()-(i%2?-50:50))>.11f)return 82;}e.setSize(1870,1176);auto im=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("modulation-1870x1176.png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(im,stream))return 83;stream.flush();p.parameters.replaceState(saved);e.tabs[0].onClick();return 0;}
 static int route(MagnetoEditor& e,MagnetoProcessor& p,juce::File dir){auto saved=p.parameters.copyState();e.tabs[3].onClick();e.routeMode.setSelectedId(2,juce::sendNotificationSync);e.routeGlobal[0].setValue(25,juce::sendNotificationSync);e.routeGlobal[1].setValue(-50,juce::sendNotificationSync);if(std::abs(p.parameters.getRawParameterValue("route_direct")->load()-25)>.11f||std::abs(p.parameters.getRawParameterValue("route_balance")->load()+50)>.11f)return 78;if(p.parameters.getRawParameterValue("master_routing")->load()!=1)return 75;e.routeSlot.setSelectedId(8,juce::sendNotificationSync);e.routeKnobs[0].setValue(45,juce::sendNotificationSync);if(std::abs(p.parameters.getRawParameterValue(MagnetoProcessor::slotId(7,"mix"))->load()-45)>.11f)return 76;e.setSize(1870,1176);auto im=e.createComponentSnapshot(e.getLocalBounds(),true,1.f);auto file=dir.getChildFile("routing-1870x1176.png");file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;if(!stream.openedOk()||!png.writeImageToStream(im,stream))return 77;stream.flush();p.parameters.replaceState(saved);e.tabs[0].onClick();return 0;}
 static int run(MagnetoEditor& e,MagnetoProcessor& p){
  if(int result=compact(e))return result;
  auto read=[&](int i,const char* key){return p.parameters.getRawParameterValue(MagnetoProcessor::slotId(i,key))->load();};
  auto near=[](float a,float b){return std::abs(a-b)<.11f;};
  auto saved=p.parameters.copyState();
  e.setSlotValue(0,"input",4.f);e.setSlotValue(0,"drive",9.f);e.setSlotValue(0,"output",-3.f);e.setSlotValue(0,"mix",42.f);
  e.setSlotValue(0,"model",21.f);e.setSlotValue(0,"speed",4.f);e.setSlotValue(0,"active",1.f);
  e.applySlotAction(0,101);
  for(auto* key:{"input","drive","output","mix","model","speed","active"})if(!near(read(0,key),read(1,key)))return 20;
  e.setSlotValue(2,"input",-5.f);e.applySlotAction(0,202);
  if(!near(read(0,"input"),-5)||!near(read(2,"input"),4))return 21;
  e.restoreHistory(false);if(!near(read(0,"input"),4)||!near(read(2,"input"),-5))return 22;
  e.restoreHistory(true);if(!near(read(0,"input"),-5)||!near(read(2,"input"),4))return 23;
  e.applySlotAction(2,1);if(!near(read(2,"input"),0)||!near(read(2,"drive"),0)||!near(read(2,"output"),0)||!near(read(2,"mix"),100))return 24;
  e.applySlotAction(2,2);if(!near(read(2,"active"),0))return 25;
  e.applySlotAction(2,3);if(!near(read(2,"active"),1))return 26;
  for(int i=0;i<8;i++){
   auto& card=e.cards[size_t(i)];
   if(!card.edit.onClick||!card.replace.onClick||!card.menu.onClick)return 27;
   // Real attached native control, changes processor parameter and is restored below.
   card.controls[0].setValue(2.f,juce::sendNotificationSync);
   if(!near(read(i,"input"),2.f))return 28;
   card.machine.setSelectedId(i+1,juce::sendNotificationSync);
   if(!near(read(i,"model"),float(i)))return 29;
  }
  p.parameters.replaceState(saved);
  std::cout<<"Native slot duplicate, exchange, undo, redo, reset, active and 8 attached controls passed"<<std::endl;
  return 0;
 }
};
int main(int argc,char** argv){
 juce::ScopedJuceInitialiser_GUI gui;
 if(argc!=2)return 2;
 juce::File dir(juce::String::fromUTF8(argv[1]));if(dir.createDirectory().failed())return 3;
 MagnetoProcessor processor;processor.prepareToPlay(48000,256);
 std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditor());
 for(auto size:{std::pair<int,int>{1568,986},{1870,1176},{1280,800},{960,600}}){
  editor->setSize(size.first,size.second);
  editor->setVisible(true);
  auto image=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
  auto file=dir.getChildFile("rack-"+juce::String(size.first)+"x"+juce::String(size.second)+".png");
  file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;
  if(!stream.openedOk()||!image.isValid()||!png.writeImageToStream(image,stream))return 4;
  stream.flush();std::cout<<file.getFileName()<<std::endl;
 }

 // All eight machines enabled, host transport played and stopped in a controlled message-thread test.
 auto& native=static_cast<MagnetoEditor&>(*editor);
 auto set=[&](juce::String id,float value){if(auto* p=processor.parameters.getParameter(id))p->setValueNotifyingHost(p->convertTo0to1(value));};
 set("host_sync",1);
 for(int i=0;i<8;i++)set(MagnetoProcessor::slotId(i,"active"),1);
 editor->setSize(1568,986);
 // Synchronise attachments before recording the first frame.
 // APVTS attachments update synchronously on the message thread.
 processor.hostState.store(magneto::transport::HostState::stopped);
 auto first=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 processor.hostState.store(magneto::transport::HostState::playing);
 for(int i=0;i<60;i++)native.advanceVisualTransport(1.0/60);
 auto second=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 auto zones=magneto::ui::layout(1568,986);
 for(int i=0;i<8;i++){
   auto q=magneto::ui::slot(zones[3],i);int changes=0;
   // Compare interior faceplate only; ignore power text and VU controls.
   for(int y=q.y+q.h*20/100;y<q.y+q.h*62/100;y+=2)for(int x=q.x+q.w*8/100;x<q.x+q.w*92/100;x+=2)if(first.getPixelAt(x,y)!=second.getPixelAt(x,y))++changes;
   std::cout<<"Slot "<<i+1<<" changed samples "<<changes<<std::endl;if(changes<10)return 5;
 }
 processor.hostState.store(magneto::transport::HostState::stopped);
 for(int i=0;i<600;i++)native.advanceVisualTransport(1.0/60);
 auto stopped=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 for(int i=0;i<30;i++)native.advanceVisualTransport(1.0/60);
 auto after=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 for(int i=0;i<8;i++){auto q=magneto::ui::slot(zones[3],i);for(int y=q.y+q.h*20/100;y<q.y+q.h*62/100;y+=3)for(int x=q.x+q.w*8/100;x<q.x+q.w*92/100;x+=3)if(stopped.getPixelAt(x,y)!=after.getPixelAt(x,y))return 6;}
 juce::PNGImageFormat png;
 for(auto entry:{std::pair<const char*,juce::Image>{"eight-before.png",first},{"eight-playing.png",second},{"eight-stopped.png",stopped}}){auto file=dir.getChildFile(entry.first);file.deleteFile();juce::FileOutputStream stream(file);if(!stream.openedOk()||!png.writeImageToStream(entry.second,stream))return 7;stream.flush();}

 // Render all 80 actual faceplate components, grouped by the ten catalog categories.
 for(int category=0;category<10;category++){
  juce::Image sheet(juce::Image::RGB,1440,480,true);
  juce::Graphics g(sheet);g.fillAll(juce::Colour(0xff101b2d));
  for(int j=0;j<8;j++){
    int id=category*8+j,x=(j%4)*360,y=(j/4)*240;
    magneto::transport::Reels reels;reels.seek(.25);
    magneto::ui::faceplate(g,juce::Rectangle<float>(float(x+8),float(y+28),344.f,202.f),reels.frame(),id);
    g.setColour(juce::Colour(0xffe6ce9e));g.setFont(15.f);g.drawFittedText(juce::String::formatted("%02d  ",id+1)+juce::String(magneto::rack::names[size_t(id)].data()),x+8,y+5,344,22,juce::Justification::centredLeft,1);
  }
  auto file=dir.getChildFile("catalog-"+juce::String::formatted("%02d",category+1)+".png");file.deleteFile();juce::FileOutputStream stream(file);if(!stream.openedOk()||!png.writeImageToStream(sheet,stream))return 8;stream.flush();
 }
 // Exercise the real renderer for every catalog entry, including non-reel families.
 using namespace magneto::transport;
 int rendered=0;
 for(int id=0;id<80;id++){
  Reels r;r.seek(.25);r.speed(magneto::rack::profile(id).speed);
  auto draw=[&](){juce::Image image(juce::Image::RGB,360,202,true);juce::Graphics g(image);g.fillAll(juce::Colour(0xff101b2d));magneto::ui::faceplate(g,{8.f,8.f,344.f,186.f},r.frame(),id);return image;};
  auto initial=r.frame();auto still=draw();r.mode(Mode::play);
  for(int n=0;n<120;n++)r.advance(1./60);
  auto moved=r.frame();auto playing=draw();
  int changed=0;for(int y=0;y<202;y+=2)for(int x=0;x<360;x+=2)if(still.getPixelAt(x,y)!=playing.getPixelAt(x,y))++changed;
  if(!(moved.position>initial.position&&moved.supply<initial.supply&&moved.takeup>initial.takeup&&changed>10)){std::cerr<<"Catalog motion failure model "<<id+1<<" changed "<<changed<<std::endl;return 40;}
  r.mode(Mode::rewind);for(int n=0;n<120;n++)r.advance(1./60);
  if(r.frame().position>=moved.position){std::cerr<<"Rewind failure model "<<id+1<<std::endl;return 41;}
  r.mode(Mode::stop);for(int n=0;n<600;n++)r.advance(1./60);
  auto stopped=draw();for(int n=0;n<60;n++)r.advance(1./60);auto after=draw();
  if(r.frame().velocity!=0){std::cerr<<"Stop failure model "<<id+1<<std::endl;return 42;}
  for(int y=0;y<202;y+=2)for(int x=0;x<360;x+=2)if(stopped.getPixelAt(x,y)!=after.getPixelAt(x,y)){std::cerr<<"Stopped rendering changed model "<<id+1<<std::endl;return 43;}
  ++rendered;std::cout<<"Catalog model "<<id+1<<" playback pixels "<<changed<<" rewind and stop passed"<<std::endl;
 }
 std::cout<<rendered<<"/80 catalog renderers passed playback, rewind and settled stop"<<std::endl;
 if(int code=MagnetoNativeQA::catalog(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::lab(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::factoryBank(native,processor))return code;
 if(int code=MagnetoNativeQA::headerPresetNavigation(native,processor))return code;
 if(int code=MagnetoNativeQA::presets(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::settings(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::route(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::modulationAudio())return code;
 if(int code=MagnetoNativeQA::modulation(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::frenchAndWaveforms(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::browserAndLanguage(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::deltaQA())return code;
 if(int code=MagnetoNativeQA::analyzers(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::intelligence(native,processor,dir))return code;
 if(int code=MagnetoNativeQA::loadMatrix())return code;
 if(int code=MagnetoNativeQA::shortBufferRepeat())return code;
 if(int code=MagnetoNativeQA::nativeMagnetic())return code;
  if(int code=MagnetoNativeQA::nativeProfileRack())return code;
  if(int code=MagnetoNativeQA::nativeWow())return code;
  if(int code=MagnetoNativeQA::pdcQualification())return code;
  if(int code=MagnetoNativeQA::modelTransitions())return code;
  if(int code=MagnetoNativeQA::nativeOversampling())return code;
  if(int code=MagnetoNativeQA::nativeMechanical())return code;
  if(int code=MagnetoNativeQA::magneticRealtimeMatrix())return code;
  if(int code=MagnetoNativeQA::boundedNativeTransitions())return code;
  if(int code=MagnetoNativeQA::fullRackAllFactors())return code;
  if(int code=MagnetoNativeQA::magneticEndurance())return code;
  if(int code=MagnetoNativeQA::acousticEvidence(dir))return code;
 if(int code=MagnetoNativeQA::fullState())return code;
 if(int code=MagnetoNativeQA::tenPages(native,processor,dir))return code;
 return MagnetoNativeQA::run(native,processor);
}
